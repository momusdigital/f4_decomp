// NiBSplineCompPoint3Interpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiBSplinePoint3Interpolator.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;

class NiBSplineCompPoint3Interpolator : public NiBSplinePoint3Interpolator
{
public:
    virtual ~NiBSplineCompPoint3Interpolator();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    static NiObject *CreateObject();

    float m_afCompScalars[2];   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiBSplineCompPoint3Interpolator *, NiCloningProcess &);
};   // 0x48
