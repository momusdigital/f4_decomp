// Functions of jsoncpp/lib_json/jsoncpp in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string>
#include <vector>
#include <exception>
#include <map>
#include <deque>
#include <iosfwd>
#include <stack>
#include <istream>
#include <ostream>
#include <stdlib.h>
#include <sstream>
#include <iomanip>
#include <memory>
#include <utility>
#include <set>
#include <cassert>
#include <cstring>
#include <cstdio>
#include <float.h>
#include <cmath>
#include <algorithm> // min()
#include <cstddef> // size_t
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <intrin.h>
#include <algorithm>

// @f4 0x1414898f0  jsoncpp/src/lib_json/jsoncpp.cpp:4515
#pragma push_macro("CPPTL_AUTOLINK_DLL")
#pragma push_macro("CPPTL_AUTOLINK_NAME")
#pragma push_macro("CPPTL_JSON_ASSERTIONS_H_INCLUDED")
#pragma push_macro("CPPTL_JSON_FEATURES_H_INCLUDED")
#pragma push_macro("CPPTL_JSON_H_INCLUDED")
#pragma push_macro("CPPTL_JSON_READER_H_INCLUDED")
#pragma push_macro("JSONCPP_DEPRECATED")
#pragma push_macro("JSONCPP_DISABLE_DLL_INTERFACE_WARNING")
#pragma push_macro("JSON_API")
#pragma push_macro("JSON_ASSERT")
#pragma push_macro("JSON_ASSERT_MESSAGE")
#pragma push_macro("JSON_AUTOLINK_H_INCLUDED")
#pragma push_macro("JSON_CONFIG_H_INCLUDED")
#pragma push_macro("JSON_FAIL_MESSAGE")
#pragma push_macro("JSON_FORWARDS_H_INCLUDED")
#pragma push_macro("JSON_HAS_INT64")
#pragma push_macro("JSON_JSON_H_INCLUDED")
#pragma push_macro("JSON_USE_CPPTL")
#pragma push_macro("JSON_USE_EXCEPTION")
#pragma push_macro("JSON_USE_INT64_DOUBLE_CONVERSION")
#pragma push_macro("JSON_WRITER_H_INCLUDED")
namespace ns_Json_StyledStreamWriter_ctor {
#define JSON_USE_EXCEPTION 0
#ifndef JSON_JSON_H_INCLUDED
#define JSON_JSON_H_INCLUDED
#ifndef JSON_AUTOLINK_H_INCLUDED
#define JSON_AUTOLINK_H_INCLUDED
#ifndef JSON_CONFIG_H_INCLUDED
#define JSON_CONFIG_H_INCLUDED
#ifndef JSON_USE_EXCEPTION
#define JSON_USE_EXCEPTION 1
#endif
#ifdef JSON_IN_CPPTL
#ifndef JSON_USE_CPPTL
#define JSON_USE_CPPTL 1
#endif
#endif
#ifdef JSON_IN_CPPTL
#define JSON_API CPPTL_API
#elif defined(JSON_DLL_BUILD)
#if defined(_MSC_VER)
#define JSON_API __declspec(dllexport)
#define JSONCPP_DISABLE_DLL_INTERFACE_WARNING
#endif // if defined(_MSC_VER)
#elif defined(JSON_DLL)
#if defined(_MSC_VER)
#define JSON_API __declspec(dllimport)
#define JSONCPP_DISABLE_DLL_INTERFACE_WARNING
#endif // if defined(_MSC_VER)
#endif // ifdef JSON_IN_CPPTL
#if !defined(JSON_API)
#define JSON_API
#endif
#if defined(_MSC_VER) && _MSC_VER <= 1200 // MSVC 6
#define JSON_USE_INT64_DOUBLE_CONVERSION 1
#pragma warning(disable : 4786)
#endif // if defined(_MSC_VER)  &&  _MSC_VER < 1200 // MSVC 6
#if defined(_MSC_VER) && _MSC_VER >= 1500 // MSVC 2008
#define JSONCPP_DEPRECATED(message) __declspec(deprecated(message))
#elif defined(__clang__) && defined(__has_feature)
#if __has_feature(attribute_deprecated_with_message)
#define JSONCPP_DEPRECATED(message)  __attribute__ ((deprecated(message)))
#endif
#elif defined(__GNUC__) &&  (__GNUC__ > 4 || (__GNUC__ == 4 && __GNUC_MINOR__ >= 5))
#define JSONCPP_DEPRECATED(message)  __attribute__ ((deprecated(message)))
#elif defined(__GNUC__) &&  (__GNUC__ > 3 || (__GNUC__ == 3 && __GNUC_MINOR__ >= 1))
#define JSONCPP_DEPRECATED(message)  __attribute__((__deprecated__))
#endif
#if !defined(JSONCPP_DEPRECATED)
#define JSONCPP_DEPRECATED(message)
#endif // if !defined(JSONCPP_DEPRECATED)
namespace Json {
typedef int Int;
typedef unsigned int UInt;
#if defined(JSON_NO_INT64)
typedef int LargestInt;
typedef unsigned int LargestUInt;
#undef JSON_HAS_INT64
#else                 // if defined(JSON_NO_INT64)
#if defined(_MSC_VER) // Microsoft Visual Studio
typedef __int64 Int64;
typedef unsigned __int64 UInt64;
#else                 // if defined(_MSC_VER) // Other platforms, use long long
typedef long long int Int64;
typedef unsigned long long int UInt64;
#endif // if defined(_MSC_VER)
typedef Int64 LargestInt;
typedef UInt64 LargestUInt;
#define JSON_HAS_INT64
#endif // if defined(JSON_NO_INT64)
} // end namespace Json
#endif // JSON_CONFIG_H_INCLUDED
#ifdef JSON_IN_CPPTL
#endif
#if !defined(JSON_NO_AUTOLINK) && !defined(JSON_DLL_BUILD) &&                   !defined(JSON_IN_CPPTL)
#define CPPTL_AUTOLINK_NAME "json"
#undef CPPTL_AUTOLINK_DLL
#ifdef JSON_DLL
#define CPPTL_AUTOLINK_DLL
#endif
#endif
#endif // JSON_AUTOLINK_H_INCLUDED
#ifndef CPPTL_JSON_H_INCLUDED
#define CPPTL_JSON_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#ifndef JSON_FORWARDS_H_INCLUDED
#define JSON_FORWARDS_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#endif // if !defined(JSON_IS_AMALGAMATION)
namespace Json {
class FastWriter;
class StyledWriter;
class Reader;
class Features;
typedef unsigned int ArrayIndex;
class StaticString;
class Path;
class PathArgument;
class Value;
class ValueIteratorBase;
class ValueIterator;
class ValueConstIterator;
} // namespace Json
#endif // JSON_FORWARDS_H_INCLUDED
#endif // if !defined(JSON_IS_AMALGAMATION)
#ifndef JSON_USE_CPPTL_SMALLMAP
#else
#endif
#ifdef JSON_USE_CPPTL
#endif
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(push)
#pragma warning(disable : 4251)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
namespace Json {
class JSON_API Exception;
class JSON_API RuntimeError;
class JSON_API LogicError;
void throwRuntimeError(std::string const& msg);
void throwLogicError(std::string const& msg);
enum ValueType {
  nullValue = 0, ///< 'null' value
  intValue,      ///< signed integer value
  uintValue,     ///< unsigned integer value
  realValue,     ///< double value
  stringValue,   ///< UTF-8 string value
  booleanValue,  ///< bool value
  arrayValue,    ///< array value (ordered list)
  objectValue    ///< object value (collection of name/value pairs).
};
enum CommentPlacement {
  commentBefore = 0,      ///< a comment placed on the line before a value
  commentAfterOnSameLine, ///< a comment just after a value on the same line
  commentAfter, ///< a comment on the line after a value (only make sense for
  numberOfCommentPlacement
};
class JSON_API StaticString {
public:
  explicit StaticString(const char* czstring) : c_str_(czstring) {}
  operator const char*() const { return c_str_; }
  const char* c_str() const { return c_str_; }
private:
  const char* c_str_;
};
class JSON_API Value {
  friend class ValueIteratorBase;
public:
  typedef std::vector<std::string> Members;
  typedef ValueIterator iterator;
  typedef ValueConstIterator const_iterator;
  typedef Json::UInt UInt;
  typedef Json::Int Int;
#if defined(JSON_HAS_INT64)
  typedef Json::UInt64 UInt64;
  typedef Json::Int64 Int64;
#endif // defined(JSON_HAS_INT64)
  typedef Json::LargestInt LargestInt;
  typedef Json::LargestUInt LargestUInt;
  typedef Json::ArrayIndex ArrayIndex;
  static const Value& null;  ///< We regret this reference to a global instance; prefer the simpler Value().
  static const Value& nullRef;  ///< just a kludge for binary-compatibility; same as null
  static const LargestInt minLargestInt;
  static const LargestInt maxLargestInt;
  static const LargestUInt maxLargestUInt;
  static const Int minInt;
  static const Int maxInt;
  static const UInt maxUInt;
#if defined(JSON_HAS_INT64)
  static const Int64 minInt64;
  static const Int64 maxInt64;
  static const UInt64 maxUInt64;
#endif // defined(JSON_HAS_INT64)
private:
#ifndef JSONCPP_DOC_EXCLUDE_IMPLEMENTATION
  class CZString {
  public:
    enum DuplicationPolicy {
      noDuplication = 0,
      duplicate,
      duplicateOnCopy
    };
    CZString(ArrayIndex index);
    CZString(char const* str, unsigned length, DuplicationPolicy allocate);
    CZString(CZString const& other);
    ~CZString();
    CZString& operator=(CZString other);
    bool operator<(CZString const& other) const;
    bool operator==(CZString const& other) const;
    ArrayIndex index() const;
    char const* data() const;
    unsigned length() const;
    bool isStaticString() const;
  private:
    void swap(CZString& other);
    struct StringStorage {
      DuplicationPolicy policy_: 2;
      unsigned length_: 30; // 1GB max
    };
    char const* cstr_;  // actually, a prefixed string, unless policy is noDup
    union {
      ArrayIndex index_;
      StringStorage storage_;
    };
  };
public:
#ifndef JSON_USE_CPPTL_SMALLMAP
  typedef std::map<CZString, Value> ObjectValues;
#else
  typedef CppTL::SmallMap<CZString, Value> ObjectValues;
#endif // ifndef JSON_USE_CPPTL_SMALLMAP
#endif // ifndef JSONCPP_DOC_EXCLUDE_IMPLEMENTATION
public:
  Value(ValueType type = nullValue);
  Value(Int value);
  Value(UInt value);
#if defined(JSON_HAS_INT64)
  Value(Int64 value);
  Value(UInt64 value);
#endif // if defined(JSON_HAS_INT64)
  Value(double value);
  Value(const char* value); ///< Copy til first 0. (NULL causes to seg-fault.)
  Value(const char* beginValue, const char* endValue); ///< Copy all, incl zeroes.
  Value(const StaticString& value);
  Value(const std::string& value); ///< Copy data() til size(). Embedded zeroes too.
#ifdef JSON_USE_CPPTL
  Value(const CppTL::ConstString& value);
#endif
  Value(bool value);
  Value(const Value& other);
  ~Value();
  Value& operator=(Value other);
  void swap(Value& other);
  void swapPayload(Value& other);
  ValueType type() const;
  bool operator<(const Value& other) const;
  bool operator<=(const Value& other) const;
  bool operator>=(const Value& other) const;
  bool operator>(const Value& other) const;
  bool operator==(const Value& other) const;
  bool operator!=(const Value& other) const;
  int compare(const Value& other) const;
  const char* asCString() const; ///< Embedded zeroes could cause you trouble!
  std::string asString() const; ///< Embedded zeroes are possible.
  bool getString(
      char const** str, char const** end) const;
#ifdef JSON_USE_CPPTL
  CppTL::ConstString asConstString() const;
#endif
  Int asInt() const;
  UInt asUInt() const;
#if defined(JSON_HAS_INT64)
  Int64 asInt64() const;
  UInt64 asUInt64() const;
#endif // if defined(JSON_HAS_INT64)
  LargestInt asLargestInt() const;
  LargestUInt asLargestUInt() const;
  float asFloat() const;
  double asDouble() const;
  bool asBool() const;
  bool isNull() const;
  bool isBool() const;
  bool isInt() const;
  bool isInt64() const;
  bool isUInt() const;
  bool isUInt64() const;
  bool isIntegral() const;
  bool isDouble() const;
  bool isNumeric() const;
  bool isString() const;
  bool isArray() const;
  bool isObject() const;
  bool isConvertibleTo(ValueType other) const;
  ArrayIndex size() const;
  bool empty() const;
  bool operator!() const;
  void clear();
  void resize(ArrayIndex size);
  Value& operator[](ArrayIndex index);
  Value& operator[](int index);
  const Value& operator[](ArrayIndex index) const;
  const Value& operator[](int index) const;
  Value get(ArrayIndex index, const Value& defaultValue) const;
  bool isValidIndex(ArrayIndex index) const;
  Value& append(const Value& value);
  Value& operator[](const char* key);
  const Value& operator[](const char* key) const;
  Value& operator[](const std::string& key);
  const Value& operator[](const std::string& key) const;
  Value& operator[](const StaticString& key);
#ifdef JSON_USE_CPPTL
  Value& operator[](const CppTL::ConstString& key);
  const Value& operator[](const CppTL::ConstString& key) const;
#endif
  Value get(const char* key, const Value& defaultValue) const;
  Value get(const char* key, const char* end, const Value& defaultValue) const;
  Value get(const std::string& key, const Value& defaultValue) const;
#ifdef JSON_USE_CPPTL
  Value get(const CppTL::ConstString& key, const Value& defaultValue) const;
#endif
  Value const* find(char const* key, char const* end) const;
  Value const* demand(char const* key, char const* end);
  Value removeMember(const char* key);
  Value removeMember(const std::string& key);
  bool removeMember(const char* key, Value* removed);
  bool removeMember(std::string const& key, Value* removed);
  bool removeMember(const char* key, const char* end, Value* removed);
  bool removeIndex(ArrayIndex i, Value* removed);
  bool isMember(const char* key) const;
  bool isMember(const std::string& key) const;
  bool isMember(const char* key, const char* end) const;
#ifdef JSON_USE_CPPTL
  bool isMember(const CppTL::ConstString& key) const;
#endif
  Members getMemberNames() const;
  void setComment(const char* comment, CommentPlacement placement);
  void setComment(const char* comment, size_t len, CommentPlacement placement);
  void setComment(const std::string& comment, CommentPlacement placement);
  bool hasComment(CommentPlacement placement) const;
  std::string getComment(CommentPlacement placement) const;
  std::string toStyledString() const;
  const_iterator begin() const;
  const_iterator end() const;
  iterator begin();
  iterator end();
  void setOffsetStart(size_t start);
  void setOffsetLimit(size_t limit);
  size_t getOffsetStart() const;
  size_t getOffsetLimit() const;
private:
  void initBasic(ValueType type, bool allocated = false);
  Value& resolveReference(const char* key);
  Value& resolveReference(const char* key, const char* end);
  struct CommentInfo {
    CommentInfo();
    ~CommentInfo();
    void setComment(const char* text, size_t len);
    char* comment_;
  };
  union ValueHolder {
    LargestInt int_;
    LargestUInt uint_;
    double real_;
    bool bool_;
    char* string_;  // actually ptr to unsigned, followed by str, unless !allocated_
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1; // Notes: if declared as bool, bitfield is useless.
  CommentInfo* comments_;
  size_t start_;
  size_t limit_;
};
class JSON_API PathArgument {
public:
  friend class Path;
  PathArgument();
  PathArgument(ArrayIndex index);
  PathArgument(const char* key);
  PathArgument(const std::string& key);
private:
  enum Kind {
    kindNone = 0,
    kindIndex,
    kindKey
  };
  std::string key_;
  ArrayIndex index_;
  Kind kind_;
};
class JSON_API Path {
public:
  Path(const std::string& path,
       const PathArgument& a1 = PathArgument(),
       const PathArgument& a2 = PathArgument(),
       const PathArgument& a3 = PathArgument(),
       const PathArgument& a4 = PathArgument(),
       const PathArgument& a5 = PathArgument());
  const Value& resolve(const Value& root) const;
  Value resolve(const Value& root, const Value& defaultValue) const;
  Value& make(Value& root) const;
private:
  typedef std::vector<const PathArgument*> InArgs;
  typedef std::vector<PathArgument> Args;
  void makePath(const std::string& path, const InArgs& in);
  void addPathInArg(const std::string& path,
                    const InArgs& in,
                    InArgs::const_iterator& itInArg,
                    PathArgument::Kind kind);
  void invalidPath(const std::string& path, int location);
  Args args_;
};
class JSON_API ValueIteratorBase {
public:
  typedef std::bidirectional_iterator_tag iterator_category;
  typedef unsigned int size_t;
  typedef int difference_type;
  typedef ValueIteratorBase SelfType;
  ValueIteratorBase();
  explicit ValueIteratorBase(const Value::ObjectValues::iterator& current);
  bool operator==(const SelfType& other) const { return isEqual(other); }
  bool operator!=(const SelfType& other) const { return !isEqual(other); }
  difference_type operator-(const SelfType& other) const {
    return other.computeDistance(*this);
  }
  Value key() const;
  UInt index() const;
  std::string name() const;
  JSONCPP_DEPRECATED("Use `key = name();` instead.")
  char const* memberName() const;
  char const* memberName(char const** end) const;
protected:
  Value& deref() const;
  void increment();
  void decrement();
  difference_type computeDistance(const SelfType& other) const;
  bool isEqual(const SelfType& other) const;
  void copy(const SelfType& other);
private:
  Value::ObjectValues::iterator current_;
  bool isNull_;
};
class JSON_API ValueConstIterator : public ValueIteratorBase {
  friend class Value;
public:
  typedef const Value value_type;
  typedef const Value& reference;
  typedef const Value* pointer;
  typedef ValueConstIterator SelfType;
  ValueConstIterator();
private:
  explicit ValueConstIterator(const Value::ObjectValues::iterator& current);
public:
  SelfType& operator=(const ValueIteratorBase& other);
  SelfType operator++(int) {
    SelfType temp(*this);
    ++*this;
    return temp;
  }
  SelfType operator--(int) {
    SelfType temp(*this);
    --*this;
    return temp;
  }
  SelfType& operator--() {
    decrement();
    return *this;
  }
  SelfType& operator++() {
    increment();
    return *this;
  }
  reference operator*() const { return deref(); }
  pointer operator->() const { return &deref(); }
};
class JSON_API ValueIterator : public ValueIteratorBase {
  friend class Value;
public:
  typedef Value value_type;
  typedef unsigned int size_t;
  typedef int difference_type;
  typedef Value& reference;
  typedef Value* pointer;
  typedef ValueIterator SelfType;
  ValueIterator();
  ValueIterator(const ValueConstIterator& other);
  ValueIterator(const ValueIterator& other);
private:
  explicit ValueIterator(const Value::ObjectValues::iterator& current);
public:
  SelfType& operator=(const SelfType& other);
  SelfType operator++(int) {
    SelfType temp(*this);
    ++*this;
    return temp;
  }
  SelfType operator--(int) {
    SelfType temp(*this);
    --*this;
    return temp;
  }
  SelfType& operator--() {
    decrement();
    return *this;
  }
  SelfType& operator++() {
    increment();
    return *this;
  }
  reference operator*() const { return deref(); }
  pointer operator->() const { return &deref(); }
};
} // namespace Json
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(pop)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#endif // CPPTL_JSON_H_INCLUDED
#ifndef CPPTL_JSON_READER_H_INCLUDED
#define CPPTL_JSON_READER_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#ifndef CPPTL_JSON_FEATURES_H_INCLUDED
#define CPPTL_JSON_FEATURES_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#endif // if !defined(JSON_IS_AMALGAMATION)
namespace Json {
class JSON_API Features {
public:
  static Features all();
  static Features strictMode();
  Features();
  bool allowComments_;
  bool strictRoot_;
  bool allowDroppedNullPlaceholders_;
  bool allowNumericKeys_;
};
} // namespace Json
#endif // CPPTL_JSON_FEATURES_H_INCLUDED
#endif // if !defined(JSON_IS_AMALGAMATION)
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(push)
#pragma warning(disable : 4251)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
namespace Json {
class JSON_API Reader {
public:
  typedef char Char;
  typedef const Char* Location;
  struct StructuredError {
    size_t offset_start;
    size_t offset_limit;
    std::string message;
  };
  Reader();
  Reader(const Features& features);
  bool
  parse(const std::string& document, Value& root, bool collectComments = true);
  bool parse(const char* beginDoc,
             const char* endDoc,
             Value& root,
             bool collectComments = true);
  bool parse(std::istream& is, Value& root, bool collectComments = true);
  JSONCPP_DEPRECATED("Use getFormattedErrorMessages() instead.")
  std::string getFormatedErrorMessages() const;
  std::string getFormattedErrorMessages() const;
  std::vector<StructuredError> getStructuredErrors() const;
  bool pushError(const Value& value, const std::string& message);
  bool pushError(const Value& value, const std::string& message, const Value& extra);
  bool good() const;
private:
  enum TokenType {
    tokenEndOfStream = 0,
    tokenObjectBegin,
    tokenObjectEnd,
    tokenArrayBegin,
    tokenArrayEnd,
    tokenString,
    tokenNumber,
    tokenTrue,
    tokenFalse,
    tokenNull,
    tokenArraySeparator,
    tokenMemberSeparator,
    tokenComment,
    tokenError
  };
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };
  typedef std::deque<ErrorInfo> Errors;
  bool readToken(Token& token);
  void skipSpaces();
  bool match(Location pattern, int patternLength);
  bool readComment();
  bool readCStyleComment();
  bool readCppStyleComment();
  bool readString();
  void readNumber();
  bool readValue();
  bool readObject(Token& token);
  bool readArray(Token& token);
  bool decodeNumber(Token& token);
  bool decodeNumber(Token& token, Value& decoded);
  bool decodeString(Token& token);
  bool decodeString(Token& token, std::string& decoded);
  bool decodeDouble(Token& token);
  bool decodeDouble(Token& token, Value& decoded);
  bool decodeUnicodeCodePoint(Token& token,
                              Location& current,
                              Location end,
                              unsigned int& unicode);
  bool decodeUnicodeEscapeSequence(Token& token,
                                   Location& current,
                                   Location end,
                                   unsigned int& unicode);
  bool addError(const std::string& message, Token& token, Location extra = 0);
  bool recoverFromError(TokenType skipUntilToken);
  bool addErrorAndRecover(const std::string& message,
                          Token& token,
                          TokenType skipUntilToken);
  void skipUntilSpace();
  Value& currentValue();
  Char getNextChar();
  void
  getLocationLineAndColumn(Location location, int& line, int& column) const;
  std::string getLocationLineAndColumn(Location location) const;
  void addComment(Location begin, Location end, CommentPlacement placement);
  void skipCommentTokens(Token& token);
  typedef std::stack<Value*> Nodes;
  Nodes nodes_;
  Errors errors_;
  std::string document_;
  Location begin_;
  Location end_;
  Location current_;
  Location lastValueEnd_;
  Value* lastValue_;
  std::string commentsBefore_;
  Features features_;
  bool collectComments_;
};  // Reader
class JSON_API CharReader {
public:
  virtual ~CharReader() {}
  virtual bool parse(
      char const* beginDoc, char const* endDoc,
      Value* root, std::string* errs) = 0;
  class Factory {
  public:
    virtual ~Factory() {}
    virtual CharReader* newCharReader() const = 0;
  };  // Factory
};  // CharReader
class JSON_API CharReaderBuilder : public CharReader::Factory {
public:
  Json::Value settings_;
  CharReaderBuilder();
  virtual ~CharReaderBuilder();
  virtual CharReader* newCharReader() const;
  bool validate(Json::Value* invalid) const;
  Value& operator[](std::string key);
  static void setDefaults(Json::Value* settings);
  static void strictMode(Json::Value* settings);
};
bool JSON_API parseFromStream(
    CharReader::Factory const&,
    std::istream&,
    Value* root, std::string* errs);
JSON_API std::istream& operator>>(std::istream&, Value&);
} // namespace Json
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(pop)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#endif // CPPTL_JSON_READER_H_INCLUDED
#ifndef JSON_WRITER_H_INCLUDED
#define JSON_WRITER_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#endif // if !defined(JSON_IS_AMALGAMATION)
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(push)
#pragma warning(disable : 4251)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
namespace Json {
class Value;
class JSON_API StreamWriter {
protected:
  std::ostream* sout_;  // not owned; will not delete
public:
  StreamWriter();
  virtual ~StreamWriter();
  virtual int write(Value const& root, std::ostream* sout) = 0;
  class JSON_API Factory {
  public:
    virtual ~Factory();
    virtual StreamWriter* newStreamWriter() const = 0;
  };  // Factory
};  // StreamWriter
std::string JSON_API writeString(StreamWriter::Factory const& factory, Value const& root);
class JSON_API StreamWriterBuilder : public StreamWriter::Factory {
public:
  Json::Value settings_;
  StreamWriterBuilder();
  virtual ~StreamWriterBuilder();
  virtual StreamWriter* newStreamWriter() const;
  bool validate(Json::Value* invalid) const;
  Value& operator[](std::string key);
  static void setDefaults(Json::Value* settings);
};
class JSON_API Writer {
public:
  virtual ~Writer();
  virtual std::string write(const Value& root) = 0;
};
class JSON_API FastWriter : public Writer {
public:
  FastWriter();
  virtual ~FastWriter() {}
  void enableYAMLCompatibility();
  void dropNullPlaceholders();
  void omitEndingLineFeed();
public: // overridden from Writer
  virtual std::string write(const Value& root);
private:
  void writeValue(const Value& value);
  std::string document_;
  bool yamlCompatiblityEnabled_;
  bool dropNullPlaceholders_;
  bool omitEndingLineFeed_;
};
class JSON_API StyledWriter : public Writer {
public:
  StyledWriter();
  virtual ~StyledWriter() {}
public: // overridden from Writer
  virtual std::string write(const Value& root);
private:
  void writeValue(const Value& value);
  void writeArrayValue(const Value& value);
  bool isMultineArray(const Value& value);
  void pushValue(const std::string& value);
  void writeIndent();
  void writeWithIndent(const std::string& value);
  void indent();
  void unindent();
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);
  bool hasCommentForValue(const Value& value);
  static std::string normalizeEOL(const std::string& text);
  typedef std::vector<std::string> ChildValues;
  ChildValues childValues_;
  std::string document_;
  std::string indentString_;
  int rightMargin_;
  int indentSize_;
  bool addChildValues_;
};
class JSON_API StyledStreamWriter {
public:
  StyledStreamWriter(std::string indentation = "\t");
  ~StyledStreamWriter() {}
public:
  void write(std::ostream& out, const Value& root);
private:
  void writeValue(const Value& value);
  void writeArrayValue(const Value& value);
  bool isMultineArray(const Value& value);
  void pushValue(const std::string& value);
  void writeIndent();
  void writeWithIndent(const std::string& value);
  void indent();
  void unindent();
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);
  bool hasCommentForValue(const Value& value);
  static std::string normalizeEOL(const std::string& text);
  typedef std::vector<std::string> ChildValues;
  ChildValues childValues_;
  std::ostream* document_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  bool addChildValues_ : 1;
  bool indented_ : 1;
};
#if defined(JSON_HAS_INT64)
std::string JSON_API valueToString(Int value);
std::string JSON_API valueToString(UInt value);
#endif // if defined(JSON_HAS_INT64)
std::string JSON_API valueToString(LargestInt value);
std::string JSON_API valueToString(LargestUInt value);
std::string JSON_API valueToString(double value);
std::string JSON_API valueToString(bool value);
std::string JSON_API valueToQuotedString(const char* value);
JSON_API std::ostream& operator<<(std::ostream&, const Value& root);
} // namespace Json
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(pop)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#endif // JSON_WRITER_H_INCLUDED
#endif // JSON_JSON_H_INCLUDED
#ifndef CPPTL_JSON_ASSERTIONS_H_INCLUDED
#define CPPTL_JSON_ASSERTIONS_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#endif // if !defined(JSON_IS_AMALGAMATION)
#if JSON_USE_EXCEPTION
# define JSON_ASSERT(condition)                                                 {if (!(condition)) {Json::throwLogicError( "assert json failed" );}}
# define JSON_FAIL_MESSAGE(message)                                             {                                                                             std::ostringstream oss; oss << message;                                     Json::throwLogicError(oss.str());                                           abort();                                                                    }
#else // JSON_USE_EXCEPTION
# define JSON_ASSERT(condition) assert(condition)
# define JSON_FAIL_MESSAGE(message)                                             {                                                                             std::ostringstream oss; oss << message;                                     assert(false && oss.str().c_str());                                         abort();                                                                    }
#endif
#define JSON_ASSERT_MESSAGE(condition, message)                                 if (!(condition)) {                                                           JSON_FAIL_MESSAGE(message);                                                 }
#endif // CPPTL_JSON_ASSERTIONS_H_INCLUDED
namespace Json {
// src: PC_PDB_2019 0x1414898f0
StyledStreamWriter::StyledStreamWriter(std::string indentation)
    : document_(NULL), rightMargin_(74), indentation_(indentation),
      addChildValues_() {}
} // namespace Json
}   // namespace ns_Json_StyledStreamWriter_ctor
#pragma pop_macro("CPPTL_AUTOLINK_DLL")
#pragma pop_macro("CPPTL_AUTOLINK_NAME")
#pragma pop_macro("CPPTL_JSON_ASSERTIONS_H_INCLUDED")
#pragma pop_macro("CPPTL_JSON_FEATURES_H_INCLUDED")
#pragma pop_macro("CPPTL_JSON_H_INCLUDED")
#pragma pop_macro("CPPTL_JSON_READER_H_INCLUDED")
#pragma pop_macro("JSONCPP_DEPRECATED")
#pragma pop_macro("JSONCPP_DISABLE_DLL_INTERFACE_WARNING")
#pragma pop_macro("JSON_API")
#pragma pop_macro("JSON_ASSERT")
#pragma pop_macro("JSON_ASSERT_MESSAGE")
#pragma pop_macro("JSON_AUTOLINK_H_INCLUDED")
#pragma pop_macro("JSON_CONFIG_H_INCLUDED")
#pragma pop_macro("JSON_FAIL_MESSAGE")
#pragma pop_macro("JSON_FORWARDS_H_INCLUDED")
#pragma pop_macro("JSON_HAS_INT64")
#pragma pop_macro("JSON_JSON_H_INCLUDED")
#pragma pop_macro("JSON_USE_CPPTL")
#pragma pop_macro("JSON_USE_EXCEPTION")
#pragma pop_macro("JSON_USE_INT64_DOUBLE_CONVERSION")
#pragma pop_macro("JSON_WRITER_H_INCLUDED")

