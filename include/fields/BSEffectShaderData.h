#pragma once
// The members of BSEffectShaderData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSEffectShaderData
{
    unsigned int uiRefCount;   // 0x00
    char pad04[0x4];
    void *pNodeFilterFunction;   // 0x08
    void *spBaseTexture_m_pObject;   // 0x10
    void *spPaletteTexture_m_pObject;   // 0x18
    void *spBlockOutTexture_m_pObject;   // 0x20
    int eTextureClampMode;   // 0x28
    float FillColor_r;   // 0x2c
    float FillColor_g;   // 0x30
    float FillColor_b;   // 0x34
    float FillColor_a;   // 0x38
    float RimColor_r;   // 0x3c
    float RimColor_g;   // 0x40
    float RimColor_b;   // 0x44
    float RimColor_a;   // 0x48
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
    char pad84[0x4];
};
}
