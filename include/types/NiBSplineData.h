// NiBSplineData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"

class NiBSplineBasisData;
class NiObject;
class NiRTTI;
class NiStream;

class NiBSplineData : public NiObject
{
public:
    virtual ~NiBSplineData();
    virtual const NiRTTI *GetRTTI() const;
    virtual void SaveBinary(NiStream &);
    static NiObject *CreateObject();
    const short *GetCompactControlPoint(unsigned int, unsigned int, unsigned int) const;
    void GetCompactedValueDegree3(float, float *, unsigned int, NiBSplineBasisData *, unsigned int, float, float) const;

    float *m_pafControlPoints;   // 0x10
    short *m_pasCompactControlPoints;   // 0x18
    unsigned int m_uiControlPointCount;   // 0x20
    unsigned int m_uiCompactControlPointCount;   // 0x24

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int InsertControlPoints(const float *, unsigned int, unsigned int);
    unsigned int InsertAndCompactControlPoints(const float *, unsigned int, unsigned int, float &, float &);
    void GetValueDegree3(float, float *, unsigned int, NiBSplineBasisData *, unsigned int) const;
};   // 0x28
