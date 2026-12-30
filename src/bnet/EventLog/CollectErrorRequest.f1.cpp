// Functions of bnet/EventLog/CollectErrorRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>

// @f4 0x14260b1f0
extern const char str_error[];          // "error"
extern const char str_product_id[];          // "product_id"
extern const char str_application_json[];          // "application/json"
extern const unsigned char str_empty[]; // request options handed to the HTTP request base // CollectErrorRequest vftable
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);        // deallocator

void bnet_BaseHttpRequest_AddBNETKey(void* request);
void bnet_BaseHttpRequest_AddContentType(void* request, const char* contentType);
void bnet_impl_JsonBuilder_ObjectEnd(void* writer);
void bnet_impl_JsonBuilder_ObjectBegin(void* writer);
void bnet_impl_JsonBuilder_AddKeyValue_unsigned_int64(void* writer, const char* key, unsigned __int64 value);
void bnet_impl_JsonBuilder_AddKeyValue_char(void* writer, const char* key, const char* value);
unsigned __int64 bnet_impl_StringUtil_CodePointLength_char(const char* text);
void bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* body, const char* text, unsigned __int64 length);

namespace bnet_std
{
struct void_t;
}

namespace bnet
{
struct GlobalInfo;
struct HttpResponseInfo;

template <class Result, class Response>
class Callback;

namespace _impl
{
// src: reasoned from the heap pointers and the inline text the string code touches
template <class Char>
struct StringStorage
{
    Char* begin;
    Char* end;
    Char* capacityEnd;
};

// Empty storage: the string owns no heap text and its inline text holds the terminator.
template <class Char>
void RestartStorage(StringStorage<Char>& storage);

template <class Char>
struct StringStart
{
    StringStorage<Char> storage;
    unsigned __int64 length;
};

template <class Char, unsigned int Capacity>
struct FixedStringBase
{
    StringStart<Char> start;
    Char text[Capacity];

    const Char* c_str() const
    {
        return start.storage.capacityEnd == start.storage.begin ? text : start.storage.begin;
    }
};

template <class Char, unsigned int Capacity>
struct FixedString : FixedStringBase<Char, Capacity>
{
    FixedString()
    {
        this->start.storage.begin = 0;
        this->start.storage.end = 0;
        this->start.storage.capacityEnd = 0;
        this->start.length = 0;
        this->text[0] = 0;
        RestartStorage(this->start.storage);
    }

    // Stores another string into this one with its terminator.
    void Set(const FixedStringBase<char, 4016>& text)
    {
        const char* characters = text.c_str();
        bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(this, characters, bnet_impl_StringUtil_CodePointLength_char(characters) + 1);
    }

    ~FixedString()
    {
        Char* heap = this->start.storage.begin;
        if (heap)
            bnet_impl_detail_ToValue_ctor_helper(heap);
    }
};

// A string that leaves its storage empty when it is destroyed.
template <class Char, unsigned int Capacity>
struct ClearedString : FixedStringBase<Char, Capacity>
{
    ~ClearedString()
    {
        Char* heap = this->start.storage.begin;
        if (heap)
        {
            bnet_impl_detail_ToValue_ctor_helper(heap);
            this->start.storage.begin = 0;
            this->start.storage.end = 0;
            this->start.storage.capacityEnd = 0;
        }
    }
};

// The request body is built as one JSON document.
class JsonBuilder
{
public:
    FixedStringBase<char, 4096> document;

private:
    char state[0x70];
};

FixedString<char, 1504> bnet_EventLog_GenerateSignature(const char* json, const char* platform);
ClearedString<char, 4016> bnet_EventLog_CollectErrorRequest_BuildUrl(const char* signature);
}

namespace EventLog
{
// src: PDB 1.10.155
class HttpRequest
{
public:
    HttpRequest(unsigned int service, void* context, const void* options, unsigned int version,
                void* callback, bool deferred);
    virtual ~HttpRequest();

    char requestState[0x215d0];
    _impl::JsonBuilder writer;
};

class CollectErrorRequest : public HttpRequest
{
public:
    CollectErrorRequest(GlobalInfo& globalInfo, unsigned __int64 productId, char* platform,
                        char* error, Callback<bnet_std::void_t, HttpResponseInfo>& callback);
    virtual ~CollectErrorRequest();


    _impl::FixedString<wchar_t, 2000> requestBody;
};

CollectErrorRequest::CollectErrorRequest(GlobalInfo& globalInfo, unsigned __int64 productId,
                                         char* platform, char* error,
                                         Callback<bnet_std::void_t, HttpResponseInfo>& callback)
    : HttpRequest(14, &globalInfo, str_empty, 1, &callback, false)
{


    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddContentType(this, str_application_json);

    bnet_impl_JsonBuilder_ObjectBegin(&writer);
    if (productId)
        bnet_impl_JsonBuilder_AddKeyValue_unsigned_int64(&writer, str_product_id, productId);
    bnet_impl_JsonBuilder_AddKeyValue_char(&writer, str_error, error);
    bnet_impl_JsonBuilder_ObjectEnd(&writer);

    requestBody.Set(_impl::bnet_EventLog_CollectErrorRequest_BuildUrl(
        _impl::bnet_EventLog_GenerateSignature(writer.document.c_str(), platform).c_str()));
}

}
}

namespace bnet
{
namespace _impl
{
template <class Char>
void RestartStorage(StringStorage<Char>& storage)
{
    storage.end = storage.begin;
}
}
}
