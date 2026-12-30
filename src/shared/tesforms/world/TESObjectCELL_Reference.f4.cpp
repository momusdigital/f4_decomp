// Functions of shared/tesforms/world/TESObjectCELL_Reference in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "BaseFormComponent.h"
#include "NiBound.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include <new>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <memory>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "OBJ_REFR.h"
#include "NiTransform.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/HandleManager.h"
#include "TESObjectREFR.h"
#include "shared/NiColor.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "NiPoint3A.h"
#include "BSFaceGenAnimationData.h"
#include "BSNonReentrantSpinLock.h"
#include "TESFileContainer.h"
#include "shared/BGSLocalizedString.h"
#include "BSTSingletonSDM.h"
#include "fields/TESObjectCELL.h"
#include "fields/TESObjectREFR.h"
#include "types/NiNode.h"
#include "types/TESRegion.h"
#include "shared/QueuedFile.h"
#include "types/ExtraDataList.h"
#include "types/INTERIOR_DATA.h"
#include "types/TESObjectLAND.h"
#include "types/NavMeshArray.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSLight.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSFogProperty.h"
#include "types/NiCollisionObject.h"
#include "types/TESObject.h"
#include "types/TESFullName.h"
#include "types/NiExtraDataContainer.h"

// @f4 0x1403e1000  shared/tesforms/world/TESObjectCELL_Reference.cpp:1868
namespace ns_TESObjectCELL_QueueAttachChild {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern void* BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager;


struct NiNode
{
    virtual void Slot0();
    virtual void Destroy() throw();
    long m_uiRefCount;       // 0x08
    char pad0c[0x28 - 0xc];
    NiNode* m_pkParent;
};
void QueuedCellAttachManager_UnqueueAttach_TESObjectCELL_Reference(void* manager, void* object) throw();
void QueuedCellAttachManager_QueueAttach(void* manager, NiNode** parent, void* object, uint8_t flag) throw();

class TESObjectREFR
{
public:
    virtual void Slot0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot5();
    virtual void Slot6();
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
    virtual void Slot50();
    virtual void Slot51();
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
    virtual void Slot76();
    virtual void Slot77();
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
    virtual void* GetData();
};

struct Scope
{
    uint32_t saved;
    Scope(uint32_t v) throw() { saved = etMemContextS; etMemContextS = v; }
    ~Scope() throw() { etMemContextS = saved; }
};

void TESObjectCELL_QueueAttachChild(TESObjectREFR* apRef, NiNode* apParent, bool aMultiboundTest)
{
    Scope scope(0x67);
    if (apRef)
    {
        NiNode* data = (NiNode*)apRef->GetData();
        if (data)
        {
            if (data->m_pkParent == apParent)
            {
                QueuedCellAttachManager_UnqueueAttach_TESObjectCELL_Reference(BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager, apRef);
            }
            else
            {
                NiNode* ref = apParent;
                if (ref)
                    _InterlockedIncrement(&ref->m_uiRefCount);
                QueuedCellAttachManager_QueueAttach(BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager, &ref, apRef, aMultiboundTest);
                NiNode* p = ref;
                if (p && AtomicDecrement(&p->m_uiRefCount) == 0)
                    p->Destroy();
            }
        }
    }
}
}   // namespace ns_TESObjectCELL_QueueAttachChild

// @f4 0x1403e10d0  shared/tesforms/world/TESObjectCELL_Reference.cpp:1893
namespace ns_TESObjectCELL_UnqueueAttachChild {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern void* BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager;

class Object
{
public:
    virtual void Slot0();
};

void QueuedCellAttachManager_UnqueueAttach_TESObjectCELL_Reference(void* manager, void* object);

class TESObjectREFR
{
public:
    virtual void Slot0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot5();
    virtual void Slot6();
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
    virtual void Slot50();
    virtual void Slot51();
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
    virtual void Slot76();
    virtual void Slot77();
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
    virtual void* GetData();
};

struct Scope
{
    uint32_t saved;
    Scope(uint32_t v) throw() { saved = etMemContextS; etMemContextS = v; }
    ~Scope() throw() { etMemContextS = saved; }
};
void TESObjectCELL_UnqueueAttachChild(TESObjectREFR* apRef)
{
    Scope scope(0x67);
    if (apRef && apRef->GetData())
        QueuedCellAttachManager_UnqueueAttach_TESObjectCELL_Reference(BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager, apRef);
}
}   // namespace ns_TESObjectCELL_UnqueueAttachChild

// @f4 0x1403e1790  shared/tesforms/world/TESObjectCELL_Reference.cpp:2095
namespace ns_TESObjectCELL_RemoveAnimatedRef {
// src: PC_PDB_2019 0x1403e1790

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) {}
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](int aiIndex) { return static_cast<T*>(data)[aiIndex]; }
    void RemoveAt(uint32_t auiIndex)
    {
        if (size == 1) {
            if (data)
                size = 0;
        } else {
            MoveItems(data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }
};


struct AnimatedRefEntry {
    BSPointerHandle<TESObjectREFR> hRef;
    uint32_t uiData;
};

struct LOADED_CELL_DATA {
    unsigned char pad000[0xf0];
    BSTArray<AnimatedRefEntry> AnimatedRefs;                  // 0xf0
    BSTArray<BSPointerHandle<TESObjectREFR> > AnimatedRefHandles;   // 0x108
};

bool RemoveFirstEqual_TESObjectCELL_Reference(BSTArray<BSPointerHandle<TESObjectREFR> >& arArray, const BSPointerHandle<TESObjectREFR>& arItem);

class TESObjectCELL {
public:
    void RemoveAnimatedRef(BSPointerHandle<TESObjectREFR> ahRef, TESObjectREFR& arRef, bool abCheckQueue);
    static void QueueAnimatedRefOperation(TESObjectREFR* apRef, bool abAdd);
    void KillRefVelocities(TESObjectREFR& arRef);

    unsigned char pad000[0xd0];
    LOADED_CELL_DATA* pLoadedData;   // 0xd0
};

void TESObjectCELL::RemoveAnimatedRef(BSPointerHandle<TESObjectREFR> ahRef, TESObjectREFR& arRef, bool abCheckQueue)
{
    MemoryContextScope kContext(0x67);
    if (pLoadedData) {
        if (abCheckQueue)
            QueueAnimatedRefOperation(&arRef, false);
        BSTArray<AnimatedRefEntry>& kArray = pLoadedData->AnimatedRefs;
        BSPointerHandle<TESObjectREFR> hRef(ahRef);
        uint32_t uiIndex = 0xFFFFFFFF;
        uint32_t uiSize = kArray.GetSize();
        for (uint32_t i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i) {
            if (kArray[i].hRef == hRef)
                uiIndex = i;
        }
        if (uiIndex != 0xFFFFFFFF)
            kArray.RemoveAt(uiIndex);
        bool bRemoved = RemoveFirstEqual_TESObjectCELL_Reference(pLoadedData->AnimatedRefHandles, ahRef);
        bRemoved |= uiIndex != 0xFFFFFFFF;
        if (bRemoved)
            KillRefVelocities(arRef);
    }
}
}   // namespace ns_TESObjectCELL_RemoveAnimatedRef

// @f4 0x1403e19d0  shared/tesforms/world/TESObjectCELL_Reference.cpp:2077
namespace ns_TESObjectCELL_AddFlickeringLight {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

// src: PC_PDB_2019 (class name).  Virtual slots this unit does not call are placeholders.
class NiAVObject {
public:
    virtual void VirtualFunction000();
    virtual void VirtualFunction008();
    virtual void VirtualFunction010();
    virtual void VirtualFunction018();
    virtual NiAVObject* IsLight();
};


// src: PC_PDB_2019 (class name).  Virtual slots this unit does not call are placeholders.
class TESObjectREFR {
public:
    virtual void VirtualFunction000();
    virtual void VirtualFunction008();
    virtual void VirtualFunction010();
    virtual void VirtualFunction018();
    virtual void VirtualFunction020();
    virtual void VirtualFunction028();
    virtual void VirtualFunction030();
    virtual void VirtualFunction038();
    virtual void VirtualFunction040();
    virtual void VirtualFunction048();
    virtual void VirtualFunction050();
    virtual void VirtualFunction058();
    virtual void VirtualFunction060();
    virtual void VirtualFunction068();
    virtual void VirtualFunction070();
    virtual void VirtualFunction078();
    virtual void VirtualFunction080();
    virtual void VirtualFunction088();
    virtual void VirtualFunction090();
    virtual void VirtualFunction098();
    virtual void VirtualFunction0A0();
    virtual void VirtualFunction0A8();
    virtual void VirtualFunction0B0();
    virtual void VirtualFunction0B8();
    virtual void VirtualFunction0C0();
    virtual void VirtualFunction0C8();
    virtual void VirtualFunction0D0();
    virtual void VirtualFunction0D8();
    virtual void VirtualFunction0E0();
    virtual void VirtualFunction0E8();
    virtual void VirtualFunction0F0();
    virtual void VirtualFunction0F8();
    virtual void VirtualFunction100();
    virtual void VirtualFunction108();
    virtual void VirtualFunction110();
    virtual void VirtualFunction118();
    virtual void VirtualFunction120();
    virtual void VirtualFunction128();
    virtual void VirtualFunction130();
    virtual void VirtualFunction138();
    virtual void VirtualFunction140();
    virtual void VirtualFunction148();
    virtual void VirtualFunction150();
    virtual void VirtualFunction158();
    virtual void VirtualFunction160();
    virtual void VirtualFunction168();
    virtual void VirtualFunction170();
    virtual void VirtualFunction178();
    virtual void VirtualFunction180();
    virtual void VirtualFunction188();
    virtual void VirtualFunction190();
    virtual void VirtualFunction198();
    virtual void VirtualFunction1A0();
    virtual void VirtualFunction1A8();
    virtual void VirtualFunction1B0();
    virtual void VirtualFunction1B8();
    virtual void VirtualFunction1C0();
    virtual void VirtualFunction1C8();
    virtual void VirtualFunction1D0();
    virtual void VirtualFunction1D8();
    virtual void VirtualFunction1E0();
    virtual void VirtualFunction1E8();
    virtual void VirtualFunction1F0();
    virtual void VirtualFunction1F8();
    virtual void VirtualFunction200();
    virtual void VirtualFunction208();
    virtual void VirtualFunction210();
    virtual void VirtualFunction218();
    virtual void VirtualFunction220();
    virtual void VirtualFunction228();
    virtual void VirtualFunction230();
    virtual void VirtualFunction238();
    virtual void VirtualFunction240();
    virtual void VirtualFunction248();
    virtual void VirtualFunction250();
    virtual void VirtualFunction258();
    virtual void VirtualFunction260();
    virtual void VirtualFunction268();
    virtual void VirtualFunction270();
    virtual void VirtualFunction278();
    virtual void VirtualFunction280();
    virtual void VirtualFunction288();
    virtual void VirtualFunction290();
    virtual void VirtualFunction298();
    virtual void VirtualFunction2A0();
    virtual void VirtualFunction2A8();
    virtual void VirtualFunction2B0();
    virtual void VirtualFunction2B8();
    virtual void VirtualFunction2C0();
    virtual void VirtualFunction2C8();
    virtual void VirtualFunction2D0();
    virtual void VirtualFunction2D8();
    virtual void VirtualFunction2E0();
    virtual void VirtualFunction2E8();
    virtual void VirtualFunction2F0();
    virtual void VirtualFunction2F8();
    virtual void VirtualFunction300();
    virtual void VirtualFunction308();
    virtual void VirtualFunction310();
    virtual void VirtualFunction318();
    virtual void VirtualFunction320();
    virtual void VirtualFunction328();
    virtual void VirtualFunction330();
    virtual void VirtualFunction338();
    virtual void VirtualFunction340();
    virtual void VirtualFunction348();
    virtual void VirtualFunction350();
    virtual void VirtualFunction358();
    virtual void VirtualFunction360();
    virtual void VirtualFunction368();
    virtual void VirtualFunction370();
    virtual void VirtualFunction378();
    virtual void VirtualFunction380();
    virtual void VirtualFunction388();
    virtual void VirtualFunction390();
    virtual void VirtualFunction398();
    virtual void VirtualFunction3A0();
    virtual void VirtualFunction3A8();
    virtual void VirtualFunction3B0();
    virtual void VirtualFunction3B8();
    virtual void VirtualFunction3C0();
    virtual void VirtualFunction3C8();
    virtual void VirtualFunction3D0();
    virtual void VirtualFunction3D8();
    virtual void VirtualFunction3E0();
    virtual void VirtualFunction3E8();
    virtual void VirtualFunction3F0();
    virtual void VirtualFunction3F8();
    virtual void VirtualFunction400();
    virtual void VirtualFunction408();
    virtual void VirtualFunction410();
    virtual void VirtualFunction418();
    virtual void VirtualFunction420();
    virtual void VirtualFunction428();
    virtual void VirtualFunction430();
    virtual void VirtualFunction438();
    virtual void VirtualFunction440();
    virtual void VirtualFunction448();
    virtual void VirtualFunction450();
    virtual void VirtualFunction458();
    virtual NiAVObject* Get3D() const;

