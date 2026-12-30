// Functions of jsoncpp/lib_json/jsoncpp in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <cassert>
#include <sstream>
#include <string>
#include <deque>
#include <algorithm>
#include <map>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <vector>

// @f4 0x14149e270  jsoncpp/src/lib_json/jsoncpp.cpp:1915
uint64_t Json_OurReader_readToken(uint64_t, uint64_t);
uint64_t std_deque_resize_OurReader(uint64_t, uint64_t);

uint8_t Json_OurReader_recoverFromError(int64_t self,int skipUntilToken)

{
  int value1;
  char readToken;
  uint64_t ourReader;
  int aiStack_28 [8];

  value1 = *(int *)(self + 0x48);
  do {
    readToken = (char)(Json_OurReader_readToken((uint64_t)(self),(uint64_t)(aiStack_28)));
    if (readToken == '\0') {
      std_deque_resize_OurReader((uint64_t)(self + 0x28),(uint64_t)((int64_t)value1));
    }
  } while ((aiStack_28[0] != skipUntilToken) && (aiStack_28[0] != 0));
  ourReader = std_deque_resize_OurReader((uint64_t)(self + 0x28),(uint64_t)((int64_t)value1));
  return static_cast<uint8_t>(ourReader & 0xffffffffffffff00);
}

// @f4 0x14149e2e0  jsoncpp/src/lib_json/jsoncpp.cpp:952
uint64_t Json_Reader_readToken(uint64_t, uint64_t);
uint64_t std_deque_resize_Reader(uint64_t, uint64_t);

uint8_t Json_Reader_recoverFromError(int64_t self,int skipUntilToken)

{
  int value1;
  char readToken;
  uint64_t reader;
  int aiStack_28 [8];

  value1 = *(int *)(self + 0x48);
  do {
    readToken = (char)(Json_Reader_readToken((uint64_t)(self),(uint64_t)(aiStack_28)));
    if (readToken == '\0') {
      std_deque_resize_Reader((uint64_t)(self + 0x28),(uint64_t)((int64_t)value1));
    }
  } while ((aiStack_28[0] != skipUntilToken) && (aiStack_28[0] != 0));
  reader = std_deque_resize_Reader((uint64_t)(self + 0x28),(uint64_t)((int64_t)value1));
  return static_cast<uint8_t>(reader & 0xffffffffffffff00);
}

// @f4 0x14149e520  jsoncpp/src/lib_json/jsoncpp.cpp:3503
uint64_t Json_Value_removeMember_jsoncpp(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t Json_Value_removeMember_basic_string(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3 + 0x18);
    if (value1 < 16) {
        const uint64_t callResult1 = Json_Value_removeMember_jsoncpp(arg1, arg2, arg3, arg4, 0);
        return arg2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint64_t callResult1 = Json_Value_removeMember_jsoncpp(arg1, arg2, value2, arg4, 0);
    return arg2;
}

// @f4 0x14149e550  jsoncpp/src/lib_json/jsoncpp.cpp:3492
namespace ns_Json_Value_removeMember_jsoncpp {
// 0x14149e550

extern const char str_in_Json_Value_removeMember_requires_obje[];
extern const wchar_t str_false_oss_str_c_str[];
extern const wchar_t str_src_lib_json_jsoncpp_cpp[];

namespace Json {
class Value {
public:
    enum ValueType { nullValue = 0, objectValue = 7 };
    uint64_t value;
    ValueType type : 8;
    unsigned int allocated : 1;
    uint32_t padC;
    uint64_t comments;
    uint64_t start;
    uint64_t limit;

    class ObjectValues { public: ObjectValues(); ~ObjectValues(); };
    Value(ValueType type = nullValue) : type(type), allocated(0), comments(0), start(0), limit(0) {
        if (type == objectValue)
            value = reinterpret_cast<uint64_t>(new ObjectValues());
    }
    Value(const Value& other);
    ~Value();
    bool removeMember(const char* key, const char* cend, Value* removed);
    Value Json_Value_removeMember_jsoncpp(const char* key);
};
}

extern Json::Value* Json_Value_nullRef;

Json::Value Json::Value::Json_Value_removeMember_jsoncpp(const char* key) {
    if (!(type == nullValue || type == objectValue)) {
        std::ostringstream oss;
        oss << str_in_Json_Value_removeMember_requires_obje;
        _wassert(str_false_oss_str_c_str, str_src_lib_json_jsoncpp_cpp, 0xda6);
        std::abort();
    }
    if (type == nullValue) {
        return *Json_Value_nullRef;
    }
    Value removed;
    removeMember(key, key + std::strlen(key), &removed);
    return removed;
}
}   // namespace ns_Json_Value_removeMember_jsoncpp

// @f4 0x14149e880  VC/xstring:1761
extern "C" bool std_basic_string_char_std_char_traits_char_std_allocator_char_Grow(void* self, uint64_t index, uint8_t flag);

struct std_basic_string_char_std_char_traits_char_std_allocator_char_reserve_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t length;
    uint64_t capacity;
};

