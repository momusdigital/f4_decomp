// BSAudioListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class NiPoint3;

class BSAudioListener
{
public:
    virtual ~BSAudioListener();
    virtual void SetPosition(const NiPoint3 &);
    virtual void SetOrientation(const NiPoint3 &, const NiPoint3 &);

    NiPoint3 ListenerPosition;   // 0x8
    NiPoint3 FrontOrientation;   // 0x14
    NiPoint3 TopOrientation;   // 0x20
    NiPoint3 vVelocity;   // 0x2c
    unsigned __int64 uiTimeLastUpdated;   // 0x38
    float fVelocity;   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const NiPoint3 &GetTopOrientation() const;
};   // 0x48