// @f4 0x14148ac20  jsoncpp/src/lib_json/jsoncpp.cpp:2174
#pragma push_macro("CPPTL_AUTOLINK_DLL")
#pragma push_macro("CPPTL_AUTOLINK_NAME")
#pragma push_macro("CPPTL_JSON_ASSERTIONS_H_INCLUDED")
#pragma push_macro("CPPTL_JSON_FEATURES_H_INCLUDED")
#pragma push_macro("CPPTL_JSON_H_INCLUDED")
#pragma push_macro("CPPTL_JSON_READER_H_INCLUDED")
#pragma push_macro("JSONCPP_DEPRECATED")
#pragma push_macro("JSONCPP_DISABLE_DLL_INTERFACE_WARNING")
#pragma push_macro("JSON_API")
#pragma push_macro("JSON_ASSERT")
#pragma push_macro("JSON_ASSERT_MESSAGE")
#pragma push_macro("JSON_ASSERT_UNREACHABLE")
#pragma push_macro("JSON_AUTOLINK_H_INCLUDED")
#pragma push_macro("JSON_CONFIG_H_INCLUDED")
#pragma push_macro("JSON_FAIL_MESSAGE")
#pragma push_macro("JSON_FORWARDS_H_INCLUDED")
#pragma push_macro("JSON_HAS_INT64")
#pragma push_macro("JSON_JSON_H_INCLUDED")
#pragma push_macro("JSON_USE_CPPTL")
#pragma push_macro("JSON_USE_EXCEPTION")
#pragma push_macro("JSON_USE_INT64_DOUBLE_CONVERSION")
#pragma push_macro("JSON_WRITER_H_INCLUDED")
namespace ns_Json_operator_shr {
#define JSON_USE_EXCEPTION 0
#ifndef JSON_JSON_H_INCLUDED
#define JSON_JSON_H_INCLUDED
#ifndef JSON_AUTOLINK_H_INCLUDED
#define JSON_AUTOLINK_H_INCLUDED
#ifndef JSON_CONFIG_H_INCLUDED
#define JSON_CONFIG_H_INCLUDED
#ifndef JSON_USE_EXCEPTION
#define JSON_USE_EXCEPTION 1
#endif
#ifdef JSON_IN_CPPTL
#ifndef JSON_USE_CPPTL
#define JSON_USE_CPPTL 1
#endif
#endif
#ifdef JSON_IN_CPPTL
#define JSON_API CPPTL_API
#elif defined(JSON_DLL_BUILD)
#if defined(_MSC_VER)
#define JSON_API __declspec(dllexport)
#define JSONCPP_DISABLE_DLL_INTERFACE_WARNING
#endif // if defined(_MSC_VER)
#elif defined(JSON_DLL)
#if defined(_MSC_VER)
#define JSON_API __declspec(dllimport)
#define JSONCPP_DISABLE_DLL_INTERFACE_WARNING
#endif // if defined(_MSC_VER)
#endif // ifdef JSON_IN_CPPTL
#if !defined(JSON_API)
#define JSON_API
#endif
#if defined(_MSC_VER) && _MSC_VER <= 1200 // MSVC 6
#define JSON_USE_INT64_DOUBLE_CONVERSION 1
#pragma warning(disable : 4786)
#endif // if defined(_MSC_VER)  &&  _MSC_VER < 1200 // MSVC 6
#if defined(_MSC_VER) && _MSC_VER >= 1500 // MSVC 2008
#define JSONCPP_DEPRECATED(message) __declspec(deprecated(message))
#elif defined(__clang__) && defined(__has_feature)
#if __has_feature(attribute_deprecated_with_message)
#define JSONCPP_DEPRECATED(message)  __attribute__ ((deprecated(message)))
#endif
#elif defined(__GNUC__) &&  (__GNUC__ > 4 || (__GNUC__ == 4 && __GNUC_MINOR__ >= 5))
#define JSONCPP_DEPRECATED(message)  __attribute__ ((deprecated(message)))
#elif defined(__GNUC__) &&  (__GNUC__ > 3 || (__GNUC__ == 3 && __GNUC_MINOR__ >= 1))
#define JSONCPP_DEPRECATED(message)  __attribute__((__deprecated__))
#endif
#if !defined(JSONCPP_DEPRECATED)
#define JSONCPP_DEPRECATED(message)
#endif // if !defined(JSONCPP_DEPRECATED)
namespace Json {
typedef int Int;
typedef unsigned int UInt;
#if defined(JSON_NO_INT64)
typedef int LargestInt;
typedef unsigned int LargestUInt;
#undef JSON_HAS_INT64
#else                 // if defined(JSON_NO_INT64)
#if defined(_MSC_VER) // Microsoft Visual Studio
typedef __int64 Int64;
typedef unsigned __int64 UInt64;
#else                 // if defined(_MSC_VER) // Other platforms, use long long
typedef long long int Int64;
typedef unsigned long long int UInt64;
#endif // if defined(_MSC_VER)
typedef Int64 LargestInt;
typedef UInt64 LargestUInt;
#define JSON_HAS_INT64
#endif // if defined(JSON_NO_INT64)
} // end namespace Json
#endif // JSON_CONFIG_H_INCLUDED
#ifdef JSON_IN_CPPTL
#endif
#if !defined(JSON_NO_AUTOLINK) && !defined(JSON_DLL_BUILD) &&                   !defined(JSON_IN_CPPTL)
#define CPPTL_AUTOLINK_NAME "json"
#undef CPPTL_AUTOLINK_DLL
#ifdef JSON_DLL
#define CPPTL_AUTOLINK_DLL
#endif
#endif
#endif // JSON_AUTOLINK_H_INCLUDED
#ifndef CPPTL_JSON_H_INCLUDED
#define CPPTL_JSON_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#ifndef JSON_FORWARDS_H_INCLUDED
#define JSON_FORWARDS_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#endif // if !defined(JSON_IS_AMALGAMATION)
namespace Json {
class FastWriter;
class StyledWriter;
class Reader;
class Features;
typedef unsigned int ArrayIndex;
class StaticString;
class Path;
class PathArgument;
class Value;
class ValueIteratorBase;
class ValueIterator;
class ValueConstIterator;
} // namespace Json
#endif // JSON_FORWARDS_H_INCLUDED
#endif // if !defined(JSON_IS_AMALGAMATION)
#ifndef JSON_USE_CPPTL_SMALLMAP
#else
#endif
#ifdef JSON_USE_CPPTL
#endif
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(push)
#pragma warning(disable : 4251)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
namespace Json {
class JSON_API Exception;
class JSON_API RuntimeError;
class JSON_API LogicError;

__declspec(noreturn) void throwRuntimeError(std::string const& msg);
void throwLogicError(std::string const& msg);
enum ValueType {
  nullValue = 0, ///< 'null' value
  intValue,      ///< signed integer value
  uintValue,     ///< unsigned integer value
  realValue,     ///< double value
  stringValue,   ///< UTF-8 string value
  booleanValue,  ///< bool value
  arrayValue,    ///< array value (ordered list)
  objectValue    ///< object value (collection of name/value pairs).
};
enum CommentPlacement {
  commentBefore = 0,      ///< a comment placed on the line before a value
  commentAfterOnSameLine, ///< a comment just after a value on the same line
  commentAfter, ///< a comment on the line after a value (only make sense for
  numberOfCommentPlacement
};
class JSON_API StaticString {
public:
  explicit StaticString(const char* czstring) : c_str_(czstring) {}
  operator const char*() const { return c_str_; }
  const char* c_str() const { return c_str_; }
private:
  const char* c_str_;
};
class JSON_API Value {
  friend class ValueIteratorBase;
public:
  typedef std::vector<std::string> Members;
  typedef ValueIterator iterator;
  typedef ValueConstIterator const_iterator;
  typedef Json::UInt UInt;
  typedef Json::Int Int;
#if defined(JSON_HAS_INT64)
  typedef Json::UInt64 UInt64;
  typedef Json::Int64 Int64;
#endif // defined(JSON_HAS_INT64)
  typedef Json::LargestInt LargestInt;
  typedef Json::LargestUInt LargestUInt;
  typedef Json::ArrayIndex ArrayIndex;
  static const Value& null;  ///< We regret this reference to a global instance; prefer the simpler Value().
  static const Value& nullRef;  ///< just a kludge for binary-compatibility; same as null
  static const LargestInt minLargestInt;
  static const LargestInt maxLargestInt;
  static const LargestUInt maxLargestUInt;
  static const Int minInt;
  static const Int maxInt;
  static const UInt maxUInt;
#if defined(JSON_HAS_INT64)
  static const Int64 minInt64;
  static const Int64 maxInt64;
  static const UInt64 maxUInt64;
#endif // defined(JSON_HAS_INT64)
private:
#ifndef JSONCPP_DOC_EXCLUDE_IMPLEMENTATION
  class CZString {
  public:
    enum DuplicationPolicy {
      noDuplication = 0,
      duplicate,
      duplicateOnCopy
    };
    CZString(ArrayIndex index);
    CZString(char const* str, unsigned length, DuplicationPolicy allocate);
    CZString(CZString const& other);
    ~CZString();
    CZString& operator=(CZString other);
    bool operator<(CZString const& other) const;
    bool operator==(CZString const& other) const;
    ArrayIndex index() const;
    char const* data() const;
    unsigned length() const;
    bool isStaticString() const;
  private:
    void swap(CZString& other);
    struct StringStorage {
      DuplicationPolicy policy_: 2;
      unsigned length_: 30; // 1GB max
    };
    char const* cstr_;  // actually, a prefixed string, unless policy is noDup
    union {
      ArrayIndex index_;
      StringStorage storage_;
    };
  };
public:
#ifndef JSON_USE_CPPTL_SMALLMAP
  typedef std::map<CZString, Value> ObjectValues;
#else
  typedef CppTL::SmallMap<CZString, Value> ObjectValues;
#endif // ifndef JSON_USE_CPPTL_SMALLMAP
#endif // ifndef JSONCPP_DOC_EXCLUDE_IMPLEMENTATION
public:
  Value(ValueType type = nullValue);
  Value(Int value);
  Value(UInt value);
#if defined(JSON_HAS_INT64)
  Value(Int64 value);
  Value(UInt64 value);
#endif // if defined(JSON_HAS_INT64)
  Value(double value);
  Value(const char* value); ///< Copy til first 0. (NULL causes to seg-fault.)
  Value(const char* beginValue, const char* endValue); ///< Copy all, incl zeroes.
  Value(const StaticString& value);
  Value(const std::string& value); ///< Copy data() til size(). Embedded zeroes too.
#ifdef JSON_USE_CPPTL
  Value(const CppTL::ConstString& value);
#endif
  Value(bool value);
  Value(const Value& other);
  ~Value();
  Value& operator=(Value other);
  void swap(Value& other);
  void swapPayload(Value& other);
  ValueType type() const;
  bool operator<(const Value& other) const;
  bool operator<=(const Value& other) const;
  bool operator>=(const Value& other) const;
  bool operator>(const Value& other) const;
  bool operator==(const Value& other) const;
  bool operator!=(const Value& other) const;
  int compare(const Value& other) const;
  const char* asCString() const; ///< Embedded zeroes could cause you trouble!
  std::string asString() const; ///< Embedded zeroes are possible.
  bool getString(
      char const** str, char const** end) const;
#ifdef JSON_USE_CPPTL
  CppTL::ConstString asConstString() const;
#endif
  Int asInt() const;
  UInt asUInt() const;
#if defined(JSON_HAS_INT64)
  Int64 asInt64() const;
  UInt64 asUInt64() const;
#endif // if defined(JSON_HAS_INT64)
  LargestInt asLargestInt() const;
  LargestUInt asLargestUInt() const;
  float asFloat() const;
  double asDouble() const;
  bool asBool() const;
  bool isNull() const;
  bool isBool() const;
  bool isInt() const;
  bool isInt64() const;
  bool isUInt() const;
  bool isUInt64() const;
  bool isIntegral() const;
  bool isDouble() const;
  bool isNumeric() const;
  bool isString() const;
  bool isArray() const;
  bool isObject() const;
  bool isConvertibleTo(ValueType other) const;
  ArrayIndex size() const;
  bool empty() const;
  bool operator!() const;
  void clear();
  void resize(ArrayIndex size);
  Value& operator[](ArrayIndex index);
  Value& operator[](int index);
  const Value& operator[](ArrayIndex index) const;
  const Value& operator[](int index) const;
  Value get(ArrayIndex index, const Value& defaultValue) const;
  bool isValidIndex(ArrayIndex index) const;
  Value& append(const Value& value);
  Value& operator[](const char* key);
  const Value& operator[](const char* key) const;
  Value& operator[](const std::string& key);
  const Value& operator[](const std::string& key) const;
  Value& operator[](const StaticString& key);
#ifdef JSON_USE_CPPTL
  Value& operator[](const CppTL::ConstString& key);
  const Value& operator[](const CppTL::ConstString& key) const;
#endif
  Value get(const char* key, const Value& defaultValue) const;
  Value get(const char* key, const char* end, const Value& defaultValue) const;
  Value get(const std::string& key, const Value& defaultValue) const;
#ifdef JSON_USE_CPPTL
  Value get(const CppTL::ConstString& key, const Value& defaultValue) const;
#endif
  Value const* find(char const* key, char const* end) const;
  Value const* demand(char const* key, char const* end);
  Value removeMember(const char* key);
  Value removeMember(const std::string& key);
  bool removeMember(const char* key, Value* removed);
  bool removeMember(std::string const& key, Value* removed);
  bool removeMember(const char* key, const char* end, Value* removed);
  bool removeIndex(ArrayIndex i, Value* removed);
  bool isMember(const char* key) const;
  bool isMember(const std::string& key) const;
  bool isMember(const char* key, const char* end) const;
#ifdef JSON_USE_CPPTL
  bool isMember(const CppTL::ConstString& key) const;
#endif
  Members getMemberNames() const;
  void setComment(const char* comment, CommentPlacement placement);
  void setComment(const char* comment, size_t len, CommentPlacement placement);
  void setComment(const std::string& comment, CommentPlacement placement);
  bool hasComment(CommentPlacement placement) const;
  std::string getComment(CommentPlacement placement) const;
  std::string toStyledString() const;
  const_iterator begin() const;
  const_iterator end() const;
  iterator begin();
  iterator end();
  void setOffsetStart(size_t start);
  void setOffsetLimit(size_t limit);
  size_t getOffsetStart() const;
  size_t getOffsetLimit() const;
private:
  void initBasic(ValueType type, bool allocated = false);
  Value& resolveReference(const char* key);
  Value& resolveReference(const char* key, const char* end);
  struct CommentInfo {
    CommentInfo();
    ~CommentInfo();
    void setComment(const char* text, size_t len);
    char* comment_;
  };
  union ValueHolder {
    LargestInt int_;
    LargestUInt uint_;
    double real_;
    bool bool_;
    char* string_;  // actually ptr to unsigned, followed by str, unless !allocated_
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1; // Notes: if declared as bool, bitfield is useless.
  CommentInfo* comments_;
  size_t start_;
  size_t limit_;
};
class JSON_API PathArgument {
public:
  friend class Path;
  PathArgument();
  PathArgument(ArrayIndex index);
  PathArgument(const char* key);
  PathArgument(const std::string& key);
private:
  enum Kind {
    kindNone = 0,
    kindIndex,
    kindKey
  };
  std::string key_;
  ArrayIndex index_;
  Kind kind_;
};
class JSON_API Path {
public:
  Path(const std::string& path,
       const PathArgument& a1 = PathArgument(),
       const PathArgument& a2 = PathArgument(),
       const PathArgument& a3 = PathArgument(),
       const PathArgument& a4 = PathArgument(),
       const PathArgument& a5 = PathArgument());
  const Value& resolve(const Value& root) const;
  Value resolve(const Value& root, const Value& defaultValue) const;
  Value& make(Value& root) const;
private:
  typedef std::vector<const PathArgument*> InArgs;
  typedef std::vector<PathArgument> Args;
  void makePath(const std::string& path, const InArgs& in);
  void addPathInArg(const std::string& path,
                    const InArgs& in,
                    InArgs::const_iterator& itInArg,
                    PathArgument::Kind kind);
  void invalidPath(const std::string& path, int location);
  Args args_;
};
class JSON_API ValueIteratorBase {
public:
  typedef std::bidirectional_iterator_tag iterator_category;
  typedef unsigned int size_t;
  typedef int difference_type;
  typedef ValueIteratorBase SelfType;
  ValueIteratorBase();
  explicit ValueIteratorBase(const Value::ObjectValues::iterator& current);
  bool operator==(const SelfType& other) const { return isEqual(other); }
  bool operator!=(const SelfType& other) const { return !isEqual(other); }
  difference_type operator-(const SelfType& other) const {
    return other.computeDistance(*this);
  }
  Value key() const;
  UInt index() const;
  std::string name() const;
  JSONCPP_DEPRECATED("Use `key = name();` instead.")
  char const* memberName() const;
  char const* memberName(char const** end) const;
protected:
  Value& deref() const;
  void increment();
  void decrement();
  difference_type computeDistance(const SelfType& other) const;
  bool isEqual(const SelfType& other) const;
  void copy(const SelfType& other);
private:
  Value::ObjectValues::iterator current_;
  bool isNull_;
};
class JSON_API ValueConstIterator : public ValueIteratorBase {
  friend class Value;
public:
  typedef const Value value_type;
  typedef const Value& reference;
  typedef const Value* pointer;
  typedef ValueConstIterator SelfType;
  ValueConstIterator();
private:
  explicit ValueConstIterator(const Value::ObjectValues::iterator& current);
public:
  SelfType& operator=(const ValueIteratorBase& other);
  SelfType operator++(int) {
    SelfType temp(*this);
    ++*this;
    return temp;
  }
  SelfType operator--(int) {
    SelfType temp(*this);
    --*this;
    return temp;
  }
  SelfType& operator--() {
    decrement();
    return *this;
  }
  SelfType& operator++() {
    increment();
    return *this;
  }
  reference operator*() const { return deref(); }
  pointer operator->() const { return &deref(); }
};
class JSON_API ValueIterator : public ValueIteratorBase {
  friend class Value;
public:
  typedef Value value_type;
  typedef unsigned int size_t;
  typedef int difference_type;
  typedef Value& reference;
  typedef Value* pointer;
  typedef ValueIterator SelfType;
  ValueIterator();
  ValueIterator(const ValueConstIterator& other);
  ValueIterator(const ValueIterator& other);
private:
  explicit ValueIterator(const Value::ObjectValues::iterator& current);
public:
  SelfType& operator=(const SelfType& other);
  SelfType operator++(int) {
    SelfType temp(*this);
    ++*this;
    return temp;
  }
  SelfType operator--(int) {
    SelfType temp(*this);
    --*this;
    return temp;
  }
  SelfType& operator--() {
    decrement();
    return *this;
  }
  SelfType& operator++() {
    increment();
    return *this;
  }
  reference operator*() const { return deref(); }
  pointer operator->() const { return &deref(); }
};
} // namespace Json
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(pop)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#endif // CPPTL_JSON_H_INCLUDED
#ifndef CPPTL_JSON_READER_H_INCLUDED
#define CPPTL_JSON_READER_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#ifndef CPPTL_JSON_FEATURES_H_INCLUDED
#define CPPTL_JSON_FEATURES_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#endif // if !defined(JSON_IS_AMALGAMATION)
namespace Json {
class JSON_API Features {
public:
  static Features all();
  static Features strictMode();
  Features();
  bool allowComments_;
  bool strictRoot_;
  bool allowDroppedNullPlaceholders_;
  bool allowNumericKeys_;
};
} // namespace Json
#endif // CPPTL_JSON_FEATURES_H_INCLUDED
#endif // if !defined(JSON_IS_AMALGAMATION)
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(push)
#pragma warning(disable : 4251)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
namespace Json {
class JSON_API Reader {
public:
  typedef char Char;
  typedef const Char* Location;
  struct StructuredError {
    size_t offset_start;
    size_t offset_limit;
    std::string message;
  };
  Reader();
  Reader(const Features& features);
  bool
  parse(const std::string& document, Value& root, bool collectComments = true);
  bool parse(const char* beginDoc,
             const char* endDoc,
             Value& root,
             bool collectComments = true);
  bool parse(std::istream& is, Value& root, bool collectComments = true);
  JSONCPP_DEPRECATED("Use getFormattedErrorMessages() instead.")
  std::string getFormatedErrorMessages() const;
  std::string getFormattedErrorMessages() const;
  std::vector<StructuredError> getStructuredErrors() const;
  bool pushError(const Value& value, const std::string& message);
  bool pushError(const Value& value, const std::string& message, const Value& extra);
  bool good() const;
private:
  enum TokenType {
    tokenEndOfStream = 0,
    tokenObjectBegin,
    tokenObjectEnd,
    tokenArrayBegin,
    tokenArrayEnd,
    tokenString,
    tokenNumber,
    tokenTrue,
    tokenFalse,
    tokenNull,
    tokenArraySeparator,
    tokenMemberSeparator,
    tokenComment,
    tokenError
  };
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };
  typedef std::deque<ErrorInfo> Errors;
  bool readToken(Token& token);
  void skipSpaces();
  bool match(Location pattern, int patternLength);
  bool readComment();
  bool readCStyleComment();
  bool readCppStyleComment();
  bool readString();
  void readNumber();
  bool readValue();
  bool readObject(Token& token);
  bool readArray(Token& token);
  bool decodeNumber(Token& token);
  bool decodeNumber(Token& token, Value& decoded);
  bool decodeString(Token& token);
  bool decodeString(Token& token, std::string& decoded);
  bool decodeDouble(Token& token);
  bool decodeDouble(Token& token, Value& decoded);
  bool decodeUnicodeCodePoint(Token& token,
                              Location& current,
                              Location end,
                              unsigned int& unicode);
  bool decodeUnicodeEscapeSequence(Token& token,
                                   Location& current,
                                   Location end,
                                   unsigned int& unicode);
  bool addError(const std::string& message, Token& token, Location extra = 0);
  bool recoverFromError(TokenType skipUntilToken);
  bool addErrorAndRecover(const std::string& message,
                          Token& token,
                          TokenType skipUntilToken);
  void skipUntilSpace();
  Value& currentValue();
  Char getNextChar();
  void
  getLocationLineAndColumn(Location location, int& line, int& column) const;
  std::string getLocationLineAndColumn(Location location) const;
  void addComment(Location begin, Location end, CommentPlacement placement);
  void skipCommentTokens(Token& token);
  typedef std::stack<Value*> Nodes;
  Nodes nodes_;
  Errors errors_;
  std::string document_;
  Location begin_;
  Location end_;
  Location current_;
  Location lastValueEnd_;
  Value* lastValue_;
  std::string commentsBefore_;
  Features features_;
  bool collectComments_;
};  // Reader
class JSON_API CharReader {
public:
  virtual ~CharReader() {}
  virtual bool parse(
      char const* beginDoc, char const* endDoc,
      Value* root, std::string* errs) = 0;
  class Factory {
  public:
    virtual ~Factory() {}
    virtual CharReader* newCharReader() const = 0;
  };  // Factory
};  // CharReader
class JSON_API CharReaderBuilder : public CharReader::Factory {
public:
  Json::Value settings_;
  CharReaderBuilder();
  virtual ~CharReaderBuilder();
  virtual CharReader* newCharReader() const;
  bool validate(Json::Value* invalid) const;
  Value& operator[](std::string key);
  static void setDefaults(Json::Value* settings);
  static void strictMode(Json::Value* settings);
};
bool JSON_API parseFromStream(
    CharReader::Factory const&,
    std::istream&,
    Value* root, std::string* errs);
JSON_API std::istream& operator>>(std::istream&, Value&);
} // namespace Json
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(pop)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#endif // CPPTL_JSON_READER_H_INCLUDED
#ifndef JSON_WRITER_H_INCLUDED
#define JSON_WRITER_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#endif // if !defined(JSON_IS_AMALGAMATION)
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(push)
#pragma warning(disable : 4251)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
namespace Json {
class Value;
class JSON_API StreamWriter {
protected:
  std::ostream* sout_;  // not owned; will not delete
public:
  StreamWriter();
  virtual ~StreamWriter();
  virtual int write(Value const& root, std::ostream* sout) = 0;
  class JSON_API Factory {
  public:
    virtual ~Factory();
    virtual StreamWriter* newStreamWriter() const = 0;
  };  // Factory
};  // StreamWriter
std::string JSON_API writeString(StreamWriter::Factory const& factory, Value const& root);
class JSON_API StreamWriterBuilder : public StreamWriter::Factory {
public:
  Json::Value settings_;
  StreamWriterBuilder();
  virtual ~StreamWriterBuilder();
  virtual StreamWriter* newStreamWriter() const;
  bool validate(Json::Value* invalid) const;
  Value& operator[](std::string key);
  static void setDefaults(Json::Value* settings);
};
class JSON_API Writer {
public:
  virtual ~Writer();
  virtual std::string write(const Value& root) = 0;
};
class JSON_API FastWriter : public Writer {
public:
  FastWriter();
  virtual ~FastWriter() {}
  void enableYAMLCompatibility();
  void dropNullPlaceholders();
  void omitEndingLineFeed();
public: // overridden from Writer
  virtual std::string write(const Value& root);
private:
  void writeValue(const Value& value);
  std::string document_;
  bool yamlCompatiblityEnabled_;
  bool dropNullPlaceholders_;
  bool omitEndingLineFeed_;
};
class JSON_API StyledWriter : public Writer {
public:
  StyledWriter();
  virtual ~StyledWriter() {}
public: // overridden from Writer
  virtual std::string write(const Value& root);
private:
  void writeValue(const Value& value);
  void writeArrayValue(const Value& value);
  bool isMultineArray(const Value& value);
  void pushValue(const std::string& value);
  void writeIndent();
  void writeWithIndent(const std::string& value);
  void indent();
  void unindent();
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);
  bool hasCommentForValue(const Value& value);
  static std::string normalizeEOL(const std::string& text);
  typedef std::vector<std::string> ChildValues;
  ChildValues childValues_;
  std::string document_;
  std::string indentString_;
  int rightMargin_;
  int indentSize_;
  bool addChildValues_;
};
class JSON_API StyledStreamWriter {
public:
  StyledStreamWriter(std::string indentation = "\t");
  ~StyledStreamWriter() {}
public:
  void write(std::ostream& out, const Value& root);
private:
  void writeValue(const Value& value);
  void writeArrayValue(const Value& value);
  bool isMultineArray(const Value& value);
  void pushValue(const std::string& value);
  void writeIndent();
  void writeWithIndent(const std::string& value);
  void indent();
  void unindent();
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);
  bool hasCommentForValue(const Value& value);
  static std::string normalizeEOL(const std::string& text);
  typedef std::vector<std::string> ChildValues;
  ChildValues childValues_;
  std::ostream* document_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  bool addChildValues_ : 1;
  bool indented_ : 1;
};
#if defined(JSON_HAS_INT64)
std::string JSON_API valueToString(Int value);
std::string JSON_API valueToString(UInt value);
#endif // if defined(JSON_HAS_INT64)
std::string JSON_API valueToString(LargestInt value);
std::string JSON_API valueToString(LargestUInt value);
std::string JSON_API valueToString(double value);
std::string JSON_API valueToString(bool value);
std::string JSON_API valueToQuotedString(const char* value);
JSON_API std::ostream& operator<<(std::ostream&, const Value& root);
} // namespace Json
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(pop)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#endif // JSON_WRITER_H_INCLUDED
#endif // JSON_JSON_H_INCLUDED
#ifndef CPPTL_JSON_ASSERTIONS_H_INCLUDED
#define CPPTL_JSON_ASSERTIONS_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#endif // if !defined(JSON_IS_AMALGAMATION)
#if JSON_USE_EXCEPTION
# define JSON_ASSERT(condition)                                                 {if (!(condition)) {Json::throwLogicError( "assert json failed" );}}
# define JSON_FAIL_MESSAGE(message)                                             {                                                                             std::ostringstream oss; oss << message;                                     Json::throwLogicError(oss.str());                                           abort();                                                                    }
#else // JSON_USE_EXCEPTION
# define JSON_ASSERT(condition) assert(condition)
# define JSON_FAIL_MESSAGE(message)                                             {                                                                             std::ostringstream oss; oss << message;                                     assert(false && oss.str().c_str());                                         abort();                                                                    }
#endif
#define JSON_ASSERT_MESSAGE(condition, message)                                 if (!(condition)) {                                                           JSON_FAIL_MESSAGE(message);                                                 }
#endif // CPPTL_JSON_ASSERTIONS_H_INCLUDED
#define JSON_ASSERT_UNREACHABLE assert(false)

