#pragma once
#include "f4_common.h"

class BGSSaveGameBuffer;
class CombatCluster;
class CombatGroup;
class BGSLoadGameBuffer;
struct CombatMember {           // src: PDB 1.10.155
    unsigned int handle;
    char pad[20];

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void MergeData(const CombatMember &);
    const CombatCluster *QActiveCluster() const;
    void SetCluster(CombatCluster *, bool);
    void SaveGame(BGSSaveGameBuffer *, const CombatGroup *) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadGame(BGSLoadGameBuffer *, CombatGroup *);
};