extern "C" void std_basic_string_char_std_char_traits_char_std_allocator_char_reserve(std_basic_string_char_std_char_traits_char_std_allocator_char_reserve_Struct* self, uint64_t index)
{
    uint64_t length = self->length;
    if (length > index) {
        return;
    }
    if (self->capacity == index) {
        return;
    }
    if (!std_basic_string_char_std_char_traits_char_std_allocator_char_Grow(self, index, 1)) {
        return;
    }
    self->length = length;
    uint8_t* data;
    if (self->capacity < 0x10) {
        data = reinterpret_cast<uint8_t*>(self);
    } else {
        data = *reinterpret_cast<uint8_t**>(self);
    }
    data[length] = 0;
}

// @f4 0x14149e8d0  VC/vector:956
namespace ns_std_vector_reserve_basic_string {
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

struct Element_14149e8d0 {
    void* unk[4];
};

// src: reasoned (std::vector layout) of 32-byte elements
struct Vector_14149e8d0 {
    Element_14149e8d0* first;  // 00
    Element_14149e8d0* last;   // 08
    Element_14149e8d0* end;    // 10
};

void std_vector_Reallocate_basic_string(Vector_14149e8d0* v, unsigned long long count);

// src: a string in the executable ("vector<T> too long"): std::vector::reserve for 32-byte elements. Name unknown.
void std_vector_reserve_basic_string(Vector_14149e8d0* v, unsigned long long _Count)
{
    if ((unsigned long long)(v->end - v->first) < _Count) {
        if (_Count > 0x7ffffffffffffff) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_basic_string(v, _Count);
    }
}
}   // namespace ns_std_vector_reserve_basic_string

// @f4 0x14149e970  VC/deque:1345
namespace ns_std_deque_resize_OurReader {
// src: PC_PDB_2019 0x14149e970
// src: VS2012 <deque> resize(size_type), instantiated for jsoncpp 1.6.2 OurReader::ErrorInfo

namespace Json {

class OurReader {
public:
  typedef const char* Location;
  class Token {
  public:
    int type_;
    Location start_;
    Location end_;
  };
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };

  // deque::begin() for this type is not in the symbol map: named by its address
  class Errors : public std::deque<ErrorInfo> {
  public:
    iterator std_deque_begin_OurReader_jsoncpp();
    void std_deque_resize_OurReader(size_type newsize);
  };
};

void OurReader::Errors::std_deque_resize_OurReader(size_type _Newsize) {
  if (_Newsize < this->_Mysize)
    erase(std_deque_begin_OurReader_jsoncpp() + _Newsize, end());
  else if (this->_Mysize < _Newsize) {
    _Alty _Alval(this->_Getal());
    this->_Orphan_all();
    while (this->_Mysize < _Newsize) {
      if (this->_Mapsize <= this->_Mysize + 1)
        _Growmap(1);
      this->_Myoff &= this->_Mapsize - 1;
      size_type newoff = this->_Myoff + this->_Mysize;
      size_type block = this->_Getblock(newoff);
      if (this->_Map[block] == pointer())
        this->_Map[block] = this->_Getal().allocate(1);
      std::_Uninitialized_default_fill_n(this->_Map[block] + newoff % 1, 1, _Alval);
      ++this->_Mysize;
    }
  }
}

}
}   // namespace ns_std_deque_resize_OurReader

// @f4 0x14149eb50  VC/deque:1345
namespace ns_std_deque_resize_Reader {
// src: PC_PDB_2019 0x14149eb50
// src: VS2012 <deque> resize(size_type), instantiated for jsoncpp 1.6.2 Reader::ErrorInfo

namespace Json {

class Reader {
public:
  typedef const char* Location;
  class Token {
  public:
    int type_;
    Location start_;
    Location end_;
  };
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };

