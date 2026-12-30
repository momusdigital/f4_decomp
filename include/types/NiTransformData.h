// NiTransformData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"
#include "NiPointer.h"

class NiFloatKey;
class NiObject;
class NiPosKey;
class NiRTTI;
class NiRotKey;
class NiStream;

class NiTransformData : public NiObject
{
public:
    virtual ~NiTransformData();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    NiRotKey *GetRotAnim(unsigned int &, int &, unsigned char &) const;
    void ReplaceRotAnim(NiRotKey *, unsigned int, int);
    unsigned int GetNumPosKeys() const;
    NiPosKey *GetPosAnim(unsigned int &, int &, unsigned char &) const;
    void ReplacePosAnim(NiPosKey *, unsigned int, int);
    void SetPosAnim(NiPosKey *, unsigned int, int);
    unsigned int GetNumScaleKeys() const;
    NiFloatKey *GetScaleAnim(unsigned int &, int &, unsigned char &) const;
    void ReplaceScaleAnim(NiFloatKey *, unsigned int, int);
    void SetScaleAnim(NiFloatKey *, unsigned int, int);
    void GuaranteeKeysAtStartAndEnd(float, float);
    void GetSequenceData(float, float, NiPointer<NiTransformData> &);

    unsigned short m_usNumRotKeys;   // 0x10
    unsigned short m_usNumPosKeys;   // 0x12
    unsigned short m_usNumScaleKeys;   // 0x14
    int m_eRotType;   // 0x18
    int m_ePosType;   // 0x1c
    int m_eScaleType;   // 0x20
    unsigned char m_ucRotSize;   // 0x24
    unsigned char m_ucPosSize;   // 0x25
    unsigned char m_ucScaleSize;   // 0x26
    NiRotKey *m_pkRotKeys;   // 0x28
    NiPosKey *m_pkPosKeys;   // 0x30
    NiFloatKey *m_pkScaleKeys;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CleanRotAnim(NiRotKey *, unsigned int, int);
};   // 0x40
