#ifndef UNIQUE_PTR
#define UNIQUE_PTR

/*
1. 独占所有权 -> 通过禁止拷贝，仅仅允许移动语义
2. 自动内存管理，析构函数自动调用
*/
#include <memory>

template <typename T>
class UniquePtr {
    private:
    T *_p;

    public:
    // 需要空构造函数
    UniquePtr() : _p(nullptr) {}
    explicit UniquePtr(T *p) : _p(p) {}

    ~UniquePtr() {
        delete _p;
        this->_p = nullptr;
    }

    // 禁止拷贝构造
    UniquePtr(const UniquePtr& other) = delete;

    // 禁止拷贝赋值函数
    UniquePtr& operator=(const UniquePtr& other) = delete;

    // 声明移动构造函数
    UniquePtr(UniquePtr&& other) noexcept : _p(other._p) {
        other._p = nullptr;
    }

    // 声明移动赋值函数
    UniquePtr& operator=(UniquePtr&& other) {
        if (this != &other) {
            delete _p;
            this->_p = other._p;
            other._p = nullptr;
        }
        return *this;
    }

    // 实现接口
    T* get() {
        return this->_p;
    }

    // 实现解引用方法
    T& operator*() const {
        return *_p;
    } 
    
    // 实现箭头指 ->必须返回指针
    T* operator->() const {
        return _p;
    }

    // 允许将对象隐式转化为bool类型
    // expliict 只允许在bool语境中使用
    explicit operator bool() const { return _p != nullptr; }

    // 释放指针所管理的资源
    void reset() {
        delete _p;
        this->_p = nullptr;
    }

    void reset(T* p) {
        if (p != _p) {
            delete _p;
            _p = p;
        }
    }

    // 将指针交出去
    T* release() {
        T* tmp = _p;
        _p = nullptr;
        return tmp;
    }

};

template<typename T, typename... Args>
UniquePtr<T> make_unique(Args&&... args) {
    // 使用完美转发将参数传递给 T 的构造函数
    return UniquePtr<T>(new T(std::forward<Args>(args)...));
}

#endif //UNIQUE_PTR