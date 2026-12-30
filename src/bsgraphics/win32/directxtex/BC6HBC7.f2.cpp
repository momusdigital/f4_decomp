// Functions of bsgraphics/win32/directxtex/BC6HBC7 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <algorithm>
#include <float.h>

// @f4 0x141d5c740  bsgraphics/win32/directxtex/BC6HBC7.cpp:1458
namespace ns_DirectX_D3DX_BC6H_MapColorsQuantized {
// src: DirectXTex BC6HBC7.cpp, D3DX_BC6H::MapColorsQuantized.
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
extern void DirectX_D3DX_BC6H_GeneratePaletteQuantized(const BC6HEncoder*, const BC6HEncodeParams*,
                         const BC6HEndpointPair&, BC6HIntegerColor*) throw();

static float ColorDistance(const BC6HIntegerColor& a, const BC6HIntegerColor& b)
{
    const float red = float(a.channels[0]) - float(b.channels[0]);
    const float green = float(a.channels[1]) - float(b.channels[1]);
    const float blue = float(a.channels[2]) - float(b.channels[2]);
    return red * red + green * green + blue * blue;
}

float DirectX_D3DX_BC6H_MapColorsQuantized(const BC6HEncoder* encoder, const BC6HEncodeParams* pEP,
                    const BC6HIntegerColor* aColors, size_t np,
                    const BC6HEndpointPair& endPts) throw()
{
    const uint8_t precision = DirectX_D3DX_BC6H_ms_aInfo[pEP->mode].indexPrecision;
    const uint8_t paletteSize = 1 << precision;
    BC6HIntegerColor aPalette[16];
    DirectX_D3DX_BC6H_GeneratePaletteQuantized(encoder, pEP, endPts, aPalette);

    float totalError = 0.0f;
    for (size_t i = 0; i < np; ++i) {
        float bestError = ColorDistance(aColors[i], aPalette[0]);
        for (int j = 1; j < paletteSize && bestError > 0.0f; ++j) {
            const float error = ColorDistance(aColors[i], aPalette[j]);
            if (error > bestError)
                break;
            if (error < bestError)
                bestError = error;
        }
        totalError += bestError;
    }
    return totalError;
}
}   // namespace ns_DirectX_D3DX_BC6H_MapColorsQuantized

// @f4 0x141d5cd90  bsgraphics/win32/directxtex/BC6HBC7.cpp:1542
namespace ns_DirectX_D3DX_BC6H_OptimizeOne {
// DirectX::D3DX_BC6H::OptimizeOne  // src: PDB 1.10.155

struct EncodeParams  // src: PDB 1.10.155
{
};

struct INTColor  // src: PDB 1.10.155
{
    int r;
    int g;
    int b;
};

struct INTEndPntPair  // src: PDB 1.10.155
{
    INTColor A;
    INTColor B;
};

namespace DirectX
{
class D3DX_BC6H;
}

float DirectX_D3DX_BC6H_PerturbOne( const DirectX::D3DX_BC6H* pThis, const EncodeParams* pEP, const INTColor* aColors,
                     unsigned __int64 np, unsigned __int8 i, const INTEndPntPair* aEndPts,
                     INTEndPntPair* pNewEndPts, float aErr, int do_b );

namespace DirectX
{

class D3DX_BC6H
{
public:
    void OptimizeOne( const EncodeParams* pEP, const INTColor* aColors, unsigned __int64 np, float aOrgErr,
                      const INTEndPntPair* aOrgEndPts, INTEndPntPair* aOptEndPts );
};

}

void DirectX::D3DX_BC6H::OptimizeOne( const EncodeParams* pEP, const INTColor* aColors, unsigned __int64 np,
                                     float aOrgErr, const INTEndPntPair* aOrgEndPts, INTEndPntPair* aOptEndPts )
{
    INTEndPntPair newEndPts;
    INTEndPntPair new_a;
    INTEndPntPair new_b;

    *aOptEndPts = *aOrgEndPts;

    for( unsigned __int8 i = 0; i < 3; ++i )
    {
        float err_a = DirectX_D3DX_BC6H_PerturbOne( this, pEP, aColors, np, i, aOptEndPts, &new_a, aOrgErr, 0 );
        float err_b = DirectX_D3DX_BC6H_PerturbOne( this, pEP, aColors, np, i, aOptEndPts, &new_b, aOrgErr, 1 );
        int do_b;

        if( err_a < err_b )
        {
            if( err_a >= aOrgErr )
                continue;

            aOrgErr = err_a;
            do_b = 1;
            (&aOptEndPts->A.r)[i] = (&new_a.A.r)[i];
        }
        else
        {
            if( err_b >= aOrgErr )
                continue;

            aOrgErr = err_b;
            do_b = 0;
            (&aOptEndPts->B.r)[i] = (&new_b.B.r)[i];
        }

        for( float j = DirectX_D3DX_BC6H_PerturbOne( this, pEP, aColors, np, i, aOptEndPts, &newEndPts, aOrgErr, do_b );
             j < aOrgErr; j = DirectX_D3DX_BC6H_PerturbOne( this, pEP, aColors, np, i, aOptEndPts, &newEndPts, j, do_b ) )
        {
            if( do_b == 0 )
                (&aOptEndPts->A.r)[i] = (&newEndPts.A.r)[i];
            else
                (&aOptEndPts->B.r)[i] = (&newEndPts.B.r)[i];

            aOrgErr = j;
            do_b = 1 - do_b;
        }
    }
}
}   // namespace ns_DirectX_D3DX_BC6H_OptimizeOne

// @f4 0x141d5d1e0  bsgraphics/win32/directxtex/BC6HBC7.cpp:1644
namespace ns_DirectX_D3DX_BC6H_AssignIndices {
// src: DirectXTex BC6HBC7.cpp, D3DX_BC6H::AssignIndices.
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
    uint8_t shape;
    char formatData[0x610 - 7];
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
extern void DirectX_D3DX_BC6H_GeneratePaletteQuantized(const BC6HEncoder*, const BC6HEncodeParams*,
                         const BC6HEndpointPair&, BC6HIntegerColor*) throw();

static float ColorDistance(const BC6HIntegerColor& a, const BC6HIntegerColor& b)
{
    const float red = float(a.channels[0]) - float(b.channels[0]);
    const float green = float(a.channels[1]) - float(b.channels[1]);
    const float blue = float(a.channels[2]) - float(b.channels[2]);
    return red * red + green * green + blue * blue;
}


void DirectX_D3DX_BC6H_AssignIndices(const BC6HEncoder* encoder, const BC6HEncodeParams* pEP,
                    const BC6HEndpointPair* aEndPts, size_t* aIndices, float* aTotErr) throw()
{
    const uint8_t partitions = DirectX_D3DX_BC6H_ms_aInfo[pEP->mode].partitions;
    const uint8_t paletteSize = 1 << DirectX_D3DX_BC6H_ms_aInfo[pEP->mode].indexPrecision;
    BC6HIntegerColor aPalette[2][16];

    for (size_t partition = 0; partition <= partitions; ++partition) {
        DirectX_D3DX_BC6H_GeneratePaletteQuantized(encoder, pEP, aEndPts[partition], aPalette[partition]);
        aTotErr[partition] = 0.0f;
    }

    for (size_t i = 0; i < 16; ++i) {
        const uint8_t region = g_aPartitionTable[partitions][pEP->shape][i];
        float bestError = ColorDistance(pEP->pixels[i], aPalette[region][0]);
        aIndices[i] = 0;
        for (uint8_t j = 1; j < paletteSize && bestError > 0.0f; ++j) {
            const float error = ColorDistance(pEP->pixels[i], aPalette[region][j]);
            if (error > bestError)
                break;
            if (error < bestError) {
                bestError = error;
                aIndices[i] = j;
            }
        }
        aTotErr[region] += bestError;
    }
}
}   // namespace ns_DirectX_D3DX_BC6H_AssignIndices

// @f4 0x141d5d900  bsgraphics/win32/directxtex/BC6HBC7.cpp:1746
#pragma push_macro("SIGN_EXTEND")
namespace ns_DirectX_D3DX_BC6H_Refine {
/*
The MIT License (MIT)

Copyright (c) 2015 Microsoft Corp

Permission is hereby granted, free of charge, to any person obtaining a copy of this
software and associated documentation files (the "Software"), to deal in the Software
without restriction, including without limitation the rights to use, copy, modify,
merge, publish, distribute, sublicense, and/or sell copies of the Software, and to
permit persons to whom the Software is furnished to do so, subject to the following
conditions:

The above copyright notice and this permission notice shall be included in all copies
or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A
PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT
HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF
CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE
OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
*/
// Adapted from the Microsoft DirectXTex BC6H encoder.

namespace DirectX
{
#define    SIGN_EXTEND(x,nb) ((((x)&(1<<((nb)-1)))?((~0)<<(nb)):0)|(x))

enum { NUM_PIXELS_PER_BLOCK = 16, BC6H_MAX_REGIONS = 2, BC6H_MAX_INDICES = 16, BC6H_MAX_SHAPES = 32 };
const uint32_t BC67_WEIGHT_MAX = 64;
const uint32_t BC67_WEIGHT_SHIFT = 6;
const uint32_t BC67_WEIGHT_ROUND = 32;
class HDRColorA;
class LDRColorA {
public:
    uint8_t r, g, b, a;
};

class INTColor
{
public:
    int r, g, b;

public:
    INTColor() {}
    INTColor(int nr, int ng, int nb) {r = nr; g = ng; b = nb;}
    INTColor(const INTColor& c) {r = c.r; g = c.g; b = c.b;}

