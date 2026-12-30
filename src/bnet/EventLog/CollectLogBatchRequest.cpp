// Functions of bnet/EventLog/CollectLogBatchRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>

// @f4 0x14260b3b0
extern "C" void* bnet_EventLog_CollectLogBatchRequest_vftable[];
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct String
{
    char* begin;
    char* unk08;
    char* end;
    uint64_t unk18;
    char sso[0x10];

    const char* c_str() const
    {
        return (end == begin) ? sso : begin;
    }
};

struct JsonWriter;
struct RequestBase;
struct EncodedString;

extern "C" void bnet_EventLog_CollectLogRequest_ctor(RequestBase* request, void* context, void* arg7, void* arg4);
extern "C" void bnet_BaseHttpRequest_AddBNETKey(RequestBase* request);
extern "C" void bnet_BaseHttpRequest_AddContentType(RequestBase* request, const char* contentType);
extern "C" void bnet_impl_JsonBuilder_ObjectBegin(JsonWriter* writer);
extern "C" void bnet_impl_JsonBuilder_AddKeyValue_unsigned_int64(JsonWriter* writer, const char* key, const char* value);
extern "C" void* bnet_EventLogType_EnvironmentEnumToString(uint32_t environment);
extern "C" void bnet_impl_JsonBuilder_AddKeyValue_char(JsonWriter* writer, const char* key, void* value);
extern "C" void bnet_impl_JsonBuilder_ArrayBegin_char(JsonWriter* writer, const char* key);
extern "C" void bnet_impl_JsonBuilder_PushObjectBegin(JsonWriter* writer);
extern "C" void bnet_impl_JsonBuilder_ObjectBegin_char(JsonWriter* writer, const char* key);
extern "C" void bnet_EventLog_AddGenericHeader(void* context, JsonWriter* writer, void* value, const char* productId, void* extra);
extern "C" void bnet_impl_JsonBuilder_AddKeyObject(JsonWriter* writer, const char* key, void* value);
extern "C" void bnet_impl_JsonBuilder_ObjectEnd(JsonWriter* writer);
extern "C" void bnet_impl_JsonBuilder_ArrayEnd(JsonWriter* writer);
EncodedString bnet_EventLog_GenerateSignature(const char* text, void* arg4);
void bnet_EventLog_CollectLogRequest_SetEndpoint(RequestBase* request, const char* text);

struct JsonWriter
{
    String text;

    void BeginObject() { bnet_impl_JsonBuilder_ObjectBegin(this); }
    void BeginObjectValue() { bnet_impl_JsonBuilder_PushObjectBegin(this); }
    void EndArray() { bnet_impl_JsonBuilder_ArrayEnd(this); }
    void EndObject() { bnet_impl_JsonBuilder_ObjectEnd(this); }
    void AddString(const char* key, const char* value) { bnet_impl_JsonBuilder_AddKeyValue_unsigned_int64(this, key, value); }
    void AddValue(const char* key, void* value) { bnet_impl_JsonBuilder_AddKeyValue_char(this, key, value); }
    void BeginArray(const char* key) { bnet_impl_JsonBuilder_ArrayBegin_char(this, key); }
    void BeginNamedObject(const char* key) { bnet_impl_JsonBuilder_ObjectBegin_char(this, key); }
    void AddPayload(const char* key, void* value) { bnet_impl_JsonBuilder_AddKeyObject(this, key, value); }
};

struct Message
{
    void* unk00;
    void* unk08;
    void* unk10;
};

struct MessageArray
{
    Message* data;
    size_t count;
};

struct EncodedString
{
    char* begin;
    char* unk08;
    char* end;
    uint64_t unk18;
    char sso[0x5e0];

    ~EncodedString()
    {
        if (begin)
            bnet_impl_detail_ToValue_ctor_helper(begin);
    }

    const char* c_str() const
    {
        return (end == begin) ? sso : begin;
    }
};

struct RequestBase
{
    void* vtable;
    uint8_t unk08[0x215d0];
    JsonWriter writer;

    RequestBase(void* context, void* arg7, void* arg4)
    {
        bnet_EventLog_CollectLogRequest_ctor(this, context, arg7, arg4);
    }

    ~RequestBase();

    void Prepare() { bnet_BaseHttpRequest_AddBNETKey(this); }
    void SetContentType(const char* contentType) { bnet_BaseHttpRequest_AddContentType(this, contentType); }
    void AssignLogData(const char* text) { bnet_EventLog_CollectLogRequest_SetEndpoint(this, text); }
};

// src: reasoned (bnet EventLog CollectLogRequest constructor)
struct Request : public RequestBase
{
    Request(void* context, const char* productId, void* arg4,
        uint32_t environment, MessageArray* messages, void* arg7);
};

Request::Request(void* context, const char* productId, void* arg4,
    uint32_t environment, MessageArray* messages, void* arg7)
    : RequestBase(context, arg7, arg4)
{
    vtable = bnet_EventLog_CollectLogBatchRequest_vftable;
    Prepare();
    SetContentType("application/json");

    writer.BeginObject();
    if (productId)
        writer.AddString("product_id", productId);
    writer.AddValue("environment", bnet_EventLogType_EnvironmentEnumToString(environment));
    writer.BeginArray("messages");

    Message* item = messages->data;
    Message* end = item + messages->count;
    for (; item != end; ++item)
    {
        writer.BeginObjectValue();
        writer.BeginNamedObject("logdata");
        bnet_EventLog_AddGenericHeader(context, &writer, item->unk00, productId, item->unk08);
        writer.AddPayload("payload", item->unk10);
        writer.EndObject();
        writer.EndObject();
    }
    writer.EndArray();
    writer.EndObject();

    AssignLogData(bnet_EventLog_GenerateSignature(writer.text.c_str(), arg4).c_str());
}
