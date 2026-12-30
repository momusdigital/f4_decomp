// Functions of bsdiag/JSONMetaData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <winsock2.h>
#include <Windows.h>
#include <windows.h>
#include <intrin.h>
#include "shared/BlockTree.h"
#include "shared/InstancePool.h"
#include "shared/PoolState.h"
#include "shared/TreeBlock.h"
#include "enums/Json.h"

// @f4 0x14296ecf0  bsdiag/JSONMetaData.cpp:128
namespace ns_BGSJSONUtil_CreateRangedType_JSONMetaData {
extern "C" void* Json_Value_ctor_char_jsoncpp_2(void* self, const char* str);
extern "C" void* Json_Value_operator_index_char_jsoncpp(void* self, const char* str);
extern "C" void* Json_Value_operator_assign(void* self, void* token);
extern "C" void Json_Value_ctor_ValueType(void* self, int a);
extern "C" void CreateRangeT_float_JSONMetaData(void* self, void* token, float f, int i);
extern "C" void Json_Value_dtor(void* self);
extern "C" void* TYPE_FLOAT_JSON_VALUE;
extern "C" void* BGSJSONUtil_TYPE_JSON_NAME;

struct Value {
    uint8_t unk00[0x20];
};

extern "C" Value* BGSJSONUtil_CreateRangedType_JSONMetaData(Value* arParent, float afMin, unsigned int auiFlags)
{
    uint8_t token[0x30];
    void* t = Json_Value_ctor_char_jsoncpp_2(token, static_cast<const char*>(TYPE_FLOAT_JSON_VALUE));
    void* a = Json_Value_operator_index_char_jsoncpp(arParent, static_cast<const char*>(BGSJSONUtil_TYPE_JSON_NAME));
    Json_Value_operator_assign(a, t);
    Json_Value_ctor_ValueType(token, Json::nullValue);
    CreateRangeT_float_JSONMetaData(arParent, token, afMin, auiFlags);
    Json_Value_dtor(token);
    return arParent;
}
}   // namespace ns_BGSJSONUtil_CreateRangedType_JSONMetaData

// @f4 0x14296ed90  bsdiag/JSONMetaData.cpp:134
namespace ns_BGSJSONUtil_CreateRangedType_JSONMetaData_2 {
struct StringToken {
    StringToken* InitFromString(const char* text);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern const char* TYPE_FLOAT_JSON_VALUE;
extern const char* BGSJSONUtil_TYPE_JSON_NAME;

struct ShaderNode;
struct ShaderParam;
ShaderParam* Json_Value_operator_index_char_jsoncpp(ShaderNode* node, const char* name);
void Json_Value_operator_assign(ShaderParam* param, StringToken* token);
void Json_Value_ctor_ValueType(StringToken* token, void* value);
void CreateRangeT_float_JSONMetaData_2(ShaderNode* node, StringToken* token, float a, float b, int32_t c);
void Json_Value_dtor(StringToken* token);

// Binds the default parameter token and forwards the values.
ShaderNode* BGSJSONUtil_CreateRangedType_JSONMetaData_2(ShaderNode* arParent, float afMin, float afMax, unsigned int auiFlags) {
    StringToken token;
    StringToken* initialized = token.InitFromString(TYPE_FLOAT_JSON_VALUE);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arParent, BGSJSONUtil_TYPE_JSON_NAME), initialized);
    Json_Value_ctor_ValueType(&token, 0);
    CreateRangeT_float_JSONMetaData_2(arParent, &token, afMin, afMax, auiFlags);
    Json_Value_dtor(&token);
    return arParent;
}
}   // namespace ns_BGSJSONUtil_CreateRangedType_JSONMetaData_2

// @f4 0x14296ee40  bsdiag/JSONMetaData.cpp:140
namespace ns_BGSJSONUtil_CreateRangedByteType_JSONMetaData {
struct StringToken
{
    StringToken* InitFromString(const char* text);

    char data[0x30];
};

struct Table;
struct Entry;

extern const char* TYPE_BYTE_JSON_VALUE;
extern void* BGSJSONUtil_TYPE_JSON_NAME;

void Json_Value_ctor_ValueType(StringToken* token, int flag);
void Json_Value_dtor(StringToken* token);
Entry* Json_Value_operator_index_char_jsoncpp(Table* table, void* key);
void* Json_Value_operator_assign(Entry* entry, StringToken* token);
void CreateRangeT_unsigned_int_JSONMetaData(Table* table, StringToken* token, uint32_t flag, uint32_t value);

Table* BGSJSONUtil_CreateRangedByteType_JSONMetaData(Table* arParent, uint8_t auiMin, uint32_t auiFlags)
{
    StringToken token;
    StringToken* name = token.InitFromString(TYPE_BYTE_JSON_VALUE);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arParent, BGSJSONUtil_TYPE_JSON_NAME), name);
    Json_Value_ctor_ValueType(&token, Json::nullValue);
    CreateRangeT_unsigned_int_JSONMetaData(arParent, &token, auiMin, auiFlags);
    Json_Value_dtor(&token);
    return arParent;
}
}   // namespace ns_BGSJSONUtil_CreateRangedByteType_JSONMetaData

// @f4 0x14296eee0  bsdiag/JSONMetaData.cpp:146
namespace ns_BGSJSONUtil_CreateRangedByteType_JSONMetaData_2 {
extern "C" void* Json_Value_ctor_char_jsoncpp_2(void* self, const char* str);
extern "C" void* Json_Value_operator_index_char_jsoncpp(void* self, const char* str);
extern "C" void* Json_Value_operator_assign(void* self, void* token);
extern "C" void Json_Value_ctor_ValueType(void* self, int a);
extern "C" void CreateRangeT_unsigned_int_JSONMetaData_2(void* self, void* token, uint32_t a, uint32_t b, uint32_t c);
extern "C" void Json_Value_dtor(void* self);
extern "C" const char* TYPE_BYTE_JSON_VALUE;
extern "C" const char* BGSJSONUtil_TYPE_JSON_NAME;

struct Token {
    uint8_t unk00[0x30];
};

extern "C" void* BGSJSONUtil_CreateRangedByteType_JSONMetaData_2(void* arParent, uint8_t auiMin, uint8_t auiMax, uint32_t auiFlags)
{
    Token token;
    uint8_t edi = auiMax;
    uint32_t ebp = auiFlags;
    uint8_t esi = auiMin;
    void* rbx = Json_Value_ctor_char_jsoncpp_2(&token, TYPE_BYTE_JSON_VALUE);
    void* r = Json_Value_operator_index_char_jsoncpp(arParent, BGSJSONUtil_TYPE_JSON_NAME);
    void* assign = Json_Value_operator_assign(r, rbx);
    Json_Value_ctor_ValueType(&token, Json::nullValue);
    CreateRangeT_unsigned_int_JSONMetaData_2(arParent, &token, (uint32_t)esi, (uint32_t)edi, ebp);
    Json_Value_dtor(&token);
    return arParent;
}
}   // namespace ns_BGSJSONUtil_CreateRangedByteType_JSONMetaData_2

