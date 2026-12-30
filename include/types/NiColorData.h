// NiColorData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"
#include "NiPointer.h"

class NiColorKey;
class NiObject;
class NiRTTI;

class NiColorData : public NiObject
{
public:
    virtual ~NiColorData();
    virtual const NiRTTI *GetRTTI() const;
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    NiColorKey *GetAnim(unsigned int &, int &, unsigned char &) const;
    void ReplaceAnim(NiColorKey *, unsigned int, int);
    void GetSequenceData(float, float, NiPointer<NiColorData> &);

    unsigned int m_uiNumKeys;   // 0x10
    NiColorKey *m_pkKeys;   // 0x18
    int m_eType;   // 0x20
    unsigned char m_ucKeySize;   // 0x24

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void GuaranteeKeysAtStartAndEnd(float, float);
};   // 0x28