    uint8_t unk08[0x20 - 0x08];
    BSHandleRefObject kHandleRef;

    void DecRefCount() { kHandleRef.DecRefCount(); }
};

template <class T>
class NiPointer {
public:
    struct Adopt {
    };

    NiPointer(T* apObject, Adopt) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// A handle to a reference (BSPointerHandle<TESObjectREFR>).  src: PC_PDB_2019 (class name)
class ObjectRefHandle {
public:
    ObjectRefHandle(const ObjectRefHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    uint32_t uiHandle;
};

// BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer (returns the reference with a count taken) and
// BSTArray<ObjectRefHandle>::Add (bound in the shared symbol map)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& arHandle, TESObjectREFR*& arpRef);
struct ObjectRefHandleArray;
unsigned int BSTArray_Add_BGSProcedureStayAway(ObjectRefHandleArray* apArray, const ObjectRefHandle& arHandle);

// The cell's loaded data.  Reasoned layout.
struct LOADED_CELL_DATA {
    uint8_t unk000[0x108];
    uint8_t FlickeringLights[0x18];   // BSTArray<ObjectRefHandle>
};

// src: PC_PDB_2019 (class name and member)
class TESObjectCELL {
public:
    void AddFlickeringLight(ObjectRefHandle ahRef);

    uint8_t unk000[0xd0];
    LOADED_CELL_DATA* pCellData;
};

// src: PC_PDB_2019 0x1403e19d0
void TESObjectCELL::AddFlickeringLight(ObjectRefHandle ahRef)
{
    ScopedMemoryContext context(103);
    TESObjectREFR* spref = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, spref);
    NiPointer<TESObjectREFR> spRef(spref, NiPointer<TESObjectREFR>::Adopt());
    if (pCellData && spRef && spRef->Get3D() && spRef->Get3D()->IsLight()) {
        BSTArray_Add_BGSProcedureStayAway(reinterpret_cast<ObjectRefHandleArray*>(pCellData->FlickeringLights), ahRef);
    }
}
}   // namespace ns_TESObjectCELL_AddFlickeringLight

// @f4 0x1403e1ae0  shared/tesforms/world/TESObjectCELL_Reference.cpp:2170
#pragma push_macro("FOUR_SLOTS")
#pragma push_macro("SIXTEEN_SLOTS")
namespace ns_TESObjectCELL_AddEmittanceRef {
extern __declspec(thread) unsigned int etMemContextS;
struct MemoryContextScope {
  unsigned int uiPrevious;
  explicit MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
  ~MemoryContextScope() { etMemContextS = uiPrevious; }
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  void Set(T *apObject) {
    T *pold = m_pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
  }
};


template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T, class H> class BSPointerHandle : public H {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->uiHandle = other.uiHandle; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
struct BSHandleEntry {
  unsigned int uiState;
  BSHandleRefObject *pObject;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) {
    if (aHandle.uiHandle) {
      unsigned int uiindex = aHandle.uiHandle & 0x1fffff;
      unsigned int uiage = aHandle.uiHandle & 0x3e00000;
      BSHandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiindex];
      spSmartPointerOut.Set(static_cast<T *>(entry.pObject));
      if (!(entry.uiState & 0x4000000) || (entry.uiState & 0x3e00000) != uiage ||
          (static_cast<unsigned int>(spSmartPointerOut.m_pObject->m_uiRefCount) >> 11) != uiindex) {
        spSmartPointerOut.Set(0);
        aHandle.uiHandle = 0;
      }
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.m_pObject != 0;
  }
};

class TESObjectLIGH : public TESForm {
public:
    char lightData[0x180];
    NiColor EmittanceColor;
};
class Sky {
public:
    char skyState[0xa8];
    NiColor SkyColor[19];
    static Sky* GetInstance();
    void AddSkyStaticReference(ObjectRefHandle ahRef);
};
#define FOUR_SLOTS(n) virtual void n##A(); virtual void n##B(); virtual void n##C(); virtual void n##D();
#define SIXTEEN_SLOTS(n) FOUR_SLOTS(n##A) FOUR_SLOTS(n##B) FOUR_SLOTS(n##C) FOUR_SLOTS(n##D)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    SIXTEEN_SLOTS(slot74) SIXTEEN_SLOTS(slot90) SIXTEEN_SLOTS(slot106) SIXTEEN_SLOTS(slot122)
    virtual void slot138(); virtual void slot139();
    virtual NiNode* Get3D();
    TESForm* GetEmittanceSource();
    bool IsSkyStaticRef() const;
    char refData[0xb0];
    TESForm* pObjectReference;
};
extern void BSShaderManager_SetExternalEmittanceRecurse(NiNode* apObject, NiColor* apColor);
namespace BSCRC32 { void GenerateCRC(unsigned&, unsigned, unsigned); }
template<class V> struct RefMap {
    char tableState[0x20];
    void* table;
    bool SetAt(void*, unsigned, const ObjectRefHandle&, V const&, NoOpPreviousValueFunctor&);
    void Rehash();
    static unsigned Hash(const ObjectRefHandle& handle) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, handle.uiHandle, 0);
        return crc;
    }
    __forceinline void Set(const ObjectRefHandle& handle, V const& value) {
        unsigned crc = Hash(handle);
        NoOpPreviousValueFunctor previous;
        while (!SetAt(table, crc, handle, value, previous))
            Rehash();
    }

};
extern bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_2(void*, void*, unsigned, const ObjectRefHandle&, NiNode* const&, NoOpPreviousValueFunctor&);
extern void BSTScatterTableBase_Rehash_BSPointerHandle_NiNode(void*);
template<> inline bool RefMap<NiNode*>::SetAt(void* entries, unsigned hash, const ObjectRefHandle& key, NiNode* const& value, NoOpPreviousValueFunctor& previous) {
    return BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_2(this, entries, hash, key, value, previous);
}
template<> inline void RefMap<NiNode*>::Rehash() { BSTScatterTableBase_Rehash_BSPointerHandle_NiNode(this); }
extern bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_3(void*, void*, unsigned, const ObjectRefHandle&, TESForm* const&, NoOpPreviousValueFunctor&);
extern void BSTScatterTableBase_Rehash_BSPointerHandle_TESForm(void*);
template<> inline bool RefMap<TESForm*>::SetAt(void* entries, unsigned hash, const ObjectRefHandle& key, TESForm* const& value, NoOpPreviousValueFunctor& previous) {
    return BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_3(this, entries, hash, key, value, previous);
}
template<> inline void RefMap<TESForm*>::Rehash() { BSTScatterTableBase_Rehash_BSPointerHandle_TESForm(this); }
template<class V> struct EmittanceRefMap {
    void* allocatorState;
    RefMap<V> kernel;
};
struct LOADED_CELL_DATA {
    EmittanceRefMap<TESForm*> EmittanceSourceRefMap;
    EmittanceRefMap<NiNode*> EmittanceLightRefMap;
};
class TESObjectCELL : public TESForm {
public:
    char cellState[0xb0];
    LOADED_CELL_DATA* pLoadedData;
    void AddEmittanceRef(ObjectRefHandle ahRef);
};

// src: PC_PDB_2019 0x1403e1ae0
void TESObjectCELL::AddEmittanceRef(ObjectRefHandle ahRef) {
    MemoryContextScope memoryContext(0x67);
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (pLoadedData && spref && spref->Get3D()) {
        if (spref->pObjectReference->cFormType == 0x22) {
            pLoadedData->EmittanceLightRefMap.kernel.Set(ahRef, spref->Get3D());
        } else {
            TESForm* psource = spref->GetEmittanceSource();
            NiColor* color = 0;
            bool saveSource = true;
            if (psource) {
                int type = static_cast<int>(psource->cFormType);
                switch (type) {
                case 0x22: color = &static_cast<TESObjectLIGH*>(psource)->EmittanceColor; break;
                case 0x3d: color = &static_cast<TESRegion*>(psource)->EmittanceColor; break;
                }
            }
            if (spref->IsSkyStaticRef()) {
                color = &Sky::GetInstance()->SkyColor[13];
                saveSource = false;
                Sky::GetInstance()->AddSkyStaticReference(ahRef);
            }
            if (color) {
                BSShaderManager_SetExternalEmittanceRecurse(spref->Get3D(), color);
                if (saveSource)
                    pLoadedData->EmittanceSourceRefMap.kernel.Set(ahRef, psource);
            }
        }
    }
}
}   // namespace ns_TESObjectCELL_AddEmittanceRef
#pragma pop_macro("FOUR_SLOTS")
#pragma pop_macro("SIXTEEN_SLOTS")

