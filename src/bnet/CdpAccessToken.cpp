// Functions of bnet/CdpAccessToken in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <cstdint>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <memory>
#include "shared/SmallBufferArray.h"

// @f4 0x1425df530
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_CdpAccessToken_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}

// @f4 0x1426beb60
struct BnetHeapCharVector
{
    char* pFirst;
    char* pLast;
    char* pEnd;

    BnetHeapCharVector()
        : pFirst(0), pLast(0), pEnd(0)
    {
    }

    ~BnetHeapCharVector();

    void Clear()
    {
        pLast = pFirst;
    }

    size_t Capacity() const
    {
        return static_cast<size_t>(pEnd - pFirst);
    }
};

class BnetFixedString
{
public:
    BnetHeapCharVector m_heap;
    size_t m_length;
    char m_inlineBuf[8];

    const char* CStr() const
    {
        return m_heap.Capacity() != 0 ? m_heap.pFirst : m_inlineBuf;
    }

    size_t Length() const
    {
        return m_length;
    }

    void bnet_impl_detail_FixedString_Append_1800_uint64(const char* apStr, size_t auiLen);

    BnetFixedString(const BnetFixedString& arOther)
        : m_heap(), m_length(0)
    {
        m_inlineBuf[0] = 0;
        m_heap.Clear();
        bnet_impl_detail_FixedString_Append_1800_uint64(arOther.CStr(), arOther.Length());
    }
};

// src: reasoned name (wrapper copy ctor around bnet::_impl::FixedString member)
class BnetStringHolder
{
public:
    BnetFixedString m_value;

    BnetStringHolder(const BnetStringHolder& arOther);
};

BnetStringHolder::BnetStringHolder(const BnetStringHolder& arOther)
    : m_value(arOther.m_value)
{
}

// @f4 0x1426bf320
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_1800_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_CdpAccessToken_operator_assign(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_1800_uint64(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}

// @f4 0x1426dc370
void bnet_impl_detail_FixedString_ctor_char_1800(void* apThis);

void* bnet_CdpAccessToken_ctor_FixedString(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_char_1800(apThis);
	return apThis;
}

// @f4 0x1426dc390
void bnet_impl_detail_FixedString_ctor_char_1800(void* apThis);

void* bnet_CdpAccessToken_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_char_1800(apThis);
	return apThis;
}
