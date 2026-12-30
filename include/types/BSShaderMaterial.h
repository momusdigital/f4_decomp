// BSShaderMaterial: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint2.h"

class BSShaderProperty;
class NiPoint2;

class BSShaderMaterial : public BSIntrusiveRefCounted
{
public:
    virtual ~BSShaderMaterial();
    virtual BSShaderMaterial *Create() const;
    virtual void CopyMembers(const BSShaderMaterial *);
    virtual unsigned int ComputeCRC32(unsigned int, bool) const;
    virtual BSShaderMaterial *GetDefault() const;
    virtual unsigned int GetFeature() const;
    virtual unsigned int GetType() const;
    virtual void ReceiveValuesFromRootMaterial(BSShaderProperty *);
    virtual bool DoIsCopy(const BSShaderMaterial *) const;
    const NiPoint2 &QTexCoordOffset() const;
    const NiPoint2 &QTexCoordScale() const;
    bool IsCopy(const BSShaderMaterial *) const;

    NiPoint2 kTexCoordOffset[2];   // 0xc
    NiPoint2 kTexCoordScale[2];   // 0x1c
    unsigned int uiHashKey;   // 0x2c
    unsigned int uiUniqueCode;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void CreateDefault();
    static void DestroyDefault();
};   // 0x38
