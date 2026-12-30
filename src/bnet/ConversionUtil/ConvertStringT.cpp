// Functions of bnet/ConversionUtil/ConvertStringT in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stdarg.h>
#include <cstdarg>
#include <memory>
#include <ctype.h>
#include <new>
#include <type_traits>
#include <vector>
#include <stddef.h>
#include <utility>
#include <stdexcept>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1426c5060
namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_32_0 {
extern "C" int bnet_ElementNode_GetString(void* self, void* a2, void* a3);
extern "C" void bnet_JsonSubString_CopyTo_32_1(const void* view, void* out);
extern "C" void bnet_impl_detail_FixedString_format_512_0(void* a1, const char* fmt, uint64_t a3, void* a4);

struct bnet_ConversionUtil_ConvertStringT_Convert_32_0_Struct {
    uint64_t unk00;
    void* unk08;
    uint64_t* unk10;
    void* unk18;
};

extern "C" bool bnet_ConversionUtil_ConvertStringT_Convert_32_0(bnet_ConversionUtil_ConvertStringT_Convert_32_0_Struct* self, void* a2, void* a3)
{
    uint64_t view[2];
    view[0] = 0;
    view[1] = 0;

    if (bnet_ElementNode_GetString(self->unk08, a2, view) == 0) {
        bnet_JsonSubString_CopyTo_32_1(view, a3);
        return true;
    }

    bnet_impl_detail_FixedString_format_512_0(self->unk18, "%s: \"%s\" not found in JSON", self->unk00, a2);
    *self->unk10 = 0x2000000000005ULL;
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_32_0

// @f4 0x1426c50f0
namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_40_0 {
struct JsonDocument;
struct ErrorLog;

// A JSON value handle (two words, empty when zero).
struct JsonValue
{
    uint64_t node;
    uint64_t document;
};

int bnet_ElementNode_GetString(JsonDocument* document, const char* name, JsonValue* value);
void bnet_JsonSubString_CopyTo_40_1(JsonValue* value, void* out);
void bnet_impl_detail_FixedString_format_512_0(ErrorLog* log, const char* format, const char* context, const char* name);

// Reads named members out of a JSON object, logging and recording an error for missing ones.
struct JsonObjectReader
{
    const char* context;   // 0x00
    JsonDocument* object;  // 0x08
    uint64_t* result;      // 0x10
    ErrorLog* log;         // 0x18

    bool bnet_ConversionUtil_ConvertStringT_Convert_40_0(const char* name, void* out);
};

// Reads member name into out; returns false (and records "not found") when the object lacks it.
bool JsonObjectReader::bnet_ConversionUtil_ConvertStringT_Convert_40_0(const char* name, void* out)
{
    JsonValue value = { 0, 0 };
    if (bnet_ElementNode_GetString(object, name, &value) == 0)
    {
        bnet_JsonSubString_CopyTo_40_1(&value, out);
        return true;
    }
    bnet_impl_detail_FixedString_format_512_0(log, "%s: \"%s\" not found in JSON", context, name);
    *result = 0x2000000000005;
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_40_0

// @f4 0x1426c5180
namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_64_0 {
// bnet_ConversionUtil_ConvertStringT_Convert_64_0: reads the value of a key from a JSON object into the destination through bnet_JsonSubString_CopyTo_64_1. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void bnet_JsonSubString_CopyTo_64_1(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int bnet_ElementNode_GetString(JsonObject* object, const char* key, EscapedStringView* view);
void bnet_impl_detail_FixedString_format_512_0(Log* log, const char* format, ...);

bool bnet_ConversionUtil_ConvertStringT_Convert_64_0(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (bnet_ElementNode_GetString(reader->object, key, &view) == 0)
    {
        bnet_JsonSubString_CopyTo_64_1(&view, destination);
        return true;
    }
    bnet_impl_detail_FixedString_format_512_0(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_64_0

// @f4 0x1426c5b40
namespace ns_bnet_ConversionUtil_ConvertStringT_OnError {
struct Object;
struct Type1_10;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	Type1_10* p10;
	unsigned __int64 u18;
};

struct Type1_10
{
	unsigned __int64 u0;
};

extern char str_s_s_not_found_in_JSON[];
void bnet_impl_detail_FixedString_format_512_0(unsigned __int64, void*, unsigned __int64, unsigned __int64);

void bnet_ConversionUtil_ConvertStringT_OnError(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 u182 = apThis->u18;
	bnet_impl_detail_FixedString_format_512_0(u182, str_s_s_not_found_in_JSON, apThis->u0, auiArg1);
	Type1_10* p102 = apThis->p10;
	apThis->p10->u0 = 0x2000000000005;
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_OnError

// @f4 0x1426c5ce0
namespace ns_bnet_ConversionUtil_ConvertStringT_operator_call_32_bool {
struct ConvertStringT
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct FlagBits
{
    bool value; // +0x0
};

void bnet_JsonSubString_CopyTo_32_1(void*, void*);
int bnet_ElementNode_GetString(void*, void*, void*, unsigned char);
bool bnet_ConversionUtil_ConvertStringT_Convert_32_0(ConvertStringT*, void*, void*, bool);

bool bnet_ConversionUtil_ConvertStringT_operator_call_32_bool(ConvertStringT* apArg1, void* apArg2, void* apArg3, unsigned char apArg4)
{
    FlagBits flags = {};
    if (apArg4 != 0)
    {
        StackObj20 tmp;
        tmp.m0 = 0;
        tmp.m8 = 0;
        if (bnet_ElementNode_GetString(apArg1->m8, apArg2, &tmp, apArg4) == 0)
        {
            bnet_JsonSubString_CopyTo_32_1(&tmp, apArg3);
            return true;
        }
        return false;
    }
    return bnet_ConversionUtil_ConvertStringT_Convert_32_0(apArg1, apArg2, apArg3, flags.value);
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_operator_call_32_bool

// @f4 0x1426c5d40
namespace ns_bnet_ConversionUtil_ConvertStringT_operator_call_64_bool {
// 16-byte value filled by the JSON lookup (zero-initialized before the call).
struct Pair { uint64_t a; uint64_t b; };

int bnet_ElementNode_GetString(void* inner, void* a, Pair* out);
void bnet_JsonSubString_CopyTo_64_1(Pair* p, void* b);

// Empty tag passed by value: bnet_ConversionUtil_ConvertStringT_Convert_64_0 (the "required field" reader that logs
// "%s: \"%s\" not found in JSON") never reads its 4th argument, and the caller passes an
// arbitrary register byte for it, as MSVC does for an empty class argument.
struct Tag {};

struct Owner
{
    char pad00[8];
    void* inner;        // 0x08
    bool bnet_ConversionUtil_ConvertStringT_Convert_64_0(void* a, void* b, Tag tag);
    bool bnet_ConversionUtil_ConvertStringT_operator_call_64_bool(void* a, void* b, bool optional);
};

bool Owner::bnet_ConversionUtil_ConvertStringT_operator_call_64_bool(void* a, void* b, bool optional)
{
    if (optional)
    {
        Pair tmp = { 0, 0 };
        if (bnet_ElementNode_GetString(inner, a, &tmp) == 0)
        {
            bnet_JsonSubString_CopyTo_64_1(&tmp, b);
            return true;
        }
        return false;
    }
    return bnet_ConversionUtil_ConvertStringT_Convert_64_0(a, b, Tag());
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_operator_call_64_bool

// @f4 0x1426c5dc0
namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_32 {
struct EscapedStringView {
    uint64_t a;
    uint64_t b;
};
extern "C" int bnet_ElementNode_GetString(void* p, void* key, EscapedStringView* out);
void UnescapeString(const EscapedStringView* view, void* out);
bool bnet_ConversionUtil_ConvertStringT_Convert_32(void** self, void* key, void* out) {
    EscapedStringView view = {0, 0};
    if (bnet_ElementNode_GetString(self[1], key, &view) == 0) {
        UnescapeString(&view, out);
        return true;
    }
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_32

// @f4 0x1426c5e10
extern int bnet_ElementNode_GetString(void* obj, void* arg, uint64_t* out);
extern void bnet_JsonSubString_CopyTo_64_1(uint64_t* in, void* out);

bool bnet_ConversionUtil_ConvertStringT_Convert_64(const void* self, void* arg, void* out)
{
    uint64_t tmp[2];
    tmp[0] = 0;
    tmp[1] = 0;
    if (bnet_ElementNode_GetString(*reinterpret_cast<void* const*>(static_cast<const uint8_t*>(self) + 8), arg, tmp) == 0) {
        bnet_JsonSubString_CopyTo_64_1(tmp, out);
        return true;
    }
    return false;
}

// @f4 0x1426c5e60
namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_96_0 {
struct JsonObject;
struct JsonReaderLog;
struct DecodedText;

struct TextView
{
    const char* data;
    size_t size;
};

struct JsonReadError
{
    static const uint64_t MissingKey = 0x0002000000000005ULL;
    uint64_t code;
};

struct JsonReader
{
    const char* context;
    JsonObject* object;
    JsonReadError* error;
    JsonReaderLog* log;
};

int bnet_ElementNode_GetString(JsonObject* object, const char* key, TextView* text);
void bnet_JsonSubString_CopyTo_96_1(const TextView* text, DecodedText* destination);
void bnet_impl_detail_FixedString_format_512_0(JsonReaderLog* log, const char* format, ...);

bool bnet_ConversionUtil_ConvertStringT_Convert_96_0(JsonReader* reader, const char* key, DecodedText* destination)
{
    TextView text = { 0, 0 };
    if (bnet_ElementNode_GetString(reader->object, key, &text) == 0)
    {
        bnet_JsonSubString_CopyTo_96_1(&text, destination);
        return true;
    }

    bnet_impl_detail_FixedString_format_512_0(reader->log, "%s: \"%s\" not found in JSON", reader->context, key);
    reader->error->code = JsonReadError::MissingKey;
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_96_0

// @f4 0x1426c8690
namespace ns_bnet_ConversionUtil_ConvertStringT_operator_call_256_0 {
struct JsonParser;
struct TextBuffer;
struct JsonReader
{
    const void* readerState;
    JsonParser* parser;
};
struct TextView
{
    const char* data;
    size_t size;
};

int32_t bnet_ElementNode_GetString(JsonParser* parser, const char* key, TextView* text);
void bnet_JsonSubString_CopyTo_256_0(const TextView* text, TextBuffer* decoded);

bool bnet_ConversionUtil_ConvertStringT_operator_call_256_0(const JsonReader* reader, const char* key, TextBuffer* decoded)
{
    TextView text = {};
    if (bnet_ElementNode_GetString(reader->parser, key, &text) == 0)
    {
        bnet_JsonSubString_CopyTo_256_0(&text, decoded);
        return true;
    }
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_operator_call_256_0

// @f4 0x1426c86f0
namespace ns_bnet_ConversionUtil_ConvertStringT_operator_call_33_OptionalT {
struct Reader;
struct Record
{
    void* data;
    size_t size;
};

struct RecordReader
{
    void* dispatch;
    Reader* reader;
};

int bnet_ElementNode_GetString(Reader* reader, uint32_t recordIndex, Record* record);
void bnet_JsonSubString_CopyTo_33_1(Record* record, void* output);

bool bnet_ConversionUtil_ConvertStringT_operator_call_33_OptionalT(RecordReader* source, uint32_t recordIndex, void* output)
{
    Record record = {};
    if (bnet_ElementNode_GetString(source->reader, recordIndex, &record) == 0)
    {
        bnet_JsonSubString_CopyTo_33_1(&record, output);
        return true;
    }
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_operator_call_33_OptionalT

// @f4 0x1426c8760
namespace ns_bnet_ConversionUtil_ConvertStringT_operator_call_80_OptionalT {
// A borrowed byte range: not owned, just a pointer and a count.
struct StringRange {
    const char* data;
    uintptr_t length;
};

class LookupTable {
public:
    void* unk00;
    void* unk08;

    bool bnet_ConversionUtil_ConvertStringT_operator_call_80_OptionalT(const char* key, void* dest);
};

int bnet_ElementNode_GetString(void* table, const char* key, StringRange* out);
void bnet_JsonSubString_CopyTo_80_1(const StringRange* src, void* dest);

bool LookupTable::bnet_ConversionUtil_ConvertStringT_operator_call_80_OptionalT(const char* key, void* dest)
{
    StringRange range = {};
    if (bnet_ElementNode_GetString(unk08, key, &range) == 0)
    {
        bnet_JsonSubString_CopyTo_80_1(&range, dest);
        return true;
    }
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_operator_call_80_OptionalT

// @f4 0x1426c9200
uint64_t bnet_ElementNode_GetString(uint64_t, uint64_t, uint64_t);
uint64_t bnet_JsonSubString_CopyTo_256_0(uint64_t, uint64_t);

uint8_t bnet_ConversionUtil_ConvertStringT_Convert_256_0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value1 = static_cast<uint64_t>(0);
    localState1.value2 = static_cast<uint64_t>(0);
    const uint64_t callResult1 = bnet_ElementNode_GetString(value1, arg2, reinterpret_cast<uintptr_t>(&localState1));
    if (!(static_cast<uint32_t>(callResult1) != 0)) {
        bnet_JsonSubString_CopyTo_256_0(reinterpret_cast<uintptr_t>(&localState1), arg3);
        return 1;
    }
    return 0;
}

// @f4 0x1426c9250
extern int bnet_ElementNode_GetString(void* obj, void* arg, uint64_t* out);
extern void bnet_JsonSubString_CopyTo_33_1(uint64_t* in, void* out);

bool bnet_ConversionUtil_ConvertStringT_Convert_33(const void* self, void* arg, void* out)
{
    uint64_t tmp[2];
    tmp[0] = 0;
    tmp[1] = 0;
    if (bnet_ElementNode_GetString(*reinterpret_cast<void* const*>(static_cast<const uint8_t*>(self) + 0x8), arg, tmp) == 0) {
        bnet_JsonSubString_CopyTo_33_1(tmp, out);
        return true;
    }
    return false;
}

// @f4 0x1426c92a0
namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_33_0 {
// bnet_ConversionUtil_ConvertStringT_Convert_33_0: reads the value of a key from a JSON object into the destination through bnet_JsonSubString_CopyTo_33_1. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void bnet_JsonSubString_CopyTo_33_1(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int bnet_ElementNode_GetString(JsonObject* object, const char* key, EscapedStringView* view);
void bnet_impl_detail_FixedString_format_512_0(Log* log, const char* format, ...);

bool bnet_ConversionUtil_ConvertStringT_Convert_33_0(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (bnet_ElementNode_GetString(reader->object, key, &view) == 0)
    {
        bnet_JsonSubString_CopyTo_33_1(&view, destination);
        return true;
    }
    bnet_impl_detail_FixedString_format_512_0(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_33_0

// @f4 0x1426c9330
namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_50_0 {
// bnet_ConversionUtil_ConvertStringT_Convert_50_0: reads the value of a key from a JSON object into the destination through bnet_JsonSubString_CopyTo_50_1. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void bnet_JsonSubString_CopyTo_50_1(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int bnet_ElementNode_GetString(JsonObject* object, const char* key, EscapedStringView* view);
void bnet_impl_detail_FixedString_format_512_0(Log* log, const char* format, ...);

bool bnet_ConversionUtil_ConvertStringT_Convert_50_0(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (bnet_ElementNode_GetString(reader->object, key, &view) == 0)
    {
        bnet_JsonSubString_CopyTo_50_1(&view, destination);
        return true;
    }
    bnet_impl_detail_FixedString_format_512_0(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_50_0

// @f4 0x1426c93c0
namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_50_0_2 {
// bnet_ConversionUtil_ConvertStringT_Convert_50_0_2: reads the value of a key from a JSON object into the destination through bnet_JsonSubString_CopyTo_50_0. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void bnet_JsonSubString_CopyTo_50_0(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int bnet_ElementNode_GetString(JsonObject* object, const char* key, EscapedStringView* view);
void bnet_impl_detail_FixedString_format_512_0(Log* log, const char* format, ...);

bool bnet_ConversionUtil_ConvertStringT_Convert_50_0_2(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (bnet_ElementNode_GetString(reader->object, key, &view) == 0)
    {
        bnet_JsonSubString_CopyTo_50_0(&view, destination);
        return true;
    }
    bnet_impl_detail_FixedString_format_512_0(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_50_0_2

// @f4 0x1426c9450
namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_80 {
struct HuntContext {
    uint64_t node;
    uint64_t key;
};

struct LockOwner {
    uint64_t reserved;
    void* mutex;
};

int bnet_ElementNode_GetString(void* owner, void* value, HuntContext* out);
void bnet_JsonSubString_CopyTo_80_1(HuntContext* context, void* value);

bool bnet_ConversionUtil_ConvertStringT_Convert_80(LockOwner* owner, void* value, void* callback)
{
    HuntContext context = {};
    if (!bnet_ElementNode_GetString(owner->mutex, value, &context)) {
        bnet_JsonSubString_CopyTo_80_1(&context, callback);
        return true;
    }
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_80

// @f4 0x1426c94a0
namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_200_0 {
// bnet_ConversionUtil_ConvertStringT_Convert_200_0: reads the value of a key from a JSON object into the destination through bnet_JsonSubString_CopyTo_200_1. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void bnet_JsonSubString_CopyTo_200_1(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int bnet_ElementNode_GetString(JsonObject* object, const char* key, EscapedStringView* view);
void bnet_impl_detail_FixedString_format_512_0(Log* log, const char* format, ...);

bool bnet_ConversionUtil_ConvertStringT_Convert_200_0(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (bnet_ElementNode_GetString(reader->object, key, &view) == 0)
    {
        bnet_JsonSubString_CopyTo_200_1(&view, destination);
        return true;
    }
    bnet_impl_detail_FixedString_format_512_0(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_200_0

// @f4 0x1426ce330
namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_37_0 {
// bnet_ConversionUtil_ConvertStringT_Convert_37_0: reads the value of a key from a JSON object into the destination through bnet_JsonSubString_CopyTo_37_1. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void bnet_JsonSubString_CopyTo_37_1(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int bnet_ElementNode_GetString(JsonObject* object, const char* key, EscapedStringView* view);
void bnet_impl_detail_FixedString_format_512_0(Log* log, const char* format, ...);

bool bnet_ConversionUtil_ConvertStringT_Convert_37_0(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (bnet_ElementNode_GetString(reader->object, key, &view) == 0)
    {
        bnet_JsonSubString_CopyTo_37_1(&view, destination);
        return true;
    }
    bnet_impl_detail_FixedString_format_512_0(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_37_0

// @f4 0x1426ce3c0
namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_80_0 {
// Reads a named string field out of a bnet JSON element and reports a
// descriptive parse failure on the owning reader object.

struct JsonSubString
{
    const char* text;
    size_t length;
};

struct ElementNode;
struct FixedStringBuffer;

// src: reasoned
int bnet_ElementNode_GetString(ElementNode* node, const char* name, JsonSubString& out);
void bnet_JsonSubString_CopyTo_80_1(const JsonSubString& src, void* dest);
void bnet_impl_detail_FixedString_format_512_0(FixedStringBuffer* message, const char* format, const char* readerName, const char* fieldName);

extern const char str_s_s_not_found_in_JSON[];

// src: reasoned
struct JsonReader
{
    const char* readerName;
    ElementNode* node;
    unsigned __int64* status;
    FixedStringBuffer* message;
};

bool bnet_ConversionUtil_ConvertStringT_Convert_80_0(JsonReader* self, const char* fieldName, void* out)
{
    JsonSubString value;
    value.text = nullptr;
    value.length = 0;

    if (bnet_ElementNode_GetString(self->node, fieldName, value) == 0)
    {
        bnet_JsonSubString_CopyTo_80_1(value, out);
        return true;
    }

    bnet_impl_detail_FixedString_format_512_0(self->message, str_s_s_not_found_in_JSON, self->readerName, fieldName);
    *self->status = 0x2000000000005ULL;
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_80_0

// @f4 0x1426d0630
extern int bnet_ElementNode_GetString(void* obj, void* arg, uint64_t* out);
extern void bnet_JsonSubString_CopyTo_300_1(uint64_t* in, void* out);

bool bnet_ConversionUtil_ConvertStringT_operator_call_300_OptionalT(const void* self, void* arg, void* out)
{
    uint64_t tmp[2];
    tmp[0] = 0;
    tmp[1] = 0;
    if (bnet_ElementNode_GetString(*reinterpret_cast<void* const*>(static_cast<const uint8_t*>(self) + 0x8), arg, tmp) == 0) {
        bnet_JsonSubString_CopyTo_300_1(tmp, out);
        return true;
    }
    return false;
}

// @f4 0x1426d0680
extern int bnet_ElementNode_GetString(void* obj, void* arg, uint64_t* out);
extern void bnet_JsonSubString_CopyTo_40_1(uint64_t* in, void* out);

bool bnet_ConversionUtil_ConvertStringT_operator_call_40_OptionalT(const void* self, void* arg, void* out)
{
    uint64_t tmp[2];
    tmp[0] = 0;
    tmp[1] = 0;
    if (bnet_ElementNode_GetString(*reinterpret_cast<void* const*>(static_cast<const uint8_t*>(self) + 0x8), arg, tmp) == 0) {
        bnet_JsonSubString_CopyTo_40_1(tmp, out);
        return true;
    }
    return false;
}

// @f4 0x1426d06d0
extern int bnet_ElementNode_GetString(void* obj, void* arg, uint64_t* out);
extern void bnet_JsonSubString_CopyTo_200_1(uint64_t* in, void* out);

bool bnet_ConversionUtil_ConvertStringT_operator_call_200_OptionalT(const void* self, void* arg, void* out)
{
    uint64_t tmp[2];
    tmp[0] = 0;
    tmp[1] = 0;
    if (bnet_ElementNode_GetString(*reinterpret_cast<void* const*>(static_cast<const uint8_t*>(self) + 0x8), arg, tmp) == 0) {
        bnet_JsonSubString_CopyTo_200_1(tmp, out);
        return true;
    }
    return false;
}

// @f4 0x1426d0cf0
extern int bnet_ElementNode_GetString(void* obj, void* arg, uint64_t* out);
extern void bnet_JsonSubString_CopyTo_300_1(uint64_t* in, void* out);

bool bnet_ConversionUtil_ConvertStringT_Convert_300(const void* self, void* arg, void* out)
{
    uint64_t tmp[2];
    tmp[0] = 0;
    tmp[1] = 0;
    if (bnet_ElementNode_GetString(*reinterpret_cast<void* const*>(static_cast<const uint8_t*>(self) + 0x8), arg, tmp) == 0) {
        bnet_JsonSubString_CopyTo_300_1(tmp, out);
        return true;
    }
    return false;
}

// @f4 0x1426d0d40
namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_300_0 {
// bnet_ConversionUtil_ConvertStringT_Convert_300_0: reads the value of a key from a JSON object into the destination through bnet_JsonSubString_CopyTo_300_1. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void bnet_JsonSubString_CopyTo_300_1(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int bnet_ElementNode_GetString(JsonObject* object, const char* key, EscapedStringView* view);
void bnet_impl_detail_FixedString_format_512_0(Log* log, const char* format, ...);

bool bnet_ConversionUtil_ConvertStringT_Convert_300_0(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (bnet_ElementNode_GetString(reader->object, key, &view) == 0)
    {
        bnet_JsonSubString_CopyTo_300_1(&view, destination);
        return true;
    }
    bnet_impl_detail_FixedString_format_512_0(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_300_0

// @f4 0x1426d0dd0
extern int bnet_ElementNode_GetString(void* obj, void* arg, uint64_t* out);
extern void bnet_JsonSubString_CopyTo_40_1(uint64_t* in, void* out);

bool bnet_ConversionUtil_ConvertStringT_Convert_40(const void* self, void* arg, void* out)
{
    uint64_t tmp[2];
    tmp[0] = 0;
    tmp[1] = 0;
    if (bnet_ElementNode_GetString(*reinterpret_cast<void* const*>(static_cast<const uint8_t*>(self) + 0x8), arg, tmp) == 0) {
        bnet_JsonSubString_CopyTo_40_1(tmp, out);
        return true;
    }
    return false;
}

// @f4 0x1426d0e20
extern int bnet_ElementNode_GetString(void* obj, void* arg, uint64_t* out);
extern void bnet_JsonSubString_CopyTo_200_1(uint64_t* in, void* out);

bool bnet_ConversionUtil_ConvertStringT_Convert_200(const void* self, void* arg, void* out)
{
    uint64_t tmp[2];
    tmp[0] = 0;
    tmp[1] = 0;
    if (bnet_ElementNode_GetString(*reinterpret_cast<void* const*>(static_cast<const uint8_t*>(self) + 0x8), arg, tmp) == 0) {
        bnet_JsonSubString_CopyTo_200_1(tmp, out);
        return true;
    }
    return false;
}

// @f4 0x1426d3890
namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_10_0 {
// bnet_ConversionUtil_ConvertStringT_Convert_10_0: reads the value of a key from a JSON object into the destination through bnet_JsonSubString_CopyTo_10_1. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void bnet_JsonSubString_CopyTo_10_1(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int bnet_ElementNode_GetString(JsonObject* object, const char* key, EscapedStringView* view);
void bnet_impl_detail_FixedString_format_512_0(Log* log, const char* format, ...);

bool bnet_ConversionUtil_ConvertStringT_Convert_10_0(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (bnet_ElementNode_GetString(reader->object, key, &view) == 0)
    {
        bnet_JsonSubString_CopyTo_10_1(&view, destination);
        return true;
    }
    bnet_impl_detail_FixedString_format_512_0(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_10_0

// @f4 0x1426d3920
namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_500_0 {
// bnet_ConversionUtil_ConvertStringT_Convert_500_0: reads the value of a key from a JSON object into the destination through bnet_JsonSubString_CopyTo_500_1. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void bnet_JsonSubString_CopyTo_500_1(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int bnet_ElementNode_GetString(JsonObject* object, const char* key, EscapedStringView* view);
void bnet_impl_detail_FixedString_format_512_0(Log* log, const char* format, ...);

bool bnet_ConversionUtil_ConvertStringT_Convert_500_0(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (bnet_ElementNode_GetString(reader->object, key, &view) == 0)
    {
        bnet_JsonSubString_CopyTo_500_1(&view, destination);
        return true;
    }
    bnet_impl_detail_FixedString_format_512_0(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_500_0

// @f4 0x1426d7c80
namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_16_0 {
// bnet_ConversionUtil_ConvertStringT_Convert_16_0: reads field a_key from a JSON object into a_out. When the field is missing,
// logs "<reader>: "<key>" not found in JSON" and records error 0x2000000000005.

struct JsonValue
{
    void* type;
    void* data;
};

struct JsonObject;
struct JsonLog;

int bnet_ElementNode_GetString(JsonObject* a_object, const char* a_key, JsonValue* a_value);
void bnet_JsonSubString_CopyTo_16_0(JsonValue* a_value, void* a_out);
void bnet_impl_detail_FixedString_format_512_0(JsonLog* a_log, const char* a_format, ...);

struct JsonFieldReader
{
    bool bnet_ConversionUtil_ConvertStringT_Convert_16_0(const char* a_key, void* a_out);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    JsonLog* log;
};

bool JsonFieldReader::bnet_ConversionUtil_ConvertStringT_Convert_16_0(const char* a_key, void* a_out)
{
    JsonValue value;
    value.type = 0;
    value.data = 0;
    if (bnet_ElementNode_GetString(object, a_key, &value) == 0) {
        bnet_JsonSubString_CopyTo_16_0(&value, a_out);
        return true;
    }
    bnet_impl_detail_FixedString_format_512_0(log, "%s: \"%s\" not found in JSON", name, a_key);
    *error = 0x2000000000005ULL;
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_16_0

// @f4 0x1426d7d10
namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_1000_0 {
struct JsonObject;
struct JsonReaderLog;
struct JsonValue
{
    void* data;
    void* owner;
};
struct JsonReadError
{
    static const uint64_t MissingKey = 0x0002000000000005ULL;
    uint64_t code;
};
struct JsonReader
{
    const char* context;
    JsonObject* object;
    JsonReadError* error;
    JsonReaderLog* log;
};

int bnet_ElementNode_GetString(JsonObject* object, const char* key, JsonValue* value);
void bnet_JsonSubString_CopyTo_1000_0(JsonValue* value, void* destination);
void bnet_impl_detail_FixedString_format_512_0(JsonReaderLog* log, const char* format, ...);

bool bnet_ConversionUtil_ConvertStringT_Convert_1000_0(JsonReader* reader, const char* key, void* destination)
{
    JsonValue value = { 0, 0 };
    if (!bnet_ElementNode_GetString(reader->object, key, &value))
    {
        bnet_JsonSubString_CopyTo_1000_0(&value, destination);
        return true;
    }

    bnet_impl_detail_FixedString_format_512_0(reader->log, "%s: \"%s\" not found in JSON", reader->context, key);
    reader->error->code = JsonReadError::MissingKey;
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertStringT_Convert_1000_0
