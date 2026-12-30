// ClusterMember: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class CombatCluster;
class CombatMember;

struct ClusterMember
{
public:
    CombatMember *pMember;   // 0x0
    const CombatCluster *pCluster;   // 0x8
    NiPoint3 Location;   // 0x10
};   // 0x20
