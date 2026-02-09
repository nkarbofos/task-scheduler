#include <gtest/gtest.h>
#include <string>
#include <memory>
#include <cmath>

#include "lib/scheduler.h"

TEST(ZeroArg, oneFunc) {
    TTaskScheduler scheduler;
    auto id1 = scheduler.add([](){return true;});
    ASSERT_EQ(scheduler.getResult<bool>(id1), true);
}

TEST(ZeroArg, multFunc) {
    TTaskScheduler scheduler;
    auto id1 = scheduler.add([](){return true;});
    auto id2 = scheduler.add([](){return (std::string)("false");});

    EXPECT_EQ(scheduler.getResult<bool>(id1), true);
    EXPECT_EQ(scheduler.getResult<std::string>(id2), "false");
}


TEST(OneArg, oneFunc) {
    int var = 12;
    TTaskScheduler scheduler;
    auto id1 = scheduler.add([](int var){return ((std::string)("string: " + std::to_string(var)));}, var);

    ASSERT_EQ(scheduler.getResult<std::string>(id1), "string: 12");
}

TEST(OneArg, multFunc) {
    int var = 12;
    TTaskScheduler scheduler;
    auto id1 = scheduler.add([](int var){return (std::string)("string: " + std::to_string(var));}, var);
    auto id2 = scheduler.add([](std::string var){return (std::string)("string: " + var);}, scheduler.getFutureResult<std::string>(id1));
    auto id3 = scheduler.add([](int var){return var + 4;}, var);

    scheduler.executeAll();

    EXPECT_EQ(scheduler.getResult<std::string>(id2), "string: string: 12");
    EXPECT_EQ(scheduler.getResult<int>(id3), 16);
}

TEST(OneArg, getResultTest) {
    int var = 12;
    TTaskScheduler scheduler;
    auto id1 = scheduler.add([](int var){return (std::string)("string: " + std::to_string(var));}, var);
    auto id2 = scheduler.add([](std::string var){return (std::string)("string: " + var);}, scheduler.getFutureResult<std::string>(id1));

    scheduler.executeAll();

    EXPECT_EQ(scheduler.getResult<std::string>(id1), "string: 12");
    EXPECT_EQ(scheduler.getResult<std::string>(id2), "string: string: 12");
}


TEST(TwoArg, oneFunc) {
    float a = 1;
    float b = -2;

    TTaskScheduler scheduler;

    auto id1 = scheduler.add([](float a, float c){return -4 * a * c;}, a, b);

    EXPECT_EQ(scheduler.getResult<float>(id1), 8);
}

TEST(TwoArg, multFunc) {
    float a = 1;
    float b = -2;
    float c = 0;

    TTaskScheduler scheduler;

    auto id1 = scheduler.add([](float a, float c){return -4 * a * c;}, a, c);
    auto id2 = scheduler.add([](float b, float v){return b * b + v;}, b, scheduler.getFutureResult<float>(id1));
    auto id3 = scheduler.add([](float b, float d){return -b + std::sqrt(d);}, b, scheduler.getFutureResult<float>(id2));
    auto id4 = scheduler.add([](float b, float d){return -b - std::sqrt(d);}, b, scheduler.getFutureResult<float>(id2));
    auto id5 = scheduler.add([](float a, float v){return v/(2*a);}, a, scheduler.getFutureResult<float>(id3));
    auto id6 = scheduler.add([](float a, float v){return v/(2*a);},a, scheduler.getFutureResult<float>(id4));
    auto id7 = scheduler.add([](int a, int b){return (std::string)(std::to_string(a) + std::to_string(b));}, a, b);
    
    scheduler.executeAll();

    EXPECT_EQ(scheduler.getResult<float>(id5), 2);
    EXPECT_EQ(scheduler.getResult<float>(id6), 0);
    EXPECT_EQ(scheduler.getResult<std::string>(id7), "1-2");
}

