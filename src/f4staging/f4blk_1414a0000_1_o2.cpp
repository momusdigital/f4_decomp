// src/f4staging/f4blk_1414a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string>
#include <vector>
#include <set>

// @f4 0x1414a1000
namespace f4m_1414a1000 {
// src: PC_PDB_2019 0x1414a1000
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (StyledWriter::unindent)

extern wchar_t DAT_142db8898[];
extern wchar_t DAT_142db95a0[];
extern void (__cdecl* DAT_142c17b18)(const wchar_t*, const wchar_t*, unsigned int);

namespace Json {
class Writer {
public:
  virtual ~Writer();
};
class StyledWriter : public Writer {
public:
  void unindent();
private:
  std::vector<std::string> childValues_;
  std::string document_;
  std::string indentString_;
  int rightMargin_;
  int indentSize_;
  bool addChildValues_;
};

void StyledWriter::unindent() {
  if (!(int(indentString_.size()) >= indentSize_)) DAT_142c17b18(DAT_142db95a0, DAT_142db8898, 4469);
  indentString_.resize(indentString_.size() - indentSize_);
}
}
}   // namespace f4m_1414a1000

// @f4 0x1414a1070
namespace f4m_1414a1070 {
struct Record_1414a1070 { unsigned char unknown[0x18]; unsigned flags; };

Record_1414a1070* FUN_1414a1070(Record_1414a1070* self)
{
    self->flags |= 4;
    return self;
}
}   // namespace f4m_1414a1070

// @f4 0x1414a1080
namespace f4m_1414a1080 {
// src: PC_PDB_2019 0x1414a1080
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (CharReaderBuilder::validate)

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
extern const Value& DAT_145adfa90;

class Value {
public:
  typedef std::vector<std::string> Members;


  class ObjectValues {
  public:
    ObjectValues();
    ~ObjectValues();
  };
  // src: JsonCpp 1.6.2 json_value.cpp
  Value(ValueType type = nullValue) {
    initBasic(type);
    switch (type) {
    case nullValue:
      break;
    case arrayValue:
    case objectValue:
      value_.map_ = new ObjectValues();
      break;
    default:
      break;
    }
  }
  Value(const Value& other);
  ~Value();
  Value& operator=(Value other);
  const Value& operator[](const std::string& key) const {
    const Value* found = find(key.data(), key.data() + key.length());
    if (!found)
      return DAT_145adfa90;
    return *found;
  }
  Value& operator[](const std::string& key) { return resolveReference(key.data(), key.data() + key.length()); }
  __declspec(noalias) Members getMemberNames() const;   // Q14: noalias chosen for the bytes
  unsigned int size() const;
  const Value* find(const char* key, const char* end) const;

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
    void* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  size_t start_;
  size_t limit_;
};

void FUN_141497210(std::set<std::string>* valid_keys);

class CharReaderBuilder {
public:
  virtual ~CharReaderBuilder();
  bool validate(Value* invalid) const;
  Value settings_;
};

bool CharReaderBuilder::validate(Value* invalid) const {
  Value my_invalid;
  if (!invalid)
    invalid = &my_invalid;
  Value& inv = *invalid;
  std::set<std::string> valid_keys;
  FUN_141497210(&valid_keys);
  Value::Members keys = settings_.getMemberNames();
  size_t n = keys.size();
  for (size_t i = 0; i < n; ++i) {
    std::string const& key = keys[i];
    if (valid_keys.find(key) == valid_keys.end()) {
      inv[key] = settings_[key];
    }
  }
  return 0u == inv.size();
}

}
}   // namespace f4m_1414a1080

// @f4 0x1414a1430
namespace f4m_1414a1430 {
// src: PC_PDB_2019 0x1414a1430
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (StreamWriterBuilder::validate)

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
extern const Value& DAT_145adfa90;

class Value {
public:
  typedef std::vector<std::string> Members;


  class ObjectValues {
  public:
    ObjectValues();
    ~ObjectValues();
  };
  // src: JsonCpp 1.6.2 json_value.cpp
  Value(ValueType type = nullValue) {
    initBasic(type);
    switch (type) {
    case nullValue:
      break;
    case arrayValue:
    case objectValue:
      value_.map_ = new ObjectValues();
      break;
    default:
      break;
    }
  }
  Value(const Value& other);
  ~Value();
  Value& operator=(Value other);
  const Value& operator[](const std::string& key) const {
    const Value* found = find(key.data(), key.data() + key.length());
    if (!found)
      return DAT_145adfa90;
    return *found;
  }
  Value& operator[](const std::string& key) { return resolveReference(key.data(), key.data() + key.length()); }
  __declspec(noalias) Members getMemberNames() const;   // Q14: noalias chosen for the bytes
  unsigned int size() const;
  const Value* find(const char* key, const char* end) const;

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
    void* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  size_t start_;
  size_t limit_;
};

void FUN_141497590(std::set<std::string>* valid_keys);

class StreamWriterBuilder {
public:
  virtual ~StreamWriterBuilder();
  bool validate(Value* invalid) const;
  Value settings_;
};

bool StreamWriterBuilder::validate(Value* invalid) const {
  Value my_invalid;
  if (!invalid)
    invalid = &my_invalid;
  Value& inv = *invalid;
  std::set<std::string> valid_keys;
  FUN_141497590(&valid_keys);
  Value::Members keys = settings_.getMemberNames();
  size_t n = keys.size();
  for (size_t i = 0; i < n; ++i) {
    std::string const& key = keys[i];
    if (valid_keys.find(key) == valid_keys.end()) {
      inv[key] = settings_[key];
    }
  }
  return 0u == inv.size();
}

}
}   // namespace f4m_1414a1430