// @f4 0x1403e1d70  shared/tesforms/world/TESObjectCELL_Reference.cpp:2234
namespace ns_TESObjectCELL_RemoveEmittanceRef {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};


// src: PC_PDB_2019 (TESBoundObject: its form type at 0x1a)
class TESBoundObject
{
public:
    char cFormData[0x1a];
    unsigned char cFormType;   // 0x1a
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: its BSHandleRefObject at 0x20, the base object at 0xe0)
class TESObjectREFR
{
public:
    __declspec(noalias) bool IsSkyStaticRef() const throw();
    __declspec(noalias) TESForm* GetEmittanceSource() throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0xe0 - 0x30];
    TESBoundObject* pObjectReference;     // 0xe0: data.objectReference
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Sky)
class Sky
{
public:
    static Sky* GetInstance() throw();
    __declspec(noalias) void RemoveSkyStaticReference(BSPointerHandle<TESObjectREFR> ahRef) throw();
};

// src: PC_PDB_2019 (BSTDefaultScatterTable, BSTHashMapTraits, BSTHashMapBase)
template <class Key, class Value>
struct BSTDefaultScatterTable
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
};

template <class Traits>
class BSTHashMapBase
{
public:
    __declspec(noalias) bool Remove(const typename Traits::key_type& arKey) throw();

    char cTableData[0x30];
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, BSTDefaultScatterTable<Key, Value> > >
{
};

// src: PC_PDB_2019 (LOADED_CELL_DATA: the emittance map at 0x00, the light node map at 0x30; field names assumed)
struct LOADED_CELL_DATA
{
    BSTHashMap<BSPointerHandle<TESObjectREFR>, TESForm*> EmittanceSourceRefMap;   // 0x00
    BSTHashMap<BSPointerHandle<TESObjectREFR>, NiNode*> EmittanceLightRefMap;     // 0x30
};

extern __declspec(thread) unsigned int etMemContextS;   // the thread's current work context

// Sets the thread's work context for the scope and puts the previous one back after.
class ScopedThreadContext
{
public:
    explicit ScopedThreadContext(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedThreadContext() { etMemContextS = uiPrevious; }

    unsigned int uiPrevious;
};

// src: PC_PDB_2019 (TESObjectCELL, 240 bytes: pLoadedData at 0xd0)
class TESObjectCELL
{
public:
    void RemoveEmittanceRef(BSPointerHandle<TESObjectREFR> ahRef);

    char cCellData[0xd0];
    LOADED_CELL_DATA* pLoadedData;   // 0xd0
};

// Takes a reference out of the cell's emittance bookkeeping (or the sky's statics).
// src: PC_PDB_2019 0x1403e1d70
void TESObjectCELL::RemoveEmittanceRef(BSPointerHandle<TESObjectREFR> ahRef)
{
    ScopedThreadContext kContext(0x67);
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (pLoadedData && spref)
    {
        if (spref->IsSkyStaticRef())
            Sky::GetInstance()->RemoveSkyStaticReference(ahRef);
        else if (spref->pObjectReference->cFormType == 0x22)
            pLoadedData->EmittanceLightRefMap.Remove(ahRef);
        else if (spref->GetEmittanceSource())
            pLoadedData->EmittanceSourceRefMap.Remove(ahRef);
    }
}
}   // namespace ns_TESObjectCELL_RemoveEmittanceRef

// @f4 0x1403e1fc0  shared/tesforms/world/TESObjectCELL_Reference.cpp:2290
namespace ns_TESObjectCELL_AddActivatingRef {
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void * aHandle, void * spSmartPointerOut);
extern void BSSimpleList_AddTail(void *self, void * item, void * apAllocateFn, void * apArg);
extern void MemoryManager_UpdateInitState(char * apInstanceBuffer, unsigned int * apuiInitFence);
extern void * MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};
struct TESObjectREFR;
struct ReferenceMethods {
    void *formMethods[13];
    void (*AddChange)(TESObjectREFR *, unsigned);
};
struct TESObjectREFR {
    ReferenceMethods *vtable;
    char formState[24];
    BSHandleRefObject handleRef;
};
struct ReferenceOwner {
    TESObjectREFR *ref;
    explicit ReferenceOwner(TESObjectREFR *p) : ref(p) {}
    ~ReferenceOwner() { if (ref) ref->handleRef.DecRefCount(); }
};
template<int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned iBits;
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iBits(other.iBits) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
typedef BSSimpleList<RefHandle> RefList;
struct RefNode : RefList {
    static void *operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), size, 0, false);
    }
    static RefList MakeNode(const RefHandle &handle) {
        RefList value = { handle, 0 };
        return value;
    }
    RefNode(const RefHandle &handle) : RefList(MakeNode(handle)) {}
};
struct LOADED_CELL_DATA {
    char cellData[0x198];
    RefList ActivatingRefs;
};
struct TESObjectCELL {
    char cellState[0xd0];
    LOADED_CELL_DATA *pLoadedData;
    void AddActivatingRef(RefHandle ahRef);
};

// src: PC_PDB_2019 0x1403e1fc0
void TESObjectCELL::AddActivatingRef(RefHandle ahRef)
{
    MemoryContext context(103);
    if (!pLoadedData)
        return;
    RefList *list = &pLoadedData->ActivatingRefs;
    RefList *last = 0;
    for (; list; list = list->m_pkNext) {
        if (!(list->m_pkNext || list->m_item.iBits)) break;
        if (list->m_item.iBits == ahRef.iBits) return;
        last = list;
    }
    TESObjectREFR *resolved = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&ahRef, &resolved);
    ReferenceOwner spref(resolved);
    if (spref.ref)
        spref.ref->vtable->AddChange(spref.ref, 0x04000000);
    if (last) {
        BSSimpleList_AddTail(last, &ahRef, 0, 0);
    } else {
        last = &pLoadedData->ActivatingRefs;
        if (ahRef.iBits) {
            if (last->m_item.iBits) {
                RefList *node = new RefNode(last->m_item);
                node->m_pkNext = last->m_pkNext;
                last->m_pkNext = node;
                last->m_item = ahRef;
            } else {
                last->m_item = ahRef;
            }
        }
    }
}
}   // namespace ns_TESObjectCELL_AddActivatingRef

// @f4 0x1403e2160  shared/tesforms/world/TESObjectCELL_Reference.cpp:2321
namespace ns_TESObjectCELL_RemoveActivatingRef {

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's allocation context for the lifetime of the scope.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown_ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// BSSimpleList<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::Remove.  src: f4decomp_symbols.json 0x1400b4530
void BSSimpleList_Remove(BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >* apList,
                   const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arItem,
                   void (*apFreeFunc)(BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >*, void*),
                   void* apUserData);

// A BSTHashMap.  src: PC_PDB_2019 (BSTHashMap<K,V,BSTDefaultScatterTable> layout, 0x30 bytes)
struct Unknown_HashMap {
    uint64_t uiPad00;
    uint32_t uiPad08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    uint64_t uiAllocatorPad;
    void* pEntries;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
struct Unknown_Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The data a loaded cell keeps.  src: PC_PDB_2019 LOADED_CELL_DATA
struct LOADED_CELL_DATA {
    Unknown_HashMap EmittanceSourceRefMap;
    Unknown_HashMap EmittanceLightRefMap;
    Unknown_HashMap MultiboundRefMap;
    Unknown_HashMap RefMultiboundMap;
    Unknown_Array PreCombinedA;
    Unknown_Array AttachedTransitionCellA;
    Unknown_Array AnimatedRefA;
    Unknown_Array FlickeringLightA;
    Unknown_Array MovingRefs;
    Unknown_Array DecalRefsA;
    Unknown_Array SkyActorsA;
    Unknown_Array FlightAvoidAreasA;
    void* kWaterLock;
    void* hCombinedGeometry;
    QueuedFile* spCombinedGeometryTask;
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > ActivatingRefs;
};

// A cell of the world.  src: PC_PDB_2019 TESObjectCELL
class TESObjectCELL : public TESForm {
public:
    void RemoveActivatingRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);

    void* fullNameVtable;
    void* strFullName;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    ExtraDataList* spExtraList;
    INTERIOR_DATA* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    Unknown_Array ReferencesA;
    void* spAutoWater;
    Unknown_HashMap WaterSet;
    BSSpinLock kSpinLock;
    void* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
};

// Takes the reference off the cell's list of activating references.
// src: PC_PDB_2019 0x1403e2160
void TESObjectCELL::RemoveActivatingRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    Unknown_ContextScope scope(0x67);
    if (pLoadedData) {
        BSSimpleList_Remove(&pLoadedData->ActivatingRefs, ahRef, nullptr, nullptr);
    }
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (spref) {
        spref->RemoveChange(0x4000000);
    }
}
}   // namespace ns_TESObjectCELL_RemoveActivatingRef

// @f4 0x1403e2240  shared/tesforms/world/TESObjectCELL_Reference.cpp:2345
namespace ns_TESObjectCELL_AddWaterRef {
// src: PC_PDB_2019 0x1403e2240

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};


template <class T, class Base>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}
    BSPointerHandle& operator=(const BSPointerHandle& aRhs) { uiHandle = aRhs.uiHandle; return *this; }
    bool IsNull() const { return uiHandle == 0; }
    operator bool() const { return uiHandle != 0; }

    uint32_t uiHandle;
};

template <int A, int B>
class BSUntypedPointerHandle {};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// The engine's list, with the members this function needs.
template <class T>
class BSSimpleListT {
public:
    BSSimpleListT() : m_item(), m_pkNext(0) {}
    BSSimpleListT(const T& aItem) : m_item(aItem), m_pkNext(0) {}
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    bool IsEmpty() const { return !m_item; }
    __forceinline void AddHeadIfValid(const T& aItem)
    {
        if (aItem) {
            AddHead(aItem);
        }
    }
    __forceinline void AddHead(const T& aItem)
    {
        if (IsEmpty()) {
            m_item = aItem;
        } else {
            BSSimpleListT<T>* pNode = new BSSimpleListT<T>(m_item);
            pNode->m_pkNext = m_pkNext;
            m_pkNext = pNode;
            m_item = aItem;
        }
    }

