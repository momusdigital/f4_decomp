// BSBlendTreadTransfInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiBlendInterpolator.h"

class NiCloningProcess;
class NiObject;
class NiObjectNET;
class NiQuatTransform;
class NiRTTI;

class BSBlendTreadTransfInterpolator : public NiBlendInterpolator
{
public:
    virtual ~BSBlendTreadTransfInterpolator();
    virtual const NiRTTI *GetRTTI() const;
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &);
    bool StoreSingleValue(float, NiObjectNET *, NiQuatTransform &);
    bool BlendValues(float, NiObjectNET *, NiQuatTransform &);

    float fCurrLerp;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSBlendTreadTransfInterpolator *, NiCloningProcess &);
    float QCurrLerp();
};   // 0x50
