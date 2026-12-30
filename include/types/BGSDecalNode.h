// BGSDecalNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "types/BSTempEffect.h"
#include "NiAVObject.h"
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "types/NiNode.h"

class BSTempEffect;
class NiAVObject;
class NiRTTI;

class NiCloningProcess;
class BGSDecalNode : public NiNode
{
public:
    virtual ~BGSDecalNode();
    virtual const NiRTTI *GetRTTI() const;
    void RemoveTempDecals(NiAVObject *);
    void AddDecal(BSTempEffect *);
    unsigned int GetOldestSkinnedDecalCreationFrameIndex(unsigned int &);
    void FadeSkinnedDecalAtIndex(unsigned int);

    BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator> DecalA;   // 0x140
    BSTArray<unsigned int,BSTArrayHeapAllocator> DecalCreationFrameA;   // 0x158
    bool bSkinnedNode;   // 0x170

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BGSDecalNode *, NiCloningProcess &);
    bool IsSkinnedDecalNode();
    void AttachChildEffect(BSTempEffect *, bool);
    void RemoveFromDecalList(BSTempEffect *);
    void DetachChildEffect(BSTempEffect *, NiPointer<NiAVObject> &);
    void DetachChildEffect(BSTempEffect *);
    const BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator> &QDecalA() const;
};   // 0x180
