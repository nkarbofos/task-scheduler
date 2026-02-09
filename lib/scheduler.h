#include <iostream>
#include <vector>
#include <memory>

class ResBase {
public:
    virtual ~ResBase() { }
    virtual void *getResultPtr() = 0;
};

template <typename T>
class Result : public ResBase{
public:
    T res;
    Result(T r) : res(r) {}
    void* getResultPtr() override {
        return static_cast<void*>(&res);
    }
};

class TaskBase {
protected:
    ResBase* res = nullptr;

public:
    virtual ~TaskBase() { }
    virtual void* getResultPtr() = 0;
    virtual void invoke() = 0;
};

template<typename T>
class ArgGetter{
public:
    T arg;
    ArgGetter(T a) : arg(a) {}
    T get() {return arg;}
};

template<typename T>
class TaskWrapper{
public:
    std::shared_ptr<TaskBase> task;
    TaskWrapper(std::shared_ptr<TaskBase> tsk) : task(tsk) {}
    T get() {return *(static_cast<T*>(task->getResultPtr()));}
};


template<typename Func>
class Task0Arg: public TaskBase {
private:
    Func func;

public:
    Task0Arg(Func f) : func(f) { }
    ~Task0Arg() {
        if(res != nullptr) {
            delete res;
            res = nullptr;
        }
    }

    void invoke() override {
        if(res == nullptr) {
            res = (ResBase*)(new Result(func()));
        }
    }
    void* getResultPtr() override
    {
        if(res == nullptr) {
            std::cout << "Error: object 'id' in 'GetFutureResult(int id)' is never executed \n";
            throw("Error: object 'id' in 'GetFutureResult(int id)' is never executed");
        }
        return res->getResultPtr();
    }
};

template<typename Func, typename Arg1>
class Task1Arg: public TaskBase {
private:
    Func func;
    Arg1 arg1;

public:
    Task1Arg(Func f, Arg1 a1) : func(f), arg1(a1) { }
    ~Task1Arg() {
        if(res != nullptr) {
            delete res;
            res = nullptr;
        }
    }

    void invoke() override {
        if(res == nullptr) {
            res = (ResBase*)(new Result(func(arg1.get())));
        }
    }
    void* getResultPtr() override
    {
        if(res == nullptr) {
            std::cout << "Error: object 'id' in 'GetFutureResult(int id)' is never executed \n";
            throw("Error: object 'id' in 'GetFutureResult(int id)' is never executed");
        }
        return res->getResultPtr();
    }
};

template<typename Func, typename Arg1, typename Arg2>
class Task2Arg: public TaskBase {
private:
    Func func;
    Arg1 arg1;
    Arg2 arg2;

public:   
    Task2Arg(Func f, Arg1 a1, Arg2 a2) : func(f), arg1(a1), arg2(a2) { }
    ~Task2Arg() {
        if(res != nullptr) {
            delete res;
            res = nullptr;
        }
    }

    void invoke() override {
        if(res == nullptr) {
            res = (ResBase*)(new Result(func(arg1.get(), arg2.get())));
        }
    }
    void* getResultPtr() override
    {
        if(res == nullptr) {
            std::cout << "Error: object 'id' in 'GetFutureResult(int id)' is never executed \n";
            throw("Error: object 'id' in 'GetFutureResult(int id)' is never executed");
        }
        return res->getResultPtr();
    }
};

class TTaskScheduler {
private:
    std::vector<std::shared_ptr<TaskBase>> tasks;

public:
    template<typename Func>
    int add(Func f) {
        tasks.emplace_back(std::make_shared<Task0Arg<Func> >(f));
        return tasks.size() - 1;
    }

    template<typename Func, typename Ttype>
    int add(Func f, TaskWrapper<Ttype> tw) {
        tasks.emplace_back(std::make_shared<Task1Arg<Func, TaskWrapper<Ttype> > >(f, tw));
        return tasks.size() - 1;
    }

    template<typename Func, typename Arg1>
    int add(Func f, Arg1 a1) {
        tasks.emplace_back(std::make_shared<Task1Arg<Func, ArgGetter<Arg1> > >(f, ArgGetter(a1)));
        return tasks.size() - 1;
    }

    template<typename Func, typename Ttype1, typename Ttype2>
    int add(Func f, TaskWrapper<Ttype1> tw1, TaskWrapper<Ttype2> tw2) {
        tasks.emplace_back(std::make_shared<Task2Arg<Func, TaskWrapper<Ttype1>, TaskWrapper<Ttype2> > >(f, tw1, tw2));
        return tasks.size() - 1;
    }

    template<typename Func, typename Ttype1, typename Ttype2>
    int add(Func f, Ttype1 a1, TaskWrapper<Ttype2> tw2) {
        tasks.emplace_back(std::make_shared<Task2Arg<Func, ArgGetter<Ttype1>, TaskWrapper<Ttype2> > >(f, ArgGetter(a1), tw2));
        return tasks.size() - 1;
    }

    template<typename Func, typename Ttype1, typename Ttype2>
    int add(Func f, TaskWrapper<Ttype1> tw1, Ttype2 a2) {
        tasks.emplace_back(std::make_shared<Task2Arg<Func, TaskWrapper<Ttype1>, ArgGetter<Ttype2> > >(f, tw1, ArgGetter(a2)));
        return tasks.size() - 1;
    }

    template<typename Func, typename Ttype1, typename Ttype2>
    int add(Func f, Ttype1 a1, Ttype2 a2) {
        tasks.emplace_back(std::make_shared<Task2Arg<Func, ArgGetter<Ttype1>, ArgGetter<Ttype2> > >(f, ArgGetter(a1), ArgGetter(a2)));
        return tasks.size() - 1;
    }

    void executeAll() {
        for (auto& task : tasks) {
            task->invoke();
        }
    }

    template <typename T>
    T getResult(int id) {
        if(id < 0 || id >= tasks.size()) {
            std::cout << "Error: invalid 'id' in 'getResult(int id)' \n";
            throw std::invalid_argument("Error: invalid 'id' in 'getResult(int id)'");
        }
        tasks[id]->invoke();
        return *(static_cast<T*>(tasks[id]->getResultPtr()));
    }

    template <typename T>
    TaskWrapper<T> getFutureResult(int id) {
        if(id < 0 || id >= tasks.size()) {
            std::cout << "Error: invalid 'id' in 'getFutureResult(int id)' \n";
            throw std::invalid_argument("Error: invalid 'id' in 'getFutureResult(int id)'");
        }
        return TaskWrapper<T>(tasks[id]);
    }
};