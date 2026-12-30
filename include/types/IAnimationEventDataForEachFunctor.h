// IAnimationEventDataForEachFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct ImportantEventData;

class IAnimationEventDataForEachFunctor
{
public:
    virtual ~IAnimationEventDataForEachFunctor();
    virtual int AnimationEventDataOperator(const ImportantEventData &);
};   // 0x8
