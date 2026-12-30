// NiBoolData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"
#include "NiPointer.h"

class NiBoolKey;
class NiObject;
class NiRTTI;
class NiStream;

class NiBoolData : public NiObject
{
public:
    virtual ~NiBoolData();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual bool IsEqual(NiObject *);
    NiBoolKey *GetAnim(unsigned int &, int &, unsigned char &) const;
    void ReplaceAnim(NiBoolKey *, unsigned int, int);
    void GetSequenceData(float, float, NiPointer<NiBoolData> &);

    unsigned int m_uiNumKeys;   // 0x10
    NiBoolKey *m_pkKeys;   // 0x18
    int m_eType;   // 0x20
    unsigned char m_ucKeySize;   // 0x24

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
    void GuaranteeKeysAtStartAndEnd(float, float);
};   // 0x28
