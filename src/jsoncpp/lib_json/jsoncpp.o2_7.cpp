// Functions of jsoncpp/lib_json/jsoncpp in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string>
#include <vector>

// @f4 0x1414a2410  jsoncpp/src/lib_json/jsoncpp.cpp:4034
void Json_valueToString_int64(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 Json_valueToString_int(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Json_valueToString_int64(auiArg0, (int)((unsigned int)auiArg1), auiArg2, auiArg3, 0);
	return auiArg0;
}

// @f4 0x1414a2440  jsoncpp/src/lib_json/jsoncpp.cpp:4038
struct Object1414a2440 {
    Object1414a2440* Json_valueToString_uint(uint32_t value, void* c, void* d);
};
void Json_valueToString_uint64(Object1414a2440* object, uint64_t value, void* c, void* d, uint32_t e);

Object1414a2440* Object1414a2440::Json_valueToString_uint(uint32_t value, void* c, void* d)
{
    Json_valueToString_uint64(this, value, c, d, 0);
    return this;
}

// @f4 0x1414a2740  jsoncpp/src/lib_json/jsoncpp.cpp:4081
namespace ns_Json_valueToString_bool {
// src: PC_PDB_2019 0x1414a2740
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (valueToString(bool))

namespace Json {
std::string valueToString(bool value) { return value ? "true" : "false"; }
}
}   // namespace ns_Json_valueToString_bool

// @f4 0x1414a27a0  jsoncpp/src/lib_json/jsoncpp.cpp:2556
struct StandInStruct {
    uint8_t pad0[0x18];
    void* field18;
    uint8_t pad20[0x10];
    uint64_t field30;
};

void* Json_Exception_what(StandInStruct* obj)
{
    void* result = &obj->field18;
    if (obj->field30 >= 0x10) {
        result = *reinterpret_cast<void**>(result);
    }
    return result;
}

// @f4 0x1414a27b0  jsoncpp/src/lib_json/jsoncpp.cpp:4784
namespace ns_Json_BuiltStyledStreamWriter_write {
struct BuiltStyledStreamWriter;

struct Member28_Object
{
	char data[0x38];
};

struct Memberb8_Object
{
	char data[0x20];
};

struct BuiltStyledStreamWriter
{
	char pad00[0x8];
	unsigned __int64 sout_;
	char pad10[0x18];
	Member28_Object indentString_;
	unsigned __int64 indentation___Mysize;
	char pad68[0x50];
	Memberb8_Object endingLineFeedSymbol_;
	unsigned char ud8;
};

extern char str_empty[];
void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(void*, void*, unsigned int);
void Json_BuiltStyledStreamWriter_writeCommentBeforeValue(BuiltStyledStreamWriter*, unsigned __int64);
unsigned __int64 std_operator_cast_std_char_traits_char_jsoncpp(unsigned __int64, unsigned char);
void std_operator_cast_char_std_char_traits_char_std_allocator_char(unsigned __int64, void*);
void Json_BuiltStyledStreamWriter_writeValue(BuiltStyledStreamWriter*, unsigned __int64);
void Json_BuiltStyledStreamWriter_writeCommentAfterValueOnSameLine(BuiltStyledStreamWriter*, unsigned __int64);

unsigned int Json_BuiltStyledStreamWriter_write(BuiltStyledStreamWriter* apThis, unsigned __int64 root, unsigned __int64 sout)
{
	apThis->ud8 = apThis->ud8 & 0xfe;
	apThis->ud8 = apThis->ud8 | 2;
	apThis->sout_ = sout;
	std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&apThis->indentString_, str_empty, 0);
	Json_BuiltStyledStreamWriter_writeCommentBeforeValue(apThis, root);
	if (!(apThis->ud8 & 2))
	{
	if (apThis->indentation___Mysize)
	{
	unsigned __int64 jsoncpp = std_operator_cast_std_char_traits_char_jsoncpp(apThis->sout_, 0xa);
	std_operator_cast_char_std_char_traits_char_std_allocator_char(jsoncpp, &apThis->indentString_);
	}
	}
	apThis->ud8 = apThis->ud8 | 2;
	Json_BuiltStyledStreamWriter_writeValue(apThis, root);
	Json_BuiltStyledStreamWriter_writeCommentAfterValueOnSameLine(apThis, root);
	std_operator_cast_char_std_char_traits_char_std_allocator_char(apThis->sout_, &apThis->endingLineFeedSymbol_);
	apThis->sout_ = 0;
	return 0;
}
}   // namespace ns_Json_BuiltStyledStreamWriter_write

