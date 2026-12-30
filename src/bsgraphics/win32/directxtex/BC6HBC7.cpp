// Functions of bsgraphics/win32/directxtex/BC6HBC7 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <algorithm>
#include <float.h>
#include <utility>
#include <cstdint>
#include "BSTArray.h"
#include <stdlib.h>
#include <new>
#include <stdint.h>
#include "shared/Vector4.h"

// @f4 0x141d5b5a0  bsgraphics/win32/directxtex/BC6HBC7.cpp:1106
namespace ns_DirectX_D3DX_BC6H_Decode {
// src: PC_PDB_2019 0x141d5b5a0
// src: DirectXTex (MIT, Microsoft) BC6HBC7.cpp, 2012 release: D3DX_BC6H::Decode

namespace DirectX {

typedef uint16_t HALF;

namespace PackedVector {
float XMConvertHalfToFloat(HALF Value);
}

class HDRColorA {
public:
  float r, g, b, a;
  HDRColorA() {}
  HDRColorA(float _r, float _g, float _b, float _a) : r(_r), g(_g), b(_b), a(_a) {}
};

class LDRColorA {
public:
  uint8_t r, g, b, a;
};

class INTColor {
public:
  int r, g, b;
  INTColor() {}
  INTColor& SignExtend(const LDRColorA& Prec) {
    r = ((((r) & (1 << ((Prec.r) - 1))) ? ((~0) << (Prec.r)) : 0) | (r));
    g = ((((g) & (1 << ((Prec.g) - 1))) ? ((~0) << (Prec.g)) : 0) | (g));
    b = ((((b) & (1 << ((Prec.b) - 1))) ? ((~0) << (Prec.b)) : 0) | (b));
    return *this;
  }
  void ToF16(HALF aF16[3], bool bSigned) const {
    aF16[0] = INT2F16(r, bSigned);
    aF16[1] = INT2F16(g, bSigned);
    aF16[2] = INT2F16(b, bSigned);
  }

private:
  static HALF INT2F16(int input, bool bSigned) {
    HALF h;
    uint16_t out;
    if (bSigned) {
      int s = 0;
      if (input < 0) {
        s = 0x8000;
        input = -input;
      }
      out = uint16_t(s | input);
    } else {
      out = (uint16_t)input;
    }
    *((uint16_t*)&h) = out;
    return h;
  }
};

__declspec(align(8)) struct INTEndPntPair {
  INTColor A;
  INTColor B;
};

void TransformInverse(INTEndPntPair aEndPts[], const LDRColorA& Prec, bool bSigned);

template< size_t SizeInBytes >
class CBits
{
public:
    uint8_t GetBit(_Inout_ size_t& uStartBit) const
    {
        size_t uIndex = uStartBit >> 3;
        uint8_t ret = (m_uBits[uIndex] >> (uStartBit - (uIndex << 3))) & 0x01;
        uStartBit++;
        return ret;
    }

    uint8_t GetBits(_Inout_ size_t& uStartBit, _In_ size_t uNumBits) const
    {
        if(uNumBits == 0) return 0;
        uint8_t ret;
        size_t uIndex = uStartBit >> 3;
        size_t uBase = uStartBit - (uIndex << 3);
        if(uBase + uNumBits > 8)
        {
            size_t uFirstIndexBits = 8 - uBase;
            size_t uNextIndexBits = uNumBits - uFirstIndexBits;
            ret = (m_uBits[uIndex] >> uBase) | ((m_uBits[uIndex+1] & ((1 << uNextIndexBits) - 1)) << uFirstIndexBits);
        }
        else
        {
            ret = (m_uBits[uIndex] >> uBase) & ((1 << uNumBits) - 1);
        }
        uStartBit += uNumBits;
        return ret;
    }

    private:
    uint8_t m_uBits[ SizeInBytes ];
};

class D3DX_BC6H : private CBits<16> {
public:
  void Decode(bool bSigned, HDRColorA* pOut) const;

  enum EField : uint8_t { NA, M, D, RW, RX, RY, RZ, GW, GX, GY, GZ, BW, BX, BY, BZ };

  struct ModeDescriptor {
    EField m_eField;
    uint8_t m_uBit;
  };

  struct ModeInfo {
    uint8_t uMode;
    uint8_t uPartitions;
    bool bTransformed;
    uint8_t uIndexPrec;
    LDRColorA RGBAPrec[2][2];
  };

private:
  // Q14: Unquantize reads and writes no memory; the caller keeps values in registers across the calls
  __declspec(noalias) static int Unquantize(int comp, uint8_t uBitsPerComp, bool bSigned);
  static int FinishUnquantize(int comp, bool bSigned);
};

extern const D3DX_BC6H::ModeDescriptor DirectX_D3DX_BC6H_ms_aDesc[][82];
extern D3DX_BC6H::ModeInfo DirectX_D3DX_BC6H_ms_aInfo[];
extern const int DirectX_D3DX_BC6H_ms_aModeToInfo[];
extern const uint8_t g_aPartitionTable[3][64][16];
extern const uint8_t g_aFixUp[3][64][3];
extern const int DirectX_g_aWeights3[];
extern const int DirectX_g_aWeights4[];

const size_t NUM_PIXELS_PER_BLOCK = 16;
const uint32_t BC67_WEIGHT_MAX = 64;
const uint32_t BC67_WEIGHT_SHIFT = 6;
const uint32_t BC67_WEIGHT_ROUND = 32;
const int BC6H_MAX_REGIONS = 2;

inline static bool IsFixUpOffset(_In_range_(0,2) size_t uPartitions, _In_range_(0,63) size_t uShape, _In_range_(0,15) size_t uOffset)
{
    for(size_t p = 0; p <= uPartitions; p++)
    {
        if(uOffset == g_aFixUp[uPartitions][uShape][p])
        {
            return true;
        }
    }
    return false;
}

inline static void FillWithErrorColors( _Out_cap_c_(NUM_PIXELS_PER_BLOCK) HDRColorA* pOut )
{
    for(size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        pOut[i] = HDRColorA(0.0f, 0.0f, 0.0f, 1.0f);
    }
}

inline int D3DX_BC6H::FinishUnquantize(int comp, bool bSigned)
{
    if(bSigned)
    {
        return (comp < 0) ? -(((-comp) * 31) >> 5) : (comp * 31) >> 5;  // scale the magnitude by 31/32
    }
    else
    {
        return (comp * 31) >> 6;                                        // scale the magnitude by 31/64
    }
}

void D3DX_BC6H::Decode(bool bSigned, HDRColorA* pOut) const
{

    size_t uStartBit = 0;
    uint8_t uMode = GetBits(uStartBit, 2);
    if(uMode != 0x00 && uMode != 0x01)
    {
        uMode = (GetBits(uStartBit, 3) << 2) | uMode;
    }


    if ( DirectX_D3DX_BC6H_ms_aModeToInfo[uMode] >= 0 )
    {
        const D3DX_BC6H::ModeDescriptor* desc = DirectX_D3DX_BC6H_ms_aDesc[DirectX_D3DX_BC6H_ms_aModeToInfo[uMode]];

        const D3DX_BC6H::ModeInfo& info = DirectX_D3DX_BC6H_ms_aInfo[DirectX_D3DX_BC6H_ms_aModeToInfo[uMode]];

        INTEndPntPair aEndPts[BC6H_MAX_REGIONS];
        memset(aEndPts, 0, BC6H_MAX_REGIONS * 2 * sizeof(INTColor));
        uint32_t uShape = 0;

        // Read header
        const size_t uHeaderBits = info.uPartitions != 0 ? 82 : 65;
        while(uStartBit < uHeaderBits)
        {
            size_t uCurBit = uStartBit;
            if(GetBit(uStartBit))
            {
                switch(desc[uCurBit].m_eField)
                {
                case D3DX_BC6H::D:  uShape |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::RW: aEndPts[0].A.r |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::RX: aEndPts[0].B.r |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::RY: aEndPts[1].A.r |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::RZ: aEndPts[1].B.r |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::GW: aEndPts[0].A.g |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::GX: aEndPts[0].B.g |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::GY: aEndPts[1].A.g |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::GZ: aEndPts[1].B.g |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::BW: aEndPts[0].A.b |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::BX: aEndPts[0].B.b |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::BY: aEndPts[1].A.b |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::BZ: aEndPts[1].B.b |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                default:
                    {
                        FillWithErrorColors( pOut );
                        return;
                    }
                }
            }
        }


        // Sign extend necessary end points
        if(bSigned)
        {
            aEndPts[0].A.SignExtend(info.RGBAPrec[0][0]);
        }
        if(bSigned || info.bTransformed)
        {
            for(size_t p = 0, n = info.uPartitions; p <= n; ++p)
            {
                if(p != 0)
                {
                    aEndPts[p].A.SignExtend(info.RGBAPrec[p][0]);
                }
                aEndPts[p].B.SignExtend(info.RGBAPrec[p][1]);
            }
        }

        // Inverse transform the end points
        if(info.bTransformed)
        {
            TransformInverse(aEndPts, info.RGBAPrec[0][0], bSigned);
        }

        // Read indices
        for(size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
        {
            size_t uNumBits = IsFixUpOffset(info.uPartitions, uShape, i) ? info.uIndexPrec-1 : info.uIndexPrec;
            if ( uStartBit + uNumBits > 128 )
            {
                FillWithErrorColors( pOut );
                return;
            }
            uint8_t uIndex = GetBits(uStartBit, uNumBits);

            if ( uIndex >= ((info.uPartitions != 0) ? 8 : 16) )
            {
                FillWithErrorColors( pOut );
                return;
            }

            size_t uRegion = g_aPartitionTable[info.uPartitions][uShape][i];

            // Unquantize endpoints and interpolate
            int r1 = Unquantize(aEndPts[uRegion].A.r, info.RGBAPrec[0][0].r, bSigned);
            int g1 = Unquantize(aEndPts[uRegion].A.g, info.RGBAPrec[0][0].g, bSigned);
            int b1 = Unquantize(aEndPts[uRegion].A.b, info.RGBAPrec[0][0].b, bSigned);
            int r2 = Unquantize(aEndPts[uRegion].B.r, info.RGBAPrec[0][0].r, bSigned);
            int g2 = Unquantize(aEndPts[uRegion].B.g, info.RGBAPrec[0][0].g, bSigned);
            int b2 = Unquantize(aEndPts[uRegion].B.b, info.RGBAPrec[0][0].b, bSigned);
            const int* aWeights = info.uPartitions != 0 ? DirectX_g_aWeights3 : DirectX_g_aWeights4;
            INTColor fc;
            fc.r = FinishUnquantize((r1 * (BC67_WEIGHT_MAX - aWeights[uIndex]) + r2 * aWeights[uIndex] + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT, bSigned);
            fc.g = FinishUnquantize((g1 * (BC67_WEIGHT_MAX - aWeights[uIndex]) + g2 * aWeights[uIndex] + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT, bSigned);
            fc.b = FinishUnquantize((b1 * (BC67_WEIGHT_MAX - aWeights[uIndex]) + b2 * aWeights[uIndex] + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT, bSigned);

            HALF rgb[3];
            fc.ToF16(rgb, bSigned);

            pOut[i].r = PackedVector::XMConvertHalfToFloat( rgb[0] );
            pOut[i].g = PackedVector::XMConvertHalfToFloat( rgb[1] );
            pOut[i].b = PackedVector::XMConvertHalfToFloat( rgb[2] );
            pOut[i].a = 1.0f;
        }
    }
    else
    {
        FillWithErrorColors( pOut );
    }
}

}
}   // namespace ns_DirectX_D3DX_BC6H_Decode

// @f4 0x141d5bd70  bsgraphics/win32/directxtex/BC6HBC7.cpp:1254
namespace ns_DirectX_D3DX_BC6H_Encode {
namespace DirectX {

class HDRColorA {
public:
    float r, g, b, a;
};

class INTColor {
public:
    int r, g, b;
    void Set(const HDRColorA& c, bool bSigned);
};

struct BC6HModeInfo {
    uint8_t uMode;
    uint8_t uPartitions;
    bool bTransformed;
    uint8_t uIndexPrec;
    uint8_t aRGBA[16];
};

extern "C" {
    extern const BC6HModeInfo DirectX_D3DX_BC6H_ms_aInfo[14];
}

// src: PC_PDB_2019 0x141d5bd70
class D3DX_BC6H {
public:
    struct EncodeParams {
        float fBestErr;
        const bool bSigned;
        uint8_t uMode;
        uint8_t uShape;
        const HDRColorA* const aHDRColors;
        float aWork[384];
        INTColor aUnqColors[16];

        EncodeParams(const HDRColorA* aOriginal, bool bSignedFormat)
            : fBestErr(FLT_MAX), bSigned(bSignedFormat), uShape(0), aHDRColors(aOriginal) {
            for (size_t i = 0; i < 16; ++i) {
                aUnqColors[i].Set(aOriginal[i], bSigned);
            }
        }
    };

    void Encode(bool bSigned, const HDRColorA* const pIn);

private:
    float RoughMSE(EncodeParams* pEP) const;
    void Refine(EncodeParams* pEP);
};

// src: PC_PDB_2019 0x141d5bd70
void D3DX_BC6H::Encode(bool bSigned, const HDRColorA* const pIn) {
    EncodeParams EP(pIn, bSigned);

    for (EP.uMode = 0; EP.uMode < 14 && EP.fBestErr > 0.0f; ++EP.uMode) {
        const uint8_t uShapes = DirectX_D3DX_BC6H_ms_aInfo[EP.uMode].uPartitions ? 32 : 1;

        size_t uBest = std::max<size_t>(1, static_cast<size_t>(uShapes) >> 2);
        uint8_t auShape[32];
        float afRoughMSE[32];

        for (EP.uShape = 0; EP.uShape < uShapes; ++EP.uShape) {
            size_t uShape = EP.uShape;
            afRoughMSE[uShape] = RoughMSE(&EP);
            auShape[uShape] = static_cast<uint8_t>(uShape);
        }

        for (size_t i = 0; i < uBest; ++i) {
            for (size_t j = i + 1; j < uShapes; ++j) {
                if (afRoughMSE[i] > afRoughMSE[j]) {
                    std::swap(afRoughMSE[i], afRoughMSE[j]);
                    std::swap(auShape[i], auShape[j]);
                }
            }
        }

        for (size_t i = 0; i < uBest && EP.fBestErr > 0.0f; ++i) {
            EP.uShape = auShape[i];
            Refine(&EP);
        }
    }
}

} // namespace DirectX
}   // namespace ns_DirectX_D3DX_BC6H_Encode

// @f4 0x141d5c0f0  bsgraphics/win32/directxtex/BC6HBC7.cpp:1327
namespace ns_DirectX_D3DX_BC6H_Unquantize {
namespace DirectX {
class D3DX_BC6H {
private:
    static int Unquantize(int comp, uint8_t uBitsPerComp, bool bSigned);
};
// src: PC_PDB_2019 0x141d5c0f0
int D3DX_BC6H::Unquantize(int comp, uint8_t uBitsPerComp, bool bSigned)
{
    int unq = 0, s = 0;
    if(bSigned)
    {
        if(uBitsPerComp >= 16)
        {
            unq = comp;
        }
        else
        {
            if(comp < 0)
            {
                s = 1;
                comp = -comp;
            }

            if(comp == 0) unq = 0;
            else if(comp >= ((1 << (uBitsPerComp - 1)) - 1)) unq = 0x7FFF;
            else unq = ((comp << 15) + 0x4000) >> (uBitsPerComp-1);

            if(s) unq = -unq;
        }
    }
    else
    {
        if(uBitsPerComp >= 15) unq = comp;
        else if(comp == 0) unq = 0;
        else if(comp == ((1 << uBitsPerComp) - 1)) unq = 0xFFFF;
        else unq = ((comp << 16) + 0x8000) >> uBitsPerComp;
    }

    return unq;
}
}
}   // namespace ns_DirectX_D3DX_BC6H_Unquantize

// @f4 0x141d5c180  bsgraphics/win32/directxtex/BC6HBC7.cpp:1362
// Reasoned: scales a value by 31/32 (rounded toward zero when signed), or by 31/64 when not.
int32_t DirectX_D3DX_BC6H_FinishUnquantize(int32_t value, bool signedScale)
{
    if (signedScale)
    {
        if (value < 0)
            return -((-value * 31) >> 5);
        return (value * 31) >> 5;
    }
    return (value * 31) >> 6;
}

// @f4 0x141d5c1b0  bsgraphics/win32/directxtex/BC6HBC7.cpp:1376
namespace ns_DirectX_D3DX_BC6H_EndPointsFit {
// src: DirectXTex apr2014 BC6HBC7.cpp, D3DX_BC6H::EndPointsFit and NBits (MIT licence, Microsoft Corporation)
// src: PC_PDB_2019 0x141d5c1b0

namespace DirectX
{

class HDRColorA;

struct LDRColorA
{
    uint8_t r, g, b, a;
};

struct INTColor
{
    int r, g, b;
};

struct INTEndPntPair
{
    INTColor A;
    INTColor B;
};

class D3DX_BC6H
{
public:
    struct ModeInfo
    {
        uint8_t uMode;
        uint8_t uPartitions;
        bool bTransformed;
        uint8_t uIndexPrec;
        LDRColorA RGBAPrec[2][2];
    };

    struct EncodeParams
    {
        float fBestErr;
        const bool bSigned;
        uint8_t uMode;
        uint8_t uShape;
        const HDRColorA* aHDRPixels;
        INTEndPntPair aUnqEndPts[32][2];
        INTColor aIPixels[16];
    };

    static bool EndPointsFit(const EncodeParams* pEP, const INTEndPntPair aEndPts[]);
};

extern const D3DX_BC6H::ModeInfo DirectX_D3DX_BC6H_ms_aInfo[];

inline static int NBits(int n, bool bIsSigned)
{
    int nb;
    if(n == 0)
    {
        return 0;
    }
    else if(n > 0)
    {
        for(nb = 0; n; ++nb, n >>= 1);
        return nb + (bIsSigned ? 1 : 0);
    }
    else
    {
        for(nb = 0; n < -1; ++nb, n >>= 1) ;
        return nb + 1;
    }
}

bool D3DX_BC6H::EndPointsFit(const EncodeParams* pEP, const INTEndPntPair aEndPts[])
{
    const bool bTransformed = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].bTransformed;
    const bool bIsSigned = pEP->bSigned;
    const LDRColorA& Prec0 = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].RGBAPrec[0][0];
    const LDRColorA& Prec1 = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].RGBAPrec[0][1];
    const LDRColorA& Prec2 = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].RGBAPrec[1][0];
    const LDRColorA& Prec3 = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].RGBAPrec[1][1];

