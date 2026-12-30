// Functions of bnet/TwitchAccountInfoResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x14265db80
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator;

namespace _detail
{
// src: The three pointers describe the dynamically allocated string range.
template <class Char>
struct StringAllocation
{
    StringAllocation() : begin(nullptr), end(nullptr), allocationEnd(nullptr) {}
    ~StringAllocation();

    bool hasStorage() const
    {
        return allocationEnd - begin != 0;
    }

    Char* begin;
    Char* end;
    Char* allocationEnd;
};

// src: FixedString Append symbols and the inline storage layout.
template <class Char, size_t Capacity, bool AllowOverflow, bool NullTerminated, class Allocator>
class FixedString
{
public:
    FixedString(const Char* text)
        : allocation(), inlineLength(0)
    {
        inlineBuffer[0] = Char();
        allocation.end = allocation.begin;
        Append(text);
    }

    ~FixedString();

    const Char* c_str() const
    {
        if (AllowOverflow && allocation.hasStorage())
            return allocation.begin;
        return inlineBuffer;
    }

private:
    void Append(const Char* text);

    StringAllocation<Char> allocation;
    size_t inlineLength;
    Char inlineBuffer[Capacity];
};

typedef FixedString<char, 40, true, true, StdAllocator<char> > AccountId;
}
}

void bnet_impl_detail_FixedString_Append_char_40(_impl::_detail::AccountId* string, const char* text);

template <class T>
class UniquePtr
{
public:
    ~UniquePtr()
    {
        if (deleter)
            deleter(pointer);
        pointer = nullptr;
    }

    T* operator->() const { return pointer; }

private:
    T* pointer;
    void (*deleter)(T*);
};

namespace _impl
{
namespace _detail
{
template <>
inline void AccountId::Append(const char* text)
{
    bnet_impl_detail_FixedString_Append_char_40(this, text);
}
}
}

// src: TwitchAccountInfoResult appears in the associated response callback type.
class TwitchAccountInfoResult
{
    typedef _impl::_detail::FixedString<char, 64, true, true, _impl::StdAllocator<char> > AccountName;
    typedef _impl::_detail::FixedString<char, 96, true, true, _impl::StdAllocator<char> > AccountText;

public:
    TwitchAccountInfoResult(UniquePtr<TwitchAccountInfoResult> result);

private:
    _impl::_detail::AccountId accountId;
    AccountName accountName;
    AccountText accountText;
    bool linked;
};

TwitchAccountInfoResult::TwitchAccountInfoResult(UniquePtr<TwitchAccountInfoResult> result)
    : accountId(result->accountId.c_str()),
      accountName(result->accountName.c_str()),
      accountText(result->accountText.c_str()),
      linked(result->linked)
{
}
}

// @f4 0x14265ddd0
namespace ns_bnet_TwitchAccountInfoResult_dtor {
// Deallocation hook the network allocator calls for its dynamic buffers.
extern void (__cdecl *bnet_impl_detail_ToValue_ctor_helper)(void* pBuffer);

struct DynamicBuffer
{
    char* m_pData;
    char* m_pEnd;
    char* m_pCapacityEnd;
};

// Fixed-size string with a heap overflow buffer.
template <int N>
struct FixedString
{
    DynamicBuffer m_dynamicBuffer;
    __int64 m_length;
    char m_buffer[N];

    ~FixedString()
    {
        if (m_dynamicBuffer.m_pData != nullptr) {
            bnet_impl_detail_ToValue_ctor_helper(m_dynamicBuffer.m_pData);
            m_dynamicBuffer.m_pData = nullptr;
            m_dynamicBuffer.m_pEnd = nullptr;
            m_dynamicBuffer.m_pCapacityEnd = nullptr;
        }
    }
};

struct TwitchAccountInfoResult // src: PDB 1.10.155
{
    FixedString<40> m_userId;
    FixedString<64> m_userName;
    FixedString<96> m_userEmail;
    bool m_dataValid;
};

// bnet::TwitchAccountInfoResult::~TwitchAccountInfoResult  // src: PDB 1.10.155
void bnet_TwitchAccountInfoResult_dtor(TwitchAccountInfoResult* self)
{
    self->m_userEmail.~FixedString<96>();
    self->m_userName.~FixedString<64>();
    self->m_userId.~FixedString<40>();
}
}   // namespace ns_bnet_TwitchAccountInfoResult_dtor

// @f4 0x14265e3f0
uint32_t bnet_TwitchAccountInfoResult_GetTwitchDataIsValid(const void* self)
{
    return *(static_cast<const unsigned char*>(self) + 0x128);
}

// @f4 0x14265e400
namespace ns_bnet_TwitchAccountInfoResult_GetTwitchUserEmail {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0xa8];
    Item* first;
    char unknown0b0[0x8];
    Item* other;
    char unknown0c0[0x8];
    Item storage;

    Item* bnet_TwitchAccountInfoResult_GetTwitchUserEmail();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::bnet_TwitchAccountInfoResult_GetTwitchUserEmail()
{
    return other != first ? first : &storage;
}
}   // namespace ns_bnet_TwitchAccountInfoResult_GetTwitchUserEmail

// @f4 0x14265e420
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_TwitchAccountInfoResult_GetTwitchUserId(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}

// @f4 0x14265e430
namespace ns_bnet_TwitchAccountInfoResult_GetTwitchUserName {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x48];
    Item* first;
    char unknown050[0x8];
    Item* other;
    char unknown060[0x8];
    Item storage;

    Item* bnet_TwitchAccountInfoResult_GetTwitchUserName();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::bnet_TwitchAccountInfoResult_GetTwitchUserName()
{
    return other != first ? first : &storage;
}
}   // namespace ns_bnet_TwitchAccountInfoResult_GetTwitchUserName
