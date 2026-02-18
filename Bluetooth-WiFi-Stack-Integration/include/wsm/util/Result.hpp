#pragma once
#include <string>
#include <utility>
#include <optional>

namespace wsm::util {

struct Error {
  int code = 0;
  std::string message;
};

template<typename T>
class Result {
public:
  static Result ok(T v) { return Result(std::move(v)); }
  static Result err(int code, std::string msg) { return Result(Error{code, std::move(msg)}); }

  bool is_ok() const { return value_.has_value(); }
  bool is_err() const { return !is_ok(); }

  const T& value() const { return *value_; }
  T& value() { return *value_; }
  const Error& error() const { return *error_; }

private:
  explicit Result(T v) : value_(std::move(v)) {}
  explicit Result(Error e) : error_(std::move(e)) {}

  std::optional<T> value_;
  std::optional<Error> error_;
};

template<>
class Result<void> {
public:
  static Result ok() { return Result(true, {}); }
  static Result err(int code, std::string msg) { return Result(false, Error{code, std::move(msg)}); }

  bool is_ok() const { return ok_; }
  bool is_err() const { return !ok_; }
  const Error& error() const { return error_; }

private:
  Result(bool ok, Error e) : ok_(ok), error_(std::move(e)) {}
  bool ok_;
  Error error_;
};

} // namespace wsm::util
