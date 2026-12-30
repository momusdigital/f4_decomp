// Functions of jsoncpp/lib_json/jsoncpp in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <string>
#include <vector>
#include <ostream>

// @f4 0x1414980b0  jsoncpp/src/lib_json/jsoncpp.cpp:3686
namespace ns_Json_Value_isDouble {
bool Json_Value_isInt64(void* value);
bool Json_Value_isUInt64(void* value);

// src: modding community (jsoncpp Json::Value layout: the type byte at +8)
struct Value {
    void* value;         // 00
    unsigned char type;  // 08
    bool isDouble();
};

// src: reasoned; true for type 3 (real) or when either test holds (a numeric check). Name unknown.
bool Value::isDouble()
{
    return type == 3 || Json_Value_isInt64(this) || Json_Value_isUInt64(this);
}
}   // namespace ns_Json_Value_isDouble

// @f4 0x141498110  jsoncpp/src/lib_json/jsoncpp.cpp:3638
namespace ns_Json_Value_isInt64 {
// src: PC_PDB_2019 0x141498110
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::isInt64)

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
typedef long long Int64;
typedef unsigned long long UInt64;
class Value {
public:
  bool isInt() const;
  bool isInt64() const;
  static const Int64 minInt64;
  static const Int64 maxInt64;
private:
  union ValueHolder {
    Int64 int_;
    UInt64 uint_;
    double real_;
    bool bool_;
    char* string_;
    void* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
};
const Int64 Value::minInt64 = Int64(~(UInt64(-1) / 2));
const Int64 Value::maxInt64 = Int64(UInt64(-1) / 2);
inline bool IsIntegral(double d) {
  double integral_part;
  return modf(d, &integral_part) == 0.0;
}
bool Value::isInt64() const {
  switch (type_) {
  case intValue:
    return true;
  case uintValue:
    return value_.uint_ <= UInt64(maxInt64);
  case realValue:
    return value_.real_ >= double(minInt64) &&
           value_.real_ < double(maxInt64) && IsIntegral(value_.real_);
  default:
    break;
  }
  return false;
}
}
}   // namespace ns_Json_Value_isInt64

// @f4 0x1414981b0  jsoncpp/src/lib_json/jsoncpp.cpp:3608
namespace ns_Json_Value_isInt {
// src: PC_PDB_2019 0x1414981b0
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::isInt)

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
typedef long long Int64;
typedef unsigned long long UInt64;
class Value {
public:
  bool isInt() const;
  bool isInt64() const;
private:
  union ValueHolder {
    Int64 int_;
    UInt64 uint_;
    double real_;
    bool bool_;
    char* string_;
    void* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
};
static bool IsIntegral(double d) {
  double integral_part;
  return modf(d, &integral_part) == 0.0;
}
bool Value::isInt() const {
  switch (type_) {
  case intValue:
    return value_.int_ >= -2147483647 - 1 && value_.int_ <= 2147483647;
  case uintValue:
    return value_.uint_ <= 2147483647U;
  case realValue:
    return value_.real_ >= -2147483647 - 1 && value_.real_ <= 2147483647 &&
           IsIntegral(value_.real_);
  default:
    break;
  }
  return false;
}
}
}   // namespace ns_Json_Value_isInt

// @f4 0x141498240  jsoncpp/src/lib_json/jsoncpp.cpp:3678
bool Json_Value_isInt64(void* value);
bool Json_Value_isUInt64(void* value);

// src: reasoned; true when either test (Json_Value_isInt64, then Json_Value_isUInt64) holds. Name unknown.
bool Json_Value_isIntegral(void* value)
{
    return Json_Value_isInt64(value) || Json_Value_isUInt64(value);
}

// @f4 0x141498270  jsoncpp/src/lib_json/jsoncpp.cpp:3547
namespace ns_Json_Value_isMember_basic_string {
extern "C" size_t Json_Value_find(const char* arg1, const char* first, const char* last);

struct StringObj
{
    union
    {
        char inline_buf[0x10];
        char* heap_buf;
    };
    size_t length;
    size_t capacity;
};

bool Json_Value_isMember_basic_string(const char* self, const StringObj* key)
{
    const size_t cap = key->capacity;
    const char* begin = (cap >= 0x10) ? key->heap_buf : key->inline_buf;
    const size_t len = key->length;
    const char* first = (cap >= 0x10) ? key->heap_buf : (const char*)key;
    const char* last = begin + len;
    return Json_Value_find(self, first, last) != 0;
}
}   // namespace ns_Json_Value_isMember_basic_string

