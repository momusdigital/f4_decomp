// Functions of Umbra/StackAlloc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x142902af0
// Umbra_StackAlloc_ctor: a sub-arena that takes all of the parent arena's free space (unnamed in every source).

struct LinearArena
{
    char* Allocate(size_t size)
    {
        char* p = cur;
        if (p + ((size + 15) & ~(size_t)15) > end)
            return 0;
        cur = p + ((size + 15) & ~(size_t)15);
        return p;
    }

    void* unk00;    // 00
    void* unk08;    // 08
    char* end;      // 10
    char* cur;      // 18
};

struct SubArena
{
    SubArena* Umbra_StackAlloc_ctor(LinearArena* parent);   // constructor body; unnamed in every source

    LinearArena* pParent;   // 00
    char* begin;            // 08
    char* end;              // 10
    char* cur;              // 18
    size_t capacity;        // 20
};

SubArena* SubArena::Umbra_StackAlloc_ctor(LinearArena* parent)
{
    pParent = parent;
    size_t size = (parent->end - parent->cur - 16) & ~(size_t)15;
    char* p = parent->Allocate(size);
    begin = p;
    cur = p;
    end = p + size;
    capacity = end - p;
    return this;
}

// @f4 0x142902b40
struct Range
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
};

Range* Umbra_StackAlloc_ctor_uint64(Range* range, uint64_t start, uint64_t length)
{
    uint64_t alignedStart = (start + 0xf) & 0xfffffffffffffff0ULL;
    uint64_t end = start + length;
    range->unknown000 = 0;
    range->unknown010 = end;
    range->unknown008 = alignedStart;
    range->unknown018 = alignedStart;
    range->unknown020 = end - alignedStart;
    return range;
}

// @f4 0x142902d70
struct Umbra_StackAlloc_dtor_Target
{
    void* ptr_rdx;
    void* ptr_rax;
};

extern "C" void Umbra_StackAlloc_dtor(Umbra_StackAlloc_dtor_Target* self)
{
    void* rdx_val = self->ptr_rdx;
    if (rdx_val != nullptr)
    {
        void* rax_val = self->ptr_rax;
        if (rax_val != nullptr)
        {
            uint64_t* target = (uint64_t*)rdx_val;
            target[0x18 / 8] = (uint64_t)rax_val;
        }
    }
}

// @f4 0x1429034c0
namespace ns_Umbra_StackAlloc_allocate {
namespace Umbra
{
class StackAlloc
{
 public:
    void* allocate(size_t size, const char* info);

 private:
    StackAlloc* m_parent;
    char* m_base;
    char* m_end;
    char* m_top;
    size_t m_size;
};

// src: PDB 1.10.155 0x1429034c0 (Umbra::StackAlloc::allocate)
void* StackAlloc::allocate(size_t size, const char* info)
{
    size = (size + 15) & ~(size_t)15;
    if (m_top + size > m_end)
        return 0;
    char* memory = m_top;
    m_top += size;
    return memory;
}
}
}   // namespace ns_Umbra_StackAlloc_allocate

// @f4 0x1429036e0
namespace ns_Umbra_StackAlloc_deallocate {
namespace Umbra {

// StackAlloc: a stack (last in, first out) allocator over one buffer.
class StackAlloc {
public:
    void deallocate(void* block);  // src: modding community (Buffout 4 PDB)

private:
    void* buffer;
    void* end;
    void* reserved10;
    void* top;  // 0x18: the next free byte
};

// Frees a block and everything allocated after it, by moving the top back to it.
void StackAlloc::deallocate(void* block)
{
    if (block) {
        top = block;
    }
}

}  // namespace Umbra
}   // namespace ns_Umbra_StackAlloc_deallocate
