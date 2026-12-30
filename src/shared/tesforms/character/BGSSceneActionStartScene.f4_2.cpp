// Functions of shared/tesforms/character/BGSSceneActionStartScene in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "types/STARTSCENEACTIONDATA.h"
#include "types/BGSScene.h"

// @f4 0x1402c84f0  shared/tesforms/character/BGSSceneActionStartScene.cpp:37
namespace ns_BGSSceneActionStartScene_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};


void ClearArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator(BSTArray<STARTSCENEACTIONDATA*>& arArray, bool abDelete);

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction() {}

    unsigned int uiActorID;
    unsigned short usStartPhase;
    unsigned short usEndPhase;
    unsigned int uiFlags;
    unsigned char ucStatus;
    unsigned int uiUniqueID;
};

class BGSSceneActionStartScene : public BGSSceneAction
{
public:
    virtual ~BGSSceneActionStartScene();

    BSTArray<STARTSCENEACTIONDATA*> ScenesA;
    BGSScene* pScene;
    unsigned short usSceneStartPhase;
    bool bEndSceneSayGreeting;
};

// src: PC_PDB_2019 0x1402c84f0
BGSSceneActionStartScene::~BGSSceneActionStartScene()
{
    ClearArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator(ScenesA, true);
}
}   // namespace ns_BGSSceneActionStartScene_dtor
