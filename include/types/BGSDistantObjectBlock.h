// BGSDistantObjectBlock: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"

class BGSTerrainNode;
class BSCullingProcess;
class BSSubIndexTriShape;
class NiCamera;
class NiNode;

class BGSDistantObjectBlock
{
public:
    void Detach();
    BSSubIndexTriShape *GetMesh(const unsigned int &) const;
    void Attach();
    static void UpdateMultiBoundVisibility(const NiCamera *, BSCullingProcess &);
    void UpdateInstanceVisibility(bool);
    void UpdateToggles();
    void UpdateLODFade(float, bool);
    static void SetMapMode(const bool);
    static void UpdateInstanceBlockVisibility(void *, bool);
    void RemoveInstanceGroups();
    void Prepare();

    BGSTerrainNode *pNode;   // 0x0
    NiPointer<NiNode> spNode;   // 0x8
    BSTArray<unsigned int,BSTArrayHeapAllocator> pInstanceGroups;   // 0x10
    bool bDoneLoading;   // 0x28
    bool bAttached;   // 0x29
    bool bPrepared;   // 0x2a

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void DisableBlockVisibility();
    static void EnableBlockVisibility();
};   // 0x30
