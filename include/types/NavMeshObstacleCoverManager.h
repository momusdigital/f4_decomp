// NavMeshObstacleCoverManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonImplicit.h"
#include "TESForm.h"

class BSFixedString;
class BSNavmeshObstacleCoverData;
class TESBoundObject;
class TESFile;

class NavMeshObstacleCoverManager : public TESForm, public BSTSingletonImplicit<NavMeshObstacleCoverManager>
{
public:
    virtual ~NavMeshObstacleCoverManager();
    bool IsObstacle(const TESBoundObject &);
    virtual bool Load(TESFile *);
    virtual void ClearData();
    BSNavmeshObstacleCoverData *GetObstacleCoverData(const BSFixedString &, unsigned int) const;

    __declspec(align(8)) uint8_t ObstacleCoverMap[0x30];   // BSTHashMap<BSFixedString,NiPointer<BSNavmeshObstacleCoverDataArray>,BSTDefaultScatterTable, 0x20
};   // 0x50