    INTColor operator - (  const INTColor& c ) const
    {
        return INTColor(r - c.r, g - c.g, b - c.b);
    }

    INTColor& operator += (  const INTColor& c )
    {
        r += c.r;
        g += c.g;
        b += c.b;
        return *this;
    }

    INTColor& operator -= (  const INTColor& c )
    {
        r -= c.r;
        g -= c.g;
        b -= c.b;
        return *this;
    }

    INTColor& operator &= (  const INTColor& c )
    {
        r &= c.r;
        g &= c.g;
        b &= c.b;
        return *this;
    }

    int& operator [] (  uint8_t i )
    {

        return ((int*) this)[i];
    }

    INTColor& SignExtend( const LDRColorA& Prec)
    {
        r = SIGN_EXTEND(r, Prec.r);
        g = SIGN_EXTEND(g, Prec.g);
        b = SIGN_EXTEND(b, Prec.b);
        return *this;
    }

};
struct INTEndPntPair
{
    INTColor A;
    INTColor B;
};

template<size_t SizeInBytes> class CBits {
public:
    void SetBit( size_t& uStartBit,  uint8_t uValue)
    {

        size_t uIndex = uStartBit >> 3;
        size_t uBase = uStartBit - (uIndex << 3);
        m_uBits[uIndex] &= ~(1 << uBase);
        m_uBits[uIndex] |= uValue << uBase;
        uStartBit++;
    }

    void SetBits( size_t& uStartBit,  size_t uNumBits,  uint8_t uValue)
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

class D3DX_BC6H : private CBits< 16 >
{
public:
private:
    enum EField : uint8_t
    {
        NA, // N/A
        M,  // Mode
        D,  // Shape
        RW,
        RX,
        RY,
        RZ,
        GW,
        GX,
        GY,
        GZ,
        BW,
        BX,
        BY,
        BZ,
    };

    struct ModeDescriptor
    {
        EField m_eField;
        uint8_t   m_uBit;
    };

    struct ModeInfo
    {
        uint8_t uMode;
        uint8_t uPartitions;
        bool bTransformed;
        uint8_t uIndexPrec;
        LDRColorA RGBAPrec[BC6H_MAX_REGIONS][2];
    };

    struct EncodeParams
    {
        float fBestErr;
        const bool bSigned;
        uint8_t uMode;
        uint8_t uShape;
        const HDRColorA* const aHDRPixels;
        INTEndPntPair aUnqEndPts[BC6H_MAX_SHAPES][BC6H_MAX_REGIONS];
        INTColor aIPixels[NUM_PIXELS_PER_BLOCK];

    };

    static int Quantize( int iValue,  int prec,  bool bSigned);
    static int Unquantize( int comp,  uint8_t uBitsPerComp,  bool bSigned);
    static int FinishUnquantize( int comp,  bool bSigned);

    static bool EndPointsFit( const EncodeParams* pEP,  const INTEndPntPair aEndPts[]);

    void GeneratePaletteQuantized( const EncodeParams* pEP,  const INTEndPntPair& endPts,
                                   INTColor aPalette[]) const;
    float PerturbOne( const EncodeParams* pEP,  const INTColor aColors[],  size_t np,  uint8_t ch,
                      const INTEndPntPair& oldEndPts,  INTEndPntPair& newEndPts,  float fOldErr,  int do_b) const;
    void OptimizeOne( const EncodeParams* pEP,  const INTColor aColors[],  size_t np,  float aOrgErr,
                      const INTEndPntPair &aOrgEndPts,  INTEndPntPair &aOptEndPts) const;
    void OptimizeEndPoints( const EncodeParams* pEP,  const float aOrgErr[],
                            const INTEndPntPair aOrgEndPts[],
                            INTEndPntPair aOptEndPts[]) const;
    static void SwapIndices( const EncodeParams* pEP,  INTEndPntPair aEndPts[],
                             size_t aIndices[]);
    void AssignIndices( const EncodeParams* pEP,  const INTEndPntPair aEndPts[],
                         size_t aIndices[],
                         float aTotErr[]) const;
    void QuantizeEndPts( const EncodeParams* pEP,  INTEndPntPair* qQntEndPts) const;
    void EmitBlock( const EncodeParams* pEP,  const INTEndPntPair aEndPts[],
                    const size_t aIndices[]);
    void Refine( EncodeParams* pEP);

private:
    const static ModeDescriptor DirectX_D3DX_BC6H_ms_aDesc[][82];
    const static ModeInfo DirectX_D3DX_BC6H_ms_aInfo[14];
};

extern const uint8_t g_aPartitionTable[3][64][16];
extern const uint8_t g_aFixUp[3][64][3];
static const int g_aWeights3[] = {0, 9, 18, 27, 37, 46, 55, 64};
static const int g_aWeights4[] = {0, 4, 9, 13, 17, 21, 26, 30, 34, 38, 43, 47, 51, 55, 60, 64};

template< class T >
inline static void Swap( T& a, T& b )
{
    T temp = a;
    a = b;
    b = temp;
}

inline static bool IsFixUpOffset( size_t uPartitions,  size_t uShape,  size_t uOffset)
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

inline static void TransformForward( INTEndPntPair aEndPts[])
{
    aEndPts[0].B -= aEndPts[0].A;
    aEndPts[1].A -= aEndPts[0].A;
    aEndPts[1].B -= aEndPts[0].A;
}

inline static void TransformInverse( INTEndPntPair aEndPts[],  const LDRColorA& Prec,  bool bSigned)
{
    INTColor WrapMask((1 << Prec.r) - 1, (1 << Prec.g) - 1, (1 << Prec.b) - 1);
    aEndPts[0].B += aEndPts[0].A; aEndPts[0].B &= WrapMask;
    aEndPts[1].A += aEndPts[0].A; aEndPts[1].A &= WrapMask;
    aEndPts[1].B += aEndPts[0].A; aEndPts[1].B &= WrapMask;
    if(bSigned)
    {
        aEndPts[0].B.SignExtend(Prec);
        aEndPts[1].A.SignExtend(Prec);
        aEndPts[1].B.SignExtend(Prec);
    }
}

inline static float Norm( const INTColor& a,  const INTColor& b)
{
    float dr = float(a.r) - float(b.r);
    float dg = float(a.g) - float(b.g);
    float db = float(a.b) - float(b.b);
    return dr * dr + dg * dg + db * db;
}
inline static int NBits( int n,  bool bIsSigned)
{
    int nb;
    if(n == 0)
    {
        return 0;	// no bits needed for 0, signed or not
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

inline bool D3DX_BC6H::EndPointsFit(const EncodeParams* pEP, const INTEndPntPair aEndPts[])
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

inline void D3DX_BC6H::GeneratePaletteQuantized(const EncodeParams* pEP, const INTEndPntPair& endPts, INTColor aPalette[]) const
{

    const size_t uIndexPrec = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].uIndexPrec;
    const size_t uNumIndices = 1 << uIndexPrec;

    const LDRColorA& Prec = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].RGBAPrec[0][0];

    // scale endpoints
    INTEndPntPair unqEndPts;
    unqEndPts.A.r = Unquantize(endPts.A.r, Prec.r, pEP->bSigned);
    unqEndPts.A.g = Unquantize(endPts.A.g, Prec.g, pEP->bSigned);
    unqEndPts.A.b = Unquantize(endPts.A.b, Prec.b, pEP->bSigned);
    unqEndPts.B.r = Unquantize(endPts.B.r, Prec.r, pEP->bSigned);
    unqEndPts.B.g = Unquantize(endPts.B.g, Prec.g, pEP->bSigned);
    unqEndPts.B.b = Unquantize(endPts.B.b, Prec.b, pEP->bSigned);

    // interpolate
    const int* aWeights = nullptr;
    switch(uIndexPrec)
    {
    case 3: aWeights = g_aWeights3; break;
    case 4: aWeights = g_aWeights4; break;
    default: for(size_t i=0; i < uNumIndices; ++i) aPalette[i] = INTColor(0,0,0); return;
    }

    for (size_t i = 0; i < uNumIndices; ++i)
    {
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

inline void D3DX_BC6H::OptimizeOne(const EncodeParams* pEP, const INTColor aColors[], size_t np, float aOrgErr,
                            const INTEndPntPair &aOrgEndPts, INTEndPntPair &aOptEndPts) const
{

    float aOptErr = aOrgErr;
    aOptEndPts.A = aOrgEndPts.A;
    aOptEndPts.B = aOrgEndPts.B;

    INTEndPntPair new_a, new_b;
    INTEndPntPair newEndPts;
    int do_b;

    // now optimize each channel separately
    for(uint8_t ch = 0; ch < 3; ++ch)
    {
        // figure out which endpoint when perturbed gives the most improvement and start there
        // if we just alternate, we can easily end up in a local minima
        float fErr0 = PerturbOne(pEP, aColors, np, ch, aOptEndPts, new_a, aOptErr, 0);	// perturb endpt A
        float fErr1 = PerturbOne(pEP, aColors, np, ch, aOptEndPts, new_b, aOptErr, 1);	// perturb endpt B

        if(fErr0 < fErr1)
        {
            if(fErr0 >= aOptErr) continue;
            aOptEndPts.A[ch] = new_a.A[ch];
            aOptErr = fErr0;
            do_b = 1;		// do B next
        }
        else
        {
            if(fErr1 >= aOptErr) continue;
            aOptEndPts.B[ch] = new_b.B[ch];
            aOptErr = fErr1;
            do_b = 0;		// do A next
        }

        // now alternate endpoints and keep trying until there is no improvement
        for(;;)
        {
            float fErr = PerturbOne(pEP, aColors, np, ch, aOptEndPts, newEndPts, aOptErr, do_b);
            if(fErr >= aOptErr)
                break;
            if(do_b == 0)
                aOptEndPts.A[ch] = newEndPts.A[ch];
            else
                aOptEndPts.B[ch] = newEndPts.B[ch];
            aOptErr = fErr;
            do_b = 1 - do_b;	// now move the other endpoint
        }
    }
}

inline void D3DX_BC6H::OptimizeEndPoints(const EncodeParams* pEP, const float aOrgErr[], const INTEndPntPair aOrgEndPts[], INTEndPntPair aOptEndPts[]) const
{

    const uint8_t uPartitions = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].uPartitions;

    INTColor aPixels[NUM_PIXELS_PER_BLOCK];

    for(size_t p = 0; p <= uPartitions; ++p)
    {
        // collect the pixels in the region
        size_t np = 0;
        for(size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
        {
            if(g_aPartitionTable[p][pEP->uShape][i] == p)
            {
                aPixels[np++] = pEP->aIPixels[i];
            }
        }

        OptimizeOne(pEP, aPixels, np, aOrgErr[p], aOrgEndPts[p], aOptEndPts[p]);
    }
}

inline void D3DX_BC6H::SwapIndices(const EncodeParams* pEP, INTEndPntPair aEndPts[], size_t aIndices[])
{

    const size_t uPartitions = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].uPartitions;
    const size_t uNumIndices = 1 << DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].uIndexPrec;
    const size_t uHighIndexBit = uNumIndices >> 1;

    for(size_t p = 0; p <= uPartitions; ++p)
    {
        size_t i = g_aFixUp[uPartitions][pEP->uShape][p];

        if(aIndices[i] & uHighIndexBit)
        {
            // high bit is set, swap the aEndPts and indices for this region
            Swap(aEndPts[p].A, aEndPts[p].B);

            for(size_t j = 0; j < NUM_PIXELS_PER_BLOCK; ++j)
                if(g_aPartitionTable[uPartitions][pEP->uShape][j] == p)
                    aIndices[j] = uNumIndices - 1 - aIndices[j];
        }
    }
}

inline void D3DX_BC6H::AssignIndices(const EncodeParams* pEP, const INTEndPntPair aEndPts[], size_t aIndices[], float aTotErr[]) const
{

    const uint8_t uPartitions = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].uPartitions;
    const uint8_t uNumIndices = 1 << DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].uIndexPrec;

