// TrianglePathWaterAndLedgeSplitter: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/GenerateNodeForArcParameters.h"
#include "types/ITrianglePathSplitter.h"

struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriLocation;
struct TrianglePathSplitData;

struct TrianglePathWaterAndLedgeSplitter : public ITrianglePathSplitter
{
public:
    virtual ~TrianglePathWaterAndLedgeSplitter();
    virtual bool ShouldSplit(const BSFastNavmeshTriLocation &, const BSFastNavmeshEdgeHandle &, const BSFastNavmeshTriLocation &, TrianglePathSplitData &);

    __declspec(align(8)) uint8_t rRequest[0x8];   // const BSPathingRequest &, 0x8
    float fActorRadius;   // 0x10
    GenerateNodeForArcParameters ArcParameters;   // 0x14
    __declspec(align(8)) uint8_t ScrapAllocatedValidators[0x20];   // BSScrapArray<ISmoothingRayValidator *>, 0x28
    __declspec(align(8)) uint8_t ScrapAllocatedGenerators[0x20];   // BSScrapArray<IPathingNodeGenerator *>, 0x48
};   // 0x68
