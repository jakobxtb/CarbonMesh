// CarbonMesh - typed JSON serialization helpers.
// Small hand-rolled writer/parser to keep the core dependency-free.
#pragma once

#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <variant>
#include <vector>

namespace carbonmesh {

// Minimal JSON value tree for API responses.
class JsonValue {
 public:
  using Array = std::vector<JsonValue>;
  using Object = std::vector<std::pair<std::string, JsonValue>>;
  using Value = std::variant<std::nullptr_t, bool, int64_t, double, std::string,
                             Array, Object>;

  JsonValue() : value_(nullptr) {}
  JsonValue(std::nullptr_t) : value_(nullptr) {}
  JsonValue(bool b) : value_(b) {}
  JsonValue(int64_t i) : value_(i) {}
  JsonValue(double d) : value_(d) {}
  JsonValue(const char* s) : value_(std::string(s)) {}
  JsonValue(std::string s) : value_(std::move(s)) {}
  JsonValue(Array a) : value_(std::move(a)) {}
  JsonValue(Object o) : value_(std::move(o)) {}

  static JsonValue object() { return JsonValue(Object{}); }
  static JsonValue array() { return JsonValue(Array{}); }

  bool isNull() const { return std::holds_alternative<std::nullptr_t>(value_); }
  bool isBool() const { return std::holds_alternative<bool>(value_); }
  bool isInt() const { return std::holds_alternative<int64_t>(value_); }
  bool isDouble() const { return std::holds_alternative<double>(value_); }
  bool isString() const { return std::holds_alternative<std::string>(value_); }
  bool isArray() const { return std::holds_alternative<Array>(value_); }
  bool isObject() const { return std::holds_alternative<Object>(value_); }

  bool asBool(bool def = false) const {
    return isBool() ? std::get<bool>(value_) : def;
  }
  int64_t asInt(int64_t def = 0) const {
    if (isInt()) return std::get<int64_t>(value_);
    if (isDouble()) return static_cast<int64_t>(std::get<double>(value_));
    return def;
  }
  double asDouble(double def = 0.0) const {
    if (isDouble()) return std::get<double>(value_);
    if (isInt()) return static_cast<double>(std::get<int64_t>(value_));
    return def;
  }
  const std::string& asString() const {
    static const std::string empty;
    return isString() ? std::get<std::string>(value_) : empty;
  }
  const Array& asArray() const {
    static const Array empty;
    return isArray() ? std::get<Array>(value_) : empty;
  }
  const Object& asObject() const {
    static const Object empty;
    return isObject() ? std::get<Object>(value_) : empty;
  }

  // Object helpers
  void set(const std::string& key, JsonValue v);
  const JsonValue* get(const std::string& key) const;

  // Array helpers
  void push(JsonValue v);

  std::string serialize() const;

 private:
  Value value_;
};

// Parse a JSON string. Returns nullopt on malformed input.
std::optional<JsonValue> jsonParse(const std::string& text);

// Escape a string for embedding in JSON output.
std::string jsonEscape(const std::string& s);

}  // namespace carbonmesh
