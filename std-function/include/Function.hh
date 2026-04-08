#ifndef FUNCTION_HH
#define FUNCTION_HH

#include <cstddef>

template <typename R, typename... Args> struct Concept {
  Concept(R (*callable)(Args...)) : callable_(callable) {}
  R (*callable_)(Args...);
};

template <typename Func, typename R, typename... Args>
struct Impl : Concept<R, Args...> {
  Impl(Func f) : Concept<R, Args...>(f) {}
};

template <typename R, typename... Args> class function {
public:
  // Templated constructor
  template <typename Func> function(Func &&func) {
    Impl<Func, R, Args...> impl(func);
    concept_ = impl;
  }

  // default constructor
  function() : function(nullptr) {}

  // constructor which accepts a nullptr_t
  function(std::nullptr_t) {}

  // swap function
  void swap(function &other) noexcept;

  // copy constructor
  function(const function &other) { this->concept_ = other.concept_; }

  // move constructor
  function(function &&other) noexcept;

  // copy assignment operator
  function &operator=(const function &other) {
    this->concept_ = other.concept_;
  }

  // move assignment operator
  function &operator=(function &&other) noexcept;

  // operator bool
  explicit operator bool() const noexcept;

  // Compare getcracked::function with nullptr
  friend bool operator==(const function &f, std::nullptr_t);
  friend bool operator==(std::nullptr_t, const function &f);

  // Function call operator()
  R operator()(Args &&...args) { return concept_.callable_(args...); }

private:
  Concept<R, Args...> concept_;
};

#endif /* FUNCTION_HH */