    // build list of possibles
    INTColor aPalette[BC6H_MAX_REGIONS][BC6H_MAX_INDICES];

    for(size_t p = 0; p <= uPartitions; ++p)
    {
        GeneratePaletteQuantized(pEP, aEndPts[p], aPalette[p]);
        aTotErr[p] = 0;
    }

    for(size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        const uint8_t uRegion = g_aPartitionTable[uPartitions][pEP->uShape][i];

        float fBestErr = Norm(pEP->aIPixels[i], aPalette[uRegion][0]);
        aIndices[i] = 0;

        for(uint8_t j = 1; j < uNumIndices && fBestErr > 0; ++j)
        {
            float fErr = Norm(pEP->aIPixels[i], aPalette[uRegion][j]);
            if(fErr > fBestErr) break;	// error increased, so we're done searching
            if(fErr < fBestErr)
            {
                fBestErr = fErr;
                aIndices[i] = j;
            }
        }
        aTotErr[uRegion] += fBestErr;
    }
}

inline void D3DX_BC6H::QuantizeEndPts(const EncodeParams* pEP, INTEndPntPair* aQntEndPts) const
{

    const INTEndPntPair* aUnqEndPts = pEP->aUnqEndPts[pEP->uShape];
    const LDRColorA& Prec = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].RGBAPrec[0][0];
    const uint8_t uPartitions = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].uPartitions;

    for(size_t p = 0; p <= uPartitions; ++p)
    {
        aQntEndPts[p].A.r = Quantize(aUnqEndPts[p].A.r, Prec.r, pEP->bSigned);
        aQntEndPts[p].A.g = Quantize(aUnqEndPts[p].A.g, Prec.g, pEP->bSigned);
        aQntEndPts[p].A.b = Quantize(aUnqEndPts[p].A.b, Prec.b, pEP->bSigned);
        aQntEndPts[p].B.r = Quantize(aUnqEndPts[p].B.r, Prec.r, pEP->bSigned);
        aQntEndPts[p].B.g = Quantize(aUnqEndPts[p].B.g, Prec.g, pEP->bSigned);
        aQntEndPts[p].B.b = Quantize(aUnqEndPts[p].B.b, Prec.b, pEP->bSigned);
    }
}

inline void D3DX_BC6H::EmitBlock(const EncodeParams* pEP, const INTEndPntPair aEndPts[], const size_t aIndices[])
{

    const uint8_t uRealMode = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].uMode;
    const uint8_t uPartitions = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].uPartitions;
    const uint8_t uIndexPrec = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].uIndexPrec;
    const size_t uHeaderBits = uPartitions > 0 ? 82 : 65;
    const ModeDescriptor* desc = DirectX_D3DX_BC6H_ms_aDesc[pEP->uMode];
    size_t uStartBit = 0;

    while(uStartBit < uHeaderBits)
    {
        switch(desc[uStartBit].m_eField)
        {
        case M:  SetBit(uStartBit, uint8_t(uRealMode >> desc[uStartBit].m_uBit) & 0x01); break;
        case D:  SetBit(uStartBit, uint8_t(pEP->uShape >> desc[uStartBit].m_uBit) & 0x01); break;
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
        default: break;
        }
    }

    for(size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        if(IsFixUpOffset(DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].uPartitions, pEP->uShape, i))
            SetBits(uStartBit, uIndexPrec - 1, static_cast<uint8_t>( aIndices[i] ));
        else
            SetBits(uStartBit, uIndexPrec, static_cast<uint8_t>( aIndices[i] ));
    }

}

