// Functions of game/ai/PowerArmor in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "types/BGSConstructibleObject.h"

// @f4 0x1409d5f00  game/ai/PowerArmor.cpp:3886
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate() throw();

    uint32_t uiAllocSize : 31;
    uint32_t bLocal : 1;
};

template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator() throw()
    {
        uiAllocSize = 0;
        bLocal = 1;
    }

    void* QBuffer() throw() { return bLocal ? kData.cLocal : kData.pHeap; }
    uint32_t QAllocSize() const throw() { return uiAllocSize; }

    union {
        void* pHeap;
        char cLocal[SIZE];
    } kData;
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase {
public:
    typedef BSTSmallArrayHeapAllocator<N * sizeof(T)> Allocator;

    ~BSTSmallArray() throw()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }

    void Add(const T& arItem) throw()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->QAllocSize(), sizeof(T));
        if (uiIndex != uint32_t(-1))
            new (static_cast<T*>(this->QBuffer()) + uiIndex) T(arItem);
    }
};

class TESBoundObject;


namespace PowerArmor {
    TESForm* GetFirstRequiredItem(BGSConstructibleObject& arRecipe) throw();
}

class ObjectRefHandle {
public:
    ObjectRefHandle() throw();

    uint32_t uiHandle;
};

class TESObjectREFR;

enum ITEM_REMOVE_REASON { IRR_NONE = 0 };

struct RemoveItemData {
    RemoveItemData(TESForm* apObject, int32_t aiCount) throw()
        : pObject(apObject), iCount(aiCount), eReason(IRR_NONE), pOtherContainer(0), pDropLoc(0), pRotate(0) {}

    BSTSmallArray<uint32_t, 4> kStackData;
    TESForm* pObject;
    int32_t iCount;
    ITEM_REMOVE_REASON eReason;
    TESObjectREFR* pOtherContainer;
    const NiPoint3* pDropLoc;
    const NiPoint3* pRotate;
};

class TESObjectREFR {
public:
    virtual void Unk_00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void Unk_05();
    virtual void Unk_06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame();
    virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete(); virtual void SetAltered();
    virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void Unk_32(); virtual void Unk_33(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag();
    virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate(); virtual void SetFormID();
    virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void Unk_4C(); virtual void Unk_4D();
    virtual void IsTalking(); virtual void ForceEditorLocation(); virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue(); virtual void SetActorCause();
    virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual ObjectRefHandle RemoveItem(RemoveItemData& arData) throw();
};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

// The lambda in PowerArmor.cpp that removes the first component of the armor's recipe (its own name cannot be spelled).
struct lambda_5211d43015a6aeaf6b12b8eacc684276 {
    TESForm*& rpArmor;
    bool& rbFound;
    TESObjectREFR*& rpContainer;

    BSContainer::ForEachResult operator()(TESForm* apForm) const throw();
};

// src: PC_PDB_2019 0x1409d5f00
BSContainer::ForEachResult lambda_5211d43015a6aeaf6b12b8eacc684276::operator()(TESForm* apForm) const throw()
{
    if (apForm && apForm->cFormType == 0x8F && !((uint8_t)(apForm->iFormFlags >> 5) & 1)) {
        BGSConstructibleObject* pRecipe = static_cast<BGSConstructibleObject*>(apForm);
        if (pRecipe->pCreatedItem && pRecipe->pCreatedItem->iFormID == rpArmor->iFormID) {
            rbFound = true;
            if (TESForm* pItem = PowerArmor::GetFirstRequiredItem(*pRecipe)) {
                RemoveItemData data(pItem, 1);
                data.kStackData.Add(0);
                rpContainer->RemoveItem(data);
            }
        }
    }
    return rbFound ? BSContainer::kStop : BSContainer::kContinue;
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
