// Functions of shared/tesforms/character/BGSSceneAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "types/TESPackage.h"

// @f4 0x140597dd0  shared/tesforms/character/BGSSceneActionPackage.h:30
// src: PC_PDB_2019 0x140597dd0
// BGSSceneActionPackage::BGSSceneActionPackage() (Shared/TESForms/Character/BGSSceneAction.cpp).

// BSTArrayHeapAllocator / BSTArrayBase constructors (not declared by the shared header yet).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);


// BSTArray<TESPackage*, BSTArrayHeapAllocator> (reduced: the allocator part, then the size part).
struct PackageArray
{
    PackageArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

// src: PC_PDB_2019 (BGSSceneAction, layout reduced to what its constructor sets)
class BGSSceneAction
{
public:
    BGSSceneAction() : uiActorID(0xffffffff), uiStartPhase(0), uiEndPhase(0)
    {
        bFlagA = 0;
        bFlagB = 0;
        uiIndex = 0;
    }
    virtual ~BGSSceneAction();

    uint32_t uiActorID;      // 08
    uint32_t uiStartPhase;   // 0c
    uint32_t uiEndPhase;     // 10
    uint8_t bFlagA : 1;      // 14
    uint8_t bFlagB : 1;
    uint32_t uiIndex : 30;   // 18
};

// src: PC_PDB_2019 (BGSSceneActionPackage)
class BGSSceneActionPackage : public BGSSceneAction
{
public:
    BGSSceneActionPackage();

    unsigned int iCurrentPackIndex;     // 20
    PackageArray PackagesA;    // 28
};

BGSSceneActionPackage::BGSSceneActionPackage() : iCurrentPackIndex(0)
{
}