    T m_item;
    BSSimpleListT<T>* m_pkNext;
};

struct LOADED_CELL_DATA {
    unsigned char unknown0[0x180];
    BSReadWriteLock WaterLock;                       // 0x180
    unsigned char unknown188[0x1a8 - 0x188];
    BSSimpleListT<ObjectRefHandle> WaterRefList;     // 0x1a8
};

class TESObjectCELL {
public:
    void AddWaterRef(ObjectRefHandle ahRef);

    unsigned char unknown0[0xd0];
    LOADED_CELL_DATA* pLoadedData;   // 0xd0
};

void TESObjectCELL::AddWaterRef(ObjectRefHandle ahRef)
{
    MemoryContextScope Context(0x67);
    if (pLoadedData) {
        BSAutoWriteLock Lock(&pLoadedData->WaterLock);
        pLoadedData->WaterRefList.AddHeadIfValid(ahRef);
    }
}
}   // namespace ns_TESObjectCELL_AddWaterRef

// @f4 0x1403e2350  shared/tesforms/world/TESObjectCELL_Reference.cpp:2357
namespace ns_TESObjectCELL_RemoveWaterRef {
typedef uint64_t vfunc_t(...);

void TESObjectCELL_RemoveWaterRef(uint8_t *self, uint8_t *a2);

extern __declspec(thread) uint32_t etMemContextS;
void BSSimpleList_Remove(uint8_t *, uint8_t *, vfunc_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void TESObjectCELL_RemoveWaterRef(uint8_t *self, uint8_t *ahRef)
{
    struct { uint8_t *v; } w_this_00;

    MemoryContextScope ctx0(0x67);
    if (*(int64_t *)&((fields::TESObjectCELL *)self)->pLoadedData != 0) {
        w_this_00.v = (uint8_t *)(*(int64_t *)&((fields::TESObjectCELL *)self)->pLoadedData + 0x180);
        ((BSReadWriteLock *)(w_this_00.v))->LockForWrite();
        BSSimpleList_Remove((uint8_t *)(*(int64_t *)&((fields::TESObjectCELL *)self)->pLoadedData + 0x1a8),ahRef, (vfunc_t *)0x0,(uint8_t *)0x0);
        if (w_this_00.v != (uint8_t *)0x0) {
            ((BSReadWriteLock *)(w_this_00.v))->UnlockWrite();
        }
    }
    return;
}
}   // namespace ns_TESObjectCELL_RemoveWaterRef

// @f4 0x1403e2f50  shared/tesforms/world/TESObjectCELL_Reference.cpp:2588
namespace ns_TESObjectCELL_AttachMultiBoundNodes {
// 0x1403e2f50 (375 B)
// src: PC_PDB_2019 0x1403e2f50
// src: fnv_decomp\src\fallout_shared\tesobjectcell.cpp:2974

extern __declspec(thread) int etMemContextS;

struct AutoMemContext {
    int iOldContext;

    AutoMemContext(int a_iContext) {
        iOldContext = etMemContextS;
        etMemContextS = a_iContext;
    }

    ~AutoMemContext() {
        etMemContextS = iOldContext;
    }
};

class NiNode;


class NiObject : public NiRefObject {
};

class NiObjectNET : public NiObject {
public:
    unsigned char pad10[0x18];
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
};

template <class T>
class NiTArray {
public:
    virtual ~NiTArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    T GetAt(unsigned int a_uiIndex) const {
        if (a_uiIndex >= m_usSize) {
            return 0;
        }
        return m_pBase[a_uiIndex];
    }
};

class NiNode : public NiAVObject {
public:
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void AttachChild(NiAVObject* a_pkChild, bool a_bFirstAvail = true);

    unsigned char pad30[0xF0];
    NiTArray<NiAVObject*> m_kChildren;
};

class BSMultiBoundNode : public NiNode {
};

template <class Key, class Value>
class BSTHashMap {
public:
    struct Entry {
        Key first;
        Value second;
        Entry* next;
    };

    class iterator {
    public:
        Entry* m_entry;
        Entry* m_end;

        iterator(Entry* a_entry, Entry* a_end)
            : m_entry(a_entry), m_end(a_end) {
        }

        static void Advance(Entry*& a_entry, Entry* a_end) {
            do {
                ++a_entry;
            } while (a_entry < a_end && !a_entry->next);
        }

        iterator& operator++() {
            Advance(m_entry, m_end);
            return *this;
        }

        bool operator!=(const iterator& a_rhs) const {
            return m_entry != a_rhs.m_entry;
        }

        Value GetValue() const {
            Value result;
            if (m_entry) {
                result = m_entry->second;
            }
            return result;
        }
    };

    unsigned char pad00[0x0C];
    unsigned int m_size;
    unsigned char pad10[0x18];
    Entry* m_entries;

    static bool IsEmpty(const Entry* a_cur, const Entry* a_end) {
        return a_cur < a_end && !a_cur->next;
    }

    iterator begin() {
        Entry* entries = m_entries;
        Entry* cur = 0;
        Entry* last = 0;
        if (entries) {
            cur = entries;
            last = entries + m_size;
            while (IsEmpty(cur, last)) {
                ++cur;
            }
        }
        return iterator(cur, last);
    }

    iterator end() {
        Entry* entries = m_entries;
        Entry* last = entries ? entries + m_size : 0;
        return iterator(last, last);
    }
};

struct LOADED_CELL_DATA {
    unsigned char pad00[0x60];
    BSTHashMap<unsigned __int64, NiPointer<BSMultiBoundNode> > kMultiBoundMap;
};

class TESObjectCELL {
public:
    unsigned char pad00[0xD0];
    LOADED_CELL_DATA* pLoadedData;

    NiNode* Get3D() const;
    void AttachMultiBoundNodes();
};

void TESObjectCELL::AttachMultiBoundNodes() {
    AutoMemContext kMemContext(0x67);

    NiNode* pCell3D = Get3D();
    if (!pCell3D) {
        return;
    }

    NiNode* pMultiBoundNode = static_cast<NiNode*>(pCell3D->m_kChildren.GetAt(7));
    if (!pMultiBoundNode) {
        return;
    }

    LOADED_CELL_DATA* pData = pLoadedData;
    if (!pData) {
        return;
    }

    BSTHashMap<unsigned __int64, NiPointer<BSMultiBoundNode> >::iterator iter =
        pData->kMultiBoundMap.begin();
    BSTHashMap<unsigned __int64, NiPointer<BSMultiBoundNode> >::iterator end =
        pData->kMultiBoundMap.end();
    while (iter != end) {
        NiPointer<BSMultiBoundNode> spNode = iter.GetValue();
        ++iter;
        if (spNode) {
            if (!spNode->m_pkParent) {
                pMultiBoundNode->AttachChild(spNode, true);
            }
        }
    }
}
}   // namespace ns_TESObjectCELL_AttachMultiBoundNodes

// @f4 0x1403e30d0  shared/tesforms/world/TESObjectCELL_Reference.cpp:1151
namespace ns_TESObjectCELL_AddReferenceSimple {
class ExtraDataList;
class TESObjectCELL;
void TESObjectCELL_AddReferenceSimple(uint8_t *self,uint8_t *a1);
class ExtraDataList {
public:
    void SetPersistentCell(TESObjectCELL *);
};
class TESObjectCELL {
    friend void TESObjectCELL_AddReferenceSimple(uint8_t *self,uint8_t *a1);
public:
    bool GetPersistentCell() const;
    void RemoveReference(TESObjectREFR *);
private:
    void CellRefLockEnter();
    void CellRefLockLeave();
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern __declspec(thread) char TESDataHandler_bSaveLoad;
extern __declspec(thread) uint32_t etMemContextS;
uint8_t * BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint8_t *, uint8_t *);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint8_t *, uint8_t *);

uint32_t BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Add_TESObjectREFR(uint8_t *, uint8_t *);
char TESObjectREFR_GetRefPersists(uint8_t *);

inline bool bit_14(uint32_t f) { return (f >> 14) & 1; }

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

void TESObjectCELL_AddReferenceSimple(uint8_t *self,uint8_t *apRef)
{
    int64_t v6;
    bool v7;
    char refPersists;
    uint32_t href;
    int64_t spref;

    MemoryContextScope ctx0(0x67);
    if (!((apRef == (uint8_t *)0x0) || ((((fields::TESObjectREFR *)apRef)->m_uiRefCount & 0x3ff) != 0))) {
        href = BSUntypedPointerHandle_21_5_hNull;
    }
    else {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle((uint8_t *)&href,apRef);
    }
    if ((apRef != (uint8_t *)0x0) && (*(int64_t *)&((fields::TESObjectREFR *)apRef)->data_pObjectReference != 0)) {
        v7 = ((TESObjectCELL *)(self))->GetPersistentCell();
        if (v7) {
            ((TESObjectCELL *)(self))->CellRefLockEnter();
            BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Add_TESObjectREFR ((uint8_t *)(self + 0x70),apRef);
            ((TESObjectCELL *)(self))->CellRefLockLeave();
            spref = 0;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive((uint8_t *)&href, (uint8_t *)&spref);
            v6 = spref;
            ((ExtraDataList *)(*(uint8_t **)(spref + 0x100)))->SetPersistentCell((TESObjectCELL *)(self));
            if (TESDataHandler_bSaveLoad == '\0') {
                (*(void (**)(uint8_t *, bool))(*(int64_t *)self + 0x148))(self,true);
            }
            DecRefCount((uint8_t *)(v6 + 0x20));
        }
        else {
            if (*(uint8_t * *)&((fields::TESObjectREFR *)apRef)->pParentCell != (uint8_t *)0x0) {
                ((TESObjectCELL *)(*(uint8_t * *)&((fields::TESObjectREFR *)apRef)->pParentCell))->RemoveReference((TESObjectREFR *)(apRef));
            }
            ((TESObjectCELL *)(self))->CellRefLockEnter();
            BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Add_TESObjectREFR ((uint8_t *)(self + 0x70),apRef);
            (*(void (**)(uint8_t *, uint8_t *))(*(int64_t *)apRef + 0x5f8))(apRef,self);
            ((TESObjectCELL *)(self))->CellRefLockLeave();
            if (!bit_14(((fields::TESObjectREFR *)apRef)->iFormFlags)) {
                refPersists = TESObjectREFR_GetRefPersists(apRef);
                if ((refPersists == '\0') && (TESDataHandler_bSaveLoad == '\0')) {
                    (*(void (**)(uint8_t *, bool))(*(int64_t *)self + 0x148))(self,true);
                }
            }
            ((TESObjectREFR *)(apRef))->AddLight();
        }
    }
    return;
}
}   // namespace ns_TESObjectCELL_AddReferenceSimple

