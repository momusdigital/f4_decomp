// AnimationSpeedInformationDBData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSAnimationDBData.h"
#include "shared/SubgraphIdentifier.h"
#include "types/AnimationSpeedInformation.h"

class BSFixedString;

class AnimationSpeedInformationDBData : public AnimationSpeedInformation, public BSAnimationDBData
{
public:
    virtual ~AnimationSpeedInformationDBData();
    virtual const BSFixedString &GetDBDataTypeImpl() const;

    SubgraphIdentifier IdentifierForData;   // 0x38
};   // 0x40
