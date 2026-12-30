#pragma once
// The members of BSStripPSysData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSStripPSysData
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    bool m_bIsOldRotatingParticlesObject;   // 0x10
    char pad11[0x1];
    unsigned short m_usVertices;   // 0x12
    unsigned short m_usActive;   // 0x14
    char pad16[0xa];
    float m_kBound_m_kCenter_x;   // 0x20
    float m_kBound_m_kCenter_y;   // 0x24
    float m_kBound_m_kCenter_z;   // 0x28
    int m_kBound_m_iRadiusAsInt;   // 0x2c
    void *m_pkRotations;   // 0x30
    void *pPositions;   // 0x38
    void *pColors;   // 0x40
    void *m_pfRadii;   // 0x48
    void *m_pfSizes;   // 0x50
    void *m_pfRotationAngles;   // 0x58
    void *m_pkRotationAxes;   // 0x60
    void *m_pkSubTextureOffsets;   // 0x68
    void *m_pucTextureIndices;   // 0x70
    unsigned int m_uiSubTextureOffsetCount;   // 0x78
    float fAspectRatio;   // 0x7c
    float fSpeedToAspectAspect2;   // 0x80
    float fSpeedToAspectSpeed1;   // 0x84
    float fSpeedToAspectSpeed2;   // 0x88
    unsigned short usFlags;   // 0x8c
    char pad8e[0x2];
    void *m_pkParticleInfo;   // 0x90
    void *m_pfRotationSpeeds;   // 0x98
    unsigned short m_usNumAddedParticles;   // 0xa0
    unsigned short m_usAddedParticlesBase;   // 0xa2
    char pada4[0xc];
    void *pStripList;   // 0xb0
    float fStartCapSize;   // 0xb8
    float fEndCapSize;   // 0xbc
    float fPointAge;   // 0xc0
    unsigned short usMaxPointCount;   // 0xc4
    bool bDoZPrePass;   // 0xc6
    char padc7[0x9];
};
}