// @f4 0x1414982b0  jsoncpp/src/lib_json/jsoncpp.cpp:3538
// Json_Value_isMember_jsoncpp: 20 bytes.
// Nullary predicate: reports whether the callee returns a non-null result.

void* Json_Value_find();

bool Json_Value_isMember_jsoncpp()
{
    return Json_Value_find() != 0;
}

// @f4 0x1414982d0  jsoncpp/src/lib_json/jsoncpp.cpp:3543
namespace ns_Json_Value_isMember_jsoncpp_2 {
// src: PDB 1.10.155  Json::Value::isMember

namespace Json {

class Value {
public:
    const Value* find(const char* begin, const char* end) const;
    bool isMember(const char* key) const;
};

bool Value::isMember(const char* key) const {
    size_t keyLen = strlen(key);
    const Value* found = find(key, key + keyLen);
    return found != 0;
}

} // namespace Json
}   // namespace ns_Json_Value_isMember_jsoncpp_2

// @f4 0x141498300  jsoncpp/src/lib_json/jsoncpp.cpp:4904
namespace ns_Json_BuiltStyledStreamWriter_isMultineArray {
// src: PC_PDB_2019 0x141498300
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (BuiltStyledStreamWriter::isMultineArray)

namespace Json {
enum CommentPlacement { commentBefore = 0, commentAfterOnSameLine, commentAfter, numberOfCommentPlacement };
class Value {
public:
  unsigned int size() const;
  Value const& operator[](int index) const;
  bool isArray() const { return type_ == 6; }
  bool isObject() const { return type_ == 7; }
  bool hasComment(CommentPlacement placement) const { return comments_ != 0 && comments_[placement] != 0; }
private:
  void* value_;
  signed char type_;
  char opaque_[7];
  char** comments_;
  char opaque2_[0x10];
};
class StreamWriter {
public:
  virtual ~StreamWriter();
protected:
  std::ostream* sout_;
};
class BuiltStyledStreamWriter : public StreamWriter {
public:
  bool isMultineArray(Value const& value);
private:
  void writeValue(Value const& value);
  bool hasCommentForValue(const Value& value) {
    return value.hasComment(commentBefore) || value.hasComment(commentAfterOnSameLine) || value.hasComment(commentAfter);
  }
  std::vector<std::string> childValues_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  int cs_;
  std::string colonSymbol_;
  std::string nullSymbol_;
  std::string endingLineFeedSymbol_;
  bool addChildValues_ : 1;
  bool indented_ : 1;
};

bool BuiltStyledStreamWriter::isMultineArray(Value const& value) {
  int size = value.size();
  bool isMultiLine = size * 3 >= rightMargin_;
  childValues_.clear();
  for (int index = 0; index < size && !isMultiLine; ++index) {
    Value const& childValue = value[index];
    isMultiLine = ((childValue.isArray() || childValue.isObject()) && childValue.size() > 0);
  }
  if (!isMultiLine) {
    childValues_.reserve(size);
    addChildValues_ = true;
    int lineLength = 4 + (size - 1) * 2;
    for (int index = 0; index < size; ++index) {
      if (hasCommentForValue(value[index])) {
        isMultiLine = true;
      }
      writeValue(value[index]);
      lineLength += static_cast<int>(childValues_[index].length());
    }
    addChildValues_ = false;
    isMultiLine = isMultiLine || lineLength >= rightMargin_;
  }
  return isMultiLine;
}
}
}   // namespace ns_Json_BuiltStyledStreamWriter_isMultineArray

