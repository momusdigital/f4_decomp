// ITrianglePathSplitter: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriLocation;
struct TrianglePathSplitData;

struct ITrianglePathSplitter
{
public:
    virtual ~ITrianglePathSplitter();
    virtual bool ShouldSplit(const BSFastNavmeshTriLocation &, const BSFastNavmeshEdgeHandle &, const BSFastNavmeshTriLocation &, TrianglePathSplitData &);
    virtual void GetRayValidatorAndNodeGeneratorForSegment();
};   // 0x8
