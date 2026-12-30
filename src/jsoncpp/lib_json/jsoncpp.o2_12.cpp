// Functions of jsoncpp/lib_json/jsoncpp in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string>
#include <map>
#include <stdlib.h>
#include <emmintrin.h>

// @f4 0x141497990  jsoncpp/src/lib_json/jsoncpp.cpp:2290
// src: PC_PDB_2019 0x141497990
// src: jsoncpp 1.6.2 src/lib_json/json_valueiterator.inl (ValueIteratorBase::index)

char* Json_duplicateStringValue(const char* value, size_t length);
namespace Json {

class Value {
public:
  class CZString {
  public:
    enum DuplicationPolicy { noDuplication = 0, duplicate, duplicateOnCopy };
    CZString(CZString const& other)
      : cstr_(other.storage_.policy_ != noDuplication && other.cstr_ != 0
                  ? Json_duplicateStringValue(other.cstr_, other.storage_.length_)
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
unsigned int ValueIteratorBase::index() const {
  const Value::CZString czstring = (*current_).first;
  if (!czstring.data())
    return czstring.index();
  return unsigned int(-1);
}
}

// @f4 0x141497a40  VC/xtree:1135
namespace ns_std_Tree_insert_Tset_traits_basic_string {
// The result that is copied out.
struct Out
{
    void* first;              // 0x00
    uint8_t byte8;            // 0x08
};

struct Result
{
    void* first;              // 0x00
    uint8_t byte8;            // 0x08
};

extern "C" char Nil_obj;
extern "C" Result* std_Tree_Insert_nohint_Tset_traits_basic_string(void* self, void* buffer, void* zero,
                                 void* argument, char value);

// Looks a result up and copies it to the output.
extern "C" Out* std_Tree_insert_Tset_traits_basic_string(void* self, Out* out, void* _Val)
{
    char value = Nil_obj;
    unsigned char buffer[16];
    Result* result = std_Tree_Insert_nohint_Tset_traits_basic_string(self, buffer, 0, _Val, value);
    void* first = result->first;
    out->byte8 = result->byte8;
    out->first = first;
    return out;
}
}   // namespace ns_std_Tree_insert_Tset_traits_basic_string

// @f4 0x141497e10  VC/Set:150
extern uint8_t Nil_obj;
uint64_t std_Tree_Insert_nohint_Tset_traits_basic_string(uint8_t *, uint8_t *, uint64_t, uint8_t *, uint8_t);

uint8_t * std_set_insert_char(uint8_t *self,uint8_t *a1,uint8_t *a2)
{
    uint8_t v1;
    struct { uint64_t *v; } w_v2;
    __m128 s18;

    w_v2.v = (uint64_t *) std_Tree_Insert_nohint_Tset_traits_basic_string (self,(uint8_t *)&s18,0,a2,Nil_obj);
    v1 = *(uint8_t *)(w_v2.v + 1);
    *(uint64_t *)a1 = *w_v2.v;
    a1[8] = v1;
    return a1;
}
