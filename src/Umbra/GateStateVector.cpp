// Functions of Umbra/GateStateVector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <math.h>
#include <string.h>
#include <atomic>
#include <emmintrin.h>
#include <algorithm>
#include <xmmintrin.h>
#include <cmath>
#include <cstdint>
#include "NiPoint3.h"

// @f4 0x1428a7790
struct Holder {
    void* data;
};

// Holds the buffer, filling it with 0xff first when asked.
Holder* Umbra_GateStateVector_ctor(Holder* holder, void* data, size_t size, bool fill)
{
    holder->data = data;
    if (fill) {
        memset(data, 0xFF, size);
    }
    return holder;
}

// @f4 0x1428aeb00
namespace ns_Umbra_GateStateVector_getPtr {
namespace Umbra {

// GateStateVector: one bit per gate, open or closed.
class GateStateVector {
public:
    void* getPtr() const;  // src: modding community (Buffout 4 PDB)

private:
    void* bits;
};

// The gate state bits.
void* GateStateVector::getPtr() const
{
    return bits;
}

}  // namespace Umbra
}   // namespace ns_Umbra_GateStateVector_getPtr

// @f4 0x1428aed60
struct Bits {
    const uint32_t* words;
};

// True when bit index is set.
bool Umbra_GateStateVector_getState(const Bits* bits, int32_t index)
{
    return (bits->words[index >> 5] & (1 << (index & 0x1F))) != 0;
}

// @f4 0x1428b8950
namespace ns_Umbra_GateStateVector_setState {
namespace Umbra
{
class GateStateVector
{
 public:
    void setState(int index, bool open);

 private:
    static void setBit(unsigned int* bits, int index)
    {
        bits[index >> 5] |= 1 << (index & 31);
    }

    static void clearBit(unsigned int* bits, int index)
    {
        bits[index >> 5] &= ~(1 << (index & 31));
    }

    unsigned int* m_bits;
};

// src: PDB 1.10.155 0x1428b8950 (Umbra::GateStateVector::setState)
void GateStateVector::setState(int index, bool open)
{
    if (open)
        setBit(m_bits, index);
    else
        clearBit(m_bits, index);
}
}
}   // namespace ns_Umbra_GateStateVector_setState
