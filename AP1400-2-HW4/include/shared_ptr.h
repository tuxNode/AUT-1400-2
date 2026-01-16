#ifndef SHARED_PTR
#define SHARED_PTR

#include <memory>

template <typename T> class SharedPtr {
private:
  T *_p;
  std::size_t *ref_count;

public:
  SharedPtr() : _p(nullptr), ref_count(new std::size_t(0)) {}
  explicit SharedPtr(T *p) : _p(p), ref_count(new std::size_t(1)) {}

  ~SharedPtr() {
    if (ref_count && --(*ref_count) == 0) {
      delete _p;
      _p = nullptr;
      delete ref_count;
      ref_count = nullptr;
    }
  }

  // 拷贝构造函数
  SharedPtr(const SharedPtr &other) : _p(other._p), ref_count(other.ref_count) {
    ++(*ref_count);
  }

  // 拷贝赋值函数
  SharedPtr &operator=(const SharedPtr &other) {
    if (this != &other) {
      if (ref_count &&
          --(*ref_count) == 0) { // 重要的判断：判断赋值时指针是否管理资源
        delete _p;
        _p = nullptr;
        delete ref_count;
        ref_count = nullptr;
      }
      _p = other._p;
      ref_count = other.ref_count;
      ++(*ref_count);
    }
    return *this;
  }

  // 移动赋值函数
  SharedPtr &operator=(SharedPtr &&other) noexcept {
    if (this != &other) {
      if (ref_count && --(*ref_count) == 0) {
        delete _p;
        _p = nullptr;
        delete ref_count;
        ref_count = nullptr;
      }
      _p = other._p;
      other._p = nullptr;
      ref_count = other.ref_count;
      other.ref_count = nullptr;
    }
    return *this;
  }

  // 移动构造函数
  SharedPtr(SharedPtr &&other) : _p(other._p), ref_count(other.ref_count) {
    other.ref_count = nullptr;
    other._p = nullptr;
  }

  std::size_t use_count() {
    if (ref_count)
      return *ref_count;
    else
      return 0;
  }

  T *get() const { return _p; }

  T &operator*() const { return *_p; }

  T *operator->() const { return _p; }

  explicit operator bool() const { return _p != nullptr; }

  void reset() {
    delete _p;
    _p = nullptr;
    *ref_count = 0;
  }

  void reset(T *p) {
    if (p != _p) {
      reset();
      _p = p;
      *ref_count = 1;
    }
  }
};

template <typename T, typename... Args>
SharedPtr<T> make_shared(Args &&...args) {
  return SharedPtr<T>(new T(std::forward<Args>(args)...));
}

#endif // SHARED_PTR