// src: PC_PDB_2019 0x141d5d900
void D3DX_BC6H::Refine(EncodeParams* pEP)
{

    const uint8_t uPartitions = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].uPartitions;

    const bool bTransformed = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].bTransformed;
    float aOrgErr[BC6H_MAX_REGIONS], aOptErr[BC6H_MAX_REGIONS];
    INTEndPntPair aOrgEndPts[BC6H_MAX_REGIONS], aOptEndPts[BC6H_MAX_REGIONS];
    size_t aOrgIdx[NUM_PIXELS_PER_BLOCK], aOptIdx[NUM_PIXELS_PER_BLOCK];

    QuantizeEndPts(pEP, aOrgEndPts);
    AssignIndices(pEP, aOrgEndPts, aOrgIdx, aOrgErr);
    SwapIndices(pEP, aOrgEndPts, aOrgIdx);

    if(bTransformed) TransformForward(aOrgEndPts);
    if(EndPointsFit(pEP, aOrgEndPts))
    {
        if(bTransformed) TransformInverse(aOrgEndPts, DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].RGBAPrec[0][0], pEP->bSigned);
        OptimizeEndPoints(pEP, aOrgErr, aOrgEndPts, aOptEndPts);
        AssignIndices(pEP, aOptEndPts, aOptIdx, aOptErr);
        SwapIndices(pEP, aOptEndPts, aOptIdx);

        float fOrgTotErr = 0.0f, fOptTotErr = 0.0f;
        for(size_t p = 0; p <= uPartitions; ++p)
        {
            fOrgTotErr += aOrgErr[p];
            fOptTotErr += aOptErr[p];
        }

        if(bTransformed) TransformForward(aOptEndPts);
        if(EndPointsFit(pEP, aOptEndPts) && fOptTotErr < fOrgTotErr && fOptTotErr < pEP->fBestErr)
        {
            pEP->fBestErr = fOptTotErr;
            EmitBlock(pEP, aOptEndPts, aOptIdx);
        }
        else if(fOrgTotErr < pEP->fBestErr)
        {
            // either it stopped fitting when we optimized it, or there was no improvement
            // so go back to the unoptimized endpoints which we know will fit
            if(bTransformed) TransformForward(aOrgEndPts);
            pEP->fBestErr = fOrgTotErr;
            EmitBlock(pEP, aOrgEndPts, aOrgIdx);
        }
    }
}
}
}   // namespace ns_DirectX_D3DX_BC6H_Refine
#pragma pop_macro("SIGN_EXTEND")

// @f4 0x141d5f110  bsgraphics/win32/directxtex/BC6HBC7.cpp:2119
namespace ns_DirectX_D3DX_BC7_Encode {
// src: PC_PDB_2019 0x141d5f110

namespace DirectX {

class HDRColorA {
public:
    float r, g, b, a;
};

class LDRColorA {
public:
    uint8_t r, g, b, a;

    LDRColorA() {}
    LDRColorA(uint8_t _r, uint8_t _g, uint8_t _b, uint8_t _a) : r(_r), g(_g), b(_b), a(_a) {}

    static uint8_t FloatToByte(float f) {
        return static_cast<uint8_t>(std::max<float>(0.0f, std::min<float>(255.0f, f * 255.0f + 0.5f)));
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

// src: PC_PDB_2019 0x141d5f110
class D3DX_BC7 {
public:
    uint8_t m_aData[16];

    struct EncodeParams {
        uint8_t uMode;
        LDREndPntPair aEndPts[64][3];
        LDRColorA aLDRPixels[16];
        const HDRColorA* const aHDRPixels;

        explicit EncodeParams(const HDRColorA* aOriginal) : aHDRPixels(aOriginal) {}
    };

    void Encode(const HDRColorA* const pIn);

private:
    static float RoughMSE(EncodeParams* pEP, size_t uShape, size_t uIndexMode);
    float Refine(const EncodeParams* pEP, size_t uShape, size_t uRotation, size_t uIndexMode);
};

// src: PC_PDB_2019 0x141d5f110
void D3DX_BC7::Encode(const HDRColorA* const pIn) {
    D3DX_BC7 Best = *this;
    float fBestErr = FLT_MAX;

    EncodeParams EP(pIn);
    for (size_t i = 0; i < 16; ++i) {
        EP.aLDRPixels[i].r = static_cast<uint8_t>(std::max<float>(0.0f, std::min<float>(255.0f, pIn[i].r * 255.0f + 0.01f)));
        EP.aLDRPixels[i].g = static_cast<uint8_t>(std::max<float>(0.0f, std::min<float>(255.0f, pIn[i].g * 255.0f + 0.01f)));
        EP.aLDRPixels[i].b = static_cast<uint8_t>(std::max<float>(0.0f, std::min<float>(255.0f, pIn[i].b * 255.0f + 0.01f)));
        EP.aLDRPixels[i].a = static_cast<uint8_t>(std::max<float>(0.0f, std::min<float>(255.0f, pIn[i].a * 255.0f + 0.01f)));
    }

    for (EP.uMode = 0; EP.uMode < 8 && fBestErr > 0.0f; ++EP.uMode) {
        size_t uShapes = static_cast<size_t>(1 << DirectX_D3DX_BC7_ms_aInfo[EP.uMode].uPartitionBits);
        size_t uRotations = static_cast<size_t>(1 << DirectX_D3DX_BC7_ms_aInfo[EP.uMode].uRotationBits);
        size_t uIndexModes = static_cast<size_t>(1 << DirectX_D3DX_BC7_ms_aInfo[EP.uMode].uIndexModeBits);
        size_t uBest = std::max<size_t>(1, uShapes >> 2);

        for (size_t uRot = 0; uRot < uRotations && fBestErr > 0.0f; ++uRot) {
            switch (uRot) {
            case 1:
                for (size_t i = 0; i < 16; ++i) std::swap(EP.aLDRPixels[i].r, EP.aLDRPixels[i].a);
                break;
            case 2:
                for (size_t i = 0; i < 16; ++i) std::swap(EP.aLDRPixels[i].g, EP.aLDRPixels[i].a);
                break;
            case 3:
                for (size_t i = 0; i < 16; ++i) std::swap(EP.aLDRPixels[i].b, EP.aLDRPixels[i].a);
                break;
            }

            for (size_t uIndexMode = 0; uIndexMode < uIndexModes && fBestErr > 0.0f; ++uIndexMode) {
                float afRoughMSE[64];
                size_t auShape[64];
                for (size_t uShape = 0; uShape < uShapes; ++uShape) {
                    afRoughMSE[uShape] = RoughMSE(&EP, uShape, uIndexMode);
                    auShape[uShape] = uShape;
                }

                for (size_t i = 0; i < uBest; ++i) {
                    for (size_t j = i + 1; j < uShapes; ++j) {
                        if (afRoughMSE[i] > afRoughMSE[j]) {
                            std::swap(afRoughMSE[i], afRoughMSE[j]);
                            std::swap(auShape[i], auShape[j]);
                        }
                    }
                }

                for (size_t i = 0; i < uBest && fBestErr > 0.0f; ++i) {
                    float fErr = Refine(&EP, auShape[i], uRot, uIndexMode);
                    if (fErr < fBestErr) {
                        fBestErr = fErr;
                        Best = *this;
                    }
                }
            }

            switch (uRot) {
            case 1:
                for (size_t i = 0; i < 16; ++i) std::swap(EP.aLDRPixels[i].r, EP.aLDRPixels[i].a);
                break;
            case 2:
                for (size_t i = 0; i < 16; ++i) std::swap(EP.aLDRPixels[i].g, EP.aLDRPixels[i].a);
                break;
            case 3:
                for (size_t i = 0; i < 16; ++i) std::swap(EP.aLDRPixels[i].b, EP.aLDRPixels[i].a);
                break;
            }
        }
    }

    *this = Best;
}

} // namespace DirectX
}   // namespace ns_DirectX_D3DX_BC7_Encode

// @f4 0x141d600b0  bsgraphics/win32/directxtex/BC6HBC7.cpp:2272
namespace ns_DirectX_D3DX_BC7_Exhaustive {
namespace DirectX
{
    struct HDRColorA;

    template<size_t N>
    class CBits
    {
    public:
        unsigned char m_aBits[N];
    };

    class LDRColorA
    {
    public:
        unsigned char r, g, b, a;

        unsigned char& operator[](size_t uElement)
        {
            switch (uElement)
            {
            case 0: return r;
            case 1: return g;
            case 2: return b;
            case 3: return a;
            default: return r;
            }
        }

        const unsigned char& operator[](size_t uElement) const
        {
            switch (uElement)
            {
            case 0: return r;
            case 1: return g;
            case 2: return b;
            case 3: return a;
            default: return r;
            }
        }
    };

    struct LDREndPntPair
    {
        LDRColorA A;
        LDRColorA B;
    };

    struct BC7ModeInfo
    {
        unsigned char uPartitions;
        unsigned char uPartitionBits;
        unsigned char uPBits;
        unsigned char uRotationBits;
        unsigned char uIndexModeBits;
        unsigned char uIndexPrec;
        unsigned char uIndexPrec2;
        LDRColorA rgbaPrec;
        LDRColorA rgbaPrecWithP;
    };

    class D3DX_BC7 : public CBits<16>
    {
    public:
        struct EncodeParams
        {
            unsigned char uMode;
            LDREndPntPair aEndPts[64][3];
            LDRColorA aLDRPixels[16];
            const HDRColorA* aHDRPixels;
        };

