// Functions of bnet/SessionAuthResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <vector>
#include <stdint.h>
#include <cstdint>
#include <atomic>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1425fe900
class StringBuffer
{
public:
    StringBuffer(const StringBuffer& other);
    ~StringBuffer();

private:
    char storage[0x800];
};

namespace bnet
{
namespace bnet_SessionExternalAccountInfo_ctor
{
class SessionExternalAccountInfo
{
public:
    SessionExternalAccountInfo(const SessionExternalAccountInfo& other);
    ~SessionExternalAccountInfo();

private:
    char storage[0x130];
};
}

using bnet_SessionExternalAccountInfo_ctor::SessionExternalAccountInfo;

namespace _impl
{
template <class Char>
class StdAllocator : public std::allocator<Char>
{
public:
    template <class Other>
    struct rebind { typedef StdAllocator<Other> other; };

    Char* allocate(size_t count);
    void deallocate(Char* data, size_t count);
};

namespace _detail
{
template <class Char, int Capacity, bool Fixed, bool Grow, class Allocator>
class FixedString
{
public:
    FixedString(const FixedString& other) : length(0)
    {
        buffer[0] = '\0';
        overflow.clear();
        Copy(other);
    }

private:
    const char* Data() const
    {
        return overflow.capacity() ? overflow.data() : buffer;
    }

    void Copy(const FixedString& other)
    {
        bnet_impl_detail_FixedString_Append_40_uint64(other.Data(), other.length);
    }

    void bnet_impl_detail_FixedString_Append_40_uint64(const char* data, uint64_t size);
    void Append(const char* data, uint64_t size);

    std::vector<Char, Allocator> overflow;
    uint64_t length;
    Char buffer[Capacity];
};

template <>
inline void FixedString<char, 64, true, true, StdAllocator<char> >::Copy(
    const FixedString& other)
{
    const uint64_t size = other.length;
    Append(other.Data(), size);
}

typedef FixedString<char, 40, true, true, StdAllocator<char> > SmallString;
typedef FixedString<char, 64, true, true, StdAllocator<char> > AccountString;
}
}

struct OptionalAccountValue
{
    unsigned int value;
    bool present;

    OptionalAccountValue(const OptionalAccountValue& other) : present(other.present)
    {
        if (other.present)
            value = other.value;
    }
    ~OptionalAccountValue();
};

class SessionAuthResult
{
public:
    SessionAuthResult(const SessionAuthResult& other);

private:
    StringBuffer response;
    SessionExternalAccountInfo externalAccount;
    OptionalAccountValue accountValue;
    _impl::_detail::SmallString accountName;
    _impl::_detail::SmallString accountRegion;
    _impl::_detail::AccountString accountToken;
};

// src: reasoned from the session account record and string copies
SessionAuthResult::SessionAuthResult(const SessionAuthResult& other)
    : response(other.response), externalAccount(other.externalAccount),
      accountValue(other.accountValue), accountName(other.accountName),
      accountRegion(other.accountRegion), accountToken(other.accountToken)
{
}
}

// @f4 0x1425fea60
namespace ns_bnet_SessionAuthResult_ctor_2 {
// bnet::SessionAuthResult  // src: PDB 1.10.155
struct SessionAuthResult
{
    volatile __int64 m_status;
    volatile __int64 m_statusEnd;
    volatile __int64 m_code;
    volatile __int64 m_codeEnd;
    volatile char m_hasError;
    volatile char m_gap0[0x7f0 - 0x21];

    volatile __int64 m_account0;
    volatile __int64 m_account1;
    volatile __int64 m_account2;
    volatile __int64 m_account3;
    volatile __int64 m_account4;
    volatile __int64 m_account5;
    volatile char m_accountValid;
    volatile char m_gap1[0x860 - 0x821];

    volatile __int64 m_persona0;
    volatile __int64 m_persona1;
    volatile __int64 m_persona2;
    volatile __int64 m_persona3;
    volatile char m_personaValid;
    volatile char m_gap2[0x8a0 - 0x881];

    volatile __int64 m_session0;
    volatile __int64 m_session1;
    volatile __int64 m_session2;
    volatile __int64 m_session3;
    volatile char m_sessionValid;
    volatile char m_gap3[0x8e8 - 0x8c1];

    volatile __int64 m_token0;
    volatile __int64 m_token1;
    volatile __int64 m_token2;
    volatile __int64 m_token3;
    volatile char m_tokenValid;
    volatile char m_gap4[0x934 - 0x909];

    volatile char m_resumeValid;
    volatile char m_gap5[3];
    volatile __int64 m_resume0;
    volatile __int64 m_resume1;
    volatile __int64 m_resume2;
    volatile __int64 m_resume3;
    volatile char m_resumeEnd;
    volatile char m_gap6[0x980 - 0x959];

    volatile __int64 m_result0;
    volatile __int64 m_result1;
    volatile __int64 m_result2;
    volatile __int64 m_result3;
    volatile char m_resultValid;
    volatile char m_gap7[0x9c8 - 0x9a1];