// @f4 0x14296ef90  bsdiag/JSONMetaData.cpp:152
namespace ns_BGSJSONUtil_CreateRangedUnsignedType_JSONMetaData {
extern uint64_t TYPE_UNSIGNED_JSON_VALUE;
extern uint64_t BGSJSONUtil_TYPE_JSON_NAME;
uint64_t Json_Value_ctor_char_jsoncpp_2(uint64_t, uint64_t);
uint64_t Json_Value_operator_index_char_jsoncpp(uint64_t, uint64_t);
void Json_Value_operator_assign(uint64_t, uint64_t);
void Json_Value_ctor_ValueType(uint64_t, uint64_t);
void CreateRangeT_unsigned_int_JSONMetaData(uint64_t, uint64_t, uint64_t, uint64_t);
void Json_Value_dtor(uint64_t);

uint64_t BGSJSONUtil_CreateRangedUnsignedType_JSONMetaData(uint64_t arParent,uint32_t auiMin,uint32_t auiFlags)

{
  uint64_t jsoncpp;
  uint64_t jsoncpp2;
  uint8_t value3 [48];

  jsoncpp = Json_Value_ctor_char_jsoncpp_2((uint64_t)(value3),(uint64_t)(TYPE_UNSIGNED_JSON_VALUE));
  jsoncpp2 = Json_Value_operator_index_char_jsoncpp((uint64_t)(arParent),(uint64_t)(BGSJSONUtil_TYPE_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(jsoncpp2),(uint64_t)(jsoncpp));
  Json_Value_ctor_ValueType((uint64_t)(value3),(uint64_t)(0));
  CreateRangeT_unsigned_int_JSONMetaData((uint64_t)(arParent),(uint64_t)(value3),(uint64_t)(auiMin),(uint64_t)(auiFlags));
  Json_Value_dtor((uint64_t)(value3));
  return arParent;
}
}   // namespace ns_BGSJSONUtil_CreateRangedUnsignedType_JSONMetaData

// @f4 0x14296f030  bsdiag/JSONMetaData.cpp:158
namespace ns_BGSJSONUtil_CreateRangedUnsignedType_JSONMetaData_2 {
struct LocalStringToken {
    uint8_t unk00[0x30];
};

extern const char* TYPE_UNSIGNED_JSON_VALUE;
extern const char* BGSJSONUtil_TYPE_JSON_NAME;

LocalStringToken* Json_Value_ctor_char_jsoncpp_2(LocalStringToken* self, const char* str);
void* Json_Value_operator_index_char_jsoncpp(void* self, const char* str);
void Json_Value_operator_assign(void* a, void* b);
void Json_Value_ctor_ValueType(LocalStringToken* self, int mode);
void CreateRangeT_unsigned_int_JSONMetaData_2(void* self, LocalStringToken* token, int a, int b, int c);
void Json_Value_dtor(LocalStringToken* self);

void* BGSJSONUtil_CreateRangedUnsignedType_JSONMetaData_2(void* arParent, unsigned int auiMin, unsigned int auiMax, unsigned int auiFlags)
{
    LocalStringToken token;
    LocalStringToken* result = Json_Value_ctor_char_jsoncpp_2(&token, TYPE_UNSIGNED_JSON_VALUE);
    void* a = Json_Value_operator_index_char_jsoncpp(arParent, BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_operator_assign(a, result);
    Json_Value_ctor_ValueType(&token, Json::nullValue);
    CreateRangeT_unsigned_int_JSONMetaData_2(arParent, &token, auiMin, auiMax, auiFlags);
    Json_Value_dtor(&token);
    return arParent;
}
}   // namespace ns_BGSJSONUtil_CreateRangedUnsignedType_JSONMetaData_2

// @f4 0x14296f0e0  bsdiag/JSONMetaData.cpp:164
namespace ns_BGSJSONUtil_AttachHelpData {
struct StringToken {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Value {
    uint8_t unk00[0x100];
};

extern uint64_t FRIENDLY_NAME_JSON_NAME;
extern uint64_t DESCRIPTION_JSON_NAME;

extern "C" StringToken* Json_Value_ctor_char_jsoncpp_2(StringToken* token, const char* text);
extern "C" void* Json_Value_operator_index_char_jsoncpp(Value* holder, uint64_t key);
extern "C" void Json_Value_operator_assign(void* object, StringToken* token);

Value* BGSJSONUtil_AttachHelpData(Value* arValue, const char* apName, const char* apDesc)
{
    if (apName)
    {
        StringToken token;
        StringToken* firstToken = Json_Value_ctor_char_jsoncpp_2(&token, apName);
        void* firstObject = Json_Value_operator_index_char_jsoncpp(arValue, FRIENDLY_NAME_JSON_NAME);
        Json_Value_operator_assign(firstObject, firstToken);
    }

    if (apDesc)
    {
        StringToken token;
        StringToken* secondToken = Json_Value_ctor_char_jsoncpp_2(&token, apDesc);
        void* secondObject = Json_Value_operator_index_char_jsoncpp(arValue, DESCRIPTION_JSON_NAME);
        Json_Value_operator_assign(secondObject, secondToken);
    }

    return arValue;
}
}   // namespace ns_BGSJSONUtil_AttachHelpData

// @f4 0x14296f170  bsdiag/JSONMetaData.cpp:173
namespace ns_BGSJSONUtil_CreateBoolType {
extern "C" void* Json_Value_ctor_char_jsoncpp_2(void* self, const char* str);
extern "C" void* Json_Value_operator_index_char_jsoncpp(void* self, const char* str);
extern "C" void* Json_Value_operator_assign(void* self, void* token);

extern "C" void* TYPE_BOOLEAN_JSON_VALUE;
extern "C" void* BGSJSONUtil_TYPE_JSON_NAME;

extern "C" void* BGSJSONUtil_CreateBoolType(void* arValue)
{
    uint8_t token[0x30];
    void* result = Json_Value_ctor_char_jsoncpp_2(token, (const char*)TYPE_BOOLEAN_JSON_VALUE);
    void* obj = Json_Value_operator_index_char_jsoncpp(arValue, (const char*)BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_operator_assign(obj, result);
    return arValue;
}
}   // namespace ns_BGSJSONUtil_CreateBoolType

// @f4 0x14296f1c0  bsdiag/JSONMetaData.cpp:179
namespace ns_BGSJSONUtil_CreateFloatType {
// BGSJSONUtil_CreateFloatType: builds a token from the first registered string and adds it to the list
// selected by the second registered string.

struct StringToken
{
    StringToken* InitFromString(const char* a_text);