    private:
        float MapColors(const EncodeParams* pEP, const LDRColorA aColors[], size_t np, size_t uIndexMode, const LDREndPntPair& endPts, float fMinErr) const;
        void Exhaustive(const EncodeParams* pEP, const LDRColorA aColors[], size_t np, size_t uIndexMode, size_t ch, float& fOrgErr, LDREndPntPair& optEndPt) const;
    };
}

extern "C" const DirectX::BC7ModeInfo DirectX_D3DX_BC7_ms_aInfo_0_uIndexModeBits[];
extern "C" unsigned char& DirectX_LDRColorA_operator_index_BC6HBC7(DirectX::LDRColorA*, size_t);

// src: PC_PDB_2019 0x141d600b0
void DirectX::D3DX_BC7::Exhaustive(
    const EncodeParams* pEP,
    const LDRColorA aColors[],
    size_t np,
    size_t uIndexMode,
    size_t ch,
    float& fOrgErr,
    LDREndPntPair& optEndPt) const
{
    unsigned char uPrec = DirectX_D3DX_BC7_ms_aInfo_0_uIndexModeBits[pEP->uMode].rgbaPrec[ch];
    float fBestErr = fOrgErr;
    if (fBestErr == 0.0f)
        return;

    LDREndPntPair tmpEndPt = optEndPt;
    int alow = (std::max<int>)(0, optEndPt.A[ch] - 5);
    int ahigh = (std::min<int>)((1 << uPrec) - 1, optEndPt.A[ch] + 5);
    int blow = (std::max<int>)(0, optEndPt.B[ch] - 5);
    int bhigh = (std::min<int>)((1 << uPrec) - 1, optEndPt.B[ch] + 5);

    int aopt = 0;
    int bopt = 0;
    if (optEndPt.A[ch] <= optEndPt.B[ch])
    {
        for (int a = alow; a <= ahigh; ++a)
        {
            int b = (std::max)(a, blow);
            if (b < bhigh)
            {
                unsigned char& rA = DirectX_LDRColorA_operator_index_BC6HBC7(&tmpEndPt.A, ch);
                unsigned char& rB = DirectX_LDRColorA_operator_index_BC6HBC7(&tmpEndPt.B, ch);
                do
                {
                    rA = static_cast<unsigned char>(a);
                    rB = static_cast<unsigned char>(b);
                    float fErr = MapColors(pEP, aColors, np, uIndexMode, tmpEndPt, fBestErr);
                    if (fErr < fBestErr)
                    {
                        aopt = a;
                        bopt = b;
                        fBestErr = fErr;
                    }
                    ++b;
                } while (b < bhigh);
            }
        }
    }
    else
    {
        for (int b = blow; b < bhigh; ++b)
        {
            int a = (std::max)(b, alow);
            if (a <= ahigh)
            {
                unsigned char& rA = DirectX_LDRColorA_operator_index_BC6HBC7(&tmpEndPt.A, ch);
                unsigned char& rB = DirectX_LDRColorA_operator_index_BC6HBC7(&tmpEndPt.B, ch);
                do
                {
                    rA = static_cast<unsigned char>(a);
                    rB = static_cast<unsigned char>(b);
                    float fErr = MapColors(pEP, aColors, np, uIndexMode, tmpEndPt, fBestErr);
                    if (fErr < fBestErr)
                    {
                        aopt = a;
                        bopt = b;
                        fBestErr = fErr;
                    }
                    ++a;
                } while (a <= ahigh);
            }
        }
    }

    if (fBestErr < fOrgErr)
    {
        optEndPt.A[ch] = static_cast<unsigned char>(aopt);
        optEndPt.B[ch] = static_cast<unsigned char>(bopt);
        fOrgErr = fBestErr;
    }
}
}   // namespace ns_DirectX_D3DX_BC7_Exhaustive

// @f4 0x141d60540  bsgraphics/win32/directxtex/BC6HBC7.cpp:2342
namespace ns_DirectX_D3DX_BC7_OptimizeOne {
// src: PC_PDB_2019 0x141d60540
// src: DirectXTex (MIT, Microsoft) BC6HBC7.cpp, 2012 release: D3DX_BC7::OptimizeOne

namespace DirectX {

class HDRColorA;

class LDRColorA {
public:
  uint8_t r, g, b, a;
  const uint8_t& operator[](size_t uElement) const {
    switch (uElement) {
    case 0: return r;
    case 1: return g;
    case 2: return b;
    case 3: return a;
    default: return r;
    }
  }
  uint8_t& operator[](size_t uElement) {
    switch (uElement) {
    case 0: return r;
    case 1: return g;
    case 2: return b;
    case 3: return a;
    default: return r;
    }
  }
};

struct LDREndPntPair {
  LDRColorA A;
  LDRColorA B;
};


class D3DX_BC7 {
public:
  struct ModeInfo {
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

  struct EncodeParams {
    uint8_t uMode;
    LDREndPntPair aEndPts[64][3];
    LDRColorA aLDRPixels[16];
    const HDRColorA* aHDRPixels;
  };

private:
  static LDRColorA Quantize(const LDRColorA& c, const LDRColorA& RGBAPrec);
  // Q14: noalias keeps the best error in a register across the PerturbOne calls, as the game does
  __declspec(noalias) float PerturbOne(const EncodeParams* pEP, const LDRColorA aColors[], size_t np, size_t uIndexMode, size_t ch,
                   const LDREndPntPair& old_endpts, LDREndPntPair& new_endpts, float old_err, uint8_t do_b) const;
  void Exhaustive(const EncodeParams* pEP, const LDRColorA aColors[], size_t np, size_t uIndexMode, size_t ch,
                  float& fOrgErr, LDREndPntPair& optEndPt) const;
  void OptimizeOne(const EncodeParams* pEP, const LDRColorA aColors[], size_t np, size_t uIndexMode, float fOrgErr,
                   const LDREndPntPair& org, LDREndPntPair& opt) const;
  void OptimizeEndPoints(const EncodeParams* pEP, size_t uShape, size_t uIndexMode, const float afOrgErr[],
                         const LDREndPntPair aOrgEndPts[], LDREndPntPair aOptEndPts[]) const;
  float Refine(const EncodeParams* pEP, size_t uShape, size_t uRotation, size_t uIndexMode);
  void AssignIndices(const EncodeParams* pEP, size_t uShape, size_t uIndexMode, LDREndPntPair aEndPts[],
                     size_t aIndices[], size_t aIndices2[], float afTotErr[]) const;
  void EmitBlock(const EncodeParams* pEP, size_t uShape, size_t uRotation, size_t uIndexMode,
                 const LDREndPntPair aEndPts[], const size_t aIndex[], const size_t aIndex2[]);
};

extern D3DX_BC7::ModeInfo DirectX_D3DX_BC7_ms_aInfo[];

void D3DX_BC7::OptimizeOne(const EncodeParams* pEP, const LDRColorA aColors[], size_t np, size_t uIndexMode,
                           float fOrgErr, const LDREndPntPair& org, LDREndPntPair& opt) const
{

    float fOptErr = fOrgErr;
    opt = org;

    LDREndPntPair new_a, new_b;
    LDREndPntPair newEndPts;
    uint8_t do_b;

    // now optimize each channel separately
    for(size_t ch = 0; ch < 4; ++ch)
    {
        if(DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].RGBAPrecWithP[ch] == 0)
            continue;

        // figure out which endpoint when perturbed gives the most improvement and start there
        // if we just alternate, we can easily end up in a local minima
        float fErr0 = PerturbOne(pEP, aColors, np, uIndexMode, ch, opt, new_a, fOptErr, 0);	// perturb endpt A
        float fErr1 = PerturbOne(pEP, aColors, np, uIndexMode, ch, opt, new_b, fOptErr, 1);	// perturb endpt B

        uint8_t& copt_a = opt.A[ch];
        uint8_t& copt_b = opt.B[ch];
        uint8_t& cnew_a = new_a.A[ch];
        uint8_t& cnew_b = new_a.B[ch];

        if(fErr0 < fErr1)
        {
            if(fErr0 >= fOptErr)
                continue;
            copt_a = cnew_a;
            fOptErr = fErr0;
            do_b = 1;		// do B next
        }
        else
        {
            if(fErr1 >= fOptErr)
                continue;
            copt_b = cnew_b;
            fOptErr = fErr1;
            do_b = 0;		// do A next
        }

        // now alternate endpoints and keep trying until there is no improvement
        for( ; ; )
        {
            float fErr = PerturbOne(pEP, aColors, np, uIndexMode, ch, opt, newEndPts, fOptErr, do_b);
            if(fErr >= fOptErr)
                break;
            if(do_b == 0)
                copt_a = cnew_a;
            else
                copt_b = cnew_b;
            fOptErr = fErr;
            do_b = 1 - do_b;	// now move the other endpoint
        }
    }