  // deque::begin() and end() for this type are not in the symbol map: named by its address
  class Errors : public std::deque<ErrorInfo> {
  public:
    iterator std_deque_begin_Reader_jsoncpp();
    iterator std_deque_Json_Reader_ErrorInfo_std_allocator_Json_Reader_ErrorInfo_end();
    void std_deque_resize_Reader(size_type newsize);
  };
};

void Reader::Errors::std_deque_resize_Reader(size_type _Newsize) {
  if (_Newsize < this->_Mysize)
    erase(std_deque_begin_Reader_jsoncpp() + _Newsize, std_deque_Json_Reader_ErrorInfo_std_allocator_Json_Reader_ErrorInfo_end());
  else if (this->_Mysize < _Newsize) {
    _Alty _Alval(this->_Getal());
    this->_Orphan_all();
    while (this->_Mysize < _Newsize) {
      if (this->_Mapsize <= this->_Mysize + 1)
        _Growmap(1);
      this->_Myoff &= this->_Mapsize - 1;
      size_type newoff = this->_Myoff + this->_Mysize;
      size_type block = this->_Getblock(newoff);
      if (this->_Map[block] == pointer())
        this->_Map[block] = this->_Getal().allocate(1);
      std::_Uninitialized_default_fill_n(this->_Map[block] + newoff % 1, 1, _Alval);
      ++this->_Mysize;
    }
  }
}

}
}   // namespace ns_std_deque_resize_Reader

// @f4 0x14149ed30  jsoncpp/src/lib_json/jsoncpp.cpp:3288
#pragma push_macro("JSON_ASSERT_MESSAGE")
#pragma push_macro("JSON_FAIL_MESSAGE")
namespace ns_Json_Value_resize {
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
    typedef unsigned int ArrayIndex;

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

        ArrayIndex size() const;
        void clear();
        void resize(ArrayIndex newSize);
        Value& operator[](ArrayIndex index);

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

// Value::nullRef
extern const Json::Value& Json_Value_nullRef;

namespace Json
{
    // src: PC_PDB_2019 0x14149ed30
    // Line numbering of the amalgamated source, which the assertions record.
#line 3289 "src\\lib_json\\jsoncpp.cpp"
    void Value::resize(ArrayIndex newSize) {
        JSON_ASSERT_MESSAGE(type_ == nullValue || type_ == arrayValue, "in Json::Value::resize(): requires arrayValue");
        if (type_ == nullValue)
            *this = Value(arrayValue);
        ArrayIndex oldSize = size();
        if (newSize == 0)
            clear();
        else if (newSize > oldSize)
            (*this)[newSize - 1];
        else {
            for (ArrayIndex index = newSize; index < oldSize; ++index) {
                value_.map_->erase(index);
            }
            assert(size() == newSize);
        }
    }
}
}   // namespace ns_Json_Value_resize
#pragma pop_macro("JSON_ASSERT_MESSAGE")
#pragma pop_macro("JSON_FAIL_MESSAGE")

// @f4 0x14149efb0  jsoncpp/src/lib_json/jsoncpp.cpp:3892
namespace ns_Json_Path_resolve_jsoncpp {
// src: PC_PDB_2019 0x14149efb0
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Path::resolve)

namespace Json {
class Value;
}
extern const Json::Value& Json_Value_nullRef;
namespace Json {
class Value {
public:
  Value(const Value& other);
  ~Value();
  bool isArray() const { return type_ == 6; }
  bool isObject() const { return type_ == 7; }
  unsigned int size() const;
  bool isValidIndex(unsigned int index) const { return index < size(); }
  Value const& operator[](unsigned int index) const;
  Value const* find(char const* key, char const* end) const;
  Value const& operator[](std::string const& key) const {
    Value const* found = find(key.data(), key.data() + key.length());
    if (!found) return Json_Value_nullRef;
    return *found;
  }
private:
  char opaque_[0x8];
  signed char type_;
  char opaque2_[0x1f];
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
  typedef std::vector<PathArgument> Args;
  Value resolve(const Value& root, const Value& defaultValue) const;
private:
  Args args_;
};

Value Path::resolve(const Value& root, const Value& defaultValue) const {
  const Value* node = &root;
  for (Args::const_iterator it = args_.begin(); it != args_.end(); ++it) {
    const PathArgument& arg = *it;
    if (arg.kind_ == PathArgument::kindIndex) {
      if (!node->isArray() || !node->isValidIndex(arg.index_))
        return defaultValue;
      node = &((*node)[arg.index_]);
    } else if (arg.kind_ == PathArgument::kindKey) {
      if (!node->isObject())
        return defaultValue;
      node = &((*node)[arg.key_]);
      if (node == &Json_Value_nullRef)
        return defaultValue;
    }
  }
  return *node;
}
}
}   // namespace ns_Json_Path_resolve_jsoncpp
