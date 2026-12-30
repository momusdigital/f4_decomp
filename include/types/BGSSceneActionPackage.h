// BGSSceneActionPackage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/BGSSceneAction.h"

class Actor;
class BGSLoadFormBuffer;
class BGSScene;
class BGSSceneAction;
class TESFile;
class TESPackage;

class BGSSceneActionPackage : public BGSSceneAction
{
public:
    virtual ~BGSSceneActionPackage();
    virtual bool Load(TESFile *);
    virtual void InitItem(BGSScene *);
    virtual void Copy(BGSSceneAction *);
    virtual void StartAction(BGSScene *);
    virtual void UpdateAction(BGSScene *);
    virtual void LoadGame(BGSScene *, BGSLoadFormBuffer *);
    virtual void Revert(BGSLoadFormBuffer *);
    virtual bool IsPackageActive(BGSScene *, TESPackage *, Actor *) const;
    void CalculateCurrentScenePackage(BGSScene *, Actor *);

    unsigned int iCurrentPackIndex;   // 0x20
    BSTArray<TESPackage *,BSTArrayHeapAllocator> PackagesA;   // 0x28
};   // 0x40
