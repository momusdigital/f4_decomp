// DynamicNavmesh: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"

class NiTransform;
class TESObjectREFR;

class DynamicNavmesh : public BSTSingletonSDM<DynamicNavmesh,BSTSingletonSDMOpStaticBuffer>
{
public:
    void UpdateNavmeshTransformsForObject(const TESObjectREFR *, const NiTransform &, const unsigned char);
    void RemoveNavmeshesForObject(const TESObjectREFR *);
    void Update();
    void ForceUpdate();
    void SubmitBuildTask();

    __declspec(align(8)) uint8_t PrecutTogglesA[0x18];   // BSTArray<DynamicNavmesh::PrecutActivationRecord,BSTArrayHeapAllocator>, 0x8
    BSTArray<unsigned int,BSTArrayHeapAllocator> NewNavmeshesToPrecutA;   // 0x20
    __declspec(align(8)) uint8_t ActivePrecutIDsA[0x30];   // BSTSet<unsigned int,BSTScatterTableDefaultHashPolicy>, 0x38
    __declspec(align(8)) uint8_t OperationsA[0x18];   // BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>, 0x68
    BSSpinLock kUpdatePrecutLock;   // 0x80
    BSSpinLock kUpdateOperationsLock;   // 0x88
    void *pBuildThread;   // DynamicNavmesh::BuildThread *, 0x90
    float LastModificationTime;   // 0x98
    bool bNeedsBuild;   // 0x9c
    bool bWaitingForPathManager;   // 0x9d

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Shutdown();
    void RemoveNavmeshesForCreatedObjects();
};   // 0xa0
