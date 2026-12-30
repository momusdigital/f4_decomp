// NiBSplineCompColorInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiBSplineColorInterpolator.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;

class NiBSplineCompColorInterpolator : public NiBSplineColorInterpolator
{
public:
    virtual ~NiBSplineCompColorInterpolator();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    static NiObject *CreateObject();

    float m_afCompScalars[2];   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiBSplineCompColorInterpolator *, NiCloningProcess &);
};   // 0x50