    INTColor aBits[4];
    aBits[0].r = NBits(aEndPts[0].A.r, bIsSigned);
    aBits[0].g = NBits(aEndPts[0].A.g, bIsSigned);
    aBits[0].b = NBits(aEndPts[0].A.b, bIsSigned);
    aBits[1].r = NBits(aEndPts[0].B.r, bTransformed || bIsSigned);
    aBits[1].g = NBits(aEndPts[0].B.g, bTransformed || bIsSigned);
    aBits[1].b = NBits(aEndPts[0].B.b, bTransformed || bIsSigned);
    if(aBits[0].r > Prec0.r || aBits[1].r > Prec1.r ||
       aBits[0].g > Prec0.g || aBits[1].g > Prec1.g ||
       aBits[0].b > Prec0.b || aBits[1].b > Prec1.b)
        return false;

    if(DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].uPartitions)
    {
        aBits[2].r = NBits(aEndPts[1].A.r, bTransformed || bIsSigned);
        aBits[2].g = NBits(aEndPts[1].A.g, bTransformed || bIsSigned);
        aBits[2].b = NBits(aEndPts[1].A.b, bTransformed || bIsSigned);
        aBits[3].r = NBits(aEndPts[1].B.r, bTransformed || bIsSigned);
        aBits[3].g = NBits(aEndPts[1].B.g, bTransformed || bIsSigned);
        aBits[3].b = NBits(aEndPts[1].B.b, bTransformed || bIsSigned);

        if(aBits[2].r > Prec2.r || aBits[3].r > Prec3.r ||
           aBits[2].g > Prec2.g || aBits[3].g > Prec3.g ||
           aBits[2].b > Prec2.b || aBits[3].b > Prec3.b)
            return false;
    }

    return true;
}

}
}   // namespace ns_DirectX_D3DX_BC6H_EndPointsFit

// @f4 0x141d5c500  bsgraphics/win32/directxtex/BC6HBC7.cpp:1416
namespace ns_DirectX_D3DX_BC6H_GeneratePaletteQuantized {
// src: PC_PDB_2019 0x141d5c500
// src: DirectXTex (MIT, Microsoft) BC6HBC7.cpp, 2012 release: D3DX_BC6H::GeneratePaletteQuantized

namespace DirectX {

const uint32_t BC67_WEIGHT_MAX = 64;
const uint32_t BC67_WEIGHT_SHIFT = 6;
const uint32_t BC67_WEIGHT_ROUND = 32;

class LDRColorA {
public:
  uint8_t r, g, b, a;
};

class INTColor {
public:
  int r, g, b;
  INTColor() {}
  INTColor(int nr, int ng, int nb) : r(nr), g(ng), b(nb) {}
};

struct INTEndPntPair {
  INTColor A;
  INTColor B;
};

class D3DX_BC6H {
public:
  struct EncodeParams {
    float fBestErr;
    bool bSigned;
    uint8_t uMode;
  };

  struct ModeInfo {
    uint8_t uMode;
    uint8_t uPartitions;
    bool bTransformed;
    uint8_t uIndexPrec;
    LDRColorA RGBAPrec[2][2];
  };

private:
  void GeneratePaletteQuantized(const EncodeParams* pEP, const INTEndPntPair& endPts, INTColor aPalette[]) const;
  // Q14: Unquantize reads and writes no memory; the caller keeps the endpoint precisions in registers across the calls
  __declspec(noalias) static int Unquantize(int comp, uint8_t uBitsPerComp, bool bSigned);
  static int FinishUnquantize(int comp, bool bSigned) {
    if (bSigned)
      return (comp < 0) ? -(((-comp) * 31) >> 5) : (comp * 31) >> 5;
    else
      return (comp * 31) >> 6;
  }
};

extern D3DX_BC6H::ModeInfo DirectX_D3DX_BC6H_ms_aInfo[];
extern const int DirectX_g_aWeights3[];
extern const int DirectX_g_aWeights4[];

void D3DX_BC6H::GeneratePaletteQuantized(const EncodeParams* pEP, const INTEndPntPair& endPts, INTColor aPalette[]) const {
  const size_t uIndexPrec = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].uIndexPrec;
  const size_t uNumIndices = 1 << uIndexPrec;
  const LDRColorA& Prec = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].RGBAPrec[0][0];

  INTEndPntPair unqEndPts;
  unqEndPts.A.r = Unquantize(endPts.A.r, Prec.r, pEP->bSigned);
  unqEndPts.A.g = Unquantize(endPts.A.g, Prec.g, pEP->bSigned);
  unqEndPts.A.b = Unquantize(endPts.A.b, Prec.b, pEP->bSigned);
  unqEndPts.B.r = Unquantize(endPts.B.r, Prec.r, pEP->bSigned);
  unqEndPts.B.g = Unquantize(endPts.B.g, Prec.g, pEP->bSigned);
  unqEndPts.B.b = Unquantize(endPts.B.b, Prec.b, pEP->bSigned);

  const int* aWeights = nullptr;
  switch (uIndexPrec) {
  case 3: aWeights = DirectX_g_aWeights3; break;
  case 4: aWeights = DirectX_g_aWeights4; break;
  default:
    for (size_t i = 0; i < uNumIndices; ++i)
      aPalette[i] = INTColor(0, 0, 0);
    return;
  }

  for (size_t i = 0; i < uNumIndices; ++i) {
    aPalette[i].r = FinishUnquantize(
        (unqEndPts.A.r * (BC67_WEIGHT_MAX - aWeights[i]) + unqEndPts.B.r * aWeights[i] + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT,
        pEP->bSigned);
    aPalette[i].g = FinishUnquantize(
        (unqEndPts.A.g * (BC67_WEIGHT_MAX - aWeights[i]) + unqEndPts.B.g * aWeights[i] + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT,
        pEP->bSigned);
    aPalette[i].b = FinishUnquantize(
        (unqEndPts.A.b * (BC67_WEIGHT_MAX - aWeights[i]) + unqEndPts.B.b * aWeights[i] + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT,
        pEP->bSigned);
  }
}

}
}   // namespace ns_DirectX_D3DX_BC6H_GeneratePaletteQuantized

// @f4 0x141d5cac0  bsgraphics/win32/directxtex/BC6HBC7.cpp:1483
namespace ns_DirectX_D3DX_BC6H_PerturbOne {
// src: DirectXTex BC6HBC7.cpp, D3DX_BC6H::PerturbOne.
// BC6H uses a logarithmic endpoint search in quantized RGB space.
struct BC6HIntegerColor {
    int channels[3];
};
struct BC6HEndpointPair {
    BC6HIntegerColor a;
    BC6HIntegerColor b;
};
struct BC6HEncodeParams {
    float bestError;
    bool isSigned;
    uint8_t mode;
};
struct BC6HModeInfo {
    uint8_t tag;
    uint8_t partitions;
    bool transformed;
    uint8_t indexPrecision;
    uint8_t colorPrecisions[2][2][4];
};
struct BC6HEncoder;

extern const BC6HModeInfo DirectX_D3DX_BC6H_ms_aInfo[];
float DirectX_D3DX_BC6H_MapColorsQuantized(const BC6HEncoder*, const BC6HEncodeParams*, const BC6HIntegerColor*,
                    size_t, const BC6HEndpointPair&) throw();

float DirectX_D3DX_BC6H_PerturbOne(const BC6HEncoder* encoder, const BC6HEncodeParams* pEP,
                    const BC6HIntegerColor* aColors, size_t np, uint8_t ch,
                    const BC6HEndpointPair& oldEndPts, BC6HEndpointPair& newEndPts,
                    float fOldErr, int do_b) throw()
{
    uint8_t precision;
    switch (ch) {
    case 0: precision = DirectX_D3DX_BC6H_ms_aInfo[pEP->mode].colorPrecisions[0][0][0]; break;
    case 1: precision = DirectX_D3DX_BC6H_ms_aInfo[pEP->mode].colorPrecisions[0][0][1]; break;
    case 2: precision = DirectX_D3DX_BC6H_ms_aInfo[pEP->mode].colorPrecisions[0][0][2]; break;
    default:
        newEndPts = oldEndPts;
        return FLT_MAX;
    }
    newEndPts = oldEndPts;
    BC6HEndpointPair tmpEndPts(oldEndPts);
    int bestStep = 0;
    float minimumError = fOldErr;

    for (int step = 1 << (precision - 1); step; step >>= 1) {
        bool improved = false;
        for (int sign = -1; sign <= 1; sign += 2) {
            if (do_b == 0) {
                tmpEndPts.a.channels[ch] = newEndPts.a.channels[ch] + sign * step;
                if (tmpEndPts.a.channels[ch] < 0 ||
                    tmpEndPts.a.channels[ch] >= (1 << precision))
                    continue;
            } else {
                tmpEndPts.b.channels[ch] = newEndPts.b.channels[ch] + sign * step;
                if (tmpEndPts.b.channels[ch] < 0 ||
                    tmpEndPts.b.channels[ch] >= (1 << precision))
                    continue;
            }
            const float error = DirectX_D3DX_BC6H_MapColorsQuantized(encoder, pEP, aColors, np, tmpEndPts);
            if (!(error >= minimumError)) {
                improved = true;
                minimumError = error;
                bestStep = sign * step;
            }
        }
        if (improved) {
            if (do_b == 0)
                newEndPts.a.channels[ch] += bestStep;
            else
                newEndPts.b.channels[ch] += bestStep;
        }
    }
    return minimumError;
}
}   // namespace ns_DirectX_D3DX_BC6H_PerturbOne

// @f4 0x141d5d0c0  bsgraphics/win32/directxtex/BC6HBC7.cpp:1617
namespace ns_DirectX_D3DX_BC6H_SwapIndices {
// src: PC_PDB_2019 0x141d5d0c0

namespace DirectX {

typedef unsigned int UINT;

struct INTColor {
    int r;
    int g;
    int b;
};

struct INTEndPntPair {
    INTColor A;
    INTColor B;
};

struct D3DX_BC6H {
    struct EncodeParams {
        float fBestErr;
        bool bSigned;
        unsigned char uMode;
        unsigned char uShape;
    };

