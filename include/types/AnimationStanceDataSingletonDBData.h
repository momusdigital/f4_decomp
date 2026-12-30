// AnimationStanceDataSingletonDBData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSAnimationDBData.h"
#include "shared/SubgraphIdentifier.h"

class BSFixedString;

class AnimationStanceDataSingletonDBData : public BSAnimationDBData
{
public:
    virtual ~AnimationStanceDataSingletonDBData();
    virtual const BSFixedString &GetDBDataTypeImpl() const;

    SubgraphIdentifier IdentifierForData;   // 0x8
};   // 0x10