    unsigned char data[0x30];
};

struct TokenList
{
    void Json_Value_operator_assign(StringToken* a_token);
};

extern const char* TYPE_FLOAT_JSON_VALUE;
extern const char* BGSJSONUtil_TYPE_JSON_NAME;

struct Value
{
    Value* BGSJSONUtil_CreateFloatType();
    TokenList* Json_Value_operator_index_char_jsoncpp(const char* a_name);
};

Value* Value::BGSJSONUtil_CreateFloatType()
{
    StringToken token;
    StringToken* initialised = token.InitFromString(TYPE_FLOAT_JSON_VALUE);
    Json_Value_operator_index_char_jsoncpp(BGSJSONUtil_TYPE_JSON_NAME)->Json_Value_operator_assign(initialised);
    return this;
}
}   // namespace ns_BGSJSONUtil_CreateFloatType

// @f4 0x14296f210  bsdiag/JSONMetaData.cpp:185
namespace ns_BGSJSONUtil_CreateStringType {
extern "C" void* Json_Value_ctor_char_jsoncpp_2(void* self, const char* str);
extern "C" void* Json_Value_operator_index_char_jsoncpp(void* self, const char* str);
extern "C" void* Json_Value_operator_assign(void* self, void* token);

extern "C" void* TYPE_STRING_JSON_VALUE;
extern "C" void* BGSJSONUtil_TYPE_JSON_NAME;

extern "C" void* BGSJSONUtil_CreateStringType(void* arValue)
{
    uint8_t token[0x30];
    void* result = Json_Value_ctor_char_jsoncpp_2(token, (const char*)TYPE_STRING_JSON_VALUE);
    void* obj = Json_Value_operator_index_char_jsoncpp(arValue, (const char*)BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_operator_assign(obj, result);
    return arValue;
}
}   // namespace ns_BGSJSONUtil_CreateStringType

// @f4 0x14296f260  bsdiag/JSONMetaData.cpp:200
namespace ns_BGSJSONUtil_CreateSignedIntType {
extern "C" void* Json_Value_ctor_char_jsoncpp_2(void* self, const char* str);
extern "C" void* Json_Value_operator_index_char_jsoncpp(void* self, const char* str);
extern "C" void* Json_Value_operator_assign(void* self, void* token);

extern "C" void* TYPE_INT_JSON_VALUE;
extern "C" void* BGSJSONUtil_TYPE_JSON_NAME;

extern "C" void* BGSJSONUtil_CreateSignedIntType(void* arValue)
{
    uint8_t token[0x30];
    void* result = Json_Value_ctor_char_jsoncpp_2(token, (const char*)TYPE_INT_JSON_VALUE);
    void* obj = Json_Value_operator_index_char_jsoncpp(arValue, (const char*)BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_operator_assign(obj, result);
    return arValue;
}
}   // namespace ns_BGSJSONUtil_CreateSignedIntType

// @f4 0x14296f2b0  bsdiag/JSONMetaData.cpp:206
namespace ns_BGSJSONUtil_CreateUnsignedIntType {
extern "C" void* Json_Value_ctor_char_jsoncpp_2(void* self, const char* str);
extern "C" void* Json_Value_operator_index_char_jsoncpp(void* self, const char* str);
extern "C" void* Json_Value_operator_assign(void* self, void* token);

extern "C" void* TYPE_UNSIGNED_JSON_VALUE;
extern "C" void* BGSJSONUtil_TYPE_JSON_NAME;

extern "C" void* BGSJSONUtil_CreateUnsignedIntType(void* arValue)
{
    uint8_t token[0x30];
    void* result = Json_Value_ctor_char_jsoncpp_2(token, (const char*)TYPE_UNSIGNED_JSON_VALUE);
    void* obj = Json_Value_operator_index_char_jsoncpp(arValue, (const char*)BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_operator_assign(obj, result);
    return arValue;
}
}   // namespace ns_BGSJSONUtil_CreateUnsignedIntType

// @f4 0x14296f300  bsdiag/JSONMetaData.cpp:212
namespace ns_BGSJSONUtil_CreateColorType {
extern "C" void* Json_Value_ctor_char_jsoncpp_2(void* self, const char* str);
extern "C" void* Json_Value_operator_index_char_jsoncpp(void* self, const char* str);
extern "C" void* Json_Value_operator_assign(void* self, void* token);

extern "C" void* TYPE_COLOR_JSON_VALUE;
extern "C" void* BGSJSONUtil_TYPE_JSON_NAME;

extern "C" void* BGSJSONUtil_CreateColorType(void* arValue)
{
    uint8_t token[0x30];
    void* result = Json_Value_ctor_char_jsoncpp_2(token, (const char*)TYPE_COLOR_JSON_VALUE);
    void* obj = Json_Value_operator_index_char_jsoncpp(arValue, (const char*)BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_operator_assign(obj, result);
    return arValue;
}
}   // namespace ns_BGSJSONUtil_CreateColorType

// @f4 0x14296f350  bsdiag/JSONMetaData.cpp:191
namespace ns_BGSJSONUtil_CreateFilenameType {
extern uint64_t TYPE_FILENAME_JSON_VALUE;
extern uint64_t FILEEXT_JSON_NAME;
extern uint64_t BGSJSONUtil_TYPE_JSON_NAME;
uint64_t Json_Value_ctor_char_jsoncpp_2(uint64_t, uint64_t);
uint64_t Json_Value_operator_index_char_jsoncpp(uint64_t, uint64_t);
void Json_Value_operator_assign(uint64_t, uint64_t);

uint64_t BGSJSONUtil_CreateFilenameType(uint64_t arValue,int64_t apExt)

{
  uint64_t jsoncpp;
  uint64_t jsoncpp2;
  uint8_t value3 [48];

  jsoncpp = Json_Value_ctor_char_jsoncpp_2((uint64_t)(value3),(uint64_t)(TYPE_FILENAME_JSON_VALUE));
  jsoncpp2 = Json_Value_operator_index_char_jsoncpp((uint64_t)(arValue),(uint64_t)(BGSJSONUtil_TYPE_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(jsoncpp2),(uint64_t)(jsoncpp));
  if (apExt != 0) {
    jsoncpp = Json_Value_ctor_char_jsoncpp_2((uint64_t)(value3),(uint64_t)(apExt));
    jsoncpp2 = Json_Value_operator_index_char_jsoncpp((uint64_t)(arValue),(uint64_t)(FILEEXT_JSON_NAME));
    Json_Value_operator_assign((uint64_t)(jsoncpp2),(uint64_t)(jsoncpp));
  }
  return arValue;
}
}   // namespace ns_BGSJSONUtil_CreateFilenameType

// @f4 0x14296f3e0  bsdiag/JSONMetaData.cpp:218
namespace ns_BGSJSONUtil_AddToEnumeratedType {
struct LocalStringToken;

struct StringToken
{
    StringToken* InitFromString(const char* text);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern const char* BGSJSONUtil_TYPE_JSON_NAME;
extern const char* BGSJSONUtil_ENUMERATION_JSON_NAME;
extern const char* BGSJSONUtil_TYPE_ENUMERATION_JSON_VALUE;

void* Json_Value_operator_index_char_jsoncpp(void* object, const char* name);
void Json_Value_append(void* target, StringToken* token);
void Json_Value_dtor(LocalStringToken*);
void Json_Value_operator_assign(void*, void*);

void* BGSJSONUtil_AddToEnumeratedType(void* arParent, const char* apThing)
{
    StringToken token;
    token.InitFromString(apThing);
    void* first = Json_Value_operator_index_char_jsoncpp(arParent, BGSJSONUtil_ENUMERATION_JSON_NAME);
    Json_Value_append(first, &token);
    Json_Value_dtor(reinterpret_cast<LocalStringToken*>(&token));
    StringToken* parsed = token.InitFromString(BGSJSONUtil_TYPE_ENUMERATION_JSON_VALUE);
    void* second = Json_Value_operator_index_char_jsoncpp(arParent, BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_operator_assign(second, parsed);
    return arParent;
}
}   // namespace ns_BGSJSONUtil_AddToEnumeratedType

// @f4 0x14296f460  bsdiag/JSONMetaData.cpp:225
namespace ns_BGSJSONUtil_Deprecate {
// A string token: an interned string with a type tag.  src: reasoned name
struct StringToken
{
    uint8_t m_auData[0x28];
};

// Initialises a token of the given kind.  src: reasoned name
extern "C" StringToken* Json_Value_ctor_bool(StringToken* pToken, char cKind);

// Finds or adds the entry for a string key.  src: reasoned name
extern "C" StringToken* Json_Value_operator_index_char_jsoncpp(void* pTable, const char* pKey);

// Assigns one token to another.  src: reasoned name
extern "C" StringToken* Json_Value_operator_assign(StringToken* pDst, const StringToken* pSrc);

// Re-initialises a token from a string.  src: reasoned name
extern "C" StringToken* Json_Value_ctor_char_jsoncpp_2(StringToken* pToken, const char* pString);

// The two global key strings and the literal.  src: reasoned name
extern "C" const char* DEPRECATED_JSON_NAME;
extern "C" const char* DESCRIPTION_JSON_NAME;
extern "C" char str_Deprecated[];  // "Deprecated."

// Registers the deprecation token in two string tables.  src: reasoned name
void* BGSJSONUtil_Deprecate(void* arParent)
{
    StringToken kToken;
    StringToken* pToken = Json_Value_ctor_bool(&kToken, 1);

    StringToken* pFirst = Json_Value_operator_index_char_jsoncpp(arParent, DEPRECATED_JSON_NAME);
    Json_Value_operator_assign(pFirst, pToken);

    pToken = Json_Value_ctor_char_jsoncpp_2(&kToken, str_Deprecated);

    StringToken* pSecond = Json_Value_operator_index_char_jsoncpp(arParent, DESCRIPTION_JSON_NAME);
    Json_Value_operator_assign(pSecond, pToken);

    return arParent;
}
}   // namespace ns_BGSJSONUtil_Deprecate

// @f4 0x14296f4e0  bsdiag/JSONMetaData.cpp:232
extern "C" void* Json_Value_ctor_bool(void* self, uint8_t flag);
extern "C" void* Json_Value_operator_index_char_jsoncpp(void* self, void* arg);
extern "C" void* Json_Value_operator_assign(void* self, void* arg);
extern "C" void* DISPLAY_ONLY_JSON_NAME;

extern "C" void* BGSJSONUtil_DisplayOnly(void* self)
{
    uint8_t buf[0x28];
    void* tmp = Json_Value_ctor_bool(buf, 1);
    void* a = Json_Value_operator_index_char_jsoncpp(self, DISPLAY_ONLY_JSON_NAME);
    Json_Value_operator_assign(a, tmp);
    return self;
}

// @f4 0x14296f530  bsdiag/JSONMetaData.cpp:238
namespace ns_BGSJSONUtil_DisplayInHex {
extern "C" void* Json_Value_ctor_bool(void* self, uint8_t flag);
extern "C" void* Json_Value_operator_index_char_jsoncpp(void* self, void* arg);
extern "C" void* Json_Value_operator_assign(void* self, void* arg);
extern "C" void* DISPLAY_IN_HEX_JSON_NAME;

extern "C" void* BGSJSONUtil_DisplayInHex(void* arParent)
{
    uint8_t buf[0x28];
    void* tmp = Json_Value_ctor_bool(buf, 1);
    void* a = Json_Value_operator_index_char_jsoncpp(arParent, DISPLAY_IN_HEX_JSON_NAME);
    Json_Value_operator_assign(a, tmp);
    return arParent;
}
}   // namespace ns_BGSJSONUtil_DisplayInHex

// @f4 0x14296f580  bsdiag/JSONMetaData.cpp:252
namespace ns_BGSJSONUtil_AddGroup {
extern "C" void* Json_Value_ctor_char_jsoncpp_2(void* self, const char* str);
extern "C" void* Json_Value_operator_index_char_jsoncpp(void* self, void* param);
extern "C" void* Json_Value_operator_assign(void* self, void* param);
extern "C" void* GROUPING_JSON_NAME;

extern "C" void* BGSJSONUtil_AddGroup(void* arParent, const char* apGroupName)
{
    uint8_t token[0x30];
    void* result = Json_Value_ctor_char_jsoncpp_2(token, apGroupName);
    void* a = Json_Value_operator_index_char_jsoncpp(arParent, GROUPING_JSON_NAME);
    Json_Value_operator_assign(a, result);
    return arParent;
}
}   // namespace ns_BGSJSONUtil_AddGroup

// @f4 0x14296f5d0  bsdiag/JSONMetaData.cpp:244
namespace ns_BGSJSONUtil_AddDependency {
extern uint64_t DEPENDENCY_JSON_NAME;
extern uint64_t DEPENDENCY_INVERSE_JSON_NAME;
uint64_t Json_Value_ctor_char_jsoncpp_2(uint64_t);
uint64_t Json_Value_operator_index_char_jsoncpp(uint64_t, uint64_t);
void Json_Value_operator_assign(uint64_t, uint64_t);
uint64_t Json_Value_ctor_bool(uint64_t, uint8_t);

uint64_t BGSJSONUtil_AddDependency(uint64_t arParent,uint64_t apDependencyName,bool abInverse)

{
  uint64_t value1;
  uint64_t jsoncpp;
  uint8_t value3 [48];

  value1 = Json_Value_ctor_char_jsoncpp_2((uint64_t)(value3));
  jsoncpp = Json_Value_operator_index_char_jsoncpp((uint64_t)(arParent),(uint64_t)(DEPENDENCY_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(jsoncpp),(uint64_t)(value1));
  if (abInverse != '\0') {
    value1 = Json_Value_ctor_bool((uint64_t)(value3),(uint8_t)(1));
    jsoncpp = Json_Value_operator_index_char_jsoncpp((uint64_t)(arParent),(uint64_t)(DEPENDENCY_INVERSE_JSON_NAME));
    Json_Value_operator_assign((uint64_t)(jsoncpp),(uint64_t)(value1));
  }
  return arParent;
}
}   // namespace ns_BGSJSONUtil_AddDependency

// @f4 0x14296f660  bsdiag/JSONMetaData.cpp:258
namespace ns_BGSJSONUtil_CreateFloatArrayType {
extern uint64_t TYPE_FLOAT_JSON_VALUE;
extern uint64_t BGSJSONUtil_TYPE_JSON_NAME;
extern uint64_t BGSJSONUtil_TYPE_ARRAY_JSON_VALUE;
extern uint64_t BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE;
uint64_t Json_Value_ctor_char_jsoncpp_2(uint64_t, uint64_t);
uint64_t Json_Value_operator_index_char_jsoncpp(uint64_t, uint64_t);
void Json_Value_operator_assign(uint64_t, uint64_t);

uint64_t BGSJSONUtil_CreateFloatArrayType(uint64_t arValue)

{
  uint64_t jsoncpp;
  uint64_t jsoncpp2;
  uint8_t value3 [48];

  jsoncpp = Json_Value_ctor_char_jsoncpp_2((uint64_t)(value3),(uint64_t)(BGSJSONUtil_TYPE_ARRAY_JSON_VALUE));
  jsoncpp2 = Json_Value_operator_index_char_jsoncpp((uint64_t)(arValue),(uint64_t)(BGSJSONUtil_TYPE_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(jsoncpp2),(uint64_t)(jsoncpp));
  jsoncpp = Json_Value_ctor_char_jsoncpp_2((uint64_t)(value3),(uint64_t)(TYPE_FLOAT_JSON_VALUE));
  jsoncpp2 = Json_Value_operator_index_char_jsoncpp((uint64_t)(arValue),(uint64_t)(BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE));
  Json_Value_operator_assign((uint64_t)(jsoncpp2),(uint64_t)(jsoncpp));
  return arValue;
}
}   // namespace ns_BGSJSONUtil_CreateFloatArrayType

// @f4 0x14296f6e0  bsdiag/JSONMetaData.cpp:265
namespace ns_BGSJSONUtil_CreateStringArrayType {
// src: decorated symbol name in the executable
struct StringToken {
public:
    StringToken* InitFromString(const char* text);