    // finally, do a small exhaustive search around what we think is the global minima to be sure
    for(size_t ch = 0; ch < 4; ch++)
        Exhaustive(pEP, aColors, np, uIndexMode, ch, fOptErr, opt);
}

}
}   // namespace ns_DirectX_D3DX_BC7_OptimizeOne

// @f4 0x141d61ad0  bsgraphics/win32/directxtex/BC6HBC7.cpp:2594
namespace ns_DirectX_D3DX_BC7_Refine {
// src: PC_PDB_2019 0x141d61ad0
// src: DirectXTex (MIT, Microsoft) BC6HBC7.cpp, 2012 release: D3DX_BC7::Refine

namespace DirectX {

class HDRColorA;

class LDRColorA {
public:
  uint8_t r, g, b, a;
  LDRColorA() {}
  LDRColorA(uint8_t _r, uint8_t _g, uint8_t _b, uint8_t _a) : r(_r), g(_g), b(_b), a(_a) {}
  const uint8_t& operator[](size_t uElement) const {
    switch (uElement) {
    case 0: return r;
    case 1: return g;
    case 2: return b;
    case 3: return a;
    default: return r;
    }
  }
  uint8_t& operator[](size_t uElement) {
    switch (uElement) {
    case 0: return r;
    case 1: return g;
    case 2: return b;
    case 3: return a;
    default: return r;
    }
  }
};

struct LDREndPntPair {
  LDRColorA A;
  LDRColorA B;
};

extern const uint8_t g_aPartitionTable[3][64][16];

class D3DX_BC7 {
public:
  struct ModeInfo {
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

  struct EncodeParams {
    uint8_t uMode;
    LDREndPntPair aEndPts[64][3];
    LDRColorA aLDRPixels[16];
    const HDRColorA* aHDRPixels;
  };

private:
  static uint8_t Quantize(uint8_t comp, uint8_t uPrec) {
    uint8_t rnd = (uint8_t)std::min<uint16_t>(255, uint16_t(comp) + (1 << (7 - uPrec)));
    return rnd >> (8 - uPrec);
  }
  static LDRColorA Quantize(const LDRColorA& c, const LDRColorA& RGBAPrec) {
    LDRColorA q;
    q.r = Quantize(c.r, RGBAPrec.r);
    q.g = Quantize(c.g, RGBAPrec.g);
    q.b = Quantize(c.b, RGBAPrec.b);
    if (RGBAPrec.a)
      q.a = Quantize(c.a, RGBAPrec.a);
    else
      q.a = 255;
    return q;
  }
  float PerturbOne(const EncodeParams* pEP, const LDRColorA aColors[], size_t np, size_t uIndexMode, size_t ch,
                   const LDREndPntPair& old_endpts, LDREndPntPair& new_endpts, float old_err, uint8_t do_b) const;
  void Exhaustive(const EncodeParams* pEP, const LDRColorA aColors[], size_t np, size_t uIndexMode, size_t ch,
                  float& fOrgErr, LDREndPntPair& optEndPt) const;
  void OptimizeOne(const EncodeParams* pEP, const LDRColorA aColors[], size_t np, size_t uIndexMode, float fOrgErr,
                   const LDREndPntPair& org, LDREndPntPair& opt) const;
  void OptimizeEndPoints(const EncodeParams* pEP, size_t uShape, size_t uIndexMode, const float afOrgErr[],
                         const LDREndPntPair aOrgEndPts[], LDREndPntPair aOptEndPts[]) const;
  float Refine(const EncodeParams* pEP, size_t uShape, size_t uRotation, size_t uIndexMode);
  void AssignIndices(const EncodeParams* pEP, size_t uShape, size_t uIndexMode, LDREndPntPair aEndPts[],
                     size_t aIndices[], size_t aIndices2[], float afTotErr[]) const;
  void EmitBlock(const EncodeParams* pEP, size_t uShape, size_t uRotation, size_t uIndexMode,
                 const LDREndPntPair aEndPts[], const size_t aIndex[], const size_t aIndex2[]);
};

extern D3DX_BC7::ModeInfo DirectX_D3DX_BC7_ms_aInfo[];

inline void D3DX_BC7::OptimizeEndPoints(const EncodeParams* pEP, size_t uShape, size_t uIndexMode, const float afOrgErr[],
                                 const LDREndPntPair aOrgEndPts[], LDREndPntPair aOptEndPts[]) const
{
    const uint8_t uPartitions = DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].uPartitions;

    LDRColorA aPixels[16];

    for(size_t p = 0; p <= uPartitions; ++p)
    {
        // collect the pixels in the region
        size_t np = 0;
        for(size_t i = 0; i < 16; ++i)
            if(g_aPartitionTable[uPartitions][uShape][i] == p)
                aPixels[np++] = pEP->aLDRPixels[i];

        OptimizeOne(pEP, aPixels, np, uIndexMode, afOrgErr[p], aOrgEndPts[p], aOptEndPts[p]);
    }
}

float D3DX_BC7::Refine(const EncodeParams* pEP, size_t uShape, size_t uRotation, size_t uIndexMode)
{
    const LDREndPntPair* aEndPts = pEP->aEndPts[uShape];

    const size_t uPartitions = DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].uPartitions;

    LDREndPntPair aOrgEndPts[3];
    LDREndPntPair aOptEndPts[3];
    size_t aOrgIdx[16];
    size_t aOrgIdx2[16];
    float aOrgErr[3];
    float aOptErr[3];

    for(size_t p = 0; p <= uPartitions; p++)
    {
        aOrgEndPts[p].A = Quantize(aEndPts[p].A, DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].RGBAPrecWithP);
        aOrgEndPts[p].B = Quantize(aEndPts[p].B, DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].RGBAPrecWithP);
    }

    AssignIndices(pEP, uShape, uIndexMode, aOrgEndPts, aOrgIdx, aOrgIdx2, aOrgErr);
    OptimizeEndPoints(pEP, uShape, uIndexMode, aOrgErr, aOrgEndPts, aOptEndPts);
    {
    size_t aOptIdx[16];
    size_t aOptIdx2[16];
    AssignIndices(pEP, uShape, uIndexMode, aOptEndPts, aOptIdx, aOptIdx2, aOptErr);

    float fOrgTotErr = 0, fOptTotErr = 0;
    for(size_t p = 0; p <= uPartitions; p++)
    {
        fOrgTotErr += aOrgErr[p];
        fOptTotErr += aOptErr[p];
    }
    if(fOptTotErr < fOrgTotErr)
    {
        EmitBlock(pEP, uShape, uRotation, uIndexMode, aOptEndPts, aOptIdx, aOptIdx2);
        return fOptTotErr;
    }
    else
    {
        EmitBlock(pEP, uShape, uRotation, uIndexMode, aOrgEndPts, aOrgIdx, aOrgIdx2);
        return fOrgTotErr;
    }
    }
}

}
}   // namespace ns_DirectX_D3DX_BC7_Refine

// @f4 0x141d62d70  bsgraphics/win32/directxtex/BC6HBC7.cpp:667
namespace ns_DirectX_OptimizeRGB_BC6HBC7 {
// src: PC_PDB_2019 0x141d62d70
// src: DirectXTex jan2013 BC6HBC7.cpp, OptimizeRGB (MIT licence, Microsoft Corporation)

extern const float pC3_BC6HBC7[];   // pC3
extern const float pD3_BC6HBC7[];   // pD3
extern const float pC4_BC6HBC7[];   // pC4
extern const float pD4_BC6HBC7[];   // pD4

namespace DirectX
{

struct HDRColorA
{
    float r, g, b, a;