// @f4 0x1403e3300  shared/tesforms/world/TESObjectCELL_Reference.cpp:769
namespace ns_TESObjectCELL_GetFirstRefr_TESObject {
// src: PC_PDB_2019 class layouts
class TESObjectCELL;
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}


// src: PC_PDB_2019 array bases
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](int index) const { return static_cast<const T*>(Allocator::data)[index]; }
};




// src: PC_PDB_2019 reference data name; modding community position and rotation
struct OBJ_REFR {
    NiPoint3 angle;
    NiPoint3A location;
    TESObject* pObjectReference;
};

// src: PC_PDB_2019 reference bases and fields
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;

    bool IsDeleted() const
    {
        enum { kDeleted = 1 << 5 };  // src: modding community
        return (iFormFlags & kDeleted) != 0;
    }
};

// src: PC_PDB_2019 NiPointer template; modding community ownership semantics
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            if (object)
                object->IncRefCount();
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = object;
        }
        return *this;
    }

    T* get() const { return m_pObject; }

private:
    NiPointer(const NiPointer& other);
    NiPointer& operator=(const NiPointer& other);

    T* m_pObject;
};

// src: PC_PDB_2019 cell bases, fields and lock methods
class TESObjectCELL : public TESForm, public TESFullName {
public:
    TESObjectREFR* GetFirstRefr(TESObject* apObject, bool abSkipDeleted);

private:
    void CellRefLockEnter();
    void CellRefLockLeave();

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    ExtraDataList* spExtraList;
    INTERIOR_DATA* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR> > ReferencesA;
};

// src: PC_PDB_2019 0x1403e3300
TESObjectREFR* TESObjectCELL::GetFirstRefr(TESObject* apObject, bool abSkipDeleted)
{
    NiPointer<TESObjectREFR> result;
    if (apObject) {
        CellRefLockEnter();
        for (int index = static_cast<int>(ReferencesA.size) - 1; index >= 0 && !result.get(); --index) {
            TESObjectREFR* reference = ReferencesA[index].get();
            if (reference) {
                reference->IncRefCount();
                TESObject* baseObject = reference->data.pObjectReference;
                if (baseObject && (!abSkipDeleted || !reference->IsDeleted()) && baseObject == apObject) {
                    result = reference;
                }
                reference->DecRefCount();
            }
        }
        CellRefLockLeave();
    }
    return result.get();
}
}   // namespace ns_TESObjectCELL_GetFirstRefr_TESObject

// @f4 0x1403e35c0  shared/tesforms/world/TESObjectCELL_Reference.cpp:1746
namespace ns_TESObjectCELL_PerformCellNodeAttach {
class Actor;
class BSShadowDirectionalLight;
class BSFaceGenNiNode;
class NiAVObject;
class NiCamera;
class NiCollisionObject;
class NiExtraDataContainer;
class NiLight;
class NiNode;
class NiTimeController;
class TESObjectREFR;
struct REFR_LIGHT;

// src: PDB 1.10.155
class BSStringPool {
public:
    struct Entry;
};

extern BSFixedString NodeChildLockTag;


template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}

    ~NiPointer() {
        T* object = m_pObject;
        if (object) {
            object->DecRefCount();
        }
    }

    T* get() const { return m_pObject; }

private:
    T* m_pObject;
};

// The unused virtual slots preserve the inherited positions of the calls below.
class NiObjectNET : public NiObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;

private:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};


class NiUpdateData {
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass(NiUpdateData& updateData, unsigned int flags);
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();

    NiNode* GetParent() { return m_pkParent; }
    bool HasLockedChildren() const { return (m_uFlags.Flags & LOCKED_CHILDREN) != 0; }

private:
    static const uint64_t LOCKED_CHILDREN = uint64_t(1) << 47;

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    struct {
        uint64_t Flags;
    } m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject* child, bool firstAvail);
    virtual void InsertChildAt(unsigned int index, NiAVObject* child);
    virtual void DetachChild(NiAVObject* child);
    virtual void DetachChild(NiAVObject* child, NiPointer<NiAVObject>& detached);

private:
    class ChildArray {
    public:
        virtual ~ChildArray();

    private:
        NiPointer<NiAVObject>* m_pBase;
        unsigned short m_usMaxSize;
        unsigned short m_usSize;
        unsigned short m_usESize;
        unsigned short m_usGrowBy;
    };

    ChildArray m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class BSFaceGenNiNode : public NiNode {
    NiMatrix3 BaseRotation;
    NiPointer<BSFaceGenAnimationData> spAnimationData;
    float fLastTime;

public:
    unsigned short usFlags;
};

class NiLight : public NiAVObject {};

struct REFR_LIGHT {
    NiPointer<NiLight> spLight;
    NiPointer<BSLight> spBSLight;
    float fWantDimmer;
};

class BSPortalGraph {
public:
    void DetachQAlwaysRenderChild(NiAVObject* node);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {};

class BSDeferredDecal {
public:
    class BSDFDecal;
};


class ShadowSceneNode : public NiNode {
public:
    BSLight* AddLight(NiLight* light, bool dynamic);

private:
    bool bFrustumAddedToVis;
    float fStoredFarClip;
    unsigned int uiVisibleNonShadowLights;
    unsigned int uiVisibleShadowLights;
    unsigned int uiVisibleAmbientLights;
    BSTArray<NiPointer<BSLight> > lLightList;
    BSTArray<NiPointer<BSLight> > lShadowLightList;
    BSTArray<NiPointer<BSLight> > lAmbientLightList;
    BSTArray<NiPointer<BSLight> > lLightQueueAdd;
    BSTArray<NiPointer<BSLight> > lLightQueueRemove;
    BSSpinLock SSNLightQueueCrit;
    BSTArray<NiPointer<BSDeferredDecal::BSDFDecal> > DecalList;
    BSNonReentrantSpinLock DecalListLock;
    BSLight* pSunLight;
    BSLight* pCloudSunLight;
    BSShadowDirectionalLight* pSunShadowLight;
    BSLight* pLocalSunLight;
    NiPoint3 AverageLightPos;
    unsigned char cSceneGraphIndex;
    bool bDisableLightUpdate;
    bool bWireframe;
    bool bOpaqueWireframe;
    bool bAlwaysUpdateLights;
    NiPointer<BSFogProperty> spFog;

public:
    BSPortalGraph* pBSPortalGraph;
};

class BSShaderManager {
public:
    struct State {
        ShadowSceneNode* pShadowSceneNode[5];
    };
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern BSShaderManager::State BSShaderManager_St;


class TESFileArray;


enum ENUM_FORM_ID {
    ACHR_ID = 0x41
};


class BSFixedStringCS {
    BSStringPool::Entry* pData;
};


class TESFullName : public BaseFormComponent {
    BGSLocalizedString strFullName;
};

class TESObjectLAND;
class NavMeshArray;

class BGSWaterCollisionManager {
public:
    class AutoWater;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer {
    T* pObject;
};

namespace {

// The water update set's fields are needed for the following cell lock's layout.
struct WaterUpdateSetTraits {};
struct WaterUpdateScatterTraits {};
struct WaterUpdateHashPolicy {};
struct WaterUpdateAllocator {};
struct WaterUpdateEntry;

struct WaterUpdateScatterKernel : WaterUpdateScatterTraits, WaterUpdateHashPolicy {
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    WaterUpdateEntry* pTerminator;
};

struct WaterUpdateScatterTable : WaterUpdateScatterKernel, WaterUpdateAllocator {
    WaterUpdateEntry* pTable;
};

struct WaterUpdateSet : WaterUpdateSetTraits, WaterUpdateScatterTable {};

}  // namespace

class INTERIOR_DATA;
class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSPortalGraph* GetPortalGraph() const;
    void AttachObjectToMultibounds(TESObjectREFR* apRef, bool attach, bool checkBounds);

private:
    void PerformCellNodeAttach(TESObjectREFR* apRef, NiNode* apParent, bool aMultiboundTest);

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    INTERIOR_DATA* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR> > ReferencesA;
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater, BSTSmartPointerIntrusiveRefCount> spAutoWater;
    WaterUpdateSet WaterSet;
    BSSpinLock kSpinLock;
};

class TESObjectREFR : public TESForm {
public:
    bool GetLight(REFR_LIGHT& lightData) const;
    bool GetEditorDead() const;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void slot_76();
    virtual void slot_77();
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
    virtual void slot_112();
    virtual void slot_113();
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
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void slot_139();
    virtual NiAVObject* Get3D() const;
};

class Actor : public TESObjectREFR {
public:
    void ReAddCasterLights(ShadowSceneNode& shadowSceneNode);
};

namespace {

class BSChildLockExtra : public NiExtraData {
public:
    class AutoLock {
    public:
        explicit AutoLock(NiAVObject* object) : pLock(nullptr) {
            if (object->HasLockedChildren()) {
                pLock = static_cast<BSChildLockExtra*>(object->GetExtraData(NodeChildLockTag));
                if (pLock) {
                    pLock->Lock.Lock();
                }
            }
        }

        ~AutoLock() {
            if (pLock) {
                pLock->Lock.Unlock();
            }
        }

    private:
        BSChildLockExtra* pLock;
    };

private:
    BSSpinLock Lock;
};

class CellLock {
public:
    explicit CellLock(BSSpinLock* lock) : pLock(lock) { pLock->Lock(); }

    ~CellLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }

private:
    BSSpinLock* pLock;
};

}  // namespace

enum MEM_CONTEXT {
    MC_GAME_CELL = 0x67
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : iOldMemContext(etMemContextS) {
        etMemContextS = context;
    }