namespace Json {
inline void Value::initBasic(ValueType type, bool allocated) {
  type_ = type;
  allocated_ = allocated;
  comments_ = 0;
  start_ = 0;
  limit_ = 0;
}
inline Value::Value(ValueType type) {
  initBasic(type);
  switch (type) {
  case nullValue:
    break;
  case intValue:
  case uintValue:
    value_.int_ = 0;
    break;
  case realValue:
    value_.real_ = 0.0;
    break;
  case stringValue:
    value_.string_ = 0;
    break;
  case arrayValue:
  case objectValue:
    value_.map_ = new ObjectValues();
    break;
  case booleanValue:
    value_.bool_ = false;
    break;
  default:
    JSON_ASSERT_UNREACHABLE;
  }
}
inline CharReaderBuilder::CharReaderBuilder()
{
  setDefaults(&settings_);
}
inline CharReaderBuilder::~CharReaderBuilder()
{}
// src: PC_PDB_2019 0x14148ac20
std::istream& operator>>(std::istream& sin, Value& root) {
  CharReaderBuilder b;
  std::string errs;
  bool ok = parseFromStream(b, sin, &root, &errs);
  if (!ok) {
    fprintf(stderr,
            "Error from reader: %s",
            errs.c_str());
    throwRuntimeError("reader error");
  }
  return sin;
}
} // namespace Json
}   // namespace ns_Json_operator_shr
#pragma pop_macro("CPPTL_AUTOLINK_DLL")
#pragma pop_macro("CPPTL_AUTOLINK_NAME")
#pragma pop_macro("CPPTL_JSON_ASSERTIONS_H_INCLUDED")
#pragma pop_macro("CPPTL_JSON_FEATURES_H_INCLUDED")
#pragma pop_macro("CPPTL_JSON_H_INCLUDED")
#pragma pop_macro("CPPTL_JSON_READER_H_INCLUDED")
#pragma pop_macro("JSONCPP_DEPRECATED")
#pragma pop_macro("JSONCPP_DISABLE_DLL_INTERFACE_WARNING")
#pragma pop_macro("JSON_API")
#pragma pop_macro("JSON_ASSERT")
#pragma pop_macro("JSON_ASSERT_MESSAGE")
#pragma pop_macro("JSON_ASSERT_UNREACHABLE")
#pragma pop_macro("JSON_AUTOLINK_H_INCLUDED")
#pragma pop_macro("JSON_CONFIG_H_INCLUDED")
#pragma pop_macro("JSON_FAIL_MESSAGE")
#pragma pop_macro("JSON_FORWARDS_H_INCLUDED")
#pragma pop_macro("JSON_HAS_INT64")
#pragma pop_macro("JSON_JSON_H_INCLUDED")
#pragma pop_macro("JSON_USE_CPPTL")
#pragma pop_macro("JSON_USE_EXCEPTION")
#pragma pop_macro("JSON_USE_INT64_DOUBLE_CONVERSION")
#pragma pop_macro("JSON_WRITER_H_INCLUDED")

// @f4 0x141492300  jsoncpp/src/lib_json/jsoncpp.cpp:1748
namespace ns_Json_OurReader_decodeDouble_Value {
// src: PC_PDB_2019 0x141492300
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::decodeDouble)

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };

class Value {
public:
  class CZString {
  public:
    bool operator<(const CZString& other) const;
  private:
    const char* cstr_;
    unsigned int index_;
  };
  typedef std::map<CZString, Value> ObjectValues;
  Value(double value) {
    initBasic(realValue);
    value_.real_ = value;
  }
  ~Value() {
    switch (type_) {
    case stringValue:
      if (allocated_)
        free(value_.string_);
      break;
    case arrayValue:
    case objectValue:
      delete value_.map_;
      break;
    default:
      break;
    }
    if (comments_)
      delete[] comments_;
  }
  Value(const Value& other);
  Value& operator=(Value other);
private:
  void initBasic(ValueType type, bool allocated = false) {
    type_ = type;
    allocated_ = allocated;
    comments_ = 0;
    start_ = 0;
    limit_ = 0;
  }
  class CommentInfo {
  public:
    ~CommentInfo();
    char* comment_;
  };
  union ValueHolder {
    long long int_;
    unsigned long long uint_;
    double real_;
    bool bool_;
    char* string_;
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  CommentInfo* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};

struct OurFeatures {
  bool allowComments_;
  bool strictRoot_;
  bool allowDroppedNullPlaceholders_;
  bool allowNumericKeys_;
  bool allowSingleQuotes_;
  bool failIfExtra_;
  bool rejectDupKeys_;
  bool allowSpecialFloats_;
  int stackLimit_;
};

class OurReader {
public:
  typedef char Char;
  typedef const Char* Location;
  enum TokenType { tokenEndOfStream = 0 };
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };
  bool decodeDouble(Token& token, Value& decoded);
private:
  bool addError(const std::string& message, Token& token, Location extra = 0);
  std::stack<Value*> nodes_;
  std::deque<ErrorInfo> errors_;
  std::string document_;
  Location begin_;
  Location end_;
  Location current_;
  Location lastValueEnd_;
  Value* lastValue_;
  std::string commentsBefore_;
  int stackDepth_;
  const OurFeatures features_;
  bool collectComments_;
};

inline bool OurReader::addError(const std::string& message, Token& token, Location extra) {
  ErrorInfo info;
  info.token_ = token;
  info.message_ = message;
  info.extra_ = extra;
  errors_.push_back(info);
  return false;
}

bool OurReader::decodeDouble(Token& token, Value& decoded) {
  double value = 0;
  const int bufferSize = 32;
  int count;
  int length = int(token.end_ - token.start_);

  if (length < 0) {
    return addError("Unable to parse token length", token);
  }

  char format[] = "%lf";

  if (length <= bufferSize) {
    Char buffer[bufferSize + 1];
    memcpy(buffer, token.start_, length);
    buffer[length] = 0;
    count = sscanf(buffer, format, &value);
  } else {
    std::string buffer(token.start_, token.end_);
    count = sscanf(buffer.c_str(), format, &value);
  }

  if (count != 1)
    return addError("'" + std::string(token.start_, token.end_) +
                        "' is not a number.",
                    token);
  decoded = value;
  return true;
}
}
}   // namespace ns_Json_OurReader_decodeDouble_Value

// @f4 0x141492780  jsoncpp/src/lib_json/jsoncpp.cpp:785
namespace ns_Json_Reader_decodeDouble_Value {
// src: PC_PDB_2019 0x141492780
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (Reader::decodeDouble(Token&, Value&))

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
class Value {
public:
  Value(double value) {
    initBasic(realValue);
    value_.real_ = value;
  }
  Value(const Value& other);
  Value& operator=(Value other);
private:
  void initBasic(ValueType type, bool allocated = false) {
    type_ = type;
    allocated_ = allocated;
    comments_ = 0;
    start_ = 0;
    limit_ = 0;
  }
  union ValueHolder {
    long long int_;
    unsigned long long uint_;
    double real_;
    bool bool_;
    char* string_;
    void* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};

class Reader {
public:
  typedef char Char;
  typedef const Char* Location;
  enum TokenType { tokenEndOfStream = 0 };
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };
  bool decodeDouble(Token& token, Value& decoded);
private:
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };
  typedef std::deque<ErrorInfo> Errors;
  bool addError(const std::string& message, Token& token, Location extra = 0) {
    ErrorInfo info;
    info.token_ = token;
    info.message_ = message;
    info.extra_ = extra;
    errors_.push_back(info);
    return false;
  }
  std::stack<Value*> nodes_;
  Errors errors_;
  std::string document_;
  Location begin_;
  Location end_;
  Location current_;
  Location lastValueEnd_;
  Value* lastValue_;
  std::string commentsBefore_;
  int features_;
  bool collectComments_;
};

bool Reader::decodeDouble(Token& token, Value& decoded) {
  double value = 0;
  const int bufferSize = 32;
  int count;
  int length = int(token.end_ - token.start_);

  if (length < 0) {
    return addError("Unable to parse token length", token);
  }

  char format[] = "%lf";

  if (length <= bufferSize) {
    Char buffer[bufferSize + 1];
    memcpy(buffer, token.start_, length);
    buffer[length] = 0;
    count = sscanf(buffer, format, &value);
  } else {
    std::string buffer(token.start_, token.end_);
    count = sscanf(buffer.c_str(), format, &value);
  }

  if (count != 1)
    return addError("'" + std::string(token.start_, token.end_) +
                        "' is not a number.",
                    token);
  decoded = value;
  return true;
}
}
}   // namespace ns_Json_Reader_decodeDouble_Value

// @f4 0x141493070  jsoncpp/src/lib_json/jsoncpp.cpp:1784
namespace ns_Json_OurReader_decodeString_jsoncpp {
// JsonCpp 1.6.2, amalgamated into jsoncpp.cpp: the parts this function and its callees use.
void FreeDefaultAlignedAllocation(void* memory);

// The engine routes the global delete through its own heap.
inline void __cdecl operator delete(void* memory)
{
    FreeDefaultAlignedAllocation(memory);
}

namespace Json
{
    typedef char Char;

    enum ValueType
    {
        nullValue = 0,
        intValue,
        uintValue,
        realValue,
        stringValue,
        booleanValue,
        arrayValue,
        objectValue
    };

    char* Json_duplicateAndPrefixStringValue(const char* value, unsigned int length);

    // duplicateAndPrefixStringValue
    static inline char* duplicateAndPrefixStringValue(const char* value, unsigned int length)
    {
        return Json_duplicateAndPrefixStringValue(value, length);
    }

    static inline void releaseStringValue(char* value) { free(value); }

    class Value
    {
    public:
        class CommentInfo
        {
        public:
            CommentInfo();
            ~CommentInfo();

            char* comment_;
        };

        class ObjectValues
        {
        public:
            ~ObjectValues();
        };

        Value(ValueType type = nullValue)
        {
            initBasic(type);
        }

        Value(const std::string& value)
        {
            initBasic(stringValue, true);
            value_.string_ = duplicateAndPrefixStringValue(value.data(), static_cast<unsigned>(value.length()));
        }

        Value(double value)
        {
            initBasic(realValue);
            value_.real_ = value;
        }

        ~Value()
        {
            switch (type_)
            {
            case nullValue:
            case intValue:
            case uintValue:
            case realValue:
            case booleanValue:
                break;
            case stringValue:
                if (allocated_)
                    releaseStringValue(value_.string_);
                break;
            case arrayValue:
            case objectValue:
                delete value_.map_;
                break;
            default:
                assert(false);
            }

            if (comments_)
                delete[] comments_;
        }

        Value& operator=(Value other)
        {
            swap(other);
            return *this;
        }

        void swap(Value& other)
        {
            swapPayload(other);
            std::swap(comments_, other.comments_);
            std::swap(start_, other.start_);
            std::swap(limit_, other.limit_);
        }

        void swapPayload(Value& other)
        {
            ValueType temp = type_;
            type_ = other.type_;
            other.type_ = temp;
            std::swap(value_, other.value_);
            int temp2 = allocated_;
            allocated_ = other.allocated_;
            other.allocated_ = temp2 & 0x1;
        }

        void setOffsetStart(ptrdiff_t start) { start_ = start; }
        void setOffsetLimit(ptrdiff_t limit) { limit_ = limit; }

    private:
        void initBasic(ValueType type, bool allocated = false)
        {
            type_ = type;
            allocated_ = allocated;
            comments_ = 0;
            start_ = 0;
            limit_ = 0;
        }

        union ValueHolder
        {
            __int64 int_;
            unsigned __int64 uint_;
            double real_;
            bool bool_;
            char* string_;
            ObjectValues* map_;
        } value_;
        ValueType type_ : 8;
        unsigned int allocated_ : 1;
        CommentInfo* comments_;
        ptrdiff_t start_;
        ptrdiff_t limit_;
    };

    // std::stack<Value*> over std::deque<Value*>. The deque's end() was folded with an
    // identical instantiation, so it is reached through its address placeholder.
    class ValueStack : public std::deque<Value*>
    {
    public:
        iterator std_deque_Json_Value_std_allocator_Json_Value_end();

        Value*& top() { return *(std_deque_Json_Value_std_allocator_Json_Value_end() - 1); }
    };

    class OurReader
    {
    public:
        typedef const Char* Location;

        class Token
        {
        public:
            int type_;
            Location start_;
            Location end_;
        };

        class ErrorInfo
        {
        public:
            Token token_;
            std::string message_;
            Location extra_;
        };

    private:
        bool decodeDouble(Token& token);

        bool decodeDouble(Token& token, Value& decoded)
        {
            double value = 0;
            const int bufferSize = 32;
            int count;
            ptrdiff_t const length = token.end_ - token.start_;

            // Sanity check to avoid buffer overflow exploits.
            if (length < 0)
            {
                return addError("Unable to parse token length", token);
            }
            size_t const ulength = static_cast<size_t>(length);

            // Avoid using a string constant for the format control string given to sscanf.
            char format[] = "%lf";

            if (length <= bufferSize)
            {
                Char buffer[bufferSize + 1];
                memcpy(buffer, token.start_, ulength);
                buffer[length] = 0;
                count = sscanf(buffer, format, &value);
            }
            else
            {
                std::string buffer(token.start_, token.end_);
                count = sscanf(buffer.c_str(), format, &value);
            }

            if (count != 1)
                return addError("'" + std::string(token.start_, token.end_) + "' is not a number.", token);
            decoded = value;
            return true;
        }

