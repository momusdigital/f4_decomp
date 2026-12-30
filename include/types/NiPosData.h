// NiPosData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"
#include "NiPointer.h"

class NiObject;
class NiPosKey;
class NiRTTI;
class NiStream;

class NiPosData : public NiObject
{
public:
    virtual ~NiPosData();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    NiPosKey *GetAnim(unsigned int &, int &, unsigned char &) const;
    void ReplaceAnim(NiPosKey *, unsigned int, int);
    void SetAnim(NiPosKey *, unsigned int, int);
    void GetSequenceData(float, float, NiPointer<NiPosData> &);

    unsigned int m_uiNumKeys;   // 0x10
    NiPosKey *m_pkKeys;   // 0x18
    int m_eType;   // 0x20
    unsigned char m_ucKeySize;   // 0x24

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
    void GuaranteeKeysAtStartAndEnd(float, float);
};   // 0x28