    static void SwapIndices(EncodeParams const* pEP, INTEndPntPair* const aEndPts,
                            unsigned __int64* const aIndices);
};

struct ModeInfo {
    unsigned char uMode;
    unsigned char uPartitions;
    unsigned char uPartitionBits;
    unsigned char uIndexPrec;
    unsigned char uReserved[16];
};

}

extern unsigned char lambda_1472f570_operator_call_helper[];

void DirectX::D3DX_BC6H::SwapIndices(EncodeParams const* pEP,
                                      INTEndPntPair* const aEndPts,
                                      unsigned __int64* const aIndices)
{
    unsigned char const* imageBase = lambda_1472f570_operator_call_helper;
    size_t partitions = reinterpret_cast<DirectX::ModeInfo const*>(imageBase + 0x3851c90)[pEP->uMode].uPartitions;
    __int64 numIndices = (int)(1u << reinterpret_cast<DirectX::ModeInfo const*>(imageBase + 0x3851c90)[pEP->uMode].uIndexPrec);
    unsigned __int64 highIndexBit = (unsigned __int64)numIndices >> 1;

    for (size_t p = 0; p <= partitions; ++p) {
        size_t i = reinterpret_cast<unsigned char const (*)[64][3]>(imageBase + 0x2e3c1a0)[partitions][pEP->uShape][p];
        if (aIndices[i] & highIndexBit) {
            INTColor* pb = &aEndPts[p].B; std::swap(pb[-1], *pb);
            for (size_t j = 0; j < 16; ++j) {
                if (reinterpret_cast<unsigned char const (*)[64][16]>(imageBase + 0x2e3b5a0)[partitions][pEP->uShape][j] == p)
                    aIndices[j] = numIndices - 1 - aIndices[j];
            }
        }
    }
}
}   // namespace ns_DirectX_D3DX_BC6H_SwapIndices

// @f4 0x141d5d400  bsgraphics/win32/directxtex/BC6HBC7.cpp:1684
namespace ns_DirectX_D3DX_BC6H_QuantizeEndPts {
// src: DirectXTex BC6HBC7.cpp, D3DX_BC6H::QuantizeEndPts.
struct BC6HColor {
    int red;
    int green;
    int blue;
};

struct BC6HEndpoints {
    BC6HColor first;
    BC6HColor second;
};

struct BC6HEncoder;
struct BC6HParams {
    float bestError;
    bool signedFormat;
    uint8_t mode;
    uint8_t shape;
    const void* pixels;
    BC6HEndpoints unquantized[32][2];
};

struct BC6HMode {
    uint8_t encodedMode;
    uint8_t partitions;
    bool transformed;
    uint8_t indexPrecision;
    uint8_t channelPrecision[2][2][4];
};

extern const BC6HMode DirectX_D3DX_BC6H_ms_aInfo[];

static inline int Quantize(int value, int precision, bool signedFormat)
{
    const int scale = 0x7c00;
    int result;
    int negative = 0;
    if (signedFormat) {
        if (value < 0) {
            negative = 1;
            value = -value;
        }
        result = precision >= 16 ? value : (value << (precision - 1)) / scale;
        if (negative)
            result = -result;
    } else {
        result = precision >= 15 ? value : (value << precision) / scale;
    }
    return result;
}

void DirectX_D3DX_BC6H_QuantizeEndPts(const BC6HEncoder*, const BC6HParams* pEP, BC6HEndpoints* aQntEndPts) throw()
{
    const BC6HEndpoints* endpoints = pEP->unquantized[pEP->shape];
    const uint8_t* precision = DirectX_D3DX_BC6H_ms_aInfo[pEP->mode].channelPrecision[0][0];
    const uint8_t partitions = DirectX_D3DX_BC6H_ms_aInfo[pEP->mode].partitions;
    for (size_t i = 0; i <= partitions; ++i) {
        aQntEndPts[i].first.red = Quantize(endpoints[i].first.red, precision[0], pEP->signedFormat);
        aQntEndPts[i].first.green = Quantize(endpoints[i].first.green, precision[1], pEP->signedFormat);
        aQntEndPts[i].first.blue = Quantize(endpoints[i].first.blue, precision[2], pEP->signedFormat);
        aQntEndPts[i].second.red = Quantize(endpoints[i].second.red, precision[0], pEP->signedFormat);
        aQntEndPts[i].second.green = Quantize(endpoints[i].second.green, precision[1], pEP->signedFormat);
        aQntEndPts[i].second.blue = Quantize(endpoints[i].second.blue, precision[2], pEP->signedFormat);
    }
}
}   // namespace ns_DirectX_D3DX_BC6H_QuantizeEndPts

// @f4 0x141d5d6d0  bsgraphics/win32/directxtex/BC6HBC7.cpp:1704
namespace ns_DirectX_D3DX_BC6H_EmitBlock {
// src: PC_PDB_2019 0x141d5d6d0
// src: DirectXTex (MIT, Microsoft) BC6HBC7.cpp, 2012 release: D3DX_BC6H::EmitBlock

namespace DirectX {

class LDRColorA {
public:
  uint8_t r, g, b, a;
};

class INTColor {
public:
  int r, g, b;
};

struct INTEndPntPair {
  INTColor A;
  INTColor B;
};

template <size_t SizeInBytes>
class CBits {
public:
  void SetBit(size_t& uStartBit, uint8_t uValue) {
    size_t uIndex = uStartBit >> 3;
    size_t uBase = uStartBit - (uIndex << 3);
    m_uBits[uIndex] &= ~(1 << uBase);
    m_uBits[uIndex] |= uValue << uBase;
    uStartBit++;
  }
  void SetBits(size_t& uStartBit, size_t uNumBits, uint8_t uValue);

private:
  uint8_t m_uBits[SizeInBytes];
};

class D3DX_BC6H : private CBits<16> {
public:
  enum EField : uint8_t { NA, M, D, RW, RX, RY, RZ, GW, GX, GY, GZ, BW, BX, BY, BZ };

  struct ModeDescriptor {
    EField m_eField;
    uint8_t m_uBit;
  };

  struct ModeInfo {
    uint8_t uMode;
    uint8_t uPartitions;
    bool bTransformed;
    uint8_t uIndexPrec;
    LDRColorA RGBAPrec[2][2];
  };

  struct EncodeParams {
    float fBestErr;
    bool bSigned;
    uint8_t uMode;
    uint8_t uShape;
  };

private:
  void EmitBlock(const EncodeParams* pEP, const INTEndPntPair aEndPts[], const size_t aIndices[]);
};

extern const D3DX_BC6H::ModeDescriptor DirectX_D3DX_BC6H_ms_aDesc[][82];
extern D3DX_BC6H::ModeInfo DirectX_D3DX_BC6H_ms_aInfo[];
extern const uint8_t g_aFixUp[3][64][3];

inline bool IsFixUpOffset(size_t uPartitions, size_t uShape, size_t uOffset) {
  for (size_t p = 0; p <= uPartitions; p++)
    if (uOffset == g_aFixUp[uPartitions][uShape][p])
      return true;
  return false;
}

void D3DX_BC6H::EmitBlock(const EncodeParams* pEP, const INTEndPntPair aEndPts[], const size_t aIndices[]) {
  const uint8_t uRealMode = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].uMode;
  const uint8_t uPartitions = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].uPartitions;
  const uint8_t uIndexPrec = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].uIndexPrec;
  const size_t uHeaderBits = uPartitions > 0 ? 82 : 65;
  const ModeDescriptor* desc = DirectX_D3DX_BC6H_ms_aDesc[pEP->uMode];
  size_t uStartBit = 0;

  while (uStartBit < uHeaderBits) {
    switch (desc[uStartBit].m_eField) {
    case M: SetBit(uStartBit, uint8_t(uRealMode >> desc[uStartBit].m_uBit) & 0x01); break;
    case D: SetBit(uStartBit, uint8_t(pEP->uShape >> desc[uStartBit].m_uBit) & 0x01); break;
    case RW: SetBit(uStartBit, uint8_t(aEndPts[0].A.r >> desc[uStartBit].m_uBit) & 0x01); break;
    case RX: SetBit(uStartBit, uint8_t(aEndPts[0].B.r >> desc[uStartBit].m_uBit) & 0x01); break;
    case RY: SetBit(uStartBit, uint8_t(aEndPts[1].A.r >> desc[uStartBit].m_uBit) & 0x01); break;
    case RZ: SetBit(uStartBit, uint8_t(aEndPts[1].B.r >> desc[uStartBit].m_uBit) & 0x01); break;
    case GW: SetBit(uStartBit, uint8_t(aEndPts[0].A.g >> desc[uStartBit].m_uBit) & 0x01); break;
    case GX: SetBit(uStartBit, uint8_t(aEndPts[0].B.g >> desc[uStartBit].m_uBit) & 0x01); break;
    case GY: SetBit(uStartBit, uint8_t(aEndPts[1].A.g >> desc[uStartBit].m_uBit) & 0x01); break;
    case GZ: SetBit(uStartBit, uint8_t(aEndPts[1].B.g >> desc[uStartBit].m_uBit) & 0x01); break;
    case BW: SetBit(uStartBit, uint8_t(aEndPts[0].A.b >> desc[uStartBit].m_uBit) & 0x01); break;
    case BX: SetBit(uStartBit, uint8_t(aEndPts[0].B.b >> desc[uStartBit].m_uBit) & 0x01); break;
    case BY: SetBit(uStartBit, uint8_t(aEndPts[1].A.b >> desc[uStartBit].m_uBit) & 0x01); break;
    case BZ: SetBit(uStartBit, uint8_t(aEndPts[1].B.b >> desc[uStartBit].m_uBit) & 0x01); break;
    }
  }

  for (size_t i = 0; i < 16; ++i) {
    if (IsFixUpOffset(DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].uPartitions, pEP->uShape, i))
      SetBits(uStartBit, uIndexPrec - 1, static_cast<uint8_t>(aIndices[i]));
    else
      SetBits(uStartBit, uIndexPrec, static_cast<uint8_t>(aIndices[i]));
  }
}

}
}   // namespace ns_DirectX_D3DX_BC6H_EmitBlock

// @f4 0x141d5dff0  bsgraphics/win32/directxtex/BC6HBC7.cpp:1845
namespace ns_DirectX_D3DX_BC6H_RoughMSE {
// src: DirectXTex BC6HBC7.cpp, D3DX_BC6H::RoughMSE.
struct BC6HHdrColor {
    float red, green, blue, alpha;
};
struct BC6HIntegerColor {
    int channels[3];

    void Clamp(int minimum, int maximum) {
        channels[0] = (std::min)(maximum, (std::max)(minimum, channels[0]));
        channels[1] = (std::min)(maximum, (std::max)(minimum, channels[1]));
        channels[2] = (std::min)(maximum, (std::max)(minimum, channels[2]));
    }
};
struct BC6HEndpointPair {
    BC6HIntegerColor a;
    BC6HIntegerColor b;
};
struct BC6HEncodeParams {
    float bestError;
    bool isSigned;
    uint8_t mode;
    uint8_t shape;
    const BC6HHdrColor* hdrPixels;
    BC6HEndpointPair unquantizedEndpoints[32][2];
    BC6HIntegerColor pixels[16];
};
struct BC6HModeInfo {
    uint8_t tag;
    uint8_t partitions;
    bool transformed;
    uint8_t indexPrecision;
    uint8_t colorPrecisions[2][2][4];
};
struct BC6HEncoder;

extern const BC6HModeInfo DirectX_D3DX_BC6H_ms_aInfo[];
extern const uint8_t g_aPartitionTable[3][64][16];
extern void DirectX_OptimizeRGB_BC6HBC7(const BC6HHdrColor*, BC6HHdrColor*, BC6HHdrColor*,
                         uint32_t, size_t, const size_t*) throw();
extern void DirectX_INTColor_Set(BC6HIntegerColor*, const BC6HHdrColor&, bool) throw();
extern float DirectX_D3DX_BC6H_MapColors(const BC6HEncoder*, const BC6HEncodeParams*, size_t,
                         size_t, const size_t*) throw();

float DirectX_D3DX_BC6H_RoughMSE(const BC6HEncoder* encoder, BC6HEncodeParams* pEP) throw()
{
    BC6HEndpointPair* endpoints = pEP->unquantizedEndpoints[pEP->shape];
    const uint8_t partitions = DirectX_D3DX_BC6H_ms_aInfo[pEP->mode].partitions;
    size_t auPixIdx[16];
    float error = 0.0f;

    for (size_t partition = 0; partition <= partitions; ++partition) {
        size_t count = 0;
        for (size_t i = 0; i < 16; ++i) {
            if (g_aPartitionTable[partitions][pEP->shape][i] == partition)
                auPixIdx[count++] = i;
        }

        if (count == 1) {
            const BC6HIntegerColor& pixel = pEP->pixels[auPixIdx[0]];
            endpoints[partition].a = pixel;
            endpoints[partition].b = pixel;
            continue;
        }
        if (count == 2) {
            endpoints[partition].a = pEP->pixels[auPixIdx[0]];
            endpoints[partition].b = pEP->pixels[auPixIdx[1]];
            continue;
        }
        BC6HHdrColor epA, epB;
        DirectX_OptimizeRGB_BC6HBC7(pEP->hdrPixels, &epA, &epB, 4, count, auPixIdx);
        DirectX_INTColor_Set(&endpoints[partition].a, epA, pEP->isSigned);
        DirectX_INTColor_Set(&endpoints[partition].b, epB, pEP->isSigned);
        const int maxColor = 31743;
        if (pEP->isSigned) {
            endpoints[partition].a.Clamp(-maxColor, maxColor);
            endpoints[partition].b.Clamp(-maxColor, maxColor);
        } else {
            endpoints[partition].a.Clamp(0, maxColor);
            endpoints[partition].b.Clamp(0, maxColor);
        }

        error += DirectX_D3DX_BC6H_MapColors(encoder, pEP, partition, count, auPixIdx);
    }
    return error;
}
}   // namespace ns_DirectX_D3DX_BC6H_RoughMSE

