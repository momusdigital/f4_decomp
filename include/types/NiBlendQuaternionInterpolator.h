// NiBlendQuaternionInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiQuaternion.h"
#include "types/NiBlendInterpolator.h"

class NiObject;
class NiObjectNET;
class NiQuaternion;
class NiRTTI;
class NiStream;

class NiCloningProcess;
class NiBlendQuaternionInterpolator : public NiBlendInterpolator
{
public:
    virtual ~NiBlendQuaternionInterpolator();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    static NiObject *CreateObject();
    bool BlendValues(float, NiObjectNET *, NiQuaternion &);

    NiQuaternion m_kQuaternionValue;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiBlendQuaternionInterpolator *, NiCloningProcess &);
    bool StoreSingleValue(float, NiObjectNET *, NiQuaternion &);
};   // 0x58
