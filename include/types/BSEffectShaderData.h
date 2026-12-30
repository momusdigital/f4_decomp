// BSEffectShaderData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPointer.h"
#include "shared/NiColorA.h"

class NiTexture;

class NiColorA;
class BSEffectShaderData : public BSIntrusiveRefCounted
{
public:
    void *pNodeFilterFunction;   // function *, 0x8
    NiPointer<NiTexture> spBaseTexture;   // 0x10
    NiPointer<NiTexture> spPaletteTexture;   // 0x18
    NiPointer<NiTexture> spBlockOutTexture;   // 0x20
    int eTextureClampMode;   // 0x28
    NiColorA FillColor;   // 0x2c
    NiColorA RimColor;   // 0x3c
    float fBaseFillScale;   // 0x4c
    float fBaseFillAlpha;   // 0x50
    float fBaseRimAlpha;   // 0x54
    float fUOffset;   // 0x58
    float fVOffset;   // 0x5c
    float fUScale;   // 0x60
    float fVScale;   // 0x64
    float fEdgeExponent;   // 0x68
    float fBoundDiameter;   // 0x6c
    int eSrcBlend;   // 0x70
    int eDestBlend;   // 0x74
    int eZTestFunc;   // 0x78
    unsigned char ucAlphaTestRef;   // 0x7c
    bool bGrayscaleToColor;   // 0x7d
    bool bGrayscaleToAlpha;   // 0x7e
    bool bIgnoreTextureAlpha;   // 0x7f
    bool bBaseTextureProjectedUVs;   // 0x80
    bool bIgnoreBaseGeomTexAlpha;   // 0x81
    bool bLighting;   // 0x82
    bool bAlpha;   // 0x83

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    NiTexture *QBaseTexture() const;
    void SetBaseTexture(NiTexture *);
    NiTexture *QPaletteTexture() const;
    void SetPaletteTexture(NiTexture *);
    NiTexture *QBlockOutTexture() const;
    void SetBlockOutTexture(NiTexture *);
    const NiColorA &QFillColor() const;
    void SetBaseFillScale(float);
    void SetFillAlpha(float);
    float QBaseFillAlpha() const;
    void SetBaseFillAlpha(float);
    void SetRimAlpha(float);
    float QBaseRimAlpha() const;
    void SetBaseRimAlpha(float);
    float QUOffset() const;
    void SetUOffset(float);
    float QVOffset() const;
    void SetVOffset(float);
    void SetUScale(float);
    void SetVScale(float);
    void SetEdgeExponent(float);
    void SetBoundDiameter(float);
    void SetAlphaSrcBlend(unsigned int);
    int QAlphaDestBlend() const;
    void SetAlphaDestBlend(unsigned int);
    void SetZTestFunc(int);
    void SetAlphaTestRef(unsigned int);
    void SetGrayscaleToColor(bool);
    bool QGrayscaleToColor() const;
    void SetGrayscaleToAlpha(bool);
    bool QGrayscaleToAlpha() const;
    void SetIgnoreTextureAlpha(bool);
    bool QIgnoreTextureAlpha() const;
    void SetBaseTextureProjectedUVs(bool);
    bool QBaseTextureProjectedUVs() const;
    void SetIgnoreBaseGeometryTextureAlpha(bool);
    bool QIgnoreBaseGeometryTextureAlpha() const;
    void SetLighting(bool);
    bool QLighting() const;
    void SetAlpha(bool);
    bool QAlpha() const;
    void SetNodeFilterFunction(void *);
    void *QNodeFilterFunction() const;
};   // 0x88
