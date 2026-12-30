// NiKeyBasedInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiInterpolator.h"

class NiAnimationKey;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class NiKeyBasedInterpolator : public NiInterpolator
{
public:
    virtual ~NiKeyBasedInterpolator();
    virtual unsigned short GetKeyChannelCount() const;
    virtual unsigned int GetKeyCount(unsigned short) const;
    virtual int GetKeyType(unsigned short) const;
    virtual int GetKeyContent(unsigned short) const;
    virtual NiAnimationKey *GetKeyArray(unsigned short) const;
    virtual unsigned char GetKeyStride(unsigned short) const;
    virtual bool GetChannelPosed(unsigned short) const;
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(NiKeyBasedInterpolator *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    unsigned int GetAllocatedSize(unsigned short) const;
    NiAnimationKey *GetKeyAt(unsigned int, unsigned short) const;
    NiAnimationKey *GetAnim(unsigned int &, int &, unsigned char &, unsigned short) const;
    virtual void GetActiveTimeRangeImpl(float &, float &) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void FillDerivedValues(unsigned short);
    void GetChannelTimeRange(unsigned short, float &, float &) const;
};   // 0x18
