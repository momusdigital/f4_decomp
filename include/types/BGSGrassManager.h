// BGSGrassManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "NiPointer.h"

class BSFixedString;
class BSInstanceTriShape;
struct CreateGrassParams;
class GrassParam;
class NiNode;
class TESObjectCELL;

class BGSGrassManager : public BSTSingletonSDM<BGSGrassManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    void AddCellGrass(TESObjectCELL &, bool *);
    bool AddCellGrassFromBuffer(TESObjectCELL &);
    bool AddCellGrassFromFile(TESObjectCELL &);
    void RemoveCellGrass(TESObjectCELL &);
    void Clear();
    void ProcessAttachQueue();
    void SetEnabled(bool);
    void UpdateGrassRadius();
    static void CreateCellGrassDirectory();
    unsigned int CreateGrass(const CreateGrassParams &);
    bool CheckCreateFromDensity(float, const float *, float, float);
    BSInstanceTriShape *LoadGrassType(GrassParam *, int, int, unsigned __int64 &, BSFixedString &);

    bool bSavingData;   // 0x1
    __declspec(align(8)) uint8_t GrassTypeMap[0x30];   // BSTHashMap<unsigned __int64,GrassType *,BSTDefaultScatterTable>, 0x8
    BSNonReentrantSpinLock GrassTypeMapLock;   // 0x38
    BSNonReentrantSpinLock AttachQueueLock;   // 0x3c
    BSTArray<NiPointer<BSInstanceTriShape>,BSTArrayHeapAllocator> AttachQueue;   // 0x40
    float fGrassRadius;   // 0x58
    NiPointer<NiNode> spGrassNode;   // 0x60
    int iGrassEvalRadius;   // 0x68
    int iGrassEvalSquared;   // 0x6c
    unsigned int uiEvalChunkRadius;   // 0x70
    unsigned short *pInstanceData;   // 0x78
    bool bEnabled;   // 0x80

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ShowCellGrass(TESObjectCELL &, bool);
};   // 0x88
