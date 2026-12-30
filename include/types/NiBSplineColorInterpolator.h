// NiBSplineColorInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiColorA.h"
#include "types/NiBSplineInterpolator.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;

class NiColorA;
class NiBSplineColorInterpolator : public NiBSplineInterpolator
{
public:
    virtual ~NiBSplineColorInterpolator();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiBSplineColorInterpolator *, NiCloningProcess &);
    static NiObject *CreateObject();
    virtual unsigned int GetDimension(unsigned short) const;
    virtual unsigned int GetDegree(unsigned short) const;
    virtual unsigned int GetControlHandle(unsigned short) const;
    virtual void SetControlHandle(unsigned int, unsigned short);

    NiColorA m_kColorAValue;   // 0x30
    unsigned int m_kColorACPHandle;   // 0x40
    unsigned int m_kBasisHandle;   // 0x44

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetPoseValue(NiColorA &);
};   // 0x48