    volatile __int64 m_detail0;
    volatile __int64 m_detail1;
    volatile __int64 m_detail2;
    volatile __int64 m_detail3;
    volatile char m_detailValid;

    SessionAuthResult* bnet_SessionAuthResult_ctor_2();
};

SessionAuthResult* SessionAuthResult::bnet_SessionAuthResult_ctor_2()
{
    m_status = 0;
    m_statusEnd = 0;
    m_code = 0;
    m_codeEnd = 0;
    m_hasError = 0;
    m_statusEnd = m_status;

    m_account0 = 0;
    m_account1 = 0;
    m_account2 = 0;
    m_account3 = 0;
    m_account4 = 0;
    m_account5 = 0;
    m_accountValid = 0;
    m_account3 = m_account2;

    m_persona0 = 0;
    m_persona1 = 0;
    m_persona2 = 0;
    m_persona3 = 0;
    m_personaValid = 0;
    m_persona1 = m_persona0;

    m_session0 = 0;
    m_session1 = 0;
    m_session2 = 0;
    m_session3 = 0;
    m_sessionValid = 0;
    m_session1 = m_session0;

    m_token0 = 0;
    m_token1 = 0;
    m_token2 = 0;
    m_token3 = 0;
    m_tokenValid = 0;
    m_token1 = m_token0;

    m_resumeValid = 0;
    m_resume0 = 0;
    m_resume1 = 0;
    m_resume2 = 0;
    m_resume3 = 0;
    m_resumeEnd = 0;
    m_resume1 = m_resume0;

    m_result0 = 0;
    m_result1 = 0;
    m_result2 = 0;
    m_result3 = 0;
    m_resultValid = 0;
    m_result1 = m_result0;

    m_detail0 = 0;
    m_detail1 = 0;
    m_detail2 = 0;
    m_detail3 = 0;
    m_detailValid = 0;
    m_detail1 = m_detail0;

    return this;
}
}   // namespace ns_bnet_SessionAuthResult_ctor_2

// @f4 0x1425ff040
struct Block {
    void* data;
    void* end;
    void* capacity;
};

struct Holder {
    Block blockA;           // 0x00
    uint8_t unk18[0x7e8];
    uint8_t unk800[0x134];
    uint8_t flag;                     // 0x934
    Block blockB;           // 0x938
    uint8_t unk950[0x30];
    Block blockC;           // 0x980
    uint8_t unk998[0x30];
    Block blockD;           // 0x9c8
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
void bnet_SessionExternalAccountInfo_dtor(void* part);

static inline void Release(Block* block)
{
    if (block->data != 0) {
        bnet_impl_detail_ToValue_ctor_helper(block->data);
        block->data = 0;
        block->end = 0;
        block->capacity = 0;
    }
}

void bnet_SessionAuthResult_dtor(Holder* holder)
{
    Release(&holder->blockD);
    Release(&holder->blockC);
    Release(&holder->blockB);
    if (holder->flag != 0)
        holder->flag = 0;
    bnet_SessionExternalAccountInfo_dtor(holder->unk800);
    Release(&holder->blockA);
}

// @f4 0x1425ff4c0
namespace ns_bnet_SessionAuthResult_operator_assign {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x7cf];
    void* m7f0;
    void* m7f8;
    unsigned char m800;
    uint8_t pad801[0x12f];
    int m930;
    unsigned char m934;
    uint8_t pad935[0x3];
    unsigned char m938;
    uint8_t pad939[0x47];
    unsigned char m980;
    uint8_t pad981[0x47];
    unsigned char m9c8;
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x7cf];
    void* m7f0;
    void* m7f8;
    unsigned char m800;
    uint8_t pad801[0x12f];
    int m930;
    unsigned char m934;
    uint8_t pad935[0x3];
    void* m938;
    uint8_t pad940[0x8];
    void* m948;
    void* m950;
    unsigned char m958;
    uint8_t pad959[0x27];
    void* m980;
    uint8_t pad988[0x8];
    void* m990;
    void* m998;
    unsigned char m9a0;
    uint8_t pad9a1[0x27];
    void* m9c8;
    uint8_t pad9d0[0x8];
    void* m9d8;
    void* volatile m9e0;
    unsigned char m9e8;
};

struct Object3
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
};

struct Object4
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
};

struct Object5
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
};

extern "C" void* bnet_impl_detail_FixedString_Append_64_uint64(Object5*, void*, void*);
extern "C" void* bnet_impl_detail_FixedString_Append_40_uint64(void*, void*, void*);
extern "C" void* bnet_SessionExternalAccountInfo_operator_assign(void*, void*);
extern "C" void* bnet_impl_detail_FixedString_Append_2000_uint64(Object*, void*, void*);