        bool decodeString(Token& token);
        bool decodeString(Token& token, std::string& decoded);

        bool addError(const std::string& message, Token& token, Location extra = 0);

        Value& currentValue() { return *(nodes_.top()); }

        ValueStack nodes_;
        std::deque<ErrorInfo> errors_;
        std::string document_;
        Location begin_;
        Location end_;
    };

    // src: PC_PDB_2019 0x141493070
    bool OurReader::decodeString(Token& token)
    {
        std::string decoded_string;
        if (!decodeString(token, decoded_string))
            return false;
        Value decoded(decoded_string);
        currentValue().swapPayload(decoded);
        currentValue().setOffsetStart(token.start_ - begin_);
        currentValue().setOffsetLimit(token.end_ - begin_);
        return true;
    }
}
}   // namespace ns_Json_OurReader_decodeString_jsoncpp

// @f4 0x1414932a0  jsoncpp/src/lib_json/jsoncpp.cpp:1795
namespace ns_Json_OurReader_decodeString_basic_string {
void FreeDefaultAlignedAllocation(void* memory);
void* AllocateDefaultAlignedBytes(size_t size);

// The engine routes the global new and delete through its own heap.
inline void* __cdecl operator new(size_t size)
{
    return AllocateDefaultAlignedBytes(size);
}

inline void __cdecl operator delete(void* memory)
{
    FreeDefaultAlignedAllocation(memory);
}

// JsonCpp 1.6.2, amalgamated into jsoncpp.cpp: the reader parts this function uses.
namespace Json
{
    typedef char Char;
    class Value;

    /// Converts a unicode code-point to UTF-8 (codePointToUTF8, a static helper of the reader part).
    std::string Json_codePointToUTF8(unsigned int cp);

    class OurReader
    {
    public:
        typedef const Char* Location;

    private:
        class Token
        {
        public:
            int type_;
            Location start_;
            Location end_;
        };

        class ErrorInfo
        {
        public:
            Token token_;
            std::string message_;
            Location extra_;
        };

        typedef std::deque<ErrorInfo> Errors;
        typedef std::stack<Value*> Nodes;

        bool decodeString(Token& token, std::string& decoded);

        bool decodeUnicodeCodePoint(Token& token, Location& current, Location end, unsigned int& unicode)
        {
            if (!decodeUnicodeEscapeSequence(token, current, end, unicode))
                return false;
            if (unicode >= 0xD800 && unicode <= 0xDBFF)
            {
                // surrogate pairs
                if (end - current < 6)
                    return addError("additional six characters expected to parse unicode surrogate pair.", token, current);
                unsigned int surrogatePair;
                if (*(current++) == '\\' && *(current++) == 'u')
                {
                    if (decodeUnicodeEscapeSequence(token, current, end, surrogatePair))
                    {
                        unicode = 0x10000 + ((unicode & 0x3FF) << 10) + (surrogatePair & 0x3FF);
                    }
                    else
                        return false;
                }
                else
                    return addError("expecting another \\u token to begin the second half of a unicode surrogate pair", token, current);
            }
            return true;
        }

        bool decodeUnicodeEscapeSequence(Token& token, Location& current, Location end, unsigned int& unicode)
        {
            if (end - current < 4)
                return addError("Bad unicode escape sequence in string: four digits expected.", token, current);
            unicode = 0;
            for (int index = 0; index < 4; ++index)
            {
                Char c = *current++;
                unicode *= 16;
                if (c >= '0' && c <= '9')
                    unicode += c - '0';
                else if (c >= 'a' && c <= 'f')
                    unicode += c - 'a' + 10;
                else if (c >= 'A' && c <= 'F')
                    unicode += c - 'A' + 10;
                else
                    return addError("Bad unicode escape sequence in string: hexadecimal digit expected.", token, current);
            }
            return true;
        }

        bool addError(const std::string& message, Token& token, Location extra = 0)
        {
            ErrorInfo info;
            info.token_ = token;
            info.message_ = message;
            info.extra_ = extra;
            errors_.push_back(info);
            return false;
        }

        Nodes nodes_;
        Errors errors_;
        std::string document_;
        Location begin_;
        Location end_;
    };

    // src: PC_PDB_2019 0x1414932a0
    bool OurReader::decodeString(Token& token, std::string& decoded)
    {
        decoded.reserve(token.end_ - token.start_ - 2);
        Location current = token.start_ + 1; // skip '"'
        Location end = token.end_ - 1;       // do not include '"'
        while (current != end)
        {
            Char c = *current++;
            if (c == '"')
                break;
            else if (c == '\\')
            {
                if (current == end)
                    return addError("Empty escape sequence in string", token, current);
                Char escape = *current++;
                switch (escape)
                {
                case '"':
                    decoded += '"';
                    break;
                case '/':
                    decoded += '/';
                    break;
                case '\\':
                    decoded += '\\';
                    break;
                case 'b':
                    decoded += '\b';
                    break;
                case 'f':
                    decoded += '\f';
                    break;
                case 'n':
                    decoded += '\n';
                    break;
                case 'r':
                    decoded += '\r';
                    break;
                case 't':
                    decoded += '\t';
                    break;
                case 'u':
                {
                    unsigned int unicode;
                    if (!decodeUnicodeCodePoint(token, current, end, unicode))
                        return false;
                    decoded += Json_codePointToUTF8(unicode);
                }
                break;
                default:
                    return addError("Bad escape sequence in string", token, current);
                }
            }
            else
            {
                decoded += c;
            }
        }
        return true;
    }
}
}   // namespace ns_Json_OurReader_decodeString_basic_string

// @f4 0x141493a30  jsoncpp/src/lib_json/jsoncpp.cpp:821
namespace ns_Json_Reader_decodeString_jsoncpp {
// JsonCpp 1.6.2, amalgamated into jsoncpp.cpp: the parts this function and its callees use.
void FreeDefaultAlignedAllocation(void* memory);

// The engine routes the global delete through its own heap.
inline void __cdecl operator delete(void* memory)
{
    FreeDefaultAlignedAllocation(memory);
}

namespace Json
{
    typedef char Char;

    enum ValueType
    {
        nullValue = 0,
        intValue,
        uintValue,
        realValue,
        stringValue,
        booleanValue,
        arrayValue,
        objectValue
    };

    char* Json_duplicateAndPrefixStringValue(const char* value, unsigned int length);

    // duplicateAndPrefixStringValue
    static inline char* duplicateAndPrefixStringValue(const char* value, unsigned int length)
    {
        return Json_duplicateAndPrefixStringValue(value, length);
    }

    static inline void releaseStringValue(char* value) { free(value); }

    class Value
    {
    public:
        class CommentInfo
        {
        public:
            CommentInfo();
            ~CommentInfo();

            char* comment_;
        };

        class ObjectValues
        {
        public:
            ~ObjectValues();
        };

        Value(ValueType type = nullValue)
        {
            initBasic(type);
        }

        Value(const std::string& value)
        {
            initBasic(stringValue, true);
            value_.string_ = duplicateAndPrefixStringValue(value.data(), static_cast<unsigned>(value.length()));
        }

        Value(double value)
        {
            initBasic(realValue);
            value_.real_ = value;
        }

        ~Value()
        {
            switch (type_)
            {
            case nullValue:
            case intValue:
            case uintValue:
            case realValue:
            case booleanValue:
                break;
            case stringValue:
                if (allocated_)
                    releaseStringValue(value_.string_);
                break;
            case arrayValue:
            case objectValue:
                delete value_.map_;
                break;
            default:
                assert(false);
            }

            if (comments_)
                delete[] comments_;
        }

        Value& operator=(Value other)
        {
            swap(other);
            return *this;
        }

        void swap(Value& other)
        {
            swapPayload(other);
            std::swap(comments_, other.comments_);
            std::swap(start_, other.start_);
            std::swap(limit_, other.limit_);
        }

        void swapPayload(Value& other)
        {
            ValueType temp = type_;
            type_ = other.type_;
            other.type_ = temp;
            std::swap(value_, other.value_);
            int temp2 = allocated_;
            allocated_ = other.allocated_;
            other.allocated_ = temp2 & 0x1;
        }

        void setOffsetStart(ptrdiff_t start) { start_ = start; }
        void setOffsetLimit(ptrdiff_t limit) { limit_ = limit; }

    private:
        void initBasic(ValueType type, bool allocated = false)
        {
            type_ = type;
            allocated_ = allocated;
            comments_ = 0;
            start_ = 0;
            limit_ = 0;
        }

        union ValueHolder
        {
            __int64 int_;
            unsigned __int64 uint_;
            double real_;
            bool bool_;
            char* string_;
            ObjectValues* map_;
        } value_;
        ValueType type_ : 8;
        unsigned int allocated_ : 1;
        CommentInfo* comments_;
        ptrdiff_t start_;
        ptrdiff_t limit_;
    };

    // std::stack<Value*> over std::deque<Value*>. The deque's end() was folded with an
    // identical instantiation, so it is reached through its address placeholder.
    class ValueStack : public std::deque<Value*>
    {
    public:
        iterator std_deque_Json_Value_std_allocator_Json_Value_end();

        Value*& top() { return *(std_deque_Json_Value_std_allocator_Json_Value_end() - 1); }
    };

    class Reader
    {
    public:
        typedef const Char* Location;

        class Token
        {
        public:
            int type_;
            Location start_;
            Location end_;
        };

        class ErrorInfo
        {
        public:
            Token token_;
            std::string message_;
            Location extra_;
        };

    private:
        bool decodeDouble(Token& token);

        bool decodeDouble(Token& token, Value& decoded)
        {
            double value = 0;
            const int bufferSize = 32;
            int count;
            ptrdiff_t const length = token.end_ - token.start_;

            // Sanity check to avoid buffer overflow exploits.
            if (length < 0)
            {
                return addError("Unable to parse token length", token);
            }
            size_t const ulength = static_cast<size_t>(length);

            // Avoid using a string constant for the format control string given to sscanf.
            char format[] = "%lf";

            if (length <= bufferSize)
            {
                Char buffer[bufferSize + 1];
                memcpy(buffer, token.start_, ulength);
                buffer[length] = 0;
                count = sscanf(buffer, format, &value);
            }
            else
            {
                std::string buffer(token.start_, token.end_);
                count = sscanf(buffer.c_str(), format, &value);
            }

            if (count != 1)
                return addError("'" + std::string(token.start_, token.end_) + "' is not a number.", token);
            decoded = value;
            return true;
        }

        bool decodeString(Token& token);
        bool decodeString(Token& token, std::string& decoded);

        bool addError(const std::string& message, Token& token, Location extra = 0);

        Value& currentValue() { return *(nodes_.top()); }

        ValueStack nodes_;
        std::deque<ErrorInfo> errors_;
        std::string document_;
        Location begin_;
        Location end_;
    };

    // src: PC_PDB_2019 0x141493a30
    bool Reader::decodeString(Token& token)
    {
        std::string decoded_string;
        if (!decodeString(token, decoded_string))
            return false;
        Value decoded(decoded_string);
        currentValue().swapPayload(decoded);
        currentValue().setOffsetStart(token.start_ - begin_);
        currentValue().setOffsetLimit(token.end_ - begin_);
        return true;
    }
}
}   // namespace ns_Json_Reader_decodeString_jsoncpp

// @f4 0x141493c60  jsoncpp/src/lib_json/jsoncpp.cpp:832
namespace ns_Json_Reader_decodeString_basic_string {
void FreeDefaultAlignedAllocation(void* memory);
void* AllocateDefaultAlignedBytes(size_t size);

// The engine routes the global new and delete through its own heap.
inline void* __cdecl operator new(size_t size)
{
    return AllocateDefaultAlignedBytes(size);
}

inline void __cdecl operator delete(void* memory)
{
    FreeDefaultAlignedAllocation(memory);
}

// JsonCpp 1.6.2, amalgamated into jsoncpp.cpp: the reader parts this function uses.
namespace Json
{
    typedef char Char;
    class Value;

    /// Converts a unicode code-point to UTF-8 (codePointToUTF8, a static helper of the reader part).
    std::string Json_codePointToUTF8(unsigned int cp);

    class Reader
    {
    public:
        typedef const Char* Location;

    private:
        class Token
        {
        public:
            int type_;
            Location start_;
            Location end_;
        };

        class ErrorInfo
        {
        public:
            Token token_;
            std::string message_;
            Location extra_;
        };

        typedef std::deque<ErrorInfo> Errors;
        typedef std::stack<Value*> Nodes;

        bool decodeString(Token& token, std::string& decoded);

        bool decodeUnicodeCodePoint(Token& token, Location& current, Location end, unsigned int& unicode)
        {
            if (!decodeUnicodeEscapeSequence(token, current, end, unicode))
                return false;
            if (unicode >= 0xD800 && unicode <= 0xDBFF)
            {
                // surrogate pairs
                if (end - current < 6)
                    return addError("additional six characters expected to parse unicode surrogate pair.", token, current);
                unsigned int surrogatePair;
                if (*(current++) == '\\' && *(current++) == 'u')
                {
                    if (decodeUnicodeEscapeSequence(token, current, end, surrogatePair))
                    {
                        unicode = 0x10000 + ((unicode & 0x3FF) << 10) + (surrogatePair & 0x3FF);
                    }
                    else
                        return false;
                }
                else
                    return addError("expecting another \\u token to begin the second half of a unicode surrogate pair", token, current);
            }
            return true;
        }

        bool decodeUnicodeEscapeSequence(Token& token, Location& current, Location end, unsigned int& unicode)
        {
            if (end - current < 4)
                return addError("Bad unicode escape sequence in string: four digits expected.", token, current);
            unicode = 0;
            for (int index = 0; index < 4; ++index)
            {
                Char c = *current++;
                unicode *= 16;
                if (c >= '0' && c <= '9')
                    unicode += c - '0';
                else if (c >= 'a' && c <= 'f')
                    unicode += c - 'a' + 10;
                else if (c >= 'A' && c <= 'F')
                    unicode += c - 'A' + 10;
                else
                    return addError("Bad unicode escape sequence in string: hexadecimal digit expected.", token, current);
            }
            return true;
        }

        bool addError(const std::string& message, Token& token, Location extra = 0)
        {
            ErrorInfo info;
            info.token_ = token;
            info.message_ = message;
            info.extra_ = extra;
            errors_.push_back(info);
            return false;
        }

        Nodes nodes_;
        Errors errors_;
        std::string document_;
        Location begin_;
        Location end_;
    };

    // src: PC_PDB_2019 0x141493c60
    bool Reader::decodeString(Token& token, std::string& decoded)
    {
        decoded.reserve(token.end_ - token.start_ - 2);
        Location current = token.start_ + 1; // skip '"'
        Location end = token.end_ - 1;       // do not include '"'
        while (current != end)
        {
            Char c = *current++;
            if (c == '"')
                break;
            else if (c == '\\')
            {
                if (current == end)
                    return addError("Empty escape sequence in string", token, current);
                Char escape = *current++;
                switch (escape)
                {
                case '"':
                    decoded += '"';
                    break;
                case '/':
                    decoded += '/';
                    break;
                case '\\':
                    decoded += '\\';
                    break;
                case 'b':
                    decoded += '\b';
                    break;
                case 'f':
                    decoded += '\f';
                    break;
                case 'n':
                    decoded += '\n';
                    break;
                case 'r':
                    decoded += '\r';
                    break;
                case 't':
                    decoded += '\t';
                    break;
                case 'u':
                {
                    unsigned int unicode;
                    if (!decodeUnicodeCodePoint(token, current, end, unicode))
                        return false;
                    decoded += Json_codePointToUTF8(unicode);
                }
                break;
                default:
                    return addError("Bad escape sequence in string", token, current);
                }
            }
            else
            {
                decoded += c;
            }
        }
        return true;
    }
}
}   // namespace ns_Json_Reader_decodeString_basic_string

// @f4 0x141494ae0  jsoncpp/src/lib_json/jsoncpp.cpp:2483
#pragma push_macro("JSON_ASSERT_MESSAGE")
#pragma push_macro("JSON_FAIL_MESSAGE")
namespace ns_Json_duplicateAndPrefixStringValue {
void FreeDefaultAlignedAllocation(void* memory);

// The engine routes the global delete through its own heap.
inline void __cdecl operator delete(void* memory)
{
    FreeDefaultAlignedAllocation(memory);
}

// JsonCpp with exceptions off (JSON_USE_EXCEPTION 0), amalgamated into jsoncpp.cpp.
#define JSON_FAIL_MESSAGE(message) { std::ostringstream oss; oss << message; assert(false && oss.str().c_str()); abort(); }
#define JSON_ASSERT_MESSAGE(condition, message) if (!(condition)) { JSON_FAIL_MESSAGE(message); }

namespace Json
{
    __declspec(noreturn) void throwRuntimeError(std::string const& msg);

    class Value
    {
    public:
        static const int maxInt = int(static_cast<unsigned int>(-1) / 2);
    };

    // src: PC_PDB_2019 0x141494ae0
    // Json::duplicateAndPrefixStringValue, a static helper; the readers call it by this name.
    // Line numbering of the amalgamated source, which the assertion records.
#line 2477 "src\\lib_json\\jsoncpp.cpp"
    /** Duplicates the specified string value.
     * @param value Pointer to the string to duplicate. Must be zero-terminated if
     *              length is "unknown".
     * @param length Length of the value. if equals to unknown, then it will be
     *               computed using strlen(value).
     * @return Pointer on the duplicate instance of string.
     */
    char* duplicateAndPrefixStringValue(const char* value, unsigned int length)
    {
        // Avoid an integer overflow in the call to malloc below by limiting length
        // to a sane value.
        JSON_ASSERT_MESSAGE(length <= (unsigned)Value::maxInt - sizeof(unsigned) - 1U, "in Json::Value::duplicateAndPrefixStringValue(): length too big for prefixing");
        unsigned actualLength = length + static_cast<unsigned>(sizeof(unsigned)) + 1U;
        char* newString = static_cast<char*>(malloc(actualLength));
        if (newString == 0)
        {
            throwRuntimeError("in Json::Value::duplicateAndPrefixStringValue(): Failed to allocate string value buffer");
        }
        *reinterpret_cast<unsigned*>(newString) = length;
        memcpy(newString + sizeof(unsigned), value, length);
        newString[actualLength - 1U] = 0; // to avoid buffer over-run accidents by users later
        return newString;
    }
}
}   // namespace ns_Json_duplicateAndPrefixStringValue
#pragma pop_macro("JSON_ASSERT_MESSAGE")
#pragma pop_macro("JSON_FAIL_MESSAGE")

// @f4 0x1414964a0  jsoncpp/src/lib_json/jsoncpp.cpp:1982
namespace ns_Json_OurReader_getFormattedErrorMessages {
// src: PC_PDB_2019 0x1414964a0

namespace Json {
class Value;
class Reader {
public:
  typedef char Char;
  typedef const Char* Location;
  enum TokenType { tokenEndOfStream = 0 };
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };
};
class OurReader {
public:
  typedef Reader::Location Location;
  std::string getFormattedErrorMessages() const;
private:
  // OurReader's deque begin/end: identical layout to Reader's; named by address (not in the symbol map)
  class Errors : public std::deque<Reader::ErrorInfo> {
  public:
    __declspec(noalias) const_iterator std_deque_begin_OurReader_jsoncpp_2() const;
    __declspec(noalias) const_iterator std_deque_end() const;
  };
  std::string getLocationLineAndColumn(Location location) const;
  typedef std::stack<Value*> Nodes;
  Nodes nodes_;
  Errors errors_;
};

std::string OurReader::getFormattedErrorMessages() const {
  std::string formattedMessage;
  for (Errors::const_iterator itError = errors_.std_deque_begin_OurReader_jsoncpp_2();
       itError != errors_.std_deque_end();
       ++itError) {
    const Reader::ErrorInfo& error = *itError;
    formattedMessage +=
        "* " + getLocationLineAndColumn(error.token_.start_) + "\n";
    formattedMessage += "  " + error.message_ + "\n";
    if (error.extra_)
      formattedMessage +=
          "See " + getLocationLineAndColumn(error.extra_) + " for detail.\n";
  }
  return formattedMessage;
}
}
}   // namespace ns_Json_OurReader_getFormattedErrorMessages

// @f4 0x141496740  jsoncpp/src/lib_json/jsoncpp.cpp:1024
namespace ns_Json_Reader_getFormattedErrorMessages {
// src: PC_PDB_2019 0x141496740
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (Reader::getFormattedErrorMessages)

namespace Json {
class Value;
class Reader;
class Reader {
public:
  typedef char Char;
  typedef const Char* Location;
  std::string getFormattedErrorMessages() const;
private:
  enum TokenType { tokenEndOfStream = 0 };
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };
  typedef std::deque<ErrorInfo> Errors;
  std::string getLocationLineAndColumn(Location location) const;
  typedef std::stack<Value*> Nodes;
  Nodes nodes_;
  Errors errors_;
  std::string document_;
  Location begin_;
  Location end_;
  Location current_;
  Location lastValueEnd_;
  Value* lastValue_;
  std::string commentsBefore_;
  int features_;
  bool collectComments_;
};

std::string Reader::getFormattedErrorMessages() const {
  std::string formattedMessage;
  for (Errors::const_iterator itError = errors_.begin();
       itError != errors_.end();
       ++itError) {
    const ErrorInfo& error = *itError;
    formattedMessage +=
        "* " + getLocationLineAndColumn(error.token_.start_) + "\n";
    formattedMessage += "  " + error.message_ + "\n";
    if (error.extra_)
      formattedMessage +=
          "See " + getLocationLineAndColumn(error.extra_) + " for detail.\n";
  }
  return formattedMessage;
}
}
}   // namespace ns_Json_Reader_getFormattedErrorMessages

// @f4 0x141496c40  jsoncpp/src/lib_json/jsoncpp.cpp:3557
namespace ns_Json_Value_getMemberNames {
// src: PC_PDB_2019 0x141496c40
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::getMemberNames)

extern wchar_t str_src_lib_json_jsoncpp_cpp[];
extern wchar_t str_false_oss_str_c_str[];
extern void (__cdecl* imp_wassert)(const wchar_t*, const wchar_t*, unsigned int);

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
class Value {
public:
  class CZString {
  public:
    enum DuplicationPolicy { noDuplication = 0, duplicate, duplicateOnCopy };
    bool operator<(const CZString& other) const;
    char const* data() const { return cstr_; }
    unsigned length() const { return storage_.length_; }
  private:
    struct StringStorage {
      DuplicationPolicy policy_ : 2;
      unsigned length_ : 30;
    };
    const char* cstr_;
    union {
      unsigned int index_;
      StringStorage storage_;
    };
  };
  typedef std::vector<std::string> Members;
  typedef std::map<CZString, Value> ObjectValues;
  Members getMemberNames() const;
private:
  union ValueHolder {
    long long int_;
    unsigned long long uint_;
    double real_;
    bool bool_;
    char* string_;
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};

Value::Members Value::getMemberNames() const {
  if (!(type_ == nullValue || type_ == objectValue)) {
    std::ostringstream oss;
    oss << "in Json::Value::getMemberNames(), value must be objectValue";
    imp_wassert(str_false_oss_str_c_str, str_src_lib_json_jsoncpp_cpp, 3560);
    abort();
  }
  if (type_ == nullValue)
    return Value::Members();
  Members members;
  members.reserve(value_.map_->size());
  ObjectValues::const_iterator it = value_.map_->begin();
  ObjectValues::const_iterator itEnd = value_.map_->end();
  for (; it != itEnd; ++it) {
    members.push_back(std::string((*it).first.data(),
                                  (*it).first.length()));
  }
  return members;
}
}
}   // namespace ns_Json_Value_getMemberNames

// @f4 0x141496f50  jsoncpp/src/lib_json/jsoncpp.cpp:1998
namespace ns_Json_OurReader_getStructuredErrors {
// src: PC_PDB_2019 0x141496f50

void operator_delete_BGSAIWorldLocation(void* apMemory);
void std_vector_Tidy_OurReader(void* apVec);
void std_vector_push_back_Json(void* apVec, const void* apVal);

struct SimpleString;
SimpleString* std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(SimpleString* apDst, const SimpleString* apSrc, size_t auiOff, size_t auiCount);

struct SimpleString
{
    union _Bxty
    {
        char _Buf[16];
        char* _Ptr;
        char _Alias[16];
    } _Bx;
    size_t _Mysize;
    size_t _Myres;