// @f4 0x141d5e3a0  bsgraphics/win32/directxtex/BC6HBC7.cpp:1912
namespace ns_DirectX_D3DX_BC7_Decode {

extern const int DirectX_g_aWeights2[4];                 // g_aWeights2
extern const int DirectX_g_aWeights3[8];                 // g_aWeights3
extern const int DirectX_g_aWeights4[16];                // g_aWeights4
extern const uint8_t g_aFixUp[3][64][3];      // g_aFixUp
extern const uint8_t g_aPartitionTable[3][64][16];     // g_aPartitionTable

// src: PC_PDB_2019 0x141d5e3a0
// src: DirectXTex jan2013 BC6HBC7.cpp / BC.h (MIT licence, Microsoft Corporation)

namespace DirectX
{

const size_t BC7_NUM_CHANNELS = 4;
const uint32_t BC67_WEIGHT_MAX = 64;
const uint32_t BC67_WEIGHT_SHIFT = 6;
const uint32_t BC67_WEIGHT_ROUND = 32;

class HDRColorA;

class LDRColorA
{
public:
    uint8_t r, g, b, a;

    LDRColorA() {}
    LDRColorA(uint8_t _r, uint8_t _g, uint8_t _b, uint8_t _a) : r(_r), g(_g), b(_b), a(_a) {}

    const uint8_t& operator [] (size_t uElement) const
    {
        switch(uElement)
        {
        case 0: return r;
        case 1: return g;
        case 2: return b;
        case 3: return a;
        default: return r;
        }
    }

    uint8_t& operator [] (size_t uElement)
    {
        switch(uElement)
        {
        case 0: return r;
        case 1: return g;
        case 2: return b;
        case 3: return a;
        default: return r;
        }
    }

