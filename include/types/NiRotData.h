// NiRotData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"
#include "NiPointer.h"

class NiObject;
class NiRTTI;
class NiRotKey;

class NiRotData : public NiObject
{
public:
    virtual ~NiRotData();
    virtual const NiRTTI *GetRTTI() const;
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    NiRotKey *GetAnim(unsigned int &, int &, unsigned char &) const;
    void GuaranteeKeysAtStartAndEnd(float, float);
    void GetSequenceData(float, float, NiPointer<NiRotData> &);

    unsigned int m_uiNumKeys;   // 0x10
    NiRotKey *m_pkKeys;   // 0x18
    int m_eType;   // 0x20
    unsigned char m_ucKeySize;   // 0x24
};   // 0x28
