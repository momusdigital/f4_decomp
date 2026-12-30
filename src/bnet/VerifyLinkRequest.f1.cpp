// Functions of bnet/VerifyLinkRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14265d4e0
extern const char str_empty[];
extern const char str_account_authentications[]; // "account.authentications."
extern const char str_service_account_id[]; // ".service_account_id"
extern const char str_ps4[]; // "ps4"
extern const char str_xb1[]; // "xb1"
extern const char str_steam[]; // "steam"
extern const char str_google[]; // "google"
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);

namespace bnet
{
class HttpResponse
{
public:
    uint32_t transportStatus;
    uint32_t status;

    uint32_t GetCode();
    bool HasError();
    void* GetData();
};

struct BaseCallback
{
    char reserved[0x10];
    bool hasLinkResult;
    bool isLinked;
    void* error;

    void SetLinkResult(bool linked)
    {
        hasLinkResult = true;
        isLinked = linked;
    }
};

template <class T>
class UniquePtr
{
public:
    UniquePtr(UniquePtr&& other) : object(other.object), deleter(other.deleter)
    {
        other.object = 0;
        other.deleter = 0;
    }

    ~UniquePtr();

    T* object;
    void (*deleter)(T*);
};

namespace _impl
{
template <class C> class StdAllocator;

namespace _detail
{
template <class C>
struct StringBuffer
{
    C* begin;
    C* end;
    C* capacityEnd;

    StringBuffer() : begin(0), capacityEnd(0) {}
    ~StringBuffer()
    {
        if (begin)
            bnet_impl_detail_ToValue_ctor_helper(begin);
    }
};

template <class C, size_t Capacity, bool Grow, bool Terminated, class Allocator>
class FixedString
{
public:
    explicit FixedString(const C* text)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_heap.end = 0; // Q14: Finish initializing the heap range after the inline string.
        append(text);
    }

    __declspec(nothrow) ~FixedString() {} // Q14: The heap buffer cleanup is nonthrowing.

    void append(const C* text)
    {
        size_t len = bnet_impl_StringUtil_CodePointLength_char(text);
        Append(text, len);
    }

    const C* c_str() const
    {
        return m_heap.capacityEnd - m_heap.begin ? m_heap.begin : m_buffer;
    }

private:
    void Append(const C* text, size_t length);

    StringBuffer<C> m_heap;
    size_t m_length;
    C m_buffer[Capacity];
};
}
}

class VerifyLinkRequest
{
public:
    virtual void RequestSlot0();
    virtual void RequestSlot1();
    virtual void RequestSlot2();
    virtual UniquePtr<BaseCallback> ApplyResponse(HttpResponse&& response);
    virtual UniquePtr<BaseCallback> Fail(void* error);

private:
    char requestStorage[0x22640];
    UniquePtr<BaseCallback> m_callback;
    char linkStorage[0x10];
    int m_provider;
};

struct JsonString
{
    const char* data;
    size_t length;

    bool read(void* json, const char* key);
};
}

void bnet_HttpRequest_SetResponseInfo_bool(bnet::VerifyLinkRequest* request, bnet::HttpResponse* response);
void* bnet_StatusCodeToUslError(uint32_t status, uint32_t error);
int bnet_ElementNode_GetString(void* json, const char* key, bnet::JsonString* result);

namespace bnet
{
inline bool JsonString::read(void* json, const char* key)
{
    return bnet_ElementNode_GetString(json, key, this) == 0;
}

// src: PDB 1.10.155 0x14265d4e0
UniquePtr<BaseCallback> VerifyLinkRequest::ApplyResponse(HttpResponse&& response)
{
    bnet_HttpRequest_SetResponseInfo_bool(this, &response);
    const uint32_t status = response.status;
    void* error = bnet_StatusCodeToUslError(status, response.GetCode());
    if (response.HasError())
    {
        m_callback.object->SetLinkResult(false);
        return Fail(error);
    }

    _impl::_detail::FixedString<char, 64, true, true, _impl::StdAllocator<char> > key(str_account_authentications);
    const char* provider;
    switch (m_provider)
    {
    case 0: provider = str_xb1; break;
    case 1: provider = str_ps4; break;
    case 2: provider = str_steam; break;
    case 3: provider = str_google; break;
    default: provider = str_empty; break;
    }
    key.append(provider);
    key.append(str_service_account_id);

    JsonString accountId = { 0, 0 };
    const char* path = key.c_str();
    const bool found = bnet_ElementNode_GetString(response.GetData(), path, &accountId) == 0;
    if (found && accountId.length > 0)
    {
        m_callback.object->SetLinkResult(true);
    }
    else
    {
        m_callback.object->SetLinkResult(false);
    }
    m_callback.object->error = error;
    return static_cast<UniquePtr<BaseCallback>&&>(m_callback);
}
}