    static void InterpolateRGB(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wcprec, LDRColorA& out)
    {
        const int* aWeights = nullptr;
        switch(wcprec)
        {
        case 2: aWeights = DirectX_g_aWeights2; break;
        case 3: aWeights = DirectX_g_aWeights3; break;
        case 4: aWeights = DirectX_g_aWeights4; break;
        default: out.r = out.g = out.b = 0; return;
        }
        out.r = uint8_t((uint32_t(c0.r) * uint32_t(BC67_WEIGHT_MAX - aWeights[wc]) + uint32_t(c1.r) * uint32_t(aWeights[wc]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
        out.g = uint8_t((uint32_t(c0.g) * uint32_t(BC67_WEIGHT_MAX - aWeights[wc]) + uint32_t(c1.g) * uint32_t(aWeights[wc]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
        out.b = uint8_t((uint32_t(c0.b) * uint32_t(BC67_WEIGHT_MAX - aWeights[wc]) + uint32_t(c1.b) * uint32_t(aWeights[wc]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
    }

    static void InterpolateA(const LDRColorA& c0, const LDRColorA& c1, size_t wa, size_t waprec, LDRColorA& out)
    {
        const int* aWeights = nullptr;
        switch(waprec)
        {
        case 2: aWeights = DirectX_g_aWeights2; break;
        case 3: aWeights = DirectX_g_aWeights3; break;
        case 4: aWeights = DirectX_g_aWeights4; break;
        default: out.a = 0; return;
        }
        out.a = uint8_t((uint32_t(c0.a) * uint32_t(BC67_WEIGHT_MAX - aWeights[wa]) + uint32_t(c1.a) * uint32_t(aWeights[wa]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
    }

    static void Interpolate(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wa, size_t wcprec, size_t waprec, LDRColorA& out)
    {
        InterpolateRGB(c0, c1, wc, wcprec, out);
        InterpolateA(c0, c1, wa, waprec, out);
    }
};

class HDRColorA
{
public:
    float r, g, b, a;

    HDRColorA() {}
    HDRColorA(float _r, float _g, float _b, float _a) : r(_r), g(_g), b(_b), a(_a) {}
    HDRColorA(const HDRColorA& c) : r(c.r), g(c.g), b(c.b), a(c.a) {}
    HDRColorA(const LDRColorA& c)
    {
        r = float(c.r) * (1.0f/255.0f);
        g = float(c.g) * (1.0f/255.0f);
        b = float(c.b) * (1.0f/255.0f);
        a = float(c.a) * (1.0f/255.0f);
    }
};

struct LDREndPntPair
{
    LDRColorA A;
    LDRColorA B;
};

struct BC7ModeInfo
{
    uint8_t uPartitions;
    uint8_t uPartitionBits;
    uint8_t uPBits;
    uint8_t uRotationBits;
    uint8_t uIndexModeBits;
    uint8_t uIndexPrec;
    uint8_t uIndexPrec2;
    LDRColorA RGBAPrec;
    LDRColorA RGBAPrecWithP;
};

template< size_t SizeInBytes >
class CBits
{
public:
    uint8_t GetBit(size_t& uStartBit) const
    {
        size_t uIndex = uStartBit >> 3;
        uint8_t ret = (m_uBits[uIndex] >> (uStartBit - (uIndex << 3))) & 0x01;
        uStartBit++;
        return ret;
    }

    uint8_t GetBits(size_t& uStartBit, size_t uNumBits) const
    {
        if(uNumBits == 0) return 0;
        uint8_t ret;
        size_t uIndex = uStartBit >> 3;
        size_t uBase = uStartBit - (uIndex << 3);
        if(uBase + uNumBits > 8)
        {
            size_t uFirstIndexBits = 8 - uBase;
            size_t uNextIndexBits = uNumBits - uFirstIndexBits;
            ret = (m_uBits[uIndex] >> uBase) | ((m_uBits[uIndex+1] & ((1 << uNextIndexBits) - 1)) << uFirstIndexBits);
        }
        else
        {
            ret = (m_uBits[uIndex] >> uBase) & ((1 << uNumBits) - 1);
        }
        uStartBit += uNumBits;
        return ret;
    }

    void SetBit(size_t& uStartBit, uint8_t uValue)
    {
        size_t uIndex = uStartBit >> 3;
        size_t uBase = uStartBit - (uIndex << 3);
        m_uBits[uIndex] &= ~(1 << uBase);
        m_uBits[uIndex] |= uValue << uBase;
        uStartBit++;
    }

    void SetBits(size_t& uStartBit, size_t uNumBits, uint8_t uValue)
    {
        if(uNumBits == 0)
            return;
        size_t uIndex = uStartBit >> 3;
        size_t uBase = uStartBit - (uIndex << 3);
        if(uBase + uNumBits > 8)
        {
            size_t uFirstIndexBits = 8 - uBase;
            size_t uNextIndexBits = uNumBits - uFirstIndexBits;
            m_uBits[uIndex] &= ~(((1 << uFirstIndexBits) - 1) << uBase);
            m_uBits[uIndex] |= uValue << uBase;
            m_uBits[uIndex+1] &= ~((1 << uNextIndexBits) - 1);
            m_uBits[uIndex+1] |= uValue >> uFirstIndexBits;
        }
        else
        {
            m_uBits[uIndex] &= ~(((1 << uNumBits) - 1) << uBase);
            m_uBits[uIndex] |= uValue << uBase;
        }
        uStartBit += uNumBits;
    }

private:
    uint8_t m_uBits[ SizeInBytes ];
};

template< class T >
inline static void Swap( T& a, T& b )
{
    T temp = a;
    a = b;
    b = temp;
}

inline static bool IsFixUpOffset(size_t uPartitions, size_t uShape, size_t uOffset)
{
    for(size_t p = 0; p <= uPartitions; p++)
    {
        if(uOffset == g_aFixUp[uPartitions][uShape][p])
        {
            return true;
        }
    }
    return false;
}

inline static void FillWithErrorColors( HDRColorA* pOut )
{
    for(size_t i = 0; i < 16; ++i)
    {
        pOut[i] = HDRColorA(0.0f, 0.0f, 0.0f, 1.0f);
    }
}

class D3DX_BC7 : private CBits< 16 >
{
public:
    void Decode(HDRColorA* pOut) const;

private:
    struct EncodeParams
    {
        uint8_t uMode;
        LDREndPntPair aEndPts[64][3];
        LDRColorA aLDRPixels[16];
        const HDRColorA* const aHDRPixels;
    };

    static uint8_t Unquantize(uint8_t comp, size_t uPrec)
    {
        comp = comp << (8 - uPrec);
        return comp | (comp >> uPrec);
    }

    static LDRColorA Unquantize(const LDRColorA& c, const LDRColorA& RGBAPrec)
    {
        LDRColorA q;
        q.r = Unquantize(c.r, RGBAPrec.r);
        q.g = Unquantize(c.g, RGBAPrec.g);
        q.b = Unquantize(c.b, RGBAPrec.b);
        q.a = RGBAPrec.a > 0 ? Unquantize(c.a, RGBAPrec.a) : 255;
        return q;
    }

    void EmitBlock(const EncodeParams* pEP, size_t uShape, size_t uRotation, size_t uIndexMode, const LDREndPntPair aEndPts[], const size_t aIndex[], const size_t aIndex2[]);
};

}

extern const DirectX::BC7ModeInfo DirectX_D3DX_BC7_ms_aInfo[];   // ms_aInfo

namespace DirectX
{
void D3DX_BC7::Decode(HDRColorA* pOut) const
{

    size_t uFirst = 0;
    while(uFirst < 128 && !GetBit(uFirst)) {}
    uint8_t uMode = uint8_t(uFirst - 1);

    if(uMode < 8)
    {
        const uint8_t uPartitions = DirectX_D3DX_BC7_ms_aInfo[uMode].uPartitions;

        const uint8_t uNumEndPts = (uPartitions + 1) << 1;
        const uint8_t uIndexPrec = DirectX_D3DX_BC7_ms_aInfo[uMode].uIndexPrec;
        const uint8_t uIndexPrec2 = DirectX_D3DX_BC7_ms_aInfo[uMode].uIndexPrec2;
        size_t i;
        size_t uStartBit = uMode + 1;
        uint8_t P[6];
        uint8_t uShape = GetBits(uStartBit, DirectX_D3DX_BC7_ms_aInfo[uMode].uPartitionBits);

        uint8_t uRotation = GetBits(uStartBit, DirectX_D3DX_BC7_ms_aInfo[uMode].uRotationBits);

        uint8_t uIndexMode = GetBits(uStartBit, DirectX_D3DX_BC7_ms_aInfo[uMode].uIndexModeBits);

        LDRColorA c[3 << 1];
        const LDRColorA RGBAPrec = DirectX_D3DX_BC7_ms_aInfo[uMode].RGBAPrec;
        const LDRColorA RGBAPrecWithP = DirectX_D3DX_BC7_ms_aInfo[uMode].RGBAPrecWithP;

        // Red channel
        for(i = 0; i < uNumEndPts; i++)
        {
            if ( uStartBit + RGBAPrec.r > 128 )
            {
                FillWithErrorColors( pOut );
                return;
            }

            c[i].r = GetBits(uStartBit, RGBAPrec.r);
        }

        // Green channel
        for(i = 0; i < uNumEndPts; i++)
        {
            if ( uStartBit + RGBAPrec.g > 128 )
            {
                FillWithErrorColors( pOut );
                return;
            }

             c[i].g = GetBits(uStartBit, RGBAPrec.g);
        }

        // Blue channel
        for(i = 0; i < uNumEndPts; i++)
        {
            if ( uStartBit + RGBAPrec.b > 128 )
            {
                FillWithErrorColors( pOut );
                return;
            }

            c[i].b = GetBits(uStartBit, RGBAPrec.b);
        }

        // Alpha channel
        for(i = 0; i < uNumEndPts; i++)
        {
            if ( uStartBit + RGBAPrec.a > 128 )
            {
                FillWithErrorColors( pOut );
                return;
            }

            c[i].a = RGBAPrec.a ? GetBits(uStartBit, RGBAPrec.a) : 255;
        }

        // P-bits
        for(i = 0; i < DirectX_D3DX_BC7_ms_aInfo[uMode].uPBits; i++)
        {
            if ( uStartBit > 127 )
            {
                FillWithErrorColors( pOut );
                return;
            }

            P[i] = GetBit(uStartBit);
        }

        if(DirectX_D3DX_BC7_ms_aInfo[uMode].uPBits)
        {
            for(i = 0; i < uNumEndPts; i++)
            {
                size_t pi = i * DirectX_D3DX_BC7_ms_aInfo[uMode].uPBits / uNumEndPts;
                for(uint8_t ch = 0; ch < BC7_NUM_CHANNELS; ch++)
                {
                    if(RGBAPrec[ch] != RGBAPrecWithP[ch])
                    {
                        c[i][ch] = (c[i][ch] << 1) | P[pi];
                    }
                }
            }
        }

        for(i = 0; i < uNumEndPts; i++)
        {
            c[i] = Unquantize(c[i], RGBAPrecWithP);
        }

        uint8_t w1[16], w2[16];

        // read color indices
        for(i = 0; i < 16; i++)
        {
            size_t uNumBits = IsFixUpOffset(DirectX_D3DX_BC7_ms_aInfo[uMode].uPartitions, uShape, i) ? uIndexPrec - 1 : uIndexPrec;
            if ( uStartBit + uNumBits > 128 )
            {
                FillWithErrorColors( pOut );
                return;
            }
            w1[i] = GetBits(uStartBit, uNumBits);
        }

        // read alpha indices
        if(uIndexPrec2)
        {
            for(i = 0; i < 16; i++)
            {
                size_t uNumBits = i ? uIndexPrec2 : uIndexPrec2 - 1;
                if ( uStartBit + uNumBits > 128 )
                {
                    FillWithErrorColors( pOut );
                    return;
                }
                w2[i] = GetBits(uStartBit, uNumBits );
            }
        }

        for(i = 0; i < 16; ++i)
        {
            uint8_t uRegion = g_aPartitionTable[uPartitions][uShape][i];
            LDRColorA outPixel;
            if(uIndexPrec2 == 0)
            {
                LDRColorA::Interpolate(c[uRegion << 1], c[(uRegion << 1) + 1], w1[i], w1[i], uIndexPrec, uIndexPrec, outPixel);
            }
            else
            {
                if(uIndexMode == 0)
                {
                    LDRColorA::Interpolate(c[uRegion << 1], c[(uRegion << 1) + 1], w1[i], w2[i], uIndexPrec, uIndexPrec2, outPixel);
                }
                else
                {
                    LDRColorA::Interpolate(c[uRegion << 1], c[(uRegion << 1) + 1], w2[i], w1[i], uIndexPrec2, uIndexPrec, outPixel);
                }
            }

            switch(uRotation)
            {
            case 1: Swap(outPixel.r, outPixel.a); break;
            case 2: Swap(outPixel.g, outPixel.a); break;
            case 3: Swap(outPixel.b, outPixel.a); break;
            }

            pOut[i] = HDRColorA(outPixel);
        }
    }
    else
    {
        FillWithErrorColors( pOut );
    }
}

}
}   // namespace ns_DirectX_D3DX_BC7_Decode

// @f4 0x141d5fa70  bsgraphics/win32/directxtex/BC6HBC7.cpp:2202
namespace ns_DirectX_D3DX_BC7_GeneratePaletteQuantized {
namespace DirectX {

extern "C" {
    extern const int DirectX_g_aWeights2[4];
    extern const int DirectX_g_aWeights3[8];
    extern const int DirectX_g_aWeights4[16];
}

class LDRColorA {
public:
    uint8_t r, g, b, a;

    LDRColorA() {}

    static __forceinline void InterpolateRGB(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wcprec, LDRColorA& out) {
        const int* aWeights = 0;
        switch (wcprec) {
        case 2: aWeights = DirectX_g_aWeights2; break;
        case 3: aWeights = DirectX_g_aWeights3; break;
        case 4: aWeights = DirectX_g_aWeights4; break;
        default:
            out.r = out.g = out.b = 0;
            return;
        }
        out.r = static_cast<uint8_t>((static_cast<uint32_t>(c0.r) * static_cast<uint32_t>(64 - aWeights[wc]) + static_cast<uint32_t>(c1.r) * static_cast<uint32_t>(aWeights[wc]) + 32) >> 6);
        out.g = static_cast<uint8_t>((static_cast<uint32_t>(c0.g) * static_cast<uint32_t>(64 - aWeights[wc]) + static_cast<uint32_t>(c1.g) * static_cast<uint32_t>(aWeights[wc]) + 32) >> 6);
        out.b = static_cast<uint8_t>((static_cast<uint32_t>(c0.b) * static_cast<uint32_t>(64 - aWeights[wc]) + static_cast<uint32_t>(c1.b) * static_cast<uint32_t>(aWeights[wc]) + 32) >> 6);
    }

    static __forceinline void InterpolateA(const LDRColorA& c0, const LDRColorA& c1, size_t wa, size_t waprec, LDRColorA& out) {
        const int* aWeights = 0;
        switch (waprec) {
        case 2: aWeights = DirectX_g_aWeights2; break;
        case 3: aWeights = DirectX_g_aWeights3; break;
        case 4: aWeights = DirectX_g_aWeights4; break;
        default:
            out.a = 0;
            return;
        }
        out.a = static_cast<uint8_t>((static_cast<uint32_t>(c0.a) * static_cast<uint32_t>(64 - aWeights[wa]) + static_cast<uint32_t>(c1.a) * static_cast<uint32_t>(aWeights[wa]) + 32) >> 6);
    }
};

struct LDREndPntPair {
    LDRColorA A;
    LDRColorA B;
};

struct BC7ModeInfo {
    uint8_t uPartitions;
    uint8_t uPartitionBits;
    uint8_t uPBits;
    uint8_t uRotationBits;
    uint8_t uIndexModeBits;
    uint8_t uIndexPrec;
    uint8_t uIndexPrec2;
    LDRColorA RGBAPrec;
    LDRColorA RGBAPrecWithP;
};

extern "C" {
    extern const BC7ModeInfo DirectX_D3DX_BC7_ms_aInfo[8];
}

// src: PC_PDB_2019 0x141d5fa70
class D3DX_BC7 {
public:
    struct EncodeParams {
        uint8_t uMode;
    };

private:
    static LDRColorA Unquantize(const LDRColorA& c, const LDRColorA& RGBAPrec);
    void GeneratePaletteQuantized(const EncodeParams* pEP, size_t uIndexMode, const LDREndPntPair& endPts, LDRColorA aPalette[]) const;
};

// src: PC_PDB_2019 0x141d5fa70
void D3DX_BC7::GeneratePaletteQuantized(const EncodeParams* pEP, size_t uIndexMode, const LDREndPntPair& endPts, LDRColorA aPalette[]) const {
    const size_t uMode = pEP->uMode;
    size_t uIndexPrec = uIndexMode ? DirectX_D3DX_BC7_ms_aInfo[uMode].uIndexPrec2 : DirectX_D3DX_BC7_ms_aInfo[uMode].uIndexPrec;
    size_t uIndexPrec2 = uIndexMode ? DirectX_D3DX_BC7_ms_aInfo[uMode].uIndexPrec : DirectX_D3DX_BC7_ms_aInfo[uMode].uIndexPrec2;
    size_t uNumIndices = static_cast<size_t>(1 << uIndexPrec);
    size_t uNumIndices2 = static_cast<size_t>(1 << uIndexPrec2);

    LDRColorA a = Unquantize(endPts.A, DirectX_D3DX_BC7_ms_aInfo[uMode].RGBAPrecWithP);
    LDRColorA b = Unquantize(endPts.B, DirectX_D3DX_BC7_ms_aInfo[uMode].RGBAPrecWithP);

    if (uIndexPrec2 == 0) {
        for (size_t i = 0; i < uNumIndices; ++i) {
            LDRColorA::InterpolateRGB(a, b, i, uIndexPrec, aPalette[i]);
            LDRColorA::InterpolateA(a, b, i, uIndexPrec, aPalette[i]);
        }
    } else {
        for (size_t i = 0; i < uNumIndices; ++i) {
            LDRColorA::InterpolateRGB(a, b, i, uIndexPrec, aPalette[i]);
        }
        for (size_t i = 0; i < uNumIndices2; ++i) {
            LDRColorA::InterpolateA(a, b, i, uIndexPrec2, aPalette[i]);
        }
    }
}

} // namespace DirectX
}   // namespace ns_DirectX_D3DX_BC7_GeneratePaletteQuantized

// @f4 0x141d5fe30  bsgraphics/win32/directxtex/BC6HBC7.cpp:2231
namespace ns_DirectX_D3DX_BC7_PerturbOne {
// src: DirectXTex BC6HBC7.cpp, D3DX_BC7::PerturbOne.
struct BC7Color {
    uint8_t r, g, b, a;

    const uint8_t& operator[](size_t channel) const {
        switch (channel) {
        case 0: return r;
        case 1: return g;
        case 2: return b;
        case 3: return a;
        default: return r;
        }
    }

    uint8_t& operator[](size_t channel) {
        switch (channel) {
        case 0: return r;
        case 1: return g;
        case 2: return b;
        case 3: return a;
        default: return r;
        }
    }
};
struct BC7EndpointPair {
    BC7Color a, b;
};
struct BC7EncodeParams {
    uint8_t mode;
};
struct BC7ModePrecision {
    BC7Color withParity;
    uint8_t otherModeFields[11];
};
struct BC7Encoder;

extern const BC7ModePrecision DirectX_D3DX_BC7_ms_aInfo_0_RGBAPrecWithP_r[];
float DirectX_D3DX_BC7_MapColors(const BC7Encoder*, const BC7EncodeParams*, const BC7Color*,
                    size_t, size_t, const BC7EndpointPair&, float) throw();

float DirectX_D3DX_BC7_PerturbOne(const BC7Encoder* encoder, const BC7EncodeParams* pEP,
                    const BC7Color* aColors, size_t np, size_t uIndexMode, size_t channel,
                    const BC7EndpointPair& oldEndPts, BC7EndpointPair& newEndPts,
                    float fOldErr, uint8_t do_b) throw()
{
    const int precision = DirectX_D3DX_BC7_ms_aInfo_0_RGBAPrecWithP_r[pEP->mode].withParity[channel];
    newEndPts = oldEndPts;
    BC7EndpointPair trial(newEndPts);
    float minimumError = fOldErr;
    uint8_t* const resultChannel = do_b ? &newEndPts.b[channel] : &newEndPts.a[channel];
    uint8_t* const trialChannel = do_b ? &trial.b[channel] : &trial.a[channel];

    for (int step = 1 << (precision - 1); step; step >>= 1) {
        bool improved = false;
        int bestStep = 0;
        for (int sign = -1; sign <= 1; sign += 2) {
            const int updated = int(*resultChannel) + sign * step;
            if (updated < 0 || updated >= (1 << precision))
                continue;
            *trialChannel = static_cast<uint8_t>(updated);
            const float error = DirectX_D3DX_BC7_MapColors(encoder, pEP, aColors, np,
                                               uIndexMode, trial, minimumError);
            if (!(error >= minimumError)) {
                improved = true;
                minimumError = error;
                bestStep = sign * step;
            }
        }
        if (improved)
            *resultChannel = static_cast<uint8_t>(int(*resultChannel) + bestStep);
    }
    return minimumError;
}
}   // namespace ns_DirectX_D3DX_BC7_PerturbOne

// @f4 0x141d60a20  bsgraphics/win32/directxtex/BC6HBC7.cpp:2429
namespace ns_DirectX_D3DX_BC7_AssignIndices {
namespace DirectX {

class LDRColorA {
public:
    uint8_t r, g, b, a;
    LDRColorA() {}
};

struct LDREndPntPair {
    LDRColorA A;
    LDRColorA B;
};

struct BC7ModeInfo {
    uint8_t uPartitions;
    uint8_t uPartitionBits;
    uint8_t uPBits;
    uint8_t uRotationBits;
    uint8_t uIndexModeBits;
    uint8_t uIndexPrec;
    uint8_t uIndexPrec2;
    LDRColorA RGBAPrec;
    LDRColorA RGBAPrecWithP;
};

extern "C" {
    extern const BC7ModeInfo DirectX_D3DX_BC7_ms_aInfo[8];
    extern const uint8_t g_aPartitionTable[3][64][16];
    extern const uint8_t g_aFixUp[3][64][3];
    float DirectX_ComputeError(const LDRColorA& pixel, const LDRColorA aPalette[], uint8_t uIndexPrec, uint8_t uIndexPrec2, size_t* pBestIndex, size_t* pBestIndex2);
}

// src: PC_PDB_2019 0x141d60a20
class D3DX_BC7 {
public:
    struct EncodeParams {
        uint8_t uMode;
        uint8_t m_hdrData[0x600];
        LDRColorA aLDRPixels[16];
    };

private:
    void GeneratePaletteQuantized(const EncodeParams* pEP, size_t uIndexMode, const LDREndPntPair& endPts, LDRColorA aPalette[]) const;
    void AssignIndices(const EncodeParams* pEP, size_t uShape, size_t uIndexMode, LDREndPntPair endPts[], size_t aIndices[], size_t aIndices2[], float afTotErr[]) const;
};

// src: PC_PDB_2019 0x141d60a20
void D3DX_BC7::AssignIndices(const EncodeParams* pEP, size_t uShape, size_t uIndexMode, LDREndPntPair endPts[], size_t aIndices[], size_t aIndices2[], float afTotErr[]) const {
    const size_t uMode = pEP->uMode;
    uint8_t uPartitions = DirectX_D3DX_BC7_ms_aInfo[uMode].uPartitions;
    uint8_t uIndexPrec = uIndexMode ? DirectX_D3DX_BC7_ms_aInfo[uMode].uIndexPrec2 : DirectX_D3DX_BC7_ms_aInfo[uMode].uIndexPrec;
    uint8_t uIndexPrec2 = uIndexMode ? DirectX_D3DX_BC7_ms_aInfo[uMode].uIndexPrec : DirectX_D3DX_BC7_ms_aInfo[uMode].uIndexPrec2;
    uint8_t uNumIndices = static_cast<uint8_t>(1 << uIndexPrec);
    uint8_t uNumIndices2 = static_cast<uint8_t>(1 << uIndexPrec2);
    uint8_t uMostSignificantBit = uNumIndices >> 1;
    uint8_t uMostSignificantBit2 = uNumIndices2 >> 1;

    LDRColorA aPalette[3][16];
    for (size_t p = 0; p <= uPartitions; ++p) {
        GeneratePaletteQuantized(pEP, uIndexMode, endPts[p], aPalette[p]);
        afTotErr[p] = 0.0f;
    }

    for (size_t i = 0; i < 16; ++i) {
        size_t p = g_aPartitionTable[uPartitions][uShape][i];
        afTotErr[p] += DirectX_ComputeError(pEP->aLDRPixels[i], aPalette[p], uIndexPrec, uIndexPrec2, &aIndices[i], &aIndices2[i]);
    }

    if (uIndexPrec2 == 0) {
        for (size_t p = 0; p <= uPartitions; ++p) {
            if (aIndices[g_aFixUp[uPartitions][uShape][p]] & uMostSignificantBit) {
                std::swap(endPts[p].A, endPts[p].B);
                for (size_t i = 0; i < 16; ++i) {
                    if (g_aPartitionTable[uPartitions][uShape][i] == p) {
                        aIndices[i] = static_cast<size_t>(uNumIndices - 1) - aIndices[i];
                    }
                }
            }
        }
    } else {
        for (size_t p = 0; p <= uPartitions; ++p) {
            if (aIndices[g_aFixUp[uPartitions][uShape][p]] & uMostSignificantBit) {
                std::swap(endPts[p].A.r, endPts[p].B.r);
                std::swap(endPts[p].A.g, endPts[p].B.g);
                std::swap(endPts[p].A.b, endPts[p].B.b);
                for (size_t i = 0; i < 16; ++i) {
                    if (g_aPartitionTable[uPartitions][uShape][i] == p) {
                        aIndices[i] = static_cast<size_t>(uNumIndices - 1) - aIndices[i];
                    }
                }
            }
            if (aIndices2[0] & uMostSignificantBit2) {
                std::swap(endPts[p].A.a, endPts[p].B.a);
                for (size_t i = 0; i < 16; ++i) {
                    aIndices2[i] = static_cast<size_t>(uNumIndices2 - 1) - aIndices2[i];
                }
            }
        }
    }
}

} // namespace DirectX
}   // namespace ns_DirectX_D3DX_BC7_AssignIndices

// @f4 0x141d60d80  bsgraphics/win32/directxtex/BC6HBC7.cpp:2508
namespace ns_DirectX_D3DX_BC7_EmitBlock {
extern const int DirectX_g_aWeights2[4];                 // g_aWeights2
extern const int DirectX_g_aWeights3[8];                 // g_aWeights3
extern const int DirectX_g_aWeights4[16];                // g_aWeights4
extern const uint8_t g_aFixUp[3][64][3];      // g_aFixUp
extern const uint8_t g_aPartitionTable[3][64][16];     // g_aPartitionTable

// src: PC_PDB_2019 0x141d60d80
// src: DirectXTex jan2013 BC6HBC7.cpp / BC.h (MIT licence, Microsoft Corporation)

namespace DirectX
{

const size_t BC7_NUM_CHANNELS = 4;
const uint32_t BC67_WEIGHT_MAX = 64;
const uint32_t BC67_WEIGHT_SHIFT = 6;
const uint32_t BC67_WEIGHT_ROUND = 32;

class HDRColorA;

class LDRColorA
{
public:
    uint8_t r, g, b, a;

    LDRColorA() {}
    LDRColorA(uint8_t _r, uint8_t _g, uint8_t _b, uint8_t _a) : r(_r), g(_g), b(_b), a(_a) {}

    const uint8_t& operator [] (size_t uElement) const
    {
        switch(uElement)
        {
        case 0: return r;
        case 1: return g;
        case 2: return b;
        case 3: return a;
        default: return r;
        }
    }

    uint8_t& operator [] (size_t uElement)
    {
        switch(uElement)
        {
        case 0: return r;
        case 1: return g;
        case 2: return b;
        case 3: return a;
        default: return r;
        }
    }

    static void InterpolateRGB(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wcprec, LDRColorA& out)
    {
        const int* aWeights = nullptr;
        switch(wcprec)
        {
        case 2: aWeights = DirectX_g_aWeights2; break;
        case 3: aWeights = DirectX_g_aWeights3; break;
        case 4: aWeights = DirectX_g_aWeights4; break;
        default: out.r = out.g = out.b = 0; return;
        }
        out.r = uint8_t((uint32_t(c0.r) * uint32_t(BC67_WEIGHT_MAX - aWeights[wc]) + uint32_t(c1.r) * uint32_t(aWeights[wc]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
        out.g = uint8_t((uint32_t(c0.g) * uint32_t(BC67_WEIGHT_MAX - aWeights[wc]) + uint32_t(c1.g) * uint32_t(aWeights[wc]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
        out.b = uint8_t((uint32_t(c0.b) * uint32_t(BC67_WEIGHT_MAX - aWeights[wc]) + uint32_t(c1.b) * uint32_t(aWeights[wc]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
    }

    static void InterpolateA(const LDRColorA& c0, const LDRColorA& c1, size_t wa, size_t waprec, LDRColorA& out)
    {
        const int* aWeights = nullptr;
        switch(waprec)
        {
        case 2: aWeights = DirectX_g_aWeights2; break;
        case 3: aWeights = DirectX_g_aWeights3; break;
        case 4: aWeights = DirectX_g_aWeights4; break;
        default: out.a = 0; return;
        }
        out.a = uint8_t((uint32_t(c0.a) * uint32_t(BC67_WEIGHT_MAX - aWeights[wa]) + uint32_t(c1.a) * uint32_t(aWeights[wa]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
    }

    static void Interpolate(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wa, size_t wcprec, size_t waprec, LDRColorA& out)
    {
        InterpolateRGB(c0, c1, wc, wcprec, out);
        InterpolateA(c0, c1, wa, waprec, out);
    }
};

class HDRColorA
{
public:
    float r, g, b, a;

    HDRColorA() {}
    HDRColorA(float _r, float _g, float _b, float _a) : r(_r), g(_g), b(_b), a(_a) {}
    HDRColorA(const HDRColorA& c) : r(c.r), g(c.g), b(c.b), a(c.a) {}
    HDRColorA(const LDRColorA& c)
    {
        r = float(c.r) * (1.0f/255.0f);
        g = float(c.g) * (1.0f/255.0f);
        b = float(c.b) * (1.0f/255.0f);
        a = float(c.a) * (1.0f/255.0f);
    }
};

struct LDREndPntPair
{
    LDRColorA A;
    LDRColorA B;
};

struct BC7ModeInfo
{
    uint8_t uPartitions;
    uint8_t uPartitionBits;
    uint8_t uPBits;
    uint8_t uRotationBits;
    uint8_t uIndexModeBits;
    uint8_t uIndexPrec;
    uint8_t uIndexPrec2;
    LDRColorA RGBAPrec;
    LDRColorA RGBAPrecWithP;
};

template< size_t SizeInBytes >
class CBits
{
public:
    uint8_t GetBit(size_t& uStartBit) const
    {
        size_t uIndex = uStartBit >> 3;
        uint8_t ret = (m_uBits[uIndex] >> (uStartBit - (uIndex << 3))) & 0x01;
        uStartBit++;
        return ret;
    }

    uint8_t GetBits(size_t& uStartBit, size_t uNumBits) const
    {
        if(uNumBits == 0) return 0;
        uint8_t ret;
        size_t uIndex = uStartBit >> 3;
        size_t uBase = uStartBit - (uIndex << 3);
        if(uBase + uNumBits > 8)
        {
            size_t uFirstIndexBits = 8 - uBase;
            size_t uNextIndexBits = uNumBits - uFirstIndexBits;
            ret = (m_uBits[uIndex] >> uBase) | ((m_uBits[uIndex+1] & ((1 << uNextIndexBits) - 1)) << uFirstIndexBits);
        }
        else
        {
            ret = (m_uBits[uIndex] >> uBase) & ((1 << uNumBits) - 1);
        }
        uStartBit += uNumBits;
        return ret;
    }

    void SetBit(size_t& uStartBit, uint8_t uValue)
    {
        size_t uIndex = uStartBit >> 3;
        size_t uBase = uStartBit - (uIndex << 3);
        m_uBits[uIndex] &= ~(1 << uBase);
        m_uBits[uIndex] |= uValue << uBase;
        uStartBit++;
    }

    void SetBits(size_t& uStartBit, size_t uNumBits, uint8_t uValue)
    {
        if(uNumBits == 0)
            return;
        size_t uIndex = uStartBit >> 3;
        size_t uBase = uStartBit - (uIndex << 3);
        if(uBase + uNumBits > 8)
        {
            size_t uFirstIndexBits = 8 - uBase;
            size_t uNextIndexBits = uNumBits - uFirstIndexBits;
            m_uBits[uIndex] &= ~(((1 << uFirstIndexBits) - 1) << uBase);
            m_uBits[uIndex] |= uValue << uBase;
            m_uBits[uIndex+1] &= ~((1 << uNextIndexBits) - 1);
            m_uBits[uIndex+1] |= uValue >> uFirstIndexBits;
        }
        else
        {
            m_uBits[uIndex] &= ~(((1 << uNumBits) - 1) << uBase);
            m_uBits[uIndex] |= uValue << uBase;
        }
        uStartBit += uNumBits;
    }

private:
    uint8_t m_uBits[ SizeInBytes ];
};

template< class T >
inline static void Swap( T& a, T& b )
{
    T temp = a;
    a = b;
    b = temp;
}

inline static bool IsFixUpOffset(size_t uPartitions, size_t uShape, size_t uOffset)
{
    for(size_t p = 0; p <= uPartitions; p++)
    {
        if(uOffset == g_aFixUp[uPartitions][uShape][p])
        {
            return true;
        }
    }
    return false;
}

inline static void FillWithErrorColors( HDRColorA* pOut )
{
    for(size_t i = 0; i < 16; ++i)
    {
        pOut[i] = HDRColorA(0.0f, 0.0f, 0.0f, 1.0f);
    }
}

class D3DX_BC7 : private CBits< 16 >
{
public:
    void Decode(HDRColorA* pOut) const;

private:
    struct EncodeParams
    {
        uint8_t uMode;
        LDREndPntPair aEndPts[64][3];
        LDRColorA aLDRPixels[16];
        const HDRColorA* const aHDRPixels;
    };

    static uint8_t Unquantize(uint8_t comp, size_t uPrec)
    {
        comp = comp << (8 - uPrec);
        return comp | (comp >> uPrec);
    }

    static LDRColorA Unquantize(const LDRColorA& c, const LDRColorA& RGBAPrec)
    {
        LDRColorA q;
        q.r = Unquantize(c.r, RGBAPrec.r);
        q.g = Unquantize(c.g, RGBAPrec.g);
        q.b = Unquantize(c.b, RGBAPrec.b);
        q.a = RGBAPrec.a > 0 ? Unquantize(c.a, RGBAPrec.a) : 255;
        return q;
    }

    void EmitBlock(const EncodeParams* pEP, size_t uShape, size_t uRotation, size_t uIndexMode, const LDREndPntPair aEndPts[], const size_t aIndex[], const size_t aIndex2[]);
};

}

extern const DirectX::BC7ModeInfo DirectX_D3DX_BC7_ms_aInfo[];   // ms_aInfo

namespace DirectX
{
void D3DX_BC7::EmitBlock(const EncodeParams* pEP, size_t uShape, size_t uRotation, size_t uIndexMode, const LDREndPntPair aEndPts[], const size_t aIndex[], const size_t aIndex2[])
{
    const uint8_t uPartitions = DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].uPartitions;

    const size_t uPBits = DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].uPBits;
    const size_t uIndexPrec = DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].uIndexPrec;
    const size_t uIndexPrec2 = DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].uIndexPrec2;
    const LDRColorA RGBAPrec = DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].RGBAPrec;
    const LDRColorA RGBAPrecWithP = DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].RGBAPrecWithP;
    size_t i;
    size_t uStartBit = 0;
    SetBits(uStartBit, pEP->uMode, 0);
    SetBits(uStartBit, 1, 1);
    SetBits(uStartBit, DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].uRotationBits, static_cast<uint8_t>( uRotation ));
    SetBits(uStartBit, DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].uIndexModeBits, static_cast<uint8_t>( uIndexMode ));
    SetBits(uStartBit, DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].uPartitionBits, static_cast<uint8_t>( uShape ));

    if(uPBits)
    {
        const size_t uNumEP = (1 + uPartitions) << 1;
        uint8_t aPVote[3 << 1] = {0,0,0,0,0,0};
        uint8_t aCount[3 << 1] = {0,0,0,0,0,0};
        for(uint8_t ch = 0; ch < BC7_NUM_CHANNELS; ch++)
        {
            uint8_t ep = 0;
            for(i = 0; i <= uPartitions; i++)
            {
                if(RGBAPrec[ch] == RGBAPrecWithP[ch])
                {
                    SetBits(uStartBit, RGBAPrec[ch], aEndPts[i].A[ch]);
                    SetBits(uStartBit, RGBAPrec[ch], aEndPts[i].B[ch]);
                }
                else
                {
                    SetBits(uStartBit, RGBAPrec[ch], aEndPts[i].A[ch] >> 1);
                    SetBits(uStartBit, RGBAPrec[ch], aEndPts[i].B[ch] >> 1);
                    size_t idx = ep++ * uPBits / uNumEP;
                    aPVote[idx] += aEndPts[i].A[ch] & 0x01;
                    aCount[idx]++;
                    idx = ep++ * uPBits / uNumEP;
                    aPVote[idx] += aEndPts[i].B[ch] & 0x01;
                    aCount[idx]++;
                }
            }
        }

        for(i = 0; i < uPBits; i++)
        {
            SetBits(uStartBit, 1, aPVote[i] > (aCount[i] >> 1) ? 1 : 0);
        }
    }
    else
    {
        for(size_t ch = 0; ch < BC7_NUM_CHANNELS; ch++)
        {
            for(i = 0; i <= uPartitions; i++)
            {
                SetBits(uStartBit, RGBAPrec[ch], aEndPts[i].A[ch] );
                SetBits(uStartBit, RGBAPrec[ch], aEndPts[i].B[ch] );
            }
        }
    }

    const size_t* aI1 = uIndexMode ? aIndex2 : aIndex;
    const size_t* aI2 = uIndexMode ? aIndex : aIndex2;
    for(i = 0; i < 16; i++)
    {
        if(IsFixUpOffset(DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].uPartitions, uShape, i))
            SetBits(uStartBit, uIndexPrec - 1, static_cast<uint8_t>( aI1[i] ));
        else
            SetBits(uStartBit, uIndexPrec, static_cast<uint8_t>( aI1[i] ));
    }
    if(uIndexPrec2)
        for(i = 0; i < 16; i++)
            SetBits(uStartBit, i ? uIndexPrec2 : uIndexPrec2 - 1, static_cast<uint8_t>( aI2[i] ));
}
}
}   // namespace ns_DirectX_D3DX_BC7_EmitBlock

// @f4 0x141d61f70  bsgraphics/win32/directxtex/BC6HBC7.cpp:2664
namespace ns_DirectX_D3DX_BC7_RoughMSE {

// src: PC_PDB_2019 0x141d61f70
// src: DirectXTex apr2014 BC6HBC7.cpp, D3DX_BC7::RoughMSE; BC.h LDRColorA / HDRColorA (MIT licence, Copyright (c) Microsoft Corporation)

namespace DirectX
{

class HDRColorA;

class LDRColorA
{
public:
    uint8_t r, g, b, a;

    LDRColorA() {}
    LDRColorA(uint8_t _r, uint8_t _g, uint8_t _b, uint8_t _a) : r(_r), g(_g), b(_b), a(_a) {}

    static void InterpolateRGB(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wcprec, LDRColorA& out);
};

extern const int DirectX_g_aWeights2[4];    // g_aWeights2
extern const int DirectX_g_aWeights3[8];    // g_aWeights3
extern const int DirectX_g_aWeights4[16];   // g_aWeights4

inline void LDRColorA_InterpolateA(const LDRColorA& c0, const LDRColorA& c1, size_t wa, size_t waprec, LDRColorA& out)
{
    const int* aWeights = 0;
    switch (waprec)
    {
    case 2: aWeights = DirectX_g_aWeights2; break;
    case 3: aWeights = DirectX_g_aWeights3; break;
    case 4: aWeights = DirectX_g_aWeights4; break;
    default: out.a = 0; return;
    }
    out.a = uint8_t((uint32_t(c0.a) * uint32_t(64 - aWeights[wa]) + uint32_t(c1.a) * uint32_t(aWeights[wa]) + 32) >> 6);
}

inline void LDRColorA_Interpolate(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wa, size_t wcprec, size_t waprec, LDRColorA& out)
{
    LDRColorA::InterpolateRGB(c0, c1, wc, wcprec, out);
    LDRColorA_InterpolateA(c0, c1, wa, waprec, out);
}

class HDRColorA
{
public:
    float r, g, b, a;

    HDRColorA() {}

    HDRColorA& operator*=(float f)
    {
        r *= f;
        g *= f;
        b *= f;
        a *= f;
        return *this;
    }

    HDRColorA& Clamp(float fMin, float fMax)
    {
        r = std::min<float>(fMax, std::max<float>(fMin, r));
        g = std::min<float>(fMax, std::max<float>(fMin, g));
        b = std::min<float>(fMax, std::max<float>(fMin, b));
        a = std::min<float>(fMax, std::max<float>(fMin, a));
        return *this;
    }

    LDRColorA ToLDRColorA() const
    {
        return LDRColorA((uint8_t)(r + 0.01f), (uint8_t)(g + 0.01f), (uint8_t)(b + 0.01f), (uint8_t)(a + 0.01f));
    }
};

struct LDREndPntPair
{
    LDRColorA A;
    LDRColorA B;
};

struct ModeInfo
{
    uint8_t uPartitions;
    uint8_t uPartitionBits;
    uint8_t uPBits;
    uint8_t uRotationBits;
    uint8_t uIndexModeBits;
    uint8_t uIndexPrec;
    uint8_t uIndexPrec2;
    LDRColorA RGBAPrec;
    LDRColorA RGBAPrecWithP;
};

extern const ModeInfo DirectX_D3DX_BC7_ms_aInfo[];       // D3DX_BC7::ms_aInfo
extern const uint8_t g_aPartitionTable[3][64][16];   // g_aPartitionTable

float OptimizeRGBA(const HDRColorA* const pPoints, HDRColorA* pX, HDRColorA* pY, size_t cSteps, size_t cPixels, const size_t* pIndex);
float OptimizeRGB(const HDRColorA* const pPoints, HDRColorA* pX, HDRColorA* pY, size_t cSteps, size_t cPixels, const size_t* pIndex);   // OptimizeRGB
float ComputeError(const LDRColorA& pixel, const LDRColorA aPalette[], uint8_t uIndexPrec, uint8_t uIndexPrec2, size_t* pBestIndex, size_t* pBestIndex2);

class D3DX_BC7
{
public:
    struct EncodeParams
    {
        uint8_t uMode;
        LDREndPntPair aEndPts[64][3];
        LDRColorA aLDRPixels[16];
        const HDRColorA* const aHDRPixels;
    };

    static float RoughMSE(EncodeParams* pEP, size_t uShape, size_t uIndexMode);
};

float D3DX_BC7::RoughMSE(EncodeParams* pEP, size_t uShape, size_t uIndexMode)
{
    LDREndPntPair* aEndPts = pEP->aEndPts[uShape];

    const uint8_t uPartitions = DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].uPartitions;

    const uint8_t uIndexPrec = uIndexMode ? DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].uIndexPrec2 : DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].uIndexPrec;
    const uint8_t uIndexPrec2 = uIndexMode ? DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].uIndexPrec : DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].uIndexPrec2;
    const uint8_t uNumIndices = 1 << uIndexPrec;
    const uint8_t uNumIndices2 = 1 << uIndexPrec2;
    {
    size_t auPixIdx[16];
    for (size_t p = 0; p <= uPartitions; p++)
    {
        size_t np = 0;
        for (size_t i = 0; i < 16; i++)
        {
            if (g_aPartitionTable[uPartitions][uShape][i] == p)
            {
                auPixIdx[np++] = i;
            }
        }

        if (np == 1)
        {
            aEndPts[p].A = pEP->aLDRPixels[auPixIdx[0]];
            aEndPts[p].B = pEP->aLDRPixels[auPixIdx[0]];
            continue;
        }
        else if (np == 2)
        {
            aEndPts[p].A = pEP->aLDRPixels[auPixIdx[0]];
            aEndPts[p].B = pEP->aLDRPixels[auPixIdx[1]];
            continue;
        }

        if (uIndexPrec2 == 0)
        {
            HDRColorA epA, epB;
            OptimizeRGBA(pEP->aHDRPixels, &epA, &epB, 4, np, auPixIdx);
            epA.Clamp(0.0f, 1.0f);
            epB.Clamp(0.0f, 1.0f);
            epA *= 255.0f;
            epB *= 255.0f;
            aEndPts[p].A = epA.ToLDRColorA();
            aEndPts[p].B = epB.ToLDRColorA();
        }
        else
        {
            uint8_t uMinAlpha = 255, uMaxAlpha = 0;
            for (size_t i = 0; i < 16; ++i)
            {
                uMinAlpha = std::min<uint8_t>(uMinAlpha, pEP->aLDRPixels[auPixIdx[i]].a);
                uMaxAlpha = std::max<uint8_t>(uMaxAlpha, pEP->aLDRPixels[auPixIdx[i]].a);
            }

            HDRColorA epA, epB;
            OptimizeRGB(pEP->aHDRPixels, &epA, &epB, 4, np, auPixIdx);
            epA.Clamp(0.0f, 1.0f);
            epB.Clamp(0.0f, 1.0f);
            epA *= 255.0f;
            epB *= 255.0f;
            aEndPts[p].A = epA.ToLDRColorA();
            aEndPts[p].B = epB.ToLDRColorA();
            aEndPts[p].A.a = uMinAlpha;
            aEndPts[p].B.a = uMaxAlpha;
        }
    }

    }

    {
    LDRColorA aPalette[3][16];

    if (uIndexPrec2 == 0)
    {
        for (size_t p = 0; p <= uPartitions; p++)
            for (size_t i = 0; i < uNumIndices; i++)
            {
                LDRColorA_Interpolate(aEndPts[p].A, aEndPts[p].B, i, i, uIndexPrec, uIndexPrec, aPalette[p][i]);
            }
    }
    else
    {
        for (size_t p = 0; p <= uPartitions; p++)
        {
            for (size_t i = 0; i < uNumIndices; i++)
                LDRColorA::InterpolateRGB(aEndPts[p].A, aEndPts[p].B, i, uIndexPrec, aPalette[p][i]);
            for (size_t i = 0; i < uNumIndices2; i++)
                LDRColorA_InterpolateA(aEndPts[p].A, aEndPts[p].B, i, uIndexPrec2, aPalette[p][i]);
        }
    }

    float fTotalErr = 0;
    for (size_t i = 0; i < 16; i++)
    {
        uint8_t uRegion = g_aPartitionTable[uPartitions][uShape][i];
        fTotalErr += ComputeError(pEP->aLDRPixels[i], aPalette[uRegion], uIndexPrec, uIndexPrec2, 0, 0);
    }

    return fTotalErr;
    }
}

}
}   // namespace ns_DirectX_D3DX_BC7_RoughMSE

// @f4 0x141d629a0  bsgraphics/win32/directxtex/BC6HBC7.cpp:2775
#pragma push_macro("F4_BC6H_DECODE_DECL")
namespace ns_DirectX_D3DXDecodeBC6HU {
#ifndef F4_BC6H_DECODE_DECL
#define F4_BC6H_DECODE_DECL
namespace DirectX { class HDRColorA; class D3DX_BC6H { public: void Decode(bool, HDRColorA*) const; void Encode(bool, const HDRColorA* const); }; }
#endif

void DirectX_D3DXDecodeBC6HU(DirectX::HDRColorA* pColor, const DirectX::D3DX_BC6H* pBC)
{
    pBC->Decode(false, pColor);
}
}   // namespace ns_DirectX_D3DXDecodeBC6HU
#pragma pop_macro("F4_BC6H_DECODE_DECL")

// @f4 0x141d629c0  bsgraphics/win32/directxtex/BC6HBC7.cpp:2782
#pragma push_macro("F4_BC6H_DECODE_DECL")
namespace ns_DirectX_D3DXDecodeBC6HS {
#ifndef F4_BC6H_DECODE_DECL
#define F4_BC6H_DECODE_DECL
namespace DirectX { class HDRColorA; class D3DX_BC6H { public: void Decode(bool, HDRColorA*) const; void Encode(bool, const HDRColorA* const); }; }
#endif

void DirectX_D3DXDecodeBC6HS(DirectX::HDRColorA* pColor, const DirectX::D3DX_BC6H* pBC)
{
    pBC->Decode(true, pColor);
}
}   // namespace ns_DirectX_D3DXDecodeBC6HS
#pragma pop_macro("F4_BC6H_DECODE_DECL")

// @f4 0x141d629e0  bsgraphics/win32/directxtex/BC6HBC7.cpp:2809
// Same code as 0x141654f60 (matched). Original name unknown.

void DirectX_D3DX_BC7_Decode(void*, void*);

void DirectX_D3DXDecodeBC7(void* apArg1, void* apArg2)
{
    DirectX_D3DX_BC7_Decode(apArg2, apArg1);
}

// @f4 0x141d62a00  bsgraphics/win32/directxtex/BC6HBC7.cpp:2789
// Same code as 0x141930290 (matched). Original name unknown.

void DirectX_D3DX_BC6H_Encode(void*, int, void*);

void DirectX_D3DXEncodeBC6HU(void* apArg1, void* apArg2)
{
    DirectX_D3DX_BC6H_Encode(apArg1, 0, apArg2);
}

// @f4 0x141d62a10  bsgraphics/win32/directxtex/BC6HBC7.cpp:2797
namespace ns_DirectX_D3DXEncodeBC6HS {
namespace DirectX { class HDRColorA; class D3DX_BC6H { public: void Encode(bool, const HDRColorA* const); }; }

void DirectX_D3DXEncodeBC6HS(DirectX::D3DX_BC6H* pBC, const DirectX::HDRColorA* pColor)
{
    pBC->Encode(true, pColor);
}
}   // namespace ns_DirectX_D3DXEncodeBC6HS

// @f4 0x141d62a20  bsgraphics/win32/directxtex/BC6HBC7.cpp:2816
// Same code as 0x14019c020 (matched). Original name unknown.
void DirectX_D3DX_BC7_Encode();

void DirectX_D3DXEncodeBC7(void)
{
    DirectX_D3DX_BC7_Encode();
    return;
}

// @f4 0x141d62be0  bsgraphics/win32/directxtex/BC6HBC7.cpp:620
#pragma push_macro("NDEBUG")
namespace ns_DirectX_TransformInverse {
#define NDEBUG
namespace DirectX {
const size_t BC6H_MAX_REGIONS = 2;
class LDRColorA {
public:
    uint8_t r, g, b, a;
};
class INTColor {
public:
    int r, g, b;
    INTColor() {}
    INTColor(int nr, int ng, int nb) {r = nr; g = ng; b = nb;}
    INTColor& operator += (const INTColor& c)
    {
        r += c.r;
        g += c.g;
        b += c.b;
        return *this;
    }
    INTColor& operator &= (const INTColor& c)
    {
        r &= c.r;
        g &= c.g;
        b &= c.b;
        return *this;
    }
    INTColor& SignExtend(const LDRColorA& Prec);
};
struct INTEndPntPair
{
    INTColor A;
    INTColor B;
};
void TransformInverse(INTEndPntPair aEndPts[], const LDRColorA& Prec, bool bSigned);
// src: PC_PDB_2019 0x141d62be0
void TransformInverse(INTEndPntPair aEndPts[], const LDRColorA& Prec, bool bSigned)
{
    INTColor WrapMask((1 << Prec.r) - 1, (1 << Prec.g) - 1, (1 << Prec.b) - 1);
    aEndPts[0].B += aEndPts[0].A; aEndPts[0].B &= WrapMask;
    aEndPts[1].A += aEndPts[0].A; aEndPts[1].A &= WrapMask;
    aEndPts[1].B += aEndPts[0].A; aEndPts[1].B &= WrapMask;
    if (bSigned)
    {
        aEndPts[0].B.SignExtend(Prec);
        aEndPts[1].A.SignExtend(Prec);
        aEndPts[1].B.SignExtend(Prec);
    }
}
}
}   // namespace ns_DirectX_TransformInverse
#pragma pop_macro("NDEBUG")

// @f4 0x141d62d30  bsgraphics/win32/directxtex/BC6HBC7.cpp:643
int DirectX_NBits(int value, uint8_t roundUp)
{
    if (value == 0)
        return 0;

    if (value > 0) {
        int count = 0;
        int shifted = value;
        do {
            ++count;
            shifted >>= 1;
        } while (shifted != 0);
        return count + (roundUp != 0 ? 1 : 0);
    }

    int count = 0;
    while (value < -1) {
        value >>= 1;
        ++count;
    }
    return count + 1;
}

// @f4 0x141d65860  bsgraphics/win32/directxtex/BC.h:590
namespace ns_DirectX_D3DX_BC6H_EncodeParams_ctor {
extern "C" void DirectX_INTColor_Set(void* self, void* a, uint8_t b);

struct EncodeParams {
    float fBestErr;
    uint8_t bSigned;
    uint8_t uMode;
    uint8_t uShape;
    void* aHDRPixels;
    uint8_t unk10[0x600];
    uint8_t unk610[0xC0];
};

extern "C" EncodeParams* DirectX_D3DX_BC6H_EncodeParams_ctor(EncodeParams* self, void* aOriginal, bool bSignedFormat)
{
    self->fBestErr = 3.402823466e38f;
    self->bSigned = bSignedFormat;
    self->uMode = 0;
    self->uShape = 0;
    self->aHDRPixels = aOriginal;
    uint8_t* rdi = self->unk610;
    void* rbx = aOriginal;
    uint64_t ebp = 0x10;
    do {
        uint8_t r8b = self->bSigned;
        DirectX_INTColor_Set(rdi, rbx, r8b);
        rbx = static_cast<uint8_t*>(rbx) + 0x10;
        rdi += 0xC;
        --ebp;
    } while (ebp != 0);
    return self;
}
}   // namespace ns_DirectX_D3DX_BC6H_EncodeParams_ctor

// @f4 0x141d65a00  bsgraphics/win32/directxtex/BC.h:111
uintptr_t DirectX_LDRColorA_operator_index_BC6HBC7(uintptr_t value, uint64_t count)
{
    switch (count)
    {
    case 0:
        return value;
    case 1:
        return value + 1;
    case 2:
        return value + 2;
    case 3:
        return value + 3;
    default:
        return value;
    }
}

// @f4 0x141d65a30  bsgraphics/win32/directxtex/BC.h:99
uintptr_t DirectX_LDRColorA_operator_index_BC6HBC7_2(uintptr_t value, uint64_t count)
{
    switch (count)
    {
    case 0:
        return value;
    case 1:
        return value + 1;
    case 2:
        return value + 2;
    case 3:
        return value + 3;
    default:
        return value;
    }
}

// @f4 0x141d65a60  bsgraphics/win32/directxtex/BC.h:188
namespace ns_DirectX_HDRColorA_operator_mul_float {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;

    Vector4 DirectX_HDRColorA_operator_mul_float(float factor) const;
};

Vector4 Vector4::DirectX_HDRColorA_operator_mul_float(float f) const
{
    Vector4 product = {
        f * x,
        f * y,
        f * z,
        f * w
    };
    return product;
}
}   // namespace ns_DirectX_HDRColorA_operator_mul_float

// @f4 0x141d65aa0  bsgraphics/win32/directxtex/BC.h:199

struct LocalV4 { float x, y, z, w; float DirectX_HDRColorA_operator_mul_BC6HBC7(const LocalV4& o) const; };
float LocalV4::DirectX_HDRColorA_operator_mul_BC6HBC7(const LocalV4& o) const
{
    return x * o.x + y * o.y + z * o.z + w * o.w;
}

// @f4 0x141d65ae0  bsgraphics/win32/directxtex/BC.h:183
namespace ns_DirectX_HDRColorA_operator_sub {
struct Float4 { float x, y, z, w; Float4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {} Float4 operator-(const Float4& o) const; };
Float4 Float4::operator-(const Float4& o) const { return Float4(x - o.x, y - o.y, z - o.z, w - o.w); }
}   // namespace ns_DirectX_HDRColorA_operator_sub

// @f4 0x141d65b30  bsgraphics/win32/directxtex/BC.h:178
namespace ns_DirectX_HDRColorA_operator_add {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;

    Vector4 DirectX_HDRColorA_operator_add(const Vector4& right) const;
};

Vector4 Vector4::DirectX_HDRColorA_operator_add(const Vector4& c) const
{
    Vector4 sum = {
        c.x + x,
        c.y + y,
        c.z + z,
        c.w + w
    };
    return sum;
}
}   // namespace ns_DirectX_HDRColorA_operator_add

// @f4 0x141d65b80  bsgraphics/win32/directxtex/BC.h:223
struct Vec4_DirectX_HDRColorA_operator_mul_assign {
    float x, y, z, w;
};

Vec4_DirectX_HDRColorA_operator_mul_assign* DirectX_HDRColorA_operator_mul_assign(Vec4_DirectX_HDRColorA_operator_mul_assign* v, float s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
    v->w *= s;
    return v;
}

// @f4 0x141d65bc0  bsgraphics/win32/directxtex/BC.h:205
namespace ns_DirectX_HDRColorA_operator_add_assign {
struct Float4 { float w,x,y,z; Float4& DirectX_HDRColorA_operator_add_assign(const Float4& other); };
// Accumulates four scalar components in place.
Float4& Float4::DirectX_HDRColorA_operator_add_assign(const Float4& c) {
 w=c.w+w; x+=c.x; y+=c.y; z+=c.z; return *this;
}
}   // namespace ns_DirectX_HDRColorA_operator_add_assign

// @f4 0x141d65c00  bsgraphics/win32/directxtex/BC.h:338
namespace ns_DirectX_INTColor_operator_add_assign {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

Object* DirectX_INTColor_operator_add_assign(Object* apThis, Arg1* c)
{
	apThis->u0 = apThis->u0 + c->u0;
	apThis->u4 = apThis->u4 + c->u4;
	apThis->u8 = apThis->u8 + c->u8;
	return apThis;
}
}   // namespace ns_DirectX_INTColor_operator_add_assign

// @f4 0x141d65c20  bsgraphics/win32/directxtex/BC.h:346
namespace ns_DirectX_INTColor_operator_sub_assign {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

Object* DirectX_INTColor_operator_sub_assign(Object* apThis, Arg1* c)
{
	apThis->u0 = apThis->u0 - c->u0;
	apThis->u4 = apThis->u4 - c->u4;
	apThis->u8 = apThis->u8 - c->u8;
	return apThis;
}
}   // namespace ns_DirectX_INTColor_operator_sub_assign

// @f4 0x141d65c40  bsgraphics/win32/directxtex/BC.h:354
namespace ns_DirectX_INTColor_operator_and_assign {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

Object* DirectX_INTColor_operator_and_assign(Object* apThis, Arg1* c)
{
	apThis->u0 = apThis->u0 & c->u0;
	apThis->u4 = apThis->u4 & c->u4;
	apThis->u8 = apThis->u8 & c->u8;
	return apThis;
}
}   // namespace ns_DirectX_INTColor_operator_and_assign

// @f4 0x141d65cf0  bsgraphics/win32/directxtex/BC.h:381
struct IntTriple
{
    int unknown000;
    int unknown004;
    int unknown008;
};

IntTriple* DirectX_INTColor_Clamp(IntTriple* object, int lo, int hi)
{
    object->unknown000 = std::min(hi, std::max(lo, object->unknown000));
    object->unknown004 = std::min(hi, std::max(lo, object->unknown004));
    object->unknown008 = std::min(hi, std::max(lo, object->unknown008));
    return object;
}

// @f4 0x141d65df0  bsgraphics/win32/directxtex/BC.h:470
extern "C" uint8_t DirectX_CBits_16_GetBits(const uint8_t* self, uint64_t* pos, uint64_t count)
{
    if (count == 0) {
        return 0;
    }
    uint64_t bitPos = *pos;
    uint64_t byteIndex = bitPos >> 3;
    uint64_t bitOffset = bitPos - (byteIndex << 3);
    uint8_t result;
    if (bitOffset + count > 8) {
        uint8_t first = self[byteIndex];
        uint64_t shift = 8 - bitOffset;
        uint8_t mask = static_cast<uint8_t>((1U << (count - shift)) - 1U);
        uint8_t second = static_cast<uint8_t>(mask & self[byteIndex + 1]);
        result = static_cast<uint8_t>((second << shift) | (first >> bitOffset));
    } else {
        uint8_t byte = self[byteIndex];
        uint8_t mask = static_cast<uint8_t>((1U << count) - 1U);
        result = static_cast<uint8_t>(mask & (byte >> bitOffset));
    }
    *pos = bitPos + count;
    return result;
}

// @f4 0x141d65ec0  bsgraphics/win32/directxtex/BC.h:153
namespace ns_DirectX_LDRColorA_Interpolate {
extern "C" const int DirectX_g_aWeights2[4];
extern "C" const int DirectX_g_aWeights3[8];
extern "C" const int DirectX_g_aWeights4[16];
namespace DirectX {
static const uint32_t BC67_WEIGHT_MAX = 64;
static const uint32_t BC67_WEIGHT_SHIFT = 6;
static const uint32_t BC67_WEIGHT_ROUND = 32;
class LDRColorA {
public:
    uint8_t r, g, b, a;
    static void InterpolateRGB(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wcprec, LDRColorA& out);
    static void InterpolateA(const LDRColorA& c0, const LDRColorA& c1, size_t wa, size_t waprec, LDRColorA& out);
    static void Interpolate(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wa, size_t wcprec, size_t waprec, LDRColorA& out);
};
}
namespace DirectX {
inline void LDRColorA::InterpolateA(const LDRColorA& c0, const LDRColorA& c1, size_t wa, size_t waprec, LDRColorA& out)
{
    const int* aWeights = nullptr;
    switch(waprec)
    {
    case 2: aWeights = DirectX_g_aWeights2; break;
    case 3: aWeights = DirectX_g_aWeights3; break;
    case 4: aWeights = DirectX_g_aWeights4; break;
    default: out.a = 0; return;
    }
    out.a = uint8_t((uint32_t(c0.a) * uint32_t(BC67_WEIGHT_MAX - aWeights[wa]) + uint32_t(c1.a) * uint32_t(aWeights[wa]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
}
// src: PC_PDB_2019 0x141d65ec0
void LDRColorA::Interpolate(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wa, size_t wcprec, size_t waprec, LDRColorA& out)
{
    InterpolateRGB(c0, c1, wc, wcprec, out);
    InterpolateA(c0, c1, wa, waprec, out);
}
}
}   // namespace ns_DirectX_LDRColorA_Interpolate

// @f4 0x141d65fd0  bsgraphics/win32/directxtex/BC.h:125
namespace ns_DirectX_LDRColorA_InterpolateRGB {
extern "C" const int DirectX_g_aWeights2[4];
extern "C" const int DirectX_g_aWeights3[8];
extern "C" const int DirectX_g_aWeights4[16];
namespace DirectX {
static const uint32_t BC67_WEIGHT_MAX = 64;
static const uint32_t BC67_WEIGHT_SHIFT = 6;
static const uint32_t BC67_WEIGHT_ROUND = 32;
class LDRColorA {
public:
    uint8_t r, g, b, a;
    static void InterpolateRGB(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wcprec, LDRColorA& out);
    static void InterpolateA(const LDRColorA& c0, const LDRColorA& c1, size_t wa, size_t waprec, LDRColorA& out);
    static void Interpolate(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wa, size_t wcprec, size_t waprec, LDRColorA& out);
};
}
namespace DirectX {
// src: PC_PDB_2019 0x141d65fd0
void LDRColorA::InterpolateRGB(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wcprec, LDRColorA& out)
{
    const int* aWeights = nullptr;
    switch(wcprec)
    {
    case 2: aWeights = DirectX_g_aWeights2; break;
    case 3: aWeights = DirectX_g_aWeights3; break;
    case 4: aWeights = DirectX_g_aWeights4; break;
    default: out.r = out.g = out.b = 0; return;
    }
    out.r = uint8_t((uint32_t(c0.r) * uint32_t(BC67_WEIGHT_MAX - aWeights[wc]) + uint32_t(c1.r) * uint32_t(aWeights[wc]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
    out.g = uint8_t((uint32_t(c0.g) * uint32_t(BC67_WEIGHT_MAX - aWeights[wc]) + uint32_t(c1.g) * uint32_t(aWeights[wc]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
    out.b = uint8_t((uint32_t(c0.b) * uint32_t(BC67_WEIGHT_MAX - aWeights[wc]) + uint32_t(c1.b) * uint32_t(aWeights[wc]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
}
}
}   // namespace ns_DirectX_LDRColorA_InterpolateRGB

// @f4 0x141d660b0  bsgraphics/win32/directxtex/BC.h:673
namespace ns_DirectX_D3DX_BC7_Quantize {
namespace DirectX {

struct LDRColorA {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;

    LDRColorA() {}
};

template <class T>
inline const T& MinVal(const T& a, const T& b) {
    return (a < b) ? a : b;
}

class D3DX_BC7 {
public:
    static LDRColorA Quantize(const LDRColorA& c, const LDRColorA& prec);
};

LDRColorA D3DX_BC7::Quantize(const LDRColorA& c, const LDRColorA& RGBAPrec) {
    LDRColorA q;

    q.r = static_cast<uint8_t>(MinVal<uint16_t>(static_cast<uint16_t>(1 << (7 - RGBAPrec.r)) + c.r, 0xFF)) >> (8 - RGBAPrec.r);
    q.g = static_cast<uint8_t>(MinVal<uint16_t>(static_cast<uint16_t>(1 << (7 - RGBAPrec.g)) + c.g, 0xFF)) >> (8 - RGBAPrec.g);
    q.b = static_cast<uint8_t>(MinVal<uint16_t>(static_cast<uint16_t>(1 << (7 - RGBAPrec.b)) + c.b, 0xFF)) >> (8 - RGBAPrec.b);

    if (RGBAPrec.a) {
        q.a = static_cast<uint8_t>(MinVal<uint16_t>(static_cast<uint16_t>(1 << (7 - RGBAPrec.a)) + c.a, 0xFF)) >> (8 - RGBAPrec.a);
    } else {
        q.a = 0xFF;
    }

    return q;
}

}  // namespace DirectX
}   // namespace ns_DirectX_D3DX_BC7_Quantize

// @f4 0x141d663e0  bsgraphics/win32/directxtex/BC.h:504
void DirectX_CBits_16_SetBits(uint8_t* dst, uint64_t* bitOffset, uint64_t numBits, uint8_t val) {
    if (numBits == 0) {
        return;
    }
    uint64_t pos = *bitOffset;
    uint64_t byteIdx = pos >> 3;
    uint64_t bitIdx = pos - (byteIdx * 8);
    if (bitIdx + numBits > 8) {
        uint64_t rem = 8 - bitIdx;
        uint8_t mask1 = (uint8_t)(((1 << rem) - 1) << bitIdx);
        dst[byteIdx] = (uint8_t)((dst[byteIdx] & ~mask1) | (val << bitIdx));
        uint8_t remBits = (uint8_t)numBits - (uint8_t)rem;
        uint8_t mask2 = (uint8_t)((1 << remBits) - 1);
        dst[byteIdx + 1] = (uint8_t)((dst[byteIdx + 1] & ~mask2) | (val >> (uint8_t)rem));
    } else {
        uint8_t mask = (uint8_t)(((1 << numBits) - 1) << bitIdx);
        dst[byteIdx] = (uint8_t)((dst[byteIdx] & ~mask) | (val << bitIdx));
    }
    *bitOffset += numBits;
}

// @f4 0x141d664b0  bsgraphics/win32/directxtex/BC.h:389
#pragma push_macro("SIGN_EXTEND")
namespace ns_DirectX_INTColor_SignExtend {
namespace DirectX {
static const uint32_t BC67_WEIGHT_MAX = 64;
static const uint32_t BC67_WEIGHT_SHIFT = 6;
static const uint32_t BC67_WEIGHT_ROUND = 32;
class LDRColorA {
public:
    uint8_t r, g, b, a;
    static void InterpolateRGB(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wcprec, LDRColorA& out);
    static void InterpolateA(const LDRColorA& c0, const LDRColorA& c1, size_t wa, size_t waprec, LDRColorA& out);
    static void Interpolate(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wa, size_t wcprec, size_t waprec, LDRColorA& out);
};
}
namespace DirectX {
#define SIGN_EXTEND(x,nb) ((((x)&(1<<((nb)-1)))?((~0)<<(nb)):0)|(x))
class INTColor {
public:
    int r, g, b;
    int pad;
    INTColor& SignExtend(const LDRColorA& Prec);
};
// src: PC_PDB_2019 0x141d664b0
INTColor& INTColor::SignExtend(const LDRColorA& Prec)
{
    r = SIGN_EXTEND(r, Prec.r);
    g = SIGN_EXTEND(g, Prec.g);
    b = SIGN_EXTEND(b, Prec.b);
    return *this;
}
}
}   // namespace ns_DirectX_INTColor_SignExtend
#pragma pop_macro("SIGN_EXTEND")
