// BSBloodSplatterShaderProperty: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/BSShaderProperty.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiTexture;

class NiAVObject;
class BSBloodSplatterShaderProperty : public BSShaderProperty
{
public:
    virtual ~BSBloodSplatterShaderProperty();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSBloodSplatterShaderProperty *, NiCloningProcess &);

    NiPointer<NiTexture> spTexture[3];   // 0x70
    int eTextureClampMode;   // 0x88
    float *pfFadeAlpha;   // 0x90

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadTexture(unsigned int, const char *);
    NiTexture *QTexture(unsigned int) const;
    void SetAlphaSource(float *);
    static void SetFadeSourceRecurse(NiAVObject *, float *);
};   // 0x98