    char storage[48];
};

extern "C" const char* BGSJSONUtil_TYPE_ARRAY_JSON_VALUE;
extern "C" const char* BGSJSONUtil_TYPE_JSON_NAME;
extern "C" const char* TYPE_STRING_JSON_VALUE;
extern "C" const char* BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE;

extern "C" void* Json_Value_operator_index_char_jsoncpp(void* owner, const char* text);
extern "C" void Json_Value_operator_assign(void* target, StringToken* token);

void* BGSJSONUtil_CreateStringArrayType(void* arValue) {
    StringToken token;

    StringToken* first = token.InitFromString(BGSJSONUtil_TYPE_ARRAY_JSON_VALUE);
    void* firstTarget = Json_Value_operator_index_char_jsoncpp(arValue, BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_operator_assign(firstTarget, first);

    StringToken* second = token.InitFromString(TYPE_STRING_JSON_VALUE);
    void* secondTarget = Json_Value_operator_index_char_jsoncpp(arValue, BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE);
    Json_Value_operator_assign(secondTarget, second);

    return arValue;
}
}   // namespace ns_BGSJSONUtil_CreateStringArrayType

// @f4 0x14296f760  bsdiag/JSONMetaData.cpp:272
namespace ns_BGSJSONUtil_CreateUnsignedIntArrayType {
struct Value
{
    uint64_t payload;
    uint32_t typeAndFlags;
    void* comments;
    int64_t startOffset;
    int64_t endOffset;
};

extern const char* BGSJSONUtil_TYPE_ARRAY_JSON_VALUE;
extern const char* BGSJSONUtil_TYPE_JSON_NAME;
extern const char* TYPE_UNSIGNED_JSON_VALUE;
extern const char* BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE;

Value* Json_Value_ctor_char_jsoncpp_2(Value* output, const char* text);
Value* Json_Value_operator_index_char_jsoncpp(Value* object, const char* key);
void Json_Value_operator_assign(Value* target, Value* replacement);

Value* BGSJSONUtil_CreateUnsignedIntArrayType(Value* arValue)
{
    Value temporary;
    Value* text = Json_Value_ctor_char_jsoncpp_2(&temporary, BGSJSONUtil_TYPE_ARRAY_JSON_VALUE);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arValue, BGSJSONUtil_TYPE_JSON_NAME), text);

