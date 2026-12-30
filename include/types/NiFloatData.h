// NiFloatData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"
#include "NiPointer.h"

class NiFloatKey;
class NiObject;
class NiStream;

class NiFloatData : public NiObject
{
public:
    virtual ~NiFloatData();
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    NiFloatKey *GetAnim(unsigned int &, int &, unsigned char &) const;
    void ReplaceAnim(NiFloatKey *, unsigned int, int);
    void GetSequenceData(float, float, NiPointer<NiFloatData> &);

    unsigned int m_uiNumKeys;   // 0x10
    NiFloatKey *m_pkKeys;   // 0x18
    int m_eType;   // 0x20
    unsigned char m_ucKeySize;   // 0x24

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetAnim(NiFloatKey *, unsigned int, int);
    void GuaranteeKeysAtStartAndEnd(float, float);
};   // 0x28
