// BSTreadTransfInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/NiKeyBasedInterpolator.h"

class NiAnimationKey;
class NiCloningProcess;
class NiFloatData;
class NiObject;
class NiRTTI;
class NiStream;

class BSTreadTransfInterpolator : public NiKeyBasedInterpolator
{
public:
    virtual ~BSTreadTransfInterpolator();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual void SaveBinary(NiStream &);
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSTreadTransfInterpolator *, NiCloningProcess &);
    virtual unsigned short GetKeyChannelCount() const;
    virtual unsigned int GetKeyCount(unsigned short) const;
    virtual int GetKeyType(unsigned short) const;
    virtual int GetKeyContent(unsigned short) const;
    virtual NiAnimationKey *GetKeyArray(unsigned short) const;
    virtual unsigned char GetKeyStride(unsigned short) const;
    virtual bool GetChannelPosed(unsigned short) const;

    void *Links;   // BSTreadTransfInterpolator::LinkInfo *, 0x18
    unsigned int uiNumLinks;   // 0x20
    float fCurrLerp;   // 0x24
    float fDiffLerp;   // 0x28
    unsigned int uiLastLerpIdx;   // 0x2c
    NiPointer<NiFloatData> spLerpData;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float QDiffLerp();
};   // 0x38