    SimpleString()
    {
        _Myres = 15;
        _Mysize = 0;
        _Bx._Buf[0] = '\0';
    }

    ~SimpleString()
    {
        if (_Myres >= 16)
        {
            operator_delete_BGSAIWorldLocation(_Bx._Ptr);
        }
    }

    SimpleString& operator=(const SimpleString& arOther)
    {
        if (this != &arOther)
        {
            std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(this, &arOther, 0, static_cast<size_t>(-1));
        }
        return *this;
    }
};

namespace std
{
    template<class T>
    class allocator
    {
    };

    template<class T, class Alloc = allocator<T> >
    class vector
    {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;

        vector()
        {
            _Myfirst = nullptr;
            _Mylast = nullptr;
            _Myend = nullptr;
        }

        ~vector()
        {
            std_vector_Tidy_OurReader(this);
        }

        void push_back(const T& arVal)
        {
            std_vector_push_back_Json(this, &arVal);
        }
    };
}

namespace Json
{
    class OurReader
    {
    public:
        struct StructuredError
        {
            ptrdiff_t offset_start;
            ptrdiff_t offset_limit;
            SimpleString message;
        };

        struct Token
        {
            int type_;
            const char* start_;
            const char* end_;
        };

        struct ErrorInfo
        {
            Token token_;
            SimpleString message_;
            const char* extra_;
        };

        struct Deque;

        struct ContainerProxy
        {
            const Deque* _Mycont;
        };

        struct DequeIterator
        {
            const ContainerProxy* _Myproxy;
            void* _Mynextiter;
            size_t _Myoff;
        };

        struct Deque
        {
            ContainerProxy* _Myproxy;
            ErrorInfo** _Map;
            size_t _Mapsize;
            size_t _Myoff;
            size_t _Mysize;

            DequeIterator std_deque_begin_OurReader_jsoncpp_2() const;
            DequeIterator std_deque_end() const;
        };

        uint8_t nodes_[0x28];
        Deque errors_;
        SimpleString document_;
        const char* begin_;

        std::vector<StructuredError> getStructuredErrors() const;
    };

    std::vector<OurReader::StructuredError> OurReader::getStructuredErrors() const
    {
        std::vector<StructuredError> allErrors;
        DequeIterator itError = errors_.std_deque_begin_OurReader_jsoncpp_2();
        size_t endOff = errors_.std_deque_end()._Myoff;
        size_t off = itError._Myoff;
        bool notEnd = (off != endOff);
        if (notEnd)
        {
            const ContainerProxy* proxy = itError._Myproxy;
            do
            {
                {
                    const Deque* cont;
                    if (!proxy)
                    {
                        cont = nullptr;
                    }
                    else
                    {
                        cont = proxy->_Mycont;
                    }
                    const ErrorInfo& error = *cont->_Map[(cont->_Mapsize - 1) & off];
                    StructuredError structured;
                    (&structured.offset_start)[0] = error.token_.start_ - begin_;
                    structured.offset_limit = error.token_.end_ - begin_;
                    structured.message = error.message_;
                    allErrors.push_back(structured);
                }
                ++off;
            } while (off != errors_.std_deque_end()._Myoff);
        }
        return allErrors;
    }
}
}   // namespace ns_Json_OurReader_getStructuredErrors

// @f4 0x1414970b0  jsoncpp/src/lib_json/jsoncpp.cpp:1040
namespace ns_Json_Reader_getStructuredErrors {
void FreeDefaultAlignedAllocation(void* memory);

// The engine routes the global delete through its own heap.
inline void __cdecl operator delete(void* memory)
{
    FreeDefaultAlignedAllocation(memory);
}

// JsonCpp, amalgamated into jsoncpp.cpp: the reader parts this function uses.
namespace Json
{
    typedef char Char;
    class Value;

    class Reader
    {
    public:
        typedef const Char* Location;

        struct StructuredError
        {
            size_t offset_start;
            size_t offset_limit;
            std::string message;
        };

        std::vector<StructuredError> getStructuredErrors() const;

    private:
        enum TokenType
        {
            tokenEndOfStream = 0
        };

        class Token
        {
        public:
            TokenType type_;
            Location start_;
            Location end_;
        };

        class ErrorInfo
        {
        public:
            Token token_;
            std::string message_;
            Location extra_;
        };

        typedef std::deque<ErrorInfo> Errors;
        typedef std::stack<Value*> Nodes;

        Nodes nodes_;
        Errors errors_;
        std::string document_;
        Location begin_;
        Location end_;
    };

    // src: PC_PDB_2019 0x1414970b0
    std::vector<Reader::StructuredError> Reader::getStructuredErrors() const
    {
        std::vector<Reader::StructuredError> allErrors;
        for (Errors::const_iterator itError = errors_.begin(); itError != errors_.end(); ++itError)
        {
            const ErrorInfo& error = *itError;
            Reader::StructuredError structured;
            structured.offset_start = error.token_.start_ - begin_;
            structured.offset_limit = error.token_.end_ - begin_;
            structured.message = error.message_;
            allErrors.push_back(structured);
        }
        return allErrors;
    }
}
}   // namespace ns_Json_Reader_getStructuredErrors

// @f4 0x141497590  jsoncpp/src/lib_json/jsoncpp.cpp:5049
extern uint8_t Nil_obj;

void std_Tree_Erase_Tset_traits_basic_string(void*, void*);
void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(void*, const char*, uint64_t);
void std_Tree_Insert_nohint_Tset_traits_basic_string(void*, void*, uint32_t, std::string*, uint8_t);
void operator_delete_BGSAIWorldLocation(void*);

void Json_getValidWriterKeys(std::set<std::string>* valid_keys)
{
    std_Tree_Erase_Tset_traits_basic_string(valid_keys, *(void**)(*(uint64_t*)valid_keys + 8));
    *(uint64_t*)(*(uint64_t*)valid_keys + 8) = *(uint64_t*)valid_keys;
    *(uint64_t*)*(uint64_t*)valid_keys = *(uint64_t*)valid_keys;
    *(uint64_t*)(*(uint64_t*)valid_keys + 0x10) = *(uint64_t*)valid_keys;
    *(uint64_t*)((uint8_t*)valid_keys + 8) = 0;

    {
        std::string key("indentation");
        uint64_t result[2];
        std_Tree_Insert_nohint_Tset_traits_basic_string(valid_keys, result, 0, &key, Nil_obj);
    }
    {
        std::string key("commentStyle");
        uint64_t result[2];
        std_Tree_Insert_nohint_Tset_traits_basic_string(valid_keys, result, 0, &key, Nil_obj);
    }
    {
        std::string key("enableYAMLCompatibility");
        uint64_t result[2];
        std_Tree_Insert_nohint_Tset_traits_basic_string(valid_keys, result, 0, &key, Nil_obj);
    }
    {
        std::string key("dropNullPlaceholders");
        uint64_t result[2];
        std_Tree_Insert_nohint_Tset_traits_basic_string(valid_keys, result, 0, &key, Nil_obj);
    }
}

// @f4 0x1414978f0  jsoncpp/src/lib_json/jsoncpp.cpp:4466
namespace ns_Json_StyledWriter_indent {
namespace Json {

class Writer
{
public:
	virtual ~Writer();
};

class StyledWriter : public Writer
{
public:
	void indent();

private:
	std::vector<std::string> childValues_;
	std::string document_;
	std::string indentString_;
	int rightMargin_;
	int indentSize_;
	bool addChildValues_;
};

}

// src: PC_PDB_2019 0x1414978f0
void Json::StyledWriter::indent()
{
	indentString_ += std::string(indentSize_, ' ');
}
}   // namespace ns_Json_StyledWriter_indent

// @f4 0x141497e90  jsoncpp/src/lib_json/jsoncpp.cpp:3206
namespace ns_Json_Value_isConvertibleTo {
extern "C" __declspec(dllimport) void __cdecl _wassert(
    const wchar_t* expression, const wchar_t* file, unsigned int line);

namespace Json {

enum ValueType {
    nullValue = 0,
    intValue,
    uintValue,
    realValue,
    stringValue,
    booleanValue,
    arrayValue,
    objectValue
};

class ObjectValues {
public:
    void* head_;
    unsigned __int64 size_;

    unsigned __int64 size() const { return size_; }
};

union ValueHolder {
    __int64 int_;
    unsigned __int64 uint_;
    double real_;
    bool bool_;
    char* string_;
    ObjectValues* map_;
};

class Value {
public:
    ValueHolder value_;
    ValueType type_ : 8;
    unsigned int allocated_ : 1;
    void* comments_;
    unsigned __int64 start_;
    unsigned __int64 limit_;

    bool isConvertibleTo(ValueType other) const;
    bool isInt() const;
    bool isUInt() const;
    bool isNumeric() const;
    double asDouble() const;
    std::string asString() const;
};

static_assert(sizeof(Value) == 40, "Json::Value layout");

inline bool InRange(double value, double minimum, double maximum) {
    return value >= minimum && value <= maximum;
}

// src: PC_PDB_2019 0x141497e90
bool Value::isConvertibleTo(ValueType other) const {
    switch (other) {
    case nullValue:
        return (isNumeric() && asDouble() == 0.0) ||
               (type_ == booleanValue && value_.bool_ == false) ||
               (type_ == stringValue && asString() == "") ||
               (type_ == arrayValue && value_.map_->size() == 0) ||
               (type_ == objectValue && value_.map_->size() == 0) ||
               type_ == nullValue;
    case intValue:
        return isInt() ||
               (type_ == realValue && InRange(value_.real_, -2147483648.0, 2147483647.0)) ||
               type_ == booleanValue || type_ == nullValue;
    case uintValue:
        return isUInt() ||
               (type_ == realValue && InRange(value_.real_, 0.0, 4294967295.0)) ||
               type_ == booleanValue || type_ == nullValue;
    case realValue:
        return isNumeric() || type_ == booleanValue || type_ == nullValue;
    case booleanValue:
        return isNumeric() || type_ == booleanValue || type_ == nullValue;
    case stringValue:
        return isNumeric() || type_ == booleanValue || type_ == stringValue ||
               type_ == nullValue;
    case arrayValue:
        return type_ == arrayValue || type_ == nullValue;
    case objectValue:
        return type_ == objectValue || type_ == nullValue;
    }
    _wassert(L"false", L"src\\lib_json\\jsoncpp.cpp", 0xca3);
    return false;
}

}
}   // namespace ns_Json_Value_isConvertibleTo

// @f4 0x141498b10  jsoncpp/src/lib_json/jsoncpp.cpp:3821
namespace ns_Json_Path_makePath {
namespace Json {
class Value;
typedef unsigned int ArrayIndex;
class PathArgument {
public:
  friend class Path;

  PathArgument();
  PathArgument(ArrayIndex index);
  PathArgument(const char *key);
  PathArgument(const std::string &key);

private:
  enum Kind { kindNone = 0, kindIndex, kindKey };
  std::string key_;
  ArrayIndex index_;
  Kind kind_;
};
class Path {
public:
  Path(const std::string &path, const PathArgument &a1 = PathArgument(),
       const PathArgument &a2 = PathArgument(),
       const PathArgument &a3 = PathArgument(),
       const PathArgument &a4 = PathArgument(),
       const PathArgument &a5 = PathArgument());

  const Value &resolve(const Value &root) const;
  Value resolve(const Value &root, const Value &defaultValue) const;

  Value &make(Value &root) const;

private:
  typedef std::vector<const PathArgument *> InArgs;
  typedef std::vector<PathArgument> Args;

  void makePath(const std::string &path, const InArgs &in);
  void addPathInArg(const std::string &path, const InArgs &in,
                    InArgs::const_iterator &itInArg, PathArgument::Kind kind);
  void invalidPath(const std::string &path, int location);

  Args args_;
};
PathArgument::PathArgument() : key_(), index_(), kind_(kindNone) {}

PathArgument::PathArgument(ArrayIndex index)
    : key_(), index_(index), kind_(kindIndex) {}

PathArgument::PathArgument(const char *key)
    : key_(key), index_(), kind_(kindKey) {}

PathArgument::PathArgument(const std::string &key)
    : key_(key.c_str()), index_(), kind_(kindKey) {}

void Path::addPathInArg(const std::string & /*path*/, const InArgs &in,
                        InArgs::const_iterator &itInArg,
                        PathArgument::Kind kind) {
  if (itInArg == in.end()) {
    // Error: missing argument %d
  } else if ((*itInArg)->kind_ != kind) {
    // Error: bad argument type
  } else {
    args_.push_back(**itInArg);
  }
}

void Path::invalidPath(const std::string & /*path*/, int /*location*/) {
  // Error: invalid path.
}

// src: PC_PDB_2019 0x141498b10
void Path::makePath(const std::string &path, const InArgs &in) {
  const char *current = path.c_str();
  const char *end = current + path.length();
  InArgs::const_iterator itInArg = in.begin();
  while (current != end) {
    if (*current == '[') {
      ++current;
      if (*current == '%')
        addPathInArg(path, in, itInArg, PathArgument::kindIndex);
      else {
        ArrayIndex index = 0;
        for (; current != end && *current >= '0' && *current <= '9'; ++current)
          index = index * 10 + ArrayIndex(*current - '0');
        args_.push_back(index);
      }
      if (current == end || *current++ != ']')
        invalidPath(path, int(current - path.c_str()));
    } else if (*current == '%') {
      addPathInArg(path, in, itInArg, PathArgument::kindKey);
      ++current;
    } else if (*current == '.') {
      ++current;
    } else {
      const char *beginName = current;
      while (current != end && !strchr("[.", *current))
        ++current;
      args_.push_back(std::string(beginName, current));
    }
  }
}

} // namespace Json
}   // namespace ns_Json_Path_makePath

// @f4 0x141499340  jsoncpp/src/lib_json/jsoncpp.cpp:5020
namespace ns_Json_StreamWriterBuilder_newStreamWriter {
// src: PC_PDB_2019 0x141499340
// src: jsoncpp 1.6.2 json_writer.cpp, StreamWriterBuilder::newStreamWriter (BuiltStyledStreamWriter ctor inlined)

void* AllocateDefaultAlignedBytes(size_t size);
void FreeDefaultAlignedAllocation(void* p);

inline void* operator new(size_t size) {
  return AllocateDefaultAlignedBytes(size);
}
inline void operator delete(void* p) { FreeDefaultAlignedAllocation(p); }

namespace Json {
class Value;
}
extern const Json::Value* Json_Value_nullRef;

namespace Json {

class Value {
public:
  bool asBool() const;
  std::string asString() const;
  const Value* find(const char* begin, const char* end) const;
  const Value& operator[](const char* key) const {
    const Value* found = find(key, key + strlen(key));
    if (!found)
      return *Json_Value_nullRef;
    return *found;
  }

private:
  char storage_[40];
};

__declspec(noreturn) void throwRuntimeError(const std::string& msg);

class StreamWriter {
public:
  StreamWriter() : sout_(0) {}
  virtual ~StreamWriter() {}
  virtual int write(const Value& root, std::ostream* sout) = 0;

protected:
  std::ostream* sout_;
};

class StreamWriterFactory {
public:
  virtual ~StreamWriterFactory() {}
  virtual StreamWriter* newStreamWriter() const = 0;
};

struct CommentStyle {
  enum Enum { None, Most, All };
};

struct BuiltStyledStreamWriter : public StreamWriter {
  BuiltStyledStreamWriter(const std::string& indentation, CommentStyle::Enum cs, const std::string& colonSymbol,
                          const std::string& nullSymbol, const std::string& endingLineFeedSymbol);
  virtual int write(const Value& root, std::ostream* sout);

private:
  typedef std::vector<std::string> ChildValues;

  ChildValues childValues_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  CommentStyle::Enum cs_;
  std::string colonSymbol_;
  std::string nullSymbol_;
  std::string endingLineFeedSymbol_;
  bool addChildValues_ : 1;
  bool indented_ : 1;
};

inline BuiltStyledStreamWriter::BuiltStyledStreamWriter(const std::string& indentation, CommentStyle::Enum cs,
                                                        const std::string& colonSymbol,
                                                        const std::string& nullSymbol,
                                                        const std::string& endingLineFeedSymbol)
    : rightMargin_(74),
      indentation_(indentation),
      cs_(cs),
      colonSymbol_(colonSymbol),
      nullSymbol_(nullSymbol),
      endingLineFeedSymbol_(endingLineFeedSymbol),
      addChildValues_(false),
      indented_(false) {}

class StreamWriterBuilder : public StreamWriterFactory {
public:
  virtual StreamWriter* newStreamWriter() const;

private:
  Value settings_;
};

StreamWriter* StreamWriterBuilder::newStreamWriter() const {
  std::string indentation = settings_["indentation"].asString();
  std::string cs_str = settings_["commentStyle"].asString();
  bool eyc = settings_["enableYAMLCompatibility"].asBool();
  bool dnp = settings_["dropNullPlaceholders"].asBool();
  CommentStyle::Enum cs = CommentStyle::All;
  if (cs_str == "All") {
    cs = CommentStyle::All;
  } else if (cs_str == "None") {
    cs = CommentStyle::None;
  } else {
    throwRuntimeError("commentStyle must be 'All' or 'None'");
  }
  std::string colonSymbol = " : ";
  if (eyc) {
    colonSymbol = ": ";
  } else if (indentation.empty()) {
    colonSymbol = ":";
  }
  std::string nullSymbol = "null";
  if (dnp) {
    nullSymbol = "";
  }
  std::string endingLineFeedSymbol = "";
  return new BuiltStyledStreamWriter(indentation, cs, colonSymbol, nullSymbol, endingLineFeedSymbol);
}

} // namespace Json
}   // namespace ns_Json_StreamWriterBuilder_newStreamWriter

// @f4 0x14149a040  jsoncpp/src/lib_json/jsoncpp.cpp:2163
namespace ns_Json_parseFromStream {
namespace Json {
class Value;
class CharReader {
public:
    virtual ~CharReader();
    virtual bool parse(const char*, const char*, Value*, std::string*) = 0;
    class Factory {
    public:
        virtual ~Factory();
        virtual CharReader* newCharReader() const = 0;
    };
};

// src: PC_PDB_2019 0x14149a040
bool parseFromStream(const CharReader::Factory& fact, std::istream& sin, Value* root, std::string* errs) {
    std::ostringstream ssin;
    ssin << sin.rdbuf();
    std::string doc = ssin.str();
    const char* begin = doc.data();
    const char* end = begin + doc.size();
    const std::auto_ptr<CharReader> reader(fact.newCharReader());
    return reader->parse(begin, end, root, errs);
}
}
}   // namespace ns_Json_parseFromStream

// @f4 0x14149b190  jsoncpp/src/lib_json/jsoncpp.cpp:1650
namespace ns_Json_OurReader_readArray {
// src: PC_PDB_2019 0x14149b190
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::readArray)

namespace Json {

enum ValueType {
  nullValue = 0,
  intValue,
  uintValue,
  realValue,
  stringValue,
  booleanValue,
  arrayValue,
  objectValue
};

class Value {
public:
  class CZString {
  public:
    CZString(const CZString& other);
    ~CZString();
    bool operator<(const CZString& other) const;
  private:
    char const* cstr_;
    unsigned index_;
  };
  typedef std::map<CZString, Value> ObjectValues;

  __forceinline Value(ValueType type) {
    initBasic(type);
    switch (type) {
    case nullValue:
      break;
    case intValue:
    case uintValue:
      value_.int_ = 0;
      break;
    case realValue:
      value_.real_ = 0.0;
      break;
    case stringValue:
      value_.string_ = 0;
      break;
    case arrayValue:
    case objectValue:
      value_.map_ = new ObjectValues();
      break;
    case booleanValue:
      value_.bool_ = false;
      break;
    }
  }
  __declspec(noalias) ~Value();   // Q14: noalias chosen for the bytes
  Value& operator[](int index);

  void swapPayload(Value& other) {
    ValueType temp = type_;
    type_ = other.type_;
    other.type_ = temp;
    std::swap(value_, other.value_);
    int temp2 = allocated_;
    allocated_ = other.allocated_;
    other.allocated_ = temp2 & 0x1;
  }
  void setOffsetStart(size_t start) { start_ = start; }

private:
  void initBasic(ValueType type, bool allocated = false) {
    type_ = type;
    allocated_ = allocated;
    comments_ = 0;
    start_ = 0;
    limit_ = 0;
  }

  union ValueHolder {
    __int64 int_;
    unsigned __int64 uint_;
    double real_;
    bool bool_;
    char* string_;
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  size_t start_;
  size_t limit_;
};

class OurReader {
public:
  typedef char Char;
  typedef const Char* Location;

  class Token;

private:
  enum TokenType {
    tokenEndOfStream = 0,
    tokenObjectBegin,
    tokenObjectEnd,
    tokenArrayBegin,
    tokenArrayEnd,
    tokenString,
    tokenNumber,
    tokenTrue,
    tokenFalse,
    tokenNull,
    tokenArraySeparator,
    tokenMemberSeparator,
    tokenComment,
    tokenError
  };

public:
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };

private:
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };

  // the deque's end() is folded with another instantiation: named by its address
  class Nodes : public std::deque<Value*> {
  public:
    iterator std_deque_Json_Value_std_allocator_Json_Value_end();
    Value* top() { return *(std_deque_Json_Value_std_allocator_Json_Value_end() - 1); }
  };

  bool readArray(Token& tokenStart);
  __declspec(noalias) bool readToken(Token& token);   // Q14: noalias chosen for the bytes
  bool readValue();
  bool recoverFromError(TokenType skipUntilToken);

  // the inlined copy of recoverFromError in the error path
  __forceinline bool recoverInline(TokenType skipUntilToken) {
    int errorCount = int(errors_.size());
    Token skip;
    for (;;) {
      if (!readToken(skip))
        errors_.resize(errorCount);
      if (skip.type_ == skipUntilToken || skip.type_ == tokenEndOfStream)
        break;
    }
    errors_.resize(errorCount);
    return false;
  }

  bool addError(const std::string& message, Token& token, Location extra = 0) {
    ErrorInfo info;
    info.token_ = token;
    info.message_ = message;
    info.extra_ = extra;
    errors_.push_back(info);
    return false;
  }

  bool addErrorAndRecover(const std::string& message, Token& token, TokenType skipUntilToken) {
    addError(message, token);
    return recoverInline(skipUntilToken);
  }

  void skipSpaces() {
    while (current_ != end_) {
      Char c = *current_;
      if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
        ++current_;
      else
        break;
    }
  }

  Value& currentValue() { return *(nodes_.top()); }

  Nodes nodes_;
  std::deque<ErrorInfo> errors_;
  std::string document_;
  Location begin_;
  Location end_;
  Location current_;
  Location lastValueEnd_;
  Value* lastValue_;
  std::string commentsBefore_;
  int features_;
  bool collectComments_;
};

bool OurReader::readArray(Token& tokenStart) {
  Value init(arrayValue);
  currentValue().swapPayload(init);
  currentValue().setOffsetStart(tokenStart.start_ - begin_);
  skipSpaces();
  if (*current_ == ']') {
    Token endArray;
    readToken(endArray);
    return true;
  }
  int index = 0;
  for (;;) {
    Value& value = currentValue()[index++];
    nodes_.push_back(&value);
    bool ok = readValue();
    nodes_.pop_back();
    if (!ok)
      return recoverFromError(tokenArrayEnd);

    Token token;
    ok = readToken(token);
    while (token.type_ == tokenComment && ok) {
      ok = readToken(token);
    }
    bool badTokenType = (token.type_ != tokenArraySeparator && token.type_ != tokenArrayEnd);
    if (!ok || badTokenType) {
      return addErrorAndRecover("Missing ',' or ']' in array declaration", token, tokenArrayEnd);
    }
    if (token.type_ == tokenArrayEnd)
      break;
  }
  return true;
}

}
}   // namespace ns_Json_OurReader_readArray

