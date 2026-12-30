// RaceSubGraphData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/SubGraphDataArray.h"

class IRaceSubGraphDataFunctor;
struct SubGraphData;
struct SubgraphIdentifier;

class SubGraphDataArray;
class RaceSubGraphData
{
public:
    void RemoveData(const unsigned int, const SubGraphData &);
    void RemoveDataForRace(const unsigned int);
    void InitializeData();
    const SubGraphData *RetrieveDataFromIdentifier(const SubgraphIdentifier &) const;
    void ForEachData(int, bool, IRaceSubGraphDataFunctor &) const;
    void ForEachData(unsigned int, IRaceSubGraphDataFunctor &) const;
    void ForEachData(IRaceSubGraphDataFunctor &) const;
    unsigned short GetOrCreateAddingRaceIndex(const unsigned int);
    void IncrementUseCount();
    void DecrementUseCount();

    SubGraphDataArray SubGraphDataArrayA[10];   // 0x0
    __declspec(align(8)) uint8_t OwnedRaceA[0x18];   // BSTSmallArray<unsigned int,2>, 0x1e0
    unsigned char ucUseCount;   // 0x1f8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const SubGraphDataArray &GetSubGraphDataArray(int, bool) const;
    SubGraphDataArray &GetSubGraphDataArray(int, bool);
    bool HasSubGraphData(const int &, bool) const;
    bool QInUse() const;
};   // 0x200
