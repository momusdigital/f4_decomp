// NiBlendFloatInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiBlendInterpolator.h"

class NiCloningProcess;
class NiObject;
class NiObjectNET;
class NiRTTI;
class NiStream;

class NiBlendFloatInterpolator : public NiBlendInterpolator
{
public:
    virtual ~NiBlendFloatInterpolator();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void SaveBinary(NiStream &);
    static NiObject *CreateObject();
    bool BlendValues(float, NiObjectNET *, float &);

    float m_fFloatValue;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiBlendFloatInterpolator *, NiCloningProcess &);
    bool StoreSingleValue(float, NiObjectNET *, float &);
};   // 0x50
