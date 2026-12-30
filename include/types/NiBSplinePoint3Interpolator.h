// NiBSplinePoint3Interpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/NiBSplineInterpolator.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;

class NiPoint3;
class NiBSplinePoint3Interpolator : public NiBSplineInterpolator
{
public:
    virtual ~NiBSplinePoint3Interpolator();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiBSplinePoint3Interpolator *, NiCloningProcess &);
    static NiObject *CreateObject();
    virtual unsigned int GetControlHandle(unsigned short) const;
    virtual void SetControlHandle(unsigned int, unsigned short);

    NiPoint3 m_kPoint3Value;   // 0x30
    unsigned int m_kPoint3CPHandle;   // 0x3c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetPoseValue(NiPoint3 &);
};   // 0x40