void* bnet_SessionAuthResult_operator_assign(Object* apArg1, Object2* apArg2)
{
    void* value;
    void* result;
    void* result2;
    int value4;
    Object3* sub;
    void* value6;
    void* result3;
    Object4* sub2;
    void* value9;
    void* result4;
    Object5* sub3;
    void* value12;
    void* value13;
    void* result5;

    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m8 = (&apArg1->m0)[0];
    value = (&apArg2->m0)[0];
    if (apArg2->m10 == apArg2->m0)
    {
        value = &apArg2->m20;
    }
    result = bnet_impl_detail_FixedString_Append_2000_uint64(apArg1, value, apArg2->m18);
    apArg1->m7f0 = apArg2->m7f0;
    apArg1->m7f8 = apArg2->m7f8;
    result2 = bnet_SessionExternalAccountInfo_operator_assign(&apArg1->m800, &apArg2->m800);
    if (apArg1->m934 != 0)
    {
        if (apArg2->m934 != 0)
        {
            apArg1->m930 = apArg2->m930;
            goto L_b0;
        }
        apArg1->m934 = 0;
    }
    else
    {
        if (apArg2->m934 != 0)
        {
            (&apArg1->m930)[0] = apArg2->m930;
            value4 = apArg2->m930;
            apArg1->m934 = 1;
        }
    }
L_b0:
    sub = (Object3*)&apArg1->m938;
    sub->m18 = 0;
    sub->m20 = 0;
    sub->m8 = (&sub->m0)[0];
    value6 = apArg2->m938;
    if (apArg2->m948 == apArg2->m938)
    {
        value6 = &apArg2->m958;
    }
    result3 = bnet_impl_detail_FixedString_Append_40_uint64(sub, value6, apArg2->m950);
    sub2 = (Object4*)&apArg1->m980;
    sub2->m18 = 0;
    sub2->m20 = 0;
    sub2->m8 = (&sub2->m0)[0];
    value9 = apArg2->m980;
    if (apArg2->m990 == apArg2->m980)
    {
        value9 = &apArg2->m9a0;
    }
    result4 = bnet_impl_detail_FixedString_Append_40_uint64(sub2, value9, apArg2->m998);
    sub3 = (Object5*)&apArg1->m9c8;
    sub3->m18 = 0;
    sub3->m20 = 0;
    (&sub3->m8)[0] = (&sub3->m0)[0];
    value12 = apArg2->m9c8;
    value13 = apArg2->m9e0;
    if (apArg2->m9d8 == value12)
    {
        value12 = &apArg2->m9e8;
    }
    result5 = bnet_impl_detail_FixedString_Append_64_uint64(sub3, value12, value13);
    return apArg1;
}
}   // namespace ns_bnet_SessionAuthResult_operator_assign

// @f4 0x1426bff30
namespace ns_bnet_SessionAuthResult_GetBuid {
struct BufferView {
    BufferView(char* apStart, char* apEnd) : pStart(apStart), pEnd(apEnd) {}
    char* pStart;
    char* pEnd;
};

class Buffer {
public:
    BufferView bnet_SessionAuthResult_GetBuid() const;

    char unknown[0x938];
    char* pHeapData;
    char unknown940[8];
    char* pHeapEnd;
    char* pCursor;
    char inlineData[8];
};

BufferView Buffer::bnet_SessionAuthResult_GetBuid() const
{
    char* pStart = pHeapData;
    char* pEnd = pCursor;
    if (pHeapEnd - pStart == 0)
        pStart = (char*)inlineData;
    return BufferView(pStart, pEnd);
}
}   // namespace ns_bnet_SessionAuthResult_GetBuid

// @f4 0x1426bffa0
namespace ns_bnet_SessionAuthResult_GetMasterAccountId {
struct BufferView {
    BufferView(char* apStart, char* apEnd) : pStart(apStart), pEnd(apEnd) {}
    char* pStart;
    char* pEnd;
};

class Buffer {
public:
    BufferView bnet_SessionAuthResult_GetMasterAccountId() const;

    char unknown[0x980];
    char* pHeapData;
    char unknown940[8];
    char* pHeapEnd;
    char* pCursor;
    char inlineData[8];
};

BufferView Buffer::bnet_SessionAuthResult_GetMasterAccountId() const
{
    char* pStart = pHeapData;
    char* pEnd = pCursor;
    if (pHeapEnd - pStart == 0)
        pStart = (char*)inlineData;
    return BufferView(pStart, pEnd);
}
}   // namespace ns_bnet_SessionAuthResult_GetMasterAccountId

// @f4 0x1426c0050
// src: PDB 1.10.155 0x1426c0050
struct Src { char pad[0x930]; uint32_t value; uint8_t has; };

struct Opt { volatile uint32_t value; uint8_t has; };
Opt* bnet_NetworkLoop_GetThreadId(Src* src, Opt* out) {
    Opt tmp[2]; tmp[0].value = 0;
    out->has = src->has;
    if (src->has) out->value = src->value;
    return out;
}
