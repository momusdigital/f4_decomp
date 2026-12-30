// NiBlendColorInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiColorA.h"
#include "types/NiBlendInterpolator.h"

class NiColorA;
class NiObjectNET;
class NiRTTI;
class NiStream;

class NiCloningProcess;
class NiObject;
class NiBlendColorInterpolator : public NiBlendInterpolator
{
public:
    virtual ~NiBlendColorInterpolator();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LinkObject(NiStream &);
    bool StoreSingleValue(float, NiObjectNET *, NiColorA &);
    bool BlendValues(float, NiObjectNET *, NiColorA &);

    NiColorA m_kColorValue;   // 0x48
    bool m_bValidValue;   // 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiBlendColorInterpolator *, NiCloningProcess &);
    static NiObject *CreateObject();
};   // 0x60
