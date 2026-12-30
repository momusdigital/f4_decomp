// BSAnimationGraphChannel: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"

class BSAnimationGraphChannel : public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphChannel();
    virtual void PollChannelUpdateImpl(const bool);
    virtual void ResetImpl();
    void Reset();

    const BSFixedString ChannelName;   // 0x10
    unsigned int iValue;   // 0x18
};   // 0x20