// @f4 0x141498470  jsoncpp/src/lib_json/jsoncpp.cpp:4628
namespace ns_Json_StyledStreamWriter_isMultineArray {
// src: PC_PDB_2019 0x141498470
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (StyledStreamWriter::isMultineArray)

namespace Json {
enum CommentPlacement { commentBefore = 0, commentAfterOnSameLine, commentAfter, numberOfCommentPlacement };
class Value {
public:
  unsigned int size() const;
  Value const& operator[](int index) const;
  bool isArray() const { return type_ == 6; }
  bool isObject() const { return type_ == 7; }
  bool hasComment(CommentPlacement placement) const { return comments_ != 0 && comments_[placement] != 0; }
private:
  void* value_;
  signed char type_;
  char opaque_[7];
  char** comments_;
  char opaque2_[0x10];
};
class StyledStreamWriter {
public:
  bool isMultineArray(Value const& value);
private:
  void writeValue(Value const& value);
  bool hasCommentForValue(const Value& value) {
    return value.hasComment(commentBefore) || value.hasComment(commentAfterOnSameLine) || value.hasComment(commentAfter);
  }
  std::vector<std::string> childValues_;
  std::ostream* document_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  bool addChildValues_ : 1;
  bool indented_ : 1;
};
bool StyledStreamWriter::isMultineArray(Value const& value) {
  int size = value.size();
  bool isMultiLine = size * 3 >= rightMargin_;
  childValues_.clear();
  for (int index = 0; index < size && !isMultiLine; ++index) {
    Value const& childValue = value[index];
    isMultiLine = ((childValue.isArray() || childValue.isObject()) && childValue.size() > 0);
  }
  if (!isMultiLine) {
    childValues_.reserve(size);
    addChildValues_ = true;
    int lineLength = 4 + (size - 1) * 2;
    for (int index = 0; index < size; ++index) {
      if (hasCommentForValue(value[index])) {
        isMultiLine = true;
      }
      writeValue(value[index]);
      lineLength += static_cast<int>(childValues_[index].length());
    }
    addChildValues_ = false;
    isMultiLine = isMultiLine || lineLength >= rightMargin_;
  }
  return isMultiLine;
}
}
}   // namespace ns_Json_StyledStreamWriter_isMultineArray

// @f4 0x1414985e0  jsoncpp/src/lib_json/jsoncpp.cpp:4415
namespace ns_Json_StyledWriter_isMultineArray {
// src: PC_PDB_2019 0x1414985e0
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (StyledWriter::isMultineArray)

namespace Json {
enum CommentPlacement { commentBefore = 0, commentAfterOnSameLine, commentAfter, numberOfCommentPlacement };
class Value {
public:
  unsigned int size() const;
  Value const& operator[](int index) const;
  bool isArray() const { return type_ == 6; }
  bool isObject() const { return type_ == 7; }
  bool hasComment(CommentPlacement placement) const { return comments_ != 0 && comments_[placement] != 0; }
private:
  void* value_;
  signed char type_;
  char opaque_[7];
  char** comments_;
  char opaque2_[0x10];
};
class Writer {
public:
  virtual ~Writer();
};
class StyledWriter : public Writer {
public:
  bool isMultineArray(Value const& value);
private:
  void writeValue(Value const& value);
  bool hasCommentForValue(const Value& value) {
    return value.hasComment(commentBefore) || value.hasComment(commentAfterOnSameLine) || value.hasComment(commentAfter);
  }
  std::vector<std::string> childValues_;
  std::string document_;
  std::string indentString_;
  int rightMargin_;
  int indentSize_;
  bool addChildValues_;
};
bool StyledWriter::isMultineArray(Value const& value) {
  int size = value.size();
  bool isMultiLine = size * 3 >= rightMargin_;
  childValues_.clear();
  for (int index = 0; index < size && !isMultiLine; ++index) {
    Value const& childValue = value[index];
    isMultiLine = ((childValue.isArray() || childValue.isObject()) && childValue.size() > 0);
  }
  if (!isMultiLine) {
    childValues_.reserve(size);
    addChildValues_ = true;
    int lineLength = 4 + (size - 1) * 2;
    for (int index = 0; index < size; ++index) {
      if (hasCommentForValue(value[index])) {
        isMultiLine = true;
      }
      writeValue(value[index]);
      lineLength += static_cast<int>(childValues_[index].length());
    }
    addChildValues_ = false;
    isMultiLine = isMultiLine || lineLength >= rightMargin_;
  }
  return isMultiLine;
}
}
}   // namespace ns_Json_StyledWriter_isMultineArray

// @f4 0x141498760  jsoncpp/src/lib_json/jsoncpp.cpp:3688
namespace ns_Json_Value_isNumeric {
namespace Json
{
    class Value
    {
    public:
        bool Json_Value_isInt64() const;  // isInt64
        bool Json_Value_isUInt64() const;  // isUInt64

        bool IsIntegral() const { return Json_Value_isInt64() || Json_Value_isUInt64(); }
        bool IsDouble() const { return type == 3 || IsIntegral(); }
        bool isNumeric() const;

        double value;  // 00
        int8_t type;   // 08
    };

    // src: RTTI (Json::Value from the jsoncpp classes in the executable); isNumeric is the library's name.
    bool Value::isNumeric() const
    {
        return IsIntegral() || IsDouble();
    }
}
}   // namespace ns_Json_Value_isNumeric

