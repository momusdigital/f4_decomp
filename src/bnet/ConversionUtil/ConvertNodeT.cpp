// Functions of bnet/ConversionUtil/ConvertNodeT in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <ctype.h>
#include <stdint.h>
#include <new>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdlib.h>

// @f4 0x1426c8970
namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Category_bool {
// bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Category_bool: reads one required member of a JSON object through a reader function. When the member is found it is
// handed to the reader and the reader's answer is returned; when it is missing, a "not found" message is reported and
// the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef bool (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int bnet_ElementNode_GetNode(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void bnet_impl_detail_FixedString_format_512_0(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Category_bool(const char* key, ReadFunction read, void* out);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Category_bool(const char* key, ReadFunction read, void* out)
{
    JsonValue* value;
    if (bnet_ElementNode_GetNode(object, key, &value) == 0)
        return read(value, out, error, messages);
    bnet_impl_detail_FixedString_format_512_0(messages, "%s: \"%s\" not found in JSON", name, key);
    *error = 0x2000000000005;
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Category_bool

// @f4 0x1426c8a00
namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Category_bool_2 {
struct JsonValue
{
    int32_t type;
};

struct ReadStatus
{
    uint64_t code;
};

struct JsonReader
{
    const char* path;
    const JsonValue* object;
    ReadStatus* status;
    void* diagnostics;
};

typedef bool (*ReadProperty)(const JsonValue*, void*, ReadStatus*, void*);

int bnet_ElementNode_GetNode(const JsonValue* object, const char* key, const JsonValue** value);
void bnet_impl_detail_FixedString_format_512_0(void* diagnostics, const char* format, ...);

bool bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Category_bool_2(JsonReader* reader, const char* key, ReadProperty read,
                   void* destination, bool optional, bool ignoreNull)
{
    const JsonValue* value;
    if (bnet_ElementNode_GetNode(reader->object, key, &value) == 0)
    {
        if (!ignoreNull || value->type != 6)
            return read(value, destination, reader->status, reader->diagnostics);
    }
    else if (!optional)
    {
        bnet_impl_detail_FixedString_format_512_0(reader->diagnostics, "%s: \"%s\" not found in JSON", reader->path, key);
        reader->status->code = 0x0002000000000005ULL;
    }
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Category_bool_2

// @f4 0x1426c8aa0
// Converts a named entitlement node by handing it to a caller-supplied
// conversion callback; reports a descriptive parse failure when the node
// cannot be found in the owning JSON document.

struct ElementNode;
struct FixedStringBuffer;

extern "C" {
// src: reasoned
int bnet_ElementNode_GetNode(ElementNode* node, const char* name, ElementNode*& out);
void bnet_impl_detail_FixedString_format_512_0(FixedStringBuffer* message, const char* format, const char* readerName, const char* fieldName);
extern const char str_s_s_not_found_in_JSON[];
}

// src: reasoned
struct BNetError
{
    unsigned __int64 code;
};

// src: reasoned
struct ConversionContext
{
    const char* readerName;
    ElementNode* node;
    BNetError* status;
    FixedStringBuffer* message;
};

bool bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Entitlement(ConversionContext* self, const char* fieldName,
                   void (*convert)(void*, void*, BNetError*, FixedStringBuffer*),
                   void* value)
{
    ElementNode* node;

    if (bnet_ElementNode_GetNode(self->node, fieldName, node) == 0)
    {
        convert(node, value, self->status, self->message);
        return self->status->code != 0 ? false : true;
    }

    bnet_impl_detail_FixedString_format_512_0(self->message, str_s_s_not_found_in_JSON, self->readerName, fieldName);
    self->status->code = 0x2000000000005ULL;
    return false;
}

// @f4 0x1426c8b30
namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Entitlement_bool {
// bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Entitlement_bool: reads one named member of a JSON object through a reader function. When the member is found it is
// handed to the reader (a null member is skipped when asked) and the read succeeds unless an error was recorded;
// when it is missing and not optional, a "not found" message is reported and the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef void (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int bnet_ElementNode_GetNode(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void bnet_impl_detail_FixedString_format_512_0(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Entitlement_bool(const char* key, ReadFunction read, void* out, bool optional, bool skipNull);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Entitlement_bool(const char* key, ReadFunction read, void* out, bool optional, bool skipNull)
{
    JsonValue* value;
    if (bnet_ElementNode_GetNode(object, key, &value) == 0)
    {
        if (skipNull && value->type == 6)
            return false;
        read(value, out, error, messages);
        return *error == 0;
    }
    if (!optional)
    {
        bnet_impl_detail_FixedString_format_512_0(messages, "%s: \"%s\" not found in JSON", name, key);
        *error = 0x2000000000005;
    }
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Entitlement_bool

// @f4 0x1426c8be0
namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Franchise_bool {
// bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Franchise_bool: reads one required member of a JSON object through a reader function. When the member is found it is
// handed to the reader and the reader's answer is returned; when it is missing, a "not found" message is reported and
// the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef bool (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int bnet_ElementNode_GetNode(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void bnet_impl_detail_FixedString_format_512_0(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Franchise_bool(const char* key, ReadFunction read, void* out);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Franchise_bool(const char* key, ReadFunction read, void* out)
{
    JsonValue* value;
    if (bnet_ElementNode_GetNode(object, key, &value) == 0)
        return read(value, out, error, messages);
    bnet_impl_detail_FixedString_format_512_0(messages, "%s: \"%s\" not found in JSON", name, key);
    *error = 0x2000000000005;
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Franchise_bool

// @f4 0x1426c8c70
namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Franchise_bool_2 {
// bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Franchise_bool_2: reads one named member of a JSON object through a reader function. When the member is found it is
// handed to the reader (a null member is skipped when asked) and the reader's answer is returned;
// when it is missing and not optional, a "not found" message is reported and the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef bool (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int bnet_ElementNode_GetNode(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void bnet_impl_detail_FixedString_format_512_0(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Franchise_bool_2(const char* key, ReadFunction read, void* out, bool optional, bool skipNull);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Franchise_bool_2(const char* key, ReadFunction read, void* out, bool optional, bool skipNull)
{
    JsonValue* value;
    if (bnet_ElementNode_GetNode(object, key, &value) == 0)
    {
        if (skipNull && value->type == 6)
            return false;
        return read(value, out, error, messages);
    }
    if (!optional)
    {
        bnet_impl_detail_FixedString_format_512_0(messages, "%s: \"%s\" not found in JSON", name, key);
        *error = 0x2000000000005;
    }
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Franchise_bool_2

// @f4 0x1426c8d10
namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Product_bool {
// bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Product_bool: reads one required member of a JSON object through a reader function. When the member is found it is
// handed to the reader and the reader's answer is returned; when it is missing, a "not found" message is reported and
// the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef bool (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int bnet_ElementNode_GetNode(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void bnet_impl_detail_FixedString_format_512_0(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Product_bool(const char* key, ReadFunction read, void* out);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Product_bool(const char* key, ReadFunction read, void* out)
{
    JsonValue* value;
    if (bnet_ElementNode_GetNode(object, key, &value) == 0)
        return read(value, out, error, messages);
    bnet_impl_detail_FixedString_format_512_0(messages, "%s: \"%s\" not found in JSON", name, key);
    *error = 0x2000000000005;
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Product_bool

// @f4 0x1426c8da0
namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Product_bool_2 {
// bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Product_bool_2: reads one named member of a JSON object through a reader function. When the member is found it is
// handed to the reader (a null member is skipped when asked) and the reader's answer is returned;
// when it is missing and not optional, a "not found" message is reported and the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef bool (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int bnet_ElementNode_GetNode(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void bnet_impl_detail_FixedString_format_512_0(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Product_bool_2(const char* key, ReadFunction read, void* out, bool optional, bool skipNull);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Product_bool_2(const char* key, ReadFunction read, void* out, bool optional, bool skipNull)
{
    JsonValue* value;
    if (bnet_ElementNode_GetNode(object, key, &value) == 0)
    {
        if (skipNull && value->type == 6)
            return false;
        return read(value, out, error, messages);
    }
    if (!optional)
    {
        bnet_impl_detail_FixedString_format_512_0(messages, "%s: \"%s\" not found in JSON", name, key);
        *error = 0x2000000000005;
    }
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Product_bool_2

// @f4 0x1426c8e40
namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Publisher_bool {
struct JsonValue;
struct JsonReaderLog;

struct JsonReadError
{
    static const uint64_t MissingKey = 0x0002000000000005ULL;
    uint64_t code;
};

struct JsonReader
{
    const char* context;
    const JsonValue* object;
    JsonReadError* error;
    JsonReaderLog* log;
};

typedef bool (*ReadProperty)(const JsonValue* value, void* destination,
                             JsonReadError* error, JsonReaderLog* log);

int bnet_ElementNode_GetNode(const JsonValue* object, const char* key, const JsonValue** value);
void bnet_impl_detail_FixedString_format_512_0(JsonReaderLog* log, const char* format, ...);

bool bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Publisher_bool(JsonReader* reader, const char* key, ReadProperty read, void* destination)
{
    const JsonValue* value;
    if (bnet_ElementNode_GetNode(reader->object, key, &value) == 0)
    {
        return read(value, destination, reader->error, reader->log);
    }

    bnet_impl_detail_FixedString_format_512_0(reader->log, "%s: \"%s\" not found in JSON", reader->context, key);
    reader->error->code = JsonReadError::MissingKey;
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Publisher_bool

// @f4 0x1426c8ed0
namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Publisher_bool_2 {
// bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Publisher_bool_2: reads one named member of a JSON object through a reader function. When the member is found it is
// handed to the reader (a null member is skipped when asked) and the reader's answer is returned;
// when it is missing and not optional, a "not found" message is reported and the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef bool (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int bnet_ElementNode_GetNode(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void bnet_impl_detail_FixedString_format_512_0(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Publisher_bool_2(const char* key, ReadFunction read, void* out, bool optional, bool skipNull);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Publisher_bool_2(const char* key, ReadFunction read, void* out, bool optional, bool skipNull)
{
    JsonValue* value;
    if (bnet_ElementNode_GetNode(object, key, &value) == 0)
    {
        if (skipNull && value->type == 6)
            return false;
        return read(value, out, error, messages);
    }
    if (!optional)
    {
        bnet_impl_detail_FixedString_format_512_0(messages, "%s: \"%s\" not found in JSON", name, key);
        *error = 0x2000000000005;
    }
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_EntitlementsType_Publisher_bool_2

// @f4 0x1426d0bd0
namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_Catalog_LocalizationData_OptionalT {
// src: reasoned
// Looks up an entry through the owning object's table, passes it to the
// callback along with the caller's value and two of the owner's members, then
// reports whether the owner's entry list ended up empty.

typedef bool (*LookupCallback)(void* entry, void* value, void** entries, void* extra);

int bnet_ElementNode_GetNode(void* table, void* key, void** out);

struct LookupOwner
{
    int pad_00;
    void* table;      // +0x08
    void** entries;   // +0x10
    void* extra;      // +0x18
};

bool bnet_ConversionUtil_ConvertNodeT_operator_call_Catalog_LocalizationData_OptionalT(LookupOwner* owner, void* key, LookupCallback callback, void* value)
{
    void* entry;
    bool empty = false;

    if (bnet_ElementNode_GetNode(owner->table, key, &entry) == 0)
    {
        callback(entry, value, owner->entries, owner->extra);
        empty = *owner->entries == 0;
    }

    return empty;
}
}   // namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_Catalog_LocalizationData_OptionalT

// @f4 0x1426d0c40
namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_VCCS_Catalog_LocalizationData {
// bnet_ConversionUtil_ConvertNodeT_operator_call_VCCS_Catalog_LocalizationData: reads one named member of a JSON object through a reader function. When the member is found it is
// handed to the reader (a null member is skipped when asked) and the read succeeds unless an error was recorded;
// when it is missing and not optional, a "not found" message is reported and the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef void (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int bnet_ElementNode_GetNode(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void bnet_impl_detail_FixedString_format_512_0(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool bnet_ConversionUtil_ConvertNodeT_operator_call_VCCS_Catalog_LocalizationData(const char* key, ReadFunction read, void* out, bool optional, bool skipNull);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::bnet_ConversionUtil_ConvertNodeT_operator_call_VCCS_Catalog_LocalizationData(const char* key, ReadFunction read, void* out, bool optional, bool skipNull)
{
    JsonValue* value;
    if (bnet_ElementNode_GetNode(object, key, &value) == 0)
    {
        if (skipNull && value->type == 6)
            return false;
        read(value, out, error, messages);
        return *error == 0;
    }
    if (!optional)
    {
        bnet_impl_detail_FixedString_format_512_0(messages, "%s: \"%s\" not found in JSON", name, key);
        *error = 0x2000000000005;
    }
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_VCCS_Catalog_LocalizationData

// @f4 0x1426d7b60
namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_Currency_OptionalT {
int32_t bnet_ElementNode_GetNode(void* table, void* key, void** found); // 0 when found

// src: reasoned (a lookup context: the table and two out values)
struct Lookup
{
    bool bnet_ConversionUtil_ConvertNodeT_operator_call_Currency_OptionalT(void* key, void (*visit)(void* found, void* argument, void** a, void* b), void* argument);

    uint64_t unk00;
    void*    table;  // 0x08
    void**   result; // 0x10
    void*    extra;  // 0x18
};

// Finds the key and runs the visitor on it; true when the visitor left the result empty.
bool Lookup::bnet_ConversionUtil_ConvertNodeT_operator_call_Currency_OptionalT(void* key, void (*visit)(void* found, void* argument, void** a, void* b), void* argument)
{
    void* found;
    if (bnet_ElementNode_GetNode(table, key, &found) == 0)
    {
        visit(found, argument, result, extra);
        return *result ? false : true;
    }
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_Currency_OptionalT

// @f4 0x1426d7bd0
namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_Currency_Info {
// bnet_ConversionUtil_ConvertNodeT_operator_call_Currency_Info: reads one named member of a JSON object through a reader function. When the member is found it is
// handed to the reader (a null member is skipped when asked) and the read succeeds unless an error was recorded;
// when it is missing and not optional, a "not found" message is reported and the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef void (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int bnet_ElementNode_GetNode(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void bnet_impl_detail_FixedString_format_512_0(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool bnet_ConversionUtil_ConvertNodeT_operator_call_Currency_Info(const char* key, ReadFunction read, void* out, bool optional, bool skipNull);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::bnet_ConversionUtil_ConvertNodeT_operator_call_Currency_Info(const char* key, ReadFunction read, void* out, bool optional, bool skipNull)
{
    JsonValue* value;
    if (bnet_ElementNode_GetNode(object, key, &value) == 0)
    {
        if (skipNull && value->type == 6)
            return false;
        read(value, out, error, messages);
        return *error == 0;
    }
    if (!optional)
    {
        bnet_impl_detail_FixedString_format_512_0(messages, "%s: \"%s\" not found in JSON", name, key);
        *error = 0x2000000000005;
    }
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_Currency_Info

// @f4 0x1426e1400
namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_Fulfillment_NoNullT {
extern "C" const char str_s_s_not_found_in_JSON[];
extern int bnet_ElementNode_GetNode(void* object, const char* name, int** value);
extern void bnet_impl_detail_FixedString_format_512_0(void* context, const char* format, const char* owner, const char* name);

typedef void (*MemberFn)(int* value, void* arg, void* error, void* context);

bool bnet_ConversionUtil_ConvertNodeT_operator_call_Fulfillment_NoNullT(void** self, const char* name, MemberFn callback, void* arg)
{
    int* value;
    if (bnet_ElementNode_GetNode(self[1], name, &value) == 0) {
        if (*value != 6) {
            callback(value, arg, self[2], self[3]);
            return *(uint64_t*)self[2] ? false : true;
        }
    } else {
        bnet_impl_detail_FixedString_format_512_0(self[3], str_s_s_not_found_in_JSON, (const char*)self[0], name);
        *(uint64_t*)self[2] = 0x2000000000005ULL;
    }
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_Fulfillment_NoNullT

// @f4 0x1426e14a0
namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_Fulfillment_Entitlement {
struct JsonValue
{
    uint32_t type;
};

struct JsonError
{
    uint64_t code;
};

struct ErrorText;

struct JsonFieldReader
{
    const char* objectName;
    const JsonValue* object;
    JsonError* error;
    ErrorText* errorText;
};

typedef void (*ReadJsonValue)(const JsonValue* value, void* destination,
                              JsonError* error, ErrorText* errorText);

int32_t bnet_ElementNode_GetNode(const JsonValue* object, const char* name, const JsonValue** field);
ErrorText* bnet_impl_detail_FixedString_format_512_0(ErrorText* output, const char* format, ...);

bool bnet_ConversionUtil_ConvertNodeT_operator_call_Fulfillment_Entitlement(JsonFieldReader* reader, const char* name, ReadJsonValue read,
                   void* destination, bool optional, bool skipNull)
{
    const JsonValue* value;
    if (bnet_ElementNode_GetNode(reader->object, name, &value) == 0)
    {
        if (!skipNull || value->type != 6)
        {
            read(value, destination, reader->error, reader->errorText);
            return reader->error->code == 0;
        }
    }
    else if (!optional)
    {
        bnet_impl_detail_FixedString_format_512_0(reader->errorText, "%s: \"%s\" not found in JSON", reader->objectName, name);
        reader->error->code = 0x2000000000005ULL;
    }
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_Fulfillment_Entitlement

// @f4 0x1426e1550
namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_Currency_NoNullT {
struct JsonNode {
    int type;
};

struct Status {
    unsigned long long code;
    bool IsClear() const { return code == 0; }
};

struct ParseCtx {
    const char* name;
    void* root;
    Status* status;
    void* log;
};

typedef void (*ReadFn)(JsonNode* node, void* arg, Status* status, void* log);

int bnet_ElementNode_GetNode(void* root, const char* key, JsonNode** out);
void bnet_impl_detail_FixedString_format_512_0(void* log, const char* fmt, const char* name, const char* key);

bool bnet_ConversionUtil_ConvertNodeT_operator_call_Currency_NoNullT(ParseCtx* self, const char* key, ReadFn read, void* arg)
{
    JsonNode* node;
    if (bnet_ElementNode_GetNode(self->root, key, &node) == 0) {
        if (node->type == 6) {
            return false;
        }
        read(node, arg, self->status, self->log);
        return self->status->code ? false : true;
    }
    bnet_impl_detail_FixedString_format_512_0(self->log, "%s: \"%s\" not found in JSON", self->name, key);
    self->status->code = 0x2000000000005ULL;
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertNodeT_operator_call_Currency_NoNullT
