#pragma once
// The members of TESRegionObject by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct TESRegionObject
{
    char pad00[0x8];
    void *pForm;   // 0x08
    float Data_fDensity;   // 0x10
    unsigned char Data_cCluster;   // 0x14
    unsigned char Data_cMinSlopeDegrees;   // 0x15
    unsigned char Data_cMaxSlopeDegrees;   // 0x16
    unsigned char Data_cObjectFlags;   // 0x17
    unsigned short Data_sParentRadius;   // 0x18
    unsigned short Data_sGenerateNearRadius;   // 0x1a
    float Data_fMinimumZ;   // 0x1c
    float Data_fMaximumZ;   // 0x20
    float Data_fSinkBase;   // 0x24
    float Data_fSinkVariance;   // 0x28
    float Data_fScaleVariance;   // 0x2c
    short Data_sXAngleVariance;   // 0x30
    short Data_sYAngleVariance;   // 0x32
    short Data_sZAngleVariance;   // 0x34
    char pad36[0x2];
    unsigned int Data_dVertexColor;   // 0x38
    char pad3c[0x4];
    void *pChildren;   // 0x40
    void *pParent;   // 0x48
};
}
