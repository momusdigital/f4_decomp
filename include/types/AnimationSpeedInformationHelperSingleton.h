// AnimationSpeedInformationHelperSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"

class AnimationSpeedInformation;
struct SubgraphIdentifier;

class AnimationSpeedInformationHelperSingleton : public BSTSingletonSDM<AnimationSpeedInformationHelperSingleton,BSTSingletonSDMOpStaticBuffer>
{
public:
    bool AddSpeedInformationForSubgraph(const SubgraphIdentifier &, const AnimationSpeedInformation *);
    void RemoveSpeedInformationForSubgraph(const SubgraphIdentifier &);

    __declspec(align(8)) uint8_t SpeedInfoMap[0x30];   // BSTHashMap<SubgraphIdentifier,AnimationSpeedInformation const *,BSTDefaultScatterTable>, 0x8
    BSReadWriteLock InternalsLock;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const AnimationSpeedInformation *GetSpeedInformationForSubgraph(const SubgraphIdentifier &) const;
};   // 0x40