    ~AutoMemContext() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PC_PDB_2019 0x1403e35c0
void TESObjectCELL::PerformCellNodeAttach(TESObjectREFR* apRef, NiNode* apParent, bool aMultiboundTest) {
    AutoMemContext context(MC_GAME_CELL);
    if (!apRef) {
        return;
    }
    {
        NiAVObject* node = apRef->Get3D();
        NiNode* parent = node ? node->GetParent() : nullptr;
        if (node && parent != apParent) {
            if (!GetPortalGraph()) {
                aMultiboundTest = false;
            }
            if (apParent) {
                if (parent) {
                    BSChildLockExtra::AutoLock first(apParent < parent ? apParent : parent);
                    BSChildLockExtra::AutoLock second(apParent < parent ? parent : apParent);
                    apParent->AttachChild(node, true);
                } else {
                    BSChildLockExtra::AutoLock only(apParent);
                    apParent->AttachChild(node, true);
                }
                if (aMultiboundTest && !apParent->IsMultiBoundNode()) {
                    CellLock guard(&kSpinLock);
                    AttachObjectToMultibounds(apRef, true, false);
                } else {
                    BSPortalGraph* graph = BSShaderManager_St.pShadowSceneNode[0]->pBSPortalGraph;
                    if (graph) {
                        graph->DetachQAlwaysRenderChild(node);
                    }
                }
            } else {
                if (parent) {
                    BSChildLockExtra::AutoLock only(parent);
                    parent->DetachChild(node);
                }
                if (aMultiboundTest) {
                    CellLock guard(&kSpinLock);
                    AttachObjectToMultibounds(apRef, true, false);
                }
            }
            Actor* actor = apRef->cFormType == ACHR_ID ? static_cast<Actor*>(apRef) : nullptr;
            if (actor && actor != TESObjectREFR_pPlayerRefr) {
                REFR_LIGHT lightData;
                if (apRef->GetLight(lightData)) {
                    ShadowSceneNode* shadowSceneNode = BSShaderManager_St.pShadowSceneNode[0];
                    shadowSceneNode->AddLight(lightData.spLight.get(), true);
                    actor->ReAddCasterLights(*shadowSceneNode);
                }
                if (actor->GetEditorDead()) {
                    BSFaceGenNiNode* face = actor->GetFaceNode();
                    if (face) {
                        face->usFlags |= 0x100;
                        NiUpdateData data;
                        data.fTime = 0.0f;
                        data.pCamera = nullptr;
                        data.Flags = 1;
                        data.RenderObjects = 0;
                        data.FadeNodeDepth = 0;
                        face->UpdateDownwardPass(data, 0);
                    }
                }
            }
        }
    }
}
}   // namespace ns_TESObjectCELL_PerformCellNodeAttach

// @f4 0x1403e3a70  shared/tesforms/world/TESObjectCELL_Reference.cpp:2019
namespace ns_TESObjectCELL_AddMovingRef {
extern __declspec(thread) uint32_t etMemContextS;
uint32_t AddUnique_BSPointerHandle_TESObjectREFR(uint8_t *, uint8_t *);


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void TESObjectCELL_AddMovingRef(uint8_t *self, uint8_t *ahRef)
{

    MemoryContextScope ctx0(0x67);
    if (*(int64_t *)&((fields::TESObjectCELL *)self)->pLoadedData != 0) {
        AddUnique_BSPointerHandle_TESObjectREFR ((uint8_t *)(*(int64_t *)&((fields::TESObjectCELL *)self)->pLoadedData + 0x120),ahRef);
    }
    return;
}
}   // namespace ns_TESObjectCELL_AddMovingRef

// @f4 0x1403e3ba0  shared/tesforms/world/TESObjectCELL_Reference.cpp:614
namespace ns_TESObjectCELL_InitQueuedAttachSystem {
class TESObjectCELL;
class TESObjectCELL {
private:
    static void InitQueuedAttachSystem();
};

extern int64_t BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager;
extern __declspec(thread) uint32_t etMemContextS;
int64_t BSTSingletonSDMOpStaticBuffer_QueuedCellAttachManager_Create();

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1403e3ba0
void TESObjectCELL::InitQueuedAttachSystem()
{
    bool v3;

    v3 = BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager == 0;
    MemoryContextScope ctx0(0x67);
    if (v3) {
        BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager = BSTSingletonSDMOpStaticBuffer_QueuedCellAttachManager_Create();
    }
    return;
}
}   // namespace ns_TESObjectCELL_InitQueuedAttachSystem

// @f4 0x1403e3c90  shared/tesforms/world/TESObjectCELL_Reference.cpp:192
namespace ns_LockChildAccess {
class Handler {
public:
    void Dispatch(void* a_key, void* a_out);
};

class NiNode : public Handler {
public:
    bool IsFlagged() const { return ((flags >> 47) & 1) != 0; }

    uint8_t unk000[0x108];
    uint64_t flags;       // +0x108
};

struct Unused {};

extern BSSpinLock ChildLockLock;
extern BSFixedString NodeChildLockTag;

// (anonymous namespace)::LockChildAccess in the 2019 build's symbols (internal linkage, so it keeps its placeholder
// name here). Under the global lock: the first time, sets the node's flag bit 47 and creates its extra data.
void LockChildAccess(NiNode& arNode)
{
    BSAutoLock<BSSpinLock> guard(ChildLockLock);
    if (!arNode.IsFlagged()) {
        arNode.flags |= 0x800000000000ull;
        Unused out;
        arNode.Dispatch(&NodeChildLockTag, &out);
    }
}
}   // namespace ns_LockChildAccess

// @f4 0x1403e3fb0  shared/tesforms/world/TESObjectCELL_Reference.cpp:436
namespace ns_QueuedCellAttachManager_QueueAttach {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (class BSNonReentrantSpinLock, 4 bytes: the lock word); body as in verified work/140f8de20.
class BSNonReentrantSpinLock
{
public:
	void Lock()
	{
		// Q14: the spin counter as a brace-initialised POD local (by-value aggregate recipe) puts it in ebx, the lock pointer in rdi.
		struct SpinCount { uint32_t uiCount; };
		SpinCount kSpin = { 0 };
		while (_InterlockedCompareExchange((long*)&uiLock, 1, 0) != 0)
		{
			if (kSpin.uiCount < 10000)
			{
				++kSpin.uiCount;
				Sleep(0);
			}
			else
			{
				Sleep(1);
			}
		}
		_mm_mfence();
	}
	void Unlock()
	{
		_mm_mfence();
		_InterlockedExchange((long*)&uiLock, 0);
	}

	volatile uint32_t uiLock;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* p = 0) : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) { unsigned int uiCount = _InterlockedDecrement((long*)&m_pObject->m_uiRefCount); if (!uiCount) m_pObject->DeleteThis(); } }
	T* m_pObject;
};

class NiNode;
class QueuedCellAttach : public NiRefObject
{
public:
	using NiRefObject::DeleteThis;
};

class QueuedCellAttachManager
{
public:
	char pad00[0x50];
	BSNonReentrantSpinLock Lock;   // 0x50
public:
    void QueueAttach(const NiPointer<NiNode>& apParentNode, TESObjectREFR& aChildRef, bool aRunMultiboundTest);
};

// Anonymous-namespace members of QueuedCellAttachManager, written as free functions with the same ABI.
void QueuedCellAttachManager_UnqueueAttachImpl(QueuedCellAttachManager* apThis, TESObjectREFR& aChildRef, NiPointer<QueuedCellAttach>& arspOut);
void QueuedCellAttachManager_QueueAttachImpl(QueuedCellAttachManager* apThis, const NiPointer<NiNode>& apParentNode, TESObjectREFR& aChildRef, bool aRunMultiboundTest);

// src: PC_PDB_2019 0x1403e3fb0
// `anonymous namespace'::QueuedCellAttachManager::QueueAttach(NiPointer<NiNode> const&, TESObjectREFR&, bool)
void QueuedCellAttachManager::QueueAttach(const NiPointer<NiNode>& apParentNode, TESObjectREFR& aChildRef, bool aRunMultiboundTest)
{
	BSAutoLock<BSNonReentrantSpinLock> kLocker(Lock);
	NiPointer<QueuedCellAttach> spprevParentDummy;
	QueuedCellAttachManager_UnqueueAttachImpl(this, aChildRef, spprevParentDummy);
	QueuedCellAttachManager_QueueAttachImpl(this, apParentNode, aChildRef, aRunMultiboundTest);
}
}   // namespace ns_QueuedCellAttachManager_QueueAttach

// @f4 0x1403e4090  shared/tesforms/world/TESObjectCELL_Reference.cpp:448
namespace ns_QueuedCellAttachManager_UnqueueAttach_TESObjectCELL_Reference {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

struct NiRefObject {
    virtual void f0();
    virtual void DeleteThis();
    long m_uiRefCount;
};

class SmartPtr {
public:
    SmartPtr() : p(0) {}
    ~SmartPtr()
    {
        if (p != 0)
        {
            long n = _InterlockedDecrement(&p->m_uiRefCount);
            if (n == 0)
            {
                p->DeleteThis();
            }
        }
    }
    NiRefObject* p;
};

void QueuedCellAttachManager_UnqueueAttachImpl(void* apManager, void* apChildRef, SmartPtr* apOut);

void QueuedCellAttachManager_UnqueueAttach_TESObjectCELL_Reference(void* apManager, void* aChildRef)
{
    SmartPtr spoldParentDummy;
    long* pLock = (long*)((uint8_t*)apManager + 0x50);
    unsigned int spins = 0;
    if (_InterlockedCompareExchange(pLock, 1, 0) != 0)
    {
        do
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        while (_InterlockedCompareExchange(pLock, 1, 0) != 0);
    }
    _mm_mfence();
    QueuedCellAttachManager_UnqueueAttachImpl(apManager, aChildRef, &spoldParentDummy);
    if (pLock != 0)
    {
        _mm_mfence();
        _InterlockedExchange(pLock, 0);
    }
}
}   // namespace ns_QueuedCellAttachManager_UnqueueAttach_TESObjectCELL_Reference

// @f4 0x1403e4d60  shared/tesforms/world/TESObjectCELL_Reference.cpp:2143
// Set while this thread already holds the physics world's lock.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class hkVector4f;

class hknpBSWorld {
public:
    void markForWrite();  // markForWrite
    void unmarkForWrite();  // unmarkForWrite
    void unmarkForRead();  // unmarkForRead
};

class bhkNPCollisionObject {
public:
    bool IsBodyStaticOrKeyframed() const;
    bool IsBodyStatic() const;
    hknpBSWorld* GetWorld();  // AccessWorld
    bool SetVelocity(const hkVector4f& arLinear, const hkVector4f& arAngular);

    uint8_t objectData[0x18];
    uint16_t usFlags;
};

// The zero vector.
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;

// Holds a read or write lock on a physics world.
struct bhkWorldLock {
    enum Mode { kRead, kWrite, kNone };

