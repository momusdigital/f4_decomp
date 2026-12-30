// ICheckEndReachedFunctor: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
struct PathFollowerStateUpdateData;

struct ICheckEndReachedFunctor
{
public:
    virtual ~ICheckEndReachedFunctor();
    virtual bool IsEndReached(const PathFollowerStateUpdateData &) const;
    virtual void SaveGame(BSPathingStreamWrite &) const;
    virtual void LoadGame(BSPathingStreamRead &);
};   // 0x8
