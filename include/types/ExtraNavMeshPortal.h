// ExtraNavMeshPortal: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "types/NAVMESH_PORTAL.h"

class ExtraNavMeshPortal : public BSExtraData
{
public:
    virtual ~ExtraNavMeshPortal();

    NAVMESH_PORTAL Portal;   // 0x18
};   // 0x28