    bhkWorldLock(hknpBSWorld* apWorld) : pWorld(apWorld), eMode(kWrite)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (pWorld)
                pWorld->markForWrite();
        } else {
            pWorld = 0;
            eMode = kNone;
        }
    }
    ~bhkWorldLock() { Release(); }

    void Release()
    {
        if (pWorld) {
            if (eMode == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    bhkWorldLock& operator=(bhkWorldLock&& arOther)
    {
        if (pWorld != arOther.pWorld) {
            if (pWorld) {
                Release();
                pWorld = 0;
                eMode = kNone;
            }
            pWorld = arOther.pWorld;
            eMode = arOther.eMode;
            arOther.pWorld = 0;
        }
        return *this;
    }

    hknpBSWorld* pWorld;
    Mode eMode;
};

enum BSEventNotifyControl { kContinue, kStop };

// Stops a keyframed body, locking its world for writing unless it is the world already locked (a cell-reference lambda).
struct StopKeyframedBody {
    BSEventNotifyControl TESObjectCELL_Reference_lambda_35d78784_operator_call(bhkNPCollisionObject* apObject) const;

    bhkWorldLock* pLock;
    hknpBSWorld* pLockedWorld;
};

// src: PC_PDB_2019 0x1403e4d60 (lambda in TESObjectCELL_Reference.cpp)
BSEventNotifyControl StopKeyframedBody::TESObjectCELL_Reference_lambda_35d78784_operator_call(bhkNPCollisionObject* apObject) const
{
    if (apObject && apObject->IsBodyStaticOrKeyframed() && !apObject->IsBodyStatic()) {
        if (pLockedWorld != apObject->GetWorld())
            *pLock = bhkWorldLock(apObject->GetWorld());
        apObject->usFlags |= 0x40;
        apObject->SetVelocity(g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_2_m128_f32_0);
    }
    return kContinue;
}

// @f4 0x1403e5290  gamebryo/corelibs/nimain/NiObjectNET.h:131
namespace ns_TESObjectCELL_Reference_lambda_0655501c_operator_call {
// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

extern const BSFixedString NodeChildLockTag;   // the extra data's name

class NiObject
{
public:
    virtual ~NiObject();
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    long m_uiRefCount;
};

class NiExtraData : public NiObject
{
public:
    NiExtraData();
    // NiExtraData::SetName
    void SetName(const BSFixedString& arName);
    void* m_kName;
};

namespace
{
class BSChildLockExtra : public NiExtraData
{
public:
    BSChildLockExtra() { SetName(NodeChildLockTag); }
    virtual ~BSChildLockExtra();
    InitializedSpinLock kLock;      // +0x18
};
}

// src: PC_PDB_2019 0x1403e5290 (creates the extra data that carries a child lock)
NiExtraData* TESObjectCELL_Reference_lambda_0655501c_operator_call()
{
    return new BSChildLockExtra;
}
}   // namespace ns_TESObjectCELL_Reference_lambda_0655501c_operator_call

// @f4 0x1403e5ac0  gamebryo/corelibs/nimain/NiExtraData.h:166
namespace ns_NiExtraDataContainer_GetOrCreate_lambda_0655501c {

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct NiExtraDataContainer
{
    void** ExtraA_pBuffer;
    uint32_t ExtraA_iAllocSize;
    uint32_t unk0C;
    uint32_t ExtraA_iSize;
    uint32_t unk14;
    BSReadWriteLock lock;
    void* GetOrCreate(void* key, void* data);
};

int NiExtraDataContainer_FindIndex(NiExtraDataContainer* list, void* key);
void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(NiExtraDataContainer* list, void* entry);
void NiExtraDataContainer_CheckLargeSize(NiExtraDataContainer* list);
void* TESObjectCELL_Reference_lambda_0655501c_operator_call(void* data);

void* NiExtraDataContainer::GetOrCreate(void* arKey, void* arFunc)
{
    BSAutoWriteLock guard(&lock);
    void* entry;
    int index = NiExtraDataContainer_FindIndex(this, arKey);
    if (index >= 0)
    {
        entry = ExtraA_pBuffer[(uint32_t)index];
    }
    else
    {
        entry = TESObjectCELL_Reference_lambda_0655501c_operator_call(arFunc);
        if (entry)
        {
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(this, entry);
            NiExtraDataContainer_CheckLargeSize(this);
        }
    }
    return entry;
}
}   // namespace ns_NiExtraDataContainer_GetOrCreate_lambda_0655501c

// @f4 0x1403e9130  bscore/bstsingleton.h:197
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTSingletonSDM_KillSDM_QueuedCellAttachManager {
// The shared header's own switch: it declares the array base's and the heap allocator's destructors, which the game's
// code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name; class, base, member, method and parameter names, layouts)

namespace
{
class QueuedCellAttachManager;
}

// pinstanceS (src: PDB 1.10.155), the function-local static of the singleton base's QInstancePtr: the queued cell
// attach manager; the shared map does not name it
extern QueuedCellAttachManager* BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager;


template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
    static void Destroy(T* apPtr) { apPtr->~T(); }
};

template <class Traits>
struct BSTSingletonSDMBase;

template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : public BSTSDMTraits<T, Op>, private Op
{
    // The function-local static of QInstancePtr, read through its placeholder because the checker binds only
    // placeholders (the template has one instance here); it is zero-initialized, so there is no guard or registration
    // to write.
    static T*& QInstancePtr() { return BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager; }

    static void KillSDM()
    {
        if (QInstancePtr())
        {
            Op::Destroy(QInstancePtr());
            QInstancePtr() = 0;
        }
    }
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > >
{
    static void KillSDM();
};

// src: PDB 1.10.155 (the handle's bits); private stand-ins until include/ has them
template <int IndexBitCount, int AgeBitCount>
class BSUntypedPointerHandle
{
    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESObjectREFR;

// src: PDB 1.10.155 (the hash map's layering: the map traits, the map base with the map policy as its second base,
// the scatter table, its base and kernel, the kernel's first base being the table traits; the base's destructor)
template <class KeyType, class T, class KVSPolicy, class HashPolicy, class EntryAllocator, unsigned int Count>
struct BSTScatterTableTraits
{
};

struct BSTScatterTableDefaultKVStorage;

template <class KeyType>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class KeyType, class T, class KVSPolicy>
struct BSTScatterTableEntry
{
};

template <class Traits>
class BSTScatterTableKernel : public Traits
{
protected:
    uint64_t unknown000[0x3];
};

template <class Traits>
class BSTScatterTableBase : protected BSTScatterTableKernel<Traits>
{
protected:
    ~BSTScatterTableBase();

    uint64_t unknown018[0x2];
};

template <class KeyType, class T, class KVSPolicy, template <class> class HashPolicy,
          template <class> class EntryAllocator, unsigned int Count>
class BSTScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<KeyType, T, KVSPolicy, HashPolicy<KeyType>,
                                                       EntryAllocator<BSTScatterTableEntry<KeyType, T, KVSPolicy> >, Count> >
{
};

template <class KeyType, class T>
class BSTDefaultScatterTable : public BSTScatterTable<KeyType, T, BSTScatterTableDefaultKVStorage,
                                                      BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

template <class KeyType, class T, class Policy>
struct BSTHashMapTraits
{
};

template <class Traits>
class BSTHashMapBase;

template <class KeyType, class T, class Policy>
class BSTHashMapBase<BSTHashMapTraits<KeyType, T, Policy> > : public BSTHashMapTraits<KeyType, T, Policy>, private Policy
{
};

template <class KeyType, class T, template <class, class> class Policy>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<KeyType, T, Policy<KeyType, T> > >
{
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types; its destructor clears it and frees the block);
// Clear's instance has no map name and is declared under its placeholder
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    // BSTArray::Clear (src: PDB 1.10.155)
    void Clear(bool abFreeMemory);
};

namespace
{
class QueuedNodeAttaches;

// src: PDB 1.10.155 (base, members); a private stand-in until include/ has it. The destructor is the compiler's.
class QueuedCellAttachManager : public BSTSingletonSDM<QueuedCellAttachManager, BSTSingletonSDMOpStaticBuffer>
{
    BSTArray<std::unique_ptr<QueuedNodeAttaches>, BSTArrayHeapAllocator> QueuedAttaches;
    BSTHashMap<BSPointerHandle<TESObjectREFR>, unsigned int, BSTDefaultScatterTable> QueuedReferenceMap;
    uint8_t unknown050[0x8];
};
}

// src: PDB 1.10.155 (function name)
// The instance is written as its explicit specialization; the body is the template's: the base destroys the instance in
// its static buffer, if there is one, and clears the pointer.
template <>
void BSTSingletonSDM<QueuedCellAttachManager, BSTSingletonSDMOpStaticBuffer>::KillSDM()
{
    BSTSingletonSDMBase<BSTSDMTraits<QueuedCellAttachManager, BSTSingletonSDMOpStaticBuffer<QueuedCellAttachManager> > >::
        KillSDM();
}
}   // namespace ns_BSTSingletonSDM_KillSDM_QueuedCellAttachManager
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403e9180  bscore/bstsingleton.h:128
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTSingletonSDMBase_KillSDM_QueuedCellAttachManager {
// The shared header's own switch: it declares the array base's and the heap allocator's destructors, which the game's
// code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name; class, base, member, method and parameter names, layouts)

namespace
{
class QueuedCellAttachManager;
}

// pinstanceS (src: PDB 1.10.155), the function-local static of the singleton base's QInstancePtr: the queued cell
// attach manager; the shared map does not name it
extern QueuedCellAttachManager* BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager;


template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
    static void Destroy(T* apPtr) { apPtr->~T(); }
};

template <class Traits>
struct BSTSingletonSDMBase;

template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : public BSTSDMTraits<T, Op>, private Op
{
    // The function-local static of QInstancePtr, read through its placeholder because the checker binds only
    // placeholders (the template has one instance here); it is zero-initialized, so there is no guard or registration
    // to write.
    static T*& QInstancePtr() { return BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager; }

    static void KillSDM();
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > >
{
    static void KillSDM();
};

// src: PDB 1.10.155 (the handle's bits); private stand-ins until include/ has them
template <int IndexBitCount, int AgeBitCount>
class BSUntypedPointerHandle
{
    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESObjectREFR;

// src: PDB 1.10.155 (the hash map's layering: the map traits, the map base with the map policy as its second base,
// the scatter table, its base and kernel, the kernel's first base being the table traits; the base's destructor)
template <class KeyType, class T, class KVSPolicy, class HashPolicy, class EntryAllocator, unsigned int Count>
struct BSTScatterTableTraits
{
};

struct BSTScatterTableDefaultKVStorage;

template <class KeyType>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class KeyType, class T, class KVSPolicy>
struct BSTScatterTableEntry
{
};

template <class Traits>
class BSTScatterTableKernel : public Traits
{
protected:
    uint64_t unknown000[0x3];
};

template <class Traits>
class BSTScatterTableBase : protected BSTScatterTableKernel<Traits>
{
protected:
    ~BSTScatterTableBase();

    uint64_t unknown018[0x2];
};

template <class KeyType, class T, class KVSPolicy, template <class> class HashPolicy,
          template <class> class EntryAllocator, unsigned int Count>
class BSTScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<KeyType, T, KVSPolicy, HashPolicy<KeyType>,
                                                       EntryAllocator<BSTScatterTableEntry<KeyType, T, KVSPolicy> >, Count> >
{
};

template <class KeyType, class T>
class BSTDefaultScatterTable : public BSTScatterTable<KeyType, T, BSTScatterTableDefaultKVStorage,
                                                      BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

template <class KeyType, class T, class Policy>
struct BSTHashMapTraits
{
};

template <class Traits>
class BSTHashMapBase;

template <class KeyType, class T, class Policy>
class BSTHashMapBase<BSTHashMapTraits<KeyType, T, Policy> > : public BSTHashMapTraits<KeyType, T, Policy>, private Policy
{
};

template <class KeyType, class T, template <class, class> class Policy>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<KeyType, T, Policy<KeyType, T> > >
{
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types; its destructor clears it and frees the block);
// Clear's instance has no map name and is declared under its placeholder
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    // BSTArray::Clear (src: PDB 1.10.155)
    void Clear(bool abFreeMemory);
};

namespace
{
class QueuedNodeAttaches;

// src: PDB 1.10.155 (base, members); a private stand-in until include/ has it. The destructor is the compiler's.
class QueuedCellAttachManager : public BSTSingletonSDM<QueuedCellAttachManager, BSTSingletonSDMOpStaticBuffer>
{
    BSTArray<std::unique_ptr<QueuedNodeAttaches>, BSTArrayHeapAllocator> QueuedAttaches;
    BSTHashMap<BSPointerHandle<TESObjectREFR>, unsigned int, BSTDefaultScatterTable> QueuedReferenceMap;
    uint8_t unknown050[0x8];
};
}

// src: PDB 1.10.155 (function name)
// The instance is written as its explicit specialization; the body is the template's: the instance in the static
// buffer, if there is one, is destroyed through the policy and the pointer cleared.
template <>
void BSTSingletonSDMBase<BSTSDMTraits<QueuedCellAttachManager, BSTSingletonSDMOpStaticBuffer<QueuedCellAttachManager> > >::
    KillSDM()
{
    if (QInstancePtr())
    {
        BSTSingletonSDMOpStaticBuffer<QueuedCellAttachManager>::Destroy(QInstancePtr());
        QInstancePtr() = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_QueuedCellAttachManager
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403e92b0  shared/tesforms/world/TESObjectCELL_Reference.cpp:315
namespace ns_QueuedNodeAttaches_PerformAttaches {
class NiAVObject;
class NiNode;
class NiTimeController;
template <class T> class NiTNewInterface;

// src: PC_PDB_2019 (m_pObject and the pointer operations)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject) pOldObject->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PC_PDB_2019 layouts
class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;

    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};


template <class Storage, class Owner>
class NiTFlags
{
public:
    Storage uiUnknown00; // meaning unknown
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

template <class T, class Allocator>
class NiTArray
{
public:
    virtual ~NiTArray();
    void SetSize(unsigned int uiMaxSize);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
struct BSActiveGraphIfInactiveEvent;

// The shared header omits this virtual table.
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void UnknownVirtual4A();
    virtual void UnknownVirtual4B();
    virtual void UnknownVirtual4C();
    virtual void UnknownVirtual4D();
    virtual void UnknownVirtual4E();
    virtual void UnknownVirtual4F();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual51();
    virtual void UnknownVirtual52();
    virtual void UnknownVirtual53();
    virtual void UnknownVirtual54();
    virtual void UnknownVirtual55();
    virtual void UnknownVirtual56();
    virtual void UnknownVirtual57();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual59();
    virtual void UnknownVirtual5A();
    virtual void UnknownVirtual5B();
    virtual void UnknownVirtual5C();
    virtual void UnknownVirtual5D();
    virtual void UnknownVirtual5E();
    virtual void UnknownVirtual5F();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual61();
    virtual void UnknownVirtual62();
    virtual void UnknownVirtual63();
    virtual void UnknownVirtual64();
    virtual void UnknownVirtual65();
    virtual void UnknownVirtual66();
    virtual void UnknownVirtual67();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual69();
    virtual void UnknownVirtual6A();
    virtual void UnknownVirtual6B();
    virtual void UnknownVirtual6C();
    virtual void UnknownVirtual6D();
    virtual void UnknownVirtual6E();
    virtual void UnknownVirtual6F();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual71();
    virtual void UnknownVirtual72();
    virtual void UnknownVirtual73();
    virtual void UnknownVirtual74();
    virtual void UnknownVirtual75();
    virtual void UnknownVirtual76();
    virtual void UnknownVirtual77();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual79();
    virtual void UnknownVirtual7A();
    virtual void UnknownVirtual7B();
    virtual void UnknownVirtual7C();
    virtual void UnknownVirtual7D();
    virtual void UnknownVirtual7E();
    virtual void UnknownVirtual7F();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual81();
    virtual void UnknownVirtual82();
    virtual void UnknownVirtual83();
    virtual void UnknownVirtual84();
    virtual void UnknownVirtual85();
    virtual void UnknownVirtual86();
    virtual void UnknownVirtual87();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual89();
    virtual void UnknownVirtual8A();
    virtual void UnknownVirtual8B();
    virtual NiAVObject* Get3D() const;
};

struct HandleEntry
{
    uint32_t uiBits;             // age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x03e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiBits & 0x04000000) || (rEntry.uiBits & 0x03e00000) != uiAge ||
                (aspObject->NiRefObject::GetRefCount() >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject.getPtr() != 0;
    }
};

template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        Manager::GetSmartPointer(arHandle, *this);
    }
};

extern BSFixedString NodeChildLockTag;

// src: PC_PDB_2019 (arena member names from its other instantiations)
template <class T, class Allocator, unsigned int Count>
class BSTObjectArena : private Allocator
{
public:
    struct Page
    {
        char cUnknown00[sizeof(T) * Count]; // meaning unknown, used here as arena entry storage
        Page* pUnknown400; // meaning unknown
    };
    struct Iterator
    {
        T* pUnknown00; // meaning unknown
        Page* pUnknown08; // meaning unknown
        Iterator(T* apCurrPos, Page* apCurrPage) : pUnknown00(apCurrPos), pUnknown08(apCurrPage) {}
        T* operator->() const { return pUnknown00; }
        Iterator& operator++()
        {
            ++pUnknown00;
            if (pUnknown00 >= reinterpret_cast<T*>(&pUnknown08->pUnknown400))
            {
                pUnknown08 = pUnknown08->pUnknown400;
                if (pUnknown08)
                    pUnknown00 = reinterpret_cast<T*>(pUnknown08->cUnknown00);
            }
            return *this;
        }
        bool operator!=(const Iterator& arOther) const { return pUnknown00 != arOther.pUnknown00; }
    };

    // src: PC_PDB_2019 0x1403eaed0
    Iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? Iterator(end().pUnknown00, 0) // Q14: Preserve the two iterator temporaries.
                                           : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        T* pPos = reinterpret_cast<T*>(pCurrAddPos);
        if (pCurr && pPos >= reinterpret_cast<T*>(&pCurr->pUnknown400) && pCurr->pUnknown400)
            pPos = reinterpret_cast<T*>(pCurr->pUnknown400->cUnknown00);
        return Iterator(pPos, pCurr);
    }

    Page* pHead;        // 0x00
    Page** ppTail;      // 0x08
    Page* pCurr;        // 0x10
    Page* pAvail;       // 0x18
    char* pCurrAddPos;  // 0x20
    char* pCurrHeadPos; // 0x28
    unsigned int Size;  // 0x30
};

namespace
{
class BSChildLockExtra : public NiExtraData
{
public:
    BSSpinLock kUnknown18; // meaning unknown

    class AutoLock
    {
    public:
        explicit AutoLock(NiNode& node) : pUnknown00(0) // src: PC_PDB_2019 0x1403e71d0
        {
            if (static_cast<unsigned char>(node.m_uFlags.uiUnknown00 >> 47) & 1) // Q14: Narrow after shifting to produce the byte test.
            {
                pUnknown00 = static_cast<BSChildLockExtra*>(node.GetExtraData(NodeChildLockTag));
                if (pUnknown00)
                    pUnknown00->kUnknown18.Lock();
            }
        }

        ~AutoLock()
        {
            if (pUnknown00)
                pUnknown00->kUnknown18.Unlock();
        }

    private:
        BSChildLockExtra* pUnknown00; // meaning unknown
    };
};

class QueuedAttachData
{
public:
    mutable BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hUnknown00; // meaning unknown
    bool bUnknown04; // meaning unknown

    // src: PC_PDB_2019 0x1403e9220
    void PerformAttach(const NiPointer<NiNode>& aspParent,
                       void (*apPerformAttachFunc)(TESObjectREFR&, NiNode*, bool)) const
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spChildRef(
            hUnknown00);
        if (spChildRef.getPtr() && spChildRef->Get3D() != 0)
        {
            apPerformAttachFunc(*spChildRef.getPtr(), aspParent.getPtr(), bUnknown04);
        }
    }
};

class QueuedNodeAttaches
{
public:
    void PerformAttaches() const;

    NiPointer<NiNode> spUnknown00; // meaning unknown
    void (*pUnknown08)(TESObjectREFR&, NiNode*, bool); // meaning unknown
    BSTObjectArena<QueuedAttachData, BSTObjectArenaHeapAlloc, 128> kUnknown10; // meaning unknown
};
}

// src: PC_PDB_2019 0x1403e92b0
void QueuedNodeAttaches::PerformAttaches() const
{
    if (spUnknown00.getPtr() &&
        static_cast<unsigned int>(spUnknown00->m_kChildren.m_usMaxSize) - spUnknown00->m_kChildren.m_usESize < kUnknown10.Size)
    {
        BSChildLockExtra::AutoLock lock(*spUnknown00.getPtr());
        spUnknown00->m_kChildren.SetSize(static_cast<unsigned int>(spUnknown00->m_kChildren.m_usGrowBy) +
                                        spUnknown00->m_kChildren.m_usESize + kUnknown10.Size);
    }

    BSTObjectArena<QueuedAttachData, BSTObjectArenaHeapAlloc, 128>::Iterator iter = kUnknown10.begin();
    BSTObjectArena<QueuedAttachData, BSTObjectArenaHeapAlloc, 128>::Iterator iterEnd = kUnknown10.end();
    for (; iter != iterEnd; ++iter)
    {
        iter->PerformAttach(spUnknown00, pUnknown08);
    }
}
}   // namespace ns_QueuedNodeAttaches_PerformAttaches