// @f4 0x14149b620  jsoncpp/src/lib_json/jsoncpp.cpp:687
namespace ns_Json_Reader_readArray {
// src: PC_PDB_2019 0x14149b620
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (Reader::readArray)

namespace Json {

enum ValueType {
  nullValue = 0,
  intValue,
  uintValue,
  realValue,
  stringValue,
  booleanValue,
  arrayValue,
  objectValue
};

class Value {
public:
  class CZString {
  public:
    CZString(const CZString& other);
    ~CZString();
    bool operator<(const CZString& other) const;
  private:
    char const* cstr_;
    unsigned index_;
  };
  typedef std::map<CZString, Value> ObjectValues;

  __forceinline Value(ValueType type) {
    initBasic(type);
    switch (type) {
    case nullValue:
      break;
    case intValue:
    case uintValue:
      value_.int_ = 0;
      break;
    case realValue:
      value_.real_ = 0.0;
      break;
    case stringValue:
      value_.string_ = 0;
      break;
    case arrayValue:
    case objectValue:
      value_.map_ = new ObjectValues();
      break;
    case booleanValue:
      value_.bool_ = false;
      break;
    }
  }
  __declspec(noalias) ~Value();   // Q14: noalias chosen for the bytes
  Value& operator[](int index);

  void swapPayload(Value& other) {
    ValueType temp = type_;
    type_ = other.type_;
    other.type_ = temp;
    std::swap(value_, other.value_);
    int temp2 = allocated_;
    allocated_ = other.allocated_;
    other.allocated_ = temp2 & 0x1;
  }
  void setOffsetStart(size_t start) { start_ = start; }

private:
  void initBasic(ValueType type, bool allocated = false) {
    type_ = type;
    allocated_ = allocated;
    comments_ = 0;
    start_ = 0;
    limit_ = 0;
  }

  union ValueHolder {
    __int64 int_;
    unsigned __int64 uint_;
    double real_;
    bool bool_;
    char* string_;
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  size_t start_;
  size_t limit_;
};

class Reader {
public:
  typedef char Char;
  typedef const Char* Location;

  class Token;

private:
  enum TokenType {
    tokenEndOfStream = 0,
    tokenObjectBegin,
    tokenObjectEnd,
    tokenArrayBegin,
    tokenArrayEnd,
    tokenString,
    tokenNumber,
    tokenTrue,
    tokenFalse,
    tokenNull,
    tokenArraySeparator,
    tokenMemberSeparator,
    tokenComment,
    tokenError
  };

public:
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };

private:
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };

  // the deque's end() is folded with another instantiation: named by its address
  class Nodes : public std::deque<Value*> {
  public:
    iterator std_deque_Json_Value_std_allocator_Json_Value_end();
    Value* top() { return *(std_deque_Json_Value_std_allocator_Json_Value_end() - 1); }
  };

  bool readArray(Token& tokenStart);
  __declspec(noalias) bool readToken(Token& token);   // Q14: noalias chosen for the bytes
  bool readValue();
  bool recoverFromError(TokenType skipUntilToken);

  // the inlined copy of recoverFromError in the error path
  __forceinline bool recoverInline(TokenType skipUntilToken) {
    int errorCount = int(errors_.size());
    Token skip;
    for (;;) {
      if (!readToken(skip))
        errors_.resize(errorCount);
      if (skip.type_ == skipUntilToken || skip.type_ == tokenEndOfStream)
        break;
    }
    errors_.resize(errorCount);
    return false;
  }

  bool addError(const std::string& message, Token& token, Location extra = 0) {
    ErrorInfo info;
    info.token_ = token;
    info.message_ = message;
    info.extra_ = extra;
    errors_.push_back(info);
    return false;
  }

  bool addErrorAndRecover(const std::string& message, Token& token, TokenType skipUntilToken) {
    addError(message, token);
    return recoverInline(skipUntilToken);
  }

  void skipSpaces() {
    while (current_ != end_) {
      Char c = *current_;
      if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
        ++current_;
      else
        break;
    }
  }

  Value& currentValue() { return *(nodes_.top()); }

  Nodes nodes_;
  std::deque<ErrorInfo> errors_;
  std::string document_;
  Location begin_;
  Location end_;
  Location current_;
  Location lastValueEnd_;
  Value* lastValue_;
  std::string commentsBefore_;
  int features_;
  bool collectComments_;
};

bool Reader::readArray(Token& tokenStart) {
  Value init(arrayValue);
  currentValue().swapPayload(init);
  currentValue().setOffsetStart(tokenStart.start_ - begin_);
  skipSpaces();
  if (*current_ == ']') {
    Token endArray;
    readToken(endArray);
    return true;
  }
  int index = 0;
  for (;;) {
    Value& value = currentValue()[index++];
    nodes_.push_back(&value);
    bool ok = readValue();
    nodes_.pop_back();
    if (!ok)
      return recoverFromError(tokenArrayEnd);

    Token token;
    ok = readToken(token);
    while (token.type_ == tokenComment && ok) {
      ok = readToken(token);
    }
    bool badTokenType = (token.type_ != tokenArraySeparator && token.type_ != tokenArrayEnd);
    if (!ok || badTokenType) {
      return addErrorAndRecover("Missing ',' or ']' in array declaration", token, tokenArrayEnd);
    }
    if (token.type_ == tokenArrayEnd)
      break;
  }
  return true;
}

}
}   // namespace ns_Json_Reader_readArray

// @f4 0x14149c030  jsoncpp/src/lib_json/jsoncpp.cpp:1588
namespace ns_Json_OurReader_readObject {
// src: PC_PDB_2019 0x14149c030
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::readObject)

namespace Json {

enum ValueType {
  nullValue = 0,
  intValue,
  uintValue,
  realValue,
  stringValue,
  booleanValue,
  arrayValue,
  objectValue
};

__declspec(noreturn) void throwRuntimeError(const std::string& msg);

class Value {
public:
  class CZString {
  public:
    CZString(const CZString& other);
    ~CZString();
    bool operator<(const CZString& other) const;
  private:
    char const* cstr_;
    unsigned index_;
  };
  typedef std::map<CZString, Value> ObjectValues;

  __forceinline Value(ValueType type) {
    initBasic(type);
    switch (type) {
    case nullValue:
      break;
    case intValue:
    case uintValue:
      value_.int_ = 0;
      break;
    case realValue:
      value_.real_ = 0.0;
      break;
    case stringValue:
      value_.string_ = 0;
      break;
    case arrayValue:
    case objectValue:
      value_.map_ = new ObjectValues();
      break;
    case booleanValue:
      value_.bool_ = false;
      break;
    }
  }
  __declspec(noalias) ~Value();   // Q14: noalias chosen for the bytes
  Value& operator[](const std::string& key) { return resolveReference(key.data(), key.data() + key.length()); }
  std::string asString() const;
  bool isMember(const char* key, const char* end) const { const Value* value = find(key, end); return value != 0; }
  bool isMember(const std::string& key) const { return isMember(key.data(), key.data() + key.length()); }
  const Value* find(const char* key, const char* end) const;

  void swapPayload(Value& other) {
    ValueType temp = type_;
    type_ = other.type_;
    other.type_ = temp;
    std::swap(value_, other.value_);
    int temp2 = allocated_;
    allocated_ = other.allocated_;
    other.allocated_ = temp2 & 0x1;
  }
  void setOffsetStart(size_t start) { start_ = start; }

private:
  Value& resolveReference(const char* key, const char* end);
  void initBasic(ValueType type, bool allocated = false) {
    type_ = type;
    allocated_ = allocated;
    comments_ = 0;
    start_ = 0;
    limit_ = 0;
  }

  union ValueHolder {
    __int64 int_;
    unsigned __int64 uint_;
    double real_;
    bool bool_;
    char* string_;
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  size_t start_;
  size_t limit_;
};

class OurReader {
public:
  typedef char Char;
  typedef const Char* Location;

  class Token;

private:
  enum TokenType {
    tokenEndOfStream = 0,
    tokenObjectBegin,
    tokenObjectEnd,
    tokenArrayBegin,
    tokenArrayEnd,
    tokenString,
    tokenNumber,
    tokenTrue,
    tokenFalse,
    tokenNull,
    tokenArraySeparator,
    tokenMemberSeparator,
    tokenComment,
    tokenError
  };

public:
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };

private:
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };

  // the deque's end() is folded with another instantiation: named by its address
  class Nodes : public std::deque<Value*> {
  public:
    iterator std_deque_Json_Value_std_allocator_Json_Value_end();
    reference back() { return *(std_deque_Json_Value_std_allocator_Json_Value_end() - 1); }
  };

  bool readObject(Token& tokenStart);
  __declspec(noalias) bool decodeString(Token& token, std::string& decoded);   // Q14: noalias chosen for the bytes
  __declspec(noalias) bool decodeNumber(Token& token, Value& decoded);   // Q14: noalias chosen for the bytes
  __declspec(noalias) bool readToken(Token& token);   // Q14: noalias chosen for the bytes
  bool readValue();
  bool recoverFromError(TokenType skipUntilToken);

  // the inlined copy of recoverFromError in the error path
  __forceinline bool recoverInline(TokenType skipUntilToken) {
    int errorCount = int(errors_.size());
    Token skip;
    for (;;) {
      if (!readToken(skip))
        errors_.resize(errorCount);
      if (skip.type_ == skipUntilToken || skip.type_ == tokenEndOfStream)
        break;
    }
    errors_.resize(errorCount);
    return false;
  }

  __declspec(noalias) bool addError(const std::string& message, Token& token, Location extra = 0);   // Q14: noalias chosen for the bytes

  // the inlined copy of addError
  bool addErrorInline(const std::string& message, Token& token, Location extra = 0) {
    ErrorInfo info;
    info.token_ = token;
    info.message_ = message;
    info.extra_ = extra;
    errors_.push_back(info);
    return false;
  }

  bool addErrorAndRecover(const std::string& message, Token& token, TokenType skipUntilToken) {
    addErrorInline(message, token);
    return recoverInline(skipUntilToken);
  }

  // the copy that calls recoverFromError out of line
  bool addErrorAndRecoverOutOfLine(const std::string& message, Token& token, TokenType skipUntilToken) {
    addError(message, token);
    return recoverFromError(skipUntilToken);
  }

  void skipSpaces() {
    while (current_ != end_) {
      Char c = *current_;
      if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
        ++current_;
      else
        break;
    }
  }

  Value& currentValue() { return *(nodes_.top()); }

  std::stack<Value*, Nodes> nodes_;
  std::deque<ErrorInfo> errors_;
  std::string document_;
  Location begin_;
  Location end_;
  Location current_;
  Location lastValueEnd_;
  Value* lastValue_;
  std::string commentsBefore_;
  int stackDepth_;
  struct Features {
    bool allowComments_;
    bool strictRoot_;
    bool allowDroppedNullPlaceholders_;
    bool allowNumericKeys_;
    bool allowSingleQuotes_;
    bool failIfExtra_;
    bool rejectDupKeys_;
    bool allowSpecialFloats_;
    int stackLimit_;
  } features_;
  bool collectComments_;
};

bool OurReader::readObject(Token& tokenStart) {
  Token tokenName;
  std::string name;
  Value init(objectValue);
  currentValue().swapPayload(init);
  currentValue().setOffsetStart(tokenStart.start_ - begin_);
  while (readToken(tokenName)) {
    bool initialTokenOk = true;
    while (tokenName.type_ == tokenComment && initialTokenOk)
      initialTokenOk = readToken(tokenName);
    if (!initialTokenOk)
      break;
    if (tokenName.type_ == tokenObjectEnd && name.empty())
      return true;
    name = "";
    if (tokenName.type_ == tokenString) {
      if (!decodeString(tokenName, name))
        return recoverFromError(tokenObjectEnd);
    } else if (tokenName.type_ == tokenNumber && features_.allowNumericKeys_) {
      Value numberName(nullValue);
      if (!decodeNumber(tokenName, numberName))
        return recoverFromError(tokenObjectEnd);
      name = numberName.asString();
    } else {
      break;
    }

    Token colon;
    if (!readToken(colon) || colon.type_ != tokenMemberSeparator) {
      return addErrorAndRecover("Missing ':' after object member name", colon, tokenObjectEnd);
    }
    if (name.length() >= (1U << 30))
      throwRuntimeError("keylength >= 2^30");
    const bool duplicate = features_.rejectDupKeys_ && currentValue().isMember(name);   // Q14: local chosen for the bytes
    if (duplicate) {
      std::string msg = "Duplicate key: '" + name + "'";
      return addErrorAndRecover(msg, tokenName, tokenObjectEnd);
    }
    Value& value = currentValue()[name];
    nodes_.push(&value);
    bool ok = readValue();
    nodes_.pop();
    if (!ok)
      return recoverFromError(tokenObjectEnd);

    Token comma;
    if (!readToken(comma) ||
        (comma.type_ != tokenObjectEnd && comma.type_ != tokenArraySeparator &&
         comma.type_ != tokenComment)) {
      return addErrorAndRecoverOutOfLine("Missing ',' or '}' in object declaration", comma, tokenObjectEnd);
    }
    bool finalizeTokenOk = true;
    while (comma.type_ == tokenComment && finalizeTokenOk)
      finalizeTokenOk = readToken(comma);
    if (comma.type_ == tokenObjectEnd)
      return true;
  }
  return addErrorAndRecoverOutOfLine("Missing '}' or object member name", tokenName, tokenObjectEnd);
}

}
}   // namespace ns_Json_OurReader_readObject

// @f4 0x14149c920  jsoncpp/src/lib_json/jsoncpp.cpp:631
namespace ns_Json_Reader_readObject {
// src: PC_PDB_2019 0x14149c920
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (Reader::readObject)

namespace Json {

enum ValueType {
  nullValue = 0,
  intValue,
  uintValue,
  realValue,
  stringValue,
  booleanValue,
  arrayValue,
  objectValue
};

class Value {
public:
  class CZString {
  public:
    CZString(const CZString& other);
    ~CZString();
    bool operator<(const CZString& other) const;
  private:
    char const* cstr_;
    unsigned index_;
  };
  typedef std::map<CZString, Value> ObjectValues;

  __forceinline Value(ValueType type) {
    initBasic(type);
    switch (type) {
    case nullValue:
      break;
    case intValue:
    case uintValue:
      value_.int_ = 0;
      break;
    case realValue:
      value_.real_ = 0.0;
      break;
    case stringValue:
      value_.string_ = 0;
      break;
    case arrayValue:
    case objectValue:
      value_.map_ = new ObjectValues();
      break;
    case booleanValue:
      value_.bool_ = false;
      break;
    }
  }
  __declspec(noalias) ~Value();   // Q14: noalias chosen for the bytes
  Value& operator[](const std::string& key) { return resolveReference(key.data(), key.data() + key.length()); }
  std::string asString() const;

  void swapPayload(Value& other) {
    ValueType temp = type_;
    type_ = other.type_;
    other.type_ = temp;
    std::swap(value_, other.value_);
    int temp2 = allocated_;
    allocated_ = other.allocated_;
    other.allocated_ = temp2 & 0x1;
  }
  void setOffsetStart(size_t start) { start_ = start; }

private:
  Value& resolveReference(const char* key, const char* end);
  void initBasic(ValueType type, bool allocated = false) {
    type_ = type;
    allocated_ = allocated;
    comments_ = 0;
    start_ = 0;
    limit_ = 0;
  }

  union ValueHolder {
    __int64 int_;
    unsigned __int64 uint_;
    double real_;
    bool bool_;
    char* string_;
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  size_t start_;
  size_t limit_;
};

class Reader {
public:
  typedef char Char;
  typedef const Char* Location;

  class Token;

private:
  enum TokenType {
    tokenEndOfStream = 0,
    tokenObjectBegin,
    tokenObjectEnd,
    tokenArrayBegin,
    tokenArrayEnd,
    tokenString,
    tokenNumber,
    tokenTrue,
    tokenFalse,
    tokenNull,
    tokenArraySeparator,
    tokenMemberSeparator,
    tokenComment,
    tokenError
  };

public:
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };

private:
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };

  // the deque's end() is folded with another instantiation: named by its address
  class Nodes : public std::deque<Value*> {
  public:
    iterator std_deque_Json_Value_std_allocator_Json_Value_end();
    Value* top() { return *(std_deque_Json_Value_std_allocator_Json_Value_end() - 1); }
  };

  bool readObject(Token& tokenStart);
  __declspec(noalias) bool decodeString(Token& token, std::string& decoded);   // Q14: noalias chosen for the bytes
  __declspec(noalias) bool decodeNumber(Token& token, Value& decoded);   // Q14: noalias chosen for the bytes
  __declspec(noalias) bool readToken(Token& token);   // Q14: noalias chosen for the bytes
  bool readValue();
  bool recoverFromError(TokenType skipUntilToken);

  // the inlined copy of recoverFromError in the error path
  __forceinline bool recoverInline(TokenType skipUntilToken) {
    int errorCount = int(errors_.size());
    Token skip;
    for (;;) {
      if (!readToken(skip))
        errors_.resize(errorCount);
      if (skip.type_ == skipUntilToken || skip.type_ == tokenEndOfStream)
        break;
    }
    errors_.resize(errorCount);
    return false;
  }

  bool addError(const std::string& message, Token& token, Location extra = 0) {
    ErrorInfo info;
    info.token_ = token;
    info.message_ = message;
    info.extra_ = extra;
    errors_.push_back(info);
    return false;
  }

  bool addErrorAndRecover(const std::string& message, Token& token, TokenType skipUntilToken) {
    addError(message, token);
    return recoverInline(skipUntilToken);
  }

  // the copy that calls recoverFromError out of line
  bool addErrorAndRecoverOutOfLine(const std::string& message, Token& token, TokenType skipUntilToken) {
    addError(message, token);
    return recoverFromError(skipUntilToken);
  }

  void skipSpaces() {
    while (current_ != end_) {
      Char c = *current_;
      if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
        ++current_;
      else
        break;
    }
  }

  Value& currentValue() { return *(nodes_.top()); }

  Nodes nodes_;
  std::deque<ErrorInfo> errors_;
  std::string document_;
  Location begin_;
  Location end_;
  Location current_;
  Location lastValueEnd_;
  Value* lastValue_;
  std::string commentsBefore_;
  struct Features {
    bool allowComments_;
    bool strictRoot_;
    bool allowDroppedNullPlaceholders_;
    bool allowNumericKeys_;
  } features_;
  bool collectComments_;
};

bool Reader::readObject(Token& tokenStart) {
  Token tokenName;
  std::string name;
  Value init(objectValue);
  currentValue().swapPayload(init);
  currentValue().setOffsetStart(tokenStart.start_ - begin_);
  while (readToken(tokenName)) {
    bool initialTokenOk = true;
    while (tokenName.type_ == tokenComment && initialTokenOk)
      initialTokenOk = readToken(tokenName);
    if (!initialTokenOk)
      break;
    if (tokenName.type_ == tokenObjectEnd && name.empty())
      return true;
    name = "";
    if (tokenName.type_ == tokenString) {
      if (!decodeString(tokenName, name))
        return recoverFromError(tokenObjectEnd);
    } else if (tokenName.type_ == tokenNumber && features_.allowNumericKeys_) {
      Value numberName(nullValue);
      if (!decodeNumber(tokenName, numberName))
        return recoverFromError(tokenObjectEnd);
      name = numberName.asString();
    } else {
      break;
    }

    Token colon;
    if (!readToken(colon) || colon.type_ != tokenMemberSeparator) {
      return addErrorAndRecover("Missing ':' after object member name", colon, tokenObjectEnd);
    }
    Value& value = currentValue()[name];
    nodes_.push_back(&value);
    bool ok = readValue();
    nodes_.pop_back();
    if (!ok)
      return recoverFromError(tokenObjectEnd);

    Token comma;
    if (!readToken(comma) ||
        (comma.type_ != tokenObjectEnd && comma.type_ != tokenArraySeparator &&
         comma.type_ != tokenComment)) {
      return addErrorAndRecover("Missing ',' or '}' in object declaration", comma, tokenObjectEnd);
    }
    bool finalizeTokenOk = true;
    while (comma.type_ == tokenComment && finalizeTokenOk)
      finalizeTokenOk = readToken(comma);
    if (comma.type_ == tokenObjectEnd)
      return true;
  }
  return addErrorAndRecoverOutOfLine("Missing '}' or object member name", tokenName, tokenObjectEnd);
}

}
}   // namespace ns_Json_Reader_readObject

// @f4 0x14149d7d0  jsoncpp/src/lib_json/jsoncpp.cpp:1295
#pragma push_macro("JSON_ASSERT_MESSAGE")
#pragma push_macro("JSON_FAIL_MESSAGE")
namespace ns_Json_OurReader_readValue {
void FreeDefaultAlignedAllocation(void* memory);

// The engine routes the global delete through its own heap.
inline void __cdecl operator delete(void* memory)
{
    FreeDefaultAlignedAllocation(memory);
}

// JsonCpp 1.6.2 with exceptions off (JSON_USE_EXCEPTION 0), amalgamated into jsoncpp.cpp.
#define JSON_FAIL_MESSAGE(message) { std::ostringstream oss; oss << message; assert(false && oss.str().c_str()); abort(); }
#define JSON_ASSERT_MESSAGE(condition, message) if (!(condition)) { JSON_FAIL_MESSAGE(message); }

namespace Json
{
    typedef char Char;
    typedef unsigned int ArrayIndex;

    enum CommentPlacement
    {
        commentBefore = 0,
        commentAfterOnSameLine,
        commentAfter,
        numberOfCommentPlacement
    };

    __declspec(noreturn) void throwRuntimeError(std::string const& msg);

    enum ValueType
    {
        nullValue = 0,
        intValue,
        uintValue,
        realValue,
        stringValue,
        booleanValue,
        arrayValue,
        objectValue
    };

    static inline void releaseStringValue(char* value) { free(value); }

    char* Json_duplicateStringValue(const char* value, size_t length);

    // duplicateStringValue
    static inline char* duplicateStringValue(const char* value, size_t length)
    {
        return Json_duplicateStringValue(value, length);
    }

    class Value
    {
    public:
        class CZString
        {
        public:
            enum DuplicationPolicy
            {
                noDuplication = 0,
                duplicate,
                duplicateOnCopy
            };

            CZString(ArrayIndex index) : cstr_(0), index_(index) {}
            CZString(char const* str, unsigned length, DuplicationPolicy allocate) : cstr_(str)
            {
                // allocate != duplicate
                storage_.policy_ = static_cast<DuplicationPolicy>(allocate & 0x3);
                storage_.length_ = length & 0x3FFFFFFF;
            }
            CZString(const CZString& other)
                : cstr_(other.storage_.policy_ != noDuplication && other.cstr_ != 0
                            ? duplicateStringValue(other.cstr_, other.storage_.length_)
                            : other.cstr_)
            {
                storage_.policy_ = (other.cstr_
                    ? (static_cast<DuplicationPolicy>(other.storage_.policy_) == noDuplication ? noDuplication : duplicate)
                    : static_cast<DuplicationPolicy>(other.storage_.policy_));
                storage_.length_ = other.storage_.length_;
            }
            ~CZString()
            {
                if (cstr_ && storage_.policy_ == duplicate)
                    releaseStringValue(const_cast<char*>(cstr_));
            }
            CZString& operator=(CZString other);

            bool operator==(const CZString& other) const
            {
                if (!cstr_)
                    return index_ == other.index_;
                unsigned this_len = this->storage_.length_;
                unsigned other_len = other.storage_.length_;
                if (this_len != other_len)
                    return false;
                int comp = memcmp(this->cstr_, other.cstr_, this_len);
                return comp == 0;
            }

            bool operator<(const CZString& other) const
            {
                if (!cstr_)
                    return index_ < other.index_;
                unsigned this_len = this->storage_.length_;
                unsigned other_len = other.storage_.length_;
                unsigned min_len = std::min(this_len, other_len);
                int comp = memcmp(this->cstr_, other.cstr_, min_len);
                if (comp < 0)
                    return true;
                if (comp > 0)
                    return false;
                return (this_len < other_len);
            }

        private:
            struct StringStorage
            {
                DuplicationPolicy policy_ : 2;
                unsigned length_ : 30;
            };

            const char* cstr_;
            union
            {
                ArrayIndex index_;
                StringStorage storage_;
            };
        };

        typedef std::map<CZString, Value> ObjectValues;