    HDRColorA() {}
    HDRColorA(float _r, float _g, float _b, float _a) : r(_r), g(_g), b(_b), a(_a) {}
};

static const float fEpsilon = (0.25f / 64.0f) * (0.25f / 64.0f);

template< class T >
inline static void Swap(T& a, T& b)
{
    T temp = a;
    a = b;
    b = temp;
}

float OptimizeRGB(const HDRColorA* const pPoints, HDRColorA* pX, HDRColorA* pY, size_t cSteps, size_t cPixels, const size_t* pIndex)
{
    float fError = FLT_MAX;
    const float *pC = (3 == cSteps) ? pC3_BC6HBC7 : pC4_BC6HBC7;
    const float *pD = (3 == cSteps) ? pD3_BC6HBC7 : pD4_BC6HBC7;

    HDRColorA X(1.0f, 1.0f, 1.0f, 0.0f);
    HDRColorA Y(0.0f, 0.0f, 0.0f, 0.0f);

    for(size_t iPoint = 0; iPoint < cPixels; iPoint++)
    {
        if(pPoints[pIndex[iPoint]].r < X.r) X.r = pPoints[pIndex[iPoint]].r;
        if(pPoints[pIndex[iPoint]].g < X.g) X.g = pPoints[pIndex[iPoint]].g;
        if(pPoints[pIndex[iPoint]].b < X.b) X.b = pPoints[pIndex[iPoint]].b;
        if(pPoints[pIndex[iPoint]].r > Y.r) Y.r = pPoints[pIndex[iPoint]].r;
        if(pPoints[pIndex[iPoint]].g > Y.g) Y.g = pPoints[pIndex[iPoint]].g;
        if(pPoints[pIndex[iPoint]].b > Y.b) Y.b = pPoints[pIndex[iPoint]].b;
    }

    HDRColorA AB;
    AB.r = Y.r - X.r;
    AB.g = Y.g - X.g;
    AB.b = Y.b - X.b;

    float fAB = AB.r * AB.r + AB.g * AB.g + AB.b * AB.b;

    if(fAB < FLT_MIN)
    {
        pX->r = X.r; pX->g = X.g; pX->b = X.b;
        pY->r = Y.r; pY->g = Y.g; pY->b = Y.b;
        return 0.0f;
    }

    float fABInv = 1.0f / fAB;

    HDRColorA Dir;
    Dir.r = AB.r * fABInv;
    Dir.g = AB.g * fABInv;
    Dir.b = AB.b * fABInv;

    HDRColorA Mid;
    Mid.r = (X.r + Y.r) * 0.5f;
    Mid.g = (X.g + Y.g) * 0.5f;
    Mid.b = (X.b + Y.b) * 0.5f;

    float fDir[4];
    fDir[0] = fDir[1] = fDir[2] = fDir[3] = 0.0f;

    for(size_t iPoint = 0; iPoint < cPixels; iPoint++)
    {
        HDRColorA Pt;
        Pt.r = (pPoints[pIndex[iPoint]].r - Mid.r) * Dir.r;
        Pt.g = (pPoints[pIndex[iPoint]].g - Mid.g) * Dir.g;
        Pt.b = (pPoints[pIndex[iPoint]].b - Mid.b) * Dir.b;

        float f;
        f = Pt.r + Pt.g + Pt.b; fDir[0] += f * f;
        f = Pt.r + Pt.g - Pt.b; fDir[1] += f * f;
        f = Pt.r - Pt.g + Pt.b; fDir[2] += f * f;
        f = Pt.r - Pt.g - Pt.b; fDir[3] += f * f;
    }

    float fDirMax = fDir[0];
    size_t  iDirMax = 0;

    for(size_t iDir = 1; iDir < 4; iDir++)
    {
        if(fDir[iDir] > fDirMax)
        {
            fDirMax = fDir[iDir];
            iDirMax = iDir;
        }
    }

    if(iDirMax & 2) Swap( X.g, Y.g );
    if(iDirMax & 1) Swap( X.b, Y.b );

    if(fAB < 1.0f / 4096.0f)
    {
        pX->r = X.r; pX->g = X.g; pX->b = X.b;
        pY->r = Y.r; pY->g = Y.g; pY->b = Y.b;
        return 0.0f;
    }

    float fSteps = (float) (cSteps - 1);

    for(size_t iIteration = 0; iIteration < 8; iIteration++)
    {
        HDRColorA pSteps[4];

        for(size_t iStep = 0; iStep < cSteps; iStep++)
        {
            pSteps[iStep].r = X.r * pC[iStep] + Y.r * pD[iStep];
            pSteps[iStep].g = X.g * pC[iStep] + Y.g * pD[iStep];
            pSteps[iStep].b = X.b * pC[iStep] + Y.b * pD[iStep];
        }

        Dir.r = Y.r - X.r;
        Dir.g = Y.g - X.g;
        Dir.b = Y.b - X.b;

        float fLen = (Dir.r * Dir.r + Dir.g * Dir.g + Dir.b * Dir.b);

        if(fLen < (1.0f / 4096.0f))
            break;

        float fScale = fSteps / fLen;

        Dir.r *= fScale;
        Dir.g *= fScale;
        Dir.b *= fScale;

        float d2X = 0.0f, d2Y = 0.0f;
        HDRColorA dX(0.0f, 0.0f, 0.0f, 0.0f), dY(0.0f, 0.0f, 0.0f, 0.0f);

        for(size_t iPoint = 0; iPoint < cPixels; iPoint++)
        {
            float fDot = (pPoints[pIndex[iPoint]].r - X.r) * Dir.r +
                (pPoints[pIndex[iPoint]].g - X.g) * Dir.g +
                (pPoints[pIndex[iPoint]].b - X.b) * Dir.b;

            size_t iStep;
            if(fDot <= 0.0f)
                iStep = 0;
            if(fDot >= fSteps)
                iStep = cSteps - 1;
            else
                iStep = size_t(fDot + 0.5f);

            HDRColorA Diff;
            Diff.r = pSteps[iStep].r - pPoints[pIndex[iPoint]].r;
            Diff.g = pSteps[iStep].g - pPoints[pIndex[iPoint]].g;
            Diff.b = pSteps[iStep].b - pPoints[pIndex[iPoint]].b;

            float fC = pC[iStep] * (1.0f / 8.0f);
            float fD = pD[iStep] * (1.0f / 8.0f);

            d2X  += fC * pC[iStep];
            dX.r += fC * Diff.r;
            dX.g += fC * Diff.g;
            dX.b += fC * Diff.b;

            d2Y  += fD * pD[iStep];
            dY.r += fD * Diff.r;
            dY.g += fD * Diff.g;
            dY.b += fD * Diff.b;
        }

        if(d2X > 0.0f)
        {
            float f = -1.0f / d2X;

            X.r += dX.r * f;
            X.g += dX.g * f;
            X.b += dX.b * f;
        }

        if(d2Y > 0.0f)
        {
            float f = -1.0f / d2Y;

            Y.r += dY.r * f;
            Y.g += dY.g * f;
            Y.b += dY.b * f;
        }

        if((dX.r * dX.r < fEpsilon) && (dX.g * dX.g < fEpsilon) && (dX.b * dX.b < fEpsilon) &&
            (dY.r * dY.r < fEpsilon) && (dY.g * dY.g < fEpsilon) && (dY.b * dY.b < fEpsilon))
        {
            break;
        }
    }

    pX->r = X.r; pX->g = X.g; pX->b = X.b;
    pY->r = Y.r; pY->g = Y.g; pY->b = Y.b;
    return fError;
}

}
}   // namespace ns_DirectX_OptimizeRGB_BC6HBC7

// @f4 0x141d63b90  bsgraphics/win32/directxtex/BC6HBC7.cpp:859
namespace ns_DirectX_OptimizeRGBA {
extern "C" const float pC3_BC6HBC7[4];
extern "C" const float pD3_BC6HBC7[4];
extern "C" const float pC4_BC6HBC7[4];
extern "C" const float pD4_BC6HBC7[4];

namespace DirectX {

class HDRColorA {
public:
    float r, g, b, a;

    HDRColorA() {}
    HDRColorA(float _r, float _g, float _b, float _a) : r(_r), g(_g), b(_b), a(_a) {}

