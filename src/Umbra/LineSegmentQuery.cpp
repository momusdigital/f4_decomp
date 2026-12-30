// Functions of Umbra/LineSegmentQuery in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>
#include <algorithm>
#include <math.h>
#include <cmath>
#include "NiPoint3.h"

// @f4 0x1428a9060
// A 64-byte block kept in 8-byte aligned storage.
struct Umbra_LineSegmentQuery_operator_assign_Block
{
    uint64_t data[8];
};

inline Umbra_LineSegmentQuery_operator_assign_Block* Umbra_LineSegmentQuery_operator_assign_Align(void* storage)
{
    return !storage ? NULL : (Umbra_LineSegmentQuery_operator_assign_Block*)(((uintptr_t)storage + 7) & ~(uintptr_t)7);
}

// Reasoned: copies the block held in one aligned storage into another; returns the destination storage.
void* Umbra_LineSegmentQuery_operator_assign(void* destination, void* source)
{
    *Umbra_LineSegmentQuery_operator_assign_Align(destination) = *Umbra_LineSegmentQuery_operator_assign_Align(source);
    return destination;
}

// @f4 0x1428aed40
extern "C" uintptr_t Umbra_LineSegmentQuery_getStart(void* self)
{
    if (self == nullptr)
    {
        return 0;
    }

    uintptr_t addr = reinterpret_cast<uintptr_t>(self) + 7;
    addr &= ~0x7;

    return addr;
}

// @f4 0x1428b86c0
// Writes value at +0x20 of the pointer rounded up to 8 bytes.
void Umbra_LineSegmentQuery_setObjectSet(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x20) = value;
}
