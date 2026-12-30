#define NDEBUG
#include "f4_common.h"
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
namespace DirectX {
#define F16S_MASK 0x8000
#define F16EM_MASK 0x7fff
#define F16MAX 0x7bff
class HDRColorA {
public:
    float r, g, b, a;
};
class INTColor {
public:
    int r, g, b;
    int pad;
    void Set(const HDRColorA& c, bool bSigned);
};
static inline int F16ToINT(const PackedVector::HALF& f, bool bSigned)
{
    uint16_t input = *((const uint16_t*)&f);
    int out, s;
    if(bSigned)
    {
        s = input & F16S_MASK;
        input &= F16EM_MASK;
        if(input > F16MAX) out = F16MAX;
        else out = input;
        out = s ? -out : out;
    }
    else
    {
        if(input & F16S_MASK) out = 0;
        else out = input;
    }
    return out;
}
// src: PC_PDB_2019 0x141d66270
void INTColor::Set(const HDRColorA& c, bool bSigned)
{
    PackedVector::XMHALF4 aF16;

    XMVECTOR v = XMLoadFloat4((const XMFLOAT4*)&c);
    XMStoreHalf4(&aF16, v);

    r = F16ToINT(aF16.x, bSigned);
    g = F16ToINT(aF16.y, bSigned);
    b = F16ToINT(aF16.z, bSigned);
}
}
