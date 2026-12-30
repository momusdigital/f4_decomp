// ISynchronizedAnimationSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkbClipGenerator;
class hkbContext;

class ISynchronizedAnimationSingleton
{
public:
    virtual ~ISynchronizedAnimationSingleton();
    virtual void SynchronizedAnimationCallbackImpl(hkbClipGenerator &, const hkbContext &);
};   // 0x8
