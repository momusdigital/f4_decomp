// Functions of jsoncpp/lib_json/jsoncpp in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string>
#include <map>
#include <stdlib.h>
#include <deque>
#include <stack>
#include <string.h>

// @f4 0x1414990d0  jsoncpp/src/lib_json/jsoncpp.cpp:2297
namespace ns_Json_ValueIteratorBase_name {
// src: PC_PDB_2019 0x1414990d0
// src: jsoncpp 1.6.2 src/lib_json/json_valueiterator.inl (ValueIteratorBase::name)

namespace Json {
char* duplicateStringValue(const char* value, size_t length);
class Value {
public:
  class CZString {
  public:
    enum DuplicationPolicy { noDuplication = 0, duplicate, duplicateOnCopy };
    CZString(CZString const& other)
      : cstr_(other.storage_.policy_ != noDuplication && other.cstr_ != 0
                  ? duplicateStringValue(other.cstr_, other.storage_.length_)
                  : other.cstr_) {
      storage_.policy_ = (other.cstr_
                 ? (other.storage_.policy_ == noDuplication
                     ? noDuplication : duplicate)
                 : other.storage_.policy_);
      storage_.length_ = other.storage_.length_;
    }
    ~CZString() {
      if (cstr_ && storage_.policy_ == duplicate)
        free(const_cast<char*>(cstr_));
    }
    bool operator<(CZString const& other) const;
    unsigned int index() const { return index_; }
    char const* data() const { return cstr_; }
    unsigned length() const { return storage_.length_; }
  private:
    struct StringStorage {
      DuplicationPolicy policy_ : 2;
      unsigned length_ : 30;
    };
    char const* cstr_;
    union {
      unsigned int index_;
      StringStorage storage_;
    };
  };
  typedef std::map<CZString, Value> ObjectValues;
private:
  char opaque_[0x28];
};
class ValueIteratorBase {
public:
  unsigned int index() const;
  std::string name() const;
  char const* memberName(char const** end) const;
private:
  Value::ObjectValues::iterator current_;
  bool isNull_;
};
char const* ValueIteratorBase::memberName(char const** end) const {
  const char* name = (*current_).first.data();
  if (!name) {
    *end = 0;
    return 0;
  }
  *end = name + (*current_).first.length();
  return name;
}
std::string ValueIteratorBase::name() const {
  char const* key;
  char const* end;
  key = memberName(&end);
  if (!key) return std::string();
  return std::string(key, end);
}
}
}   // namespace ns_Json_ValueIteratorBase_name

// @f4 0x141499140  jsoncpp/src/lib_json/jsoncpp.cpp:2081
namespace ns_Json_CharReaderBuilder_newCharReader {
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

namespace Json
{
    class Value;
}

// Value::nullRef
extern const Json::Value& Json_Value_nullRef;

// JsonCpp 1.6.2, amalgamated into jsoncpp.cpp: the parts this function uses.
namespace Json
{
    typedef char Char;

    class Value
    {
    public:
        Value const* find(char const* key, char const* end) const;

        /// Access an object value by name, returns null if there is no member with that name.
        const Value& operator[](const char* key) const
        {
            Value const* found = find(key, key + strlen(key));
            if (!found)
                return Json_Value_nullRef;
            return *found;
        }

        bool asBool() const;
        int asInt() const;

    private:
        void* value_;
        int bits_;
        void* comments_;
        ptrdiff_t start_;
        ptrdiff_t limit_;
    };

    class OurFeatures
    {
    public:
        static OurFeatures all()
        {
            return OurFeatures();
        }

        OurFeatures()
            : allowComments_(true), strictRoot_(false), allowDroppedNullPlaceholders_(false),
              allowNumericKeys_(false), allowSingleQuotes_(false), failIfExtra_(false)
        {
        }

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

        OurReader(OurFeatures const& features)
            : errors_(), document_(), begin_(), end_(), current_(), lastValueEnd_(),
              lastValue_(), commentsBefore_(), stackDepth_(0), features_(features), collectComments_()
        {
        }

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
        OurFeatures const features_;
        bool collectComments_;
    };

    class CharReader
    {
    public:
        virtual ~CharReader() {}
        virtual bool parse(char const* beginDoc, char const* endDoc, Value* root, std::string* errs) = 0;

        class Factory
        {
        public:
            virtual ~Factory() {}
            virtual CharReader* newCharReader() const = 0;
        };
    };

    class OurCharReader : public CharReader
    {
        bool const collectComments_;
        OurReader reader_;

    public:
        OurCharReader(bool collectComments, OurFeatures const& features)
            : collectComments_(collectComments), reader_(features)
        {
        }
        bool parse(char const* beginDoc, char const* endDoc, Value* root, std::string* errs);
    };

    class CharReaderBuilder : public CharReader::Factory
    {
    public:
        Value settings_;

        virtual ~CharReaderBuilder();
        virtual CharReader* newCharReader() const;
    };

    // src: PC_PDB_2019 0x141499140
    CharReader* CharReaderBuilder::newCharReader() const
    {
        bool collectComments = settings_["collectComments"].asBool();
        OurFeatures features = OurFeatures::all();
        features.allowComments_ = settings_["allowComments"].asBool();
        features.strictRoot_ = settings_["strictRoot"].asBool();
        features.allowDroppedNullPlaceholders_ = settings_["allowDroppedNullPlaceholders"].asBool();
        features.allowNumericKeys_ = settings_["allowNumericKeys"].asBool();
        features.allowSingleQuotes_ = settings_["allowSingleQuotes"].asBool();
        features.stackLimit_ = settings_["stackLimit"].asInt();
        features.failIfExtra_ = settings_["failIfExtra"].asBool();
        features.rejectDupKeys_ = settings_["rejectDupKeys"].asBool();
        return new OurCharReader(collectComments, features);
    }
}
}   // namespace ns_Json_CharReaderBuilder_newCharReader

// @f4 0x141499dd0  jsoncpp/src/lib_json/jsoncpp.cpp:270
// The engine's small string: 16 inline bytes (or the heap pointer) followed by
// the size and the capacity.  src: reasoned name (layout from the SSO test)
union StringData {
    char buffer[16];  // 0x00
    char* heap;       // 0x00
};

struct EngineString {
    StringData data;   // 0x00
    uint64_t size;     // 0x10
    uint64_t capacity; // 0x18

    const char* c_str() const
    {
        return capacity >= 16 ? data.heap : data.buffer;
    }
};

// The named object: the string at +0x50.  src: reasoned name
struct NamedOwner {
    unsigned char unknown000[0x50];
    EngineString name;  // 0x50
};

// Replaces the string from another one.  src: traced callee
extern "C" void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(EngineString* self, const EngineString* right,
                              size_t position, size_t count);
// Starts a text range parse on the owner.  src: traced callee
extern "C" void Json_Reader_parse_jsoncpp(void* self, const char* begin, const char* end,
                              void* argument, bool flag);

// Replaces the owner's name and restarts the range parse over it.
// src: reasoned name
void Json_Reader_parse_basic_string(NamedOwner* self, const EngineString& name, void* argument, bool flag)
{
    if (&self->name != &name)
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(&self->name, &name, 0, (size_t)-1);

    const char* text = self->name.c_str();
    Json_Reader_parse_jsoncpp(self, text, text + self->name.size, argument, flag);
}