    HDRColorA operator+(const HDRColorA& c) const {
        return HDRColorA(r + c.r, g + c.g, b + c.b, a + c.a);
    }
    HDRColorA operator-(const HDRColorA& c) const {
        return HDRColorA(r - c.r, g - c.g, b - c.b, a - c.a);
    }
    HDRColorA operator*(float f) const {
        return HDRColorA(r * f, g * f, b * f, a * f);
    }
    float operator*(const HDRColorA& c) const {
        return r * c.r + g * c.g + b * c.b + a * c.a;
    }
    HDRColorA& operator+=(const HDRColorA& c) {
        r += c.r;
        g += c.g;
        b += c.b;
        a += c.a;
        return *this;
    }
    HDRColorA& operator*=(float f) {
        r *= f;
        g *= f;
        b *= f;
        a *= f;
        return *this;
    }
};

// src: PC_PDB_2019 0x141d63b90
float OptimizeRGBA(
    const HDRColorA* const pPoints,
    HDRColorA* pX,
    HDRColorA* pY,
    size_t cSteps,
    size_t cPixels,
    const size_t* pIndex)
{
    const float* pC = (3 == cSteps) ? pC3_BC6HBC7 : pC4_BC6HBC7;
    const float* pD = (3 == cSteps) ? pD3_BC6HBC7 : pD4_BC6HBC7;

    HDRColorA X(1.0f, 1.0f, 1.0f, 1.0f);
    HDRColorA Y(0.0f, 0.0f, 0.0f, 0.0f);

    for (size_t iPoint = 0; iPoint < cPixels; iPoint++)
    {
        if (pPoints[pIndex[iPoint]].r < X.r) X.r = pPoints[pIndex[iPoint]].r;
        if (pPoints[pIndex[iPoint]].g < X.g) X.g = pPoints[pIndex[iPoint]].g;
        if (pPoints[pIndex[iPoint]].b < X.b) X.b = pPoints[pIndex[iPoint]].b;
        if (pPoints[pIndex[iPoint]].a < X.a) X.a = pPoints[pIndex[iPoint]].a;

        if (pPoints[pIndex[iPoint]].r > Y.r) Y.r = pPoints[pIndex[iPoint]].r;
        if (pPoints[pIndex[iPoint]].g > Y.g) Y.g = pPoints[pIndex[iPoint]].g;
        if (pPoints[pIndex[iPoint]].b > Y.b) Y.b = pPoints[pIndex[iPoint]].b;
        if (pPoints[pIndex[iPoint]].a > Y.a) Y.a = pPoints[pIndex[iPoint]].a;
    }

    HDRColorA Dir = Y - X;
    float fAB = Dir * Dir;

    if (fAB < FLT_MIN)
    {
        *pX = X;
        *pY = Y;
        return 0.0f;
    }

    float fABInv = 1.0f / fAB;
    Dir *= fABInv;
    HDRColorA Mid = (X + Y) * 0.5f;

    float fDir[8];
    fDir[0] = fDir[1] = fDir[2] = fDir[3] = fDir[4] = fDir[5] = fDir[6] = fDir[7] = 0.0f;

    for (size_t iPoint = 0; iPoint < cPixels; iPoint++)
    {
        HDRColorA Pt;
        Pt.r = (pPoints[pIndex[iPoint]].r - Mid.r) * Dir.r;
        Pt.g = (pPoints[pIndex[iPoint]].g - Mid.g) * Dir.g;
        Pt.b = (pPoints[pIndex[iPoint]].b - Mid.b) * Dir.b;
        Pt.a = (pPoints[pIndex[iPoint]].a - Mid.a) * Dir.a;

        float f;
        f = Pt.r + Pt.g + Pt.b + Pt.a; fDir[0] += f * f;
        f = Pt.r + Pt.g + Pt.b - Pt.a; fDir[1] += f * f;
        f = Pt.r + Pt.g - Pt.b + Pt.a; fDir[2] += f * f;
        f = Pt.r + Pt.g - Pt.b - Pt.a; fDir[3] += f * f;
        f = Pt.r - Pt.g + Pt.b + Pt.a; fDir[4] += f * f;
        f = Pt.r - Pt.g + Pt.b - Pt.a; fDir[5] += f * f;
        f = Pt.r - Pt.g - Pt.b + Pt.a; fDir[6] += f * f;
        f = Pt.r - Pt.g - Pt.b - Pt.a; fDir[7] += f * f;
    }

    float fDirMax = fDir[0];
    size_t iDirMax = 0;

    for (size_t iDir = 1; iDir < 8; iDir++)
    {
        if (fDir[iDir] > fDirMax)
        {
            fDirMax = fDir[iDir];
            iDirMax = iDir;
        }
    }

    if (iDirMax & 4) { float f = X.g; X.g = Y.g; Y.g = f; }
    if (iDirMax & 2) { float f = X.b; X.b = Y.b; Y.b = f; }
    if (iDirMax & 1) { float f = X.a; X.a = Y.a; Y.a = f; }

    if (fAB < 1.0f / 4096.0f)
    {
        *pX = X;
        *pY = Y;
        return 0.0f;
    }

    float fSteps = static_cast<float>(cSteps - 1);

    for (size_t iIteration = 0; iIteration < 8; iIteration++)
    {
        HDRColorA pSteps[16];

        for (size_t iStep = 0; iStep < cSteps; iStep++)
        {
            pSteps[iStep] = X * pC[iStep] + Y * pD[iStep];
        }

        Dir = Y - X;
        float fLen = Dir * Dir;

        if (fLen < (1.0f / 4096.0f))
            break;

        float fScale = fSteps / fLen;
        Dir *= fScale;

        float d2X = 0.0f;
        float d2Y = 0.0f;
        HDRColorA dX(0.0f, 0.0f, 0.0f, 0.0f);
        HDRColorA dY(0.0f, 0.0f, 0.0f, 0.0f);

        for (size_t iPoint = 0; iPoint < cPixels; iPoint++)
        {
            float fDot = (pPoints[pIndex[iPoint]] - X) * Dir;

            size_t iStep;
            if (fDot >= fSteps)
                iStep = cSteps - 1;
            else
                iStep = static_cast<size_t>(fDot + 0.5f);


            HDRColorA Diff = pSteps[iStep] - pPoints[pIndex[iPoint]];
            float fC = pC[iStep] * (1.0f / 8.0f);
            float fD = pD[iStep] * (1.0f / 8.0f);

            d2X += fC * pC[iStep];
            dX += Diff * fC;

            d2Y += fD * pD[iStep];
            dY += Diff * fD;
        }

        if (d2X > 0.0f)
        {
            float f = -1.0f / d2X;
            X += dX * f;
        }

        if (d2Y > 0.0f)
        {
            float f = -1.0f / d2Y;
            Y += dY * f;
        }

        float fEpsilon = (0.25f / 64.0f) * (0.25f / 64.0f);
        if ((dX * dX < fEpsilon) && (dY * dY < fEpsilon))
        {
            break;
        }
    }

    *pX = X;
        *pY = Y;
    return FLT_MAX;
}

} // namespace DirectX
}   // namespace ns_DirectX_OptimizeRGBA

// @f4 0x141d64ea0  bsgraphics/win32/directxtex/BC6HBC7.cpp:1025
namespace ns_DirectX_ComputeError {
// src: PC_PDB_2019 0x141d64ea0
// src: DirectXTex jan2013 BC6HBC7.cpp, ComputeError (MIT licence, Microsoft Corporation)

namespace DirectX
{

struct LDRColorA
{
    uint8_t r, g, b, a;
};

inline static float ErrorMetricRGB(const LDRColorA& a, const LDRColorA& b)
{
    float er = float(a.r) - float(b.r);
    float eg = float(a.g) - float(b.g);
    float eb = float(a.b) - float(b.b);
    return er*er + eg*eg + eb*eb;
}

inline static float ErrorMetricAlpha(const LDRColorA& a, const LDRColorA& b)
{
    float ea = float(a.a) - float(b.a);
    return ea*ea;
}

inline static float ErrorMetric(const LDRColorA& a, const LDRColorA& b)
{
    return ErrorMetricRGB(a, b) + ErrorMetricAlpha(a, b);
}

float ComputeError(const LDRColorA& pixel, const LDRColorA aPalette[], uint8_t uIndexPrec, uint8_t uIndexPrec2, size_t* pBestIndex, size_t* pBestIndex2)
{
    const size_t uNumIndices = 1 << uIndexPrec;
    const size_t uNumIndices2 = 1 << uIndexPrec2;
    float fTotalErr = 0;
    float fBestErr = FLT_MAX;

    if(pBestIndex)
        *pBestIndex = 0;
    if(pBestIndex2)
        *pBestIndex2 = 0;

    if(uIndexPrec2 == 0)
    {
        for(size_t i = 0; i < uNumIndices && fBestErr > 0; i++)
        {
            float fErr = ErrorMetric(pixel, aPalette[i]);
            if(fErr > fBestErr)
                break;
            if(fErr < fBestErr)
            {
                fBestErr = fErr;
                if(pBestIndex)
                    *pBestIndex = i;
            }
        }
        fTotalErr += fBestErr;
    }
    else
    {
        for(size_t i = 0; i < uNumIndices && fBestErr > 0; i++)
        {
            float fErr = ErrorMetricRGB(pixel, aPalette[i]);
            if(fErr > fBestErr)
                break;
            if(fErr < fBestErr)
            {
                fBestErr = fErr;
                if(pBestIndex)
                    *pBestIndex = i;
            }
        }
        fTotalErr += fBestErr;
        fBestErr = FLT_MAX;
        for(size_t i = 0; i < uNumIndices2 && fBestErr > 0; i++)
        {
            float fErr = ErrorMetricAlpha(pixel, aPalette[i]);
            if(fErr > fBestErr)
                break;
            if(fErr < fBestErr)
            {
                fBestErr = fErr;
                if(pBestIndex2)
                    *pBestIndex2 = i;
            }
        }
        fTotalErr += fBestErr;
    }

    return fTotalErr;
}

}
}   // namespace ns_DirectX_ComputeError

// @f4 0x141d65c60  bsgraphics/win32/directxtex/BC.h:251
namespace ns_DirectX_HDRColorA_Clamp {
namespace DirectX {
class HDRColorA {
public:
    float r, g, b, a;
    HDRColorA& Clamp(float fMin, float fMax);
};
// src: PC_PDB_2019 0x141d65c60
HDRColorA& HDRColorA::Clamp(float fMin, float fMax)
{
    r = std::min<float>(fMax, std::max<float>(fMin, r));
    g = std::min<float>(fMax, std::max<float>(fMin, g));
    b = std::min<float>(fMax, std::max<float>(fMin, b));
    a = std::min<float>(fMax, std::max<float>(fMin, a));
    return *this;
}
}
}   // namespace ns_DirectX_HDRColorA_Clamp
