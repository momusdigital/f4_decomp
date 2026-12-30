#define NDEBUG
#include "f4_common.h"
#include <assert.h>
namespace DirectX {
class LDRColorA {
public:
    uint8_t r, g, b, a;
    LDRColorA() {}
    LDRColorA(uint8_t _r, uint8_t _g, uint8_t _b, uint8_t _a) : r(_r), g(_g), b(_b), a(_a) {}
};
class D3DX_BC7 {
private:
    static uint8_t Unquantize(uint8_t comp, size_t uPrec)
    {
        assert(0 < uPrec && uPrec <= 8);
        comp = comp << (8 - uPrec);
        return uint8_t(comp | (comp >> uPrec));
    }
    static LDRColorA Unquantize(const LDRColorA& c, const LDRColorA& RGBAPrec);
};
// src: PC_PDB_2019 0x141d66610
LDRColorA D3DX_BC7::Unquantize(const LDRColorA& c, const LDRColorA& RGBAPrec)
{
    LDRColorA q;
    q.r = Unquantize(c.r, RGBAPrec.r);
    q.g = Unquantize(c.g, RGBAPrec.g);
    q.b = Unquantize(c.b, RGBAPrec.b);
    q.a = RGBAPrec.a > 0 ? Unquantize(c.a, RGBAPrec.a) : 255;
    return q;
}
}
