// Functions of shared/tesforms/world/BGSLoadedReferenceCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <float.h>
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "types/TBO_InstanceData.h"
#include "types/ExtraDataList.h"
#include "types/TESObjectCELL.h"
#include "types/BSAnimationGraphEvent.h"

// @f4 0x14037abb0  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:325
namespace ns_BGSLoadedReferenceCollection_lambda_b7509ea5_operator_call {
class TESObjectREFR;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
    BSPointerHandle& operator=(const BSPointerHandle& arOther)
    {
        this->iHandle = arOther.iHandle;
        return *this;
    }
};



template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject);
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot005();
    virtual void Slot006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot050();
    virtual void Slot051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Slot076();
    virtual void Slot077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Slot112();
    virtual void Slot113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Slot139();
    virtual void Slot140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Slot161();
    virtual void Slot162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDead(bool abNotEssential) const;
    char pad08[0x8];
    uint32_t iFormFlags;
    uint32_t iFormID;
    char pad18[0x2];
    uint8_t cFormType;
    char pad1b[0x5];
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arOther) : pObject(arOther.pObject), pInstanceData(arOther.pInstanceData) {}
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};



class FindObjectIterator;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char pad30[0xE0 - 0x30];
    TESForm* pObjectReference;
    char pade8[0x100 - 0xE8];
    ExtraDataList* pExtraList;

    bool GetQuestObject() const;
    float GetDistanceSqFromPoint(const NiPoint3& arPoint) const;
    template <class T> void ForEachInventoryItem(T& arFunctor, bool abFlag) const;
};

class TESObjectCONT : public TESForm
{
public:
    bool CanActivate(TESObjectREFR* apContainerRef, TESObjectREFR* apActivator, bool abFlag);
};

enum { CONT_ID = 0x1F, ACHR_ID = 0x41 };

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    template <class A1, class A2, class A3> uint32_t Add(A1 aArg1, A2 aArg2, A3 aArg3);
};

class FindObjectIterator
{
public:
    struct ObjectData;
    uint32_t eFormType;
    TESForm* pObject;
    char pad10[0x4];
    BSPointerHandle<TESObjectREFR> hFoundRef;
    float fFoundDistSq;
    BSTArray<ObjectData, BSScrapArrayAllocator> Results;
    char pad[0x40 - 0x20 - sizeof(BSTArray<ObjectData, BSScrapArrayAllocator>)];
    NiPoint3 Position;
    float fRadius;
};

// CheckCanAccess
bool CheckCanAccess(TESObjectREFR* apRef, TESObjectREFR* apActivator);

extern "C" float real_ff7fffff;

namespace BSContainer {
enum ForEachResult { FER_STOP = 0, FER_CONTINUE = 1 };
}

struct SearchList {
    void* pHead;
    TESForm** ppFirst;
};

struct FindRefVisitor {
    FindObjectIterator* pIterator;
    TESForm*& rpLastObject;
    SearchList& rList;
    TESObjectREFR*& rpActivator;
    uint32_t& ruiFlags;
    TESObjectREFR* GetActivator() const { return rpActivator; }
};

// src: PC_PDB_2019 0x14037abb0
// Q14: the match flag is an int tested through an unsigned char cast
BSContainer::ForEachResult BGSLoadedReferenceCollection_lambda_b7509ea5_operator_call(FindRefVisitor& arSelf, void* apUnused, BSPointerHandle<TESObjectREFR>& ahRef)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    TESObjectREFR* pRef = spref;
    if (pRef) {
        if (!static_cast<bool>((pRef->iFormFlags >> 11) & 1) && !static_cast<bool>((pRef->iFormFlags >> 5) & 1) && !pRef->GetQuestObject()
            && !static_cast<bool>((pRef->iFormFlags >> 25) & 1)) {
            FindObjectIterator* pIterator = arSelf.pIterator;
            float fDistSq;
            if (0.0f < pIterator->fRadius) {
                fDistSq = pRef->GetDistanceSqFromPoint(pIterator->Position);
            } else {
                fDistSq = real_ff7fffff;
            }
            if (fDistSq < arSelf.pIterator->fRadius * arSelf.pIterator->fRadius) {
                if (arSelf.rpLastObject != *arSelf.rList.ppFirst) {
                    arSelf.pIterator->hFoundRef = ahRef;
                    arSelf.pIterator->fFoundDistSq = fDistSq;
                    TESForm* pBase = pRef->pObjectReference;
                    if (pBase->cFormType == CONT_ID) {
                        if (static_cast<TESObjectCONT*>(pBase)->CanActivate(pRef, arSelf.GetActivator(), false)
                            && ((arSelf.ruiFlags & 8) || CheckCanAccess(pRef, arSelf.GetActivator()))) {
                            pRef->ForEachInventoryItem(*arSelf.pIterator, false);
                        }
                    } else if (pRef->cFormType == ACHR_ID ? pRef : 0) {
                        if (arSelf.ruiFlags & (pRef->IsDead(false) ? 2 : 4)) {
                            pRef->ForEachInventoryItem(*arSelf.pIterator, false);
                        }
                    }
                } else {
                    TESForm* pBase = pRef->pObjectReference;
                    int bMatch;
                    if (arSelf.pIterator->pObject) {
                        bMatch = pBase == arSelf.pIterator->pObject;
                    } else {
                        bMatch = pBase->cFormType == arSelf.pIterator->eFormType;
                    }
                    if ((unsigned char)bMatch && ((arSelf.ruiFlags & 8) || CheckCanAccess(pRef, arSelf.GetActivator()))) {
                        TBO_InstanceData* pData = pRef->pExtraList->GetInstanceData();
                        arSelf.pIterator->Results.Add(ahRef, BGSObjectInstance(pRef->pObjectReference, pData), fDistSq);
                    }
                }
            }
        }
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_BGSLoadedReferenceCollection_lambda_b7509ea5_operator_call

// @f4 0x14037c5c0  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:384
namespace ns_RunEnumRefsFunc_operator_call {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) { this->m_handle = arOther.m_handle; }
};


// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    // src: reasoned name (all three coordinates equal)
    bool operator==(const NiPoint3& arOther) const
    {
        return x == arOther.x && y == arOther.y && z == arOther.z;
    }
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;                       // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope;
// it is only made from a pointer that was found, so it drops the reference without a null test)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: reasoned name (FLT_MAX, the radius that means no limit)
extern const float real_7f7fffff;

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::RunEnumRefsFunc)
    // src: reasoned name (the members: two optional spheres a reference must lie in, then the callback)
    struct RunEnumRefsFunc
    {
        const NiPoint3* pCenter;                            // 00
        float fRadius;                                      // 08
        const NiPoint3* pSecondCenter;                      // 10
        float fSecondRadius;                                // 18
        bool (*pCallback)(TESObjectREFR* apRef, void* apData);  // 20
        void* pCallbackData;                                // 28

        BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<TESObjectREFR> ahRef);
    };
}

// src: reasoned name (squared distance between two points)
inline float GetSquaredDistance(const NiPoint3& arA, const NiPoint3& arB)
{
    float fX = arA.x - arB.x;
    float fY = arA.y - arB.y;
    float fZ = arA.z - arB.z;
    return fX * fX + fY * fY + fZ * fZ;
}

// src: PC_PDB_2019 0x14037c5c0
// Runs the callback on a loaded reference that lies inside both spheres; a callback that answers yes stops the walk.
BSContainer::ForEachResult RunEnumRefsFunc::operator()(unsigned int, BSPointerHandle<TESObjectREFR> ahRef)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    NiPointer<TESObjectREFR> spfound;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spfound);
    if (spfound) {
        BSScopedHandleRef<TESObjectREFR> spref(spfound);
        if (fRadius == real_7f7fffff || GetSquaredDistance(spref->location, *pCenter) < fRadius * fRadius) {
            if (fSecondRadius == real_7f7fffff
                || (fRadius == fSecondRadius && *pCenter == *pSecondCenter)
                || GetSquaredDistance(spref->location, *pSecondCenter) < fSecondRadius * fSecondRadius) {
                if (!pCallback || pCallback(spref, pCallbackData))
                    eResult = BSContainer::kStop;
            }
        }
    }
    return eResult;
}
}   // namespace ns_RunEnumRefsFunc_operator_call

// @f4 0x14037c720  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:437
namespace ns_RunEnumRefsSimplifiedFunc_operator_call {

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-(const NiPoint3& other) const
    {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }
    float SqrLength() const { return x * x + y * y + z * z; }
};

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};







class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
};
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle(const BSUntypedPointerHandle&);
    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it (0x14000ab60).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iHandle = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

namespace
{
// Member names inferred from the distance filter and callback arguments.
class RunEnumRefsSimplifiedFunc
{
public:
    BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<TESObjectREFR> ahRef);
    const NiPoint3* pCenter;
    float fRadius;
    bool (*pCallback)(TESObjectREFR*, void*);
    void* pCallbackData;
};

// src: PC_PDB_2019 0x14037c720
BSContainer::ForEachResult RunEnumRefsSimplifiedFunc::operator()(unsigned int, BSPointerHandle<TESObjectREFR> ahRef)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (spref)
    {
        const NiPoint3& location = spref->data.Location;
        if (fRadius == FLT_MAX ||
            (location - *pCenter).SqrLength() < fRadius * fRadius)
        {
            if (!pCallback || pCallback(spref, pCallbackData))
                result = BSContainer::kStop;
        }
    }
    return result;
}
}
}   // namespace ns_RunEnumRefsSimplifiedFunc_operator_call