TEST(TwoArg, getResultTest) {
    float a = 1;
    float b = -2;
    float c = 0;

    TTaskScheduler scheduler;

    auto id1 = scheduler.add([](float a, float c){return -4 * a * c;}, a, c);
    auto id2 = scheduler.add([](float b, float v){return b * b + v;}, b, scheduler.getFutureResult<float>(id1));
    auto id3 = scheduler.add([](float b, float d){return -b + std::sqrt(d);}, b, scheduler.getFutureResult<float>(id2));
    auto id4 = scheduler.add([](float b, float d){return -b - std::sqrt(d);}, b, scheduler.getFutureResult<float>(id2));
    auto id5 = scheduler.add([](float a, float v){return v/(2*a);}, a, scheduler.getFutureResult<float>(id3));
    auto id6 = scheduler.add([](float a, float v){return v/(2*a);},a, scheduler.getFutureResult<float>(id4));
    auto id7 = scheduler.add([](int a, int b){return (std::string)(std::to_string(a) + std::to_string(b));}, a, b);

    EXPECT_EQ(scheduler.getResult<float>(id1), 0);
    EXPECT_EQ(scheduler.getResult<float>(id2), 4);
    EXPECT_EQ(scheduler.getResult<float>(id3), 4);
    EXPECT_EQ(scheduler.getResult<float>(id4), 0);
    EXPECT_EQ(scheduler.getResult<float>(id5), 2);
    EXPECT_EQ(scheduler.getResult<float>(id6), 0);
    EXPECT_EQ(scheduler.getResult<std::string>(id7), "1-2");
}

TEST(MultArg, multFunc) {
    TTaskScheduler scheduler;

    auto id1 = scheduler.add([](){return 123;});
    auto id2 = scheduler.add([](){return (std::string)("abc");});
    auto id3 = scheduler.add([](int a){return a + 7;}, scheduler.getFutureResult<int>(id1));
    auto id4 = scheduler.add([](std::string a){return (std::string)(a + "def");}, scheduler.getFutureResult<std::string>(id2));
    auto id5 = scheduler.add([](int a, std::string b){return (std::string)(std::to_string(a) + b);}, scheduler.getFutureResult<int>(id3), scheduler.getFutureResult<std::string>(id4));

    scheduler.executeAll();

    EXPECT_EQ(scheduler.getResult<std::string>(id5), "130abcdef");
}

TEST(MultArg, getResultTest) {
    TTaskScheduler scheduler;

    auto id1 = scheduler.add([](){return 123;});
    auto id2 = scheduler.add([](){return (std::string)("abc");});
    auto id3 = scheduler.add([](int a){return a + 7;}, scheduler.getFutureResult<int>(id1));
    auto id4 = scheduler.add([](std::string a){return (std::string)(a + "def");}, scheduler.getFutureResult<std::string>(id2));
    auto id5 = scheduler.add([](int a, std::string b){return (std::string)(std::to_string(a) + b);}, scheduler.getFutureResult<int>(id3), scheduler.getFutureResult<std::string>(id4));

    EXPECT_EQ(scheduler.getResult<int>(id1), 123);
    EXPECT_EQ(scheduler.getResult<std::string>(id2), "abc");
    EXPECT_EQ(scheduler.getResult<int>(id3), 130);
    EXPECT_EQ(scheduler.getResult<std::string>(id4), "abcdef");
    EXPECT_EQ(scheduler.getResult<std::string>(id5), "130abcdef");
}


TEST(ExceptionTests, InputError) {
    TTaskScheduler scheduler;

    auto id1 = scheduler.add([](){return 5;});
    try {
        auto id2 = scheduler.add([](int a){return a + 3;}, scheduler.getFutureResult<int>(100));
        EXPECT_EQ(scheduler.getResult<int>(100), 8);
        EXPECT_EQ(true, false);
    } catch(...) {}   
    try {
        auto id2 = scheduler.add([](int a){return a + 3;}, scheduler.getFutureResult<int>(-5));
        EXPECT_EQ(scheduler.getResult<int>(-5), 8);
        EXPECT_EQ(true, false);
    } catch(...) {} 
}

TEST(ExceptionTests, NoFutureExecution) {
    TTaskScheduler scheduler;

    auto id1 = scheduler.add([](){return 5;});
    auto id2 = scheduler.add([](int a){return a + 3;}, scheduler.getFutureResult<int>(id1));
    try {
        EXPECT_EQ(scheduler.getResult<int>(id2), 8);
        EXPECT_EQ(true, false);
    } catch(...) {}   
}