    text = Json_Value_ctor_char_jsoncpp_2(&temporary, TYPE_UNSIGNED_JSON_VALUE);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arValue, BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE), text);
    return arValue;
}
}   // namespace ns_BGSJSONUtil_CreateUnsignedIntArrayType

// @f4 0x14296f7e0  bsdiag/JSONMetaData.cpp:279
namespace ns_BGSJSONUtil_CreateTupleArrayType {
extern uint64_t TYPE_TUPLE_JSON_VALUE;
extern uint64_t BGSJSONUtil_TYPE_JSON_NAME;
extern uint64_t BGSJSONUtil_TYPE_ARRAY_JSON_VALUE;
extern uint64_t BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE;
extern uint64_t BGSJSONUtil_TUPLE_FIRST_JSON_NAME;
extern uint64_t BGSJSONUtil_TUPLE_SECOND_JSON_NAME;
uint64_t Json_Value_ctor_char_jsoncpp_2(uint64_t, uint64_t);
uint64_t Json_Value_operator_index_char_jsoncpp(uint64_t, uint64_t);
void Json_Value_operator_assign(uint64_t, uint64_t);
uint64_t Json_Value_ctor_jsoncpp(uint64_t, uint64_t);

uint64_t BGSJSONUtil_CreateTupleArrayType(uint64_t arValue,uint64_t arFirst,uint64_t arSecond)

{
  uint64_t jsoncpp;
  uint64_t jsoncpp2;
  uint8_t value3 [48];

  jsoncpp = Json_Value_ctor_char_jsoncpp_2((uint64_t)(value3),(uint64_t)(BGSJSONUtil_TYPE_ARRAY_JSON_VALUE));
  jsoncpp2 = Json_Value_operator_index_char_jsoncpp((uint64_t)(arValue),(uint64_t)(BGSJSONUtil_TYPE_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(jsoncpp2),(uint64_t)(jsoncpp));
  jsoncpp = Json_Value_ctor_char_jsoncpp_2((uint64_t)(value3),(uint64_t)(TYPE_TUPLE_JSON_VALUE));
  jsoncpp2 = Json_Value_operator_index_char_jsoncpp((uint64_t)(arValue),(uint64_t)(BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE));
  Json_Value_operator_assign((uint64_t)(jsoncpp2),(uint64_t)(jsoncpp));
  jsoncpp = Json_Value_ctor_jsoncpp((uint64_t)(value3),(uint64_t)(arFirst));
  jsoncpp2 = Json_Value_operator_index_char_jsoncpp((uint64_t)(arValue),(uint64_t)(BGSJSONUtil_TUPLE_FIRST_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(jsoncpp2),(uint64_t)(jsoncpp));
  jsoncpp = Json_Value_ctor_jsoncpp((uint64_t)(value3),(uint64_t)(arSecond));
  jsoncpp2 = Json_Value_operator_index_char_jsoncpp((uint64_t)(arValue),(uint64_t)(BGSJSONUtil_TUPLE_SECOND_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(jsoncpp2),(uint64_t)(jsoncpp));
  return arValue;
}
}   // namespace ns_BGSJSONUtil_CreateTupleArrayType

// @f4 0x14296f8d0  bsdiag/JSONMetaData.cpp:288
namespace ns_BGSJSONUtil_GetIsTupleArrayType {
namespace Json
{
    class Value;
}

extern const char* BGSJSONUtil_TYPE_JSON_NAME;
extern const char* BGSJSONUtil_TYPE_ARRAY_JSON_VALUE;
extern const char* BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE;
extern const char* TYPE_TUPLE_JSON_VALUE;

bool Json_Value_isMember_jsoncpp_2(const Json::Value* self, const char* key);
Json::Value& Json_Value_operator_index_char_jsoncpp(Json::Value* self, const char* key);
const char* Json_Value_asCString(const Json::Value* self);

extern "C" __declspec(dllimport) int __stdcall _stricmp(const char*, const char*);

class Value
{
public:
    static bool GetIsTupleArrayType(Json::Value& arHelpData);
};

// src: PC_PDB_2019 0x14296f8d0
bool Value::GetIsTupleArrayType(Json::Value& arHelpData)
{
    bool isTuple = false;
    if (Json_Value_isMember_jsoncpp_2(&arHelpData, BGSJSONUtil_TYPE_JSON_NAME))
    {
        const char* type = Json_Value_asCString(&Json_Value_operator_index_char_jsoncpp(&arHelpData, BGSJSONUtil_TYPE_JSON_NAME));
        if (type)
        {
            isTuple = _stricmp(type, BGSJSONUtil_TYPE_ARRAY_JSON_VALUE) == 0;
            if (isTuple)
            {
                if (Json_Value_isMember_jsoncpp_2(&arHelpData, BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE))
                {
                    type = Json_Value_asCString(&Json_Value_operator_index_char_jsoncpp(&arHelpData, BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE));
                }
                if (type)
                {
                    isTuple = _stricmp(type, TYPE_TUPLE_JSON_VALUE) == 0;
                }
            }
        }
    }
    return isTuple;
}
}   // namespace ns_BGSJSONUtil_GetIsTupleArrayType

// @f4 0x14296fa00  bsdiag/JSONMetaData.cpp:324
namespace ns_BGSJSONUtil_GetEnumerationCount {
extern void* BGSJSONUtil_ENUMERATION_JSON_NAME;
void* Json_Value_operator_index_char_jsoncpp_2(void* object, void* key);
void Json_Value_size(void* entry);

// Looks the global key at 0x1438cc798 up for the object and passes the result to Json_Value_size.
void BGSJSONUtil_GetEnumerationCount(void* arHelpData)
{
    Json_Value_size(Json_Value_operator_index_char_jsoncpp_2(arHelpData, BGSJSONUtil_ENUMERATION_JSON_NAME));
}
}   // namespace ns_BGSJSONUtil_GetEnumerationCount

// @f4 0x14296fa30  bsdiag/JSONMetaData.cpp:334
namespace ns_BGSJSONUtil_GetEnumeratedValue {
extern void* BGSJSONUtil_ENUMERATION_JSON_NAME;
void* Json_Value_operator_index_char_jsoncpp_2(void* object, void* key);
void* Json_Value_operator_index_uint_jsoncpp_2(void* entry, uint32_t index);
void Json_Value_asCString(void* entry);

// Looks up the global key, then entry index of it, and passes that to Json_Value_asCString.
void BGSJSONUtil_GetEnumeratedValue(void* arHelpData, uint32_t auiIndex)
{
    Json_Value_asCString(Json_Value_operator_index_uint_jsoncpp_2(Json_Value_operator_index_char_jsoncpp_2(arHelpData, BGSJSONUtil_ENUMERATION_JSON_NAME), auiIndex));
}
}   // namespace ns_BGSJSONUtil_GetEnumeratedValue

// @f4 0x14296fa70  bsdiag/JSONMetaData.cpp:340
namespace ns_BGSJSONUtil_AddSpinnerData {
extern void* MIN_JSON_NAME;
extern void* MAX_JSON_NAME;
extern void* STEP_JSON_NAME;
extern void* SPINNER_JSON_NAME;
extern void* PRECISION_JSON_NAME;
void* Json_Value_ctor_jsoncpp(void*, void*);
void* Json_Value_ctor_uint(void*, int);
void* Json_Value_ctor_double(void*, double);
void* Json_Value_ctor_ValueType(void*, int);
void* Json_Value_dtor(void*);
void* Json_Value_operator_assign(void*, void*);
void* Json_Value_operator_index_char_jsoncpp(void*, void*);

struct JsonValue
{
    unsigned char data[40];
};

struct JsonTemp
{
    unsigned char data[40];
};

void* BGSJSONUtil_AddSpinnerData(void* arValue, float afMin, float afMax, float afStep, unsigned int auiPrec)
{
    JsonValue wip;
    JsonTemp temp;
    Json_Value_ctor_ValueType(&wip, Json::nullValue);
    void* result2 = Json_Value_ctor_double(&temp, (double)afMin);
    void* result3 = Json_Value_operator_index_char_jsoncpp(&wip, MIN_JSON_NAME);
    Json_Value_operator_assign(result3, result2);
    void* result5 = Json_Value_ctor_double(&temp, (double)afMax);
    void* result6 = Json_Value_operator_index_char_jsoncpp(&wip, MAX_JSON_NAME);
    Json_Value_operator_assign(result6, result5);
    void* result8 = Json_Value_ctor_double(&temp, (double)afStep);
    void* result9 = Json_Value_operator_index_char_jsoncpp(&wip, STEP_JSON_NAME);
    Json_Value_operator_assign(result9, result8);
    void* result11 = Json_Value_ctor_uint(&temp, auiPrec);
    void* result12 = Json_Value_operator_index_char_jsoncpp(&wip, PRECISION_JSON_NAME);
    Json_Value_operator_assign(result12, result11);
    void* result14 = Json_Value_ctor_jsoncpp(&temp, &wip);
    void* result15 = Json_Value_operator_index_char_jsoncpp(arValue, SPINNER_JSON_NAME);
    Json_Value_operator_assign(result15, result14);
    Json_Value_dtor(&wip);
    return arValue;
}
}   // namespace ns_BGSJSONUtil_AddSpinnerData

// @f4 0x14296fcf0  bsdiag/JSONMetaData.cpp:115
extern uint64_t BGSJSONUtil_TYPE_JSON_NAME;
extern uint64_t BGSJSONUtil_ENUMERATION_JSON_NAME;
extern uint64_t BGSJSONUtil_TYPE_ENUMERATION_JSON_VALUE;
uint64_t Json_Value_ctor_char_jsoncpp_2(uint64_t, uint64_t);
uint64_t Json_Value_operator_index_char_jsoncpp(uint64_t, uint64_t);
void Json_Value_operator_assign(uint64_t, uint64_t);
void Json_Value_ctor_ValueType(uint64_t, uint64_t);
void Json_Value_resize(uint64_t, uint64_t);
uint64_t Json_Value_operator_index_uint_jsoncpp(uint64_t, uint64_t);
uint64_t Json_Value_ctor_jsoncpp(uint64_t, uint64_t);
void Json_Value_dtor(uint64_t);

uint64_t BGSJSONUtil_CreateEnumeratedType(uint64_t arParent,uint64_t *appValues,uint32_t auiCount)

{
  uint64_t jsoncpp;
  uint64_t jsoncpp2;
  uint32_t index;
  uint8_t value4 [40];
  uint8_t value5 [40];

  jsoncpp = Json_Value_ctor_char_jsoncpp_2((uint64_t)(value5),(uint64_t)(BGSJSONUtil_TYPE_ENUMERATION_JSON_VALUE));
  jsoncpp2 = Json_Value_operator_index_char_jsoncpp((uint64_t)(arParent),(uint64_t)(BGSJSONUtil_TYPE_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(jsoncpp2),(uint64_t)(jsoncpp));
  Json_Value_ctor_ValueType((uint64_t)(value4),(uint64_t)(6));
  Json_Value_resize((uint64_t)(value4),(uint64_t)(auiCount));
  index = 0;
  if (auiCount != 0) {
    do {
      jsoncpp = Json_Value_ctor_char_jsoncpp_2((uint64_t)(value5),(uint64_t)(*appValues));
      jsoncpp2 = Json_Value_operator_index_uint_jsoncpp((uint64_t)(value4),(uint64_t)(index));
      Json_Value_operator_assign((uint64_t)(jsoncpp2),(uint64_t)(jsoncpp));
      index = index + 1;
      appValues = appValues + 1;
    } while (index < auiCount);
  }
  jsoncpp = Json_Value_ctor_jsoncpp((uint64_t)(value5),(uint64_t)(value4));
  jsoncpp2 = Json_Value_operator_index_char_jsoncpp((uint64_t)(arParent),(uint64_t)(BGSJSONUtil_ENUMERATION_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(jsoncpp2),(uint64_t)(jsoncpp));
  Json_Value_dtor((uint64_t)(value4));
  return arParent;
}

// @f4 0x14296fe00  bsdiag/JSONMetaData.cpp:363
namespace ns_BGSJSONUtil_GetGroupName {
extern void* GROUPING_JSON_NAME;

bool Json_Value_isMember_jsoncpp_2(void* object, void* data);
void* Json_Value_operator_index_char_jsoncpp(void* object, void* data);
void* Json_Value_asCString(void* result);

void* BGSJSONUtil_GetGroupName(void* arGroup)
{
    if (Json_Value_isMember_jsoncpp_2(arGroup, GROUPING_JSON_NAME))
    {
        void* result = Json_Value_operator_index_char_jsoncpp(arGroup, GROUPING_JSON_NAME);
        return Json_Value_asCString(result);
    }
    return NULL;
}
}   // namespace ns_BGSJSONUtil_GetGroupName

// @f4 0x14296fe50  bsdiag/JSONMetaData.cpp:373
namespace ns_BGSJSONUtil_GetDependencyName {
// `anonymous namespace'::DEPENDENCY_JSON_NAME, the JSON key "dependencyName". // src: PDB 1.10.155
extern const char* DEPENDENCY_JSON_NAME;

// Json::Value::isMember(Json::Value* self, const char* key) -> bool // src: PDB 1.10.155
extern bool Json_Value_isMember_jsoncpp_2(void* self, const char* key);
// Json::Value::operator[](Json::Value* self, const char* key) -> Json::Value* // src: PDB 1.10.155
extern void* Json_Value_operator_index_char_jsoncpp(void* self, const char* key);
// Json::Value::asCString(Json::Value* self) -> const char* // src: PDB 1.10.155
extern const char* Json_Value_asCString(void* self);

// BGSJSONUtil::GetDependencyName // src: PDB 1.10.155
const char* BGSJSONUtil_GetDependencyName(void* arGroup)
{
    if (Json_Value_isMember_jsoncpp_2(arGroup, DEPENDENCY_JSON_NAME))
        return Json_Value_asCString(Json_Value_operator_index_char_jsoncpp(arGroup, DEPENDENCY_JSON_NAME));
    return nullptr;
}
}   // namespace ns_BGSJSONUtil_GetDependencyName

// @f4 0x14296fec0  bsdiag/JSONMetaData.cpp:390
namespace ns_BGSJSONUtil_GetNameFromHelpData {
extern void* FRIENDLY_NAME_JSON_NAME;

bool Json_Value_isMember_jsoncpp_2(void* object, void* data);
void* Json_Value_operator_index_char_jsoncpp(void* object, void* data);
void* Json_Value_asCString(void* result);

void* BGSJSONUtil_GetNameFromHelpData(void* arHelpData)
{
    if (Json_Value_isMember_jsoncpp_2(arHelpData, FRIENDLY_NAME_JSON_NAME))
    {
        void* result = Json_Value_operator_index_char_jsoncpp(arHelpData, FRIENDLY_NAME_JSON_NAME);
        return Json_Value_asCString(result);
    }
    return NULL;
}
}   // namespace ns_BGSJSONUtil_GetNameFromHelpData

// @f4 0x14296ff10  bsdiag/JSONMetaData.cpp:400
namespace ns_BGSJSONUtil_GetDescriptionFromHelpData {
extern void* DESCRIPTION_JSON_NAME;

bool Json_Value_isMember_jsoncpp_2(void* object, void* data);
void* Json_Value_operator_index_char_jsoncpp(void* object, void* data);
void* Json_Value_asCString(void* result);

void* BGSJSONUtil_GetDescriptionFromHelpData(void* arHelpData)
{
    if (Json_Value_isMember_jsoncpp_2(arHelpData, DESCRIPTION_JSON_NAME))
    {
        void* result = Json_Value_operator_index_char_jsoncpp(arHelpData, DESCRIPTION_JSON_NAME);
        return Json_Value_asCString(result);
    }
    return NULL;
}
}   // namespace ns_BGSJSONUtil_GetDescriptionFromHelpData

// @f4 0x14296ff60  bsdiag/JSONMetaData.cpp:410
#pragma push_macro("P")
namespace ns_BGSJSONUtil_GetTypeFromHelpData {
extern "C"
{
extern unsigned char BGSJSONUtil_TYPE_JSON_NAME[];
extern unsigned char TYPE_BOOLEAN_JSON_VALUE[];
extern unsigned char TYPE_FLOAT_JSON_VALUE[];
extern unsigned char TYPE_STRING_JSON_VALUE[];
extern unsigned char TYPE_INT_JSON_VALUE[];
extern unsigned char TYPE_UNSIGNED_JSON_VALUE[];
extern unsigned char TYPE_COLOR_JSON_VALUE[];
extern unsigned char TYPE_FILENAME_JSON_VALUE[];
extern unsigned char BGSJSONUtil_TYPE_ENUMERATION_JSON_VALUE[];
}

#define P(p) (*(char const* const*)(p))

namespace Json
{
class Value
{
public:
	bool isMember(char const*) const;
	Value& operator[](char const*);
	char const* asCString() const;
};
}

enum DataType
{
	TYPE_NONE = 0
};

// src: PC_PDB_2019 0x14296ff60
DataType BGSJSONUtil_GetTypeFromHelpData(Json::Value& arHelpData)
{
	int result = 0;
	if (arHelpData.isMember(P(BGSJSONUtil_TYPE_JSON_NAME)))
	{
		char const* s = arHelpData[P(BGSJSONUtil_TYPE_JSON_NAME)].asCString();
		if (s)
		{
			if (!_stricmp(s, P(TYPE_BOOLEAN_JSON_VALUE))) result = 1;
			else if (!_stricmp(s, P(TYPE_FLOAT_JSON_VALUE))) result = 2;
			else if (!_stricmp(s, P(TYPE_STRING_JSON_VALUE))) result = 3;
			else if (!_stricmp(s, P(TYPE_INT_JSON_VALUE))) result = 4;
			else if (!_stricmp(s, P(TYPE_UNSIGNED_JSON_VALUE))) result = 5;
			else if (!_stricmp(s, P(TYPE_COLOR_JSON_VALUE))) result = 6;
			else if (!_stricmp(s, P(TYPE_FILENAME_JSON_VALUE))) result = 7;
			else if (!_stricmp(s, P(BGSJSONUtil_TYPE_ENUMERATION_JSON_VALUE))) result = 8;
		}
	}
	return (DataType)result;
}
}   // namespace ns_BGSJSONUtil_GetTypeFromHelpData
#pragma pop_macro("P")

// @f4 0x1429700e0  bsdiag/JSONMetaData.cpp:489
namespace ns_BGSJSONUtil_GetPropertyEnabled {
struct ScrapHeap;

// A scratch buffer that draws a block from the thread scrap heap and frees it
// again when it goes out of scope.  src: reasoned name
struct ScratchBuffer {
    ScrapHeap* heap;    // +0x00
    uint32_t reserved;  // +0x08
    uint32_t count;     // +0x0c
    void* storage;      // +0x10
    void* extra;        // +0x18
};

// The block allocated for the scratch buffer: an element array at +0x30 with
// its count at +0x68.  src: reasoned name
struct ScratchBlock {
    char pad00[0x30];
    void* first;       // +0x30
    char pad38[0x30];
    uint32_t count;    // +0x68
};

extern "C" void BSTObjectArenaScrapAllocBase_ctor(ScratchBuffer* buffer);
extern "C" ScratchBlock* BSTObjectArenaScrapAlloc_Allocate(ScratchBuffer* buffer, uint32_t size);
extern "C" bool GetPropertyEnabledHelper_char_Json(void* self, void* arg2, void* arg3, ScratchBuffer* buffer);
extern "C" void BSTBTreePolicy_dtor_Json(ScratchBuffer* buffer);

// Runs a query against a scratch block and releases the block afterwards.
// src: reasoned name
extern "C" bool BGSJSONUtil_GetPropertyEnabled(void* apPropertyName, void* arMetadata, void* arProperties)
{
    ScratchBuffer VisitedMetadata;
    BSTObjectArenaScrapAllocBase_ctor(&VisitedMetadata);

    VisitedMetadata.count = 6;
    VisitedMetadata.reserved = 0;
    VisitedMetadata.storage = NULL;
    VisitedMetadata.extra = NULL;

    ScratchBlock* block = BSTObjectArenaScrapAlloc_Allocate(&VisitedMetadata, 0x80);
    block->count = 0;
    block->first = NULL;
    VisitedMetadata.storage = block;

    bool result = GetPropertyEnabledHelper_char_Json(apPropertyName, arMetadata, arProperties, &VisitedMetadata);
    BSTBTreePolicy_dtor_Json(&VisitedMetadata);
    return result;
}
}   // namespace ns_BGSJSONUtil_GetPropertyEnabled

// @f4 0x142970180  bsdiag/JSONMetaData.cpp:521
namespace ns_BGSJSONUtil_Add64BitValue {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct StringToken
{
    StringToken* InitFromString(const char* text);

    char data[0x20];
};

struct Table;
struct Entry;

Entry* Json_Value_operator_index_char_jsoncpp(Table* table, void* key);
void* Json_Value_operator_assign(Entry* entry, StringToken* token);

void* BGSJSONUtil_Add64BitValue(Table* arData, void* apDataElementName, uint64_t auiValue)
{
    StringToken token;
    char pvalue64[0x15];
    FormatTextBuffer(pvalue64, sizeof(pvalue64), "%llu", auiValue);
    StringToken* name = token.InitFromString(pvalue64);
    return Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arData, apDataElementName), name);
}
}   // namespace ns_BGSJSONUtil_Add64BitValue

// @f4 0x1429701f0  bsdiag/JSONMetaData.cpp:449
namespace ns_GetPropertyEnabledHelper {
namespace Json {
class Value {
public:
  Value &operator[](const char *key);
  bool isMember(const char *key) const;
  const char *asCString() const;
  bool asBool() const;
  unsigned int asUInt() const;
};
} // namespace Json
namespace BGSJSONUtil {
enum DataType { kBool = 1, kString = 3, kForm = 7 };
DataType GetTypeFromHelpData(Json::Value &arHelpData);
} // namespace BGSJSONUtil

template <class T> class BSTScrapSet;
// SetAtImpl receives the set through its B-tree policy base at offset zero.
extern bool BSTBTreePolicy_SetAtImpl_Json_Value_BSTScrapSet(BSTScrapSet<Json::Value *> *self, Json::Value *const &arKey,
                          Json::Value *const &arValue);
template <class T> class BSTScrapSet {
public:
  struct Node {
    T keys[6];
    Node *children[7];
    unsigned int size;
  };
  void *allocator[2];
  Node *root;
  bool Contains(const T &key) const {
    for (const Node *node = root; node;) {
      unsigned int size = node->size;
      unsigned int lo = 0, hi = size;
      while (lo < hi) {
        unsigned int mid = (lo + hi) >> 1;
        if (key <= node->keys[mid])
          hi = mid;
        else
          lo = mid + 1;
      }
      if (hi < size && node->keys[hi] == key)
        return true;
      node = node->children[hi];
    }
    return false;
  }
  bool Insert(const T &key) {
    if (Contains(key))
      return false;
    BSTBTreePolicy_SetAtImpl_Json_Value_BSTScrapSet(this, key, key);
    return true;
  }
};
extern const char *DEPENDENCY_JSON_NAME;
extern const char *DEPENDENCY_INVERSE_JSON_NAME;

namespace {

// src: PC_PDB_2019 0x1429701f0
bool GetPropertyEnabledHelper(const char *apPropertyName, Json::Value &arMetadata, Json::Value &arProperties,
                              BSTScrapSet<Json::Value *> &arVisitedMetadata) {
  bool bResult = true;
  Json::Value *rproperty = &arMetadata[apPropertyName];
  if (arVisitedMetadata.Insert(rproperty)) {
    Json::Value *const pProperty = rproperty;
    if (pProperty->isMember(DEPENDENCY_JSON_NAME)) {
      const char *pEnabledBy = (*pProperty)[DEPENDENCY_JSON_NAME].asCString();
      if (pEnabledBy) {
        const bool bInvert = rproperty->isMember(DEPENDENCY_INVERSE_JSON_NAME);
        bResult =
            bInvert != GetPropertyEnabledHelper(pEnabledBy, arMetadata, arProperties, arVisitedMetadata);
        if (bResult) {
          Json::Value &rValue = arProperties[pEnabledBy];
          switch (BGSJSONUtil::GetTypeFromHelpData(arMetadata[pEnabledBy])) {
          case BGSJSONUtil::kBool:
            rValue.asBool();
            // Fall through to the unsigned test.
          default:
            bResult = bInvert == (rValue.asUInt() == 0);
            break;
          case BGSJSONUtil::kString:
          case BGSJSONUtil::kForm: {
            const char *pValue = rValue.asCString();
            const int empty = !pValue || !*pValue;
            bResult = static_cast<unsigned char>(bInvert) == static_cast<unsigned char>(empty);
            break;
          }
          }
        }
      }
    }
  }
  return bResult;
}
}
}   // namespace ns_GetPropertyEnabledHelper

// @f4 0x1429703a0  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_Json {
extern void BSTBTreePolicy_ClearNode_Json(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_Json(void* self, void* arFunctor, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_Json(self, base + 0x10, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_Json

// @f4 0x142970400  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_Json {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode_Json(TreeOwner* owner, TreeNode** appNode, void* arFunctor, bool abFreeMemory)
{
    TreeNode* node = *appNode;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode_Json(owner, child, arFunctor, abFreeMemory);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_Json(owner, child, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_Json

// @f4 0x1429704e0  bsdiag/JSONMetaData.cpp:70
namespace ns_CreateRangeT_unsigned_int_JSONMetaData {
// Builds a JSON range object and attaches it to the output object.
namespace Json {

class Value {
public:
    Value(unsigned int value);
    Value(bool value);
    Value(const Value& other);
    Value& operator=(Value other);
    Value& operator[](const char* key);

private:
    union ValueHolder {
        bool boolValue;
        int intValue;
        unsigned int uintValue;
        double realValue;
        void* pointerValue;
        unsigned char bytes[40];
    } holder;
    unsigned int type;
};

} // namespace Json

extern const char* MIN_JSON_NAME;
extern const char* INCLUSIVE_MINIMUM_JSON_NAME;
extern const char* RANGE_JSON_NAME;

Json::Value& CreateRangeT_unsigned_int_JSONMetaData(Json::Value& arParent, Json::Value& arRange, unsigned int avMin, unsigned int auiFlags)
{
    arRange[MIN_JSON_NAME] = avMin;
    bool enabled = auiFlags & 1;
    arRange[INCLUSIVE_MINIMUM_JSON_NAME] = enabled;
    arParent[RANGE_JSON_NAME] = arRange;
    return arParent;
}
}   // namespace ns_CreateRangeT_unsigned_int_JSONMetaData

// @f4 0x1429705a0  bsdiag/JSONMetaData.cpp:79
namespace ns_CreateRangeT_unsigned_int_JSONMetaData_2 {
extern uint64_t MIN_JSON_NAME;
extern uint64_t MAX_JSON_NAME;
extern uint64_t INCLUSIVE_MINIMUM_JSON_NAME;
extern uint64_t INCLUSIVE_MAXIMUM_JSON_NAME;
extern uint64_t RANGE_JSON_NAME;
uint64_t Json_Value_ctor_bool(uint64_t, uint8_t);
uint64_t Json_Value_operator_index_char_jsoncpp(uint64_t, uint64_t);
void Json_Value_operator_assign(uint64_t, uint64_t);
uint64_t Json_Value_ctor_uint(uint64_t, uint32_t);
uint64_t Json_Value_ctor_jsoncpp(uint64_t, uint64_t);

uint64_t
CreateRangeT_unsigned_int_JSONMetaData_2(uint64_t arParent,uint64_t arRange,uint32_t avMin,uint32_t avMax,
             uint32_t auiFlags)

{
  uint64_t value1;
  uint64_t jsoncpp;
  uint8_t value3 [48];

  value1 = Json_Value_ctor_bool((uint64_t)(value3),(uint8_t)((uint8_t)auiFlags & 1));
  jsoncpp = Json_Value_operator_index_char_jsoncpp((uint64_t)(arRange),(uint64_t)(INCLUSIVE_MINIMUM_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(jsoncpp),(uint64_t)(value1));
  value1 = Json_Value_ctor_uint((uint64_t)(value3),(uint32_t)(avMin));
  jsoncpp = Json_Value_operator_index_char_jsoncpp((uint64_t)(arRange),(uint64_t)(MIN_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(jsoncpp),(uint64_t)(value1));
  value1 = Json_Value_ctor_bool((uint64_t)(value3),(uint8_t)((uint8_t)(auiFlags >> 1) & 1));
  jsoncpp = Json_Value_operator_index_char_jsoncpp((uint64_t)(arRange),(uint64_t)(INCLUSIVE_MAXIMUM_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(jsoncpp),(uint64_t)(value1));
  value1 = Json_Value_ctor_uint((uint64_t)(value3),(uint32_t)(avMax));
  jsoncpp = Json_Value_operator_index_char_jsoncpp((uint64_t)(arRange),(uint64_t)(MAX_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(jsoncpp),(uint64_t)(value1));
  value1 = Json_Value_ctor_jsoncpp((uint64_t)(value3),(uint64_t)(arRange));
  jsoncpp = Json_Value_operator_index_char_jsoncpp((uint64_t)(arParent),(uint64_t)(RANGE_JSON_NAME));
  Json_Value_operator_assign((uint64_t)(jsoncpp),(uint64_t)(value1));
  return arParent;
}
}   // namespace ns_CreateRangeT_unsigned_int_JSONMetaData_2

// @f4 0x1429706d0  bsdiag/JSONMetaData.cpp:70
namespace ns_CreateRangeT_float_JSONMetaData {
struct Local {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Context;
struct Value;
struct Text;

extern uint64_t MIN_JSON_NAME;
extern uint64_t INCLUSIVE_MINIMUM_JSON_NAME;
extern uint64_t RANGE_JSON_NAME;

Value* Json_Value_ctor_double(Local* local, double value);
Value* Json_Value_ctor_bool(Local* local, bool value);
Value* Json_Value_ctor_jsoncpp(Local* local, void* value);
Text* Json_Value_operator_index_char_jsoncpp(Context* context, uint64_t key);
Text* Json_Value_operator_assign(Text* text, Value* value);

Context* CreateRangeT_float_JSONMetaData(Context* arParent, Context* arRange, float avMin, uint32_t auiFlags)
{
    Local local;
    Value* boxed = Json_Value_ctor_double(&local, (double)avMin);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRange, MIN_JSON_NAME), boxed);
    boxed = Json_Value_ctor_bool(&local, (bool)(auiFlags & 1));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arRange, INCLUSIVE_MINIMUM_JSON_NAME), boxed);
    boxed = Json_Value_ctor_jsoncpp(&local, arRange);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arParent, RANGE_JSON_NAME), boxed);
    return arParent;
}
}   // namespace ns_CreateRangeT_float_JSONMetaData

// @f4 0x142970790  bsdiag/JSONMetaData.cpp:79
namespace ns_CreateRangeT_float_JSONMetaData_2 {
extern void* MIN_JSON_NAME;
extern void* MAX_JSON_NAME;
extern void* INCLUSIVE_MINIMUM_JSON_NAME;
extern void* INCLUSIVE_MAXIMUM_JSON_NAME;
extern void* RANGE_JSON_NAME;
void* Json_Value_ctor_jsoncpp(void*, void*);
void* Json_Value_ctor_double(void*, double);
void* Json_Value_ctor_bool(void*, uint8_t);
void* Json_Value_operator_assign(void*, void*);
void* Json_Value_operator_index_char_jsoncpp(void*, void*);

void* CreateRangeT_float_JSONMetaData_2(void* arParent, void* arRange, float avMin, float avMax, uint32_t auiFlags)
{
    unsigned char tmp[40];
    void* result = Json_Value_ctor_bool(tmp, (uint8_t)(auiFlags & 1));
    void* result2 = Json_Value_operator_index_char_jsoncpp(arRange, INCLUSIVE_MINIMUM_JSON_NAME);
    Json_Value_operator_assign(result2, result);
    void* result4 = Json_Value_ctor_double(tmp, (double)avMin);
    void* result5 = Json_Value_operator_index_char_jsoncpp(arRange, MIN_JSON_NAME);
    Json_Value_operator_assign(result5, result4);
    void* result7 = Json_Value_ctor_bool(tmp, (uint8_t)((auiFlags >> 1) & 1));
    void* result8 = Json_Value_operator_index_char_jsoncpp(arRange, INCLUSIVE_MAXIMUM_JSON_NAME);
    Json_Value_operator_assign(result8, result7);
    void* result10 = Json_Value_ctor_double(tmp, (double)avMax);
    void* result11 = Json_Value_operator_index_char_jsoncpp(arRange, MAX_JSON_NAME);
    Json_Value_operator_assign(result11, result10);
    void* result13 = Json_Value_ctor_jsoncpp(tmp, arRange);
    void* result14 = Json_Value_operator_index_char_jsoncpp(arParent, RANGE_JSON_NAME);
    Json_Value_operator_assign(result14, result13);
    return arParent;
}
}   // namespace ns_CreateRangeT_float_JSONMetaData_2

// @f4 0x1429708d0  bsdiag/JSONMetaData.cpp:90
namespace ns_CreateRangedTypeT_unsigned_int_JSONMetaData {
struct Local {
    char data[0x30];
};
void Json_Value_ctor_ValueType(Local* local, void* source);
void CreateRangeT_unsigned_int_JSONMetaData(void* object, Local* local, uint32_t a, uint32_t b);
void Json_Value_dtor(Local* local);

// Runs CreateRangeT_unsigned_int_JSONMetaData with a fresh local object (built by Json_Value_ctor_ValueType, destroyed by Json_Value_dtor).
void* CreateRangedTypeT_unsigned_int_JSONMetaData(void* arParent, uint32_t avMin, uint32_t auiFlags)
{
    Local range;
    Json_Value_ctor_ValueType(&range, 0);
    CreateRangeT_unsigned_int_JSONMetaData(arParent, &range, avMin, auiFlags);
    Json_Value_dtor(&range);
    return arParent;
}
}   // namespace ns_CreateRangedTypeT_unsigned_int_JSONMetaData

// @f4 0x142970930  bsdiag/JSONMetaData.cpp:97
namespace ns_CreateRangedTypeT_unsigned_int_JSONMetaData_2 {
struct Localm38;

struct Localm38
{
	char pad00[0x30];
};

void Json_Value_ctor_ValueType(void*, unsigned int);
void CreateRangeT_unsigned_int_JSONMetaData_2(unsigned __int64, void*, unsigned int, unsigned int, unsigned int);
void Json_Value_dtor(void*);

unsigned __int64 CreateRangedTypeT_unsigned_int_JSONMetaData_2(unsigned __int64 arParent, unsigned int avMin, unsigned int avMax, unsigned int auiFlags)
{
	Localm38 range;
	Json_Value_ctor_ValueType(&range, Json::nullValue);
	CreateRangeT_unsigned_int_JSONMetaData_2(arParent, &range, (unsigned int)avMin, (unsigned int)avMax, (unsigned int)auiFlags);
	Json_Value_dtor(&range);
	return arParent;
}
}   // namespace ns_CreateRangedTypeT_unsigned_int_JSONMetaData_2

// @f4 0x1429709a0  bsdiag/JSONMetaData.cpp:90
namespace ns_CreateRangedTypeT_float_JSONMetaData {
struct Localm48;

struct Localm48
{
	char pad00[0x30];
};

void Json_Value_ctor_ValueType(void*, unsigned int);
void CreateRangeT_float_JSONMetaData(unsigned __int64, void*, float, unsigned int);
void Json_Value_dtor(void*);

unsigned __int64 CreateRangedTypeT_float_JSONMetaData(unsigned __int64 arParent, float avMin, unsigned int auiFlags)
{
	Localm48 range;
	Json_Value_ctor_ValueType(&range, Json::nullValue);
	CreateRangeT_float_JSONMetaData(arParent, &range, avMin, (unsigned int)auiFlags);
	Json_Value_dtor(&range);
	return arParent;
}
}   // namespace ns_CreateRangedTypeT_float_JSONMetaData

// @f4 0x142970a00  bsdiag/JSONMetaData.cpp:97
namespace ns_CreateRangedTypeT_float_JSONMetaData_2 {
struct Temp
{
    char data[0x30];
};

struct Result;

Temp* Json_Value_ctor_ValueType(Temp* self, void* arg) throw();
void Json_Value_dtor(Temp* self) throw();
void CreateRangeT_float_JSONMetaData_2(Result* self, Temp* temp, float a, float b, uint32_t c) throw();

Result* CreateRangedTypeT_float_JSONMetaData_2(Result* arParent, float avMin, float avMax, uint32_t auiFlags)
{
    Temp range;
    Json_Value_ctor_ValueType(&range, 0);
    CreateRangeT_float_JSONMetaData_2(arParent, &range, avMin, avMax, auiFlags);
    Json_Value_dtor(&range);
    return arParent;
}
}   // namespace ns_CreateRangedTypeT_float_JSONMetaData_2

// @f4 0x142970a70  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_Json_Value_PreviousValueInvokedDetect {
namespace Json {
class Value;
}
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<Json::Value *, Json::Value *,
                       BSTScrapSet<Json::Value *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    JsonValueScrapTree;

template <>
class BSTBTreePolicy<Json::Value *, Json::Value *,
                     BSTScrapSet<Json::Value *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef Json::Value *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight_Json(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode_Json(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the Json::Value * scrap set.
template <>
bool JsonValueScrapTree::InsertEntry(
    Node *apNode, unsigned &aruiHeightModified, EntryAccum &arAccum, const Key &arKey,
    const Key &arValue, PreviousValueInvokedDetect<NoOpFunctor> &arPreviousValue,
    bool abRequireUnique) {
  const unsigned size = apNode->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (arKey <= apNode->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && apNode->keys[hi].key == arKey) {
    if (!abRequireUnique) {
      arPreviousValue.countAdded = 0;
      return true;
    }
    arPreviousValue.countAdded = 0;
    return false;
  }
  EntryAccum accum;
  accum.right = 0;
  Node *child = apNode->children[hi];
  if (child) {
    bool ok = InsertEntry(child, aruiHeightModified, accum, arKey, arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return ok;
  } else {
    accum.entry.key = arKey;
    aruiHeightModified = 1;
  }
  if (size < Capacity) {
    apNode->BSTBTreePolicy_ShiftRight_Json(hi, size);
    new (apNode->keys + hi) Entry(accum.entry);
    apNode->children[hi + 1] = accum.right;
    apNode->size = size + 1;
    aruiHeightModified = 0;
    return true;
  }
  Node *right = NewNode();
  if (hi < Half) {
    arAccum.AdoptNodeEntry(apNode, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(apNode->keys + hi + 1, bytes, apNode->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(apNode->children + 2 + hi, bytes, apNode->children + 1 + hi, bytes);
    }
    new (apNode->keys + hi) Entry(accum.entry);
    apNode->children[hi + 1] = accum.right;
    memcpy_s(right->keys, Half * sizeof(Entry), apNode->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             apNode->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      arAccum.AdoptNodeEntry(apNode, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_Json(0, apNode, Half + 1, prefix);
      new (right->keys + prefix) Entry(accum.entry);
      right->children[prefix + 1] = accum.right;
      dest = shift;
    } else {
      arAccum.entry.key = accum.entry.key;
      arAccum.right = accum.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode_Json(dest, apNode, Half + dest, Half - dest);
  }
  apNode->size = Half;
  right->size = Half;
  right->children[0] = arAccum.right;
  arAccum.right = right;
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_Json_Value_PreviousValueInvokedDetect

// @f4 0x142970d50  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_Json_Value_BSTScrapSet {
// Stand-ins (Q5 flagged until include/ has these).
struct Node {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node* f18;   // +0x18
};

struct LocalA {
    void* f0;
    void* f8;
};

struct LocalS {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry_Json_Value_PreviousValueInvokedDetect(Cls*, Node*, int*, LocalA*, void*, void*, LocalS*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls*, int);

bool BSTBTreePolicy_InsertEntry_Json_Value_BSTScrapSet(Cls* self, Node** arpNode, void* arKey, void* arValue, uint64_t arPreviousValue, bool abRequireUnique)
{
    Node* cur = *arpNode;
    LocalA accum;
    accum.f8 = 0;
    int status = 0;
    LocalS pvhid;
    pvhid.f0 = arPreviousValue;
    pvhid.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry_Json_Value_PreviousValueInvokedDetect(self, cur, &status, &accum, arKey, arValue, &pvhid, abRequireUnique);
    if (status != 0) {
        Node* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = accum.f0;
        n->f38 = accum.f8;
        *arpNode = n;
    }
    self->f8 += pvhid.f8;
    return ok;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_Json_Value_BSTScrapSet

// @f4 0x142970e30  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_Json {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_Json_Value_BSTScrapSet(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_Json(Pool* pool, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_Json_Value_BSTScrapSet(pool, &pool->root, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_Json

// @f4 0x142970ed0  bscore/bstbtree.h:966
// addr: 0x140063c60
// src: reasoned from disassembly
class TESObjectREFR;

struct NoOpSearchFunctor
{
};

// Node of the b-tree: up to 6 keys and 7 child pointers, the key count at the end.
struct BTreeSearchNode
{
    TESObjectREFR * m_keys[6];
    BTreeSearchNode * m_children[7];
    unsigned int m_uiCount;
};

// Descends the tree from apNode following the key arKey refers to, binary
// searching each level; true if a key compares equal, false at a null child.
bool BSTBTreePolicy_Search_Json(BTreeSearchNode const * apNode, TESObjectREFR * const & arKey, NoOpSearchFunctor & arFunctor)
{
    BTreeSearchNode const * pNode = apNode;
    bool bResult = false;
    for (;;)
    {
        unsigned int uiCount = pNode->m_uiCount;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        if (uiCount)
        {
            TESObjectREFR * pKey = arKey;
            while (uiLow < uiHigh)
            {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (pKey <= pNode->m_keys[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->m_keys[uiHigh] == pKey)
            {
                bResult = true;
                break;
            }
        }
        pNode = pNode->m_children[uiHigh];
        if (!pNode)
            break;
    }
    return bResult;
}

// @f4 0x142970f50  bscore/bstbtree.h:251
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_Json(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_Json_Value_NoOpFunctor(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot_Json(a, b, c, d, false);
}

// @f4 0x142970f70  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_Json {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_Json(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_Json

// @f4 0x142970fc0  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_Json {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_Json(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_Json

// @f4 0x142971010  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_Json {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_Json(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_Json

// @f4 0x142971060  bscore/bstscrapset.h:48
namespace ns_BSTScrapSet_Json_Value_ctor {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_Json_Value_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTScrapSet_Json_Value_ctor

// @f4 0x142971100  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_Json {
// addr: 0x140065150
// src: public symbol PC_PDB_2019 0x140065150

struct Node {
    char pad[0x30];
    Node* next;
};

struct Block {
    char pad[0x30];
    Node* slots[8];
    char pad2[0x68 - 0x70 + 0x40];
    unsigned int count;
};

struct Policy {
    void* arena;
    unsigned int size;
    int used;
    Block* root;
    Node* nodes;
};

struct NoOp {
};

extern "C" void BSTBTreePolicy_ClearNode_Json(Policy* self, Node** node, NoOp& functor, bool freeMemory);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(const Policy* self, void* p);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Policy* self);

void BSTBTreePolicy_dtor_Json(Policy* self)
{
    Block* block = self->root;
    if (block) {
        NoOp functor;
        unsigned int n = *(unsigned int*)((char*)block + 0x68);
        if (n) {
            Node** p = (Node**)((char*)block + 0x30);
            do {
                BSTBTreePolicy_ClearNode_Json(self, p, functor, true);
                ++p;
                --n;
            } while (n);
            BSTBTreePolicy_ClearNode_Json(self, p, functor, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(self, block);
        self->used += -6;
    }
    Node** pp = (Node**)&self->root;
    *pp = 0;
    Node* node = self->nodes;
    while (node) {
        Node* cur = node;
        node = node->next;
        BSTObjectArenaScrapAlloc_Deallocate(self, cur);
    }
    self->size = 0;
    BSTObjectArenaScrapAllocBase_dtor(self);
}
}   // namespace ns_BSTBTreePolicy_dtor_Json

// @f4 0x142971270
// BSTScrapSet_Entry_scalar_deleting_dtor_Json: deleting destructor of a pooled object with nothing to tear down: returns
// the block to the small-block pool when bit 0 of a_flags asks for it.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct TrivialPooled
{
    TrivialPooled* BSTScrapSet_Entry_scalar_deleting_dtor_Json(unsigned int a_flags);
};

TrivialPooled* TrivialPooled::BSTScrapSet_Entry_scalar_deleting_dtor_Json(unsigned int a_flags)
{
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}

// @f4 0x1429712d0  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_Json {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_Json(Output* output, SourceTable* apNode, uint32_t auiIndex)
{
    memcpy_s(output, 8, &apNode->unknown000[auiIndex], 8);
    output->unknown008 = apNode->unknown030[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_Json

// @f4 0x142971320  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_Json {
extern void BSTBTreePolicy_ClearNode_Json(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_Json(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_Json(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_Json

// @f4 0x142971380  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_Json {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_Json(void* apArg1, void* apNode, uint8_t abFreeMemory)
{
    void* obj = apArg1;
    if (abFreeMemory != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apNode + 0x68)) = 0;
        *((void**)((uintptr_t)apNode + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apNode;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_Json

// @f4 0x1429713d0  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_Json {
// Copies count entries between two paired tables: the second table follows the first seven entries.
void BSTBTreePolicy_MoveToNode_Json(uint64_t* apDestNode, uint32_t auiDestIndex, const uint64_t* apSourceNode, uint32_t auiSourceIndex, uint32_t auiCount)
{
    if (auiCount)
    {
        size_t bytes = auiCount * sizeof(uint64_t);
        memcpy_s(apDestNode + auiDestIndex, bytes, apSourceNode + auiSourceIndex, bytes);
        memcpy_s(apDestNode + auiDestIndex + 7, bytes, apSourceNode + auiSourceIndex + 7, bytes);
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_Json

// @f4 0x142971450  bscore/bstbtree.h:1100
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_Json(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}

// @f4 0x1429714b0  bscore/bstbtree.h:347
namespace ns_BSTBTreePolicy_QContainsKeyImpl_Json {
struct BTreeNode
{
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTreeSet
{
    uint64_t unk00;
    uint64_t unk08;
    BTreeNode* root;
};
bool BSTBTreePolicy_QContainsKeyImpl_Json(BTreeSet* set, const uint64_t& arKey)
{
    if (set->root)
    {
        bool found = false;
        BTreeNode* node = set->root;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi)
            {
                uint32_t mid = (lo + hi) >> 1;
                if (arKey <= node->keys[mid])
                    hi = mid;
                else
                    lo = mid + 1;
            }
            if (hi < count && node->keys[hi] == arKey)
            {
                found = true;
                break;
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace ns_BSTBTreePolicy_QContainsKeyImpl_Json

// @f4 0x1429715a0  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_Json_Value_BSTScrapSet {
struct BTreeNode {
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTree {
    void* field_0;
    uint32_t size;
    uint32_t nodeCount;
    BTreeNode* root;
    BTreeNode* freeList;
};

struct BTreeSplit {
    uint64_t key;
    BTreeNode* right;
};

struct BTreeInsertState {
    bool* owner;
    uint32_t added;
};

BTreeNode* BSTObjectArenaScrapAlloc_Allocate(BTree* tree, uint32_t size);
bool BSTBTreePolicy_InsertEntry_Json_Value_PreviousValueInvokedDetect(BTree* tree, BTreeNode* node, int* split, BTreeSplit* result, const uint64_t* key, void* value,
                   BTreeInsertState* state, bool replace);

bool BSTBTreePolicy_SetAtImpl_Json_Value_BSTScrapSet(BTree* tree, const uint64_t* arKey, void* arValue)
{
    if (!tree->root) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 0;
        tree->root = node;
        node->children[0] = 0;
    }
    BTreeNode* root = tree->root;
    bool seen;
    BTreeSplit result;
    result.right = 0;
    int split = 0;
    BTreeInsertState state = { &seen, 1 };
    bool added = BSTBTreePolicy_InsertEntry_Json_Value_PreviousValueInvokedDetect(tree, root, &split, &result, arKey, arValue, &state, false);
    if (split) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 1;
        node->children[0] = root;
        node->keys[0] = result.key;
        node->children[1] = result.right;
        tree->root = node;
    }
    tree->size += state.added;
    return added;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_Json_Value_BSTScrapSet

// @f4 0x142971710  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_Json {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight_Json(uint64_t* apNode, uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t count = auiEnd - auiStart;
    if (count == 0)
        return;

    memmove_s(apNode + auiStart + 1, count * sizeof(uint64_t), apNode + auiStart, count * sizeof(uint64_t));
    memmove_s(apNode + auiStart + 8, count * sizeof(uint64_t), apNode + auiStart + 7, count * sizeof(uint64_t));
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_Json
