// NiBlendPoint3Interpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/NiBlendInterpolator.h"

class NiCloningProcess;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiRTTI;

class NiBlendPoint3Interpolator : public NiBlendInterpolator
{
public:
    virtual ~NiBlendPoint3Interpolator();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    static NiObject *CreateObject();
    bool StoreSingleValue(float, NiObjectNET *, NiPoint3 &);
    bool BlendValues(float, NiObjectNET *, NiPoint3 &);

    NiPoint3 m_kPoint3Value;   // 0x48
    bool m_bValidValue;   // 0x54

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiBlendPoint3Interpolator *, NiCloningProcess &);
};   // 0x58
