// NiPSysEmitterCtlrData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"

class NiBoolKey;
class NiFloatKey;
class NiObject;
class NiRTTI;
class NiStream;

class NiPSysEmitterCtlrData : public NiObject
{
public:
    virtual ~NiPSysEmitterCtlrData();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    static NiObject *CreateObject();
    void ReplaceBirthRateKeys(NiFloatKey *, unsigned int, int);
    void ReplaceEmitterActiveKeys(NiBoolKey *, unsigned int, int);

    unsigned int m_uiNumBirthRateKeys;   // 0x10
    NiFloatKey *m_pkBirthRateKeys;   // 0x18
    int m_eBirthRateKeyType;   // 0x20
    unsigned char m_ucBirthRateSize;   // 0x24
    unsigned int m_uiNumEmitterActiveKeys;   // 0x28
    NiBoolKey *m_pkEmitterActiveKeys;   // 0x30
    int m_eEmitterActiveKeyType;   // 0x38
    unsigned char m_ucEmitterActiveSize;   // 0x3c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void GuaranteeKeysAtStartAndEnd(float, float);
};   // 0x40