        class CommentInfo
        {
        public:
            CommentInfo();
            ~CommentInfo();

            char* comment_;
        };

        Value(ValueType type = nullValue)
        {
            initBasic(type);
            switch (type)
            {
            case nullValue:
                break;
            case intValue:
            case uintValue:
                value_.int_ = 0;
                break;
            case realValue:
                value_.real_ = 0.0;
                break;
            case stringValue:
                value_.string_ = 0;
                break;
            case arrayValue:
            case objectValue:
                value_.map_ = new ObjectValues();
                break;
            case booleanValue:
                value_.bool_ = false;
                break;
            default:
                assert(false);
            }
        }
        Value(bool value)
        {
            initBasic(booleanValue);
            value_.bool_ = value;
        }
        Value(const Value& other);
        ~Value()
        {
            switch (type_)
            {
            case nullValue:
            case intValue:
            case uintValue:
            case realValue:
            case booleanValue:
                break;
            case stringValue:
                if (allocated_)
                    releaseStringValue(value_.string_);
                break;
            case arrayValue:
            case objectValue:
                delete value_.map_;
                break;
            default:
                assert(false);
            }

            if (comments_)
                delete[] comments_;
        }

        Value& operator=(Value other);

        void swapPayload(Value& other)
        {
            ValueType temp = type_;
            type_ = other.type_;
            other.type_ = temp;
            std::swap(value_, other.value_);
            int temp2 = allocated_;
            allocated_ = other.allocated_;
            other.allocated_ = temp2 & 0x1;
        }

        void setComment(const char* comment, size_t len, CommentPlacement placement);
        /// Comments must be //... or /* ... */
        void setComment(const std::string& comment, CommentPlacement placement)
        {
            setComment(comment.c_str(), comment.length(), placement);
        }

        void setOffsetStart(ptrdiff_t start) { start_ = start; }
        void setOffsetLimit(ptrdiff_t limit) { limit_ = limit; }

    private:
        void initBasic(ValueType type, bool allocated = false)
        {
            type_ = type;
            allocated_ = allocated;
            comments_ = 0;
            start_ = 0;
            limit_ = 0;
        }

    private:
        union ValueHolder
        {
            __int64 int_;
            unsigned __int64 uint_;
            double real_;
            bool bool_;
            char* string_;
            ObjectValues* map_;
        } value_;
        ValueType type_ : 8;
        unsigned int allocated_ : 1;
        CommentInfo* comments_;
        ptrdiff_t start_;
        ptrdiff_t limit_;
    };
}

namespace Json
{
    class OurFeatures
    {
    public:
        bool allowComments_;
        bool strictRoot_;
        bool allowDroppedNullPlaceholders_;
        bool allowNumericKeys_;
        bool allowSingleQuotes_;
        bool failIfExtra_;
        bool rejectDupKeys_;
        int stackLimit_;
    };

    class OurReader
    {
    public:
        typedef const Char* Location;

    private:
        enum TokenType
        {
            tokenEndOfStream = 0,
            tokenObjectBegin,
            tokenObjectEnd,
            tokenArrayBegin,
            tokenArrayEnd,
            tokenString,
            tokenNumber,
            tokenTrue,
            tokenFalse,
            tokenNull,
            tokenArraySeparator,
            tokenMemberSeparator,
            tokenComment,
            tokenError
        };

        class Token
        {
        public:
            TokenType type_;
            Location start_;
            Location end_;
        };

        class ErrorInfo
        {
        public:
            Token token_;
            std::string message_;
            Location extra_;
        };

        typedef std::deque<ErrorInfo> Errors;
        typedef std::stack<Value*> Nodes;

        bool readValue();
        void skipCommentTokens(Token& token);
        bool readObject(Token& token);
        bool readArray(Token& token);
        bool decodeNumber(Token& token);
        bool decodeString(Token& token);

        bool addError(const std::string& message, Token& token, Location extra = 0)
        {
            ErrorInfo info;
            info.token_ = token;
            info.message_ = message;
            info.extra_ = extra;
            errors_.push_back(info);
            return false;
        }

        Value& currentValue();

        Nodes nodes_;
        Errors errors_;
        std::string document_;
        Location begin_;
        Location end_;
        Location current_;
        Location lastValueEnd_;
        Value* lastValue_;
        std::string commentsBefore_;
        int stackDepth_;
        OurFeatures const features_;
        bool collectComments_;
    };

    // src: PC_PDB_2019 0x14149d7d0
    bool OurReader::readValue()
    {
        if (stackDepth_ >= features_.stackLimit_)
            throwRuntimeError("Exceeded stackLimit in readValue().");
        ++stackDepth_;

        Token token;
        skipCommentTokens(token);
        bool successful = true;

        if (collectComments_ && !commentsBefore_.empty())
        {
            currentValue().setComment(commentsBefore_, commentBefore);
            commentsBefore_ = "";
        }

        switch (token.type_)
        {
        case tokenObjectBegin:
            successful = readObject(token);
            currentValue().setOffsetLimit(current_ - begin_);
            break;
        case tokenArrayBegin:
            successful = readArray(token);
            currentValue().setOffsetLimit(current_ - begin_);
            break;
        case tokenNumber:
            successful = decodeNumber(token);
            break;
        case tokenString:
            successful = decodeString(token);
            break;
        case tokenTrue:
        {
            Value v(true);
            currentValue().swapPayload(v);
            currentValue().setOffsetStart(token.start_ - begin_);
            currentValue().setOffsetLimit(token.end_ - begin_);
        }
        break;
        case tokenFalse:
        {
            Value v(false);
            currentValue().swapPayload(v);
            currentValue().setOffsetStart(token.start_ - begin_);
            currentValue().setOffsetLimit(token.end_ - begin_);
        }
        break;
        case tokenNull:
        {
            Value v;
            currentValue().swapPayload(v);
            currentValue().setOffsetStart(token.start_ - begin_);
            currentValue().setOffsetLimit(token.end_ - begin_);
        }
        break;
        case tokenArraySeparator:
        case tokenObjectEnd:
        case tokenArrayEnd:
            if (features_.allowDroppedNullPlaceholders_)
            {
                // "Un-read" the current token and mark the current value as a null
                // token.
                current_--;
                Value v;
                currentValue().swapPayload(v);
                currentValue().setOffsetStart(current_ - begin_ - 1);
                currentValue().setOffsetLimit(current_ - begin_);
                break;
            } // Else, fall through...
        default:
            currentValue().setOffsetStart(token.start_ - begin_);
            currentValue().setOffsetLimit(token.end_ - begin_);
            return addError("Syntax error: value, object or array expected.", token);
        }

        if (collectComments_)
        {
            lastValueEnd_ = current_;
            lastValue_ = &currentValue();
        }

        --stackDepth_;
        return successful;
    }
}
}   // namespace ns_Json_OurReader_readValue
#pragma pop_macro("JSON_ASSERT_MESSAGE")
#pragma pop_macro("JSON_FAIL_MESSAGE")

// @f4 0x14149dd20  jsoncpp/src/lib_json/jsoncpp.cpp:332
#pragma push_macro("JSON_ASSERT_MESSAGE")
#pragma push_macro("JSON_FAIL_MESSAGE")
namespace ns_Json_Reader_readValue {
void FreeDefaultAlignedAllocation(void* memory);

// The engine routes the global delete through its own heap.
inline void __cdecl operator delete(void* memory)
{
    FreeDefaultAlignedAllocation(memory);
}

// JsonCpp 1.6.2 with exceptions off (JSON_USE_EXCEPTION 0), amalgamated into jsoncpp.cpp.
#define JSON_FAIL_MESSAGE(message) { std::ostringstream oss; oss << message; assert(false && oss.str().c_str()); abort(); }
#define JSON_ASSERT_MESSAGE(condition, message) if (!(condition)) { JSON_FAIL_MESSAGE(message); }

namespace Json
{
    typedef char Char;
    typedef unsigned int ArrayIndex;

    enum CommentPlacement
    {
        commentBefore = 0,
        commentAfterOnSameLine,
        commentAfter,
        numberOfCommentPlacement
    };

    __declspec(noreturn) void throwRuntimeError(std::string const& msg);

    enum ValueType
    {
        nullValue = 0,
        intValue,
        uintValue,
        realValue,
        stringValue,
        booleanValue,
        arrayValue,
        objectValue
    };

    static inline void releaseStringValue(char* value) { free(value); }

    char* Json_duplicateStringValue(const char* value, size_t length);

    // duplicateStringValue
    static inline char* duplicateStringValue(const char* value, size_t length)
    {
        return Json_duplicateStringValue(value, length);
    }

    class Value
    {
    public:
        class CZString
        {
        public:
            enum DuplicationPolicy
            {
                noDuplication = 0,
                duplicate,
                duplicateOnCopy
            };

            CZString(ArrayIndex index) : cstr_(0), index_(index) {}
            CZString(char const* str, unsigned length, DuplicationPolicy allocate) : cstr_(str)
            {
                // allocate != duplicate
                storage_.policy_ = static_cast<DuplicationPolicy>(allocate & 0x3);
                storage_.length_ = length & 0x3FFFFFFF;
            }
            CZString(const CZString& other)
                : cstr_(other.storage_.policy_ != noDuplication && other.cstr_ != 0
                            ? duplicateStringValue(other.cstr_, other.storage_.length_)
                            : other.cstr_)
            {
                storage_.policy_ = (other.cstr_
                    ? (static_cast<DuplicationPolicy>(other.storage_.policy_) == noDuplication ? noDuplication : duplicate)
                    : static_cast<DuplicationPolicy>(other.storage_.policy_));
                storage_.length_ = other.storage_.length_;
            }
            ~CZString()
            {
                if (cstr_ && storage_.policy_ == duplicate)
                    releaseStringValue(const_cast<char*>(cstr_));
            }
            CZString& operator=(CZString other);

            bool operator==(const CZString& other) const
            {
                if (!cstr_)
                    return index_ == other.index_;
                unsigned this_len = this->storage_.length_;
                unsigned other_len = other.storage_.length_;
                if (this_len != other_len)
                    return false;
                int comp = memcmp(this->cstr_, other.cstr_, this_len);
                return comp == 0;
            }

            bool operator<(const CZString& other) const
            {
                if (!cstr_)
                    return index_ < other.index_;
                unsigned this_len = this->storage_.length_;
                unsigned other_len = other.storage_.length_;
                unsigned min_len = std::min(this_len, other_len);
                int comp = memcmp(this->cstr_, other.cstr_, min_len);
                if (comp < 0)
                    return true;
                if (comp > 0)
                    return false;
                return (this_len < other_len);
            }

        private:
            struct StringStorage
            {
                DuplicationPolicy policy_ : 2;
                unsigned length_ : 30;
            };

            const char* cstr_;
            union
            {
                ArrayIndex index_;
                StringStorage storage_;
            };
        };

        typedef std::map<CZString, Value> ObjectValues;

        class CommentInfo
        {
        public:
            CommentInfo();
            ~CommentInfo();

            char* comment_;
        };

        Value(ValueType type = nullValue)
        {
            initBasic(type);
            switch (type)
            {
            case nullValue:
                break;
            case intValue:
            case uintValue:
                value_.int_ = 0;
                break;
            case realValue:
                value_.real_ = 0.0;
                break;
            case stringValue:
                value_.string_ = 0;
                break;
            case arrayValue:
            case objectValue:
                value_.map_ = new ObjectValues();
                break;
            case booleanValue:
                value_.bool_ = false;
                break;
            default:
                assert(false);
            }
        }
        Value(bool value)
        {
            initBasic(booleanValue);
            value_.bool_ = value;
        }
        Value(const Value& other);
        ~Value()
        {
            switch (type_)
            {
            case nullValue:
            case intValue:
            case uintValue:
            case realValue:
            case booleanValue:
                break;
            case stringValue:
                if (allocated_)
                    releaseStringValue(value_.string_);
                break;
            case arrayValue:
            case objectValue:
                delete value_.map_;
                break;
            default:
                assert(false);
            }

            if (comments_)
                delete[] comments_;
        }

        Value& operator=(Value other);

        void swapPayload(Value& other)
        {
            ValueType temp = type_;
            type_ = other.type_;
            other.type_ = temp;
            std::swap(value_, other.value_);
            int temp2 = allocated_;
            allocated_ = other.allocated_;
            other.allocated_ = temp2 & 0x1;
        }

        void setComment(const char* comment, size_t len, CommentPlacement placement);
        /// Comments must be //... or /* ... */
        void setComment(const std::string& comment, CommentPlacement placement)
        {
            setComment(comment.c_str(), comment.length(), placement);
        }

        void setOffsetStart(ptrdiff_t start) { start_ = start; }
        void setOffsetLimit(ptrdiff_t limit) { limit_ = limit; }

    private:
        void initBasic(ValueType type, bool allocated = false)
        {
            type_ = type;
            allocated_ = allocated;
            comments_ = 0;
            start_ = 0;
            limit_ = 0;
        }

    private:
        union ValueHolder
        {
            __int64 int_;
            unsigned __int64 uint_;
            double real_;
            bool bool_;
            char* string_;
            ObjectValues* map_;
        } value_;
        ValueType type_ : 8;
        unsigned int allocated_ : 1;
        CommentInfo* comments_;
        ptrdiff_t start_;
        ptrdiff_t limit_;
    };
}

// stackDepth_g, a static of the reader part: "static int stackDepth_g = 0; // see readValue()"
extern int stackDepth_g;

namespace Json
{
    static int const stackLimit_g = 1000; // see readValue()

    class Features
    {
    public:
        bool allowComments_;
        bool strictRoot_;
        bool allowDroppedNullPlaceholders_;
        bool allowNumericKeys_;
    };

    class Reader
    {
    public:
        typedef const Char* Location;

    private:
        enum TokenType
        {
            tokenEndOfStream = 0,
            tokenObjectBegin,
            tokenObjectEnd,
            tokenArrayBegin,
            tokenArrayEnd,
            tokenString,
            tokenNumber,
            tokenTrue,
            tokenFalse,
            tokenNull,
            tokenArraySeparator,
            tokenMemberSeparator,
            tokenComment,
            tokenError
        };

        class Token
        {
        public:
            TokenType type_;
            Location start_;
            Location end_;
        };

        class ErrorInfo
        {
        public:
            Token token_;
            std::string message_;
            Location extra_;
        };

        typedef std::deque<ErrorInfo> Errors;
        typedef std::stack<Value*> Nodes;

        bool readValue();
        void skipCommentTokens(Token& token);
        bool readObject(Token& token);
        bool readArray(Token& token);
        bool decodeNumber(Token& token);
        bool decodeString(Token& token);

        bool addError(const std::string& message, Token& token, Location extra = 0)
        {
            ErrorInfo info;
            info.token_ = token;
            info.message_ = message;
            info.extra_ = extra;
            errors_.push_back(info);
            return false;
        }

        Value& currentValue();

        Nodes nodes_;
        Errors errors_;
        std::string document_;
        Location begin_;
        Location end_;
        Location current_;
        Location lastValueEnd_;
        Value* lastValue_;
        std::string commentsBefore_;
        Features features_;
        bool collectComments_;
    };

    // src: PC_PDB_2019 0x14149dd20
    bool Reader::readValue()
    {
        // This is a non-reentrant way to support a stackLimit. Terrible!
        // But this deprecated class has a security problem: Bad input can
        // cause a seg-fault. This seems like a fair, binary-compatible way
        // to prevent the problem.
        if (stackDepth_g >= stackLimit_g)
            throwRuntimeError("Exceeded stackLimit in readValue().");
        ++stackDepth_g;

        Token token;
        skipCommentTokens(token);
        bool successful = true;

        if (collectComments_ && !commentsBefore_.empty())
        {
            currentValue().setComment(commentsBefore_, commentBefore);
            commentsBefore_ = "";
        }

        switch (token.type_)
        {
        case tokenObjectBegin:
            successful = readObject(token);
            currentValue().setOffsetLimit(current_ - begin_);
            break;
        case tokenArrayBegin:
            successful = readArray(token);
            currentValue().setOffsetLimit(current_ - begin_);
            break;
        case tokenNumber:
            successful = decodeNumber(token);
            break;
        case tokenString:
            successful = decodeString(token);
            break;
        case tokenTrue:
        {
            Value v(true);
            currentValue().swapPayload(v);
            currentValue().setOffsetStart(token.start_ - begin_);
            currentValue().setOffsetLimit(token.end_ - begin_);
        }
        break;
        case tokenFalse:
        {
            Value v(false);
            currentValue().swapPayload(v);
            currentValue().setOffsetStart(token.start_ - begin_);
            currentValue().setOffsetLimit(token.end_ - begin_);
        }
        break;
        case tokenNull:
        {
            Value v;
            currentValue().swapPayload(v);
            currentValue().setOffsetStart(token.start_ - begin_);
            currentValue().setOffsetLimit(token.end_ - begin_);
        }
        break;
        case tokenArraySeparator:
        case tokenObjectEnd:
        case tokenArrayEnd:
            if (features_.allowDroppedNullPlaceholders_)
            {
                // "Un-read" the current token and mark the current value as a null
                // token.
                current_--;
                Value v;
                currentValue().swapPayload(v);
                currentValue().setOffsetStart(current_ - begin_ - 1);
                currentValue().setOffsetLimit(current_ - begin_);
                break;
            } // Else, fall through...
        default:
            currentValue().setOffsetStart(token.start_ - begin_);
            currentValue().setOffsetLimit(token.end_ - begin_);
            return addError("Syntax error: value, object or array expected.", token);
        }

        if (collectComments_)
        {
            lastValueEnd_ = current_;
            lastValue_ = &currentValue();
        }

        --stackDepth_g;
        return successful;
    }
}
}   // namespace ns_Json_Reader_readValue
#pragma pop_macro("JSON_ASSERT_MESSAGE")
#pragma pop_macro("JSON_FAIL_MESSAGE")

// @f4 0x1414a17e0  jsoncpp/src/lib_json/jsoncpp.cpp:4083
namespace ns_Json_valueToQuotedString {
// src: PC_PDB_2019 0x1414a17e0
// src: jsoncpp 0.10.5 dist/jsoncpp.cpp, Json::valueToQuotedString (MIT licence, (c) Baptiste Lepilleur and The JsonCpp Authors)

std::ios_base& std_hex(std::ios_base& base);
std::ios_base& std_uppercase(std::ios_base& base);

namespace Json {

static inline bool isControlCharacter(char ch) { return ch > 0 && ch <= 0x1F; }

inline bool containsControlCharacter(const char* str) {
  while (*str) {
    if (isControlCharacter(*(str++)))
      return true;
  }
  return false;
}

std::string valueToQuotedString(const char* value) {
  if (value == 0)
    return "";
  if (strpbrk(value, "\"\\\b\f\n\r\t") == 0 &&
      !containsControlCharacter(value))
    return std::string("\"") + value + "\"";
  std::string::size_type maxsize = strlen(value) * 2 + 3;
  std::string result;
  result.reserve(maxsize);
  result += "\"";
  for (const char* c = value; *c != 0; ++c) {
    switch (*c) {
    case '\"':
      result += "\\\"";
      break;
    case '\\':
      result += "\\\\";
      break;
    case '\b':
      result += "\\b";
      break;
    case '\f':
      result += "\\f";
      break;
    case '\n':
      result += "\\n";
      break;
    case '\r':
      result += "\\r";
      break;
    case '\t':
      result += "\\t";
      break;
    default:
      if (isControlCharacter(*c)) {
        std::ostringstream oss;
        oss << "\\u" << std_hex << std_uppercase << std::setfill('0')
            << std::setw(4) << static_cast<int>(*c);
        result += oss.str();
      } else {
        result += *c;
      }
      break;
    }
  }
  result += "\"";
  return result;
}

}
}   // namespace ns_Json_valueToQuotedString

// @f4 0x1414a1df0  jsoncpp/src/lib_json/jsoncpp.cpp:4160
namespace ns_Json_valueToQuotedStringN {
// src: PC_PDB_2019 0x1414a1df0
// src: jsoncpp 0.10.5 dist/jsoncpp.cpp, Json::valueToQuotedStringN (MIT licence, (c) Baptiste Lepilleur and The JsonCpp Authors)

const char* Json_strnpbrk(const char* s, const char* accept, size_t n);
std::ios_base& std_hex(std::ios_base& base);
std::ios_base& std_uppercase(std::ios_base& base);

namespace Json {

static inline bool isControlCharacter(char ch) { return ch > 0 && ch <= 0x1F; }

inline bool containsControlCharacter0(const char* str, unsigned len) {
  char const* end = str + len;
  while (end != str) {
    if (isControlCharacter(*str) || 0 == *str)
      return true;
    ++str;
  }
  return false;
}

std::string valueToQuotedStringN(const char* value, unsigned length) {
  if (value == 0)
    return "";
  if (Json_strnpbrk(value, "\"\\\b\f\n\r\t", length) == 0 &&
      !containsControlCharacter0(value, length))
    return std::string("\"") + value + "\"";
  std::string::size_type maxsize = length * 2 + 3;
  std::string result;
  result.reserve(maxsize);
  result += "\"";
  char const* end = value + length;
  for (const char* c = value; c != end; ++c) {
    switch (*c) {
    case '\"':
      result += "\\\"";
      break;
    case '\\':
      result += "\\\\";
      break;
    case '\b':
      result += "\\b";
      break;
    case '\f':
      result += "\\f";
      break;
    case '\n':
      result += "\\n";
      break;
    case '\r':
      result += "\\r";
      break;
    case '\t':
      result += "\\t";
      break;
    default:
      if ((isControlCharacter(*c)) || (*c == 0)) {
        std::ostringstream oss;
        oss << "\\u" << std_hex << std_uppercase << std::setfill('0')
            << std::setw(4) << static_cast<int>(*c);
        result += oss.str();
      } else {
        result += *c;
      }
      break;
    }
  }
  result += "\"";
  return result;
}

}
}   // namespace ns_Json_valueToQuotedStringN

// @f4 0x1414a2470  jsoncpp/src/lib_json/jsoncpp.cpp:4044
namespace ns_Json_valueToString_double {
extern const char str_src_lib_json_jsoncpp_cpp[];
extern const char str_len_0[];
extern "C" __declspec(dllimport) void __cdecl _wassert(const wchar_t* msg, const wchar_t* file, unsigned line);

namespace Json {

static inline void fixNumericLocale(char* begin, char* end)
{
    while (begin < end)
    {
        if (*begin == ',')
            *begin = '.';
        ++begin;
    }
}

// src: PC_PDB_2019 0x1414a2470
std::string valueToString(double value)
{
    char buffer[32];
    int len = sprintf_s(buffer, sizeof(buffer), "%.17g", value);
    if (len < 0)
        _wassert((const wchar_t*)str_len_0, (const wchar_t*)str_src_lib_json_jsoncpp_cpp, 0xfec);
    fixNumericLocale(buffer, buffer + len);
    return buffer;
}

}
}   // namespace ns_Json_valueToString_double

// @f4 0x1414a2560  jsoncpp/src/lib_json/jsoncpp.cpp:4011
namespace ns_Json_valueToString_int64 {
extern wchar_t str_src_lib_json_jsoncpp_cpp[];
extern wchar_t str_current_buffer[];
extern "C" __declspec(dllimport) void __cdecl _wassert(const wchar_t*, const wchar_t*, unsigned int);

namespace Json {
// src: PC_PDB_2019 0x1414a2560
std::string valueToString(__int64 value)
{
    char buffer[24];
    bool negative = value < 0;
    unsigned __int64 mag = (unsigned __int64)value;
    if (negative)
        mag = (unsigned __int64)-value;
    char* current = buffer + sizeof(buffer);
    *current = '\0';
    do {
        unsigned __int64 q = mag / 10;
        *--current = (char)('0' + (int)(mag - q * 10));
        mag = q;
    } while (mag);
    if (negative)
        *--current = '-';
    if (current < buffer)
        _wassert(str_current_buffer, str_src_lib_json_jsoncpp_cpp, 0xfb4);
    return std::string(current);
}
} // namespace Json
}   // namespace ns_Json_valueToString_int64