// @f4 0x1414987e0  jsoncpp/src/lib_json/jsoncpp.cpp:3658
namespace ns_Json_Value_isUInt64 {
struct Value
{
    enum Type { SignedInteger = 1, UnsignedInteger, Real };

    union
    {
        int64_t signedValue;
        uint64_t unsignedValue;
        double realValue;
    };
    int8_t type;
    bool isUInt64() const;
};

inline bool IsIntegral(double number)
{
    double integerPart;
    return modf(number, &integerPart) == 0.0;
}

bool Value::isUInt64() const
{
    switch (type)
    {
    case Value::SignedInteger:
        return signedValue >= 0;
    case Value::UnsignedInteger:
        return true;
    case Value::Real:
        return realValue >= 0.0 &&
               realValue < 18446744073709551616.0 &&
               IsIntegral(realValue);
    default:
        return false;
    }
}
}   // namespace ns_Json_Value_isUInt64

// @f4 0x141498860  jsoncpp/src/lib_json/jsoncpp.cpp:3623
namespace ns_Json_Value_isUInt {
// src: PC_PDB_2019 0x141498860
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::isUInt)

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
typedef long long Int64;
typedef unsigned long long UInt64;
class Value {
public:
  bool isInt() const;
  bool isInt64() const;
  bool isUInt() const;
private:
  union ValueHolder {
    Int64 int_;
    UInt64 uint_;
    double real_;
    bool bool_;
    char* string_;
    void* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
};
static bool IsIntegral(double d) {
  double integral_part;
  return modf(d, &integral_part) == 0.0;
}
bool Value::isUInt() const {
  switch (type_) {
  case intValue:
    return value_.int_ >= 0 && UInt64(value_.int_) <= UInt64(0xffffffffU);
  case uintValue:
    return value_.uint_ <= 0xffffffffU;
  case realValue:
    return value_.real_ >= 0 && value_.real_ <= 0xffffffffU &&
           IsIntegral(value_.real_);
  default:
    break;
  }
  return false;
}
}
}   // namespace ns_Json_Value_isUInt

// @f4 0x141498900  jsoncpp/src/lib_json/jsoncpp.cpp:3403
unsigned int Json_Value_size(void* object);

// src: reasoned; true when the index is below Json_Value_size's count. Name unknown.
bool Json_Value_isValidIndex(void* object, unsigned int index)
{
    return index < Json_Value_size(object);
}

// @f4 0x141498a40  VC/xtree:1571
void* std_Tree_Lbound_Tmap_traits(void* object, void* key);

// src: reasoned; stores std_Tree_Lbound_Tmap_traits's result in *result and returns result. Name unknown.
void** std_Tree_lower_bound_Tmap_traits(void* object, void** result, void* key)
{
    *result = std_Tree_Lbound_Tmap_traits(object, key);
    return result;
}

// @f4 0x141498a60  VC/xtree:1571
void* std_Tree_Lbound_char(void* object, void* key);

// src: reasoned; stores std_Tree_Lbound_char's result in *result and returns result. Name unknown.
void** std_Tree_lower_bound_char(void* object, void** result, void* key)
{
    *result = std_Tree_Lbound_char(object, key);
    return result;
}

// @f4 0x141498a80  jsoncpp/src/lib_json/jsoncpp.cpp:3911
namespace ns_Json_Path_make {
// src: PC_PDB_2019 0x141498a80
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Path::make)

namespace Json {
class Value {
public:
  Value& operator[](unsigned int index);
  Value& operator[](const std::string& key) { return resolveReference(key.data(), key.data() + key.length()); }
private:
  friend class Path;
  Value& resolveReference(const char* key, const char* end);
private:
  char opaque_[0x28];
};
class PathArgument {
public:
  enum Kind { kindNone = 0, kindIndex, kindKey };
  std::string key_;
  unsigned int index_;
  Kind kind_;
};
class Path {
public:
  typedef std::vector<const PathArgument*> InArgs;
  typedef std::vector<PathArgument> Args;
  Value& make(Value& root) const;
private:
  Args args_;
};

Value& Path::make(Value& root) const {
  Value* node = &root;
  for (Args::const_iterator it = args_.begin(); it != args_.end(); ++it) {
    const PathArgument& arg = *it;
    if (arg.kind_ == PathArgument::kindIndex) {
      node = &((*node)[arg.index_]);
    } else if (arg.kind_ == PathArgument::kindKey) {
      node = &((*node)[arg.key_]);
    }
  }
  return *node;
}
}
}   // namespace ns_Json_Path_make
