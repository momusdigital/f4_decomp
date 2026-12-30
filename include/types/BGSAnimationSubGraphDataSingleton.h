// BGSAnimationSubGraphDataSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"

class IRaceSubGraphDataFunctor;
class RaceSubGraphData;
struct SubGraphData;
struct SubgraphIdentifier;

class BGSAnimationSubGraphDataSingleton : public BSTSingletonSDM<BGSAnimationSubGraphDataSingleton,BSTSingletonSDMOpStaticBuffer>
{
public:
    // src: PC_PDB_2019
    enum Role
    {
        SGR_MT,
        SGR_WEAPON,
        SGR_FURNITURE,
        SGR_IDLE,
        SGR_PIPBOY,
        SGR_COUNT,
    };

    void RemoveSubGraphData(const unsigned int, const unsigned int, const SubGraphData &);
    bool AddMatchedRace(unsigned int, unsigned int);
    void ClearSubGraphData(const unsigned int);
    bool HasSubgraphData(unsigned int, const int &, bool);
    bool RetrieveSubGraphData(unsigned int, const SubgraphIdentifier &, SubGraphData &) const;
    void ForEachDataOfRace(unsigned int, const int &, bool, IRaceSubGraphDataFunctor &) const;
    void ForEachDataOfRace(unsigned int, unsigned int, IRaceSubGraphDataFunctor &) const;
    void ForEachDataOfRace(unsigned int, IRaceSubGraphDataFunctor &) const;
    unsigned int GetOrCreateSubGraphIndex(unsigned int, bool);

    __declspec(align(8)) uint8_t RaceToSubGraphDataIndexMap[0x30];   // BSTHashMap<unsigned int,unsigned int,BSTDefaultScatterTable>, 0x8
    BSTArray<RaceSubGraphData,BSTArrayHeapAllocator> RaceSubGraphDataA;   // 0x38
    BSReadWriteLock DataLock;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void InitializeSubGraphData();
    void RemoveRaceSubGraphDataUse(unsigned int, unsigned int);
    const SubGraphData *RetrieveSubGraphDataHelper(unsigned int, const SubgraphIdentifier &) const;
};   // 0x58
