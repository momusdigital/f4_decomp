// NiBSplineBasisData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"

class NiObject;
class NiRTTI;

class NiCloningProcess;
class NiBSplineBasisData : public NiObject
{
public:
    virtual ~NiBSplineBasisData();
    virtual const NiRTTI *GetRTTI() const;
    static NiObject *CreateObject();

    __declspec(align(8)) uint8_t m_kBasisDegree3[0x20];   // NiBSplineBasis<float,3>, 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiBSplineBasisData *, NiCloningProcess &);
};   // 0x30
