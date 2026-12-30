// ExtraFollowerSwimBreadcrumbs: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSSimpleList.h"
#include "NiPoint3.h"

struct ExtraFollowerSwimBreadcrumb;
class NiPoint3;

class ExtraFollowerSwimBreadcrumbs : public BSExtraData
{
public:
    virtual ~ExtraFollowerSwimBreadcrumbs();
    bool UpdateLeaderInfo(int, NiPoint3, unsigned int);
    void RemoveFirstCrumb();

    int eLeaderState;   // 0x18
    NiPoint3 LeaderLocation;   // 0x1c
    unsigned int LeaderNavMeshID;   // 0x28
    BSSimpleList<ExtraFollowerSwimBreadcrumb *> CrumbList;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const ExtraFollowerSwimBreadcrumb *GetFirstCrumb();
};   // 0x40
