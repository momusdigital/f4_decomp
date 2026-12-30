// NiBSplineInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/NiInterpolator.h"

class NiBSplineBasisData;
class NiBSplineData;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class NiBSplineInterpolator : public NiInterpolator
{
public:
    virtual ~NiBSplineInterpolator();
    virtual unsigned short GetChannelCount() const;
    virtual unsigned int GetControlPointCount(unsigned short) const;
    virtual unsigned int GetDimension(unsigned short) const;
    virtual unsigned int GetDegree(unsigned short) const;
    virtual bool GetChannelPosed(unsigned short) const;
    virtual bool UsesCompressedControlPoints() const;
    virtual unsigned int GetAllocatedSize(unsigned short) const;
    virtual unsigned int GetControlHandle(unsigned short) const;
    virtual void SetControlHandle(unsigned int, unsigned short);
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(NiBSplineInterpolator *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    void SetData(NiBSplineData *, NiBSplineBasisData *);

    float m_fStartTime;   // 0x18
    float m_fEndTime;   // 0x1c
    NiPointer<NiBSplineData> m_spData;   // 0x20
    NiPointer<NiBSplineBasisData> m_spBasisData;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    NiBSplineData *GetData() const;
};   // 0x30
