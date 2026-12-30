// DecalData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/DECAL_DATA_DATA.h"

class DecalData
{
public:
    DECAL_DATA_DATA Data;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Copy(DecalData *);
    float GetDecalMinWidth() const;
    float GetDecalMaxWidth() const;
    float GetDecalShininess() const;
    bool HasParallaxShadows() const;
    bool GetAlphaBlending() const;
    bool GetAlphaTesting() const;
    bool GetDoNotSubdivide() const;
    bool QMultiplicativeBlending() const;
    float GetDecalParallaxScale() const;
    unsigned char GetDecalParallaxPasses() const;
    unsigned int GetDecalColor() const;
};   // 0x24
