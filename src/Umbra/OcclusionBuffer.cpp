// Functions of Umbra/OcclusionBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <math.h>
#include <string.h>
#include <atomic>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>
#include <algorithm>
#include <cmath>
#include "NiPoint3.h"

// @f4 0x1428a7f80
void Umbra_ImpOcclusionBuffer_operator_assign(char* a, char* b);

// Runs Umbra_ImpOcclusionBuffer_operator_assign on the 16-aligned buffers.
char* Umbra_OcclusionBuffer_ctor(char* first, char* second)
{
    char* b;
    if (!second) {
        b = 0;
    } else {
        b = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(second) + 0xF) & ~static_cast<uintptr_t>(0xF));
    }
    char* a = first ? reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(first) + 0xF) & ~static_cast<uintptr_t>(0xF)) : 0;
    Umbra_ImpOcclusionBuffer_operator_assign(a, b);
    return first;
}

// @f4 0x1428a7fc0
namespace ns_Umbra_OcclusionBuffer_ctor_2 {
namespace Umbra
{
class ImpOcclusionBuffer;
void Umbra_ImpOcclusionBuffer_ctor(ImpOcclusionBuffer* imp);

class ImpOcclusionBuffer
{
public:
    ImpOcclusionBuffer()
    {
        Umbra_ImpOcclusionBuffer_ctor(this);
    }
};

class OcclusionBuffer
{
public:
    OcclusionBuffer();

private:
    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428a7fc0 (Umbra::OcclusionBuffer::OcclusionBuffer)
OcclusionBuffer::OcclusionBuffer()
{
    void* mem = this ? (void*)(((uintptr_t)this + 15) & ~(uintptr_t)15) : 0;
    new (mem) ImpOcclusionBuffer;
}
}
}   // namespace ns_Umbra_OcclusionBuffer_ctor_2

// @f4 0x1428a9190
void Umbra_ImpOcclusionBuffer_operator_assign(char* a, char* b);

// Runs Umbra_ImpOcclusionBuffer_operator_assign on the 16-aligned buffers.
char* Umbra_OcclusionBuffer_operator_assign(char* first, char* second)
{
    char* b;
    if (!second) {
        b = 0;
    } else {
        b = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(second) + 0xF) & ~static_cast<uintptr_t>(0xF));
    }
    char* a = first ? reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(first) + 0xF) & ~static_cast<uintptr_t>(0xF)) : 0;
    Umbra_ImpOcclusionBuffer_operator_assign(a, b);
    return first;
}

// @f4 0x1428abff0
namespace ns_Umbra_OcclusionBuffer_combine {
namespace Umbra
{
class ImpOcclusionBuffer;
void Umbra_ImpOcclusionBuffer_combine(ImpOcclusionBuffer* self, const ImpOcclusionBuffer& other);
ImpOcclusionBuffer& Umbra_ImpOcclusionBuffer_operator_assign(ImpOcclusionBuffer* self, const ImpOcclusionBuffer& other);

class ImpOcclusionBuffer
{
public:
    void combine(const ImpOcclusionBuffer& other)
    {
        if (!other.m_valid)
            return;
        if (!m_valid)
            Umbra_ImpOcclusionBuffer_operator_assign(this, other);
        else
            Umbra_ImpOcclusionBuffer_combine(this, other);
    }

private:
    unsigned char m_data[0x598];
    bool m_valid;
};

class OcclusionBuffer
{
public:
    void combine(const OcclusionBuffer& other);

private:
    ImpOcclusionBuffer* getImp() const
    {
        return !this ? 0 : (ImpOcclusionBuffer*)(((uintptr_t)this + 15) & ~(uintptr_t)15);
    }

    unsigned char m_mem[0x5b0];
};

// src: PDB 1.10.155 0x1428abff0 (Umbra::OcclusionBuffer::combine)
void OcclusionBuffer::combine(const OcclusionBuffer& other)
{
    ImpOcclusionBuffer* imp = getImp();
    imp->combine(*other.getImp());
}
}
}   // namespace ns_Umbra_OcclusionBuffer_combine

// @f4 0x1428aefb0
int Umbra_OcclusionBuffer_getWidth(void* self) { return 64; }

// @f4 0x1428b8ba0
// Unknown library entry point (no symbol): runs two steps on a 16-byte aligned context with the SSE
// floating-point exceptions masked, and returns a status bit set.

struct AlignedContext
{
    char padding_0[0x598];
    bool bInitialized;
};

bool Umbra_ImpOcclusionBuffer_isAABBVisible(AlignedContext* apContext, void* apInput, void* apOutput, void* apUserData) throw();
bool Umbra_ImpOcclusionBuffer_isAABBFullyVisible(AlignedContext* apContext, void* apInput, void* apOutput) throw();

unsigned int Umbra_OcclusionBuffer_testAABBVisibility(void* apHandle, void* apInput, void* apOutput, unsigned int auiFlags, void* apUserData)
{
    AlignedContext* pContext = !apHandle ? 0 : (AlignedContext*)(((uintptr_t)apHandle + 15) & ~(uintptr_t)15);
    if (!pContext->bInitialized)
        return ((auiFlags & 1) << 1) | 1;

    unsigned int uiSavedMask = _mm_getcsr() & _MM_MASK_MASK;
    _mm_setcsr(_mm_getcsr() | _MM_MASK_MASK);
    bool bOk = Umbra_ImpOcclusionBuffer_isAABBVisible(pContext, apInput, apOutput, apUserData);
    unsigned int uiResult = bOk ? 1 : 0;
    if (bOk && (auiFlags & 1))
    {
        if (Umbra_ImpOcclusionBuffer_isAABBFullyVisible(pContext, apInput, apOutput))
            uiResult = 3;
    }
    _mm_setcsr((_mm_getcsr() & ~_MM_MASK_MASK) | uiSavedMask);
    return uiResult;
}

// @f4 0x1428b8d90
// Queries a 16-byte aligned middleware context with floating-point exceptions masked: runs the first test and,
// when asked by bit 0 of the flags, the second one. Returns 1 or 3 (both bits for a second hit) when the context
// is not ready, otherwise the bits of the tests that passed.

// src: reasoned (16-byte aligned context, ready flag at +0x598)
struct AlignedQueryContext
{
    char state[0x598];
    bool ready;   // 598
};

bool Umbra_ImpOcclusionBuffer_isAARectVisible(AlignedQueryContext* context, const void* from, const void* to, float radius);
bool Umbra_ImpOcclusionBuffer_isAARectFullyVisible(AlignedQueryContext* context, const void* from, const void* to, float radius);

unsigned int Umbra_OcclusionBuffer_testAARectVisibility(void* memory, const void* from, const void* to, float radius, unsigned int flags)
{
    AlignedQueryContext* context = !memory ? 0 : (AlignedQueryContext*)(((uintptr_t)memory + 15) & ~(uintptr_t)15);
    if (!context->ready)
        return (flags & 1) * 2 | 1;

    unsigned int savedMask = _mm_getcsr() & 0x1f80;
    _mm_setcsr(_mm_getcsr() | 0x1f80);
    unsigned int result = Umbra_ImpOcclusionBuffer_isAARectVisible(context, from, to, radius) ? 1 : 0;
    if (result == 1 && (flags & result))
        result = Umbra_ImpOcclusionBuffer_isAARectFullyVisible(context, from, to, radius) ? 3 : result;
    _mm_setcsr((_mm_getcsr() & ~0x1f80) | savedMask);
    return result;
}
