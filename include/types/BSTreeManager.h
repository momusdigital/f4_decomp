// BSTreeManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "NiPoint2.h"
#include "NiPointer.h"

class BSCullingProcess;
class BSLeafAnimNode;
class BSTreeNode;
class NiAVObject;
class TESObjectTREE;

struct BaseTreeData;
class NiPoint2;
class BSTreeManager : public BSTSingletonSDM<BSTreeManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    // src: PC_PDB_2019
    enum etTreePart
    {
        TREE_PART_TRUNK,
        TREE_PART_BRANCH,
        TREE_PART_LEAF,
    };

    void AddSkinnedTree(BSTreeNode *);
    void AddTree(BSLeafAnimNode *);
    void RemoveTree(NiAVObject *);
    void RemoveAllTrees();
    void Update(BSCullingProcess *, bool);
    void UpdateTreeVisibility(BSCullingProcess *);
    void UpdateTreeAnimations(float);
    void SetTreeFlexibility(TESObjectTREE *, float, int);

    bool bTreesEnabled;   // 0x1
    bool bTreeAnimationsEnabled;   // 0x2
    bool m_bForceFullDetail;   // 0x3
    void *pICamera;   // BSTreeManager::IQueryCullingCamera *, 0x8
    BSSpinLock kSkinnedLock;   // 0x10
    BSSpinLock kTreeLock;   // 0x18
    BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator> kSkinnedTreeList;   // 0x20
    BSTArray<BSTreeNode *,BSTArrayHeapAllocator> kSortedVisibleTreeA;   // 0x38
    BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator> kTreeList;   // 0x50
    unsigned int uiNumSkinnedTreesUpdated;   // 0x68
    unsigned int uiNumTreesUpdated;   // 0x6c
    NiPoint2 kWindDir;   // 0x70
    float fWindStrength;   // 0x78
    float fLastUpdateTime;   // 0x7c
    float fLodDistSqr;   // 0x80

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetCullingCamera(void *);
    bool QTreesEnabled();
    void SetTreesEnabled(bool);
    void UpdateBranchAnimations(BSTreeNode *, TESObjectTREE *, BaseTreeData *) const;
    void SetWindDirection(const NiPoint2 &);
    void SetWindMagnitude(float);
};   // 0x88