// @f4 0x1414a2870  jsoncpp/src/lib_json/jsoncpp.cpp:4240
namespace ns_Json_FastWriter_write {
struct String_1414a2870
{
    union { char buf[16]; char* ptr; };
    uint64_t size;
    uint64_t cap;
};

void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(String_1414a2870* self, const char* s, uint64_t n, uint64_t extra, int zero);
void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(String_1414a2870* self, const String_1414a2870* src, uint64_t pos, uint64_t n);
void std_basic_string_char_std_char_traits_char_std_allocator_char_append_jsoncpp(String_1414a2870* self, const char* s, int flag);

class FastWriter
{
public:
    virtual void v00();
    virtual String_1414a2870* Json_FastWriter_write(String_1414a2870* result, void* root, uint64_t extra);   // slot 1

    void Json_FastWriter_writeValue(void* root);

    String_1414a2870 document_;      // 0x08
    char pad28[2];
    bool omitEndingLineFeed_;        // 0x2a
};

extern const char str_empty[];
extern const char str_empty_12[];

String_1414a2870* FastWriter::Json_FastWriter_write(String_1414a2870* result, void* root, uint64_t extra)
{
    std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&document_, str_empty, 0, extra, 0);
    Json_FastWriter_writeValue(root);
    if (!omitEndingLineFeed_)
        std_basic_string_char_std_char_traits_char_std_allocator_char_append_jsoncpp(&document_, str_empty_12, 1);
    result->cap = 15;
    result->size = 0;
    result->buf[0] = 0;
    std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(result, &document_, 0, (uint64_t)-1);
    return result;
}
}   // namespace ns_Json_FastWriter_write

// @f4 0x1414a2910  jsoncpp/src/lib_json/jsoncpp.cpp:4517
namespace ns_Json_StyledStreamWriter_write {
struct StyledStreamWriter;

struct Member20_Object
{
	char data[0x48];
};

struct StyledStreamWriter
{
	char pad00[0x18];
	unsigned __int64 document_;
	Member20_Object indentString_;
	unsigned char u68;
    void write(unsigned __int64 auiArg1, unsigned __int64 auiArg2);
};

extern char str_empty[];
extern char str_empty_12[];
void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(void*, void*, unsigned int);
void Json_StyledStreamWriter_writeCommentBeforeValue(StyledStreamWriter*, unsigned __int64);
unsigned __int64 std_operator_cast_std_char_traits_char_jsoncpp(unsigned __int64, unsigned char);
void std_operator_cast_char_std_char_traits_char_std_allocator_char(unsigned __int64, void*);
void Json_StyledStreamWriter_writeValue(StyledStreamWriter*, unsigned __int64);
void Json_StyledStreamWriter_writeCommentAfterValueOnSameLine(StyledStreamWriter*, unsigned __int64);
unsigned __int64 std_operator_cast_std_char_traits_char_Debris(unsigned __int64, void*);

void StyledStreamWriter::write(unsigned __int64 out, unsigned __int64 root)
{
	u68 = u68 & 0xfe;
	document_ = out;
	std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&indentString_, str_empty, 0);
	u68 = u68 | 2;
	Json_StyledStreamWriter_writeCommentBeforeValue(this, root);
	if (!(u68 & 2))
	{
	unsigned __int64 jsoncpp = std_operator_cast_std_char_traits_char_jsoncpp(document_, 0xa);
	std_operator_cast_char_std_char_traits_char_std_allocator_char(jsoncpp, &indentString_);
	}
	u68 = u68 | 2;
	Json_StyledStreamWriter_writeValue(this, root);
	Json_StyledStreamWriter_writeCommentAfterValueOnSameLine(this, root);
	unsigned __int64 debris = std_operator_cast_std_char_traits_char_Debris(document_, str_empty_12);
	unsigned __int64 v0 = debris;
	document_ = 0;
}
}   // namespace ns_Json_StyledStreamWriter_write

// @f4 0x1414a29b0  jsoncpp/src/lib_json/jsoncpp.cpp:4302
namespace ns_Json_StyledWriter_write {
// src: PC_PDB_2019 0x1414a29b0
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (StyledWriter::write)

namespace Json {
class Value {
private:
  char opaque_[0x28];
};
class Writer {
public:
  virtual ~Writer();
};
class StyledWriter : public Writer {
public:
  std::string write(const Value& root);
private:
  void writeValue(const Value& value);
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);
  std::vector<std::string> childValues_;
  std::string document_;
  std::string indentString_;
  int rightMargin_;
  int indentSize_;
  bool addChildValues_;
};

std::string StyledWriter::write(const Value& root) {
  document_ = "";
  addChildValues_ = false;
  indentString_ = "";
  writeCommentBeforeValue(root);
  writeValue(root);
  writeCommentAfterValueOnSameLine(root);
  document_ += "\n";
  return document_;
}
}
}   // namespace ns_Json_StyledWriter_write