// @f4 0x1414a2a80  jsoncpp/src/lib_json/jsoncpp.cpp:4857
namespace ns_Json_BuiltStyledStreamWriter_writeArrayValue {
extern const wchar_t str_childValues_size_size[];
extern const wchar_t str_src_lib_json_jsoncpp_cpp[];

namespace Json
{
class Value
{
public:
    unsigned size() const;
    const Value& operator[](unsigned index) const;
};

// src: PC_PDB_2019 0x1414a2a80
struct CommentStyle
{
    enum Enum
    {
        None = 0,
        Most,
        All
    };
};

// src: PC_PDB_2019 0x1414a2a80
class StreamWriter
{
public:
    virtual ~StreamWriter();
    virtual int write(const Value& root, std::ostream* sout) = 0;

protected:
    std::ostream* sout_;
};

// src: PC_PDB_2019 0x1414a2a80
struct BuiltStyledStreamWriter : StreamWriter
{
private:
    void writeArrayValue(const Value& value);
    bool isMultineArray(const Value& value);
    void unindent();
    void writeValue(const Value& value);
    void writeCommentBeforeValue(const Value& value);
    void writeCommentAfterValueOnSameLine(const Value& value);

    void pushValue(const std::string& value)
    {
        if (addChildValues_)
            childValues_.push_back(value);
        else
            *sout_ << value;
    }

    void writeIndent()
    {
        if (!indentation_.empty())
            *sout_ << '\n' << indentString_;
    }

    void writeWithIndent(const std::string& value)
    {
        if (!indented_)
            writeIndent();
        *sout_ << value;
        indented_ = false;
    }

    void indent()
    {
        indentString_ += indentation_;
    }

    std::vector<std::string> childValues_;
    std::string indentString_;
    int rightMargin_;
    std::string indentation_;
    CommentStyle::Enum cs_;
    std::string colonSymbol_;
    std::string nullSymbol_;
    std::string endingLineFeedSymbol_;
    bool addChildValues_ : 1;
    bool indented_ : 1;
};

// src: PC_PDB_2019 0x1414a2a80
void BuiltStyledStreamWriter::writeArrayValue(const Value& value)
{
    unsigned size = value.size();
    if (size == 0)
    {
        pushValue("[]");
    }
    else
    {
        bool isMultiLine = (cs_ == CommentStyle::All) || isMultineArray(value);
        if (isMultiLine)
        {
            writeWithIndent("[");
            indent();

            bool hasChildValue = !childValues_.empty();
            unsigned index = 0;
            for (;;)
            {
                const Value& childValue = value[index];
                writeCommentBeforeValue(childValue);
                if (hasChildValue)
                {
                    writeWithIndent(childValues_[index]);
                }
                else
                {
                    if (!indented_)
                        writeIndent();
                    indented_ = true;
                    writeValue(childValue);
                    indented_ = false;
                }

                if (++index == size)
                {
                    writeCommentAfterValueOnSameLine(childValue);
                    break;
                }
                *sout_ << ",";
                writeCommentAfterValueOnSameLine(childValue);
            }

            unindent();
            writeWithIndent("]");
        }
        else
        {
            if (childValues_.size() != size)
                _wassert(str_childValues_size_size, str_src_lib_json_jsoncpp_cpp, 4890);
            *sout_ << "[";
            if (!indentation_.empty())
                *sout_ << " ";
            for (unsigned index = 0; index < size; ++index)
            {
                if (index > 0)
                    *sout_ << ", ";
                *sout_ << childValues_[index];
            }
            if (!indentation_.empty())
                *sout_ << " ";
            *sout_ << "]";
        }
    }
}
}
}   // namespace ns_Json_BuiltStyledStreamWriter_writeArrayValue

// @f4 0x1414a2e10  jsoncpp/src/lib_json/jsoncpp.cpp:4583
namespace ns_Json_StyledStreamWriter_writeArrayValue {
// src: PC_PDB_2019 0x1414a2e10
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (StyledStreamWriter::writeArrayValue)

extern wchar_t str_src_lib_json_jsoncpp_cpp[];
extern wchar_t str_childValues_size_size[];
extern void (__cdecl* imp_wassert)(const wchar_t*, const wchar_t*, unsigned int);

namespace Json {
class Value {
public:
  unsigned int size() const;
  const Value& operator[](unsigned int index) const;
};

class StyledStreamWriter {
private:
  void writeValue(const Value& value);
  void writeArrayValue(const Value& value);
  bool isMultineArray(const Value& value);
  void pushValue(const std::string& value) {
    if (addChildValues_)
      childValues_.push_back(value);
    else
      *document_ << value;
  }
  void writeIndent() {
    *document_ << '\n' << indentString_;
  }
  void writeWithIndent(const std::string& value) {
    if (!indented_)
      writeIndent();
    *document_ << value;
    indented_ = false;
  }
  void indent() { indentString_ += indentation_; }
  void unindent();
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);

  typedef std::vector<std::string> ChildValues;

  ChildValues childValues_;
  std::ostream* document_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  bool addChildValues_ : 1;
  bool indented_ : 1;
};

void StyledStreamWriter::writeArrayValue(const Value& value) {
  unsigned size = value.size();
  if (size == 0)
    pushValue("[]");
  else {
    bool isArrayMultiLine = isMultineArray(value);
    if (isArrayMultiLine) {
      writeWithIndent("[");
      indent();
      bool hasChildValue = !childValues_.empty();
      unsigned index = 0;
      for (;;) {
        const Value& childValue = value[index];
        writeCommentBeforeValue(childValue);
        if (hasChildValue)
          writeWithIndent(childValues_[index]);
        else {
          if (!indented_) writeIndent();
          indented_ = true;
          writeValue(childValue);
          indented_ = false;
        }
        if (++index == size) {
          writeCommentAfterValueOnSameLine(childValue);
          break;
        }
        *document_ << ",";
        writeCommentAfterValueOnSameLine(childValue);
      }
      unindent();
      writeWithIndent("]");
    } else {
      if (!(childValues_.size() == size)) imp_wassert(str_childValues_size_size, str_src_lib_json_jsoncpp_cpp, 4616);
      *document_ << "[ ";
      for (unsigned index = 0; index < size; ++index) {
        if (index > 0)
          *document_ << ", ";
        *document_ << childValues_[index];
      }
      *document_ << " ]";
    }
  }
}
}
}   // namespace ns_Json_StyledStreamWriter_writeArrayValue

// @f4 0x1414a3130  jsoncpp/src/lib_json/jsoncpp.cpp:4372
namespace ns_Json_StyledWriter_writeArrayValue {
// src: PC_PDB_2019 0x1414a3130
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp, StyledWriter::writeArrayValue (MIT licence, (c) 2007-2010 Baptiste Lepilleur)

extern void (__cdecl* imp_wassert)(const wchar_t*, const wchar_t*, unsigned int);
extern const wchar_t str_childValues_size_size[];
extern const wchar_t str_src_lib_json_jsoncpp_cpp[];

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };

class Value {
public:
  const Value& operator[](unsigned int index) const;
  unsigned int size() const;
private:
  union { long long i_; double r_; void* p_; } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};

class StyledWriter {
public:
  void writeArrayValue(const Value& value);
private:
  void writeValue(const Value& value);
  bool isMultineArray(const Value& value);
  void pushValue(const std::string& value) {
    if (addChildValues_)
      childValues_.push_back(value);
    else
      document_ += value;
  }
  void writeIndent();
  void writeWithIndent(const std::string& value) {
    writeIndent();
    document_ += value;
  }
  void indent();
  void unindent();
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);

  typedef std::vector<std::string> ChildValues;

  void* vtbl_;
  ChildValues childValues_;
  std::string document_;
  std::string indentString_;
  int rightMargin_;
  int indentSize_;
  bool addChildValues_;
};

void StyledWriter::writeArrayValue(const Value& value) {
  unsigned size = value.size();
  if (size == 0)
    pushValue("[]");
  else {
    bool isArrayMultiLine = isMultineArray(value);
    if (isArrayMultiLine) {
      writeWithIndent("[");
      indent();
      bool hasChildValue = !childValues_.empty();
      unsigned index = 0;
      for (;;) {
        const Value& childValue = value[index];
        writeCommentBeforeValue(childValue);
        if (hasChildValue)
          writeWithIndent(childValues_[index]);
        else {
          writeIndent();
          writeValue(childValue);
        }
        if (++index == size) {
          writeCommentAfterValueOnSameLine(childValue);
          break;
        }
        document_ += ',';
        writeCommentAfterValueOnSameLine(childValue);
      }
      unindent();
      writeWithIndent("]");
    } else {
      if (!(childValues_.size() == size)) imp_wassert(str_childValues_size_size, str_src_lib_json_jsoncpp_cpp, 4403);
      document_ += "[ ";
      for (unsigned index = 0; index < size; ++index) {
        if (index > 0)
          document_ += ", ";
        document_ += childValues_[index];
      }
      document_ += " ]";
    }
  }
}
}
}   // namespace ns_Json_StyledWriter_writeArrayValue

// @f4 0x1414a3f40  jsoncpp/src/lib_json/jsoncpp.cpp:4798
namespace ns_Json_BuiltStyledStreamWriter_writeValue {
// src: PC_PDB_2019 0x1414a3f40
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (BuiltStyledStreamWriter::writeValue)

namespace Json {

enum ValueType {
  nullValue = 0,
  intValue,
  uintValue,
  realValue,
  stringValue,
  booleanValue,
  arrayValue,
  objectValue
};

class Value;
extern const Value& Json_Value_nullRef;

inline void decodePrefixedString(bool isPrefixed, const char* prefixed, unsigned* length, const char** value) {
  if (!isPrefixed) {
    *length = static_cast<unsigned>(strlen(prefixed));
    *value = prefixed;
  } else {
    *length = *reinterpret_cast<const unsigned*>(prefixed);
    *value = prefixed + sizeof(unsigned);
  }
}

class Value {
public:
  typedef std::vector<std::string> Members;

  ValueType type() const { return type_; }
  __int64 asInt64() const;
  unsigned __int64 asUInt64() const;
  double asDouble() const;
  bool asBool() const;
  bool getString(const char** str, const char** cend) const {
    if (type_ != stringValue)
      return false;
    if (value_.string_ == 0)
      return false;
    unsigned length;
    decodePrefixedString(this->allocated_, this->value_.string_, &length, str);
    *cend = *str + length;
    return true;
  }
  unsigned int size() const;
  const Value& operator[](int index) const;
  const Value& operator[](const std::string& key) const {
    const Value* found = find(key.data(), key.data() + key.length());
    if (!found)
      return Json_Value_nullRef;
    return *found;
  }
  __declspec(noalias) Members getMemberNames() const;   // Q14: noalias chosen for the bytes
  const Value* find(const char* key, const char* end) const;

private:
  union ValueHolder {
    __int64 int_;
    char* string_;
    void* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  size_t start_;
  size_t limit_;
};

std::string valueToString(__int64 value);
std::string valueToString(unsigned __int64 value);
std::string valueToString(double value);
std::string valueToString(bool value);
std::string valueToQuotedStringN(const char* value, unsigned int length);

class BuiltStyledStreamWriter {
public:
  virtual ~BuiltStyledStreamWriter();

private:
  void writeValue(const Value& value);
  void writeArrayValue(const Value& value);
  void writeIndent() {
    if (!indentation_.empty())
      *sout_ << '\n' << indentString_;
  }
  void indent() { indentString_ += indentation_; }
  void unindent();
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);

  void pushValue(const std::string& value) {
    if (addChildValues_)
      childValues_.push_back(value);
    else
      *sout_ << value;
  }
  void writeWithIndent(const std::string& value);

  // Q14: second copy of writeWithIndent, inlined around the braces as in the bytes
  void writeWithIndentInline(const std::string& value) {
    if (!indented_)
      writeIndent();
    *sout_ << value;
    indented_ = false;
  }

  enum CommentStyle { None, Most, All };

  std::ostream* sout_;
  std::vector<std::string> childValues_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  CommentStyle cs_;
  std::string colonSymbol_;
  std::string nullSymbol_;
  std::string endingLineFeedSymbol_;
  bool addChildValues_ : 1;
  bool indented_ : 1;
};

void BuiltStyledStreamWriter::writeValue(const Value& value) {
  switch (value.type()) {
  case nullValue:
    pushValue(nullSymbol_);
    break;
  case intValue:
    pushValue(valueToString(value.asInt64()));
    break;
  case uintValue:
    pushValue(valueToString(value.asUInt64()));
    break;
  case realValue:
    pushValue(valueToString(value.asDouble()));
    break;
  case stringValue: {
    const char* str;
    const char* end;
    bool ok = value.getString(&str, &end);
    if (ok)
      pushValue(valueToQuotedStringN(str, static_cast<unsigned>(end - str)));
    else
      pushValue("");
    break;
  }
  case booleanValue:
    pushValue(valueToString(value.asBool()));
    break;
  case arrayValue:
    writeArrayValue(value);
    break;
  case objectValue: {
    Value::Members members(value.getMemberNames());
    if (members.empty())
      pushValue("{}");
    else {
      writeWithIndentInline("{");
      indent();
      Value::Members::iterator it = members.begin();
      for (;;) {
        const std::string& name = *it;
        const Value& childValue = value[name];
        writeCommentBeforeValue(childValue);
        writeWithIndent(valueToQuotedStringN(name.data(), static_cast<unsigned>(name.length())));
        *sout_ << colonSymbol_;
        writeValue(childValue);
        if (++it == members.end()) {
          writeCommentAfterValueOnSameLine(childValue);
          break;
        }
        *sout_ << ",";
        writeCommentAfterValueOnSameLine(childValue);
      }
      unindent();
      writeWithIndentInline("}");
    }
  } break;
  }
}

}
}   // namespace ns_Json_BuiltStyledStreamWriter_writeValue

// @f4 0x1414a4520  jsoncpp/src/lib_json/jsoncpp.cpp:4248
namespace ns_Json_FastWriter_writeValue {
// src: PC_PDB_2019 0x1414a4520
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (FastWriter::writeValue)

namespace Json {

enum ValueType {
  nullValue = 0,
  intValue,
  uintValue,
  realValue,
  stringValue,
  booleanValue,
  arrayValue,
  objectValue
};

class Value;
extern const Value& Json_Value_nullRef;

class Value {
public:
  typedef std::vector<std::string> Members;

  ValueType type() const { return type_; }
  __int64 asInt64() const;
  unsigned __int64 asUInt64() const;
  double asDouble() const;
  bool asBool() const;
  const char* asCString() const;
  unsigned int size() const;
  const Value& operator[](int index) const;
  const Value& operator[](const std::string& key) const {
    const Value* found = find(key.data(), key.data() + key.length());
    if (!found)
      return Json_Value_nullRef;
    return *found;
  }
  __declspec(noalias) Members getMemberNames() const;   // Q14: noalias chosen for the bytes
  const Value* find(const char* key, const char* end) const;

private:
  union ValueHolder {
    __int64 int_;
    void* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  size_t start_;
  size_t limit_;
};

std::string valueToString(__int64 value);
std::string valueToString(unsigned __int64 value);
std::string valueToString(double value);
std::string valueToString(bool value);
std::string valueToQuotedString(const char* value);
std::string valueToQuotedStringN(const char* value, unsigned int length);

class FastWriter {
public:
  virtual ~FastWriter();
  void writeValue(const Value& value);

private:
  std::string document_;
  bool yamlCompatiblityEnabled_;
  bool dropNullPlaceholders_;
  bool omitEndingLineFeed_;
};

void FastWriter::writeValue(const Value& value) {
  switch (value.type()) {
  case nullValue:
    if (!dropNullPlaceholders_)
      document_ += "null";
    break;
  case intValue:
    document_ += valueToString(value.asInt64());
    break;
  case uintValue:
    document_ += valueToString(value.asUInt64());
    break;
  case realValue:
    document_ += valueToString(value.asDouble());
    break;
  case stringValue:
    document_ += valueToQuotedString(value.asCString());
    break;
  case booleanValue:
    document_ += valueToString(value.asBool());
    break;
  case arrayValue: {
    document_ += '[';
    int size = value.size();
    for (int index = 0; index < size; ++index) {
      if (index > 0)
        document_ += ',';
      writeValue(value[index]);
    }
    document_ += ']';
  } break;
  case objectValue: {
    Value::Members members(value.getMemberNames());
    document_ += '{';
    for (Value::Members::iterator it = members.begin(); it != members.end(); ++it) {
      const std::string& name = *it;
      if (it != members.begin())
        document_ += ',';
      document_ += valueToQuotedStringN(name.data(), static_cast<unsigned>(name.length()));
      document_ += yamlCompatiblityEnabled_ ? ": " : ":";
      writeValue(value[name]);
    }
    document_ += '}';
  } break;
  }
}

}
}   // namespace ns_Json_FastWriter_writeValue

// @f4 0x1414a4ca0  jsoncpp/src/lib_json/jsoncpp.cpp:4531
namespace ns_Json_StyledStreamWriter_writeValue {
// src: PC_PDB_2019 0x1414a4ca0
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (StyledStreamWriter::writeValue)

namespace Json {

enum ValueType {
  nullValue = 0,
  intValue,
  uintValue,
  realValue,
  stringValue,
  booleanValue,
  arrayValue,
  objectValue
};

class Value;
extern const Value& Json_Value_nullRef;

class Value {
public:
  typedef std::vector<std::string> Members;

  ValueType type() const { return type_; }
  __int64 asInt64() const;
  unsigned __int64 asUInt64() const;
  double asDouble() const;
  bool asBool() const;
  const char* asCString() const;
  unsigned int size() const;
  const Value& operator[](int index) const;
  const Value& operator[](const std::string& key) const {
    const Value* found = find(key.data(), key.data() + key.length());
    if (!found)
      return Json_Value_nullRef;
    return *found;
  }
  __declspec(noalias) Members getMemberNames() const;   // Q14: noalias chosen for the bytes
  const Value* find(const char* key, const char* end) const;

private:
  union ValueHolder {
    __int64 int_;
    void* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  size_t start_;
  size_t limit_;
};

std::string valueToString(__int64 value);
std::string valueToString(unsigned __int64 value);
std::string valueToString(double value);
std::string valueToString(bool value);
std::string valueToQuotedString(const char* value);

class StyledStreamWriter {
public:
private:
  void writeValue(const Value& value);
  void writeArrayValue(const Value& value);
  void writeIndent() { *document_ << '\n' << indentString_; }
  void indent() { indentString_ += indentation_; }
  void unindent();
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);

  void pushValue(const std::string& value) {
    if (addChildValues_)
      childValues_.push_back(value);
    else
      *document_ << value;
  }
  void writeWithIndent(const std::string& value) {
    if (!indented_)
      writeIndent();
    *document_ << value;
    indented_ = false;
  }

  std::vector<std::string> childValues_;
  std::ostream* document_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  bool addChildValues_ : 1;
  bool indented_ : 1;
};

void StyledStreamWriter::writeValue(const Value& value) {
  switch (value.type()) {
  case nullValue:
    pushValue("null");
    break;
  case intValue:
    pushValue(valueToString(value.asInt64()));
    break;
  case uintValue:
    pushValue(valueToString(value.asUInt64()));
    break;
  case realValue:
    pushValue(valueToString(value.asDouble()));
    break;
  case stringValue:
    pushValue(valueToQuotedString(value.asCString()));
    break;
  case booleanValue:
    pushValue(valueToString(value.asBool()));
    break;
  case arrayValue:
    writeArrayValue(value);
    break;
  case objectValue: {
    Value::Members members(value.getMemberNames());
    if (members.empty())
      pushValue("{}");
    else {
      writeWithIndent("{");
      indent();
      Value::Members::iterator it = members.begin();
      for (;;) {
        const std::string& name = *it;
        const Value& childValue = value[name];
        writeCommentBeforeValue(childValue);
        writeWithIndent(valueToQuotedString(name.c_str()));
        *document_ << " : ";
        writeValue(childValue);
        if (++it == members.end()) {
          writeCommentAfterValueOnSameLine(childValue);
          break;
        }
        *document_ << ",";
        writeCommentAfterValueOnSameLine(childValue);
      }
      unindent();
      writeWithIndent("}");
    }
  } break;
  }
}

}
}   // namespace ns_Json_StyledStreamWriter_writeValue

// @f4 0x1414a5220  jsoncpp/src/lib_json/jsoncpp.cpp:4313
namespace ns_Json_StyledWriter_writeValue {
// src: PC_PDB_2019 0x1414a5220
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (StyledWriter::writeValue)

namespace Json {

enum ValueType {
  nullValue = 0,
  intValue,
  uintValue,
  realValue,
  stringValue,
  booleanValue,
  arrayValue,
  objectValue
};

class Value;
extern const Value& Json_Value_nullRef;

inline void decodePrefixedString(bool isPrefixed, const char* prefixed, unsigned* length, const char** value) {
  if (!isPrefixed) {
    *length = static_cast<unsigned>(strlen(prefixed));
    *value = prefixed;
  } else {
    *length = *reinterpret_cast<const unsigned*>(prefixed);
    *value = prefixed + sizeof(unsigned);
  }
}

class Value {
public:
  typedef std::vector<std::string> Members;

  ValueType type() const { return type_; }
  __int64 asInt64() const;
  unsigned __int64 asUInt64() const;
  double asDouble() const;
  bool asBool() const;
  bool getString(const char** str, const char** cend) const {
    if (type_ != stringValue)
      return false;
    if (value_.string_ == 0)
      return false;
    unsigned length;
    decodePrefixedString(this->allocated_, this->value_.string_, &length, str);
    *cend = *str + length;
    return true;
  }
  unsigned int size() const;
  const Value& operator[](int index) const;
  const Value& operator[](const std::string& key) const {
    const Value* found = find(key.data(), key.data() + key.length());
    if (!found)
      return Json_Value_nullRef;
    return *found;
  }
  __declspec(noalias) Members getMemberNames() const;   // Q14: noalias chosen for the bytes
  const Value* find(const char* key, const char* end) const;

private:
  union ValueHolder {
    __int64 int_;
    char* string_;
    void* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  size_t start_;
  size_t limit_;
};

std::string valueToString(__int64 value);
std::string valueToString(unsigned __int64 value);
std::string valueToString(double value);
std::string valueToString(bool value);
std::string valueToQuotedString(const char* value);
std::string valueToQuotedStringN(const char* value, unsigned int length);

class StyledWriter {
public:
  virtual ~StyledWriter();

private:
  void writeValue(const Value& value);
  void writeArrayValue(const Value& value);
  void writeIndent();
  void indent();
  void unindent();
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);

  void pushValue(const std::string& value) {
    if (addChildValues_)
      childValues_.push_back(value);
    else
      document_ += value;
  }
  void writeWithIndent(const std::string& value) {
    writeIndent();
    document_ += value;
  }

  std::vector<std::string> childValues_;
  std::string document_;
  std::string indentString_;
  int rightMargin_;
  int indentSize_;
  bool addChildValues_;
};

void StyledWriter::writeValue(const Value& value) {
  switch (value.type()) {
  case nullValue:
    pushValue("null");
    break;
  case intValue:
    pushValue(valueToString(value.asInt64()));
    break;
  case uintValue:
    pushValue(valueToString(value.asUInt64()));
    break;
  case realValue:
    pushValue(valueToString(value.asDouble()));
    break;
  case stringValue: {
    const char* str;
    const char* end;
    bool ok = value.getString(&str, &end);
    if (ok)
      pushValue(valueToQuotedStringN(str, static_cast<unsigned>(end - str)));
    else
      pushValue("");
    break;
  }
  case booleanValue:
    pushValue(valueToString(value.asBool()));
    break;
  case arrayValue:
    writeArrayValue(value);
    break;
  case objectValue: {
    Value::Members members(value.getMemberNames());
    if (members.empty())
      pushValue("{}");
    else {
      writeWithIndent("{");
      indent();
      Value::Members::iterator it = members.begin();
      for (;;) {
        const std::string& name = *it;
        const Value& childValue = value[name];
        writeCommentBeforeValue(childValue);
        writeWithIndent(valueToQuotedString(name.c_str()));
        document_ += " : ";
        writeValue(childValue);
        if (++it == members.end()) {
          writeCommentAfterValueOnSameLine(childValue);
          break;
        }
        document_ += ',';
        writeCommentAfterValueOnSameLine(childValue);
      }
      unindent();
      writeWithIndent("}");
    }
  } break;
  }
}

}
}   // namespace ns_Json_StyledWriter_writeValue
