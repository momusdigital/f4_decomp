// BGSSceneFillerSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSceneFillerData;

class BGSSaveGameBuffer;
class BGSSceneFillerSingleton : public BSTSingletonSDM<BGSSceneFillerSingleton,BSTSingletonSDMOpStaticBuffer>
{
public:
    void UnRegisterSceneFiller(Actor &);
    void UpdateSceneFillers();
    void LoadGame(BGSLoadGameBuffer *);

    BSTArray<BGSSceneFillerData,BSTArrayHeapAllocator> SceneFillers;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void RegisterSceneFiller(Actor &);
    void SaveGame(BGSSaveGameBuffer *) const;
    void Revert(BGSLoadGameBuffer *);
};   // 0x20
