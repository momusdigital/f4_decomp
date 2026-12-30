// ExtraObjectSavedUnrecoverableSubgraphs: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class ExtraObjectSavedUnrecoverableSubgraphs : public BSExtraData
{
public:
    virtual ~ExtraObjectSavedUnrecoverableSubgraphs();

    __declspec(align(8)) uint8_t SavedActiveButReleasedSubgraphA[0x80];   // BSTSmallArray<SubGraphData,1>, 0x18
    __declspec(align(8)) uint8_t SavedActiveButReleasedSubgraphHandleA[0x18];   // BSTSmallArray<SubgraphHandle,1>, 0x98
    __declspec(align(8)) uint8_t SavedLoadedButToBeReplacedSubgraphA[0x80];   // BSTSmallArray<SubGraphData,1>, 0xb0
};   // 0x130
