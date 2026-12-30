// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiMatrix3.h"
#include "BaseFormComponent.h"
#include "BSExtraData.h"
#include "NiBound.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "TESForm.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <float.h>
#include <stddef.h>
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include <cstdint>
#include <xmmintrin.h>
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include <atomic>
#include <DirectXMath.h>
#include <math.h>
#include "NiObject.h"
#include "BSPointerHandle.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "shared/BGSMovableStatic.h"
#include "shared/BSISoundOutputModel.h"
#include "shared/ChildBounds.h"
#include "shared/ChildCollection.h"
#include "shared/ChildData.h"
#include "shared/ChildListener.h"
#include "shared/ChildShape.h"
#include "shared/DispatchField.h"
#include "shared/DispatchSink.h"
#include "shared/DispatchSource.h"
#include "shared/Dispatcher.h"
#include "shared/Filter.h"
#include "shared/ReadWriteLock.h"
#include "shared/RefCounted.h"
#include "shared/Shape.h"
#include "shared/Walker.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeKeyPath.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "SEX.h"
#include "shared/BGSEquipIndex.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSHandleRefObject.h"
#include "IAnimationGraphManagerHolder.h"
#include "shared/Form.h"
#include "shared/NiTNewInterface.h"
#include "shared/ListNode.h"
#include "hkAabb16.h"
#include "shared/TargetStruct.h"
#include "shared/HandleRefObject.h"
#include "shared/BGSObjectInstance.h"
#include "Actor.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "BSTArray_inst.h"
#include "TESFileContainer.h"
#include "BSTSingletonImplicit.h"
#include "NiExtraData.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "AIProcess.h"
#include "shared/ProcessLists.h"
#include "NiPoint4.h"
#include "fields/TESObjectREFR.h"
#include "fields/NiNode.h"
#include "types/BGSLocation.h"
#include "types/DoorTeleportData.h"
#include "types/TESObjectCELL.h"
#include "types/ExtraDataList.h"
#include "types/LOADED_REF_DATA.h"
#include "types/BaseExtraList.h"
#include "types/BGSRefAlias.h"
#include "types/BSDynamicTriShape.h"
#include "types/NiRTTI.h"
#include "types/NiTimeController.h"
#include "types/BSLight.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "shared/NiColorA.h"
#include "types/BGSPrimitive.h"
#include "types/NiControllerSequence.h"
#include "types/NiControllerManager.h"
#include "types/ExtraSayToTopicInfo.h"
#include "BSSoundHandle.h"
#include "types/FORM_ENUM_STRING.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSSoundOutput.h"
#include "types/BGSInventoryItem.h"
#include "types/BGSLocationRefType.h"
#include "types/AnimationObjects.h"
#include "types/BGSDecalGroup.h"
#include "types/BSMultiBoundRoom.h"
#include "types/BSOcclusionShape.h"
#include "types/BSPortal.h"
#include "types/BSPortalGraph.h"
#include "types/NiNode.h"
#include "types/BGSMaterialSwap.h"
#include "types/TESWaterForm.h"
#include "types/TESWaterSystem.h"
#include "types/BGSScene.h"
#include "types/TESTopic.h"
#include "types/NiCamera.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BSAudioManager.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpCollisionQuery.h"
#include "shared/hknpCollisionQueryContext.h"
#include "types/ExtraTeleport.h"
#include "types/ExtraEnableStateParent.h"
#include "types/ExtraLinkedRef.h"
#include "types/ExtraActivateRef.h"
#include "types/ExtraMultiBoundRef.h"
#include "types/REFR_LOCK.h"
#include "types/TESTopicInfo.h"
#include "types/BSFixedStringCS.h"
#include "types/SubtitleManager.h"
#include "types/BSInputEnableManager.h"
#include "types/DialogueItem.h"
#include "types/ExtraLight.h"
#include "types/BSFadeNode.h"
#include "shared/Container.h"
#include "types/CALCED_OBJECT.h"
#include "types/TESObject.h"
#include "types/TESContainer.h"
#include "types/BGSEquipSlot.h"
#include "types/TESObjectLAND.h"
#include "types/INTERIOR_DATA.h"
#include "types/NavMeshArray.h"
#include "types/FORM.h"
#include "BSPathingLocation.h"
#include "types/RagDollData.h"
#include "enums/BGSBodyPartDefs.h"
#include "enums/BGSInventoryListEvent.h"
#include "enums/BIPED_OBJECT.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/EXTRA_FLAGS_ENUM.h"
#include "enums/OBJECT_ACTION.h"
#include "enums/SCENE_ACTION_TYPE.h"
#include "enums/TOPIC_INFO_RESULT_SCRIPT.h"

// @f4 0x1403eb0c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectREFR_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectREFR_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectREFR_lambda_3917b636_operator_call

// @f4 0x1403eb110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectREFR_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESObjectREFR_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectREFR_lambda_4b841932_operator_call

// @f4 0x1403eb180  bsmain/Setting.h:704
namespace ns_TESObjectREFR_lambda_b4f61d57_operator_call {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int TESObjectREFR_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* apSetting)
{
    if (apSetting != NULL) {
        void* a = apSetting;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_TESObjectREFR_lambda_b4f61d57_operator_call

// @f4 0x1403eb1e0  bsmain/Setting.h:728
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int TESObjectREFR_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}

// @f4 0x1403eb220  shared/tesforms/world/TESObjectREFR.cpp:9701
#pragma push_macro("F4_V")
#pragma push_macro("F4_V10")
namespace ns_TESObjectREFR_Util_ExistInSameSpace {
class TESWorldSpace
{
public:
    enum PARENT_USE_FLAG { PU_LAND = 0 };
    TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeUseFlag) const;
};

// src: PC_PDB_2019 (TESObjectCELL; only the members used here)
class TESObjectCELL
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }
    // src: PC_PDB_2019 (TESObjectCELL::GetWorldSpace; this body compiles to its kept copy 0x140008880)
    TESWorldSpace* GetWorldSpace() const
    {
        return IsInterior() ? 0 : pWorldSpace;
    }

    unsigned char pad0[0x40];
    unsigned char cCellFlags;      // 0x40
    unsigned char pad41[0x87];
    TESWorldSpace* pWorldSpace;    // 0xc8
};

#define F4_V(n) virtual void vf##n() = 0;
#define F4_V10(a) F4_V(a##0) F4_V(a##1) F4_V(a##2) F4_V(a##3) F4_V(a##4) F4_V(a##5) F4_V(a##6) F4_V(a##7) F4_V(a##8) F4_V(a##9)

// src: PC_PDB_2019 (TESObjectREFR; only the parent cell and the virtual at slot 190 are used here)
class TESObjectREFR
{
public:
    F4_V10(0) F4_V10(1) F4_V10(2) F4_V10(3) F4_V10(4) F4_V10(5) F4_V10(6) F4_V10(7) F4_V10(8) F4_V10(9)
    F4_V10(10) F4_V10(11) F4_V10(12) F4_V10(13) F4_V10(14) F4_V10(15) F4_V10(16) F4_V10(17)
    F4_V(180) F4_V(181) F4_V(182) F4_V(183) F4_V(184) F4_V(185) F4_V(186) F4_V(187) F4_V(188) F4_V(189)
    virtual TESObjectCELL* GetSaveParentCell() const = 0;   // slot 190 (+0x5f0)

    TESObjectCELL* GetParentCell() const { return pParentCell; }
    // src: PC_PDB_2019 (TESObjectREFR::GetWorldspace; this body compiles to its kept copy 0x14040f290, which the map
    // lists without const; it is declared const here so the const references can use it)
    TESWorldSpace* GetWorldspace() const
    {
        TESWorldSpace* pWorld = 0;
        TESObjectCELL* pCell = pParentCell;
        if (!pCell)
            pCell = GetSaveParentCell();
        if (pCell)
            pWorld = pCell->GetWorldSpace();
        return pWorld;
    }

    unsigned char pad[0xb0];
    TESObjectCELL* pParentCell;    // 0xb8
};

class TESObjectREFR_Util
{
public:
    static bool ExistInSameSpace(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2, bool abSameIfSameLandData);
};

// src: PC_PDB_2019 0x1403eb220
// True when both references are in the same interior cell, or in the same worldspace (with abSameIfSameLandData,
// also when the worldspaces share their land parent).
bool TESObjectREFR_Util::ExistInSameSpace(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2, bool abSameIfSameLandData)
{
    TESObjectCELL* pCell1 = apRef1->GetParentCell();
    TESObjectCELL* pCell2 = apRef2->GetParentCell();
    bool bResult;
    if ((pCell1 && pCell1->IsInterior()) || (pCell2 && pCell2->IsInterior()))
        bResult = pCell1 == pCell2;
    else
    {
        TESWorldSpace* pWorld1 = pCell1 ? pCell1->GetWorldSpace() : apRef1->GetWorldspace();
        TESWorldSpace* pWorld2 = pCell2 ? pCell2->GetWorldSpace() : apRef2->GetWorldspace();
        // Q14: one exit, and the same-worldspace case written last (its mov al,1 block sits at the end of the game code)
        if (pWorld1 != pWorld2)
        {
            if (abSameIfSameLandData && pWorld1 && pWorld2)
            {
                TESWorldSpace* pParent = pWorld1->GetParentWorld(TESWorldSpace::PU_LAND);
                if (pParent)
                    pWorld1 = pParent;
                pParent = pWorld2->GetParentWorld(TESWorldSpace::PU_LAND);
                if (pParent)
                    pWorld2 = pParent;
                bResult = pWorld1 == pWorld2;
            }
            else
                bResult = false;
        }
        else
            bResult = true;
    }
    return bResult;
}
}   // namespace ns_TESObjectREFR_Util_ExistInSameSpace
#pragma pop_macro("F4_V")
#pragma pop_macro("F4_V10")

// @f4 0x1403eb360  shared/tesforms/world/TESObjectREFR.cpp:15129
extern "C" unsigned long long SAttach_QAttachMap(unsigned long long a, unsigned long long b, unsigned long long c, unsigned long long d);
extern "C" unsigned long long NiTMapBase_RemoveAll_TESObjectREFR(unsigned long long a);

unsigned long long AttachMapManager_KillSDM(unsigned long long a, unsigned long long b, unsigned long long c, unsigned long long d)
{
    return NiTMapBase_RemoveAll_TESObjectREFR(SAttach_QAttachMap(a, b, c, d));
}

// @f4 0x1403eb380  shared/tesforms/world/TESObjectREFR.cpp:398
namespace ns_Activation_RegisterSink {
struct Object;
struct Owner;
Owner* Activation_QEventSource(Object* object);
void BSTEventSource_Activation_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Activation_RegisterSink(Object* apSink)
{
    BSTEventSource_Activation_Event_RegisterSink(Activation_QEventSource(apSink), apSink);
}
}   // namespace ns_Activation_RegisterSink

// @f4 0x1403eb3b0  shared/tesforms/world/TESObjectREFR.cpp:403
struct Object;
struct Owner;
Owner* Activation_QEventSource(Object* object);
void BSTEventSource_Activation_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Activation_UnregisterSink(Object* object)
{
    BSTEventSource_Activation_Event_UnregisterSink(Activation_QEventSource(object), object);
}

// @f4 0x1403eb410  shared/tesforms/world/TESObjectREFR.cpp:612
namespace ns_TESObjectREFR_dtor {
struct TESObjectREFR;
struct ExtraDataList;

class TESBoundObject;
struct TESObjectREFR
{
    void* m0;
    uint8_t pad8[0x8];
    uint32_t iFormFlags;
    uint32_t iFormID;
    unsigned char m18;
    uint8_t pad19[0x7];
    void* m20;
    uint32_t m_uiRefCount;
    uint8_t pad2c[0x4];
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    unsigned char m60;
    uint8_t pad61[0x7f];
    TESBoundObject* data_pObjectReference;
    uint8_t pade8[0x18];
    ExtraDataList* spExtraList_pPtr;
    uint8_t pad108[0x3];
    unsigned char bPredestroyed;
};

struct ExtraDataList
{
    int uiRefCount;
};

extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char BSTEventSink_BSAnimationGraphEvent_vftable[];
extern unsigned char ActorValueOwner_vftable[];
extern unsigned char BSTEventSink_BSActiveGraphIfInactiveEvent_vftable[];
extern unsigned char BSTEventSink_BGSInventoryListEvent_Event_vftable[];
extern unsigned char TESObjectREFR_vftable_TESForm[];
extern unsigned char TESObjectREFR_vftable_BSHandleRefObject[];
extern unsigned char TESObjectREFR_vftable_BSActiveGraphIfInactiveEvent[];
extern unsigned char TESObjectREFR_vftable_BSAnimationGraphEvent[];
extern unsigned char TESObjectREFR_vftable_BGSInventoryListEvent[];
extern unsigned char TESObjectREFR_vftable_IAnimationGraphManagerHolder[];
extern unsigned char TESObjectREFR_vftable_IKeywordFormBase[];
extern unsigned char TESObjectREFR_vftable_ActorValueOwner[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* ExtraDataList_dtor(void*);
void* IKeywordFormBase_dtor(void*);
void TESForm_dtor(void*);
void* TESObjectREFR_Predestroy(void*);
void* TESObjectREFR_FreeLoadedData(void*);
void* BSTEventSource_ActorValueEvents_ActorValueChangedEvent_dtor(void*);
void* TESObjectREFR_Events_SendFormDeleteEvent(uint32_t);
void* TESObjectREFR_CleanUpNewSpecialRef(void*);
void* IAnimationGraphManagerHolder_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void TESObjectREFR_dtor(TESObjectREFR* apThis)
{
    apThis->m0 = TESObjectREFR_vftable_TESForm;
    apThis->m20 = TESObjectREFR_vftable_BSHandleRefObject;
    apThis->m30 = TESObjectREFR_vftable_BSActiveGraphIfInactiveEvent;
    apThis->m38 = TESObjectREFR_vftable_BSAnimationGraphEvent;
    apThis->m40 = TESObjectREFR_vftable_BGSInventoryListEvent;
    apThis->m48 = TESObjectREFR_vftable_IAnimationGraphManagerHolder;
    apThis->m50 = TESObjectREFR_vftable_IKeywordFormBase;
    apThis->m58 = TESObjectREFR_vftable_ActorValueOwner;
    if (((uint8_t)(apThis->iFormFlags >> 0xe) & 1) == 0 && (apThis->m18 & 1) != 0)
    {
        TESObjectREFR_Events_SendFormDeleteEvent(apThis->iFormID);
    }
    TESObjectREFR_CleanUpNewSpecialRef(apThis);
    if (apThis->bPredestroyed == 0 && apThis->data_pObjectReference != 0)
    {
        TESObjectREFR_Predestroy(apThis);
    }
    TESObjectREFR_FreeLoadedData(apThis);
    ExtraDataList* value9 = apThis->spExtraList_pPtr;
    if (value9 != 0)
    {
        if (_InterlockedDecrement((long*)&value9->uiRefCount) == 0)
        {
            ExtraDataList_dtor(value9);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value9, 0);
        }
    }
    BSTEventSource_ActorValueEvents_ActorValueChangedEvent_dtor(&apThis->m60);
    apThis->m58 = ActorValueOwner_vftable;
    IKeywordFormBase_dtor(&apThis->m50);
    IAnimationGraphManagerHolder_dtor(&apThis->m48);
    (&apThis->m40)[0] = BSTEventSink_BGSInventoryListEvent_Event_vftable;
    (&apThis->m38)[0] = BSTEventSink_BSAnimationGraphEvent_vftable;
    (&apThis->m30)[0] = BSTEventSink_BSActiveGraphIfInactiveEvent_vftable;
    apThis->m_uiRefCount &= 0x3ff;
    apThis->m20 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    TESForm_dtor(apThis);
}
}   // namespace ns_TESObjectREFR_dtor

// @f4 0x1403ebd00  shared/tesforms/world/TESObjectREFR.cpp:794
namespace ns_TESObjectREFR_PreModelLoaderQueueing {
// Does nothing (an empty override or callback).
void TESObjectREFR_PreModelLoaderQueueing()
{
}
}   // namespace ns_TESObjectREFR_PreModelLoaderQueueing

// @f4 0x1403ebd10  shared/tesforms/world/TESObjectREFR.cpp:799
namespace ns_TESObjectREFR_InitializeData {
extern void* pSaveLoadGame;
extern __declspec(thread) uint32_t BGSSaveLoadGame_iThreadSpecificFlags;

struct LOADED_REF_DATA {
    uint64_t HandleList_pHead;
    uint64_t m_spData3D_m_pObject;
    TESWaterForm* pCurrentWaterType;
    float fRelevantWaterHeight;
};

struct OBJ_REFR {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pObjectReference;
    uint64_t unk28;
};

class TESObjectREFR {
public:
    virtual void InitializeData();

protected:
    void FreeLoadedData();

public:
    uint64_t unk08[23];
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList;
    uint16_t usRefScale;
};

// src: PC_PDB_2019 0x1403ebd10
void TESObjectREFR::InitializeData() {
    uint64_t saved = data.pObjectReference;
    memset(&data, 0, sizeof(data));
    data.pObjectReference = saved;
    usRefScale = 100;
    if (pLoadedData) {
        pLoadedData->pCurrentWaterType = 0;
        pLoadedData->fRelevantWaterHeight = -3.4028234663852886e+38f;
    }
    if (!pSaveLoadGame || ((static_cast<uint8_t>(BGSSaveLoadGame_iThreadSpecificFlags >> 2) & 1) == 0)) {
        FreeLoadedData();
    }
}
}   // namespace ns_TESObjectREFR_InitializeData

// @f4 0x1403ebdb0  shared/tesforms/world/TESObjectREFR.cpp:822
namespace ns_TESObjectREFR_ClearData {
class TESActorBase;
class TESBoundObject : public TESForm {};
class TESActorBase : public TESBoundObject {};
class BaseExtraList {
public:
  BSExtraData *pHead, **ppTail;
  unsigned char *pFlags;
  bool HasExtra(unsigned char) const throw();
  BSExtraData *UnlinkExtra(unsigned char) throw();
  BSExtraData *AddExtra(BSExtraData *) throw();
  void RemoveExtra(BSExtraData *, bool) throw();
  void RemoveAllDefault(bool) throw();
  void RemoveAll(bool) throw();
};
template <class T> struct WritePolicy {
  static void Lock(T &lock) { lock.LockForWrite(); }
  static void Unlock(T &lock) { lock.UnlockWrite(); }
};
class ExtraDataList {
public:
  unsigned refCount;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  TESActorBase *GetLevCreaOriginalBase() const;
  TESObjectCELL *GetPersistentCell() const;
  void SetPersistentCell(TESObjectCELL *);
  BSExtraData *Detach(unsigned char type) {
    BSAutoLock<BSReadWriteLock, WritePolicy> lock(ExtraRWLock);
    return ExtraData.HasExtra(type) ? ExtraData.UnlinkExtra(type) : 0;
  }
  void Add(BSExtraData *extra) {
    BSAutoLock<BSReadWriteLock, WritePolicy> lock(ExtraRWLock);
    ExtraData.AddExtra(extra);
  }
  void Remove(BSExtraData *extra) {
    BSAutoLock<BSReadWriteLock, WritePolicy> lock(ExtraRWLock);
    ExtraData.RemoveExtra(extra, true);
  }
  void Clear(bool defaults) {
    BSAutoLock<BSReadWriteLock, WritePolicy> lock(ExtraRWLock);
    if (defaults)
      ExtraData.RemoveAllDefault(true);
    else
      ExtraData.RemoveAll(true);
  }
};
class TESDataHandler {
public:
  bool IsFormIDCreated(unsigned);
};
class TES {
public:
  bool IsCellLoaded(TESObjectCELL *, bool);
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern TES *tes_2;
extern void *pSaveLoadGame;
extern __declspec(thread) unsigned BGSSaveLoadGame_iThreadSpecificFlags;
extern __declspec(thread) bool TESDataHandler_bHotLoading;
struct OBJ_REFR {
  float Angle[4], Location[4];
  TESBoundObject *pObjectReference;
  unsigned char alignment[8];
};
class TESObjectREFR : public TESForm {
public:
  char referenceBases[0xb8 - sizeof(TESForm)];
  TESObjectCELL *pParentCell;
  OBJ_REFR data;
  void *pLoadedData, *pInventoryList;
  ExtraDataList *spExtraList;
  struct Methods {
    void *formAndReferenceMethods[136];
    void (*Set3D)(TESObjectREFR *, NiAVObject *, bool);
    void *modelMethods[3];
    NiAVObject *(*Get3D)(const TESObjectREFR *);
    void *inventoryMethods[27];
    void (*DestroyInventoryList)(TESObjectREFR *);
  };
  Methods *methods() const { return *reinterpret_cast<Methods *const *>(this); }
  bool IsLeveledCreature() const;
  void RemoveLight(bool);
  virtual void ClearData();
};
static inline bool IsReverting() { return ((BGSSaveLoadGame_iThreadSpecificFlags >> 2) & 1) != 0; }
// src: PC_PDB_2019 0x1403ebdb0
void TESObjectREFR::ClearData() {
  if ((!pSaveLoadGame || !IsReverting()) && data.pObjectReference &&
      BSTSingletonSDMBase_pinstanceS_TESDataHandler &&
      BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(data.pObjectReference->iFormID) &&
      IsLeveledCreature()) {
    delete data.pObjectReference;
    data.pObjectReference = spExtraList->GetLevCreaOriginalBase();
  }
  if (TESDataHandler_bHotLoading && methods()->Get3D(this)) {
    unsigned id = data.pObjectReference->iFormID;
    if ((id == 0x15 || id == 0x1f || id == 0x20) &&
        tes_2->IsCellLoaded(pParentCell, false))
      pParentCell->ClearPortalGraph();
  }
  if (!IsReverting())
    RemoveLight(false);
  TESObjectCELL *persistentCell = spExtraList->GetPersistentCell();
  bool defaults = false;
  if (IsReverting())
    defaults = true;
  BSExtraData *saved3D = 0, *savedAnimation = 0;
  if (methods()->Get3D(this)) {
    saved3D = spExtraList->Detach(0x58);
    savedAnimation = spExtraList->Detach(0x6d);
  }
  spExtraList->Clear(defaults);
  if (saved3D)
    spExtraList->Add(saved3D);
  if (savedAnimation)
    spExtraList->Add(savedAnimation);
  if (persistentCell)
    spExtraList->SetPersistentCell(persistentCell);
  if (!IsReverting())
    methods()->Set3D(this, 0, true);
  if (saved3D)
    spExtraList->Remove(saved3D);
  methods()->DestroyInventoryList(this);
}
}   // namespace ns_TESObjectREFR_ClearData

// @f4 0x1403ec0c0  shared/tesforms/world/TESObjectREFR.cpp:1158
namespace ns_TESObjectREFR_CreateDuplicateForm {
// src: RTTI (TESObjectREFR, Extra* data types). Takes the linking extra data
// off the reference, makes a copy of it without its base object, then puts
// the extra data back and sets up the copy.

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BSReadWriteLock_LockForWrite(void* lock);


class ExtraRandomTeleportMarker : public BSExtraData {};

struct BaseExtraList
{
    BSExtraData* head;
    BSExtraData* GetExtraData(uint8_t type) throw();
    void RemoveExtra(BSExtraData* data, bool free) throw();
    void AddExtra(BSExtraData* data) throw();
};

struct ReadLocker
{
    ReadLocker(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLocker() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    BSReadWriteLock* lock;
};

struct WriteLocker
{
    WriteLocker(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForWrite(lock); }
    ~WriteLocker() { if (lock) lock->UnlockWrite(); }
    BSReadWriteLock* lock;
};

struct ExtraDataList
{
    BSExtraData* GetByType(uint8_t type)
    {
        ReadLocker locker(&lock);
        return list.GetExtraData(type);
    }

    void Remove(BSExtraData* data)
    {
        WriteLocker locker(&lock);
        list.RemoveExtra(data, false);
    }

    void Add(BSExtraData* data)
    {
        WriteLocker locker(&lock);
        list.AddExtra(data);
    }

    void* unk00;
    BaseExtraList list;
    uint64_t pad10[2];
    BSReadWriteLock lock;
};

class TESObjectREFR;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V5();
    virtual void V6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual TESObjectREFR* CreateDuplicateForm(void* unused, void* source);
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
    virtual void V40();
    virtual void SetDelete(bool value);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void V50();
    virtual void V51();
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
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual void V99();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void Unk136(void* a, bool b);
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V176();
    virtual void V177();
    virtual void V178();
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void V183();
    virtual void V184();
    virtual void V185();
    virtual void V186();
    virtual void V187();
    virtual void V188();
    virtual void V189();
    virtual TESForm* GetUnk190();
    virtual void SetObjectReference(TESForm* object);
    uint64_t unk08[3];
};

struct RefCell
{
    uint64_t unk00[8];
    uint8_t  flags;              // +0x40
    uint8_t  pad41[0x87];
    void*    unkc8;              // +0xc8
};

class TESObjectREFR : public TESForm
{
public:
    uint64_t unk20[19];
    TESForm* objectReference;    // +0xb8
    uint64_t unkc0[8];
    ExtraDataList* extraList;    // +0x100

    virtual TESObjectREFR* CreateDuplicateForm(void* unused, void* source);
};

TESForm* TESForm_CreateDuplicateForm(TESForm* form, void* unused, void* source);
void     TESForm_SetPersistentFlag(TESForm* form, uint32_t value);
bool     TESObjectCELL_GetPersistentCell(TESForm* cell);
void     TESWorldSpace_RemovePersistentRef(void* owner, TESObjectREFR* ref);

TESObjectREFR* TESObjectREFR::CreateDuplicateForm(void* unused, void* apCopyMap)
{
    ExtraTeleport* teleport = dynamic_cast<ExtraTeleport*>(extraList->GetByType(0x2b));
    if (teleport)
        extraList->Remove(teleport);
    ExtraEnableStateParent* enableParent = dynamic_cast<ExtraEnableStateParent*>(extraList->GetByType(0x36));
    if (enableParent)
        extraList->Remove(enableParent);
    ExtraRandomTeleportMarker* randomTeleport = dynamic_cast<ExtraRandomTeleportMarker*>(extraList->GetByType(0x3a));
    if (randomTeleport)
        extraList->Remove(randomTeleport);
    ExtraLinkedRef* linkedRef = dynamic_cast<ExtraLinkedRef*>(extraList->GetByType(0x50));
    if (linkedRef)
        extraList->Remove(linkedRef);
    ExtraActivateRef* activateRef = dynamic_cast<ExtraActivateRef*>(extraList->GetByType(0x50));
    if (activateRef)
        extraList->Remove(activateRef);
    ExtraMultiBoundRef* multiBound = dynamic_cast<ExtraMultiBoundRef*>(extraList->GetByType(0x60));
    if (multiBound)
        extraList->Remove(multiBound);

    TESForm* object = objectReference;
    SetObjectReference(0);
    TESObjectREFR* copy = dynamic_cast<TESObjectREFR*>(TESForm_CreateDuplicateForm(this, 0, apCopyMap));

    if (teleport)
        extraList->Add(teleport);
    if (enableParent)
        extraList->Add(enableParent);
    if (randomTeleport)
        extraList->Add(randomTeleport);
    if (linkedRef)
        extraList->Add(linkedRef);
    if (activateRef)
        extraList->Add(activateRef);
    if (multiBound)
        extraList->Add(multiBound);

    SetObjectReference(object);
    copy->Unk136(0, true);
    TESForm* cell = copy->GetUnk190();
    TESForm_SetPersistentFlag(copy, 0);
    if (cell && TESObjectCELL_GetPersistentCell(cell)) {
        void* owner = 0;
        RefCell* c = (RefCell*)cell;
        if (!(c->flags & 1))
            owner = c->unkc8;
        TESWorldSpace_RemovePersistentRef(owner, copy);
        copy->SetDelete(true);
    }
    return copy;
}
}   // namespace ns_TESObjectREFR_CreateDuplicateForm

// @f4 0x1403ed9e0  shared/tesforms/world/TESObjectREFR.cpp:2150
namespace ns_TESObjectREFR_BelongsInGroup {

struct TESObjectREFR
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual bool unk1b8(FORM* request, uint32_t first, uint32_t second);
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460();
    virtual void unk468();
    virtual void unk470();
    virtual void unk478();
    virtual void unk480();
    virtual void unk488();
    virtual void unk490();
    virtual void unk498();
    virtual void unk4a0();
    virtual void unk4a8();
    virtual void unk4b0();
    virtual void unk4b8();
    virtual void unk4c0();
    virtual void unk4c8();
    virtual void unk4d0();
    virtual void unk4d8();
    virtual void unk4e0();
    virtual void unk4e8();
    virtual void unk4f0();
    virtual void unk4f8();
    virtual void unk500();
    virtual void unk508();
    virtual void unk510();
    virtual void unk518();
    virtual void unk520();
    virtual void unk528();
    virtual void unk530();
    virtual void unk538();
    virtual void unk540();
    virtual void unk548();
    virtual void unk550();
    virtual void unk558();
    virtual void unk560();
    virtual void unk568();
    virtual void unk570();
    virtual void unk578();
    virtual void unk580();
    virtual void unk588();
    virtual void unk590();
    virtual void unk598();
    virtual void unk5a0();
    virtual void unk5a8();
    virtual void unk5b0();
    virtual void unk5b8();
    virtual void unk5c0();
    virtual void unk5c8();
    virtual void unk5d0();
    virtual void unk5d8();
    virtual void unk5e0();
    virtual void unk5e8();
    virtual TESObjectREFR* unk5f0();

    uint8_t unk08Data[8];
    uint32_t iFormFlags;
};


extern uint32_t formEnumString_2_iFormString;

bool TESForm_FormIDMatchesWithoutIndex(TESObjectREFR* target, uint32_t value);

bool TESObjectREFR_BelongsInGroup(TESObjectREFR* object, FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
    bool result = false;
    if (apGroupFORM != 0 && apGroupFORM->form == formEnumString_2_iFormString)
    {
        TESObjectREFR* target = object->unk5f0();
        switch (apGroupFORM->iFormID)
        {
        case 6:
            if (!abAllowParentGroups)
            {
                result = false;
                break;
            }
        case 8:
        case 9:
            if (TESForm_FormIDMatchesWithoutIndex(target, apGroupFORM->flags))
            {
                if (!abCurrentOnly || apGroupFORM->iFormID == 6)
                    result = true;
                else if (((uint8_t)(object->iFormFlags >> 10) & 1) != 0)
                {
                    if (apGroupFORM->iFormID == 8)
                        result = true;
                }
                else if (apGroupFORM->iFormID == 9)
                {
                    result = true;
                }
            }
            break;
        default:
            if (abAllowParentGroups)
                result = target->unk1b8(apGroupFORM, abAllowParentGroups, abCurrentOnly);
            break;
        }
    }
    return result;
}
}   // namespace ns_TESObjectREFR_BelongsInGroup

// @f4 0x1403edab0  shared/tesforms/world/TESObjectREFR.cpp:2244
namespace ns_TESObjectREFR_CreateGroupData {
class TESFileArray;
struct TESObjectCELL {
    void* field00;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
};

struct TESObjectREFR {
    void** vtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
};

struct FORM_GROUP {
    void* field00;
    uint32_t GroupData_flags;
    uint32_t GroupData_iFormID;
};

struct FORM {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t iFormID;
    uint32_t iVersionControl;
};

extern uint32_t formEnumString_2_iFormString;
extern bool TESObjectCELL_GetPersistentCell(TESObjectCELL* t);
extern uint32_t TESObjectCELL_GetGroupSubBlockKey(TESObjectCELL* t);

void TESObjectREFR_CreateGroupData(TESObjectREFR* self, FORM* apOutGroupFORM, FORM_GROUP* apParentGroup)
{
    if (!apOutGroupFORM)
        return;
    apOutGroupFORM->form = 0;
    if (!apParentGroup)
        return;
    TESObjectCELL* t = ((TESObjectCELL*(*)(TESObjectREFR*))self->vtable[0x5f0 / 8])(self);
    uint32_t value = t->iFormID;
    bool found = false;
    switch (apParentGroup->GroupData_iFormID) {
    case 1:
        if (TESObjectCELL_GetPersistentCell(t))
            found = true;
    case 3:
    case 5:
        if (apParentGroup->GroupData_flags == TESObjectCELL_GetGroupSubBlockKey(t) || found) {
            uint32_t code = formEnumString_2_iFormString;
            apOutGroupFORM->iFormID = 6;
            apOutGroupFORM->iVersionControl = 0;
            apOutGroupFORM->form = code;
            apOutGroupFORM->flags = value;
            apOutGroupFORM->length = 0;
        }
        break;
    case 6:
        if (apParentGroup->GroupData_flags == value) {
            apOutGroupFORM->form = formEnumString_2_iFormString;
            uint32_t bit = (uint8_t)~(uint8_t)(self->iFormFlags >> 10);
            apOutGroupFORM->iVersionControl = 0;
            apOutGroupFORM->iFormID = (bit & 1) | 8;
            apOutGroupFORM->flags = value;
            apOutGroupFORM->length = 0;
        }
        break;    }
}
}   // namespace ns_TESObjectREFR_CreateGroupData

// @f4 0x1403edba0  shared/tesforms/world/TESObjectREFR.cpp:14036
namespace ns_TESObjectREFR_AddLockChange {
// TESObjectREFR_AddLockChange: 365 bytes.
// Real name (PC_PDB_2019): TESObjectREFR::AddLockChange
// Declaration: void TESObjectREFR::AddLockChange()
// Decorated: ?AddLockChange@TESObjectREFR@@QEAAXXZ
// Locals: spdoor
// Original source file: Shared/TESForms/World/TESObjectREFR.cpp
// Tag it: // src: PC_PDB_2019 0x1403edba0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1403edba0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


// src: PC_PDB_2019 0x1403edba0 (name, declaration, local spdoor, TESObjectREFR layout)

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&iRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int QRefCount() const { return const_cast<const long&>(iRefCount) & 0x3ff; }

    volatile long iRefCount;  // 08
};

template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() throw() {}
    BSPointerHandle(const BSPointerHandle& arHandle) throw() : handle(arHandle.handle) {}

    Handle handle;
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T>
class NiPointer
{
public:
    NiPointer() throw() : pObject(0) {}
    ~NiPointer() throw()
    {
        if (pObject)
            pObject->handleRef.DecRefCount();
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject) throw();
    static BSPointerHandle<T> CreateHandle(T* apObject) throw();
};

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;  // the invalid (null) reference handle


class DoorTeleportData
{
public:
    char _pad0[8];
    ObjectRefHandle linkedDoor;  // 08
};

class TESObjectREFR
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void AddChange(uint32_t auiChangeFlags) throw();  // 13

    REFR_LOCK* GetMyLock() const throw();
    DoorTeleportData* GetTeleport() const throw();
    void AddLockChange() throw();

    ObjectRefHandle GetHandle()
    {
        if (handleRef.QRefCount() == 0)
            return BSUntypedPointerHandle_21_5_hNull;
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }

    char _pad8[0x18];
    BSHandleRefObject handleRef;  // 20
};

namespace TESObjectREFR_Events
{
    void SendLockChanged(const NiPointer<TESObjectREFR>& arspRef) throw();
}

void TESObjectREFR::AddLockChange() throw()
{
    if (GetMyLock())
    {
        AddChange(0x1000);
        ObjectRefHandle hRef = GetHandle();
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
        TESObjectREFR_Events::SendLockChanged(spRef);
    }
    else
    {
        DoorTeleportData* pTeleport = GetTeleport();
        if (pTeleport)
        {
            ObjectRefHandle hDoor = pTeleport->linkedDoor;
            NiPointer<TESObjectREFR> spdoor;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hDoor, spdoor);
            if (spdoor && spdoor->GetMyLock())
            {
                spdoor->AddChange(0x1000);
                ObjectRefHandle hRef = spdoor->GetHandle();
                NiPointer<TESObjectREFR> spRef;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
                TESObjectREFR_Events::SendLockChanged(spRef);
            }
        }
    }
}
}   // namespace ns_TESObjectREFR_AddLockChange

// @f4 0x1403edd20  shared/tesforms/world/TESObjectREFR.cpp:14067
namespace ns_TESObjectREFR_SetLastFinishedSequence {
struct Settings {
    uint8_t unk000[0x360];
    uint32_t flags;
};

class ExtraDataList;
struct TESObjectREFR {
    uint8_t unk000[0x100];
    ExtraDataList* spExtraList;
    void* SetLastFinishedSequence(void* arg);
};

extern Settings* pSaveLoadGame;

void* ExtraDataList_GetLastFinishedSequence(void* child);
void* ExtraDataList_SetLastFinishedSequence(void* child, void* arg);

void* TESObjectREFR::SetLastFinishedSequence(void* apSequenceName)
{
    uint32_t flags = pSaveLoadGame->flags;
    uint8_t bit = (uint8_t)(flags >> 1) & 1;
    if (bit) {
        void* result = ExtraDataList_GetLastFinishedSequence(spExtraList);
        if (result != 0)
            return result;
    }
    return ExtraDataList_SetLastFinishedSequence(spExtraList, apSequenceName);
}
}   // namespace ns_TESObjectREFR_SetLastFinishedSequence

// @f4 0x1403edee0  shared/tesforms/world/TESObjectREFR.cpp:2065
void TESObjectREFR_SetNoCollision(uint64_t self, uint64_t abNoCollide)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0xf0);
    if (!(value1 == 0)) {
        if (!(static_cast<uint8_t>(abNoCollide) == 0)) {
            *reinterpret_cast<uint16_t*>(value1 + 0x20) = (*reinterpret_cast<const uint16_t*>(value1 + 0x20) | static_cast<uint16_t>(0x800));
            return;
        }
        *reinterpret_cast<uint16_t*>(value1 + 0x20) = (*reinterpret_cast<const uint16_t*>(value1 + 0x20) & static_cast<uint16_t>(0xf7ff));
        return;
    }
    return;
}

// @f4 0x1403edf10  shared/tesforms/world/TESObjectREFR.cpp:2072
namespace ns_TESObjectREFR_GetNoCollision {
struct LOADED_REF_DATA
{
    uint8_t  unk00[0x20];
    uint16_t unkLow : 11; // 0x20
    uint16_t bit11 : 1;
    uint16_t unkHigh : 4;
    bool IsBit11() const { return bit11 ? true : false; }
};

// Reasoned: bit 11 of the data at 0xf0 (false without data).
struct TESObjectREFR
{
    bool TESObjectREFR_GetNoCollision() const;

    uint8_t             unk00[0xf0];
    LOADED_REF_DATA* data; // 0xf0
};

bool TESObjectREFR::TESObjectREFR_GetNoCollision() const
{
    if (data)
        return data->IsBit11();
    return false;
}
}   // namespace ns_TESObjectREFR_GetNoCollision

// @f4 0x1403ee040  shared/tesforms/world/TESObjectREFR.cpp:15857
namespace ns_TESObjectREFR_IsTalking {
class ExtraDataList;
class BSExtraData;
BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* list);
struct Info { uint8_t unk00[0x51]; bool flag; };
struct TESObjectREFR { uint8_t unk00[0x100]; ExtraDataList* extraList; };
bool TESObjectREFR_IsTalking(const TESObjectREFR* self)
{
    Info* info = (Info*)GetSayToTopicInfoExtraData(self->extraList);
    bool r = false;
    if (info) r = !info->flag;
    return r;
}
}   // namespace ns_TESObjectREFR_IsTalking

// @f4 0x1403ee070  shared/tesforms/world/TESObjectREFR.cpp:12028
namespace ns_TESObjectREFR_ForceEditorLocation {
class ExtraDataList;
struct TESObjectREFR {
    uint8_t unknown000[0x100];
    ExtraDataList* spExtraList;
};

void ExtraDataList_SetEditorLocation(void* object);

void TESObjectREFR_ForceEditorLocation(TESObjectREFR* object)
{
    ExtraDataList_SetEditorLocation(object->spExtraList);
}
}   // namespace ns_TESObjectREFR_ForceEditorLocation

// @f4 0x1403ee090  shared/tesforms/world/TESObjectREFR.cpp:2393
namespace ns_TESObjectREFR_MoveToEditorLocation {
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;

class TESForm {
public:
  virtual void FormMethod0();
  virtual void FormMethod1();
  virtual void FormMethod2();
  virtual void FormMethod3();
  virtual void FormMethod4();
  virtual void FormMethod5();
  virtual void FormMethod6();
  virtual void FormMethod7();
  virtual void FormMethod8();
  virtual void FormMethod9();
  virtual void FormMethod10();
  virtual void FormMethod11();
  virtual void FormMethod12();
  virtual void FormMethod13();
  virtual void FormMethod14();
  virtual void FormMethod15();
  virtual void FormMethod16();
  virtual void FormMethod17();
  virtual void FormMethod18();
  virtual void FormMethod19();
  virtual void FormMethod20();
  virtual void FormMethod21();
  virtual void FormMethod22();
  virtual void FormMethod23();
  virtual void FormMethod24();
  virtual void FormMethod25();
  virtual void FormMethod26();
  virtual void FormMethod27();
  virtual void FormMethod28();
  virtual void FormMethod29();
  virtual void FormMethod30();
  virtual void FormMethod31();
  virtual void FormMethod32();
  virtual void FormMethod33();
  virtual void FormMethod34();
  virtual void FormMethod35();
  virtual void FormMethod36();
  virtual void FormMethod37();
  virtual void FormMethod38();
  virtual void FormMethod39();
  virtual void FormMethod40();
  virtual void FormMethod41();
  virtual void FormMethod42();
  virtual void FormMethod43();
  virtual void FormMethod44();
  virtual void FormMethod45();
  virtual void FormMethod46();
  virtual void FormMethod47();
  virtual void FormMethod48();
  virtual void FormMethod49();
  virtual void FormMethod50();
  virtual void FormMethod51();
  virtual void FormMethod52();
  virtual void FormMethod53();
  virtual void FormMethod54();
  virtual void FormMethod55();
  virtual void FormMethod56();
  virtual void FormMethod57();
  virtual void FormMethod58();
  virtual void FormMethod59();
  virtual void FormMethod60();
  virtual void FormMethod61();
  virtual void FormMethod62();
  virtual void FormMethod63();
  virtual void FormMethod64();
  virtual void FormMethod65();
  virtual void FormMethod66();
  virtual void FormMethod67();
  virtual void FormMethod68();
  virtual void FormMethod69();
  virtual void FormMethod70();
  virtual void FormMethod71();
  virtual void FormMethod72();
  virtual void FormMethod73();
  char data[0x10 - 0x8];
  unsigned uiFormFlags;
  unsigned uiFormID;
  unsigned short usInGameFormFlags;
  unsigned char cFormType;
  bool GetFormFlag(unsigned bit) const { return (uiFormFlags >> bit) & 1; }
};

class TESWorldSpace : public TESForm {
public:
  TESObjectCELL *GetCellFromWorldCoord(const NiPoint3 &aCoord) const;
  void RemoveFromSky(TESObjectREFR *apRef);
};

class TESObjectCELL : public TESForm {
public:
  char data2[0x40 - 0x20];
  unsigned char cCellFlags;
  bool IsInterior() const { return (cCellFlags & 1) != 0; }
};

class Actor;
class TESObjectREFR : public TESForm {
public:
  virtual void RefMethod74();
  virtual void RefMethod75();
  virtual void RefMethod76();
  virtual bool GetEditorLocation(NiPoint3 &arLocation, NiPoint3 &arAngle, TESForm *&arpLocationForm, TESForm *apIgnore);
  virtual void RefMethod78();
  virtual void RefMethod79();
  virtual void Update3DPosition(bool abWarp);
  char referenceData[0xb8 - 0x20];
  TESObjectCELL *pParentCell;
  TESWorldSpace *GetWorldspace();
  void SetLocationOnReference(const NiPoint3 &arPoint);
  void SetAngleOnReference(const NiPoint3 &arPoint);
  static void MoveRefToNewSpace(TESObjectREFR *apRef, TESObjectCELL *apInterior,
                                TESWorldSpace *apWorld);
  bool MoveToEditorLocation(TESForm *apLocationForm, bool abAllowUnloadedMove);
};

class Actor : public TESObjectREFR {};
inline Actor *AsActor(TESForm *apForm) {
  return apForm->cFormType == 0x41 ? static_cast<Actor *>(apForm) : 0;
}

class TES {
public:
  bool IsCellLoaded(TESObjectCELL *apCell, bool abIgnorebuffered);
};
extern TES *tes_2;

extern bool GetLocationCellOrWorld(TESForm *apLocation, TESObjectCELL *&arpCell,
                                   TESWorldSpace *&arpWorld);

// src: PC_PDB_2019 0x1403ee090
bool TESObjectREFR::MoveToEditorLocation(TESForm *apLocationForm,
                                         bool abAllowUnloadedMove) {
  NiPoint3 editorLoc;
  NiPoint3 editorAngle;
  TESForm *peditorLocationForm = 0;
  if (GetEditorLocation(editorLoc, editorAngle, peditorLocationForm,
                        apLocationForm)) {
    TESObjectCELL *pcell = 0;
    TESWorldSpace *pworld = 0;
    GetLocationCellOrWorld(peditorLocationForm, pcell, pworld);
    if (pworld)
      pcell = pworld->GetCellFromWorldCoord(editorLoc);
    if (abAllowUnloadedMove || GetFormFlag(10) ||
        (pcell && tes_2->IsCellLoaded(pcell, false))) {
      SetLocationOnReference(editorLoc);
      SetAngleOnReference(editorAngle);
      if (pParentCell ? pParentCell->GetFormFlag(13) : false) {
        Actor *pActor = AsActor(this);
        if (pActor) {
          TESWorldSpace *pCurrentWorld = GetWorldspace();
          if (pCurrentWorld)
            pCurrentWorld->RemoveFromSky(this);
        }
      }
      if (pcell && pcell->IsInterior())
        MoveRefToNewSpace(this, pcell, 0);
      else
        MoveRefToNewSpace(this, 0, pworld);
      Update3DPosition(true);
      return true;
    }
  }
  return false;
}
}   // namespace ns_TESObjectREFR_MoveToEditorLocation

// @f4 0x1403ee210  shared/tesforms/world/TESObjectREFR.cpp:2435
namespace ns_TESObjectREFR_Update3DPosition {
class NiAVObject;
class __declspec(align(16)) NiPoint4 {
public:
  NiPoint4 &operator=(const NiPoint4 &src) {
    Set(src.x, src.y, src.z, src.w);
    return *this;
  }
  void Set(float fX, float fY, float fZ, float fW) {
    x = fX;
    y = fY;
    z = fZ;
    w = fW;
  }
  float x, y, z, w;
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};
class NiAVObject {
public:
  char objectData[0x30];
  NiTransform m_kLocal;
};
class NiCamera;
struct NiUpdateData {
  float fTime;
  NiCamera* pCamera;
  unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
  NiUpdateData(float t, unsigned f)
      : fTime(t), pCamera(0), uiFlags(f), uiRenderObjects(0),
        uiFadeNodeDepth(0) {}
};
extern void ProcessForwardableRequest(void *, void *);
class BSSoundHandle {
public:
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
  BSSoundHandle() : iSoundID(~0u), bAssumeSuccess(false), eState(0) {}
};
class TESWaterSystem;
class TESObjectREFR;
extern bool bhkWorld_UpdatePosition(NiAVObject *apObject, bool abRecurse, bool abForce);
extern void TESWaterSystem_MoveWater(TESWaterSystem *self, NiAVObject *apScene);
extern bool ExtraDataList_GetSound(const ExtraDataList *self, BSSoundHandle &arResult);
extern bool BSSoundHandle_IsValid(const BSSoundHandle *self);
extern bool BSSoundHandle_SetPosition(BSSoundHandle *self, const NiPoint3 &arPos);
extern TESWaterSystem *BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern bool TESForm_IsCreated(const TESObjectREFR *self);
struct GameSettingsFlags {
  char other[0x360];
  unsigned uiFlags;
  bool StoreAttachPos() const { return (uiFlags >> 1) & 1; }
};
extern GameSettingsFlags *pSaveLoadGame;
struct LOADED_REF_DATA {
  void *handleList;
  NiAVObject *data3D;
};
struct OBJ_REFR {
  NiPoint3 angle;
  float pad;
  NiPoint3 location;
};
extern __declspec(thread) TESObjectREFR *TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) NiAVObject *TESObjectREFR_pBackgroundLoading3D;
class BGSInventoryList;
class TESObjectREFR {
public:
  virtual void v0();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void v5();
  virtual void v6();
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
  virtual bool IsInWater();
  char formData[0xb8];
  OBJ_REFR data;
  char pad2[0x14];
  LOADED_REF_DATA *pLoadedData;
  BGSInventoryList* pInventoryList;
  ExtraDataList *spExtraList;
  NiAVObject *Get3D() const {
    if (this == TESObjectREFR_pBackgroundLoadingRef)
      return TESObjectREFR_pBackgroundLoading3D;
    return pLoadedData ? pLoadedData->data3D : 0;
  }
  void DetachFromParentRef3D();
  void AttachToParentRef3D();
  void StoreRefAttachNodeInitialPosition();
  NiMatrix3 &GetOrientation(NiMatrix3 &arRot) const;
  virtual void Update3DPosition(bool abWarp);
};
// src: PC_PDB_2019 0x1403ee210
void TESObjectREFR::Update3DPosition(bool abWarp) {
  NiAVObject *obj = Get3D();
  if (obj) {
    DetachFromParentRef3D();
    obj->m_kLocal.m_Translate = data.location;
    NiMatrix3 rot;
    obj->m_kLocal.m_Rotate = GetOrientation(rot);
    if (abWarp)
      bhkWorld_UpdatePosition(obj, true, false);
    NiUpdateData UpdateData(0.0f, abWarp ? 0 : 0x100);
    ProcessForwardableRequest(obj, &UpdateData);
    if (IsInWater())
      TESWaterSystem_MoveWater(BSTSingletonSDMBase_pinstanceS_TESWaterSystem, obj);
    BSSoundHandle handle;
    if (ExtraDataList_GetSound(spExtraList, handle) && BSSoundHandle_IsValid(&handle))
      BSSoundHandle_SetPosition(&handle, data.location);
    if (TESForm_IsCreated(this) && pSaveLoadGame->StoreAttachPos())
      StoreRefAttachNodeInitialPosition();
    AttachToParentRef3D();
  }
}
}   // namespace ns_TESObjectREFR_Update3DPosition

// @f4 0x1403ee420  shared/tesforms/world/TESObjectREFR.cpp:14078
namespace ns_TESObjectREFR_GetVoiceType {
extern "C" void* ExtraDataList_GetForcedVoiceType(void* self);
extern "C" void* ExtraDataList_GetOverrideVoiceType(void* self);

class TESBoundObject;
class ExtraDataList;
struct TESObjectREFR {
    uint8_t unk00[0xe0];
    TESBoundObject* data_pObjectReference;
    uint8_t unkE8[0x18];
    ExtraDataList* spExtraList;
};

extern "C" void TESObjectREFR_GetVoiceType(const TESObjectREFR* self)
{
    if (ExtraDataList_GetForcedVoiceType(self->spExtraList) != nullptr) {
        return;
    }
    if (ExtraDataList_GetOverrideVoiceType(self->spExtraList) != nullptr) {
        return;
    }
    void* obj = self->data_pObjectReference;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*);
    Func func = reinterpret_cast<Func>(vtable[0x2e0 / 8]);
    func(obj);
}
}   // namespace ns_TESObjectREFR_GetVoiceType

// @f4 0x1403ee9f0  shared/tesforms/world/TESObjectREFR.cpp:14288
namespace ns_TESObjectREFR_GetTopicInfoForPlayerGreeting {
class TESTopicInfo;
class BGSDialogueBranch;
class BGSKeyword;
class DialogueItem;
class TESObjectREFR;

enum DIALOGUE_TYPE
{
    DIALOGUE_TYPE_MISC = 7,
};

enum DIALOGUE_SUBTYPE
{
    DIALOGUE_SUBTYPE_PLAYER_GREETING = 0x58,   // names assumed
    DIALOGUE_SUBTYPE_GREETING = 0x76,
};


// src: PC_PDB_2019 (TESQuest: its priority at 0xf6)
class TESQuest
{
public:
    char cQuestData[0xf6];
    unsigned char ucPriority;   // 0xf6
};

// src: PC_PDB_2019 (TESTopic: the owning quest at 0x40)
class TESTopic
{
public:
    TESTopicInfo* GetMatchingInfo(bool& arbFound, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, bool abForce, TESTopic* apParentTopic, BSSimpleList<DialogueItem*>* apItems, TESTopicInfo* apPrevious) const throw();

    char cTopicData[0x40];
    TESQuest* pOwnerQuest;   // 0x40
};

// src: PC_PDB_2019 (TESTopicInfo: its topic at 0x20)
class TESTopicInfo
{
public:
    char cInfoData[0x20];
    TESTopic* pParentTopic;   // 0x20
};

// src: PC_PDB_2019 (BGSStoryTeller)
class BGSStoryTeller
{
public:
    TESTopicInfo* GetRunningQuestTopicInfo(DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, TESTopic* apTopic, BGSDialogueBranch* apBranch, BGSKeyword* apKeyword) throw();
};

extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;   // the story teller

// The greeting override the reference holds (type and name assumed): its topic at 0x30.
struct GreetingOverride
{
    char cData[0x30];
    TESTopic* pTopic;   // 0x30
};

// src: PC_PDB_2019 (TESObjectREFR: the greeting override in vtable slot 95)
class TESObjectREFR
{
public:
    virtual void unresolved_vfunc_000();
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual GreetingOverride* GetGreetingOverride();   // slot 95 (+0x2f8)

    TESTopicInfo* GetTopicInfoForPlayerGreeting();
};

class PlayerCharacter;
extern PlayerCharacter* pPlayer_2;   // the player

// The topic info the reference greets the player with: from its greeting override's topic, else from the running
// quests (its greeting, or the player's greeting of it when that quest has priority), else the player-greeting subtype.
// src: PC_PDB_2019 0x1403ee9f0
TESTopicInfo* TESObjectREFR::GetTopicInfoForPlayerGreeting()
{
    TESTopicInfo* pInfo = 0;
    GreetingOverride* pOverride = GetGreetingOverride();
    if (!pOverride)
    {
        TESTopicInfo* pGreeting = BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->GetRunningQuestTopicInfo(DIALOGUE_TYPE_MISC, DIALOGUE_SUBTYPE_GREETING, this, reinterpret_cast<TESObjectREFR*>(pPlayer_2), 0, 0, 0);
        TESTopicInfo* pPlayerGreeting = BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->GetRunningQuestTopicInfo(DIALOGUE_TYPE_MISC, DIALOGUE_SUBTYPE_GREETING, reinterpret_cast<TESObjectREFR*>(pPlayer_2), this, 0, 0, 0);
        if (pGreeting && (!pPlayerGreeting || pPlayerGreeting->pParentTopic->pOwnerQuest->ucPriority <= pGreeting->pParentTopic->pOwnerQuest->ucPriority))
            pInfo = pGreeting;
        else
            pInfo = BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->GetRunningQuestTopicInfo(DIALOGUE_TYPE_MISC, DIALOGUE_SUBTYPE_PLAYER_GREETING, this, reinterpret_cast<TESObjectREFR*>(pPlayer_2), 0, 0, 0);
    }
    else
    {
        TESTopic* pTopic = pOverride->pTopic;
        bool bDispositionFailure = false;
        if (pTopic)
            pInfo = pTopic->GetMatchingInfo(bDispositionFailure, this, reinterpret_cast<TESObjectREFR*>(pPlayer_2), false, 0, 0, 0);
    }
    return pInfo;
}
}   // namespace ns_TESObjectREFR_GetTopicInfoForPlayerGreeting

// @f4 0x1403eeb50  shared/tesforms/world/TESObjectREFR.cpp:14350
namespace ns_TESObjectREFR_SayToCallBack {
extern "C" void* TESForm_GetFormByNumericID(void* self);
extern "C" void* ExtraDataList_GetSayToExtra(void* list);
extern "C" float fSubtitleSpeechDelay_uValue_str;

struct Cls {
    uint8_t unk00[0x48];
    float f48;
    uint8_t unk4c[0x05];
    uint8_t b51;
};

extern "C" void TESObjectREFR_SayToCallBack(void* apRef, bool abSucceeded)
{
    void* a = TESForm_GetFormByNumericID(apRef);
    if (a == nullptr) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(a);
    typedef void* (*Fn)(void*);
    void* b = reinterpret_cast<Fn>(vtbl[0x198 / 8])(a);
    if (b == nullptr) {
        return;
    }
    void* c = ExtraDataList_GetSayToExtra(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x100));
    if (c == nullptr) {
        return;
    }
    Cls* p = static_cast<Cls*>(c);
    if (abSucceeded != 0) {
        p->b51 = 1;
    } else {
        p->f48 = fSubtitleSpeechDelay_uValue_str;
    }
}
}   // namespace ns_TESObjectREFR_SayToCallBack

// @f4 0x1403eef00  shared/tesforms/world/TESObjectREFR.cpp:16090
// Does nothing (an empty override or callback).
void TESObjectREFR_AdvanceDialogueMenu()
{
}

// @f4 0x1403eef10  shared/tesforms/world/TESObjectREFR.cpp:15458
namespace ns_TESObjectREFR_SayForceGoodbyeGreetingToPlayer {
class TESObjectREFR;
struct DialogueItem;
struct ActorState;
struct LocalArg;

extern TESObjectREFR* pPlayer_2;
extern int hPlayer_2;
extern SubtitleManager* BSTSingletonSDMBase_pinstanceS_SubtitleManager;

void TESForm_SetHasSpokenFlag(TESObjectREFR* reference, bool flag);
void DialogueItem_ctor(DialogueItem* item);
void DialogueItem_dtor(DialogueItem* item);
bool DialogueItem_FirstResponse(DialogueItem* item);
void DialogueItem_RunResult(DialogueItem* item, int result, bool flag);
bool TESTopic_InitDialogueItem(TESTopic* topic, DialogueItem& item,
                   TESObjectREFR* speaker, TESObjectREFR* listener,
                   TESTopicInfo* info, TESTopic* topicPtr, void* list);
bool AIProcess_GetGreetingFlag(AIProcess* process);
void Actor_EndInterruptPackage(TESObjectREFR* actor, bool flag);
void AIProcess_CreateFollownoEscort(AIProcess* process, TESObjectREFR* actor, bool first, bool second);
bool AIProcess_ProcessGreet_TESTopic(AIProcess* process, TESObjectREFR* actor,
                   TESTopic* topic, TESTopicInfo* info,
                   bool a, bool b, bool c, bool d);
const BSFixedStringCS& AIProcess_GetSubtitleItem(AIProcess* process);
void SubtitleManager_ShowSubtitle(SubtitleManager* manager, TESObjectREFR* actor,
                   const BSFixedStringCS& subtitle, TESTopicInfo* info, bool flag);
void TESObjectREFR_SetSayToTopic(TESObjectREFR* reference, TESTopic* topic);
DialogueItem* TESTopic_CreateDialogueItem(TESTopic* topic, TESObjectREFR* reference,
                                      TESObjectREFR* speaker, TESTopicInfo* info,
                                      TESTopic* topicPtr, void* list);
void TESObjectREFR_SetSayToTopicInfo(TESObjectREFR* reference, DialogueItem* dialogue,
                   TESObjectREFR* speaker, TESTopicInfo* info);
void TESObjectREFR_VoiceSoundFunction(TESObjectREFR* reference, LocalArg* arg,
                   TESTopic* topic, TESObjectREFR* player, void* a, void* b);

struct ActorState {
    virtual void unk000() {}
    virtual void unk008() {}
    virtual void unk010() {}
    virtual void unk018() {}
    virtual void unk020() {}
    virtual void unk028() {}
    virtual void unk030() {}
    virtual void unk038() {}
    virtual void unk040() {}
    virtual void unk048() {}
    virtual void unk050() {}
    virtual void unk058() {}
    virtual void unk060() {}
    virtual void unk068() {}
    virtual void unk070() {}
    virtual void unk078() {}
    virtual void unk080() {}
    virtual void unk088() {}
    virtual void unk090() {}
    virtual void unk098() {}
    virtual void unk0a0() {}
    virtual void unk0a8() {}
    virtual void unk0b0() {}
    virtual void unk0b8() {}
    virtual void unk0c0() {}
    virtual void unk0c8() {}
    virtual void unk0d0() {}
    virtual void unk0d8() {}
    virtual void unk0e0() {}
    virtual void unk0e8() {}
    virtual void unk0f0() {}
    virtual void unk0f8() {}
    virtual void unk100() {}
    virtual void unk108() {}
    virtual void unk110() {}
    virtual void unk118() {}
    virtual uint32_t unk120() { return 0; }
};

class TESObjectREFR {
public:
    virtual void unk000() {}
    virtual void GetFormComponentType() {}
    virtual void InitializeDataComponent() {}
    virtual void ClearDataComponent() {}
    virtual void InitComponent() {}
    virtual void unk028() {}
    virtual void unk030() {}
    virtual void InitializeData() {}
    virtual void ClearData() {}
    virtual void Load() {}
    virtual void LoadPartial() {}
    virtual void LoadEdit() {}
    virtual void CreateDuplicateForm() {}
    virtual void AddChange() {}
    virtual void RemoveChange() {}
    virtual void FindInFileFast() {}
    virtual void CheckSaveGame() {}
    virtual void SaveGame() {}
    virtual void LoadGame() {}
    virtual void InitLoadGame() {}
    virtual void FinishLoadGame() {}
    virtual void Revert() {}
    virtual void InitItemImpl() {}
    virtual void GetRevertFile() {}
    virtual void GetDescriptionOwnerFile() {}
    virtual void GetSavedFormType() {}
    virtual void GetFormDetailedString() {}
    virtual void GetKnown() {}
    virtual void GetRandomAnim() {}
    virtual void GetPlayable() {}
    virtual void IsHeadingMarker() {}
    virtual void IsHeadtrackMarker() {}
    virtual void GetDangerous() {}
    virtual void QHasCurrents() {}
    virtual void GetObstacle() {}
    virtual void QIsLODLandObject() {}
    virtual void GetOnLocalMap() {}
    virtual void GetMustUpdate() {}
    virtual void SetOnLocalMap() {}
    virtual void GetIgnoredBySandbox() {}
    virtual void SetDelete() {}
    virtual void SetAltered() {}
    virtual void SaveObjectBound() {}
    virtual void LoadObjectBound() {}
    virtual void SavePreviewTransform() {}
    virtual void LoadPreviewTransform() {}
    virtual void IsBoundObject() {}
    virtual void IsObject() {}
    virtual void IsMagicItem() {}
    virtual void IsWater() {}
    virtual void unk190() {}
    virtual void unk198() {}
    virtual void GetRefCount() {}
    virtual void GetTextForParsedSubTag() {}
    virtual void Copy() {}
    virtual void BelongsInGroup() {}
    virtual void CreateGroupData() {}
    virtual void GetFormEditorIDLength() {}
    virtual void GetFormEditorID() {}
    virtual void SetFormEditorID() {}
    virtual void IsParentForm() {}
    virtual void IsParentFormTree() {}
    virtual void IsFormTypeChild() {}
    virtual void LoopingActivate() {}
    virtual void Activate() {}
    virtual void SetFormID() {}
    virtual void GetObjectTypeName() {}
    virtual void QAvailableInGame() {}
    virtual void GetObjectTemplate() {}
    virtual void GetPreviewTransform() {}
    virtual void GetSoundTagComponent() {}
    virtual void GetFilledSlots() {}
    virtual void GetFilledSlotsImpl() {}
    virtual void GetDesirability() {}
    virtual void Predestroy() {}
    virtual void PreModelLoaderQueueing() {}
    virtual void unk260() {}
    virtual void unk268() {}
    virtual void IsTalking() {}
    virtual void ForceEditorLocation() {}
    virtual void Update3DPosition() {}
    virtual void UpdateSoundCallBack() {}
    virtual void SetDialoguewithPlayer() {}
    virtual void AddDynamicIdleCRC() {}
    virtual void GetPreviousDynamicIdleCRCS() {}
    virtual void GetFullLODRef() {}
    virtual void SetFullLODRef() {}
    virtual void GetSequencer() {}
    virtual void QCanUpdateSync() {}
    virtual void GetAllowPromoteToPersistent() {}
    virtual void DoesFloat() {}
    virtual void CheckForCurrentAliasPackage() {}
    virtual void GetCurrentScene() {}
    virtual void SetCurrentScene() {}
    virtual void UpdateInDialogue() {}
    virtual void GetExclusiveBranch() {}
    virtual void SetExclusiveBranch() {}
    virtual void StopCurrentDialogue() {}
    virtual void FadeCurrentDialogue() {}
    virtual void PauseCurrentDialogue() {}
    virtual void ResumeCurrentDialogue() {}
    virtual void SetActorCause() {}
    virtual void GetActorCause() {}
    virtual void GetActorWidthOrRefDiameter() {}
    virtual void GetActorHeightOrRefBound() {}
    virtual void GetStartingAngle() {}
    virtual void GetStartingLocation() {}
    virtual void SetStartingPosition() {}
    virtual void UpdateRefLight() {}
    virtual void RemoveItem() {}
    virtual void AddWornOutfitImpl() {}
    virtual void AddWornItem() {}
    virtual void unk380() {}
    virtual void unk388() {}
    virtual void SetEquipStateLocked() {}
    virtual void SendContainerChangedEvent() {}
    virtual void UnequipArmorFromSlot() {}
    virtual void RemoveAllObjectsWorn() {}
    virtual void PostRemoveWornObject() {}
    virtual void Set3DUpdateFlag() {}
    virtual void ClearAll3DUpdateFlags() {}
    virtual void AdjustItemWeight() {}
    virtual void AddObjecttoContainer() {}
    virtual void GetLookingAtLocation() {}
    virtual void GetMagicCaster() {}
    virtual void GetMagicTarget() {}
    virtual void IsChild() {}
    virtual void GetTemplateActorBase() {}
    virtual void SetTemplateActorBase() {}
    virtual void GetFaceNodeSkinned() {}
    virtual void GetFaceNode() {}
    virtual void ClampToGround() {}
    virtual void DetachHavok() {}
    virtual void InitHavok() {}
    virtual void Load3D() {}
    virtual void Release3DRelatedData() {}
    virtual void Set3D() {}
    virtual void ShouldBackgroundClone() {}
    virtual void IsReadyForAttach() {}
    virtual void unk458() {}
    virtual uint64_t unk460() { return 0; }
    virtual void GetFullyLoaded3D() {}
    virtual void Is3rdPersonVisible() {}
    virtual void PopulateGraphProjectsToLoad() {}
    virtual void GetTESModel() {}
    virtual void GetVisualsRace() {}
    virtual void GetPhysicsTransform() {}
    virtual void GetBoundMin() {}
    virtual void GetBoundMax() {}
    virtual void GetBehaviorRootNameOverrides() {}
    virtual void GetBehaviorRootNameReplacement() {}
    virtual void GetBehaviorRootData() {}
    virtual void OnHeadInitialized() {}
    virtual void InitNonNPCAnimation() {}
    virtual void CheckAndFixSkinAndBoneOrder() {}
    virtual void ModifyAnimationUpdateData() {}
    virtual void ShouldSaveAnimationOnUnloading() {}
    virtual void ShouldSaveAnimationOnSaving() {}
    virtual void ShouldPerformRevert() {}
    virtual void UpdateAnimation() {}
    virtual void CollectPickNodes() {}
    virtual void unk508() {}
    virtual void unk510() {}
    virtual void GetCurrentBiped() {}
    virtual void SetBiped() {}
    virtual void AttachWeapon() {}
    virtual void RemoveWeapon() {}
    virtual void CreateInventoryList() {}
    virtual void DestroyInventoryList() {}
    virtual void SetRunsInLow() {}
    virtual void SetObjectReference() {}
    virtual void MoveHavok() {}
    virtual void GetLinearVelocity() {}
    virtual void ApplyMovementDelta() {}
    virtual void SetActionComplete() {}
    virtual void SetMovementComplete() {}
    virtual void Disable() {}
    virtual void ResetInventory() {}
    virtual void GetCurrent3D() {}
    virtual void unk598() {}
    virtual void unk5a0() {}
    virtual void unk5a8() {}
    virtual void unk5b0() {}
    virtual void OnAddCellPerformQueueReference() {}
    virtual void DoMoveToHigh() {}
    virtual void TryMoveToMiddleLow() {}
    virtual void TryChangeSkyCellActorsProcessLevel() {}
    virtual void SetDisplayGeometry() {}
    virtual void TryUpdateActorLastSeenTime() {}
    virtual void SaveGameTest() {}
    virtual void GetSaveParentCell() {}
    virtual void SetParentCell() {}
    virtual bool IsDead(int arg) { return false; }

    uint8_t unk08[0x12];
    uint8_t formType;
    uint8_t unk1b[0x10d];
    ActorState subobject;
    uint8_t pad130[0x1a0];
    uint32_t flags;
    uint8_t unk2d4[0x2c];
    AIProcess* aiProcess;
    uint8_t pad308[0x74];
    int unk37c;
    // src: PC_PDB_2019 0x1403eef10
    void SayForceGoodbyeGreetingToPlayer(TESTopic*, bool, bool);
};

struct DialogueItem {
    uint8_t unk00[0x18];
    TESTopicInfo* pInfo;
    uint8_t pad[0x18];
};

struct LocalArg {
    int32_t unk00;
    uint16_t unk04;
};

void TESObjectREFR::SayForceGoodbyeGreetingToPlayer(TESTopic* topic, bool apGreetTopic, bool abForceSubtitle) // src: PC_PDB_2019 0x1403eef10
{
    TESObjectREFR* actor = (this->formType == 0x41) ? this : 0;
    if (actor != 0)
    {
        if (actor->aiProcess != 0 && !actor->IsDead(0))
        {
            DialogueItem voice;
            DialogueItem_ctor(&voice);
            bool queued = TESTopic_InitDialogueItem(topic, voice, actor, pPlayer_2, 0, 0, 0);
            actor->flags |= 0x80;
            actor->unk37c = hPlayer_2;
            if (actor->subobject.unk120() == 0 && AIProcess_GetGreetingFlag(actor->aiProcess))
            {
                Actor_EndInterruptPackage(actor, false);
                AIProcess_CreateFollownoEscort(actor->aiProcess, actor, true, false);
            }
            if (queued)
            {
                AIProcess_ProcessGreet_TESTopic(actor->aiProcess, actor, topic, voice.pInfo, apGreetTopic, true, true, false);
                DialogueItem_FirstResponse(&voice);
                DialogueItem_RunResult(&voice, TIRS_BEGIN, false);
                DialogueItem_RunResult(&voice, TIRS_END, false);
            }
            if (AIProcess_GetGreetingFlag(actor->aiProcess))
            {
                SubtitleManager* manager = BSTSingletonSDMBase_pinstanceS_SubtitleManager;
                const BSFixedStringCS& subtitle = AIProcess_GetSubtitleItem(actor->aiProcess);
                SubtitleManager_ShowSubtitle(manager, actor, subtitle, 0, true);
            }
            DialogueItem_dtor(&voice);
        }
    }
    else
    {
        uint64_t virtualResult = this->unk460();
        TESObjectREFR* actor2 = (this->formType == 0x41) ? this : 0;
        if (actor2 != 0 && virtualResult != 0)
        {
            TESObjectREFR_SetSayToTopic(this, topic);
            DialogueItem* dialogue = TESTopic_CreateDialogueItem(topic, this, 0, 0, 0, 0);
            if (dialogue != 0)
                TESObjectREFR_SetSayToTopicInfo(this, dialogue, 0, 0);
            LocalArg aSoundHand;
            aSoundHand.unk00 = -1;
            aSoundHand.unk04 = 0;
            TESObjectREFR_VoiceSoundFunction(this, &aSoundHand, topic, pPlayer_2, 0, 0);
        }
    }
    TESForm_SetHasSpokenFlag(this, true);
}
}   // namespace ns_TESObjectREFR_SayForceGoodbyeGreetingToPlayer

// @f4 0x1403ef150  shared/tesforms/world/TESObjectREFR.cpp:14262
namespace ns_TESObjectREFR_SetDialoguewithPlayer {
struct TESObjectREFR
{
    void* dispatch;
    uint64_t SourceFiles;
    uint64_t formIdentity;
    uint64_t referenceState;
    void* referenceDispatch;
    uint32_t m_uiRefCount;
};

struct ReferenceHandle { uint32_t id; ReferenceHandle() {} ReferenceHandle(uint32_t value) : id(value) {} };

class TESTopic;
struct TESTopicInfo
{
    void* dispatch;
    uint64_t SourceFiles;
    uint64_t formIdentity;
    uint64_t targetState;
    const TESTopic* pParentTopic;
};

struct PlayerCharacter
{
    unsigned char state[0x37c];
    ReferenceHandle hDialogueItemTarget;
};

struct CameraTransition
{
    int32_t mode;
    bool immediate; bool queued;
};

extern PlayerCharacter* pPlayer_2;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

ReferenceHandle* BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ReferenceHandle* handle, TESObjectREFR* reference);
TESTopicInfo* TESObjectREFR_GetTopicInfoForPlayerGreeting(TESObjectREFR* reference);
void* TESTopicInfo_GetSoundOutputModel(TESTopicInfo* target);
void TESObjectREFR_VoiceSoundFunction(TESObjectREFR* reference, const CameraTransition* transition,
    const void* baseForm, uint32_t flags, void* targetData, void* context);
float PlayerCharacter_GetPlayerAwareTimer(PlayerCharacter* camera);
void PlayerCharacter_ModAwarePlayerTimer(PlayerCharacter* camera, float value);

inline ReferenceHandle GetTargetHandle(TESObjectREFR* reference)
{
    if (reference && !(reference->m_uiRefCount & 0x3ff))
    {
        return BSUntypedPointerHandle_21_5_hNull;
    }
    ReferenceHandle handle;
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, reference);
    return handle;
}

bool TESObjectREFR_SetDialoguewithPlayer(TESObjectREFR* reference, bool abFlag, uint32_t, TESTopicInfo* apTopicInfo)
{
    if (abFlag)
    {
        pPlayer_2->hDialogueItemTarget = GetTargetHandle(reference);
        if (!apTopicInfo)
        {
            apTopicInfo = TESObjectREFR_GetTopicInfoForPlayerGreeting(reference);
        }
        if (apTopicInfo)
        {
            const void* baseForm = apTopicInfo->pParentTopic;
            void* targetData = TESTopicInfo_GetSoundOutputModel(apTopicInfo);
            CameraTransition transition = { -1, false, false };
            TESObjectREFR_VoiceSoundFunction(reference, &transition, baseForm, 0, targetData, 0);
            return false;
        }
    }
    else
    {
        PlayerCharacter* camera = pPlayer_2;
        PlayerCharacter_ModAwarePlayerTimer(camera, PlayerCharacter_GetPlayerAwareTimer(camera) * -1.0f);
    }
    return false;
}
}   // namespace ns_TESObjectREFR_SetDialoguewithPlayer

// @f4 0x1403ef240  shared/tesforms/world/TESObjectREFR.cpp:16000

// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


class TESTopic;
class BGSSoundOutput;

struct SpeakData {
    int32_t unknown000;
    uint8_t unknown004;
    uint8_t unknown005;

    SpeakData() : unknown000(-1), unknown004(0), unknown005(0) {}
};

void TESObjectREFR_VoiceSoundFunction(TESObjectREFR* object, const SpeakData& data, TESTopic* topic, uint32_t flags, BGSSoundOutput* soundOutput, void* context);

void TESObjectREFR::Speak(TESTopic* topic, BGSSoundOutput* soundOutput)
{
    TESObjectREFR_VoiceSoundFunction(this, SpeakData(), topic, 0, soundOutput, 0);
}


// @f4 0x1403ef280  shared/tesforms/world/TESObjectREFR.cpp:14480
namespace ns_TESObjectREFR_DamageObject {
class TESObjectREFR;
struct ContextOwner;

struct ContextData {
    uint8_t unk00[0xa8];
    void* unkA8;
};

ContextData* BSTSingletonImplicit_ActorValue_QInstance(void* owner);
void TESObjectREFR_DamageObject_ActorValueInfo(void* self, void* context, float value, uint8_t flag);

void TESObjectREFR_DamageObject(TESObjectREFR* self, float afDamage, bool abSelfDamage)
{
    ContextData* context = BSTSingletonImplicit_ActorValue_QInstance(self);
    TESObjectREFR_DamageObject_ActorValueInfo(self, context->unkA8, afDamage, abSelfDamage);
}
}   // namespace ns_TESObjectREFR_DamageObject

// @f4 0x1403ef2d0  shared/tesforms/world/TESObjectREFR.cpp:14489
namespace ns_TESObjectREFR_DamageObject_BGSDamageType {
class TESObjectREFR;
class ActorValueInfo;
struct BGSDamageType
{
    unsigned __int64 field00, field08, field10, field18;
    ActorValueInfo* kData_pResistance;
};

extern void TESObjectREFR_DamageObject_ActorValueInfo(void* context, void* object, float amount, bool enabled);

void TESObjectREFR_DamageObject_BGSDamageType(TESObjectREFR* context, const BGSDamageType& arDamageType, float afDamage, bool abSelfDamage)
{
    TESObjectREFR_DamageObject_ActorValueInfo(context, arDamageType.kData_pResistance, afDamage, abSelfDamage);
}
}   // namespace ns_TESObjectREFR_DamageObject_BGSDamageType

// @f4 0x1403ef2e0  shared/tesforms/world/TESObjectREFR.cpp:14498
namespace ns_TESObjectREFR_DamageObject_ActorValueInfo {
class ActorValueInfo;
class TESBoundObject;
struct TESObjectREFR {
    uint8_t unk00[0x10];
    uint32_t iFormFlags;
    uint8_t unk14[0xcc];
    TESBoundObject* data_pObjectReference;
    void DamageObject(void* arg, float value, bool flag);
};

void* BGSDestructibleObjectForm_GetDestructionForm(void* handle);
void BGSDestructibleObjectForm_DamageObject(void* object, TESObjectREFR* self, void* arg, float xmm3, uint8_t flag);

void TESObjectREFR::DamageObject(void* apResistance, float afDamage, bool abSelfDamage)
{
    uint32_t flags = iFormFlags;
    uint32_t high = flags;
    uint8_t bit24 = (uint8_t)(high >> 24);
    if (bit24 & 1)
    {
        uint8_t bit23 = (uint8_t)(flags >> 23);
        if (!(bit23 & 1) || abSelfDamage)
        {
            void* object = BGSDestructibleObjectForm_GetDestructionForm(data_pObjectReference);
            if (object)
                BGSDestructibleObjectForm_DamageObject(object, this, apResistance, afDamage, abSelfDamage);
        }
    }
}
}   // namespace ns_TESObjectREFR_DamageObject_ActorValueInfo

// @f4 0x1403f0390  shared/tesforms/world/TESObjectREFR.cpp:3117
namespace ns_TESObjectREFR_SaveInventory {
class BGSSaveFormBuffer;
extern "C" void* TESForm_GetFormComponent_2(void* self, uint32_t type);
extern "C" void BGSInventoryList_SaveGame(void* self, void* param);

struct TESObjectREFR
{
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t data_pObjectReference;
    uint64_t unkE8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
};

extern "C" void TESObjectREFR_SaveInventory(TESObjectREFR* self, BGSSaveFormBuffer* apSaveGameBuffer)
{
    if (self->pInventoryList == 0)
    {
        void* obj = (void*)self->data_pObjectReference;
        if (obj != nullptr)
        {
            void* result = TESForm_GetFormComponent_2(obj, 0x544e4343);
            if (result != nullptr)
            {
                void** vtable = (void**)self->unk00;
                typedef void (*FUN_VTABLE_FUNC)(void*, void*);
                FUN_VTABLE_FUNC func = (FUN_VTABLE_FUNC)vtable[0xA7];
                func(self, result);
            }
        }
    }

    void* target = (void*)self->pInventoryList;
    if (target != nullptr)
    {
        BGSInventoryList_SaveGame(target, apSaveGameBuffer);
    }
}
}   // namespace ns_TESObjectREFR_SaveInventory

// @f4 0x1403f0400  shared/tesforms/world/TESObjectREFR.cpp:3125
namespace ns_TESObjectREFR_LoadInventory {
class BGSLoadFormBuffer;
class TESObjectREFR;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void* TESForm_GetFormComponent_2(void* handle, uint32_t fourCC);
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* value, void* object);
void BGSInventoryList_ctor(void* target, void* source, uint32_t* value);
void BGSInventoryList_LoadGame(void* target, void* arg);
void BGSInventoryList_dtor(void* target);

struct Target {
    uint8_t unk00[0x80];
};

typedef void (*VTableEntry)(void* self, void* result);

struct Object {
    VTableEntry* unk00;
    uint8_t unk08[0x20];
    uint32_t flags;
    uint8_t unk2c[0xb4];
    void* unkE0;
    uint8_t unkE8[0x10];
    void* unkF8;
};

void TESObjectREFR_LoadInventory(TESObjectREFR* objectPtr, BGSLoadFormBuffer* apLoadGameBuffer)
{
    Object* object = (Object*)objectPtr;

    if (object->unkF8 == 0 && object->unkE0 != 0) {
        void* match = TESForm_GetFormComponent_2(object->unkE0, 0x544e4343);
        if (match)
            object->unk00[167](object, match);
    }

    if (object->unkF8 != 0)
        BGSInventoryList_LoadGame(object->unkF8, apLoadGameBuffer);
    else {
        uint32_t value;
        if ((object->flags & 0x3ff) == 0) {
            value = BSUntypedPointerHandle_21_5_hNull;
        } else {
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&value, object);
        }

        void* source = 0;
        if (object->unkE0)
            source = TESForm_GetFormComponent_2(object->unkE0, 0x544e4343);

        Target ktempList;
        BGSInventoryList_ctor(&ktempList, source, &value);
        BGSInventoryList_LoadGame(&ktempList, apLoadGameBuffer);
        BGSInventoryList_dtor(&ktempList);
    }
}
}   // namespace ns_TESObjectREFR_LoadInventory

// @f4 0x1403f2800  shared/tesforms/world/TESObjectREFR.cpp:3934
namespace ns_TESObjectREFR_ResetAnimation {
class BSFixedString;
class NiAVObject;
class NiControllerManager;
class NiControllerSequence;
class NiObjectNET;
class NiUpdateData;
class TES;
class TESObjectREFR;
extern bool IAnimationGraphManagerHolder_HasAnimationGraphManager(IAnimationGraphManagerHolder const *self) throw();
extern bool BSUtilities_HasMorpherController(class NiObjectNET *apObj) throw();
extern bool TES_IsCellLoaded(TES *self, class TESObjectCELL *apCell,
                          bool abIgnorebuffered) throw();
extern void TESObjectCELL_AttachReference3D(TESObjectCELL *self, class TESObjectREFR *apRef,
                          bool abOnTop, bool abQueueAttach) throw();
extern class NiControllerManager *
NiControllerManager_GetNiControllerManager(class NiObjectNET const *apObject) throw();
extern bool BGSOpenCloseForm_HandleAnimEndHavok(class TESObjectREFR *apAnimRef,
                          class NiControllerSequence *apEndSeq) throw();
extern bool NiControllerSequence_Activate(NiControllerSequence *self, char cPriority,
                          bool bStartOver, float fWeight, float fEaseInTime,
                          class NiControllerSequence *pkTimeSyncSeq,
                          bool bTransition) throw();
extern void bhkNPCollisionObject_ResetSim(class NiAVObject *apObject, bool __formal) throw();
extern void NiAVObject_Update(NiAVObject *self, class NiUpdateData &arData) throw();
extern class NiControllerSequence *
NiControllerManager_GetSequenceByName(NiControllerManager *self,
              class BSFixedString const &kName) throw();
class NiUpdateData {
public:
  float time;
  NiCamera* camera;
  unsigned flags, renderObjects, fadeNodeDepth;
  explicit NiUpdateData(float t)
      : time(t), camera(0), flags(1), renderObjects(0), fadeNodeDepth(0) {}
};
class NiObjectNET {
public:
  virtual ~NiObjectNET();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (remaining == 0)
      DeleteThis();
  }
};
class NiAVObject : public NiObjectNET {
public:
  char objectData[0xf8];
  unsigned __int64 flags;
};
struct NiObjectPointer {
  NiAVObject *ptr;
  NiObjectPointer() : ptr(0) {}
  explicit NiObjectPointer(NiAVObject *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~NiObjectPointer() throw() {
    NiAVObject *old = ptr;
    if (old)
      old->Release();
  }
  void Set(NiAVObject *p) throw() {
    NiAVObject *old = ptr;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      ptr = p;
      if (old)
        old->Release();
    }
  }
};
class BSFixedString {
public:
  const char *str;
  BSFixedString(const char *) throw();
  ~BSFixedString() throw();
};
class NiControllerSequence {
  struct Methods {
    void *methods[40];
    void (*Deactivate)(NiControllerSequence *, float, bool) throw();
  } *methods;

public:
  char sequenceData[0x40];
  float beginKeyTime;
  char timingData[0x1c];
  unsigned state;
  float offset;
  void Deactivate() throw() { methods->Deactivate(this, 0.0f, false); }
  __forceinline void Reset(NiAVObject *object, bool checkState) throw() {
    if (!checkState || !state)
      NiControllerSequence_Activate(this, 0, false, 1.0f, 0.0f, 0, false);
    offset = -FLT_MAX;
    bhkNPCollisionObject_ResetSim(object, true);
    NiUpdateData UpdateData(beginKeyTime);
    NiAVObject_Update(object, UpdateData);
  }
};
class NiControllerManager {
public:
  char controller[0x10];
  unsigned short flags;
  char timeControllerState[0x3e];
  NiControllerSequence **sequences;
  unsigned short sequenceCapacity, sequenceCount;
  NiControllerSequence **activeSequences;
  unsigned activeCapacity, activeCount;
  __forceinline void DeactivateAll() throw() {
    for (unsigned i = 0; i < activeCount; ++i)
      activeSequences[i]->Deactivate();
  }
};
extern __declspec(thread) TESObjectREFR *TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) NiAVObject *TESObjectREFR_pBackgroundLoading3D;
extern TES *tes_2;
extern const char *animGroupInfo, *animGroupInfo_2_pName;
struct LOADED_REF_DATA {
  void *loadedState;
  NiAVObject *data3D;
};
class TESBoundObject {
public:
  struct Methods {
    void *baseMethods[94];
    void (*Clone3D)(TESBoundObject *, TESObjectREFR *,
                    NiObjectPointer &) throw();
  } *methods;
};
class TESObjectREFR {
  struct Methods {
    void *refMethods[133];
    void (*InitHavok)(TESObjectREFR *) throw();
    void *loadMethods[2];
    void (*Set3D)(TESObjectREFR *, NiAVObject *, bool) throw();
  } *methods;
  char referenceBase[0x40];
  IAnimationGraphManagerHolder graphHolder;
  char handleData[0x68];
  TESObjectCELL *pParentCell;
  char transform[0x20];
  TESBoundObject *objectReference;
  void *refState;
  LOADED_REF_DATA *pLoadedData;

public:
  NiAVObject *Get3D() const {
    NiAVObject *object = 0;
    if (this == TESObjectREFR_pBackgroundLoadingRef)
      object = TESObjectREFR_pBackgroundLoading3D;
    else if (pLoadedData)
      object = pLoadedData->data3D;
    return object;
  }
  void ResetAnimation() throw();
};

// src: PC_PDB_2019 0x1403f2800
void TESObjectREFR::ResetAnimation() throw() {
  if (IAnimationGraphManagerHolder_HasAnimationGraphManager(&graphHolder))
    return;
  NiObjectPointer object(Get3D());
  bool replaced = false;
  if (object.ptr && BSUtilities_HasMorpherController(object.ptr)) {
    NiObjectPointer spnew3D;
    objectReference->methods->Clone3D(objectReference, this, spnew3D);
    methods->Set3D(this, spnew3D.ptr, true);
    methods->InitHavok(this);
    if (pParentCell && TES_IsCellLoaded(tes_2, pParentCell, false))
      TESObjectCELL_AttachReference3D(pParentCell, this, false, false);
    replaced = true;
  }
  object.Set(Get3D());
  NiControllerManager *manager = NiControllerManager_GetNiControllerManager(object.ptr);
  if (manager) {
    for (unsigned i = 0; i < manager->sequenceCount; ++i) {
      NiControllerSequence *sequence = manager->sequences[i];
      if (sequence && sequence->state)
        BGSOpenCloseForm_HandleAnimEndHavok(this, sequence);
    }
    manager->DeactivateAll();
    manager->flags |= 8;
    NiControllerSequence *first = manager->sequences[0];
    if (first)
      first->Reset(object.ptr, false);
    manager->DeactivateAll();
    manager->flags &= ~8;
    NiControllerSequence *idle =
        NiControllerManager_GetSequenceByName(manager, BSFixedString(animGroupInfo));
    NiControllerSequence *specialIdle =
        NiControllerManager_GetSequenceByName(manager, BSFixedString(animGroupInfo_2_pName));
    if (idle || specialIdle) {
      manager->flags |= 8;
      if (idle)
        idle->Reset(object.ptr, true);
      if (specialIdle)
        specialIdle->Reset(object.ptr, true);
    }
  }
  if (replaced)
    object.ptr->flags &= ~(1ULL << 30);
}
}   // namespace ns_TESObjectREFR_ResetAnimation

// @f4 0x1403f33f0  shared/tesforms/world/TESObjectREFR.cpp:2378
void TESObjectREFR_GetPreviousDynamicIdleCRCS(uint64_t self, uint64_t apCRCA, uint64_t auiRequestSize)
{
    if (!(apCRCA == 0)) {
        if (!(static_cast<uint32_t>(auiRequestSize) == 0)) {
            __stosd(reinterpret_cast<unsigned long*>(apCRCA), static_cast<unsigned long>(0), static_cast<uint64_t>(static_cast<uint32_t>(auiRequestSize)));
        }
    }
}

// @f4 0x1403f3420  shared/tesforms/world/TESObjectREFR.cpp:4256
namespace ns_TESObjectREFR_GetLightingObjectType {

struct TESForm
{
    unsigned char pad[0x1a];
    unsigned char formType;
};

struct TESFormBase
{
    virtual ~TESFormBase();
    unsigned char pad[0x18];
};

struct NiRefObject
{
    virtual void unk00();
    virtual void Release();
    long m_uiRefCount;
};

struct TESFormPtr
{
    TESForm* form;
};

class TESObjectREFR : public TESFormBase, public NiRefObject
{
public:
    unsigned char pad30[0xb0];
    TESFormPtr typeInfo;

    static unsigned int GetLightingObjectType(NiAVObject* ap3D);
};

extern "C" TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject*);

// src: PC_PDB_2019 0x1403f3420
unsigned int TESObjectREFR::GetLightingObjectType(NiAVObject* ap3D)
{
    unsigned int result = 0;
    if (ap3D)
    {
        TESObjectREFR* ref = TESObjectREFR_FindReferenceFor3D(ap3D);
        if (ref)
        {
            _InterlockedIncrement(&ref->m_uiRefCount);
            unsigned char formType = ref->typeInfo.form->formType;
            switch (formType)
            {
            case 0x1b:
            case 0x20:
            case 0x24:
            case 0x25:
                result = 1;
                break;
            case 0x1f:
            case 0x2a:
            case 0x37:
                result = 2;
                break;
            case 0x2d:
                result = 3;
                break;
            case 0x1d:
            case 0x2b:
            case 0x2c:
                result = 4;
                break;
            case 0x21:
            case 0x23:
            case 0x2f:
            case 0x8f:
                result = 5;
                break;
            default:
                result = 6;
                break;
            }

            NiRefObject* handle = ref;
            long oldRefCount = _InterlockedExchangeAdd(&handle->m_uiRefCount, -1) - 1;
            if ((oldRefCount & 0x3ff) == 0)
                handle->Release();
        }
    }
    return result;
}
}   // namespace ns_TESObjectREFR_GetLightingObjectType

// @f4 0x1403f3570  shared/tesforms/world/TESObjectREFR.cpp:4315
namespace ns_TESObjectREFR_CreateReference {
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
    unsigned previous;
public:
    explicit MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};

template<int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned iBits;
    BSUntypedPointerHandle() : iBits(0) {}
};
template<class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    template<class U> BSPointerHandle(const BSPointerHandle<U, Handle>& other) { this->iBits = other.iBits; }
};
template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apPtr) throw();
};

class TESObjectREFR {
public:
    static void* operator new(size_t blocksize) throw();
    static void operator delete(void*);
    TESObjectREFR() throw();
    static BSPointerHandle<TESObjectREFR> CreateReference(unsigned char aeType, bool abadd);
    char refrData[0x110];
};
class Actor : public TESObjectREFR {
public:
    Actor(bool abadd) throw();
    char actorData[0x490 - 0x110];
};
class MissileProjectile : public TESObjectREFR {
public:
    MissileProjectile() throw();
    char projectileData[0x2c0 - 0x110];
};
class ArrowProjectile : public TESObjectREFR {
public:
    ArrowProjectile() throw();
    char projectileData[0x2d0 - 0x110];
};
class GrenadeProjectile : public TESObjectREFR {
public:
    GrenadeProjectile() throw();
    char projectileData[0x280 - 0x110];
};
class BeamProjectile : public TESObjectREFR {
public:
    BeamProjectile() throw();
    char projectileData[0x380 - 0x110];
};
class FlameProjectile : public TESObjectREFR {
public:
    char projectileData[0x280 - 0x110];
};
extern FlameProjectile* FlameProjectile_ctor(void* self) throw();  // FlameProjectile::FlameProjectile
class ConeProjectile : public TESObjectREFR {
public:
    ConeProjectile() throw();
    char projectileData[0x2b0 - 0x110];
};
class BarrierProjectile : public TESObjectREFR {
public:
    BarrierProjectile() throw();
    char projectileData[0x290 - 0x110];
};
class Hazard : public TESObjectREFR {
public:
    Hazard() throw();
    char hazardData[0x150 - 0x110];
};
namespace Workshop {
    void InitWorkshopItem(TESObjectREFR& arRefr) throw();
}

// src: PC_PDB_2019 0x1403f3570
BSPointerHandle<TESObjectREFR> TESObjectREFR::CreateReference(unsigned char aeType, bool abadd) {
    MemoryContext scope(100);
    BSPointerHandle<TESObjectREFR> result;
    TESObjectREFR* ref = 0;
    switch (aeType) {
    case 0x40: ref = new TESObjectREFR; break;
    case 0x41: {
        Actor* actor = new Actor(abadd);
        ref = actor;
        result = BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(actor);
        break;
    }
    case 0x42: ref = new MissileProjectile; break;
    case 0x43: ref = new ArrowProjectile; break;
    case 0x44: ref = new GrenadeProjectile; break;
    case 0x45: ref = new BeamProjectile; break;
    case 0x46: {
        void* memory = TESObjectREFR::operator new(sizeof(FlameProjectile));
        ref = memory ? FlameProjectile_ctor(memory) : 0;
        break;
    }
    case 0x47: ref = new ConeProjectile; break;
    case 0x48: ref = new BarrierProjectile; break;
    case 0x49: ref = new Hazard; break;
    }
    if (!result.iBits)
        result = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(ref);
    Workshop::InitWorkshopItem(*ref);
    return result;
}
}   // namespace ns_TESObjectREFR_CreateReference

// @f4 0x1403f3770  shared/tesforms/world/TESObjectREFR.cpp:4441
namespace ns_TESObjectREFR_GetSavedFormType {
// TESObjectREFR_GetSavedFormType: passes the call on to the object held at +0xE0.
// src: reasoned (name unknown)
struct TESBoundObject {
    uint64_t unk00;  // 00

    void TESObjectREFR_GetRefSavedFormTypeForBaseObject();
};

struct TESObjectREFR {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t mLock;  // 60
    uint64_t pSinksA_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pPendingRegistersA_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t pPendingUnregistersA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    TESBoundObject* inner;  // E0

    void TESObjectREFR_GetSavedFormType();
};

void TESObjectREFR::TESObjectREFR_GetSavedFormType()
{
    inner->TESObjectREFR_GetRefSavedFormTypeForBaseObject();
}
}   // namespace ns_TESObjectREFR_GetSavedFormType

// @f4 0x1403f3790  shared/tesforms/world/TESObjectREFR.cpp:4384
namespace ns_TESObjectREFR_GetRefSavedFormTypeForBaseObject {
// Category codes; they continue from '@' (none).
enum ProjectileSourceCategory
{
    kCategory_None = 0x40,
    kCategory_Actor = 0x41,
    kCategory_Missile = 0x42,
    kCategory_Arrow = 0x43,
    kCategory_Lobber = 0x44,
    kCategory_Beam = 0x45,
    kCategory_Flame = 0x46,
    kCategory_Cone = 0x47,
    kCategory_Barrier = 0x48,
    kCategory_Hazard = 0x49
};

// Form types (TESForm::formType at +0x1A).
enum
{
    kFormType_NPC = 0x2D,
    kFormType_PROJ = 0x33,
    kFormType_HAZD = 0x34
};

// BGSProjectile data flags: the projectile type lives in bits 16-22.
enum
{
    kProjectileType_Mask = 0x7F0000,
    kProjectileType_Missile = 0x10000,
    kProjectileType_Lobber = 0x20000,
    kProjectileType_Beam = 0x40000,
    kProjectileType_Flame = 0x80000,
    kProjectileType_Cone = 0x100000,
    kProjectileType_Barrier = 0x200000,
    kProjectileType_Arrow = 0x400000
};

// Only the fields this function reads.
class TESFileArray;
class TESForm
{
public:
    void* vtable;          // 00
    TESFileArray* sourceFiles;     // 08
    uint32_t formFlags;    // 10
    uint32_t formID;       // 14
    uint16_t inGameFormFlags; // 18
    uint8_t formType;      // 1A
};

// BGSProjectile data flags (+0xC0).
inline int GetProjectileFlags(const TESForm* form)
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(form) + 0xc0);
}

// src: reasoned name: maps an actor, hazard or projectile (by its BGSProjectile type bits) to a
// category code; anything else (or no form) gives kCategory_None.
int GetProjectileSourceCategory(const TESForm* apObject)
{
    int category = kCategory_None;
    if (apObject) {
        switch (apObject->formType) {
        case kFormType_NPC:
            category = kCategory_Actor;
            break;
        case kFormType_PROJ:
            switch (GetProjectileFlags(apObject) & kProjectileType_Mask) {
            case kProjectileType_Missile: category = kCategory_Missile; break;
            case kProjectileType_Lobber: category = kCategory_Lobber; break;
            case kProjectileType_Beam: category = kCategory_Beam; break;
            case kProjectileType_Flame: category = kCategory_Flame; break;
            case kProjectileType_Cone: category = kCategory_Cone; break;
            case kProjectileType_Barrier: category = kCategory_Barrier; break;
            case kProjectileType_Arrow: category = kCategory_Arrow; break;
            }
            break;
        case kFormType_HAZD:
            category = kCategory_Hazard;
            break;
        }
    }
    return category;
}
}   // namespace ns_TESObjectREFR_GetRefSavedFormTypeForBaseObject

// @f4 0x1403f3850  shared/tesforms/world/TESObjectREFR.cpp:4449
namespace ns_TESObjectREFR_IsReferenceFormType {
// True when the value lies in 0x40 to 0x49.
bool TESObjectREFR_IsReferenceFormType(int aeFormType)
{
	switch (aeFormType)
	{
	case REFR_ID: case ACHR_ID: case PMIS_ID: case PARW_ID: case PGRE_ID:
	case PBEA_ID: case PFLA_ID: case PCON_ID: case PBAR_ID: case PHZD_ID:
		return true;
	default:
		return false;
	}
}
}   // namespace ns_TESObjectREFR_IsReferenceFormType

// @f4 0x1403f3860  shared/tesforms/world/TESObjectREFR.cpp:4929
namespace ns_TESObjectREFR_GetDroppedRef {
struct TESBoundObject
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

// Reasoned: flag bit 8 (0x10), always false for form types 0x20 and 0x22.
struct TESObjectREFR
{
    bool TESObjectREFR_GetDroppedRef() const;
    bool IsFlag() const { return flag ? true : false; }

    uint8_t             unk00[0x10];
    uint32_t            unkLow : 8;
    uint32_t            flag   : 1;
    uint32_t            unkHigh : 23;
    uint8_t             unk14[0xcc];
    TESBoundObject* data_pObjectReference; // 0xe0
};

bool TESObjectREFR::TESObjectREFR_GetDroppedRef() const
{
    uint8_t type = data_pObjectReference->formType;
    if (type == 0x20 || type == 0x22)
        return false;
    return IsFlag();
}
}   // namespace ns_TESObjectREFR_GetDroppedRef

// @f4 0x1403f3890  shared/tesforms/world/TESObjectREFR.cpp:4947
namespace ns_TESObjectREFR_SetDroppedRef {
struct Object
{
    uint8_t unknown000[0x10];
    uint32_t flags;
    uint8_t unknown014[0xcc];
    struct Field* field;
};

struct Field
{
    uint8_t unknown000[0x1a];
    uint8_t value;
};

void TESObjectREFR_SetDroppedRef(Object* object, bool abVal)
{
    uint8_t value = object->field->value;
    value -= 0x20;
    if ((value & 0xfd) == 0)
        return;
    if (abVal)
        object->flags |= 0x100;
    else
        object->flags &= 0xfffffeff;
}
}   // namespace ns_TESObjectREFR_SetDroppedRef

// @f4 0x1403f38d0  shared/tesforms/world/TESObjectREFR.cpp:4959
namespace ns_TESObjectREFR_GetCenterOnCreation {
// Reasoned: false for actors (form type 0x41), else bit 20 of the flags at 0x10.
struct TESObjectREFR
{
    bool TESObjectREFR_GetCenterOnCreation();
    bool IsBit20() const { return bit20 ? true : false; }

    uint8_t  unk00[0x10];
    uint32_t unkLow : 20; // 0x10
    uint32_t bit20 : 1;
    uint32_t unkHigh : 11;
    uint8_t  unk14[6];
    uint8_t  cFormType;    // 0x1a
};

inline TESObjectREFR* TESObjectREFR_GetCenterOnCreation_AsActor(TESObjectREFR* form)
{
    return form->cFormType == 0x41 ? form : NULL;
}

bool TESObjectREFR::TESObjectREFR_GetCenterOnCreation()
{
    if (TESObjectREFR_GetCenterOnCreation_AsActor(this))
        return false;
    return IsBit20();
}
}   // namespace ns_TESObjectREFR_GetCenterOnCreation

// @f4 0x1403f3900  shared/tesforms/world/TESObjectREFR.cpp:4975
namespace ns_TESObjectREFR_SetCenterOnCreation {
struct TESObjectREFR {
    uint8_t unk00[0x10];
    uint32_t iFormFlags;
    uint8_t unk14[6];
    uint8_t cFormType;
    void SetCenterOnCreation(bool set);
};

// Sets or clears flag 0x100000, except on forms of type 0x41.
void TESObjectREFR::SetCenterOnCreation(bool abVal)
{
    TESObjectREFR* typed = cFormType == 0x41 ? this : nullptr;
    if (typed)
        return;
    if (abVal)
        iFormFlags |= 0x100000;
    else
        iFormFlags &= ~0x100000;
}
}   // namespace ns_TESObjectREFR_SetCenterOnCreation

// @f4 0x1403f3930  shared/tesforms/world/TESObjectREFR.cpp:4701
namespace ns_TESObjectREFR_GetCastShadows {
struct TESBoundObject
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

// Reasoned: for a base form of type 0x22, bit 9 of the flags at 0x10; else false.
struct TESObjectREFR
{
    bool TESObjectREFR_GetCastShadows() const;
    bool IsBit() const { return ((iFormFlags >> 9) & 1) ? true : false; }

    uint8_t         unk00[0x10];
    uint32_t        iFormFlags; // 0x10
    uint8_t         unk14[0xcc];
    TESBoundObject* data_pObjectReference;  // 0xe0
};

bool TESObjectREFR::TESObjectREFR_GetCastShadows() const
{
    if (data_pObjectReference->formType != 0x22)
        return false;
    return IsBit();
}
}   // namespace ns_TESObjectREFR_GetCastShadows

// @f4 0x1403f3950  shared/tesforms/world/TESObjectREFR.cpp:4717
namespace ns_TESObjectREFR_SetCastShadows {

// Holds one reference to a counted object; starts out null.
struct NiPointer {
    NiPointer() throw() : object(0) {}
    ~NiPointer() throw()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    NiRefObject* object;
};

// The two objects the extra data hands out together.
struct ObjectPair {
    NiPointer first;
    NiPointer second;
    uint64_t unk10;
};

struct TESForm {
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

bool ExtraDataList_GetLight(ExtraDataList* list, ObjectPair* pair) throw();
void BSShaderManager_ClearAllShaderPassStages() throw();

struct TESObjectREFR {
    void SetCastShadows(bool set) throw();

    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint32_t flags;
    uint32_t iFormID;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    TESForm* baseForm;
    uint64_t unkE8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    ExtraDataList* extraList;
};

// For references whose base form has type 0x22: sets or clears flag 0x200; clearing it while the extra data
// still has its pair of objects also calls BSShaderManager_ClearAllShaderPassStages.
void TESObjectREFR::SetCastShadows(bool abVal) throw()
{
    if (baseForm->formType == 0x22) {
        ObjectPair lightData;
        if (ExtraDataList_GetLight(extraList, &lightData) && !abVal) {
            BSShaderManager_ClearAllShaderPassStages();
        }
        if (abVal) {
            flags |= 0x200;
        } else {
            flags &= ~0x200;
        }
    }
}
}   // namespace ns_TESObjectREFR_SetCastShadows

// @f4 0x1403f39f0  shared/tesforms/world/TESObjectREFR.cpp:4740
namespace ns_TESObjectREFR_GetNeverFades {
class TESFileArray;
struct TESForm
{
    virtual ~TESForm();
    const TESFileArray* sourceFiles;
    union
    {
        uint32_t formFlags;
        struct
        {
            uint16_t lowFlags;
            bool neverFades : 1;
            bool doesNotLightLandscape : 1;
        } lightFlags;
    };
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

bool TESObjectREFR_GetNeverFades(const TESForm* reference)
{
    const char* data = reinterpret_cast<const char*>(reference);
    const TESForm* baseObject = *reinterpret_cast<const TESForm* const*>(data + 0xE0);
    const uint8_t light = 0x22;
    if (baseObject->formType == light)
        return reference->lightFlags.neverFades;
    return false;
}
}   // namespace ns_TESObjectREFR_GetNeverFades

// @f4 0x1403f3a10  shared/tesforms/world/TESObjectREFR.cpp:4753
uint64_t TESObjectREFR_SetNeverFades(uint64_t self, uint64_t abVal)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0xe0);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
    if (!(value2 != 0x22)) {
        if (!(static_cast<uint8_t>(abVal) == 0)) {
            *reinterpret_cast<uint32_t*>(self + 0x10) = (*reinterpret_cast<const uint32_t*>(self + 0x10) | 0x10000);
            return value1;
        }
        *reinterpret_cast<uint32_t*>(self + 0x10) = (*reinterpret_cast<const uint32_t*>(self + 0x10) & 0xfffeffffu);
        return value1;
    }
    return value1;
}

// @f4 0x1403f3a40  shared/tesforms/world/TESObjectREFR.cpp:4767
namespace ns_TESObjectREFR_GetVolumetric {
struct TESBoundObject
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

// Reasoned: for a base form of type 0x22, bit 18 of the flags at 0x10; else false.
struct TESObjectREFR
{
    bool TESObjectREFR_GetVolumetric() const;
    bool IsBit() const { return ((iFormFlags >> 18) & 1) ? true : false; }

    uint8_t         unk00[0x10];
    uint32_t        iFormFlags; // 0x10
    uint8_t         unk14[0xcc];
    TESBoundObject* data_pObjectReference;  // 0xe0
};

bool TESObjectREFR::TESObjectREFR_GetVolumetric() const
{
    if (data_pObjectReference->formType == 0x22)
        return IsBit();
    return false;
}
}   // namespace ns_TESObjectREFR_GetVolumetric

// @f4 0x1403f3a60  shared/tesforms/world/TESObjectREFR.cpp:4781
uint64_t TESObjectREFR_SetVolumetric(uint64_t self, uint64_t abVal)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0xe0);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
    if (!(value2 != 0x22)) {
        if (!(static_cast<uint8_t>(abVal) == 0)) {
            *reinterpret_cast<uint32_t*>(self + 0x10) = (*reinterpret_cast<const uint32_t*>(self + 0x10) | 0x40000);
            return value1;
        }
        *reinterpret_cast<uint32_t*>(self + 0x10) = (*reinterpret_cast<const uint32_t*>(self + 0x10) & 0xfffbffffu);
        return value1;
    }
    return value1;
}

// @f4 0x1403f3a90  shared/tesforms/world/TESObjectREFR.cpp:4794
namespace ns_TESObjectREFR_GetMotionBlur {
// The base form whose type byte says what kind of object a reference points at.
struct TESBoundObject
{
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;   // 0x1a
};

// A reference: a word of flags at 0x10 and the base form pointer at 0xe0.
struct TESObjectREFR
{
    uint64_t unk00;
    uint64_t SourceFiles;
    uint32_t iFormFlags;         // 0x10
    uint32_t iFormID;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    TESBoundObject* data_pObjectReference;    // 0xe0
    bool GetMotionBlur() const;
};

// True when the base form is a movable static (0x26) and the reference's motion blur bit is set.
bool TESObjectREFR::GetMotionBlur() const
{
    if (data_pObjectReference->cFormType != 0x26)
        return false;
    return ((iFormFlags >> 9) & 1) ? true : false;
}
}   // namespace ns_TESObjectREFR_GetMotionBlur

// @f4 0x1403f3ab0  shared/tesforms/world/TESObjectREFR.cpp:4810
uint64_t TESObjectREFR_SetMotionBlur(uint64_t self, uint64_t abVal)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0xe0);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
    if (!(value2 != 0x26)) {
        if (!(static_cast<uint8_t>(abVal) == 0)) {
            *reinterpret_cast<uint32_t*>(self + 0x10) = (*reinterpret_cast<const uint32_t*>(self + 0x10) | 0x200);
            return value1;
        }
        *reinterpret_cast<uint32_t*>(self + 0x10) = (*reinterpret_cast<const uint32_t*>(self + 0x10) & 0xfffffdffu);
        return value1;
    }
    return value1;
}

// @f4 0x1403f3ae0  shared/tesforms/world/TESObjectREFR.cpp:4819
namespace ns_TESObjectREFR_GetEditorDead {
// A form whose first 0x1c bytes this function looks at: a word of flags at 0x10
// and the type byte that says what kind of form it is at 0x1a.
struct TESObjectREFR
{
    uint64_t unk00;
    uint64_t SourceFiles;
    uint32_t iFormFlags;     // 0x10
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;   // 0x1a
    bool GetEditorDead();
};

// True when the form is of type 0x41 and has flag bit 9 set.
bool TESObjectREFR::GetEditorDead()
{
    bool hasFlag = false;
    TESObjectREFR* typed = cFormType == 0x41 ? this : 0;
    if (typed)
        hasFlag = ((iFormFlags >> 9) & 1) ? true : false;
    return hasFlag;
}
}   // namespace ns_TESObjectREFR_GetEditorDead

// @f4 0x1403f3b00  shared/tesforms/world/TESObjectREFR.cpp:4831
namespace ns_TESObjectREFR_SetEditorDead {
// A form: flags at +0x10, form type at +0x1A.
class TESFileArray;
struct TESObjectREFR
{
	void* m_vtable;              // 00
	TESFileArray* SourceFiles;                  // 08
	unsigned int iFormFlags;        // 10
	unsigned int iFormID;           // 14
	unsigned short sInGameFormFlags;         // 18
	unsigned char cFormType;    // 1A

	void TESObjectREFR_SetEditorDead(bool a_set);
};

// For a form of type 0x41: sets or clears flag 0x200.
void TESObjectREFR::TESObjectREFR_SetEditorDead(bool abVal)
{
	TESObjectREFR* form = cFormType == 0x41 ? this : 0;
	if (form)
	{
		if (abVal)
			iFormFlags |= 0x200;
		else
			iFormFlags &= ~0x200u;
	}
}
}   // namespace ns_TESObjectREFR_SetEditorDead

// @f4 0x1403f3b30  shared/tesforms/world/TESObjectREFR.cpp:4846
namespace ns_TESObjectREFR_GetEditorUnconscious {
class TESFileArray;
struct TESObjectREFR
{
    void* vtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    bool GetEditorUnconscious();
};

// True when the form is of type 0x41 and has flag bit 13 set.
bool TESObjectREFR::GetEditorUnconscious()
{
    TESObjectREFR* typed = cFormType == 0x41 ? this : 0;
    bool result = false;
    if (typed != 0)
        result = (iFormFlags >> 13) & 1;
    return result;
}
}   // namespace ns_TESObjectREFR_GetEditorUnconscious

// @f4 0x1403f3b50  shared/tesforms/world/TESObjectREFR.cpp:4839
namespace ns_TESObjectREFR_SetEditorUnconscious {
// Reasoned: sets or clears flag 0x2000 (0x10) on forms of type 0x41.
struct TESObjectREFR
{
    void TESObjectREFR_SetEditorUnconscious(bool set);
    TESObjectREFR* AsType41() { return cFormType == 0x41 ? this : NULL; }

    uint8_t  unk00[0x10];
    uint32_t iFormFlags;    // 0x10
    uint8_t  unk14[6];
    uint8_t  cFormType; // 0x1a
};

void TESObjectREFR::TESObjectREFR_SetEditorUnconscious(bool abVal)
{
    if (AsType41())
    {
        if (abVal)
            iFormFlags |= 0x2000;
        else
            iFormFlags &= ~0x2000;
    }
}
}   // namespace ns_TESObjectREFR_SetEditorUnconscious

// @f4 0x1403f3b80  shared/tesforms/world/TESObjectREFR.cpp:4857
namespace ns_TESObjectREFR_GetFullLODRef {
uint8_t TESObjectREFR_GetFullLODRef(uint64_t self)
{
    uint8_t result;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0xe0);
    const uint8_t value71 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(value71)) != 0x22)) {
        const uint32_t value161 = *reinterpret_cast<const uint32_t*>(self + 0x10);
        result = (static_cast<uint8_t>((value161 >> 2)) & 1);
    } else {
        const uint8_t value271 = *reinterpret_cast<const uint8_t*>(self + 0x1a);
        if (!((value271 == 0x41) ? self : static_cast<uint64_t>(0) != 0)) {
            if (!(static_cast<uint8_t>(static_cast<uint32_t>(value71)) == 0x1f)) {
                const uint8_t value451 = *reinterpret_cast<const uint8_t*>(self + 0x12);
                result = (static_cast<uint8_t>(static_cast<uint32_t>(value451)) & 1);
            } else {
                result = 0;
            }
        } else {
            result = 0;
        }
    }
    return result;
}
}   // namespace ns_TESObjectREFR_GetFullLODRef

// @f4 0x1403f3bc0  shared/tesforms/world/TESObjectREFR.cpp:4872
namespace ns_TESObjectREFR_SetFullLODRef {
struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct ExtraLight {
    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0x87];
    void* light;
};

class TESObjectREFR {
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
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
    virtual void Unk032();
    virtual void Unk033();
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
    virtual void Unk04c();
    virtual void Unk04d();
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
    virtual void Unk070();
    virtual void Unk071();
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
    virtual void Unk08b();
    virtual void Unk08c();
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
    virtual void Unk0a1();
    virtual void Unk0a2();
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
    virtual void Unk0b3();
    virtual void Unk0b4();
    virtual void Unk0b5();
    virtual void Unk0b6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual ExtraLight* GetLightData();

    uint8_t unk08[8];
    uint32_t flags;
    uint8_t unk14[6];
    uint8_t formType;
    uint8_t unk1b[0x9d];
    ExtraLight* lightData;
    uint8_t unkc0[0x20];
    TESForm* baseForm;
};

void TESObjectREFR_SetRefPersists(TESObjectREFR* ref, bool update);

// Turns the reference's light on or off.
void TESObjectREFR_SetFullLODRef(TESObjectREFR* ref, bool abVal) {
    TESObjectREFR* actor = ref->formType == 0x41 ? ref : 0;
    if (actor) {
        return;
    }
    ExtraLight* light = ref->lightData;
    if (!light) {
        light = ref->GetLightData();
        if (!light) {
            return;
        }
    }
    if ((light->flags & 1) || !light->light) {
        return;
    }
    uint8_t type = ref->baseForm->formType;
    if (type == 0x1f) {
        return;
    }
    if (type == 0x22) {
        if (abVal) {
            ref->flags |= 4;
            TESObjectREFR_SetRefPersists(ref, true);
        } else {
            ref->flags &= ~4u;
        }
    } else {
        if (abVal) {
            ref->flags |= 0x10000;
            TESObjectREFR_SetRefPersists(ref, true);
        } else {
            ref->flags &= ~0x10000u;
        }
    }
}
}   // namespace ns_TESObjectREFR_SetFullLODRef

// @f4 0x1403f3c90  shared/tesforms/world/TESObjectREFR.cpp:4887
namespace ns_TESObjectREFR_GetDangerous {
// TESObjectREFR_GetDangerous: calls virtual function 32 of the object held at +0xE0.
// src: reasoned (name unknown)
class TESBoundObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();  // 100
};

struct TESObjectREFR {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t mLock;  // 60
    uint64_t pSinksA_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pPendingRegistersA_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t pPendingUnregistersA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    TESBoundObject* inner;  // E0

    void TESObjectREFR_GetDangerous();
};

void TESObjectREFR::TESObjectREFR_GetDangerous()
{
    inner->Unk20();
}
}   // namespace ns_TESObjectREFR_GetDangerous

// @f4 0x1403f3cb0  shared/tesforms/world/TESObjectREFR.cpp:4894
namespace ns_TESObjectREFR_GetObstacle {
// The base object a reference places; only the obstacle query is used here.
class TESBoundObject {
public:
    virtual void FormSlot00();
    virtual void FormSlot01();
    virtual void FormSlot02();
    virtual void FormSlot03();
    virtual void FormSlot04();
    virtual void FormSlot05();
    virtual void FormSlot06();
    virtual void FormSlot07();
    virtual void FormSlot08();
    virtual void FormSlot09();
    virtual void FormSlot10();
    virtual void FormSlot11();
    virtual void FormSlot12();
    virtual void FormSlot13();
    virtual void FormSlot14();
    virtual void FormSlot15();
    virtual void FormSlot16();
    virtual void FormSlot17();
    virtual void FormSlot18();
    virtual void FormSlot19();
    virtual void FormSlot20();
    virtual void FormSlot21();
    virtual void FormSlot22();
    virtual void FormSlot23();
    virtual void FormSlot24();
    virtual void FormSlot25();
    virtual void FormSlot26();
    virtual void FormSlot27();
    virtual void FormSlot28();
    virtual void FormSlot29();
    virtual void FormSlot30();
    virtual void FormSlot31();
    virtual void FormSlot32();
    virtual void FormSlot33();
    virtual bool GetObstacle() const;
};

// A placed reference.
class TESObjectREFR {
public:
    virtual bool GetObstacle() const;

    bool IsObstacle() const { return ((iFormFlags >> 25) & 1) != 0; }

    uint8_t formHeader[0x10 - 8];
    uint32_t iFormFlags;
    uint8_t referenceState[0xe0 - 0x14];
    TESBoundObject* pObjectReference;
};

// src: PC_PDB_2019 0x1403f3cb0
bool TESObjectREFR::GetObstacle() const
{
    bool bObstacle = true;
    if (!IsObstacle())
    {
        if (!pObjectReference || !pObjectReference->GetObstacle())
            bObstacle = false;
    }
    return bObstacle;
}
}   // namespace ns_TESObjectREFR_GetObstacle

// @f4 0x1403f3ff0  shared/tesforms/world/TESObjectREFR.cpp:15668
namespace ns_TESObjectREFR_GetSequencer {
// Returns the value (+0x18) of the reference's extra data of type 0x8d (ExtraDataList at +0x100, looked up under its
// lock by BaseExtraList_GetExtraData), or null when there is none. Real names unknown.

// src: modding community (BSReadWriteLock)
struct LocalBSReadWriteLock
{
    uint32_t writerThread;   // 00
    uint32_t lockCount;      // 04
};

void BSReadWriteLock_LockForRead(LocalBSReadWriteLock* lock) throw();   // BSReadWriteLock::LockForWrite
void BSReadWriteLock_UnlockRead(LocalBSReadWriteLock* lock) throw();   // BSReadWriteLock::UnlockWrite

// src: modding community (BSAutoWriteLock)
struct LocalBSAutoWriteLock
{
    LocalBSAutoWriteLock(LocalBSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LocalBSAutoWriteLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    LocalBSReadWriteLock* lock;
};

struct BSExtraData
{
    char unk00[0x18];
    void* value;   // 18
};

// src: modding community (BaseExtraList: the extra data chain)
struct LocalBaseExtraList
{
    BSExtraData* BaseExtraList_GetExtraData(uint8_t type) const throw();   // GetByType

    void* head;   // 00
};

// src: modding community (ExtraDataList)
struct LocalExtraDataList
{
    BSExtraData* GetByType(uint8_t type)
    {
        LocalBSAutoWriteLock locker(&lock);
        return list.BaseExtraList_GetExtraData(type);
    }

    void* vtable;                        // 00
    LocalBaseExtraList list;         // 08
    char unk10[0x20 - 0x10];
    LocalBSReadWriteLock lock;       // 20
};

struct Reference
{
    void* GetExtraValue();

    char unk000[0x100];
    LocalExtraDataList* extraList;   // 100
};

void* Reference::GetExtraValue()
{
    BSExtraData* extra = extraList->GetByType(0x8d);
    if (extra)
        return extra->value;
    return 0;
}
}   // namespace ns_TESObjectREFR_GetSequencer

// @f4 0x1403f4050  shared/tesforms/world/TESObjectREFR.cpp:5494
namespace ns_TESObjectREFR_IsWater {
// src: slot order of the TESForm vtable (IsBoundObject, IsObject, IsMagicItem, IsWater, IsReference x2);
// only the slots this file needs are named, the earlier ones keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual bool IsBoundObject() const;  // 46
    virtual bool IsObject() const;       // 47
    virtual bool IsMagicItem() const;    // 48
    virtual bool IsWater() const;        // 49
};

class TESObjectREFR
{
public:
    bool IsWater() const;

    char m_pad[0xe0];
    TESBoundObject* objectReference;  // E0 (data.objectReference)
};

// src: TESForm vtable slot order; TESObjectACTI's override tests its water type.
// A reference counts as water when its base object does.
bool TESObjectREFR::IsWater() const
{
    if (objectReference)
        return objectReference->IsWater();
    return false;
}
}   // namespace ns_TESObjectREFR_IsWater

// @f4 0x1403f4070  shared/tesforms/world/TESObjectREFR.cpp:5500
namespace ns_TESObjectREFR_IsSpline {
class TESBoundObject;
struct TESObjectREFR
{
    uint8_t unk00[0xe0];
    TESBoundObject* data_pObjectReference;
};

struct SubTargetStruct
{
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" bool TESObjectREFR_IsSpline(const TESObjectREFR* self)
{
    SubTargetStruct* target = (SubTargetStruct*)self->data_pObjectReference;
    if (target != nullptr)
    {
        if (target->unk1a == 0x35)
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_TESObjectREFR_IsSpline

// @f4 0x1403f4090  shared/tesforms/world/TESObjectREFR.cpp:16446
namespace ns_TESObjectREFR_IsCurrentRecipient {
typedef uint64_t (*MemberCallback1403f4090_c)();
class TESForm {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t TESObjectREFR_IsCurrentRecipient(uint64_t self)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t callResult121 = (*reinterpret_cast<const MemberCallback1403f4090_c*>(value61 + 0x188))();
    if (!(static_cast<uint8_t>(callResult121) != 0)) {
        const uint64_t value221 = *reinterpret_cast<const uint64_t*>(self + 0xe0);
        if (!(value221 == 0)) {
            const uint8_t value341 = *reinterpret_cast<const uint8_t*>(value221 + 0x1a);
            if (!(((static_cast<uint32_t>(value341) + 0xffffffdcu) & 0xfffffffdu) != 0)) {
                const uint64_t value491 = *reinterpret_cast<const uint64_t*>(value221);
                return reinterpret_cast<TESForm*>(value221)->Invoke((static_cast<uint32_t>(value341) + 0xffffffdcu));
            } else {
                return callResult121;
            }
        } else {
            return callResult121;
        }
    } else {
        return callResult121;
    }
}
}   // namespace ns_TESObjectREFR_IsCurrentRecipient

// @f4 0x1403f40e0  shared/tesforms/world/TESObjectREFR.cpp:5508
namespace ns_TESObjectREFR_IsProceduralWater {
class TESObjectREFR;
struct Type1_e0;

class TESObjectREFR
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual unsigned char V49();
	char pad08[0xd8];
	Type1_e0* data_pObjectReference;
public:
    unsigned char IsProceduralWater();
};

struct Type1_e0
{
	char pad00[0x140];
	unsigned short u140;
};

unsigned char TESObjectREFR::IsProceduralWater()
{
	unsigned char r0 = V49();
	if ((unsigned char)r0)
	{
	return (unsigned char)((data_pObjectReference->u140 >> 2) & 1);
	}
	return 0;
}
}   // namespace ns_TESObjectREFR_IsProceduralWater

// @f4 0x1403f4120  shared/tesforms/world/TESObjectREFR.cpp:5521
namespace ns_TESObjectREFR_IsLODWater {
class TESObjectREFR;
struct Type1_e0;

class TESObjectREFR
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual unsigned char V49();
	char pad08[0xd8];
	Type1_e0* data_pObjectReference;
public:
    unsigned char IsLODWater();
};

struct Type1_e0
{
	char pad00[0x140];
	unsigned short u140;
};

unsigned char TESObjectREFR::IsLODWater()
{
	unsigned char r0 = V49();
	if ((unsigned char)r0)
	{
	return (unsigned char)((data_pObjectReference->u140 >> 3) & 1);
	}
	return 0;
}
}   // namespace ns_TESObjectREFR_IsLODWater

// @f4 0x1403f4160  shared/tesforms/world/TESObjectREFR.cpp:16096
namespace ns_TESObjectREFR_IsDecalRef {
class TESForm
{
public:
	uint8_t unk00[0x1A];
	uint8_t formType;  // 1A
};

class BGSTextureSet : public TESForm
{
};

class BGSProjectile : public TESForm
{
public:
	uint8_t unk1B[0x130 - 0x1B];
	BGSTextureSet* decalData;  // 130
};

template <class T, uint8_t TYPE>
inline const T* FormCast(const TESForm* a_form)
{
	return (a_form && a_form->formType == TYPE) ? static_cast<const T*>(a_form) : 0;
}

class TESObjectREFR
{
public:
	bool IsDecalRef() const;

	uint8_t unk00[0xE0];
	TESForm* baseObject;  // E0
};

// src: PC_PDB_2019 0x1403f4160
bool TESObjectREFR::IsDecalRef() const
{
	const void* decal = FormCast<BGSTextureSet, 9>(baseObject);
	if (!decal) {
		const BGSProjectile* projectile = FormCast<BGSProjectile, 0x33>(baseObject);
		decal = projectile ? projectile->decalData : 0;
	}
	return decal != 0;
}
}   // namespace ns_TESObjectREFR_IsDecalRef

// @f4 0x1403f41a0  shared/tesforms/world/TESObjectREFR.cpp:16104
namespace ns_TESObjectREFR_GetDecalTextureSet {
class BGSTextureSet;
struct Target
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
    uint8_t unknown01b[0x115];
    void* unknown130;
};

struct TESObjectREFR
{
    uint8_t unknown000[0xe0];
    Target* data_pObjectReference;
    void* GetDecalTextureSet();
};

void* TESObjectREFR::GetDecalTextureSet()
{
    if (data_pObjectReference != NULL && data_pObjectReference->unknown01a == 9)
        return data_pObjectReference;
    if (data_pObjectReference != NULL && data_pObjectReference->unknown01a == 0x33)
        return data_pObjectReference->unknown130;
    return NULL;
}
}   // namespace ns_TESObjectREFR_GetDecalTextureSet

// @f4 0x1403f41d0  shared/tesforms/world/TESObjectREFR.cpp:16113
namespace ns_TESObjectREFR_UpdateDecal {
extern "C" void BGSDecalGroup_RemoveAllDecals(void* self);
extern "C" void ExtraDataList_SetDecalGroup(void* self, int value);
extern "C" void TESObjectREFR_ApplyDecal(void* self);

class ExtraDataList;
struct TESObjectREFR {
    void** vtable;
    uint8_t unk08[0xf8];
    ExtraDataList* spExtraList;
};

extern "C" void TESObjectREFR_UpdateDecal(TESObjectREFR* self)
{
    void* result = reinterpret_cast<void*(*)(TESObjectREFR*)>(self->vtable[0x618 / 8])(self);
    if (result != nullptr) {
        BGSDecalGroup_RemoveAllDecals(result);
        ExtraDataList_SetDecalGroup(self->spExtraList, 0);
    }
    TESObjectREFR_ApplyDecal(self);
}
}   // namespace ns_TESObjectREFR_UpdateDecal

// @f4 0x1403f4210  shared/tesforms/world/TESObjectREFR.cpp:16120
namespace ns_TESObjectREFR_RemoveDecal {
extern "C" void BGSDecalGroup_RemoveAllDecals(void* self);
extern "C" void ExtraDataList_SetDecalGroup(void* self, uint32_t value);

struct Vtbl_1403f4210 {
    uint8_t unk00[0x618];
    void* (__fastcall* fn618)(void* self);
};

class ExtraDataList;
struct TESObjectREFR {
    Vtbl_1403f4210* vtable;
    uint8_t unk08[0xF8];
    ExtraDataList* spExtraList;
};

extern "C" void TESObjectREFR_RemoveDecal(TESObjectREFR* self)
{
    void* result = self->vtable->fn618(self);
    if (result != nullptr) {
        BGSDecalGroup_RemoveAllDecals(result);
        ExtraDataList_SetDecalGroup(self->spExtraList, 0);
    }
}
}   // namespace ns_TESObjectREFR_RemoveDecal

// @f4 0x1403f4a10  shared/tesforms/world/TESObjectREFR.cpp:15302
namespace ns_TESObjectREFR_GetOnLocalMap {
class TESBoundObject
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual bool Check();
};

class TESObjectREFR
{
public:
    bool TESObjectREFR_GetOnLocalMap();

    char pad[0x10];
    uint32_t iFormFlags;             // 0x10
    char pad14[0xe0 - 0x14];
    TESBoundObject* target;   // 0xe0
};

bool TESObjectREFR::TESObjectREFR_GetOnLocalMap()
{
    if ((uint8_t)(~(iFormFlags >> 9) & 1)) {
        if (target->Check())
            return true;
    }
    return false;
}
}   // namespace ns_TESObjectREFR_GetOnLocalMap

// @f4 0x1403f4a50  shared/tesforms/world/TESObjectREFR.cpp:15310
namespace ns_TESObjectREFR_SetOnLocalMap {
// Shows or hides the reference on the local map, through TESForm's version, for activators, statics, static
// collections and trees only.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 TESForms.h (ENUM_FORM_ID values)
enum ENUM_FORM_ID
{
    kACTI = 0x1B,
    kSTAT = 0x24,
    kSCOL = 0x25,
    kTREE = 0x28
};

// src: RTTI (TESForm), members after CommonLibF4 TESForms.h
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(formType); }   // src: CommonLibF4 TESForms.h
    void TESForm_SetOnLocalMap(bool value);   // TESForm::SetOnLocalMap (src: CommonLibF4 TESForms.h, TESForm slot 26)

    TESFileArray* sourceFiles;          // 08 (TESFileContainer)
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1A (ENUM_FORM_ID)
};

class TESBoundObject : public TESForm
{
};

// src: RTTI (TESObjectREFR; TESForm first), objectReference after CommonLibF4 TESObjectREFRs.h (OBJ_REFR at +C0)
class TESObjectREFR : public TESForm
{
public:
    void SetOnLocalMap(bool value);   // src: CommonLibF4 TESForms.h (TESForm slot 26; vtable from the f4decomp symbol map)

    unsigned char unknown020[0xC0];
    TESBoundObject* objectReference;   // 0E0
};

void TESObjectREFR::SetOnLocalMap(bool abShown)
{
    switch (objectReference->GetFormType())
    {
    case kACTI:
    case kSTAT:
    case kSCOL:
    case kTREE:
        TESForm_SetOnLocalMap(abShown);
        break;
    }
}
}   // namespace ns_TESObjectREFR_SetOnLocalMap

// @f4 0x1403f4a80  shared/tesforms/world/TESObjectREFR.cpp:15318
namespace ns_TESObjectREFR_GetInaccessible {
// Stand-in for the object this->info points at; only the byte at +0x1A is read.
// src: reasoned (staging file, no RTTI available)
struct TESBoundObject {
    uint8_t  unknown_00[0x1A];
    uint8_t  cFormType;   // +0x1A, compared against 0x20
};

// Stand-in owner of TESObjectREFR_GetInaccessible.  src: reasoned (staging file, no RTTI available)
class TESObjectREFR {
public:
    uint8_t   unknown_00[0x10];
    uint32_t  iFormFlags;      // +0x10, bit 0x100 tested
    uint8_t   unknown_14[0xCC];
    TESBoundObject* data_pObjectReference;              // +0xE0

    bool TESObjectREFR_GetInaccessible();
};

bool TESObjectREFR::TESObjectREFR_GetInaccessible()
{
    TESBoundObject* p = data_pObjectReference;
    bool result = false;
    if (p->cFormType == 0x20) {
        if ((iFormFlags & 0x100u) != 0) {
            result = true;
        }
    }
    return result;
}
}   // namespace ns_TESObjectREFR_GetInaccessible

// @f4 0x1403f4ab0  shared/tesforms/world/TESObjectREFR.cpp:15334
namespace ns_TESObjectREFR_SetInaccessible {
// src: reasoned
struct TESBoundObject
{
    uint8_t unk00[0x1A];
    uint8_t formType; // 0x1A
};

// src: reasoned
struct TESObjectREFR
{
    void TESObjectREFR_SetInaccessible(bool set);

    uint8_t         unk000[0x10];
    uint32_t        iFormFlags; // 0x10
    uint8_t         unk014[0xCC];
    TESBoundObject* data_pObjectReference;  // 0xE0
};

// For form type 0x20, sets or clears flag 0x100.
void TESObjectREFR::TESObjectREFR_SetInaccessible(bool abVal)
{
    if (data_pObjectReference->formType == 0x20)
    {
        if (abVal)
            iFormFlags |= 0x100;
        else
            iFormFlags &= ~0x100;
    }
}
}   // namespace ns_TESObjectREFR_SetInaccessible

// @f4 0x1403f4ae0  shared/tesforms/world/TESObjectREFR.cpp:15343
namespace ns_TESObjectREFR_GetIsHiddenDoor {
struct TESBoundObject
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

// Reasoned: whether the base form is of type 0x20 and flag 0x40 (0x10) is set.
struct TESObjectREFR
{
    bool TESObjectREFR_GetIsHiddenDoor() const;

    uint8_t             unk00[0x10];
    uint32_t            iFormFlags; // 0x10
    uint8_t             unk14[0xcc];
    TESBoundObject* data_pObjectReference;  // 0xe0
};

bool TESObjectREFR::TESObjectREFR_GetIsHiddenDoor() const
{
    bool result = false;
    if (data_pObjectReference->formType == 0x20)
    {
        if (iFormFlags & 0x40)
            result = true;
    }
    return result;
}
}   // namespace ns_TESObjectREFR_GetIsHiddenDoor

// @f4 0x1403f4b10  shared/tesforms/world/TESObjectREFR.cpp:15359
uint64_t TESObjectREFR_SetIsHiddenDoor(uint64_t self, uint64_t abVal)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0xe0);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
    if (!(value2 != 0x20)) {
        if (!(static_cast<uint8_t>(abVal) == 0)) {
            *reinterpret_cast<uint32_t*>(self + 0x10) = (*reinterpret_cast<const uint32_t*>(self + 0x10) | 0x40);
            return value1;
        }
        *reinterpret_cast<uint32_t*>(self + 0x10) = (*reinterpret_cast<const uint32_t*>(self + 0x10) & 0xffffffbfu);
        return value1;
    }
    return value1;
}

// @f4 0x1403f4b40  shared/tesforms/world/TESObjectREFR.cpp:15369
namespace ns_TESObjectREFR_GetIgnoredBySandbox {
// TESObjectREFR_GetIgnoredBySandbox: TESObjectREFR, virtual function slot 39 (IgnoredBySandbox): true when the
// base object is ignored by sandboxing or the reference carries the ignored-by-sandbox extra
// data.

class ExtraDataList;

bool ContainsIgnoredBySandboxExtraData(const ExtraDataList* a_list);

class TESBoundObject
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual bool IsIgnoredBySandbox();
};

class TESObjectREFR
{
public:
    bool TESObjectREFR_GetIgnoredBySandbox();

    unsigned char pad000[0xe0];
    TESBoundObject* baseObject;
    unsigned char pad0e8[0x18];
    ExtraDataList* extraList;
};

bool TESObjectREFR::TESObjectREFR_GetIgnoredBySandbox()
{
    return baseObject->IsIgnoredBySandbox() || ContainsIgnoredBySandboxExtraData(extraList);
}
}   // namespace ns_TESObjectREFR_GetIgnoredBySandbox

// @f4 0x1403f4bb0  shared/tesforms/world/TESObjectREFR.cpp:20590
namespace ns_TESObjectREFR_GetCanHaveOwner {
// src: PC_PDB_2019 0x1403f4bb0 (declaration types; members are read and written at byte offsets)

class TESForm1403f4bb0 {
public:
    enum FormType {
        kTXST = 0x09,    // texture set (decal)
        kDOOR = 0x20,
        kTREE = 0x28,
    };

    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A

    FormType GetFormType() const { return static_cast<FormType>(formType); }
};

class TESBoundObject : public TESForm1403f4bb0 {
};

class TESObjectDOOR : public TESBoundObject {
public:
    bool IsRandomDoor();
};

class TESObjectREFR {
public:
    bool GetCanHaveOwner() const;

    uint8_t unk000[0xe0];
    TESBoundObject* objectReference;  // E0: base object

    TESBoundObject* GetObjectReference() const { return objectReference; }
};

bool TESObjectREFR::GetCanHaveOwner() const
{
    bool result = true;
    TESBoundObject* base = GetObjectReference();
    switch (base->GetFormType()) {
    case TESForm1403f4bb0::kTXST:
    case TESForm1403f4bb0::kTREE:
        result = false;
        break;
    case TESForm1403f4bb0::kDOOR:
        result = !static_cast<TESObjectDOOR*>(base)->IsRandomDoor();
        break;
    }
    return result;
}
}   // namespace ns_TESObjectREFR_GetCanHaveOwner

// @f4 0x1403f4c10  shared/tesforms/world/TESObjectREFR.cpp:4997
namespace ns_TESObjectREFR_SetTargeted {
class TESFileArray;
void TESObjectREFR_SetTargeted(TESForm* form, bool abVal)
{
    const uint32_t mask = 1u << 18;
    if (abVal)
        form->iFormFlags |= mask;
    else
        form->iFormFlags &= ~mask;
}
}   // namespace ns_TESObjectREFR_SetTargeted

// @f4 0x1403f4c30  shared/tesforms/world/TESObjectREFR.cpp:5004
namespace ns_TESObjectREFR_GetBypassHavokSettleOnLoad {
struct TESObjectREFR
{
    uint32_t TESObjectREFR_GetBypassHavokSettleOnLoad() const;

    uint8_t unk00[0x10];
    uint32_t unkBits : 29; // 0x10
    uint32_t flag : 1;    // bit 29
};

// Returns flag bit 29.
uint32_t TESObjectREFR::TESObjectREFR_GetBypassHavokSettleOnLoad() const
{
    return flag;
}
}   // namespace ns_TESObjectREFR_GetBypassHavokSettleOnLoad

// @f4 0x1403f4c40  shared/tesforms/world/TESObjectREFR.cpp:5013
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask20000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x20000000;
    } else {
        fields[4] &= ~0x20000000;
    }
}

// @f4 0x1403f4c60  shared/tesforms/world/TESObjectREFR.cpp:5021
namespace ns_TESObjectREFR_MustBeVisibleDistant {
struct TESBoundObject
{
    bool IsFlag() const { return flag ? true : false; }
    uint8_t  unk00[0x10];
    uint32_t unkLow : 15;
    uint32_t flag   : 1;
    uint32_t unkHigh : 16;
};

// Reasoned: whether the base form (0xe0) has flag bit 15 (0x10).
struct TESObjectREFR
{
    bool TESObjectREFR_MustBeVisibleDistant() const;

    uint8_t             unk00[0xe0];
    TESBoundObject* form; // 0xe0
};

bool TESObjectREFR::TESObjectREFR_MustBeVisibleDistant() const
{
    bool result = false;
    if (form)
    {
        if (form->IsFlag())
            result = true;
    }
    return result;
}
}   // namespace ns_TESObjectREFR_MustBeVisibleDistant

// @f4 0x1403f4c90  shared/tesforms/world/TESObjectREFR.cpp:5034
namespace ns_TESObjectREFR_GetVisibleDistant {
struct TESObjectREFR;
struct TESBoundObject;

struct TESObjectREFR
{
	char pad00[0x10];
	unsigned int iFormFlags;
	char pad14[0xcc];
	TESBoundObject* data_pObjectReference;
    unsigned char GetVisibleDistant();
};

struct TESBoundObject
{
	char pad00[0x10];
	unsigned int iFormFlags;
};

unsigned char TESObjectREFR::GetVisibleDistant()
{
	if ((iFormFlags & 0x8000))
	{
	return 1;
	}
	TESBoundObject* pe02 = data_pObjectReference;
	if (pe02)
	{
	unsigned int v1 = pe02->iFormFlags >> 0xf;
	if (((unsigned char)(v1) & 1))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_TESObjectREFR_GetVisibleDistant

// @f4 0x1403f4cc0  shared/tesforms/world/TESObjectREFR.cpp:5049
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask8000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x8000;
    } else {
        fields[4] &= ~0x8000;
    }
}

// @f4 0x1403f4ce0  shared/tesforms/world/TESObjectREFR.cpp:5056
namespace ns_TESObjectREFR_GetMinUseDoor {
struct TESObjectREFR;
struct Type1_e0;

struct TESObjectREFR
{
	char pad00[0x10];
	unsigned int iFormFlags;
	char pad14[0xcc];
	Type1_e0* data_pObjectReference;
    unsigned char GetMinUseDoor();
};

struct Type1_e0
{
	char pad00[0x1a];
	unsigned char u1a;
	char pad1b[0x115];
	unsigned char u130;
};

unsigned char TESObjectREFR::GetMinUseDoor()
{
	Type1_e0* pe02 = data_pObjectReference;
	if (pe02->u1a == 0x20)
	{
	unsigned int v1 = iFormFlags >> 2;
	if (((unsigned char)(v1) & 1) || (pe02->u130 & 8))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_TESObjectREFR_GetMinUseDoor

// @f4 0x1403f4d10  shared/tesforms/world/TESObjectREFR.cpp:5064
namespace ns_TESObjectREFR_HasTemp3D {
// src: RTTI
class TESObjectREFR {
public:
    bool HasTemp3D();

    uint8_t pad00[0x10];
    uint32_t flags;
};

// Bit 19 of the flags at +0x10.  src: modding community (Buffout 4 PDB)
bool TESObjectREFR::HasTemp3D()
{
    return ((flags >> 19) & 1) ? true : false;
}
}   // namespace ns_TESObjectREFR_HasTemp3D

// @f4 0x1403f4d20  shared/tesforms/world/TESObjectREFR.cpp:5076
extern "C" void TESObjectREFR_SetHasTemp3D(void* rcx, uint8_t r8)
{
    uint32_t* target = (uint32_t*)((uint8_t*)rcx + 0x10);

    if (r8 != 0)
    {
        *target |= 0x80000;
    }
    else
    {
        *target &= 0xfff7ffff;
    }
}

// @f4 0x1403f4d40  shared/tesforms/world/TESObjectREFR.cpp:15432
namespace ns_TESObjectREFR_IsCellLoaded {
// name: callers: inventory item / fire weapon natives

extern void* tes_2;

bool TES_IsCellLoaded(void* manager, void* object, bool flag);

// src: reasoned name (forwards an object to the manager when present)
bool ForwardObjectToGlobalManager_1403f4d40(void* self)
{
    void* object = *(void**)((char*)self + 0xb8);
    if (!object)
        return false;
    return TES_IsCellLoaded(tes_2, object, false);
}
}   // namespace ns_TESObjectREFR_IsCellLoaded

// @f4 0x1403f4d70  shared/tesforms/world/TESObjectREFR.cpp:15441
namespace ns_TESObjectREFR_IsCellAttached {
struct TESObjectREFR_IsCellAttached_Manager;
struct TESObjectREFR_IsCellAttached_Item;
extern TESObjectREFR_IsCellAttached_Manager* tes_2;
bool TES_IsCellLoaded(TESObjectREFR_IsCellAttached_Manager* manager, TESObjectREFR_IsCellAttached_Item* item, bool flag);

// Reasoned: asks the manager about the item at 0xb8, false without one.
struct TESObjectREFR
{
    bool TESObjectREFR_IsCellAttached() const;

    uint8_t             unk00[0xb8];
    TESObjectREFR_IsCellAttached_Item* pParentCell; // 0xb8
};

bool TESObjectREFR::TESObjectREFR_IsCellAttached() const
{
    if (!pParentCell)
        return false;
    return TES_IsCellLoaded(tes_2, pParentCell, true);
}
}   // namespace ns_TESObjectREFR_IsCellAttached

// @f4 0x1403f4da0  shared/tesforms/world/TESObjectREFR.cpp:5580
uint8_t TESObjectREFR_GetRefPersists(const BGSMovableStatic* object)
{
    return (static_cast<uint8_t>(object->formFlags >> 10) & 1) != 0;
}

// @f4 0x1403f4db0  shared/tesforms/world/TESObjectREFR.cpp:5587
namespace ns_TESObjectREFR_GetPersistFlagValue {
uint8_t TESObjectREFR_GetPersistFlagValue(const BGSMovableStatic* object)
{
    return (static_cast<uint8_t>(object->formFlags >> 10) & 1) != 0;
}
}   // namespace ns_TESObjectREFR_GetPersistFlagValue

// @f4 0x1403f4dc0  shared/tesforms/world/TESObjectREFR.cpp:5593
namespace ns_TESObjectREFR_GetTemporarilyPersistent {
struct TESObjectREFR {
    uint8_t pad0[0x10];
    uint32_t iFormFlags;
    uint32_t iFormID;
    int8_t flags2;
    bool GetTemporarilyPersistent() const;
};

static inline bool TestBit32(uint32_t val)
{
    return 1 & (val >> 10);
}

static inline bool TestBit8(uint64_t val)
{
    return (val >> 6) & 1;
}

bool TESObjectREFR::GetTemporarilyPersistent() const
{
    auto t1 = flags2;
    return TestBit32((&iFormFlags)[0]) && !TestBit8((t1));
}
}   // namespace ns_TESObjectREFR_GetTemporarilyPersistent

// @f4 0x1403f4df0  shared/tesforms/world/TESObjectREFR.cpp:5603
namespace ns_TESObjectREFR_GetPermanentlyPersistent {
struct TESObjectREFR
{
	char pad00[0x18];
	unsigned char ucLow : 6;
	unsigned char ucField : 1;
    bool GetPermanentlyPersistent() const;
};

bool TESObjectREFR::GetPermanentlyPersistent() const
{
	return ucField;
}
}   // namespace ns_TESObjectREFR_GetPermanentlyPersistent

// @f4 0x1403f4e00  shared/tesforms/world/TESObjectREFR.cpp:5616
namespace ns_TESObjectREFR_SetRefPersists {
struct TESWorldSpace;
struct TESObjectREFR;
struct TESObjectCELL;

typedef void (*VirtualFunction)();

struct TESObjectREFR
{
    const VirtualFunction* vtable;

    TESObjectCELL* GetSaveParentCell() const
    {
        const size_t slot = 0xbe;
        typedef TESObjectCELL* (*GetCell)(const TESObjectREFR*);
        return reinterpret_cast<GetCell>(vtable[slot])(this);
    }

    void SetAltered(bool altered)
    {
        const size_t slot = 0x29;
        typedef void (*SetFlag)(TESObjectREFR*, bool);
        reinterpret_cast<SetFlag>(vtable[slot])(this, altered);
    }
    void SetRefPersists(bool disabled);
};


struct CellReferenceStorage
{
    TESObjectREFR** entries;
    uint32_t capacity;
};

struct CellReferenceArray
{
    CellReferenceStorage storage;
    uint32_t count;
};

struct CellWaterSet
{
    const VirtualFunction* allocatorVtable;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    const void* sentinel;
    void* entries;
    uint64_t allocatorState;
};

class TESFileArray;
struct TESObjectCELL
{
    const VirtualFunction* vtable;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    const VirtualFunction* fullNameVtable;
    const char* fullName;
    BSSpinLock grassCreateLock;
    BSSpinLock grassTaskLock;
    uint16_t cellFlags;
    uint16_t cellGameFlags;
    uint8_t cellState;
    bool autoWaterLoaded;
    bool cellDetached;
    ExtraDataList* extraData;
    INTERIOR_DATA* cellData;
    TESObjectLAND* land;
    float waterHeight;
    NavMeshArray* navMeshes;
    CellReferenceArray references;
    void* autoWater;
    CellWaterSet waterUpdates;
    BSSpinLock cellLock;
    TESWorldSpace* worldSpace;

    bool IsInterior() const { return (cellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? nullptr : worldSpace; }
};

void TESForm_SetPersistentFlag(TESObjectREFR* reference, bool disabled);
bool TESObjectCELL_GetPersistentCell(const TESObjectCELL* cell);
void TESWorldSpace_AddPersistentRef(TESWorldSpace* world, TESObjectREFR* reference);
void TESWorldSpace_RemovePersistentRef(TESWorldSpace* world, TESObjectREFR* reference);

void TESObjectREFR::SetRefPersists(bool abVal)
{
    const TESObjectCELL* cell = GetSaveParentCell();
    TESForm_SetPersistentFlag(this, abVal);
    if (abVal)
    {
        if (cell && !cell->IsInterior() && !TESObjectCELL_GetPersistentCell(cell))
        {
            return TESWorldSpace_AddPersistentRef(cell->GetWorldSpace(), this);
        }
    }
    else if (cell && TESObjectCELL_GetPersistentCell(cell))
    {
        TESWorldSpace_RemovePersistentRef(cell->GetWorldSpace(), this);
        SetAltered(true);
    }
}
}   // namespace ns_TESObjectREFR_SetRefPersists

// @f4 0x1403f4ee0  shared/tesforms/world/TESObjectREFR.cpp:5087
namespace ns_TESObjectREFR_MustRefPersist {
class TESFileArray;
struct TESForm {
  virtual ~TESForm();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void VFunc5();
  virtual void VFunc6();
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
  virtual bool IsPersistentVirtual();
  virtual void VFunc50();
  virtual void VFunc51();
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
  virtual void VFunc74();
  virtual void VFunc75();
  virtual void VFunc76();
  virtual void VFunc77();
  virtual void VFunc78();
  virtual void VFunc79();
  virtual void VFunc80();
  virtual void VFunc81();
  virtual void VFunc82();
  virtual void VFunc83();
  virtual void VFunc84();
  virtual bool VFunc85();
  TESFileArray* sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  unsigned char formTypePad;
  unsigned int formReserved;
};
struct BGSDefaultObjectManager {
  char reserved[0xd8];
  TESForm* defaultA;
  TESForm* defaultB;
};
class BGSInventoryList;
struct TESObjectREFR : TESForm {
  bool MustRefPersist(bool abCheckUserList);
  bool IsPersistent() const { return (formFlags >> 8) & 1; }
  DoorTeleportData* GetTeleport() const;
  void* reservedBases[19];
  TESObjectCELL* pParentCell;
  void* dataHeader[4];
  TESForm* baseForm;
  void* dataTail[1];
  LOADED_REF_DATA* pLoadedData;
  BGSInventoryList* pInventoryList;
  ExtraDataList* spExtraList;
};

BGSDefaultObjectManager* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
bool TESObjectDOOR_IsRandomDoor(const TESForm*);
extern TESForm* FlightAvoidAreaObjDO_pForm;
extern BGSLocation* PersistAllLocation_pForm;

// src: PC_PDB_2019 0x1403f4ee0
bool TESObjectREFR::MustRefPersist(bool abCheckUserList) {
  TESForm* base = baseForm;
  if (base) {
    switch (base->formID) {
      default: {
        unsigned int type = base->formType;
        switch (type) {
          case 0x24:
            if (base == BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->defaultA || base == BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->defaultB) return true;
            break;
          case 0x20:
            if (TESObjectDOOR_IsRandomDoor(base)) return true;
            if (GetTeleport()) return true;
            break;
          case 0x1b:
            if (base->IsPersistentVirtual()) return true;
            break;
          case 9:
            return true;
        }
        break;
      }
      case 4:
      case 5:
      case 6:
      case 0x10:
      case 0x12:
      case 0x15:
      case 0x1f:
      case 0x34:
      case 0x3b:
        return true;
    }
    if (spExtraList->GetLocation()) {
      BGSLocation* persistLoc = PersistAllLocation_pForm;
      if (spExtraList->GetLocation() == persistLoc) return true;
    }
  }
  if (VFunc85()) return true;
  if (FlightAvoidAreaObjDO_pForm == baseForm) return true;
  if (baseForm && baseForm->formType == 0x24 && IsPersistent()) return true;
  return false;
}
}   // namespace ns_TESObjectREFR_MustRefPersist

// @f4 0x1403f5060  shared/tesforms/world/TESObjectREFR.cpp:16522
namespace ns_TESObjectREFR_RemoveParentsFromPersistentChildren {
struct TESObjectREFR;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;
struct NiRefObject;

class ExtraDataList;
struct TESObjectREFR
{
    uint8_t pad0[0x14];
    unsigned int iFormID; // +0x14
    uint8_t pad18[0xe8];
    ExtraDataList* spExtraList_pPtr; // +0x100
    void RemoveParentsFromPersistentChildren();
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned int m10; // +0x10
    uint8_t pad14[0xec];
    void* m100; // +0x100
};

struct Object4
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

struct Object5
{
    uint8_t pad0[0x4];
    float m4; // +0x4
};

struct Object6
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x17];
    unsigned int m30; // +0x30
};

struct Object7
{
    void* m0; // +0x0
};

struct Object8
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object9
{
    virtual void vf0();
    virtual void* vf1();
    unsigned int m8; // +0x8
};

struct Object10
{
    unsigned int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object11
{
    uint8_t pad0[0x10];
    unsigned int m10; // +0x10
    uint8_t pad14[0xec];
    void* m100; // +0x100
};

struct Object12
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* vf1();
    unsigned int m_uiRefCount; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
Object6* ExtraDataList_GetOrCreateMissingIDExtra(void*);
Object5* ExtraDataList_GetActivateData(void*, void*);
void* ExtraDataList_RemoveActivateParent(void*, void*);
void* ExtraDataList_GetActivateRefChildren(void*);
void* BSTArray_Add_ExtraMissingRefIDs(void*, int, float);
void* TESObjectREFR_GetEnableStateChildList(void*);

void TESObjectREFR::RemoveParentsFromPersistentChildren()
{
    Object3* tmp;
    Object11* tmp2;
    void* result;
    Object2* value20;
    Object2* cur;
    void* value3;
    void* result2;
    void* value12;
    void* value10;
    void* value11;
    Object4* value5;
    Object5* result3;
    Object6* result4;
    void* result5;
    void* result6;
    void* value19;
    Object9* sub2;
    void* value16;
    long result7;
    void* result8;
    void* result9;
    Object10* value34;
    Object10* cur2;
    void* result10;
    void* value27;
    void* value25;
    Object6* result11;
    void* value33;
    NiRefObject* sub3;
    void* value30;
    long result12;
    void* result13;
    result = ExtraDataList_GetActivateRefChildren(spExtraList_pPtr);
    value20 = (Object2*)result;
    if (result != 0)
    {
        cur = (Object2*)result;
        Object7* sub;
        Object8* value13;
        do
        {
            if (!(cur->m8 != 0 || cur->m0 != 0))
            {
                goto L_d8;
            }
            value3 = cur->m0;
            tmp = 0;
            result2 = BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(value3, &tmp);
            value12 = cur;
            value13 = (Object8*)tmp;
            if (tmp != 0)
            {
                value10 = cur;
                value11 = tmp;
                if ((((uint8_t)(tmp->m10 >> 10) & 1)) != 0)
                {
                    value5 = (Object4*)tmp;
                    result3 = (Object5*)(ExtraDataList_GetActivateData(tmp->m100, this));
                    if (result3 != 0)
                    {
                        result4 = ExtraDataList_GetOrCreateMissingIDExtra(value5->m100);
                        result5 = BSTArray_Add_ExtraMissingRefIDs(&result4->m18, iFormID, result3->m4);
                    }
                    result6 = ExtraDataList_RemoveActivateParent(value5->m100, this);
                    value10 = result3;
                    value11 = value5;
                }
                value12 = value10;
                value13 = (Object8*)value11;
            }
            sub = (Object7*)((uint8_t*)cur + 8);
            value19 = sub->m0;
            if (value13 != 0)
            {
                sub2 = (Object9*)&value13->m20;
                value16 = sub->m0;
                result7 = _InterlockedExchangeAdd((long*)&sub2->m8, -1);
                if (((result7 - 1) & 0x3ff) == 0)
                {
                    result8 = sub2->vf1();
                }
                value19 = value16;
            }
            cur = (Object2*)value19;
        } while (cur != 0);
        value20 = cur;
    }
    L_d8: ;
    result9 = TESObjectREFR_GetEnableStateChildList(this);
    value34 = (Object10*)result9;
    if (result9 != 0)
    {
        cur2 = (Object10*)result9;
        Object12* value28;
        do
        {
            if (!(cur2->m8 != 0 || cur2->m0 != 0))
            {
                goto L_154;
            }
            tmp2 = 0;
            result10 = BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(cur2, &tmp2);
            value28 = (Object12*)tmp2;
            if (tmp2 != 0)
            {
                value27 = tmp2;
                if ((((uint8_t)(tmp2->m10 >> 10) & 1)) != 0)
                {
                    value25 = tmp2;
                    result11 = ExtraDataList_GetOrCreateMissingIDExtra(tmp2->m100);
                    result11->m30 = iFormID;
                    value27 = value25;
                }
                value28 = (Object12*)value27;
            }
            value33 = cur2->m8;
            if (value28 != 0)
            {
                sub3 = (NiRefObject*)&value28->m20;
                value30 = cur2->m8;
                result12 = _InterlockedExchangeAdd((long*)&sub3->m_uiRefCount, -1);
                if (((result12 - 1) & 0x3ff) == 0)
                {
                    result13 = sub3->vf1();
                }
                value33 = value30;
            }
            cur2 = (Object10*)value33;
        } while (cur2 != 0);
        value34 = cur2;
    }
    L_154: ;
}
}   // namespace ns_TESObjectREFR_RemoveParentsFromPersistentChildren

// @f4 0x1403f51d0  shared/tesforms/world/TESObjectREFR.cpp:5210
namespace ns_TESObjectREFR_IsPromoted {
struct PromotedOwners : BSTArrayHeapAllocator, BSTArrayBase {
};
struct ExtraPromotedRef : BSExtraData {
    PromotedOwners owners;
};
struct ExtraDataList {
    unsigned int refCount;
    BaseExtraList extraData;
    BSReadWriteLock extraRWLock;
};
struct TESObjectREFR {
    char pad0[0x100];
    ExtraDataList* spExtraList;
    bool IsPromoted();
};

extern "C" void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
extern "C" ExtraPromotedRef* BaseExtraList_GetExtraData(BaseExtraList* list, unsigned char type);

struct ReadGuard {
    BSReadWriteLock* pLock;
    explicit ReadGuard(BSReadWriteLock* lock) : pLock(lock) { BSReadWriteLock_LockForRead(pLock); }
    ~ReadGuard() { if (pLock != nullptr) BSReadWriteLock_UnlockRead(pLock); }
};

bool TESObjectREFR::IsPromoted() // src: PDB 1.10.155 TESObjectREFR::IsPromoted
{
    ExtraDataList* extraList = spExtraList;
    ExtraPromotedRef* promoted;
    {
        ReadGuard guard(&extraList->extraRWLock);
        promoted = BaseExtraList_GetExtraData(&extraList->extraData, 0x8C);
    }
    return promoted != nullptr && promoted->owners.size != 0;
}
}   // namespace ns_TESObjectREFR_IsPromoted

// @f4 0x1403f5240  shared/tesforms/world/TESObjectREFR.cpp:5217
class TESObjectREFR;

// src: RTTI and CommonLibF4, TESObjectREFR::GetAllowPromoteToPersistent, slot 0x59.
extern "C" bool TESObjectREFR_GetAllowPromoteToPersistent(const TESObjectREFR*)
{
    return true;
}

// @f4 0x1403f5250  shared/tesforms/world/TESObjectREFR.cpp:5279
namespace ns_TESObjectREFR_IsSelectableRef {

struct TESObjectREFR
{
    uint8_t         unk00[0x10];
    uint32_t        iFormFlags; // 0x10, bits 5 and 14
    uint8_t         unk14[0xcc];
    Form* data_pObjectReference;  // 0xe0
};

// True for a live reference when a target is given, or when its base is not of type 0x28/0x29.
bool TESObjectREFR_IsSelectableRef(TESObjectREFR* apRef, void* aiFilterData)
{
    if (apRef)
    {
        uint32_t f = apRef->iFormFlags;
        if (!((uint8_t)(f >> 5) & 1) && !((uint8_t)(f >> 14) & 1))
        {
            if (aiFilterData)
            {
                return true;
            }
            bool result = true;
            uint32_t type = apRef->data_pObjectReference->formType;
            switch (type)
            {
            case 0x28:
            case 0x29:
                result = false;
                break;
            }
            return result;
        }
    }
    return false;
}
}   // namespace ns_TESObjectREFR_IsSelectableRef

// @f4 0x1403f52a0  shared/tesforms/world/TESObjectREFR.cpp:5224
namespace ns_TESObjectREFR_IsSelectableJailRef {
extern void* pJailMarker;

class TESBoundObject;
struct TESObjectREFR
{
    uint8_t  unk00[0x10];
    uint32_t iFormFlags; // 0x10
    uint8_t  unk14[0xcc];
    TESBoundObject*    data_pObjectReference; // 0xe0
};

// True for a live reference (flag bits 5 and 14 clear) whose 0xe0 field is pJailMarker.
bool TESObjectREFR_IsSelectableJailRef(const TESObjectREFR* apRef)
{
    bool result = false;
    if (apRef)
    {
        uint32_t f = apRef->iFormFlags;
        if (!((uint8_t)(f >> 5) & 1) && !((uint8_t)(f >> 14) & 1))
        {
            if (apRef->data_pObjectReference == pJailMarker)
            {
                result = true;
            }
        }
    }
    return result;
}
}   // namespace ns_TESObjectREFR_IsSelectableJailRef

// @f4 0x1403f52f0  shared/tesforms/world/TESObjectREFR.cpp:5308
namespace ns_TESObjectREFR_IsRefInWorldspace {
struct TESObjectREFR
{
    uint64_t unk00;
    uint64_t SourceFiles;
    uint32_t iFormFlags;
};

void* TESObjectREFR_GetWorldSpace(TESObjectREFR* source, void* target);

bool TESObjectREFR_IsRefInWorldspace(TESObjectREFR* apRef, void* aiFilterData)
{
    bool result = false;
    if (apRef != nullptr)
    {
        uint32_t flags = apRef->iFormFlags;
        if (((uint8_t)(flags >> 5) & 1) == 0 && ((uint8_t)(flags >> 14) & 1) == 0 && aiFilterData != nullptr)
        {
            void* assigned = TESObjectREFR_GetWorldSpace(apRef, aiFilterData);
            if (assigned == aiFilterData)
                result = true;
        }
    }
    return result;
}
}   // namespace ns_TESObjectREFR_IsRefInWorldspace

// @f4 0x1403f5360  shared/tesforms/world/TESObjectREFR.cpp:5325
namespace ns_TESObjectREFR_IsRefInExterior {
// addr: 0x1403f5360
// src: reasoned

struct TESObjectCELL
{
    char unk00[0x40];
    uint8_t flags;   // 40
    char unk41[0xc8 - 0x41];
    void* pWorldSpace;      // c8
};

class TESObjectREFR
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual TESObjectCELL* GetData();   // slot 190

    char unk08[0x10 - 0x08];
    uint32_t iFormFlags;          // 10
    char unk14[0xb8 - 0x14];
    TESObjectCELL* pParentCell;     // b8
};

bool TESObjectREFR_IsRefInExterior(TESObjectREFR* apRef)
{
    if (!apRef || static_cast<bool>((apRef->iFormFlags >> 5) & 1) || static_cast<bool>((apRef->iFormFlags >> 14) & 1))
        return false;

    void* node = 0;
    TESObjectCELL* loaded = apRef->pParentCell;
    if (!loaded)
        loaded = apRef->GetData();
    if (loaded && !(loaded->flags & 1))
        node = loaded->pWorldSpace;

    return node ? true : false;
}
}   // namespace ns_TESObjectREFR_IsRefInExterior

// @f4 0x1403f53d0  shared/tesforms/world/TESObjectREFR.cpp:5343
namespace ns_TESObjectREFR_CanBeActivateParent {
struct TESBoundObject {
    uint8_t unk00[0x1a];
    uint8_t cFormType;
};

struct TESObjectREFR {
    uint8_t unk00[0x10];
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint8_t unk18[0xc8];
    TESBoundObject* data_pObjectReference;
};

struct Other {
    uint8_t unk00[0x14];
    uint32_t unk14;
    uint8_t unk18[0xe8];
    void* unk100;
};

void* ExtraDataList_GetActivateData(void* obj, TESObjectREFR* form);
void ExtraDataList_AddActivateParent(void* obj, TESObjectREFR* form);
bool TESObjectREFR_CheckActivateParentLoop(Other* other);
void ExtraDataList_RemoveActivateParent(void* obj, TESObjectREFR* form);

bool TESObjectREFR_CanBeActivateParent(TESObjectREFR* apRef, Other* aiFilterData)
{
    if (!apRef)
        return false;

    uint32_t flags = apRef->iFormFlags;
    if (((uint8_t)(flags >> 5) & 1) || ((uint8_t)(flags >> 14) & 1))
        return false;

    uint32_t type = apRef->data_pObjectReference->cFormType;
    if (type == 0x28 || type == 0x29)
        return false;

    bool result = false;
    if (aiFilterData) {
        if (apRef->iFormID != aiFilterData->unk14) {
            if (!ExtraDataList_GetActivateData(aiFilterData->unk100, apRef)) {
                ExtraDataList_AddActivateParent(aiFilterData->unk100, apRef);
                if (TESObjectREFR_CheckActivateParentLoop(aiFilterData))
                    result = true;
                ExtraDataList_RemoveActivateParent(aiFilterData->unk100, apRef);
            } else {
                result = true;
            }
        }
    } else {
        result = true;
    }
    return result;
}
}   // namespace ns_TESObjectREFR_CanBeActivateParent

// @f4 0x1403f54c0  shared/tesforms/world/TESObjectREFR.cpp:5389
namespace ns_TESObjectREFR_CanBeEnableParent {

struct TESForm {
    virtual ~TESForm();
    uint8_t formHeader[0x08];
    uint32_t formFlags;
    uint8_t formMid[0x06];
    uint8_t formType;
    uint8_t formTail[0x05];

    bool IsDeleted() const {
        return ((formFlags >> 5) & 1) != 0;
    }

    bool IsDisabled() const {
        return ((formFlags >> 14) & 1) != 0;
    }
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCountAndHandle;

    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&refCountAndHandle, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    uint32_t GetRefCount() const {
        return static_cast<uint32_t>(refCountAndHandle) & 0x3FFu;
    }
};

struct TESObjectREFR : public TESForm, public BSHandleRefObject {
    uint8_t refData[0xE0 - sizeof(TESForm) - sizeof(BSHandleRefObject)];
    TESForm* baseObject;
};

struct ObjectRefHandle;
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ObjectRefHandle* outHandle, TESObjectREFR* ref);
extern "C" ObjectRefHandle* TESObjectREFR_GetEnableStateParent(BGSRefAlias* alias, ObjectRefHandle* outHandle);
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle* handle, TESObjectREFR** outRef);
extern "C" void TESObjectREFR_SetEnableStateParent(BGSRefAlias* alias, const ObjectRefHandle* handle, bool flag);
extern "C" bool TESObjectREFR_CheckEnableParentLoop(BGSRefAlias* alias);

struct ObjectRefHandle {
    uint32_t value;

    ObjectRefHandle() {}

    __forceinline explicit ObjectRefHandle(TESObjectREFR* ref) {
        if (ref && ref->GetRefCount() == 0) {
            value = BSUntypedPointerHandle_21_5_hNull;
        } else {
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(this, ref);
        }
    }
};

template <class T>
class NiPointer {
public:
    T* ptr;

    explicit NiPointer(T* adoptedPtr = nullptr) : ptr(adoptedPtr) {}

    ~NiPointer() {
        if (ptr) {
            ptr->DecRefCount();
        }
    }

    T* Get() const {
        return ptr;
    }
};

// CheckRefMatchesAlias  // src: reasoned
bool TESObjectREFR_CanBeEnableParent(TESObjectREFR* ref, BGSRefAlias* aiFilterData) {
    ObjectRefHandle refHandle;
    refHandle = ObjectRefHandle(ref);

    if (!ref) {
        return false;
    }
    if (ref->IsDeleted()) {
        return false;
    }
    if (ref->IsDisabled()) {
        return false;
    }
    uint32_t baseType = ref->baseObject->formType;
    if (baseType == 0x28 || baseType == 0x29) {
        return false;
    }

    bool matched = false;
    if (aiFilterData) {
        ObjectRefHandle prevHandleBuf;
        ObjectRefHandle* prevHandle = TESObjectREFR_GetEnableStateParent(aiFilterData, &prevHandleBuf);
        TESObjectREFR* spold = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(prevHandle, &spold);

        ObjectRefHandle tempHandle = refHandle;
        TESObjectREFR_SetEnableStateParent(aiFilterData, &tempHandle, false);
        if (TESObjectREFR_CheckEnableParentLoop(aiFilterData)) {
            matched = true;
        }

        NiPointer<TESObjectREFR> prevRef(spold);
        ObjectRefHandle restoreHandle(prevRef.Get());
        TESObjectREFR_SetEnableStateParent(aiFilterData, &restoreHandle, false);
    }

    return matched;
}
}   // namespace ns_TESObjectREFR_CanBeEnableParent

// @f4 0x1403f5710  shared/tesforms/world/TESObjectREFR.cpp:5259
namespace ns_TESObjectREFR_IsInventoriedRef {
class TESBoundObject;

void* TESForm_GetFormComponent_2(TESBoundObject* object, uint32_t type);

class TESObjectREFR
{
public:
    static bool IsInventoriedRef(TESObjectREFR* ref, int64_t context);

    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsTemporaryFlag() const { return (formFlags >> 14) & 1; }

    char pad00[0x10];
    uint32_t formFlags;  // 10
    char pad14[0xE0 - 0x14];
    TESBoundObject* baseObject;  // E0
};

// src: PC_PDB_2019 0x1403f5710
bool TESObjectREFR::IsInventoriedRef(TESObjectREFR* apRef, int64_t context)
{
    bool result = false;
    if (apRef && !apRef->IsDeleted() && !apRef->IsTemporaryFlag() && apRef->baseObject) {
        if (TESForm_GetFormComponent_2(apRef->baseObject, 0x544E4343)) {
            result = true;
        }
    }
    return result;
}
}   // namespace ns_TESObjectREFR_IsInventoriedRef

// @f4 0x1403f5810  shared/tesforms/world/TESObjectREFR.cpp:5534
namespace ns_TESObjectREFR_IsWaterRef {
class TESFileArray;
struct TESBoundObject
{
    void** vtable;
    TESFileArray* SourceFiles_pArray;
    unsigned int formFlags, formID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

struct OBJ_REFR
{
    void* unk00;
    float angleX, angleY, angleZ;
    float positionX, positionY, positionZ;
    TESBoundObject* pObjectReference;
};

class TESObjectCELL;
class TESObjectREFR
{
public:
    void** vtable;
    TESFileArray* SourceFiles_pArray;
    unsigned int iFormFlags;
    unsigned int formID;
    uint64_t sInGameFormFlags, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;

    static bool IsWaterRef(TESObjectREFR* apRef, __int64);
};

// src: PC_PDB_2019 0x1403f5810
bool TESObjectREFR::IsWaterRef(TESObjectREFR* apRef, __int64)
{
    if (apRef != nullptr)
    {
        unsigned int iFormFlags = apRef->iFormFlags;
        unsigned char hasFormFlag20 = (unsigned char)((unsigned int)iFormFlags >> 5) & 1;
        if (hasFormFlag20 == 0)
        {
            unsigned char hasFormFlag4000 = (unsigned char)((unsigned int)iFormFlags >> 14) & 1;
            if (hasFormFlag4000 == 0)
            {
                TESBoundObject* pObjectReference = apRef->data.pObjectReference;
                int formType = pObjectReference->cFormType;
                if (formType != 40 && formType != 41)
                {
                    pObjectReference = apRef->data.pObjectReference;
                    if (pObjectReference != nullptr)
                    {
                        if (pObjectReference->cFormType == 27 &&
                            reinterpret_cast<void* (*)(TESBoundObject*)>(pObjectReference->vtable[75])(
                                pObjectReference) != nullptr)
                            return true;
                    }
                }
            }
        }
    }
    return false;
}
}   // namespace ns_TESObjectREFR_IsWaterRef

// @f4 0x1403f5870  shared/tesforms/world/TESObjectREFR.cpp:5557
namespace ns_TESObjectREFR_IsNotWaterRef {
// Stand-in for a game form: flags at +0x10, form type byte at +0x1a.
struct TESBoundObject
{
	virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19(); virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31(); virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35(); virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39(); virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43(); virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47(); virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51(); virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55(); virtual void Slot56(); virtual void Slot57(); virtual void Slot58(); virtual void Slot59(); virtual void Slot60(); virtual void Slot61(); virtual void Slot62(); virtual void Slot63(); virtual void Slot64(); virtual void Slot65(); virtual void Slot66(); virtual void Slot67(); virtual void Slot68(); virtual void Slot69(); virtual void Slot70(); virtual void Slot71(); virtual void Slot72(); virtual void Slot73(); virtual void Slot74();
	virtual void* Slot75();
	int unk08;
	int unk0c;
	unsigned int iFormFlags;
	int iFormID;
	short sInGameFormFlags;
	unsigned char cFormType;
};

// Stand-in for a placed reference: parent at +0xb8, base form at +0xe0.
class TESObjectCELL;
struct TESObjectREFR
{
	void* vtbl;
	int unk08;
	int unk0c;
	unsigned int iFormFlags;
	int iFormID;
	bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
	void* unk18; void* unk20; void* unk28; void* unk30; void* unk38; void* unk40; void* unk48; void* unk50; void* unk58; void* unk60; void* unk68; void* unk70; void* unk78; void* unk80; void* unk88; void* unk90; void* unk98; void* unka0; void* unka8; void* unkb0;
	TESObjectCELL* pParentCell;
	void* unkc0; void* unkc8; void* unkd0; void* unkd8;
	TESBoundObject* data_pObjectReference;
};

bool TESObjectREFR_IsNotWaterRef(TESObjectREFR* apRef, void* aiFilterData)
{
	if (!apRef || apRef->IsDeleted() || apRef->pParentCell != aiFilterData)
		return false;
	TESBoundObject* base = apRef->data_pObjectReference;
	if (base && base->cFormType == 0x1b && base->Slot75())
		return false;
	return true;
}
}   // namespace ns_TESObjectREFR_IsNotWaterRef

// @f4 0x1403f5910  shared/tesforms/world/TESObjectREFR.cpp:5692
namespace ns_TESObjectREFR_CheckAnimsNeedTransformUpdates {
struct FlagObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t flags;
};

struct TESObjectREFR {
    uint8_t unk00[0x48];
    uint64_t unk48;
    void CheckAnimsNeedTransformUpdates(void* target);
};

extern uint8_t BSXFlags_TagS;

bool IAnimationGraphManagerHolder_HasAnimationGraphManager(void* state);
FlagObject* NiObjectNET_GetOrCreateExtraData_lambda_be24b7a4(void* target, void* data, bool* changed);
FlagObject* BSXFlags_Find(void* target);
void BSVisit_TraverseScenegraphAVObjects_lambda_d871e172(void* target, bool** changed);

void TESObjectREFR::CheckAnimsNeedTransformUpdates(void* arRoot)
{
    bool bfound;

    if (IAnimationGraphManagerHolder_HasAnimationGraphManager(&unk48))
    {
        NiObjectNET_GetOrCreateExtraData_lambda_be24b7a4(arRoot, &BSXFlags_TagS, &bfound)->flags |= 0x100;
        return;
    }

    FlagObject* object = BSXFlags_Find(arRoot);
    if (!object)
        return;

    uint32_t flags = object->flags;
    if ((uint8_t)(flags >> 6) & 1)
    {
        flags |= (1 << 8);
        object->flags = flags;
        return;
    }

    if (!(flags & 1))
        return;

    bfound = false;
    bool* changedPtr = &bfound;
    BSVisit_TraverseScenegraphAVObjects_lambda_d871e172(arRoot, &changedPtr);
    if (bfound)
        object->flags |= 0x100;
}
}   // namespace ns_TESObjectREFR_CheckAnimsNeedTransformUpdates

// @f4 0x1403f59c0  shared/tesforms/world/TESObjectREFR.cpp:5745
namespace ns_TESObjectREFR_HasTimeControllers {
// Source: disassembly of 0x1403f59c0, 0x1404159b0, 0x1400ef770, 0x1400ef790 + pdb_class NiTimeController, NiTFlags,
// NiObjectNET, NiAVObject, NiTransform, NiMatrix3, NiPoint4, NiBound, NiNode, NiTArray, NiTObjectArray, BSGeometry, NiProperty;
// pdb_function names of the NiObject vftable slots 2-39 (read from the exe's NiTimeController vftable); shared NiRefObject.h,
// NiPoint3.h, BSFixedString.h.

class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiTriStrips;
class BSTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;


class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;   // src: PC_PDB_2019 0x141ba4a90 (vftable slot 2)
    virtual NiNode* IsNode();   // src: PC_PDB_2019 0x140037620 (vftable slot 4)
    virtual const NiNode* IsNode() const;   // src: PC_PDB_2019 0x140037630 (vftable slot 3)
    virtual NiSwitchNode* IsSwitchNode();   // src: PC_PDB_2019 0x140037680 (vftable slot 5)
    virtual BSFadeNode* IsFadeNode();   // src: PC_PDB_2019 0x1400375a0 (vftable slot 6)
    virtual BSMultiBoundNode* IsMultiBoundNode();   // src: PC_PDB_2019 0x1400375e0 (vftable slot 7)
    virtual BSGeometry* IsGeometry();   // src: PC_PDB_2019 0x1400375b0 (vftable slot 8)
    virtual NiTriStrips* IsTriStrips();   // src: PC_PDB_2019 0x1400376a0 (vftable slot 9)
    virtual BSTriShape* IsTriShape();   // src: PC_PDB_2019 0x140037690 (vftable slot 10)
    virtual BSDynamicTriShape* IsDynamicTriShape();   // src: PC_PDB_2019 0x140037590 (vftable slot 11)
    virtual BSSegmentedTriShape* IsSegmentedTriShape();   // src: PC_PDB_2019 0x140037660 (vftable slot 12)
    virtual BSSubIndexTriShape* IsSubIndexTriShape();   // src: PC_PDB_2019 0x140037670 (vftable slot 13)
    virtual NiGeometry* IsNiGeometry();   // src: PC_PDB_2019 0x1400375f0 (vftable slot 14)
    virtual NiTriBasedGeom* IsNiTriBasedGeom();   // src: PC_PDB_2019 0x140037600 (vftable slot 15)
    virtual NiTriShape* IsNiTriShape();   // src: PC_PDB_2019 0x140037610 (vftable slot 16)
    virtual NiParticles* IsParticlesGeom();   // src: PC_PDB_2019 0x140037650 (vftable slot 17)
    virtual NiParticleSystem* IsParticleSystem();   // src: PC_PDB_2019 0x140037640 (vftable slot 18)
    virtual BSLines* IsLinesGeom();   // src: PC_PDB_2019 0x1400375d0 (vftable slot 19)
    virtual NiLight* IsLight();   // src: PC_PDB_2019 0x1400375c0 (vftable slot 20)
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();   // src: PC_PDB_2019 0x140037570 (vftable slot 21)
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();   // src: PC_PDB_2019 0x140037550 (vftable slot 22)
    virtual bhkRigidBody* IsBhkRigidBody() const;   // src: PC_PDB_2019 0x140037580 (vftable slot 23)
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();   // src: PC_PDB_2019 0x140037560 (vftable slot 24)
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();   // src: PC_PDB_2019 0x1400376b0 (vftable slot 25)
    virtual NiObject* CreateClone(NiCloningProcess&);   // src: PC_PDB_2019 0x141b94990 (vftable slot 26)
    virtual void LoadBinary(NiStream& kStream);   // src: PC_PDB_2019 0x141ba6580 (vftable slot 27)
    virtual void LinkObject(NiStream& kStream);   // src: PC_PDB_2019 0x141ba6680 (vftable slot 28)
    virtual bool RegisterStreamables(NiStream& kStream);   // src: PC_PDB_2019 0x141ba66e0 (vftable slot 29)
    virtual void SaveBinary(NiStream& kStream);   // src: PC_PDB_2019 0x141ba6730 (vftable slot 30)
    virtual bool IsEqual(NiObject* pkObject);   // src: PC_PDB_2019 0x141ba6840 (vftable slot 31)
    virtual void ProcessClone(NiCloningProcess& kCloning);   // src: PC_PDB_2019 0x141ba6f70 (vftable slot 32)
    virtual unsigned int GetBlockAllocationSize() const;   // src: PC_PDB_2019 0x141b94e70 (vftable slot 33)
    virtual void PostLinkObject(NiStream&);   // src: PC_PDB_2019 0x141b94e80 (vftable slot 34)
    virtual const NiRTTI* GetStreamableRTTI() const;   // src: PC_PDB_2019 0x141b94e90 (vftable slot 35)
    virtual void SetGroup(NiObjectGroup*);   // src: PC_PDB_2019 0x141b94ea0 (vftable slot 36)
    virtual NiObjectGroup* GetGroup() const;   // src: PC_PDB_2019 0x141b94eb0 (vftable slot 37)
    virtual void NiObject_SetGroup();   // src: reasoned (vftable slot 38 is 0x141b94ec0, a bare ret 0; the 2019 name there is unverified)
    virtual NiControllerManager* IsNiControllerManager();   // src: PC_PDB_2019 0x141b94ed0 (vftable slot 39)

    // @f4-second-body 0x1400ef770
    bool IsExactKindOf(const NiRTTI* pkRTTI) const { return GetRTTI() == pkRTTI; }
    // @f4-second-body 0x1400ef790
    static bool IsExactKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)   // Q14: if/return form (not ?:) gives the game's cmove register
            return false;
        return pkObject->IsExactKindOf(pkRTTI);
    }
};

template<class T, class C> class NiTFlags
{
public:
    bool GetBit(T uMask) const { return (Flags & uMask) != 0; }   // src: reasoned (byte test of the flags then shr 5, disasm 0x1404159b0)
    T Flags;
};

class NiTimeController : public NiObject
{
public:
    NiTFlags<unsigned short, NiTimeController> m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    class NiObjectNET* m_pkTarget;
    bool GetManagerControlled() const { return m_uFlags.GetBit(0x20); }   // src: reasoned (flag bit 0x20 tested before the IsNiControllerManager slot, disasm 0x1404159b0)
    NiTimeController* GetNext() const { return m_spNext; }   // src: reasoned (reads m_spNext, disasm 0x1404159b0)
    NiPointer<NiTimeController> m_spNext;
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
    NiTimeController* GetControllers() const { return m_spControllers; }   // src: reasoned (reads m_spControllers, disasm 0x1403f59c0)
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
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};


template<class T, class A> class NiTArray
{
public:
    virtual ~NiTArray();   // src: reasoned (pdb_class puts m_pBase at +0x8 with no base class, so a vftable pointer is at +0x0)
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
    unsigned int GetSize() const { return m_usSize; }   // src: reasoned (reads m_usSize, disasm 0x1403f59c0)
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }   // src: reasoned (indexes m_pBase, disasm 0x1403f59c0)
};

template<class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class NiProperty : public NiObjectNET
{
};

class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
};

class TESObjectREFR
{
public:
    static bool HasTimeControllers(NiAVObject* ap3D, bool abExcludeManagerControlled);
};

// NiBillboardNode::ms_RTTI (returned by NiBillboardNode::GetRTTI 0x140648a30; no map name)
extern "C" const NiRTTI NiBillboardNode_ms_RTTI;

namespace {
// @f4-second-body 0x1404159b0
bool CheckTimeControllers(NiTimeController* apCont, bool abExcludeManagerControlled)   // src: PC_PDB_2019 0x1404159b0
{
    bool bResult = false;   // src: reasoned (result flag, disasm 0x1404159b0); Q14: one result local keeps the jmp tail call (no loop)
    if (apCont)
    {
        if (abExcludeManagerControlled && (apCont->GetManagerControlled() || apCont->IsNiControllerManager()))
            bResult = CheckTimeControllers(apCont->GetNext(), abExcludeManagerControlled);
        else
            bResult = true;
    }
    return bResult;
}
}

// src: PC_PDB_2019 0x1403f59c0
bool TESObjectREFR::HasTimeControllers(NiAVObject* ap3D, bool abExcludeManagerControlled)
{
    bool bResult = false;   // src: reasoned (result flag, disasm 0x1403f59c0)
    if (ap3D)
    {
        if (CheckTimeControllers(ap3D->GetControllers(), abExcludeManagerControlled))
            bResult = true;
        else if (NiObject::IsExactKindOf(&NiBillboardNode_ms_RTTI, ap3D))   // Q14: if / else-if form gives the game's cmove
            bResult = true;
        BSGeometry* pGeom = ap3D->IsGeometry();   // src: reasoned (IsGeometry result, disasm 0x1403f59c0)
        if (!bResult)
        {
            if (pGeom)
            {
                if (pGeom->spProperties[1])
                    bResult = CheckTimeControllers(pGeom->spProperties[1]->GetControllers(), abExcludeManagerControlled);
                if (!bResult && pGeom->spProperties[0])
                    bResult = CheckTimeControllers(pGeom->spProperties[0]->GetControllers(), abExcludeManagerControlled);
            }
            if (!bResult)
            {
                NiNode* pNode = ap3D->IsNode();   // src: reasoned (IsNode result, disasm 0x1403f59c0)
                if (pNode)
                {
                    unsigned int uiSize = pNode->m_kChildren.GetSize();   // src: reasoned (child count, disasm 0x1403f59c0)
                    for (unsigned int i = 0; i < uiSize; ++i)   // src: reasoned (child index, disasm 0x1403f59c0)
                    {
                        if (HasTimeControllers(pNode->m_kChildren.GetAt(i), false))
                        {
                            bResult = true;   // Q14: set-and-break (not return true) gives the game's register for bResult
                            break;
                        }
                    }
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_TESObjectREFR_HasTimeControllers

// @f4 0x1403f5b20  shared/tesforms/world/TESObjectREFR.cpp:5795
namespace ns_TESObjectREFR_IsHavokStillActive {
class NiAVObject;
class NiNode;
class bhkNPCollisionObject;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: PDB 1.10.155
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual const NiNode* IsNode() const;
    virtual NiNode* IsNode2();
};

class NiAVObject : public NiObject
{
public:
    char pad_008[0x118];
};

// src: PDB 1.10.155
class NiNode : public NiAVObject
{
public:
    NiTArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);   // src: PDB 1.10.155
    bool IsActive() const;                                                       // src: PDB 1.10.155
};

class TESObjectREFR
{
public:
    static bool IsHavokStillActive(NiAVObject* ap3D);   // src: PC_PDB_2019 0x1403f5b20
};

// src: PC_PDB_2019 0x1403f5b20
bool TESObjectREFR::IsHavokStillActive(NiAVObject* ap3D)
{
    bool bActive = false;
    if (ap3D)
    {
        bhkNPCollisionObject* pCollisionObject = bhkNPCollisionObject::GetbhkNPCollisionObject(ap3D);
        if (pCollisionObject && pCollisionObject->IsActive())
        {
            bActive = true;
        }
        else
        {
            NiNode* pNode = ap3D->IsNode2();
            if (pNode)
            {
                unsigned int uiCount = pNode->m_kChildren.m_usSize;
                for (unsigned int i = 0; i < uiCount; ++i)
                {
                    if (IsHavokStillActive(pNode->m_kChildren.m_pBase[i].m_pObject))
                    {
                        bActive = true;
                        break;
                    }
                }
            }
        }
    }
    return bActive;
}
}   // namespace ns_TESObjectREFR_IsHavokStillActive

// @f4 0x1403f5bf0  shared/tesforms/world/TESObjectREFR.cpp:5831
namespace ns_TESObjectREFR_HavokActivateCallback {
struct ParentCell;
struct ReferenceTarget;
struct NiNode;

// Reference-count block embedded in a reference; the low ten bits hold the count.
struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long referenceState;

    void IncrementReference() { _InterlockedIncrement(&referenceState); }
    void DecrementReference()
    {
        if (((_InterlockedExchangeAdd(&referenceState, -1) - 1) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

struct TESObjectREFR
{
    virtual void ReferenceVirtual000();
    virtual void ReferenceVirtual001();
    virtual void ReferenceVirtual002();
    virtual void ReferenceVirtual003();
    virtual void ReferenceVirtual004();
    virtual void ReferenceVirtual005();
    virtual void ReferenceVirtual006();
    virtual void ReferenceVirtual007();
    virtual void ReferenceVirtual008();
    virtual void ReferenceVirtual009();
    virtual void ReferenceVirtual010();
    virtual void ReferenceVirtual011();
    virtual void ReferenceVirtual012();
    virtual void ReferenceVirtual013();
    virtual void ReferenceVirtual014();
    virtual void ReferenceVirtual015();
    virtual void ReferenceVirtual016();
    virtual void ReferenceVirtual017();
    virtual void ReferenceVirtual018();
    virtual void ReferenceVirtual019();
    virtual void ReferenceVirtual020();
    virtual void ReferenceVirtual021();
    virtual void ReferenceVirtual022();
    virtual void ReferenceVirtual023();
    virtual void ReferenceVirtual024();
    virtual void ReferenceVirtual025();
    virtual void ReferenceVirtual026();
    virtual void ReferenceVirtual027();
    virtual void ReferenceVirtual028();
    virtual void ReferenceVirtual029();
    virtual void ReferenceVirtual030();
    virtual void ReferenceVirtual031();
    virtual void ReferenceVirtual032();
    virtual void ReferenceVirtual033();
    virtual void ReferenceVirtual034();
    virtual void ReferenceVirtual035();
    virtual void ReferenceVirtual036();
    virtual void ReferenceVirtual037();
    virtual void ReferenceVirtual038();
    virtual void ReferenceVirtual039();
    virtual void ReferenceVirtual040();
    virtual void ReferenceVirtual041();
    virtual void ReferenceVirtual042();
    virtual void ReferenceVirtual043();
    virtual void ReferenceVirtual044();
    virtual void ReferenceVirtual045();
    virtual void ReferenceVirtual046();
    virtual void ReferenceVirtual047();
    virtual void ReferenceVirtual048();
    virtual void ReferenceVirtual049();
    virtual void ReferenceVirtual050();
    virtual void ReferenceVirtual051();
    virtual void ReferenceVirtual052();
    virtual void ReferenceVirtual053();
    virtual void ReferenceVirtual054();
    virtual void ReferenceVirtual055();
    virtual void ReferenceVirtual056();
    virtual void ReferenceVirtual057();
    virtual void ReferenceVirtual058();
    virtual void ReferenceVirtual059();
    virtual void ReferenceVirtual060();
    virtual void ReferenceVirtual061();
    virtual void ReferenceVirtual062();
    virtual void ReferenceVirtual063();
    virtual void ReferenceVirtual064();
    virtual void ReferenceVirtual065();
    virtual void ReferenceVirtual066();
    virtual void ReferenceVirtual067();
    virtual void ReferenceVirtual068();
    virtual void ReferenceVirtual069();
    virtual void ReferenceVirtual070();
    virtual void ReferenceVirtual071();
    virtual void ReferenceVirtual072();
    virtual void ReferenceVirtual073();
    virtual void ReferenceVirtual074();
    virtual void ReferenceVirtual075();
    virtual void ReferenceVirtual076();
    virtual void ReferenceVirtual077();
    virtual void ReferenceVirtual078();
    virtual void ReferenceVirtual079();
    virtual void ReferenceVirtual080();
    virtual void ReferenceVirtual081();
    virtual void ReferenceVirtual082();
    virtual void ReferenceVirtual083();
    virtual void ReferenceVirtual084();
    virtual void ReferenceVirtual085();
    virtual void ReferenceVirtual086();
    virtual void ReferenceVirtual087();
    virtual void ReferenceVirtual088();
    virtual void ReferenceVirtual089();
    virtual void ReferenceVirtual090();
    virtual void ReferenceVirtual091();
    virtual void ReferenceVirtual092();
    virtual void ReferenceVirtual093();
    virtual void ReferenceVirtual094();
    virtual void ReferenceVirtual095();
    virtual void ReferenceVirtual096();
    virtual void ReferenceVirtual097();
    virtual void ReferenceVirtual098();
    virtual void ReferenceVirtual099();
    virtual void ReferenceVirtual100();
    virtual void ReferenceVirtual101();
    virtual void ReferenceVirtual102();
    virtual void ReferenceVirtual103();
    virtual void ReferenceVirtual104();
    virtual void ReferenceVirtual105();
    virtual void ReferenceVirtual106();
    virtual void ReferenceVirtual107();
    virtual void ReferenceVirtual108();
    virtual void ReferenceVirtual109();
    virtual void ReferenceVirtual110();
    virtual void ReferenceVirtual111();
    virtual void ReferenceVirtual112();
    virtual void ReferenceVirtual113();
    virtual void ReferenceVirtual114();
    virtual void ReferenceVirtual115();
    virtual void ReferenceVirtual116();
    virtual void ReferenceVirtual117();
    virtual void ReferenceVirtual118();
    virtual void ReferenceVirtual119();
    virtual void ReferenceVirtual120();
    virtual void ReferenceVirtual121();
    virtual void ReferenceVirtual122();
    virtual void ReferenceVirtual123();
    virtual void ReferenceVirtual124();
    virtual void ReferenceVirtual125();
    virtual void ReferenceVirtual126();
    virtual void ReferenceVirtual127();
    virtual void ReferenceVirtual128();
    virtual void ReferenceVirtual129();
    virtual void ReferenceVirtual130();
    virtual void ReferenceVirtual131();
    virtual void ReferenceVirtual132();
    virtual void ReferenceVirtual133();
    virtual void ReferenceVirtual134();
    virtual void ReferenceVirtual135();
    virtual void ReferenceVirtual136();
    virtual void ReferenceVirtual137();
    virtual void ReferenceVirtual138();
    virtual void ReferenceVirtual139();
    virtual ReferenceTarget* GetTarget();

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    NiRefObject handle;
    uint64_t reserved30[17];
    ParentCell* pParentCell;
};

// Object that is told about the reference's target.
struct AttachedController
{
    virtual void ControllerVirtual000();
    virtual void ControllerVirtual001();
    virtual void ControllerVirtual002();
    virtual void ControllerVirtual003();
    virtual void ControllerVirtual004();
    virtual void ControllerVirtual005();
    virtual void ControllerVirtual006();
    virtual void ControllerVirtual007();
    virtual void ControllerVirtual008();
    virtual void ControllerVirtual009();
    virtual void ControllerVirtual010();
    virtual void ControllerVirtual011();
    virtual void ControllerVirtual012();
    virtual void ControllerVirtual013();
    virtual void ControllerVirtual014();
    virtual void ControllerVirtual015();
    virtual void ControllerVirtual016();
    virtual void ControllerVirtual017();
    virtual void ControllerVirtual018();
    virtual void ControllerVirtual019();
    virtual void ControllerVirtual020();
    virtual void ControllerVirtual021();
    virtual void ControllerVirtual022();
    virtual void ControllerVirtual023();
    virtual void ControllerVirtual024();
    virtual void ControllerVirtual025();
    virtual void ControllerVirtual026();
    virtual void ControllerVirtual027();
    virtual void ControllerVirtual028();
    virtual void ControllerVirtual029();
    virtual void ControllerVirtual030();
    virtual void ControllerVirtual031();
    virtual void ControllerVirtual032();
    virtual void ControllerVirtual033();
    virtual void ControllerVirtual034();
    virtual void ControllerVirtual035();
    virtual void ControllerVirtual036();
    virtual void ControllerVirtual037();
    virtual void ControllerVirtual038();
    virtual void ControllerVirtual039();
    virtual void ControllerVirtual040();
    virtual void ControllerVirtual041();
    virtual void ControllerVirtual042();
    virtual void ControllerVirtual043();
    virtual void ControllerVirtual044();
    virtual void ControllerVirtual045();
    virtual void ControllerVirtual046();
    virtual void ControllerVirtual047();
    virtual void ControllerVirtual048();
    virtual void ControllerVirtual049();
    virtual void ControllerVirtual050();
    virtual void ControllerVirtual051();
    virtual void ControllerVirtual052();
    virtual void ControllerVirtual053();
    virtual void ControllerVirtual054();
    virtual void ControllerVirtual055();
    virtual void ControllerVirtual056();
    virtual void ControllerVirtual057();
    virtual void SetTarget(ReferenceTarget* target, bool immediately);
};

struct NiNode
{
    uint8_t reserved000[0x128];
    AttachedController** m_kChildren_m_pBase;
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;
};

TESObjectREFR* TESObjectREFR_FindReferenceFor3D(const uint32_t* handle);
NiNode* TESObjectCELL_Get3D(ParentCell* cell);

// Looks up the reference behind handle; for a reference that is not an actor and lies in a cell, hands its target to
// the cell's fifth attached controller.
void TESObjectREFR_HavokActivateCallback(const uint32_t* ap3D)
{
    TESObjectREFR* reference = TESObjectREFR_FindReferenceFor3D(ap3D);
    if (reference)
    {
        reference->handle.IncrementReference();
        TESObjectREFR* actor = reference->cFormType == 0x41 ? reference : 0;
        if (!actor && reference->pParentCell)
        {
            ReferenceTarget* target = reference->GetTarget();
            NiNode* attachments = TESObjectCELL_Get3D(reference->pParentCell);
            AttachedController* controller = 0;
            if (attachments && 4 < attachments->m_kChildren_m_usSize)
            {
                controller = attachments->m_kChildren_m_pBase[4];
            }
            if (target && controller)
            {
                controller->SetTarget(target, true);
            }
        }
        reference->handle.DecrementReference();
    }
}
}   // namespace ns_TESObjectREFR_HavokActivateCallback

// @f4 0x1403f5cc0  shared/tesforms/world/TESObjectREFR.cpp:5847
namespace ns_TESObjectREFR_HavokDeactivateCallback {
struct TESObjectREFR;
struct NiRefObject;

struct TESObjectREFR
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void* vf140();
    uint8_t pad8[0x12];
    unsigned char cFormType; // +0x1a
    uint8_t pad1b[0x5];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    int m_uiRefCount; // +0x28
    uint8_t pad2c[0x8c];
    void* pParentCell; // +0xb8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m_uiRefCount; // +0x8
};


void* TESObjectCELL_AttachReference3D(void*, TESObjectREFR*, int, int);
unsigned char TESObjectREFR_IsHavokStillActive(void*);
TESObjectREFR* TESObjectREFR_FindReferenceFor3D();

void TESObjectREFR_HavokDeactivateCallback()
{
    TESObjectREFR* result = TESObjectREFR_FindReferenceFor3D();
    if (result != 0)
    {
        _InterlockedIncrement((long*)&result->m_uiRefCount);
        if ((result->cFormType == 0x41 ? result : 0) == 0 && result->pParentCell != (result->cFormType == 0x41 ? result : 0))
        {
            void* result2 = result->vf140();
            unsigned char result3 = TESObjectREFR_IsHavokStillActive(result2);
            if (result3 == 0)
            {
                TESObjectCELL_AttachReference3D(result->pParentCell, result, 0, 0);
            }
        }
        NiRefObject* sub = (NiRefObject*)&result->m20;
        long result5 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result5 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
            return;
        }
    }
}
}   // namespace ns_TESObjectREFR_HavokDeactivateCallback

// @f4 0x1403f5d50  shared/tesforms/world/TESObjectREFR.cpp:5860
namespace ns_TESObjectREFR_GetQuestObject {
class TESObjectREFR;
// Callee: returns whether the list holds an entry matching the reference's state.
uint8_t ExtraDataList_HasQuestObjectAlias(void* extraData);

// Queries the extra-data list owned by this reference.
uint8_t TESObjectREFR_GetQuestObject(const TESObjectREFR* self)
{
    return ExtraDataList_HasQuestObjectAlias(*(void* *)&((fields::TESObjectREFR *)self)->spExtraList_pPtr);
}
}   // namespace ns_TESObjectREFR_GetQuestObject

// @f4 0x1403f5e90  shared/tesforms/world/TESObjectREFR.cpp:13410
namespace ns_TESObjectREFR_HasNonStartsEnabledAlias {
// True when the reference has extra data of type 0x88 (ExtraDataList at +0x100, looked up under its lock by
// BaseExtraList_GetExtraData) and that extra data agrees (ExtraAliasInstanceArray_HasNonStartsEnabledAlias). Real names unknown.

// src: modding community (BSReadWriteLock)
struct LocalBSReadWriteLock
{
    uint32_t writerThread;   // 00
    uint32_t lockCount;      // 04
};

void BSReadWriteLock_LockForRead(LocalBSReadWriteLock* lock) throw();   // BSReadWriteLock::LockForWrite
void BSReadWriteLock_UnlockRead(LocalBSReadWriteLock* lock) throw();   // BSReadWriteLock::UnlockWrite

// src: modding community (BSAutoWriteLock)
struct LocalBSAutoWriteLock
{
    LocalBSAutoWriteLock(LocalBSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LocalBSAutoWriteLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    LocalBSReadWriteLock* lock;
};

struct BSExtraData
{
    bool ExtraAliasInstanceArray_HasNonStartsEnabledAlias() const;
};

// src: modding community (BaseExtraList: the extra data chain)
struct LocalBaseExtraList
{
    BSExtraData* BaseExtraList_GetExtraData(uint8_t type) const throw();   // GetByType

    void* head;   // 00
};

// src: modding community (ExtraDataList)
struct LocalExtraDataList
{
    BSExtraData* GetByType(uint8_t type)
    {
        LocalBSAutoWriteLock locker(&lock);
        return list.BaseExtraList_GetExtraData(type);
    }

    void* vtable;                        // 00
    LocalBaseExtraList list;         // 08
    char unk10[0x20 - 0x10];
    LocalBSReadWriteLock lock;       // 20
};

struct Reference
{
    bool HasActiveExtra();

    char unk000[0x100];
    LocalExtraDataList* extraList;   // 100
};

bool Reference::HasActiveExtra()
{
    BSExtraData* extra = extraList->GetByType(0x88);
    return extra && extra->ExtraAliasInstanceArray_HasNonStartsEnabledAlias();
}
}   // namespace ns_TESObjectREFR_HasNonStartsEnabledAlias

// @f4 0x1403f5f00  shared/tesforms/world/TESObjectREFR.cpp:16045
uint32_t TESObjectREFR_GetShieldObject(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0xe0);
    if (!(value1 == 0)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
        if (!(value2 != 0x2d)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x1b8);
            if (!(value3 == 0)) {
                const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x1c0);
                return value4;
            }
            return (static_cast<uint32_t>(value1) | 0xffffffffu);
        }
        return (static_cast<uint32_t>(value1) | 0xffffffffu);
    }
    return (static_cast<uint32_t>(value1) | 0xffffffffu);
}

// @f4 0x1403f5f30  shared/tesforms/world/TESObjectREFR.cpp:16060
uint32_t TESObjectREFR_GetPipboyObject(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0xe0);
    if (!(value1 == 0)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
        if (!(value2 != 0x2d)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x1b8);
            if (!(value3 == 0)) {
                const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x200);
                return value4;
            }
            return (static_cast<uint32_t>(value1) | 0xffffffffu);
        }
        return (static_cast<uint32_t>(value1) | 0xffffffffu);
    }
    return (static_cast<uint32_t>(value1) | 0xffffffffu);
}

// @f4 0x1403f5f60  shared/tesforms/world/TESObjectREFR.cpp:16075
namespace ns_TESObjectREFR_GetBodyObject {
struct TESObjectREFR_GetBodyObject_Sub {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

struct TESObjectREFR_GetBodyObject_Result {
    uint8_t unk00[0x1c4];
    uint32_t unk1c4;
};

struct TESObjectREFR {
    void** vtable;
};

extern "C" int32_t TESObjectREFR_GetBodyObject(TESObjectREFR* self)
{
    TESObjectREFR_GetBodyObject_Sub* sub = *reinterpret_cast<TESObjectREFR_GetBodyObject_Sub**>(reinterpret_cast<uint8_t*>(self) + 0xe0);
    if (sub != nullptr && sub->unk1a == 0x2D) {
        void** vtable = self->vtable;
        typedef TESObjectREFR_GetBodyObject_Result* (*GetFunc)(TESObjectREFR*);
        TESObjectREFR_GetBodyObject_Result* result = reinterpret_cast<GetFunc>(vtable[0x488 / 8])(self);
        if (result != nullptr) {
            return static_cast<int32_t>(result->unk1c4);
        }
    }
    return BO_NONE;
}
}   // namespace ns_TESObjectREFR_GetBodyObject

// @f4 0x1403f62f0  shared/tesforms/world/TESObjectREFR.cpp:13549
namespace ns_TESObjectREFR_AddMasterParticleAddonNodes {
class NiNode;
struct NiRTTI { const char* name; const NiRTTI* base; };
extern NiRTTI BSValueNode_ms_RTTI;
class NiAVObject;
struct SceneMethods {
    void* objectMethods[2];
    const NiRTTI* (*GetRTTI)(NiAVObject*);
    void* castObject;
    NiNode* (*AsNode)(NiAVObject*);
    void* sceneMethods[40];
    void (*SetAppCulled)(NiAVObject*,bool);
};
class NiAVObject { public: SceneMethods* methods; unsigned char sceneData[0x100]; unsigned flags; };
class NiNode : public NiAVObject { public:
    unsigned char nodeData[0x18]; NiAVObject** children;
    unsigned short capacity,count; unsigned char state[12];
};
class BSValueNode : public NiNode { public: unsigned char valueFlags; unsigned value; };
class BGSAddonNode { public:
    unsigned char formData[0xb8]; void* sound; unsigned short index; unsigned char flags;
    void AddMasterParticleSystemToManager(BSValueNode*);
};
class TESDataHandler { public: BGSAddonNode* GetAddonNode(unsigned); };
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
struct ParticleVisitor {};
void BSVisit_TraverseScenegraphAVObjects_lambda_5c5ea8f4(BSValueNode*,const ParticleVisitor&);
class TESObjectREFR { public: static bool AddMasterParticleAddonNodes(NiNode*,bool); };

// src: PC_PDB_2019 0x1403f62f0
bool TESObjectREFR::AddMasterParticleAddonNodes(NiNode* apNode,bool abUsePosAdjust)
{
    bool added=false;
    if (apNode) {
        for (const NiRTTI* type=apNode->methods->GetRTTI(apNode);type;type=type->base) {
            if (type!=&BSValueNode_ms_RTTI) continue;
            BSValueNode* node=static_cast<BSValueNode*>(apNode);
            BGSAddonNode* addon=BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetAddonNode(node->value);
            if (addon && (addon->flags&1)) {
                if (abUsePosAdjust) node->valueFlags|=2;
                else node->valueFlags&=~2;
                addon->AddMasterParticleSystemToManager(node);
                node->methods->SetAppCulled(node,false);
                if (addon->sound) {
                    BSVisit_TraverseScenegraphAVObjects_lambda_5c5ea8f4(node,ParticleVisitor());
                }
                added=true;
            }
            break;
        }
        if (!(apNode->flags&1)) {
            for (unsigned i=0;i<apNode->count;++i) {
                NiAVObject* child=apNode->children[i];
                if (child) {
                    NiNode* branch=child->methods->AsNode(child);
                    if (branch) added|=AddMasterParticleAddonNodes(branch,abUsePosAdjust);
                }
            }
        }
    }
    return added;
}
}   // namespace ns_TESObjectREFR_AddMasterParticleAddonNodes

// @f4 0x1403f6440  shared/tesforms/world/TESObjectREFR.cpp:13619
namespace ns_TESObjectREFR_RemoveMasterParticleAddonNodes {
struct RTTIType
{
    void* pad00;
    RTTIType* parent;         // 0x08
};

struct BGSAddonNode
{
    char pad00[0xc2];
    uint8_t Data_cFlags;                      // 0xc2
};

class Node;

class NiObject
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual Node* AsNode();                       // 0x20
};

class Node
{
public:
    virtual void v00();
    virtual void v01();
    virtual RTTIType* GetRTTI();                  // 0x10
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void SetFlag(bool flag);                        // 0x168

    char pad08[0x128 - 8];
    NiObject** children;         // 0x128
    char pad130[2];
    uint16_t childCount;                // 0x132
    char pad134[0x144 - 0x134];
    uint32_t formId;                    // 0x144
};

extern RTTIType BSValueNode_ms_RTTI;
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

BGSAddonNode* TESDataHandler_GetAddonNode(void* table, uint32_t id);

bool TESObjectREFR_RemoveMasterParticleAddonNodes(Node* apNode)
{
    if (!apNode)
        return false;
    bool result = false;
    for (RTTIType* type = apNode->GetRTTI(); type; type = type->parent)
    {
        if (type == &BSValueNode_ms_RTTI)
        {
            BGSAddonNode* record = TESDataHandler_GetAddonNode(BSTSingletonSDMBase_pinstanceS_TESDataHandler, apNode->formId);
            if (record && (record->Data_cFlags & 1))
            {
                apNode->SetFlag(true);
                result = true;
            }
            break;
        }
    }
    for (uint32_t i = 0; i < apNode->childCount; ++i)
    {
        NiObject* child = apNode->children[i];
        if (child)
        {
            Node* sub = child->AsNode();
            if (sub)
                result |= TESObjectREFR_RemoveMasterParticleAddonNodes(sub);
        }
    }
    return result;
}
}   // namespace ns_TESObjectREFR_RemoveMasterParticleAddonNodes

// @f4 0x1403f6520  shared/tesforms/world/TESObjectREFR.cpp:13692
namespace ns_TESObjectREFR_RemoveAddonNodes {
struct NiRTTI
{
    const char* pName;
    const NiRTTI* pBaseRTTI;
};

extern NiRTTI BSValueNode_ms_RTTI;

class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void vfn08();
    virtual const NiRTTI* GetRTTI() const;
    virtual void vfn18();
    virtual NiNode* IsNode();
};

class NiNode : public NiAVObject
{
public:
    uint8_t pad08[0x120];
    NiAVObject** ppChildren;   // +0x128
    uint16_t usCapacity;       // +0x130
    uint16_t usSize;           // +0x132
    uint16_t usNumChildren;    // +0x134
};

class BSValueNode : public NiNode
{
public:
    uint8_t pad138[0x0c];
    uint32_t uiValue;          // +0x144
};

class TESObjectLIGH;
class BGSAddonNode
{
public:
    uint8_t pad00[0x70];
    BSFixedString strModel;    // +0x70
    uint8_t pad78[0x40];
    TESObjectLIGH* pSound;              // +0xb8
};

class TESDataHandler
{
public:
    BGSAddonNode* GetAddonNode(uint32_t auiIndex);
};

class bhkWorld
{
public:
    static bool RemoveObjects(NiAVObject* apObject, bool abFlag1, bool abFlag2);
};

class TaskQueueInterface
{
public:
    void QueueNodeRemoveAllChildren(NiNode* __restrict apNode);
};

struct StopAddonSoundVisitor
{
    bool bUnused;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern void BSVisit_TraverseScenegraphAVObjects_lambda_6ff0289a(NiNode* apNode, StopAddonSoundVisitor& arVisitor);

static inline bool IsKindOf(const NiRTTI* apRTTI, const NiRTTI* apTarget)
{
    while (apRTTI)
    {
        if (apRTTI == apTarget)
        {
            return true;
        }
        apRTTI = apRTTI->pBaseRTTI;
    }
    return false;
}

class TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x1403f6520
    static bool RemoveAddonNodes(NiNode* apNode);
};

bool TESObjectREFR::RemoveAddonNodes(NiNode* apNode)
{
    if (!apNode)
    {
        return false;
    }

    bool bRemoved = false;
    if (IsKindOf(apNode->GetRTTI(), &BSValueNode_ms_RTTI))
    {
        bhkWorld::RemoveObjects(apNode, true, true);
        BGSAddonNode* pAddon = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetAddonNode(static_cast<BSValueNode*>(apNode)->uiValue);
        if (pAddon)
        {
            if (pAddon->pSound)
            {
                StopAddonSoundVisitor kVisitor = {};
                BSVisit_TraverseScenegraphAVObjects_lambda_6ff0289a(apNode, kVisitor);
            }
            if (pAddon->strModel.QLength() && apNode->usNumChildren != 0)
            {
                TaskQueueInterface_pInstance->QueueNodeRemoveAllChildren(apNode);
                bRemoved = true;
            }
        }
    }

    for (uint32_t i = 0; i < apNode->usSize; ++i)
    {
        NiAVObject* pChild = apNode->ppChildren[i];
        if (pChild)
        {
            NiNode* pChildNode = pChild->IsNode();
            if (pChildNode)
            {
                RemoveAddonNodes(pChildNode);
            }
        }
    }

    return bRemoved;
}
}   // namespace ns_TESObjectREFR_RemoveAddonNodes

// @f4 0x1403f6640  shared/tesforms/world/TESObjectREFR.cpp:13757
namespace ns_TESObjectREFR_DetachAddonNodes {
extern uint64_t BSValueNode_ms_RTTI;


typedef void* (__fastcall *VFuncT)(void*);
typedef void (__fastcall *VFuncIT)(void*, int);

void TESObjectREFR_DetachAddonNodes(int64_t *apNode)
{
  ListNode *p;
  int64_t *child;

  if (apNode == 0) return;
  for (uint32_t i = 0; i < (uint32_t)((fields::NiNode *)apNode)->m_kChildren_m_usSize; i++) {
     int64_t **arr = *(int64_t** *)&((fields::NiNode *)apNode)->m_kChildren_m_pBase;
     int64_t *node = arr[i];
     if (node != 0) {
        child = (int64_t*)(*(VFuncT**)node)[4](node);
        if (child != 0) {
           for (p = (ListNode*)(*(VFuncT**)child)[2](child); p != 0; p = p->next) {
              if (p == (ListNode*)&BSValueNode_ms_RTTI) {
                 (*(VFuncIT**)apNode)[0x3f](apNode, (int)i);
                 i--;
                 goto next_iteration;
              }
           }
           TESObjectREFR_DetachAddonNodes(child);
        }
     }
  next_iteration:
     ;
  }
}
}   // namespace ns_TESObjectREFR_DetachAddonNodes

// @f4 0x1403f6710  shared/tesforms/world/TESObjectREFR.cpp:13660
namespace ns_TESObjectREFR_RemoveSounds {
class NiNode;

// Scene graph object; slot 4 returns the object as a node, or null.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual NiNode* IsNode();
};

// Scene graph node: object flags and the child array.
class NiNode : public NiAVObject {
public:
    uint8_t unk008[0x108 - 0x8];
    uint64_t flags;
    uint8_t unk110[0x128 - 0x110];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t size;

    bool HasPendingFlag() const { return ((flags >> 49) & 1) != 0; }
};

void* BSAudioManager_QInstance();
void BSAudioManager_StopMovingSounds(void* manager, NiNode* node, float delay, int flags);

// src: reasoned name; walks the node tree and passes every node with flag bit 49 set to the manager.
bool ProcessFlaggedNodes(NiNode* apNode)
{
    bool processed = false;
    if (!apNode) {
        return false;
    }
    if (apNode->HasPendingFlag()) {
        BSAudioManager_StopMovingSounds(BSAudioManager_QInstance(), apNode, 0.0f, 0);
        processed = true;
    }
    for (uint32_t i = 0; i < apNode->size; ++i) {
        NiAVObject* child = apNode->children[i];
        if (child) {
            NiNode* childNode = child->IsNode();
            if (childNode) {
                ProcessFlaggedNodes(childNode);
            }
        }
    }
    return processed;
}
}   // namespace ns_TESObjectREFR_RemoveSounds

// @f4 0x1403f67c0  shared/tesforms/world/TESObjectREFR.cpp:13788
namespace ns_TESObjectREFR_HasAddonNodes {
// Run-time type record: each record links to the record of its base type.
struct TypeRecord {
    const char* name;
    TypeRecord* base;
};

class NiNode;

// Embedded child array: block, capacity, slot count and number of slots in use.
struct ChildArray {
    NiNode** data;
    uint16_t maxSize;
    uint16_t size;
    uint16_t usedCount;
};

class NiNode {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual TypeRecord* GetTypeRecord();
    virtual void Slot3();
    virtual NiNode* AsContainer();
private:
    unsigned char unknown[0x120];
public:
    ChildArray children;
};

extern TypeRecord BSValueNode_ms_RTTI;

// True when this object is of the type recorded at BSValueNode_ms_RTTI and has children in use, or when any child
// container (searched recursively) is.
bool TESObjectREFR_HasAddonNodes(NiNode* apNode)
{
    if (!apNode)
        return false;

    TypeRecord* type = apNode->GetTypeRecord();
    while (type) {
        if (type == &BSValueNode_ms_RTTI) {
            if (apNode->children.usedCount)
                return true;
            break;
        }
        type = type->base;
    }

    for (unsigned int i = 0; i < apNode->children.size; ++i) {
        NiNode* item = apNode->children.data[i];
        if (!item)
            continue;
        NiNode* container = item->AsContainer();
        if (!container)
            continue;
        if (TESObjectREFR_HasAddonNodes(container))
            return true;
    }
    return false;
}
}   // namespace ns_TESObjectREFR_HasAddonNodes

// @f4 0x1403f6880  shared/tesforms/world/TESObjectREFR.cpp:13824
namespace ns_TESObjectREFR_HasAddonFlags {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* BSXFlags_Find();

unsigned char TESObjectREFR_HasAddonFlags()
{
	Result0* find = BSXFlags_Find();
	Result0* v0 = find;
	if (v0)
	{
	unsigned int v1 = v0->u18 >> 4;
	if (((unsigned char)(v1) & 1))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_TESObjectREFR_HasAddonFlags

// @f4 0x1403f68b0  shared/tesforms/world/TESObjectREFR.cpp:13833
namespace ns_TESObjectREFR_RandomizeAddons {
// Gives every time controller of a scene object, and of all objects below it, the phase the caller chose.
// Names from the PDB (src: PDB 1.10.155): RandomizeAddons, the controller list and its fields, the node's children
// array and its accessors, IsNode; the class names also from RTTI. The Ni types are private stand-ins until include/
// has them, with offset names for the ranges this function does not touch.

class NiNode;


// src: PDB 1.10.155 (NiTObjectArray over NiTArray: member names and accessors)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int index) const { return m_pBase[index]; }

    T*       m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// src: RTTI; slots from PDB 1.10.155
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};


// src: RTTI; members from PDB 1.10.155
class NiObjectNET : public NiObject
{
public:
    uint8_t                     unknown010[0x8];
    NiPointer<NiTimeController> m_spControllers;   // 18
    uint8_t                     unknown020[0x8];
};

// src: RTTI
class NiAVObject : public NiObjectNET
{
public:
    uint8_t unknown028[0xF8];
};

// src: RTTI; members from PDB 1.10.155
class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 120
};

// src: RTTI; function name from PDB 1.10.155
class TESObjectREFR
{
public:
    static void RandomizeAddons(NiAVObject* object, float phase);
};

void TESObjectREFR::RandomizeAddons(NiAVObject* apObj, float afPhase)
{
    if (!apObj)
        return;

    for (NiTimeController* controller = apObj->m_spControllers; controller; controller = controller->m_spNext)
        controller->m_fPhase = afPhase;

    NiNode* node = apObj->IsNode();
    if (node)
    {
        for (unsigned int i = 0; i < node->m_kChildren.GetSize(); ++i)
            RandomizeAddons(node->m_kChildren.GetAt(i), afPhase);
    }
}
}   // namespace ns_TESObjectREFR_RandomizeAddons

// @f4 0x1403f6940  shared/tesforms/world/TESObjectREFR.cpp:13884
void BSVisit_TraverseScenegraphNodes_CullAddonsFunctor(void* a, const bool* flag);

void TESObjectREFR_CullAddonNodes(void* a, bool flag)
{
    bool copy = flag;
    BSVisit_TraverseScenegraphNodes_CullAddonsFunctor(a, &copy);
}

// @f4 0x1403f6960  shared/tesforms/world/TESObjectREFR.cpp:13894
namespace ns_TESObjectREFR_ShowDefaultOffAddonLights {
struct NiRTTI {
  const char *pcName;
  const NiRTTI *pkBaseRTTI;
};

class NiNode;
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  virtual void *IsFadeNode();
  virtual NiNode *IsNode();
  bool IsKindOf(const NiRTTI *pkRTTI) const {
    for (const NiRTTI *pkType = GetRTTI(); pkType; pkType = pkType->pkBaseRTTI)
      if (pkType == pkRTTI)
        return true;
    return false;
  }
  char pad08[0x120 - 8];
};

template <class T> class NiPointer {
public:
  T *m_pObject;
};

template <class T> struct NiTObjectArray {
  void *vtbl;
  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
  unsigned short GetSize() const { return m_usSize; }
  T &GetAt(unsigned int i) { return m_pBase[i]; }
};

class NiNode : public NiAVObject {
public:
  NiTObjectArray<NiPointer<NiAVObject> > m_children;
  char pad138[8];
};

class BSValueNode : public NiNode {
public:
  char pad140[4];
  int iValue;
};

class NiLight : public NiAVObject {};

class TESObjectREFR;
class TESObjectLIGH {
public:
  char pad00[0x70];
  BSFixedString texture;
  char pad78[0x154 - 0x78];
  unsigned int flags;
  bool IsOffByDefault() const { return ((flags >> 5) & 1) != 0; }
  NiLight *GenDynamic(TESObjectREFR *apRequester, NiAVObject *apModel, bool abForceDynamic, bool abUseLightRadius,
                      bool abAffectRequesterOnly, NiPointer<BSLight> *apBSLightOut, float afShadowDepthBias,
                      bool abForceShadowsOff) throw();
};

class BGSAddonNode {
public:
  char pad00[0xb8];
  TESObjectLIGH *pLight;
};

class TESDataHandler {
public:
  BGSAddonNode *GetAddonNode(unsigned int aiIndex) throw();
};

class ShadowSceneNode {
public:
  void RemoveLight(NiLight *apLight) throw();
};

class TaskQueueInterface {
public:
  void QueueNodeDetach(NiAVObject *__restrict apObject) throw();
};

extern NiRTTI BSValueNode_ms_RTTI;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern ShadowSceneNode *BSShaderManager_St;
extern TaskQueueInterface *TaskQueueInterface_pInstance;

struct FindLightFunctor {
  NiLight **ppLight;
  FindLightFunctor(NiLight **appLight) : ppLight(appLight) {}
};
struct EnableLightFunctor {};
struct DisableLightFunctor {};

extern int BSVisit_TraverseScenegraphAVObjects_lambda_d05fcb48(NiAVObject *apObject, FindLightFunctor &arFunctor) throw();
extern int BSVisit_TraverseScenegraphAVObjects_lambda_5ec7cd0a(NiAVObject *apObject, EnableLightFunctor &arFunctor) throw();
extern int BSVisit_TraverseScenegraphAVObjects_lambda_f3a0daef(NiAVObject *apObject, FindLightFunctor &arFunctor) throw();
extern int BSVisit_TraverseScenegraphNodes_lambda_8968cc37(NiAVObject *apObject, DisableLightFunctor &arFunctor) throw();

class TESObjectREFR {
public:
  static void ShowDefaultOffAddonLights(NiNode *apNode, bool abShow, bool abForceShadowsOff);
};

// src: PC_PDB_2019 0x1403f6960
void TESObjectREFR::ShowDefaultOffAddonLights(NiNode *apNode, bool abShow, bool abForceShadowsOff) {
  if (!apNode)
    return;
  if (apNode->IsKindOf(&BSValueNode_ms_RTTI)) {
    BGSAddonNode *pAddon = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetAddonNode(static_cast<BSValueNode *>(apNode)->iValue);
    if (pAddon) {
      TESObjectLIGH *pLight = pAddon->pLight;
      if (pLight && pLight->IsOffByDefault() && !pLight->texture.QLength()) {
        NiLight *ptestLight = 0;
        if (abShow) {
          BSVisit_TraverseScenegraphAVObjects_lambda_d05fcb48(apNode, FindLightFunctor(&ptestLight));
          if (!ptestLight) {
            pLight->GenDynamic(0, apNode, true, true, false, 0, 0.0f, abForceShadowsOff);
            BSVisit_TraverseScenegraphAVObjects_lambda_5ec7cd0a(apNode, EnableLightFunctor());
          }
        } else {
          BSVisit_TraverseScenegraphAVObjects_lambda_f3a0daef(apNode, FindLightFunctor(&ptestLight));
          if (ptestLight) {
            if (BSShaderManager_St)
              BSShaderManager_St->RemoveLight(ptestLight);
            TaskQueueInterface_pInstance->QueueNodeDetach(ptestLight);
          }
          BSVisit_TraverseScenegraphNodes_lambda_8968cc37(apNode, DisableLightFunctor());
        }
      }
    }
  }
  for (unsigned int i = 0; i < apNode->m_children.GetSize(); ++i) {
    NiAVObject *pChild = apNode->m_children.GetAt(i).m_pObject;
    if (pChild) {
      NiNode *pNode = pChild->IsNode();
      if (pNode)
        ShowDefaultOffAddonLights(pNode, abShow, abForceShadowsOff);
    }
  }
}
}   // namespace ns_TESObjectREFR_ShowDefaultOffAddonLights

// @f4 0x1403f6b30  shared/tesforms/world/TESObjectREFR.cpp:2477
namespace ns_TESObjectREFR_GetOriginalOpenByDefaultState {
extern "C" void* pSaveLoadGame;
extern "C" bool BGSSaveLoadGame_GetChange(void* a, void* b, uint32_t c);
extern "C" bool ExtraDataList_GetAction(void* self, uint32_t flags);

class ExtraDataList;
struct TESObjectREFR {
    uint8_t unk00[0x100];
    ExtraDataList* spExtraList;
};

extern "C" bool TESObjectREFR_GetOriginalOpenByDefaultState(TESObjectREFR* self)
{
    bool ok = BGSSaveLoadGame_GetChange(pSaveLoadGame, self, 0x400000);
    if (ok) {
        return !ExtraDataList_GetAction(self->spExtraList, 8);
    }
    return ExtraDataList_GetAction(self->spExtraList, 8);
}
}   // namespace ns_TESObjectREFR_GetOriginalOpenByDefaultState

// @f4 0x1403f6ce0  shared/tesforms/world/TESObjectREFR.cpp:16614
namespace ns_TESObjectREFR_GetLookAtNode {
class TESObjectREFR;
extern "C" void* FixedStrings_strLookAtNode;
extern "C" void BSUtilities_GetObjectByName(void* self, void* name, uint8_t flag, uint8_t flag2);

extern "C" void TESObjectREFR_GetLookAtNode(void* self)
{
    void* result = reinterpret_cast<void*(*)(void*)>((*reinterpret_cast<void***>(self))[0x460 / 8])(self);
    if (result != nullptr) {
        BSUtilities_GetObjectByName(result, &FixedStrings_strLookAtNode, 1, 1);
    }
}
}   // namespace ns_TESObjectREFR_GetLookAtNode

// @f4 0x1403f6d20  shared/tesforms/world/TESObjectREFR.cpp:9391
namespace ns_TESObjectREFR_Is3DCritical {
// Reasoned: whether a form is not an actor (form type 0x41).
struct TESObjectREFR
{
    bool TESObjectREFR_Is3DCritical();

    uint8_t unk00[0x1a];
    uint8_t cFormType; // 0x1a
};

inline TESObjectREFR* TESObjectREFR_Is3DCritical_AsActor(TESObjectREFR* form)
{
    return form->cFormType == 0x41 ? form : NULL;
}

bool TESObjectREFR::TESObjectREFR_Is3DCritical()
{
    return TESObjectREFR_Is3DCritical_AsActor(this) == NULL ? true : false;
}
}   // namespace ns_TESObjectREFR_Is3DCritical

// @f4 0x1403f6d40  shared/tesforms/world/TESObjectREFR.cpp:9400
namespace ns_TESObjectREFR_IsWorkshopNPC {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t, uint64_t, uint64_t);
extern uint64_t WNPC_Command_KW_pForm;
extern uint64_t WNPC_Caravan_KW_pForm;
extern uint64_t WNPC_Move_KW_pForm;

uint8_t TESObjectREFR_IsWorkshopNPC(int64_t self)

{
  int64_t *value1;
  char value2;

  value1 = (int64_t *)(self + 0x50);
  value2 = (char)((*reinterpret_cast<const StoredCallback1*>((*(int64_t *)(self + 0x50) + 8)))((uint64_t)(value1), (uint64_t)(WNPC_Command_KW_pForm), (uint64_t)(0)));
  if (value2 == '\0') {
    value2 = (char)((*reinterpret_cast<const StoredCallback2*>((*value1 + 8)))((uint64_t)(value1), (uint64_t)(WNPC_Caravan_KW_pForm), (uint64_t)(0)));
    if (value2 == '\0') {
      value2 = (char)((*reinterpret_cast<const StoredCallback3*>((*value1 + 8)))((uint64_t)(value1), (uint64_t)(WNPC_Move_KW_pForm), (uint64_t)(0)));
      if (value2 == '\0') {
        return 0;
      }
    }
  }
  return 1;
}
}   // namespace ns_TESObjectREFR_IsWorkshopNPC

// @f4 0x1403f6db0  shared/tesforms/world/TESObjectREFR.cpp:9409
namespace ns_TESObjectREFR_HasKeyword {
extern "C" void ExtraDataList_ApplyKeywordOverrides_bool(void* self, void* arg, uint8_t flag);

struct VTable {
    uint64_t unk_field_1[197];
    bool (*func628)(void* self);
};

struct TESObjectREFR {
    uint64_t unk_field_2[10];
    VTable* vtable;
};

extern "C" void TESObjectREFR_HasKeyword(TESObjectREFR* self, void* apKeyword)
{
    VTable* vtable = *reinterpret_cast<VTable**>(reinterpret_cast<uint8_t*>(self) - 0x50);
    TESObjectREFR* base = reinterpret_cast<TESObjectREFR*>(reinterpret_cast<uint8_t*>(self) - 0x50);
    bool result = vtable->func628(base);
    if (apKeyword != nullptr) {
        ExtraDataList_ApplyKeywordOverrides_bool(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xB0), apKeyword, static_cast<uint8_t>(result));
    }
}
}   // namespace ns_TESObjectREFR_HasKeyword

// @f4 0x1403f6e00  shared/tesforms/world/TESObjectREFR.cpp:9642
namespace ns_TESObjectREFR_HasEffectKeyword {
class TESObjectREFR;

class TESObjectREFR
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual unsigned __int64 V125();
public:
    void HasEffectKeyword(unsigned __int64 auiArg1);
};

void MagicTarget_HasEffectWithKeyword(unsigned __int64, unsigned __int64, unsigned int);

void TESObjectREFR::HasEffectKeyword(unsigned __int64 apKeyword)
{
	unsigned __int64 r0 = V125();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	MagicTarget_HasEffectWithKeyword(v0, apKeyword, 0);
	return;
	}
}
}   // namespace ns_TESObjectREFR_HasEffectKeyword

// @f4 0x1403f7040  shared/tesforms/world/TESObjectREFR.cpp:9501
namespace ns_TESObjectREFR_AddKeyword {

class ExtraDataList {
public:
    void AddKeywordOverride(const BGSKeyword& arKeyword, bool abAdd);
    void RemoveKeywordOverride(const BGSKeyword& arKeyword);
    bool GetKeywordOverride(const BGSKeyword& arKeyword, bool& arbAdded) const;
    // Inline in the game; the helper's name is assumed.
    bool HasRemovableKeywordOverride(const BGSKeyword& arKeyword) const {
        bool bAdded = false;
        return GetKeywordOverride(arKeyword, bAdded) && !bAdded;
    }
};

// TESForm and the bases of TESObjectREFR before IKeywordFormBase (0x50 bytes, primary vtable).
class TESForm {
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk28();
    virtual void Unk30();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(unsigned int auiChangeFlags);   // 0x68

    char pad08[0x48];
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;   // 0x08
};

class TESObjectREFR : public TESForm, public IKeywordFormBase {
public:
    void AddKeyword(const BGSKeyword* apKeyword);
    void PostKeywordsModified();

    char pad58[0xa8];
    ExtraDataList* spExtraList;   // 0x100
};

// src: PC_PDB_2019 0x1403f7040
void TESObjectREFR::AddKeyword(const BGSKeyword* apKeyword)
{
    if (!apKeyword)
        return;
    if (!HasKeyword(apKeyword, 0)) {
        spExtraList->AddKeywordOverride(*apKeyword, true);
        AddChange(0x80000000);
        return PostKeywordsModified();
    }
    if (spExtraList->HasRemovableKeywordOverride(*apKeyword)) {
        spExtraList->RemoveKeywordOverride(*apKeyword);
        PostKeywordsModified();
    }
}
}   // namespace ns_TESObjectREFR_AddKeyword

// @f4 0x1403f70e0  shared/tesforms/world/TESObjectREFR.cpp:9532
namespace ns_TESObjectREFR_RemoveKeyword {
// addr: 0x1403f70e0
// src: reasoned (keyword override toggle on a reference)

struct Keyword;
struct ExtraList;

struct KeywordSource {
    virtual void v00();
    virtual bool HasKeyword(const Keyword* kw, void* extra);
};

struct TESObjectREFR {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void MarkChanged(uint32_t flags);

    uint8_t pad08[0x48];
    KeywordSource src50;
    uint8_t pad58[0xa8];
    ExtraList* spExtraList;
    void RemoveKeyword(const Keyword* kw);
};

void ExtraDataList_AddKeywordOverride(ExtraList* list, const Keyword& kw, bool flag);
bool ExtraDataList_GetKeywordOverride(ExtraList* list, const Keyword& kw, bool& out);
void ExtraDataList_RemoveKeywordOverride(ExtraList* list, const Keyword& kw);
void TESObjectREFR_PostKeywordsModified(TESObjectREFR* ref);

void TESObjectREFR::RemoveKeyword(const Keyword* kw)
{
    if (kw) {
        if (src50.HasKeyword(kw, 0)) {
            ExtraDataList_AddKeywordOverride(spExtraList, *kw, false);
            MarkChanged(0x80000000);
        } else {
            bool v = false;
            if (!ExtraDataList_GetKeywordOverride(spExtraList, *kw, v) || !v)
                return;
            ExtraDataList_RemoveKeywordOverride(spExtraList, *kw);
        }
        TESObjectREFR_PostKeywordsModified(this);
    }
}
}   // namespace ns_TESObjectREFR_RemoveKeyword

// @f4 0x1403f7180  shared/tesforms/world/TESObjectREFR.cpp:9564
namespace ns_TESObjectREFR_ModifyKeyword {
class BGSKeyword;
// Reasoned: picks one of two implementations by the flag.
struct TESObjectREFR
{
    void TESObjectREFR_AddKeyword(void* value);
    void TESObjectREFR_RemoveKeyword(void* value);
    void TESObjectREFR_ModifyKeyword(void* value, bool flag);
};

void TESObjectREFR::TESObjectREFR_ModifyKeyword(void* apKeyword, bool aAddKeyword)
{
    if (aAddKeyword)
        TESObjectREFR_AddKeyword(apKeyword);
    else
        TESObjectREFR_RemoveKeyword(apKeyword);
}
}   // namespace ns_TESObjectREFR_ModifyKeyword

// @f4 0x1403f71a0  shared/tesforms/world/TESObjectREFR.cpp:9578
namespace ns_TESObjectREFR_PostKeywordsModified {
class Actor;
class TESFurniture;
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 0 };


class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
    BSReadWriteLock* pLock;
};


class BaseExtraList
{
public:
    bool RemoveExtra(unsigned char aucType) throw();
    BSExtraData* pHead;
    void* pTail;
    void* pFlags;
};

class ExtraDataList
{
public:
    bool RemoveExtra(unsigned char aucType)
    {
        BSAutoWriteLock lock(ExtraRWLock);
        return BaseList.RemoveExtra(aucType);
    }
    void CreateFurnitureEntryData(const IKeywordFormBase& arKeywords, IO_TASK_PRIORITY aePriority);

    uint64_t uiRefCount;
    BaseExtraList BaseList;
    BSReadWriteLock ExtraRWLock;
};

class RefBases20 { public: virtual ~RefBases20(); char pad[0x28]; };

class TESObjectREFR : public TESForm, public RefBases20, public IKeywordFormBase
{
public:
    void PostKeywordsModified();
    bool IsFurniture() const;
    char pad58[0xa8];
    ExtraDataList* spExtraList;
    char pad108[8];
};

class Actor : public TESObjectREFR
{
public:
    bool QFlag1() const { return (uiFlags >> 1) & 1; }
    char pad110[0x32c];
    uint32_t uiFlags;
};

class FurnitureBases { public: virtual ~FurnitureBases(); char pad[0xd0]; };
class TESFurniture : public FurnitureBases, public IKeywordFormBase {};

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
    TESFurniture* GetDefaultFrameFurniture();
}

// src: PC_PDB_2019 0x1403f71a0
// After a keyword change: drop the reference's furniture entry data when it is furniture, a flagged actor or an actor
// in power armor, rebuild it from the power armor frame's keywords or its own, then mark the form changed.
void TESObjectREFR::PostKeywordsModified()
{
    Actor* pActor = (cFormType == 0x41) ? static_cast<Actor*>(this) : 0;
    bool bPowerArmor = pActor && PowerArmor::QActorInPowerArmor(*pActor);
    if (IsFurniture() || (pActor && (pActor->QFlag1() || bPowerArmor)))
    {
        spExtraList->RemoveExtra(0xd4);
        const IKeywordFormBase* pKeywords = bPowerArmor ? PowerArmor::GetDefaultFrameFurniture() : static_cast<const IKeywordFormBase*>(this);
        if (pKeywords)
            spExtraList->CreateFurnitureEntryData(*pKeywords, IO_TASK_PRIORITY_DEFAULT);
    }
    AddChange((int)0x80000000);
}
}   // namespace ns_TESObjectREFR_PostKeywordsModified

// @f4 0x1403f7280  shared/tesforms/world/TESObjectREFR.cpp:9599
struct TESObjectREFR_SetAttractionActive_Part;
void ExtraDataList_RemoveIgnoredAttractionKeyword(TESObjectREFR_SetAttractionActive_Part* part, void* value);
void ExtraDataList_AddIgnoredAttractionKeyword(TESObjectREFR_SetAttractionActive_Part* part, void* value);

// Reasoned: one of two operations on the part at 0x100, chosen by the flag.
struct TESObjectREFR_SetAttractionActive_Owner
{
    void TESObjectREFR_SetAttractionActive(void* value, bool flag);

    uint8_t             unk000[0x100];
    TESObjectREFR_SetAttractionActive_Part* part; // 0x100
};

void TESObjectREFR_SetAttractionActive_Owner::TESObjectREFR_SetAttractionActive(void* value, bool flag)
{
    if (flag)
        ExtraDataList_RemoveIgnoredAttractionKeyword(part, value);
    else
        ExtraDataList_AddIgnoredAttractionKeyword(part, value);
}

// @f4 0x1403f7380  shared/tesforms/world/TESObjectREFR.cpp:20584
namespace ns_TESObjectREFR_IsFlightAvoidanceArea {
extern "C" {
    extern void* FlightAvoidAreaObjDO_pForm;
}


class TESBoundObject;
struct TESObjectREFR {
    uint64_t unk00[0xe0 / 8];
    TESBoundObject* data_pObjectReference;
};

extern "C" bool TESObjectREFR_IsFlightAvoidanceArea(const TESObjectREFR* self) {
    void* target = self->data_pObjectReference;
    bool result = (FlightAvoidAreaObjDO_pForm == target);
    return result;
}
}   // namespace ns_TESObjectREFR_IsFlightAvoidanceArea

// @f4 0x1403f73a0  shared/tesforms/world/TESObjectREFR.cpp:9658
uint64_t BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

bool TESObjectREFR_IsDragonLandMarker(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0xe0);
    const uint64_t callResult1 = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0xd8);
    return value1 == value3;
}

// @f4 0x1403f73d0  shared/tesforms/world/TESObjectREFR.cpp:9664
namespace ns_TESObjectREFR_IsDragonCrashMarker {
uint64_t BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

bool TESObjectREFR_IsDragonCrashMarker(const TESObjectREFR* self)
{
    const uint64_t value1 = reinterpret_cast<uint64_t>(self->data.pObjectReference);
    const uint64_t callResult1 = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0xe0);
    return value1 == value3;
}
}   // namespace ns_TESObjectREFR_IsDragonCrashMarker

// @f4 0x1403f7400  shared/tesforms/world/TESObjectREFR.cpp:9670
class TESObjectREFR;

bool TESObjectREFR_DoesFloat(const TESObjectREFR*)
{
    return false;
}

// @f4 0x1403f74a0  shared/tesforms/world/TESObjectREFR.cpp:16311
namespace ns_TESObjectREFR_GetInteraction {
uint64_t ExtraDataList_GetInteraction(uint64_t);

bool TESObjectREFR_GetInteraction(const TESObjectREFR* self, uint64_t arspOut)
{
    const uint64_t value1 = reinterpret_cast<uint64_t>(self->spExtraList.pPtr);
    ExtraDataList_GetInteraction(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arspOut);
    return value3 != static_cast<uint64_t>(0);
}
}   // namespace ns_TESObjectREFR_GetInteraction

// @f4 0x1403f74d0  shared/tesforms/world/TESObjectREFR.cpp:16322
namespace ns_TESObjectREFR_GetInteractionExtra {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct ExtraData;
class BSExtraData;
struct BaseExtraList {
    BSExtraData* pHead;
};
// Find the entry of a type.
ExtraData* BaseExtraList_GetExtraData(BaseExtraList* entries, uint8_t type) throw();

// The extra-data list of a reference: entries, then their lock.
struct ExtraDataList {
    void* vftable;                       // 00
    BaseExtraList entries;   // 08
    char pad10[0x10];
    ReadWriteLock lock;         // 20

    ExtraData* GetByType(uint8_t type)
    {
        ReadLockGuard guard(&lock);
        return BaseExtraList_GetExtraData(&entries, type);
    }
};

struct TESObjectREFR {
    char pad00[0x100];
    ExtraDataList* extraList;  // 100

    ExtraData* TESObjectREFR_GetInteractionExtra();
};

// The reference's extra data of type 0xA9, if any.
ExtraData* TESObjectREFR::TESObjectREFR_GetInteractionExtra()
{
    return extraList->GetByType(0xa9);
}
}   // namespace ns_TESObjectREFR_GetInteractionExtra

// @f4 0x1403f7520  shared/tesforms/world/TESObjectREFR.cpp:23700
namespace ns_TESObjectREFR_DisableInputForPlayer {
// src: PC_PDB_2019 0x1403f7520

class BSInputEnableLayer { public: unsigned int m_uiUserEvent; };

struct DisableLambda { char const** reason; void* self; };
struct DisableFunctor { void* vptr; DisableLambda* lambda; };

extern "C" {
    unsigned int BSInputEnableLayer_DecRef(void* p);
    void MemoryManager_UpdateInitState(void* a, unsigned int* b);
    void MemoryManager_Deallocate(void* cbuf, void* p, bool clear);
    void ExtraDataList_GetInputEnableLayer(ExtraDataList* self, void* out);
    void ExtraDataList_SetInputEnableLayer(ExtraDataList* self, void const* in);
    bool BSInputEnableManager_AllocateNewLayerImpl(BSInputEnableManager* self, void* out, void const* fn);
    void BSInputEnableManager_EnableUserEvent(BSInputEnableManager* self, unsigned int, unsigned int, bool, int);
    extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    extern char BSInputEnableManager_DebugNameFunctor_lambda_9011be17_vftable[];
}

class LayerPtr {
public:
    BSInputEnableLayer* ptr;
    LayerPtr() throw() : ptr(0) {}
    ~LayerPtr() throw() {
        BSInputEnableLayer* p = ptr;
        if (p && BSInputEnableLayer_DecRef(p) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
        }
    }
    operator bool() const throw() { return ptr != 0; }
};

class TESObjectREFR {
public:
    void** vtbl;
    char pad0[0x100 - 8];
    ExtraDataList* pExtraList;
    void DisableInputForPlayer(char const* reason, unsigned int flags) throw();
};

void TESObjectREFR::DisableInputForPlayer(char const* astrDisableReason, unsigned int auiDisableFlags) throw()
{
    LayerPtr penableLayer;
    ExtraDataList_GetInputEnableLayer(this->pExtraList, &penableLayer);

    if (!penableLayer) {
        DisableLambda lam;
        lam.reason = &astrDisableReason;
        lam.self = this;
        DisableFunctor fn;
        fn.vptr = BSInputEnableManager_DebugNameFunctor_lambda_9011be17_vftable;
        fn.lambda = &lam;
        BSInputEnableManager_AllocateNewLayerImpl((BSInputEnableManager*)BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, &penableLayer, &fn);
        if (!penableLayer) return;
        ((void (*)(TESObjectREFR*, unsigned int))vtbl[0x68/8])(this, 0x80000000);
        ExtraDataList_SetInputEnableLayer(this->pExtraList, &penableLayer);
        if (!penableLayer) return;
    }
    BSInputEnableManager_EnableUserEvent((BSInputEnableManager*)BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, penableLayer.ptr->m_uiUserEvent, auiDisableFlags, false, 1);
}
}   // namespace ns_TESObjectREFR_DisableInputForPlayer

// @f4 0x1403f7750  shared/tesforms/world/TESObjectREFR.cpp:12986
namespace ns_TESObjectREFR_SaveRagDollData {
extern "C" void ExtraDataList_SetRagDollData(void* self, void* arg);

struct VTable {
    uint64_t unk_field_1[140];
    void* (*func460)(void* self);
};

class ExtraDataList;
struct TESObjectREFR {
    VTable* vtable;
    uint64_t unk_field_2[31];
    ExtraDataList* spExtraList;
};

extern "C" void TESObjectREFR_SaveRagDollData(TESObjectREFR* self)
{
    void* result = self->vtable->func460(self);
    if (result != nullptr) {
        ExtraDataList_SetRagDollData(self->spExtraList, self);
    }
}
}   // namespace ns_TESObjectREFR_SaveRagDollData

// @f4 0x1403f7790  shared/tesforms/world/TESObjectREFR.cpp:12994
namespace ns_TESObjectREFR_RestoreRagDollData {
struct LOADED_REF_DATA { void* f00; void* target; };
class TESFileArray;
class TESBoundObject;
struct TESObjectREFR {
    void* f00;
    TESFileArray* SourceFiles;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* mLock;
    void* pSinksA_pBuffer;
    void* f70;
    void* f78;
    void* pPendingRegistersA_pBuffer;
    void* f88;
    void* f90;
    void* pPendingUnregistersA_pBuffer;
    void* fA0;
    void* fA8;
    void* fB0;
    TESObjectCELL* pParentCell;
    void* fC0;
    void* fC8;
    void* fD0;
    void* fD8;
    TESBoundObject* data_pObjectReference;
    void* fE8;
    LOADED_REF_DATA* pLoadedData; void* fF8; void* component;
    void RestoreRagDollData(void* target);
};
extern __declspec(thread) TESObjectREFR* TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) void* TESObjectREFR_pBackgroundLoading3D;
void* ExtraDataList_GetRagDollData(void*);
void RagDollData_UpdateReferenceFromData(void*, TESObjectREFR*);
void ExtraDataList_SetRagDollDataFromCopy(void*, void*);
void TESObjectREFR::RestoreRagDollData(void* pragdata)
{
    void* current = this == TESObjectREFR_pBackgroundLoadingRef ? TESObjectREFR_pBackgroundLoading3D : (pLoadedData ? pLoadedData->target : 0);
    if (current) {
        if (!pragdata) pragdata = ExtraDataList_GetRagDollData(component);
        if (pragdata) RagDollData_UpdateReferenceFromData(pragdata, this);
    } else if (pragdata) {
        ExtraDataList_SetRagDollDataFromCopy(component, pragdata);
    }
}
}   // namespace ns_TESObjectREFR_RestoreRagDollData

// @f4 0x1403f7830  shared/tesforms/world/TESObjectREFR.cpp:15649
namespace ns_TESObjectREFR_AddQuestAlias {
class BGSRefAlias;
class TESQuest;
class ExtraDataList;

// Stores an extra-data entry built from the three values in the list.
void ExtraDataList_AddAliasToExtraInstanceArray(ExtraDataList* list, void* first, void* second, void* third);

// Form with an extra-data list at +0x100; slot 13 records changed save-game data.
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void AddChange(uint32_t changeFlags);

    ExtraDataList* GetExtraList() { return *reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(this) + 0x100); }

    void TESObjectREFR_AddQuestAlias(void* first, void* second, void* third);
};

// Marks the form changed, then stores the values in its extra-data list.
void TESObjectREFR::TESObjectREFR_AddQuestAlias(void* apQuest, void* apAlias, void* apPackArrayA)
{
    AddChange(0x80000000);
    ExtraDataList_AddAliasToExtraInstanceArray(GetExtraList(), apQuest, apAlias, apPackArrayA);
}
}   // namespace ns_TESObjectREFR_AddQuestAlias

// @f4 0x1403f7890  shared/tesforms/world/TESObjectREFR.cpp:19908
namespace ns_TESObjectREFR_RemoveQuestAlias {
class BGSRefAlias;
// TESObjectREFR_RemoveQuestAlias: hands a_value to the object's data and, when the object has a tracker, records
// a_value in the tracker under the data's current key.

struct DataKey
{
    DataKey() {}

    unsigned int value;
};

struct ExtraDataList
{
    void ExtraDataList_RemoveAliasFromExtraInstanceArray(void* a_value);
    DataKey ExtraDataList_GetOriginalReferenceHandle();
};

struct BGSInventoryList
{
    void BGSInventoryList_RemoveQuestAlias(const DataKey& a_key, void* a_value);
};

struct TESObjectREFR
{
    void TESObjectREFR_RemoveQuestAlias(void* a_value);

    unsigned char pad000[0xf8];
    BGSInventoryList* tracker;
    ExtraDataList* data;
};

void TESObjectREFR::TESObjectREFR_RemoveQuestAlias(void* apRefAlias)
{
    if (apRefAlias) {
        data->ExtraDataList_RemoveAliasFromExtraInstanceArray(apRefAlias);
        if (tracker) {
            tracker->BGSInventoryList_RemoveQuestAlias(data->ExtraDataList_GetOriginalReferenceHandle(), apRefAlias);
        }
    }
}
}   // namespace ns_TESObjectREFR_RemoveQuestAlias

// @f4 0x1403f78f0  shared/tesforms/world/TESObjectREFR.cpp:19063
void TESObjectREFR_InitLeveledItems(void*);
void TESObjectREFR_InitScripts(void*);
void TESObjectREFR_InitFromContainerExtra(void*);
void TESObjectREFR_AddAliasContainerToInventory(void*);

void TESObjectREFR_AddAliasInventory(void* apArg1)
{
    TESObjectREFR_AddAliasContainerToInventory(apArg1);
    TESObjectREFR_InitLeveledItems(apArg1);
    TESObjectREFR_InitFromContainerExtra(apArg1);
    TESObjectREFR_InitScripts(apArg1);
}

// @f4 0x1403f7930  shared/tesforms/world/TESObjectREFR.cpp:15640


extern "C" {
    struct ExtraData;
    struct ExtraDataList;

    ExtraData* ExtraDataList_GetExtraAliasInstanceArray(const ExtraDataList* param_list);
}

bool TESObjectREFR::HasAlias() const
{
    struct UnkStruct {
        uint64_t unk_field_1;
        uint64_t unk_field_2;
        uint64_t unk_field_3;
        uint64_t unk_field_4;
        uint64_t unk_field_5;
        uint64_t unk_field_6;
        uint64_t unk_field_7;
        uint64_t unk_field_8;
        uint64_t unk_field_9;
        uint64_t unk_field_10;
        uint64_t unk_field_11;
        uint64_t unk_field_12;
        uint64_t unk_field_13;
        uint64_t unk_field_14;
        uint64_t unk_field_15;
        uint64_t unk_field_16;
        uint64_t unk_field_17;
        uint64_t unk_field_18;
        uint64_t unk_field_19;
        uint64_t unk_field_20;
        uint64_t unk_field_21;
        uint64_t unk_field_22;
        uint64_t unk_field_23;
        uint64_t unk_field_24;
        uint64_t unk_field_25;
        uint64_t unk_field_26;
        uint64_t unk_field_27;
        uint64_t unk_field_28;
        uint64_t unk_field_29;
        uint64_t unk_field_30;
        uint64_t unk_field_31;
        uint64_t unk_field_32;
        ExtraDataList* extraDataList;
    };

    UnkStruct* self = (UnkStruct*)this;
    return ExtraDataList_GetExtraAliasInstanceArray(self->extraDataList) != nullptr;
}


// @f4 0x1403f7960  shared/tesforms/world/TESObjectREFR.cpp:15657
namespace ns_TESObjectREFR_ForEachAlias {
class ExtraDataList;
class IAliasFunctor;

void ExtraDataList_ForEachAliasInExtraInstanceArray(ExtraDataList* list, IAliasFunctor* functor);

// A placed object; only the extra data list (offset 0x100) is used here.  src: modding community (F4SE TESObjectREFR)
class TESObjectREFR {
public:
    void ForEachAlias(IAliasFunctor* functor);

    ExtraDataList* GetExtraDataList() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
};

// Calls the functor for every quest alias that holds this reference.  src: modding community (F4SE 0.6.23)
void TESObjectREFR::ForEachAlias(IAliasFunctor* arkFunctor)
{
    ExtraDataList_ForEachAliasInExtraInstanceArray(GetExtraDataList(), arkFunctor);
}
}   // namespace ns_TESObjectREFR_ForEachAlias

// @f4 0x1403f7980  shared/tesforms/world/TESObjectREFR.cpp:16026
// Callee: looks up one extra-data entry and returns its payload pointer.
void* ExtraDataList_GetSceneExtra(void* extraData);

// Reads one extra-data entry from the list owned by this reference.
void* TESObjectREFR_GetCurrentScene(void* self)
{
    return ExtraDataList_GetSceneExtra(*(void* *)&((fields::TESObjectREFR *)self)->spExtraList_pPtr);
}

// @f4 0x1403f79a0  shared/tesforms/world/TESObjectREFR.cpp:16034
namespace ns_TESObjectREFR_SetCurrentScene {

class TESObjectREFR;
struct Ref;
struct BGSScene { char pad[1]; };

bool BGSScene_QPlayerDialogueScene(BGSScene* data);
void TESObjectREFR_Events_SendActorForOnPCDialogueTarget(TESObjectREFR** ref);
void ExtraDataList_SetSceneExtra(void* a, TESObjectREFR* b);

class ExtraDataList;
class TESObjectREFR
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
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
    virtual void v50();
    virtual void v51();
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
    virtual void v76();
    virtual void v77();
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
    virtual void SetCurrentScene(TESObjectREFR* other);

    char pad08[0x20 - 0x08];
    HandleRefObject handleRef;   // 0x20
    char pad30[0xb0 - 0x30];
    BGSScene* data;               // 0xb0
    uint32_t flags;                        // 0xb8
    char padbc[0x100 - 0xbc];
    ExtraDataList* owner;                           // 0x100
};

struct RefPtr { TESObjectREFR* ptr; };
void TESObjectREFR::SetCurrentScene(TESObjectREFR* apScene)
{
    if (apScene)
    {
        bool ok;
        if (apScene->data)
            ok = BGSScene_QPlayerDialogueScene(apScene->data);
        else
            ok = (apScene->flags >> 5) & 1;
        if (ok)
        {
            RefPtr sp;
            sp.ptr = this;
            if (sp.ptr)
                _InterlockedIncrement(&sp.ptr->handleRef.refCount);
            TESObjectREFR_Events_SendActorForOnPCDialogueTarget(&sp.ptr);
            TESObjectREFR* p = sp.ptr;
            if (p)
            {
                HandleRefObject* r = &p->handleRef;
                if ((_InterlockedDecrement(&r->refCount) & 0x3ff) == 0)
                    r->DeleteThis();
            }
        }
    }
    ExtraDataList_SetSceneExtra(owner, apScene);
}
}   // namespace ns_TESObjectREFR_SetCurrentScene

// @f4 0x1403f7a40  shared/tesforms/world/TESObjectREFR.cpp:16008
namespace ns_TESObjectREFR_SetCurrentSceneActionComplete {
class TESObjectREFR;
extern "C" void BGSScene_SetCurrentActionComplete(void* self, void* obj, uint32_t arg);

extern "C" void TESObjectREFR_SetCurrentSceneActionComplete(TESObjectREFR* self, uint32_t aeType)
{
    void* result = reinterpret_cast<void*(*)(void*)>((*reinterpret_cast<void***>(self))[0x2E0 / 8])(self);
    if (result != nullptr) {
        BGSScene_SetCurrentActionComplete(result, self, aeType);
    }
}
}   // namespace ns_TESObjectREFR_SetCurrentSceneActionComplete

// @f4 0x1403f7a80  shared/tesforms/world/TESObjectREFR.cpp:16017
namespace ns_TESObjectREFR_SetSceneDialogueActionsComplete {
class TESObjectREFR;

class TESObjectREFR
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual unsigned __int64 V92();
public:
    void SetSceneDialogueActionsComplete();
};

void BGSScene_SetCurrentActionComplete(unsigned __int64, TESObjectREFR*, unsigned int);

void TESObjectREFR::SetSceneDialogueActionsComplete()
{
	unsigned __int64 r0 = V92();
	if (r0)
	{
	BGSScene_SetCurrentActionComplete(r0, this, SAT_DIALOGUE);
	}
	unsigned __int64 r2 = V92();
	if (r2)
	{
	BGSScene_SetCurrentActionComplete(r2, this, SAT_NPC_RESPONSE_DIALOGUE);
	}
	unsigned __int64 r4 = V92();
	if (r4)
	{
	BGSScene_SetCurrentActionComplete(r4, this, SAT_RADIO);
	}
	unsigned __int64 r6 = V92();
	if (r6)
	{
	BGSScene_SetCurrentActionComplete(r6, this, SAT_PLAYER_DIALOGUE);
	return;
	}
}
}   // namespace ns_TESObjectREFR_SetSceneDialogueActionsComplete

// @f4 0x1403f81c0  shared/tesforms/world/TESObjectREFR.cpp:15761
namespace ns_TESObjectREFR_GetExclusiveBranch {

BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* list);

// The say-to-topic-info extra data: the topic info at +0x28.  src: reasoned name (registry getter)
struct ExtraSayToTopicInfo {
    char unknown000[0x28];
    TESTopicInfo* topicInfo;
};

// A reference with its extra data list at +0x100.  src: reasoned name
struct TESObjectREFR {
    char unknown000[0x100];
    ExtraDataList* spExtraList;

    TESTopicInfo* TESObjectREFR_GetExclusiveBranch();
};

// The topic info this reference was told to say, if any.
TESTopicInfo* TESObjectREFR::TESObjectREFR_GetExclusiveBranch()
{
    ExtraSayToTopicInfo* extra = (ExtraSayToTopicInfo*)GetSayToTopicInfoExtraData(spExtraList);
    if (extra)
        return extra->topicInfo;
    return 0;
}
}   // namespace ns_TESObjectREFR_GetExclusiveBranch

// @f4 0x1403f81f0  shared/tesforms/world/TESObjectREFR.cpp:15772
uint64_t ExtraDataList_GetSayToExtra(uint64_t);

void TESObjectREFR_SetExclusiveBranch(uint64_t self, uint64_t apExclusiveBranch)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x100);
    const uint64_t callResult1 = ExtraDataList_GetSayToExtra(value1);
    if (callResult1 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(callResult1 + 0x28) = apExclusiveBranch;
    return;
}

// @f4 0x1403f8220  shared/tesforms/world/TESObjectREFR.cpp:15808
namespace ns_TESObjectREFR_StopCurrentDialogue {
class ExtraDataList;
class DialogueItem;
class SubtitleManager;
class TESObjectREFR;
struct TESQuest;

enum TOPIC_INFO_RESULT_SCRIPT { TIR_NONE = 0, TIR_YES = 1 };

class ExtraSayToTopicInfo
{
    uint8_t pad0[0x20];
public:
    DialogueItem* pDialogueItem;
    uint8_t pad28[8];
    BSSoundHandle sound;
};
class QueuedPromoteQuestTask;
struct TESQuest
{
    uint8_t pad0[0xf4];
    union {
        uint8_t flagsF4;
        volatile uint8_t vflagsF4;
    };
    uint8_t padF5[0x1db];
    QueuedPromoteQuestTask* spPromoteTask;
};
class DialogueItem
{
    uint8_t pad0[0x18];
public:
    TESTopicInfo* pInfo;
    TESTopic* pTopic;
    TESQuest* pTopicInfo;
    void RunStartSceneOnEndResult();
    void RunResult(TOPIC_INFO_RESULT_SCRIPT result, bool force);
};
struct NestedInfo
{
    uint8_t pad0[0x44];
    union {
        uint8_t flags44;
        volatile uint8_t vflags44;
    };
};
class ExtraDataList
{
    uint8_t pad0[0x100];
public:
    DialogueItem* GetExtraSayToTopicDialogueItem();
};
class SubtitleManager
{
public:
    void HideSubtitle(TESObjectREFR* refr);
};
struct TESForm
{
    uint8_t pad0[0x28];
    uint32_t flags28;
};

BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* list);
bool BSSoundHandle_IsValid(BSSoundHandle* sound);
void BSSoundHandle_Stop(BSSoundHandle* sound);
TESForm* TESTopic_GetSceneforTopic(void* arg);
void TESObjectREFR_SetSayToTopic(TESObjectREFR* refr, unsigned int value);
void* TESObjectREFR_SetSayToTopicInfo(TESObjectREFR* refr, unsigned int a, unsigned int b, unsigned int c);

extern void* BSSoundHandle_NullHandle[];
extern void* BSTSingletonSDMBase_pinstanceS_SubtitleManager;

class TESObjectREFR
{
    uint8_t pad0[0xf8];
public:
    ExtraDataList* pExtraList;
    virtual void StopCurrentDialogue(bool aForce);
private:
    void TalkingSequenceStop();
};

struct REFRVTable
{
    uint8_t pad0[0x2e0];
    TESForm* (*GetDialogueTarget)(TESObjectREFR*);
};

// src: PC_PDB_2019 0x1403f8220
void TESObjectREFR::StopCurrentDialogue(bool aForce)
{
    ExtraSayToTopicInfo* extra = (ExtraSayToTopicInfo*)GetSayToTopicInfoExtraData(pExtraList);
    if (extra)
    {
        if (BSSoundHandle_IsValid(&extra->sound))
        {
            if (extra->sound.IsPlaying())
                BSSoundHandle_Stop(&extra->sound);
            extra->sound.Release(true);
            *(void**)&extra->sound = BSSoundHandle_NullHandle[0];
        }
        if (extra->pDialogueItem)
        {
            extra->pDialogueItem->RunStartSceneOnEndResult();
            ((SubtitleManager*)BSTSingletonSDMBase_pinstanceS_SubtitleManager)->HideSubtitle(this);
        }
        DialogueItem* item = pExtraList->GetExtraSayToTopicDialogueItem();
        if (item)
        {
            TESQuest* topic = item->pTopicInfo;
            if (topic)
            {
                if ((topic->flagsF4 & 1) != 0)
                {
                    unsigned char hi = topic->vflagsF4 >> 7;
                    if (((hi & 1) == 0) && topic->spPromoteTask == 0)
                {
                    item->RunResult(TIR_YES, false);
                    NestedInfo* nested = (NestedInfo*)item->pInfo;
                    if (nested)
                    {
                        unsigned char n = nested->vflags44 >> 6;
                        if ((n & 1) != 0)
                        {
                            if ((((REFRVTable*)*(void**)this)->GetDialogueTarget)(this))
                            {
                                void* other = item->pTopic;
                                TESForm* form = (((REFRVTable*)*(void**)this)->GetDialogueTarget)(this);
                                if (form == TESTopic_GetSceneforTopic(other))
                                    (((REFRVTable*)*(void**)this)->GetDialogueTarget)(this)->flags28 |= 0x100000;
                            }
                        }
                    }
                    }
                }
            }
        }
        this->TalkingSequenceStop();
    }
    TESObjectREFR_SetSayToTopic(this, 0);
    TESObjectREFR_SetSayToTopicInfo(this, 0, 0, 0);
}
}   // namespace ns_TESObjectREFR_StopCurrentDialogue

// @f4 0x1403f8390  shared/tesforms/world/TESObjectREFR.cpp:15779
namespace ns_TESObjectREFR_FadeCurrentDialogue {
struct SoundHandle {
    bool BSSoundHandle_IsValid() const;
    bool BSSoundHandle_IsPlaying() const;
    bool BSSoundHandle_FadeOutAndRelease(unsigned short milliseconds);
};
struct TopicExtra {
    char extraHeader[0x20];
    DialogueItem* item;
    char responseInfo[8];
    SoundHandle sound;
    char playbackState[0x17];
    float fadeSeconds;
};
struct ExtraDataList {
    TopicExtra* ExtraDataList_GetSayToExtra() const;
};
struct ActorData {
    char actorState[0xb8];
    unsigned int flags;
};
struct TESObjectREFR;
struct ReferenceVTable {
    void* baseMethods[92];
    ActorData* (*getActorData)(TESObjectREFR*);
};
struct TESObjectREFR {
    ReferenceVTable* methods;
    char formAndReferenceData[0xf8];
    ExtraDataList* extraList;
    void FadeCurrentDialogue();
};
struct SubtitleManager { void HideSubtitle(TESObjectREFR* speaker); };
struct PlayerState { char characterData[0xe00]; unsigned char dialogueFlags; };
struct DialogueManager { char dialogueData[0x53]; bool finished; };
extern SubtitleManager* BSTSingletonSDMBase_pinstanceS_SubtitleManager;
extern PlayerState* pPlayer_2;
extern DialogueManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern int iAIVoicefileFadeOut_uValue_str;

// src: PC_PDB_2019 0x1403f8390
void TESObjectREFR::FadeCurrentDialogue() {
    TopicExtra* extra = extraList->ExtraDataList_GetSayToExtra();
    if (extra && extra->sound.BSSoundHandle_IsValid() && extra->sound.BSSoundHandle_IsPlaying()) {
        extra->sound.BSSoundHandle_FadeOutAndRelease(static_cast<unsigned short>(iAIVoicefileFadeOut_uValue_str));
        BSTSingletonSDMBase_pinstanceS_SubtitleManager->HideSubtitle(this);
        extra->fadeSeconds = iAIVoicefileFadeOut_uValue_str * 0.001f;
        if (extra->item->QOnLastResponse()) {
            extra->item->SetCurrentResponse(0);
            ActorData* actor = methods->getActorData(this);
            if (actor)
                actor->flags &= ~0x400u;
            pPlayer_2->dialogueFlags &= ~0x20;
            BSTSingletonSDMBase_pinstanceS_MenuTopicManager->finished = true;
        }
    }
}
}   // namespace ns_TESObjectREFR_FadeCurrentDialogue

// @f4 0x1403f8540  shared/tesforms/world/TESObjectREFR.cpp:6040
namespace ns_TESObjectREFR_GetScale {
struct TESNPC {
    uint8_t base[0x1a];
    uint8_t cFormType;
};

class TESObjectREFR {
public:
    virtual void Unknown000();
    virtual void Unknown001();
    virtual void Unknown002();
    virtual void Unknown003();
    virtual void Unknown004();
    virtual void Unknown005();
    virtual void Unknown006();
    virtual void Unknown007();
    virtual void Unknown008();
    virtual void Unknown009();
    virtual void Unknown010();
    virtual void Unknown011();
    virtual void Unknown012();
    virtual void Unknown013();
    virtual void Unknown014();
    virtual void Unknown015();
    virtual void Unknown016();
    virtual void Unknown017();
    virtual void Unknown018();
    virtual void Unknown019();
    virtual void Unknown020();
    virtual void Unknown021();
    virtual void Unknown022();
    virtual void Unknown023();
    virtual void Unknown024();
    virtual void Unknown025();
    virtual void Unknown026();
    virtual void Unknown027();
    virtual void Unknown028();
    virtual void Unknown029();
    virtual void Unknown030();
    virtual void Unknown031();
    virtual void Unknown032();
    virtual void Unknown033();
    virtual void Unknown034();
    virtual void Unknown035();
    virtual void Unknown036();
    virtual void Unknown037();
    virtual void Unknown038();
    virtual void Unknown039();
    virtual void Unknown040();
    virtual void Unknown041();
    virtual void Unknown042();
    virtual void Unknown043();
    virtual void Unknown044();
    virtual void Unknown045();
    virtual void Unknown046();
    virtual void Unknown047();
    virtual void Unknown048();
    virtual void Unknown049();
    virtual void Unknown050();
    virtual void Unknown051();
    virtual void Unknown052();
    virtual void Unknown053();
    virtual void Unknown054();
    virtual void Unknown055();
    virtual void Unknown056();
    virtual void Unknown057();
    virtual void Unknown058();
    virtual void Unknown059();
    virtual void Unknown060();
    virtual void Unknown061();
    virtual void Unknown062();
    virtual void Unknown063();
    virtual void Unknown064();
    virtual void Unknown065();
    virtual void Unknown066();
    virtual void Unknown067();
    virtual void Unknown068();
    virtual void Unknown069();
    virtual void Unknown070();
    virtual void Unknown071();
    virtual void Unknown072();
    virtual void Unknown073();
    virtual void Unknown074();
    virtual void Unknown075();
    virtual void Unknown076();
    virtual void Unknown077();
    virtual void Unknown078();
    virtual void Unknown079();
    virtual void Unknown080();
    virtual void Unknown081();
    virtual void Unknown082();
    virtual void Unknown083();
    virtual void Unknown084();
    virtual void Unknown085();
    virtual void Unknown086();
    virtual void Unknown087();
    virtual void Unknown088();
    virtual void Unknown089();
    virtual void Unknown090();
    virtual void Unknown091();
    virtual void Unknown092();
    virtual void Unknown093();
    virtual void Unknown094();
    virtual void Unknown095();
    virtual void Unknown096();
    virtual void Unknown097();
    virtual void Unknown098();
    virtual void Unknown099();
    virtual void Unknown100();
    virtual void Unknown101();
    virtual void Unknown102();
    virtual void Unknown103();
    virtual void Unknown104();
    virtual void Unknown105();
    virtual void Unknown106();
    virtual void Unknown107();
    virtual void Unknown108();
    virtual void Unknown109();
    virtual void Unknown110();
    virtual void Unknown111();
    virtual void Unknown112();
    virtual void Unknown113();
    virtual void Unknown114();
    virtual void Unknown115();
    virtual void Unknown116();
    virtual void Unknown117();
    virtual void Unknown118();
    virtual void Unknown119();
    virtual void Unknown120();
    virtual void Unknown121();
    virtual void Unknown122();
    virtual void Unknown123();
    virtual void Unknown124();
    virtual void Unknown125();
    virtual void Unknown126();
    virtual void Unknown127();
    virtual void Unknown128();
    virtual void Unknown129();
    virtual void Unknown130();
    virtual void Unknown131();
    virtual void Unknown132();
    virtual void Unknown133();
    virtual void Unknown134();
    virtual void Unknown135();
    virtual void Unknown136();
    virtual void Unknown137();
    virtual void Unknown138();
    virtual void Unknown139();
    virtual void Unknown140();
    virtual void Unknown141();
    virtual void Unknown142();
    virtual void Unknown143();
    virtual void Unknown144();
    virtual void* GetWeapon();

    uint8_t pad[0xe0 - 8];
    TESNPC* data_pObjectReference;
    uint8_t reserved[0x108 - 0xe8];
    uint16_t usRefScale;
public:
    float GetScale();
};

float TESNPC_GetHeight(TESNPC* form, TESObjectREFR* actor, void* weapon);

extern const float real_3c23d70a;

// Scales the actor's level by a constant, and by the form's modifier when it is of type 0x2d.
float TESObjectREFR::GetScale()
{
    float value = (float)usRefScale * real_3c23d70a;
    TESNPC* form = data_pObjectReference;
    if (form && form->cFormType == 0x2d) {
        value *= TESNPC_GetHeight(form, this, GetWeapon());
    }
    return value;
}
}   // namespace ns_TESObjectREFR_GetScale

// @f4 0x1403f8760  shared/tesforms/world/TESObjectREFR.cpp:10017
namespace ns_TESObjectREFR_GetStartingAngle {
extern "C" {
    void ExtraDataList_GetStartingAngle(void* param1, void* param2, void* param3);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    void* unk_field_100;
};

void* TESObjectREFR_GetStartingAngle(TargetObject* self, void* unk_arg1) {
    void* param1 = self->unk_field_100;
    void* param2 = unk_arg1;
    void* param3 = self;

    ExtraDataList_GetStartingAngle(param1, param2, param3);

    return unk_arg1;
}
}   // namespace ns_TESObjectREFR_GetStartingAngle

// @f4 0x1403f8790  shared/tesforms/world/TESObjectREFR.cpp:10022
namespace ns_TESObjectREFR_GetStartingLocation {
extern "C" {
    void ExtraDataList_GetStartingLocation(void* param1, void* param2, void* param3);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    void* unk_field_100;
};

void* TESObjectREFR_GetStartingLocation(TargetObject* self, void* unk_arg1) {
    void* param1 = self->unk_field_100;
    void* param2 = unk_arg1;
    void* param3 = self;

    ExtraDataList_GetStartingLocation(param1, param2, param3);

    return unk_arg1;
}
}   // namespace ns_TESObjectREFR_GetStartingLocation

// @f4 0x1403f88e0  shared/tesforms/world/TESObjectREFR.cpp:10048
namespace ns_TESObjectREFR_EnsureStartingPosition {
extern "C" void BSReadWriteLock_LockForRead(void* lock) throw();
extern "C" void BSReadWriteLock_UnlockRead(void* lock) throw();
extern "C" bool BaseExtraList_HasExtra(void* data, uint8_t type) throw();


struct BSReadLocker {
    BSReadLocker(BSReadWriteLock* lock) : lock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSReadLocker()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
    BSReadWriteLock* lock;
};

struct BaseExtraList {
    uint8_t unk00[8];
    uint8_t data;
    uint8_t pad09[0x17];
    BSReadWriteLock lock;
};

class TESObjectREFR {
public:
    void EnsureStartingPosition();
    bool CanBeMoved();

    uint8_t unk20[0xE0];
    uint8_t pad100[0x20];
    BaseExtraList* spExtraList;
    uint8_t padF8[0x260];
};

extern "C" char NiPoint3_ZERO[];

// src: PC_PDB_2019 0x1403f88e0
void TESObjectREFR::EnsureStartingPosition()
{
    bool canMove = CanBeMoved() || (unk20[0x19] & 1) != 0;
    TESObjectREFR* starting = unk20[0x1A] == 0x41 ? this : nullptr;
    if (!starting && canMove) {
        BaseExtraList* extraList = spExtraList;
        uint8_t hasExtra;
        {
            BSReadLocker locker(&extraList->lock);
            hasExtra = BaseExtraList_HasExtra(&extraList->data, 0xE);
        }
        if (!hasExtra) {
            typedef void (*MoveFn)(TESObjectREFR*, const char*);
            MoveFn fn = reinterpret_cast<MoveFn>(reinterpret_cast<uint64_t**>(this)[0][0x358 / 8]);
            fn(this, NiPoint3_ZERO);
        }
    }
}
}   // namespace ns_TESObjectREFR_EnsureStartingPosition

// @f4 0x1403f8980  shared/tesforms/world/TESObjectREFR.cpp:10063
namespace ns_TESObjectREFR_CanBeMoved {
// src: PC_PDB_2019 0x1403f8980
// TESObjectREFR::CanBeMoved()

extern "C" void* PowerArmor_GetFurnitureKeyword();

struct TESDataHandler {
    bool IsFormIDCreated(unsigned int id);
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct TESObjectREFR {
    bool IsMarker() const;
    bool CanBeMoved();
};

struct KeywordVTable {
    void* slot0;
    bool (*slot1)(void* self, void* kw, void* unused);
};

bool TESObjectREFR::CanBeMoved()
{
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(*(unsigned int*)(this + 0x14)))
        return true;

    int ft = *(unsigned char*)((char*)(*(void**)(this + 0xe0)) + 0x1a);

    switch (ft) {
    case 0x25:
    case 0x28:
    case 0x29:
    case 0x37:
        return false;
    case 0x24:
        if (IsMarker())
            break;
        return false;
    case 0x2a: {
        void* kw = PowerArmor_GetFurnitureKeyword();
        KeywordVTable* vt = *(KeywordVTable**)(this + 0x50);
        if (vt->slot1(this + 0x50, kw, 0))
            break;
        return false;
    }
    default:
        break;
    }
    return true;
}
}   // namespace ns_TESObjectREFR_CanBeMoved

// @f4 0x1403f8a40  shared/tesforms/world/TESObjectREFR.cpp:10094
namespace ns_TESObjectREFR_IsDynamic {
class hknpBody;

// src: PC_PDB_2019 (struct name)
struct hknpBodyId {
    uint32_t serialAndIndex;
};

// src: PC_PDB_2019 (class name)
class bhkNPCollisionObject {
public:
    // src: PC_PDB_2019 0x141d7f7c0
    hknpBodyId GetBodyId() const;
    // src: PC_PDB_2019 0x141d7f660
    const hknpBody* GetBody() const;
};

// src: PC_PDB_2019 (class name)
class hknpBody {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t flags;
};

namespace bhkUtilFunctions {
    // src: PC_PDB_2019 0x141d8ce70
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* object);
}


// src: PC_PDB_2019 (class name)
class TESForm {
public:
    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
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
    virtual void Unk_32();
    virtual void Unk_33();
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
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    uint64_t sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class Actor;

// src: PC_PDB_2019 (class name)
class TESObjectREFR : public TESForm {
public:
    // src: PC_PDB_2019 0x140405e50
    virtual NiAVObject* Get3D() const;

    // src: PC_PDB_2019 0x14047fc20
    DoorTeleportData* GetTeleport() const;
    // src: PC_PDB_2019 0x1403f8a40
    bool IsDynamic() const;

    // src: reasoned name
    const Actor* AsActor() const;

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    TESForm* objectReference;
    uint64_t unkE8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    ExtraDataList* extraList;
};

class Actor : public TESObjectREFR {
};

inline const Actor* TESObjectREFR::AsActor() const
{
    return formType == 0x41 ? static_cast<const Actor*>(this) : 0;
}

bool TESObjectREFR::IsDynamic() const
{
    bool dynamic = false;
    NiAVObject* object = Get3D();
    if (object) {
        if (objectReference->formType == 0x20) {
            dynamic = !GetTeleport() && !(objectReference->formType == 0x20 && (formFlags & 0x100));
        } else if (AsActor() || extraList->GetPrimitive()) {
            dynamic = true;
        } else {
            bhkNPCollisionObject* collision = bhkUtilFunctions::FindFirstCollisionObject(object);
            if (collision && collision->GetBodyId().serialAndIndex != 0x7FFFFFFF) {
                dynamic = (collision->GetBody()->flags & 5) == 0;
            }
        }
    }
    return dynamic;
}
}   // namespace ns_TESObjectREFR_IsDynamic

// @f4 0x1403f8b20  shared/tesforms/world/TESObjectREFR.cpp:9815
namespace ns_TESObjectREFR_GetLight {
class TESObjectREFR;
// Callee: looks up one extra-data entry and passes its payload to the functor.
uint8_t ExtraDataList_GetLight(void* extraData, void* functor);

// Forwards the functor to the extra-data list owned by this reference.
uint8_t TESObjectREFR_GetLight(const TESObjectREFR* self, void* arLightOut)
{
    return ExtraDataList_GetLight(*(void* *)&((fields::TESObjectREFR *)self)->spExtraList_pPtr, arLightOut);
}
}   // namespace ns_TESObjectREFR_GetLight

// @f4 0x1403f8b40  shared/tesforms/world/TESObjectREFR.cpp:9822
namespace ns_TESObjectREFR_HasLight {
// TESObjectREFR_HasLight: tests flag 0x29 of the object's shared data while holding the data's read lock.


void BSReadWriteLock_LockForRead(ReadWriteLock* a_lock) throw();
void BSReadWriteLock_UnlockRead(ReadWriteLock* a_lock) throw();

struct ScopedReadLock
{
    explicit ScopedReadLock(ReadWriteLock* a_lock) throw() : lock(a_lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ScopedReadLock() throw()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    ReadWriteLock* lock;
};

struct BaseExtraList
{
    unsigned char pad00[0x18];
};

bool BaseExtraList_HasExtra(BaseExtraList* a_flags, unsigned char a_flag) throw();

struct ExtraDataList
{
    void* unk00;
    BaseExtraList ExtraData;
    ReadWriteLock lock;
};

struct TESObjectREFR
{
    unsigned char pad000[0x100];
    ExtraDataList* spExtraList;
    bool HasLight();
};

bool TESObjectREFR::HasLight()
{
    ExtraDataList* shared = spExtraList;
    ScopedReadLock locker(&shared->lock);
    return BaseExtraList_HasExtra(&shared->ExtraData, 0x29);
}
}   // namespace ns_TESObjectREFR_HasLight

// @f4 0x1403f8b90  shared/tesforms/world/TESObjectREFR.cpp:9830
namespace ns_TESObjectREFR_SetLight {
// src: PC_PDB_2019 0x1403f8b90

extern "C" {
    extern const float real_3f800000;
}

struct NiRefObject {
    void**        vptr;
    volatile long refCount;
};

static inline void addRef(void* p) throw()
{
    _InterlockedIncrement(&((NiRefObject*)p)->refCount);
}

static inline void releaseRef(void* p) throw()
{
    NiRefObject* rc = (NiRefObject*)p;
    long count0 = _InterlockedDecrement(&rc->refCount);
    if (count0 == 0)
        ((void (*)(NiRefObject*))rc->vptr[1])(rc);
}

class NiLight;

template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() { if (m_pObject) releaseRef(m_pObject); }
    operator T*() const throw() { return m_pObject; }
};

struct REFR_LIGHT {
    NiPointer<NiLight> light;
    NiPointer<BSLight> bsLight;
    float              fDimmer;
};

struct ExtraDataList {
    ExtraLight* SetLight(const REFR_LIGHT&) throw();
};

class TESObjectREFR {
public:
    char pad0[0x100];
    ExtraDataList* spExtraList;
    void SetLight(NiLight* pLight, BSLight* pBSLight) throw();
};

void ExtraDataList_SetLight(ExtraDataList*, REFR_LIGHT*);

void TESObjectREFR::SetLight(NiLight* pLight, BSLight* pBSLight) throw()
{
    REFR_LIGHT l;

    if (pLight) {
        addRef(pLight);
        l.light.m_pObject = pLight;
    }

    BSLight* old = l.bsLight.m_pObject;
    if (old != pBSLight) {
        if (pBSLight) addRef(pBSLight);
        l.bsLight.m_pObject = pBSLight;
        if (old) releaseRef(old);
    }

    l.fDimmer = real_3f800000;
    ExtraDataList_SetLight(spExtraList, &l);
}
}   // namespace ns_TESObjectREFR_SetLight

// @f4 0x1403f8c40  shared/tesforms/world/TESObjectREFR.cpp:9842
namespace ns_TESObjectREFR_SetLightState {
struct NiAVObject;

// Scene-graph object; vtable slot 6 is IsFadeNode, slot 45 is SetAppCulled.
struct NiAVObject
{
    virtual void unknownVirtual00() {}
    virtual void unknownVirtual01() {}
    virtual void unknownVirtual02() {}
    virtual void unknownVirtual03() {}
    virtual void unknownVirtual04() {}
    virtual void unknownVirtual05() {}
    virtual BSFadeNode* IsFadeNode() { return nullptr; }   // src: PDB 1.10.155
    virtual void unknownVirtual07() {}
    virtual void unknownVirtual08() {}
    virtual void unknownVirtual09() {}
    virtual void unknownVirtual10() {}
    virtual void unknownVirtual11() {}
    virtual void unknownVirtual12() {}
    virtual void unknownVirtual13() {}
    virtual void unknownVirtual14() {}
    virtual void unknownVirtual15() {}
    virtual void unknownVirtual16() {}
    virtual void unknownVirtual17() {}
    virtual void unknownVirtual18() {}
    virtual void unknownVirtual19() {}
    virtual void unknownVirtual20() {}
    virtual void unknownVirtual21() {}
    virtual void unknownVirtual22() {}
    virtual void unknownVirtual23() {}
    virtual void unknownVirtual24() {}
    virtual void unknownVirtual25() {}
    virtual void unknownVirtual26() {}
    virtual void unknownVirtual27() {}
    virtual void unknownVirtual28() {}
    virtual void unknownVirtual29() {}
    virtual void unknownVirtual30() {}
    virtual void unknownVirtual31() {}
    virtual void unknownVirtual32() {}
    virtual void unknownVirtual33() {}
    virtual void unknownVirtual34() {}
    virtual void unknownVirtual35() {}
    virtual void unknownVirtual36() {}
    virtual void unknownVirtual37() {}
    virtual void unknownVirtual38() {}
    virtual void unknownVirtual39() {}
    virtual void unknownVirtual40() {}
    virtual void unknownVirtual41() {}
    virtual void unknownVirtual42() {}
    virtual void unknownVirtual43() {}
    virtual void unknownVirtual44() {}
    virtual void SetAppCulled(bool) {}                      // src: PDB 1.10.155

    char reserved[0x100];
    struct FlagsBlock
    {
        unsigned __int64 Flags;
    } m_uFlags;                                             // src: PDB 1.10.155
};


struct TESObjectREFR
{
    void SetLightState(NiAVObject* apObj, bool abStateOn);   // src: PDB 1.10.155
};

extern "C" NiAVObject* BSUtilities_GetObjectByName(NiAVObject* object, const char* name, bool traverse, bool search);
extern "C" void BSFadeNode_UpdateGeomArray(BSFadeNode* node, int updateFlags);

extern const char FixedStrings_strLightOff[];   // "LightOff"
extern const char FixedStrings_strLightOn[];   // "LightOn"

void TESObjectREFR::SetLightState(NiAVObject* apObj, bool abStateOn)
{
    if (apObj == nullptr)
        return;

    if (NiAVObject* lightOff = BSUtilities_GetObjectByName(apObj, FixedStrings_strLightOff, true, true))
        lightOff->SetAppCulled(abStateOn);

    if (NiAVObject* lightOn = BSUtilities_GetObjectByName(apObj, FixedStrings_strLightOn, true, true))
        lightOn->SetAppCulled(!abStateOn);

    if (((unsigned char)(apObj->m_uFlags.Flags >> 14) & 1) != 0)
    {
        if (BSFadeNode* fadeNode = apObj->IsFadeNode())
            BSFadeNode_UpdateGeomArray(fadeNode, -1);
    }
}
}   // namespace ns_TESObjectREFR_SetLightState

// @f4 0x1403f8cf0  shared/tesforms/world/TESObjectREFR.cpp:9868
// Callee: looks up one extra-data entry and passes its payload to the functor.
uint8_t ExtraDataList_GetSpellEffectLight(void* extraData, void* functor);

// Forwards the functor to the extra-data list owned by this reference.
uint8_t TESObjectREFR_GetSpellEffectLight(void* self, void* functor)
{
    return ExtraDataList_GetSpellEffectLight(*(void* *)&((fields::TESObjectREFR *)self)->spExtraList_pPtr, functor);
}

// @f4 0x1403f8d10  shared/tesforms/world/TESObjectREFR.cpp:9875
namespace ns_TESObjectREFR_HasSpellEffectLight {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

bool BaseExtraList_HasExtra(void* list, uint8_t keyword) throw();

struct ExtraDataList
{
    char pad0[8];
    char list[0x18];                       // 0x08
    BSReadWriteLock ExtraRWLock;        // 0x20
};

struct TESObjectREFR
{
    char pad[0x100];
    ExtraDataList* spExtraList;                  // 0x100

    bool TESObjectREFR_HasSpellEffectLight();
};

bool TESObjectREFR::TESObjectREFR_HasSpellEffectLight()
{
    ExtraDataList* d = spExtraList;
    BSAutoWriteLock guard(&d->ExtraRWLock);
    return BaseExtraList_HasExtra(d->list, 0x3f);
}
}   // namespace ns_TESObjectREFR_HasSpellEffectLight

// @f4 0x1403f8d60  shared/tesforms/world/TESObjectREFR.cpp:9882
namespace ns_TESObjectREFR_SetSpellEffectLight {
// A reference-counted engine object whose second vtable slot destroys it.
// src: reasoned name (count at +8, second vtable slot).
struct NiRefObject {
    virtual void Unused00();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;      // +0x08
};

// Two references and a weight handed to the helper by address.
// src: reasoned name (the helper may replace either reference).
struct REFR_LIGHT {
    NiRefObject* spLight;       // +0x00
    NiRefObject* spBSLight;      // +0x08
    float fWantDimmer;           // +0x10
};

// The object whose member at +0x100 is passed to the helper.  src: reasoned name.
struct Owner {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    NiRefObject* member;     // +0x100
};

extern "C" void ExtraDataList_SetSpellEffectLight(void* manager, REFR_LIGHT* refs);

// Adds the held reference to the owner's member at unit weight.  src: reasoned name (call site).
void AddWeightedReference(Owner* owner, NiRefObject* pLight)
{
    REFR_LIGHT light;
    light.spLight = nullptr;
    light.spBSLight = nullptr;
    if (pLight)
    {
        _InterlockedIncrement((long*)&pLight->m_uiRefCount);
        light.spLight = pLight;
    }
    light.fWantDimmer = 1.0f;
    ExtraDataList_SetSpellEffectLight(owner->member, &light);

    NiRefObject* second = light.spBSLight;
    if (second)
    {
        if (_InterlockedDecrement((long*)&second->m_uiRefCount) == 0)
            second->DeleteThis();
    }
    NiRefObject* first = light.spLight;
    if (first)
    {
        if (_InterlockedDecrement((long*)&first->m_uiRefCount) == 0)
            first->DeleteThis();
    }
}
}   // namespace ns_TESObjectREFR_SetSpellEffectLight

// @f4 0x1403f8de0  shared/tesforms/world/TESObjectREFR.cpp:9892
namespace ns_TESObjectREFR_UpdateRefLight {
struct SceneNode;
struct MainState;
struct Object;
struct SceneNodeHolder;
struct TESObjectLIGH;

struct NiRefObject
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    long m_uiRefCount;
};

struct REFR_LIGHT
{
    NiRefObject* spLight;
    NiRefObject* spBSLight;
};

struct LightStorage
{
    REFR_LIGHT data;
    uint64_t unk10;
    uint64_t unk18;
};

struct SceneNodeHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    SceneNode* node;
};

struct TESObjectLIGH
{
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

struct RefrVTable
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228() = 0;
    virtual void unk230() = 0;
    virtual void unk238() = 0;
    virtual void unk240() = 0;
    virtual void unk248() = 0;
    virtual void unk250() = 0;
    virtual void unk258() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void unk270() = 0;
    virtual void unk278() = 0;
    virtual void unk280() = 0;
    virtual void unk288() = 0;
    virtual void unk290() = 0;
    virtual void unk298() = 0;
    virtual void unk2a0() = 0;
    virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;
    virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;
    virtual void unk2c8() = 0;
    virtual void unk2d0() = 0;
    virtual void unk2d8() = 0;
    virtual void unk2e0() = 0;
    virtual void unk2e8() = 0;
    virtual void unk2f0() = 0;
    virtual void unk2f8() = 0;
    virtual void unk300() = 0;
    virtual void unk308() = 0;
    virtual void unk310() = 0;
    virtual void unk318() = 0;
    virtual void unk320() = 0;
    virtual void unk328() = 0;
    virtual void unk330() = 0;
    virtual void unk338() = 0;
    virtual void unk340() = 0;
    virtual void unk348() = 0;
    virtual void unk350() = 0;
    virtual void unk358() = 0;
    virtual void unk360() = 0;
    virtual void unk368() = 0;
    virtual void unk370() = 0;
    virtual void unk378() = 0;
    virtual void unk380() = 0;
    virtual void unk388() = 0;
    virtual void unk390() = 0;
    virtual void unk398() = 0;
    virtual void unk3a0() = 0;
    virtual void unk3a8() = 0;
    virtual void unk3b0() = 0;
    virtual void unk3b8() = 0;
    virtual void unk3c0() = 0;
    virtual void unk3c8() = 0;
    virtual void unk3d0() = 0;
    virtual void unk3d8() = 0;
    virtual void unk3e0() = 0;
    virtual void unk3e8() = 0;
    virtual void unk3f0() = 0;
    virtual void unk3f8() = 0;
    virtual void unk400() = 0;
    virtual void unk408() = 0;
    virtual void unk410() = 0;
    virtual void unk418() = 0;
    virtual void unk420() = 0;
    virtual void unk428() = 0;
    virtual void unk430() = 0;
    virtual void unk438() = 0;
    virtual void unk440() = 0;
    virtual void unk448() = 0;
    virtual void unk450() = 0;
    virtual void unk458() = 0;
    virtual SceneNodeHolder* unk460() = 0;
};

struct TESObjectREFR : RefrVTable
{
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t pParentCell;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    TESObjectLIGH* data_pObjectReference;
    uint64_t unke8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    Object* spExtraList;
};

extern "C" MainState* appMain;

bool Main_IsRoomVisible(MainState* main, SceneNode* node);
uint8_t ExtraDataList_GetSpellEffectLight(void* list, void* lightData);
void TESObjectLIGH_Update_REFR_LIGHT(TESObjectLIGH* light, const REFR_LIGHT* lightData, TESObjectREFR* object, float delta);

// src: PC_PDB_2019 0x1403f8de0
void TESObjectREFR_UpdateRefLight(TESObjectREFR* object, float afDelta)
{
    SceneNodeHolder* holder = object->unk460();
    if (!holder)
        return;

    if (!Main_IsRoomVisible(appMain, holder->node))
        return;

    TESObjectLIGH* form = object->data_pObjectReference;
    TESObjectLIGH* light = 0;
    if (form->cFormType == 0x22)
        light = form;

    LightStorage lightData;
    lightData.data.spLight = 0;
    lightData.data.spBSLight = 0;

    if (light) {
        if (ExtraDataList_GetSpellEffectLight(object->spExtraList, &lightData.data))
            TESObjectLIGH_Update_REFR_LIGHT(light, &lightData.data, object, afDelta);
    }

    NiRefObject* first = lightData.data.spBSLight;
    if (first) {
        long decremented = _InterlockedDecrement(&first->m_uiRefCount);
        if (decremented == 0)
            first->unk08();
    }

    NiRefObject* second = lightData.data.spLight;
    if (second) {
        long decremented = _InterlockedDecrement(&second->m_uiRefCount);
        if (decremented == 0)
            second->unk08();
    }
}
}   // namespace ns_TESObjectREFR_UpdateRefLight

// @f4 0x1403f8eb0  shared/tesforms/world/TESObjectREFR.cpp:9913
namespace ns_TESObjectREFR_AddLight {
struct NiLight;
struct NiPointer_BSLight;
struct TESObjectLIGH;
struct TESObjectREFR;

typedef NiAVObject* (__fastcall* GetNodeFn)(TESObjectREFR*);
struct RefrVTable { uint8_t pad00[0x460]; GetNodeFn getNode; };
struct TESForm
{
    RefrVTable* vtbl;
    uint8_t pad08[0x8];
    uint32_t flags10;
    uint8_t pad14[0xdc];
    NiAVObject* nodeF0;
};
struct TESObjectREFR : TESForm
{
    void AddLight();
};
struct BSXFlags { uint8_t pad00[0x18]; uint32_t flags; };
struct BSSimpleListRef { void* item; void* next; };

extern void* BSShaderManager_St;
extern TESObjectREFR* pPlayer_2;

extern "C" BSXFlags* BSXFlags_Find(NiObjectNET* object);
extern "C" void BSVisit_TraverseScenegraphAVObjects_lambda_4ae5afbd(NiAVObject* object, void** visitor);
extern "C" BSSimpleListRef* ExtraDataList_GetLitWaterRefs(ExtraDataList* extraList);
extern "C" NiLight* TESObjectLIGH_GenDynamic(TESObjectLIGH* light, TESObjectREFR* refr, NiAVObject* node, bool a4, bool a5, bool a6, NiPointer_BSLight* a7, float a8, bool a9);
extern "C" void TESObjectREFR_RegisterWithPrecomputedVisibility(const TESObjectREFR* refr);

static inline uint8_t getDynBit(NiAVObject* node) {
    uint16_t v = ((uint16_t*)((uint8_t*)node + 0x20))[0];
    uint8_t sh = (uint8_t)(v >> 0xe);
    return sh & 1;
}

// src: PC_PDB_2019 0x1403f8eb0
void TESObjectREFR::AddLight()
{
    TESObjectREFR* self = this;
    uint32_t formFlags = self->flags10;
    uint32_t shifted5 = formFlags >> 5;
    bool bit5 = (shifted5 & 1) != 0;
    if (bit5) return;
    uint32_t shiftedB = formFlags >> 0xb;
    bool bitB = (shiftedB & 1) != 0;
    if (bitB) return;
    uint8_t dynBit = 0;
    bool clearDynamicFlag = false;
    NiAVObject* node = self->nodeF0;
    if (node != nullptr && (dynBit = getDynBit(node)) != 0)
    {
        uint16_t* pf = (uint16_t*)((uint8_t*)node + 0x20);
        *pf = (uint16_t)(*pf & 0xbfff);
        clearDynamicFlag = dynBit != 0;
    }

    NiAVObject* root = self->vtbl->getNode(self);
    if (root != nullptr)
    {
        NiAVObject* flagsNode = self->vtbl->getNode(self);
        BSXFlags* flags = BSXFlags_Find(flagsNode);
        uint32_t fv = 0;
        if (flags != nullptr) { fv = flags->flags; fv &= 0x800; }
        if (fv != 0 || clearDynamicFlag)
        {
            void* visitor0 = BSShaderManager_St;
            if (visitor0 != nullptr)
            {
                void* visitor1 = &visitor0;
                NiAVObject* traverseNode = self->vtbl->getNode(self);
                BSVisit_TraverseScenegraphAVObjects_lambda_4ae5afbd(traverseNode, &visitor1);
            }
        }
    }

    ExtraDataList* extraList = *(ExtraDataList**)((uint8_t*)self + 0xe0);
    if (extraList == nullptr || *(uint8_t*)((uint8_t*)extraList + 0x1a) != 0x22 || self == pPlayer_2)
        return;

    if (ExtraDataList_GetLitWaterRefs(*(ExtraDataList**)((uint8_t*)self + 0x100)) == nullptr)
        goto generate;
    if (ExtraDataList_GetLitWaterRefs(*(ExtraDataList**)((uint8_t*)self + 0x100)) == nullptr)
        return;
    BSSimpleListRef* refs = ExtraDataList_GetLitWaterRefs(*(ExtraDataList**)((uint8_t*)self + 0x100));
    if (refs->next != nullptr)
        return;
    if (refs->item != nullptr)
        return;

generate:
    NiAVObject* lightNode = self->vtbl->getNode(self);
    NiPointer_BSLight* lightPtr = nullptr;
    float brightness = 0.0f;
    TESObjectLIGH_GenDynamic((TESObjectLIGH*)extraList, self, lightNode, false, false, false, lightPtr, brightness, false);
    TESObjectREFR_RegisterWithPrecomputedVisibility(self);
}
}   // namespace ns_TESObjectREFR_AddLight

// @f4 0x1403f9030  shared/tesforms/world/TESObjectREFR.cpp:9971
namespace ns_TESObjectREFR_RemoveLight {

class NiLight : public NiRefObject {
};


// src: PC_PDB_2019 (REFR_LIGHT)
struct REFR_LIGHT {
    NiPointer<NiLight> spLight;
    NiPointer<NiRefObject> spOwner;
    unsigned char pad[8];
};

// src: PC_PDB_2019 0x14008fe20 / 0x14008ae40 / 0x140094820 / 0x140094810
class ExtraDataList {
public:
    bool GetSpellEffectLight(REFR_LIGHT& arLight) const throw();
    bool GetLight(REFR_LIGHT& arLight) const throw();
    void RemoveSpellEffectLightPtr() throw();
    void RemoveLightPtr() throw();
};

// src: PC_PDB_2019 0x142809820
namespace BSPreCulledObjects {
void RemoveVisibilityCallBackForObj(NiAVObject* apObject) throw();
}
// src: PC_PDB_2019 0x1427af590
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    void UnregisterDynamicObject(NiAVObject* apObject) throw();
};
}
// src: PC_PDB_2019 0x14280fd90
class ShadowSceneNode {
public:
    void RemoveLight(NiLight* apLight) throw();
};
// src: PC_PDB_2019 0x1404233e0
struct RemoveLightVisitor { bool bRemove; };
void BSVisit_TraverseScenegraphAVObjects_lambda_6436565b(NiAVObject* apRoot, const RemoveLightVisitor& arVisitor) throw();

extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern ShadowSceneNode* BSShaderManager_St;

// src: PC_PDB_2019 (TESObjectREFR).  Virtual slots this unit does not call are placeholders.
class TESObjectREFR {
public:
    virtual void VF000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void VF028(); virtual void VF030(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void VF190(); virtual void VF198();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void VF260(); virtual void VF268(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
    virtual void VF380(); virtual void VF388(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
    virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void VF458();
    virtual NiAVObject* Get3D() const throw();

    void RemoveLight(bool abMagic) throw();

    unsigned char unk008[0x100 - 8];
    ExtraDataList* pExtraList;
};

// src: PC_PDB_2019 0x1403f9030
void TESObjectREFR::RemoveLight(bool abMagic) throw()
{
    REFR_LIGHT lightData;
    bool ok = abMagic ? pExtraList->GetSpellEffectLight(lightData)
                      : pExtraList->GetLight(lightData);
    if (ok && lightData.spLight) {
        BSPreCulledObjects::RemoveVisibilityCallBackForObj((NiAVObject*)(NiLight*)lightData.spLight);
        BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->UnregisterDynamicObject((NiAVObject*)(NiLight*)lightData.spLight);
        BSShaderManager_St->RemoveLight(lightData.spLight);
        if (abMagic) {
            pExtraList->RemoveSpellEffectLightPtr();
        } else {
            pExtraList->RemoveLightPtr();
        }
        lightData.spLight = 0;
        lightData.spOwner = 0;
    }
    RemoveLightVisitor visitor;
    memset(&visitor, 0, sizeof(visitor));
    BSVisit_TraverseScenegraphAVObjects_lambda_6436565b(Get3D(), visitor);
}
}   // namespace ns_TESObjectREFR_RemoveLight

// @f4 0x1403f9150  shared/tesforms/world/TESObjectREFR.cpp:10119
namespace ns_TESObjectREFR_GetActionFlag {
class TESObjectREFR;
// Callee: looks up an entry of an extra-data list and returns its flag byte.
uint8_t ExtraDataList_GetActionFlag(void* extraData);

// Reads the extra-data list owned by this reference and forwards to the list.
uint8_t TESObjectREFR_GetActionFlag(TESObjectREFR* self)
{
    void* extraData = *(void* *)&((fields::TESObjectREFR *)self)->spExtraList_pPtr;
    return ExtraDataList_GetActionFlag(extraData);
}
}   // namespace ns_TESObjectREFR_GetActionFlag

// @f4 0x1403f9170  shared/tesforms/world/TESObjectREFR.cpp:10124
// Callee: looks up an entry of an extra-data list and compares its flag byte with a mask.
uint8_t ExtraDataList_GetAction(void* extraData, int mask);

// Reads the extra-data list owned by this reference and forwards the mask to it.
uint8_t TESObjectREFR_GetAction(void* self, int mask)
{
    void* extraData = *(void* *)&((fields::TESObjectREFR *)self)->spExtraList_pPtr;
    return ExtraDataList_GetAction(extraData, mask);
}

// @f4 0x1403f9190  shared/tesforms/world/TESObjectREFR.cpp:10129
namespace ns_TESObjectREFR_SetActionFlag {
class TESObjectREFR;
// Callee: looks up one extra-data entry and passes its payload to the functor.
void ExtraDataList_SetActionFlag(void* extraData, void* functor);

// Forwards the functor to the extra-data list owned by this reference.
void TESObjectREFR_SetActionFlag(TESObjectREFR* self, void* type)
{
    ExtraDataList_SetActionFlag(*(void* *)&((fields::TESObjectREFR *)self)->spExtraList_pPtr, type);
}
}   // namespace ns_TESObjectREFR_SetActionFlag

// @f4 0x1403f91b0  shared/tesforms/world/TESObjectREFR.cpp:10134
namespace ns_TESObjectREFR_SetAction {
struct Sub;
bool BGSSaveLoadGame_GetChange(void* table, void* obj, uint32_t mask);
bool ExtraDataList_GetAction(void* p, int id);
void ExtraDataList_SetAction(void* p, int id);
extern void* pSaveLoadGame;

class ExtraDataList;
class TESObjectREFR {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13(uint32_t m);
    virtual void v14(uint32_t m);
    char pad[0x100 - 8];
    ExtraDataList* spExtraList;

    void TESObjectREFR_SetAction(int id);
};

void TESObjectREFR::TESObjectREFR_SetAction(int type)
{
    if (type == OBJECT_ACTION_OPEN) {
        bool flag = BGSSaveLoadGame_GetChange(pSaveLoadGame, this, 0x400000);
        bool r;
        if (flag)
            r = !ExtraDataList_GetAction(spExtraList, type + 4);
        else
            r = ExtraDataList_GetAction(spExtraList, type + 4);
        if (r)
            v14(0x800000);
        else
            v13(0x800000);
    }
    ExtraDataList_SetAction(spExtraList, type);
}
}   // namespace ns_TESObjectREFR_SetAction

// @f4 0x1403f9230  shared/tesforms/world/TESObjectREFR.cpp:10149
namespace ns_TESObjectREFR_ClearAction {
extern void* pSaveLoadGame;

class ExtraDataList;
struct TESObjectREFR
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68(uint32_t arg);
    virtual void unk70(uint32_t arg);
    uint8_t data08[0xf8];
    ExtraDataList* spExtraList;
    void ClearAction(uint32_t type);
};

bool BGSSaveLoadGame_GetChange(void* global, TESObjectREFR* object, uint32_t flags);
bool ExtraDataList_GetAction(void* field, uint32_t value);
void ExtraDataList_ClearAction(void* field, uint32_t value);

void TESObjectREFR::ClearAction(uint32_t type)
{
    if (type == OBJECT_ACTION_OPEN)
    {
        bool valid = BGSSaveLoadGame_GetChange(pSaveLoadGame, this, 0x400000);
        bool apply;
        if (valid)
            apply = !ExtraDataList_GetAction(spExtraList, type + 4);
        else
            apply = ExtraDataList_GetAction(spExtraList, type + 4);

        if (apply)
            unk68(0x800000);
        else
            unk70(0x800000);
    }
    ExtraDataList_ClearAction(spExtraList, type);
}
}   // namespace ns_TESObjectREFR_ClearAction

// @f4 0x1403f92b0  shared/tesforms/world/TESObjectREFR.cpp:10164
// Callee: looks up one extra-data entry and passes its payload to the functor.
void ExtraDataList_SetActionRef(void* extraData, void* functor);

// Forwards the functor to the extra-data list owned by this reference.
void TESObjectREFR_SetActionRef(void* self, void* functor)
{
    ExtraDataList_SetActionRef(*(void* *)&((fields::TESObjectREFR *)self)->spExtraList_pPtr, functor);
}

// @f4 0x1403f92d0  shared/tesforms/world/TESObjectREFR.cpp:10171
namespace ns_TESObjectREFR_SetActionAndRef {
// TESObjectREFR_SetActionAndRef: value-change hook. For type 4 it recomputes flag 0x800000 from the type-8
// value, inverted when the manager reports flag 0x400000 for this object, then forwards the
// change to the object's data.

class ValueData;

bool ExtraDataList_GetAction(ValueData* a_data, unsigned int a_type);
void ExtraDataList_SetActionAndRef(ValueData* a_data, unsigned int a_type, void* a_value);

class FlagManager;
class TESObjectREFR;

extern FlagManager* pSaveLoadGame;

bool BGSSaveLoadGame_GetChange(FlagManager* a_manager, TESObjectREFR* a_object, unsigned int a_flag);

class TESObjectREFR
{
public:
    virtual void Unk_00(); virtual void Unk_01(); virtual void Unk_02(); virtual void Unk_03();
    virtual void Unk_04(); virtual void Unk_05(); virtual void Unk_06(); virtual void Unk_07();
    virtual void Unk_08(); virtual void Unk_09(); virtual void Unk_0a(); virtual void Unk_0b();
    virtual void Unk_0c();
    virtual void ClearFlag(unsigned int a_flag);
    virtual void SetFlag(unsigned int a_flag);

    void TESObjectREFR_SetActionAndRef(unsigned int a_type, TESObjectREFR* a_value);

    unsigned char pad008[0xf8];
    ValueData* spExtraList;
};

void TESObjectREFR::TESObjectREFR_SetActionAndRef(unsigned int aeType, TESObjectREFR* apRefIn)
{
    if (aeType == OBJECT_ACTION_OPEN) {
        bool set;
        if (BGSSaveLoadGame_GetChange(pSaveLoadGame, this, 0x400000)) {
            set = !ExtraDataList_GetAction(spExtraList, aeType + 4);
        } else {
            set = ExtraDataList_GetAction(spExtraList, aeType + 4);
        }
        if (set) {
            SetFlag(0x800000);
        } else {
            ClearFlag(0x800000);
        }
    }
    ExtraDataList_SetActionAndRef(spExtraList, aeType, apRefIn);
}
}   // namespace ns_TESObjectREFR_SetActionAndRef

// @f4 0x1403f9360  shared/tesforms/world/TESObjectREFR.cpp:10184
namespace ns_TESObjectREFR_GetActionRef {
class TESObjectREFR;
// Callee: looks up one extra-data entry and returns its payload pointer.
void* ExtraDataList_GetActionRef(void* extraData);

// Reads one extra-data entry from the list owned by this reference.
void* TESObjectREFR_GetActionRef(TESObjectREFR* self)
{
    return ExtraDataList_GetActionRef(*(void* *)&((fields::TESObjectREFR *)self)->spExtraList_pPtr);
}
}   // namespace ns_TESObjectREFR_GetActionRef

// @f4 0x1403f9380  shared/tesforms/world/TESObjectREFR.cpp:11547
namespace ns_TESObjectREFR_AddReferenceItem {
// Moves a world reference into this container's inventory: unless the reference is persistent its extra
// data is copied into a fresh list, its health is carried over, persistent references record both handles,
// and the item is added; an NPC body also brings its outfit item.

class ExtraDataList;
struct ContainerComponent;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;  // 2 once the memory manager is initialised
extern uint32_t BSUntypedPointerHandle_21_5_hNull; // the invalid reference handle

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void* AllocateDefaultAlignedBytes(size_t size);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Reference-counted extra data attached to a reference or an inventory stack.
class ExtraDataList
{
public:
    volatile long refCount;
    uint32_t unk04;
    BSExtraData* head;  // 08: first extra data record
};

void ExtraDataList_dtor(ExtraDataList* extra);
ExtraDataList* ExtraDataList_ctor(void* memory);

// Owning pointer to extra data.
struct ExtraDataPointer
{
    ExtraDataList* list;

    ExtraDataPointer(ExtraDataList* pointer = 0) : list(pointer)
    {
        if (list)
            _InterlockedIncrement(&list->refCount);
    }
    ExtraDataPointer(const ExtraDataPointer& other) : list(other.list)
    {
        if (list)
            _InterlockedIncrement(&list->refCount);
    }
    static void Release(ExtraDataList* current)
    {
        if (current && _InterlockedDecrement(&current->refCount) == 0)
        {
            ExtraDataList_dtor(current);
            FreeMemory(current);
        }
    }
    ExtraDataPointer& operator=(const ExtraDataPointer& other)
    {
        if (other.list != list)
        {
            ExtraDataList* previous = list;
            if (other.list)
                _InterlockedIncrement(&other.list->refCount);
            list = other.list;
            Release(previous);
        }
        return *this;
    }
    ExtraDataPointer& operator=(ExtraDataList* pointer)
    {
        if (pointer != list)
        {
            ExtraDataList* previous = list;
            if (pointer)
                _InterlockedIncrement(&pointer->refCount);
            list = pointer;
            Release(previous);
        }
        return *this;
    }
    void Release() { Release(list); }
};

struct TESForm
{
    void* vtable;
    uint8_t unk08[0x08];
    uint32_t flags;      // 10
    uint8_t unk14[0x06];
    uint8_t formType;    // 1a
};

struct OutfitItem
{
    uint8_t unk00[0x68];
    TESForm* item;       // 68
};

struct TESNPC : TESForm
{
    uint8_t unk20[0x1e0];
    TESForm* defaultItem;      // 200
    uint8_t unk208[0xc7];
    uint8_t category;          // 2cf

    inline TESForm* GetItem(ExtraDataList* extra);
};

struct PlayerCharacter
{
    uint8_t unk000[0xd28];
    void* pCommandTarget;   // d28
};

extern PlayerCharacter* pPlayer_2;
extern float real_3c23d70a;  // 0.01: percent to fraction
void PlayerCharacter_SetCurrentCommandTarget(PlayerCharacter* state, bool keep);

int32_t ExtraDataList_GetAmmoCount(ExtraDataList* extra);
void ExtraDataList_SetAmmoCount(ExtraDataList* extra, int32_t count);
bool RemoveCountExtraData(ExtraDataList* extra);
void ExtraDataList_DuplicateExtraListForContainer(ExtraDataList* extra, ExtraDataList* source);
bool ExtraDataList_GetExtraFlag(ExtraDataList* extra, uint32_t type);
void ExtraDataList_SetExtraFlag(ExtraDataList* extra, uint32_t type, bool value);
void ExtraDataList_ClearListFor(ExtraDataList* extra, int32_t mode);
void ExtraDataList_SetScale(ExtraDataList* extra, float health);
void ExtraDataList_CreateInstanceData(ExtraDataList* extra, TESForm* base, bool value);
void ExtraDataList_SetOriginalReferenceHandle(ExtraDataList* extra, uint32_t* handle);
void ExtraDataList_SetContainerReferenceHandle(ExtraDataList* extra, uint32_t* handle);
OutfitItem* ExtraDataList_GetInstanceData(ExtraDataList* extra);

// The item this NPC's body contributes: the one recorded in the extra data, else the default.
inline TESForm* TESNPC::GetItem(ExtraDataList* extra)
{
    OutfitItem* outfit = ExtraDataList_GetInstanceData(extra);
    return outfit ? outfit->item : defaultItem;
}

class TESObjectREFR;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* handle, TESObjectREFR* reference);
ContainerComponent* TESForm_GetFormComponent_2(TESForm* base, uint32_t type);

class TESObjectREFR
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void AddChange(uint32_t changeFlags);

    uint8_t unk08[0x08];
    uint32_t iFormFlags;               // 10
    uint8_t unk14[0x14];
    uint32_t m_uiRefCount;      // 28 (low 10 bits)
    uint8_t unk2c[0xb4];
    TESForm* data_pObjectReference;          // e0
    uint8_t unke8[0x18];
    ExtraDataList* spExtraList;     // 100
    uint16_t usRefScale;       // 108

    bool IsPersistent() const { return ((iFormFlags >> 10) & 1) != 0; }

    void TESObjectREFR_AddInventoryItem(TESForm* item, ExtraDataPointer extra, int32_t count, void* unused0, void* unused1,
                       TESObjectREFR* source);
    void TESObjectREFR_AddReferenceItem(TESObjectREFR* reference, int32_t count);
};

void TESObjectREFR::TESObjectREFR_AddReferenceItem(TESObjectREFR* apObject, int32_t aiNumber)
{
    if (!data_pObjectReference || !TESForm_GetFormComponent_2(data_pObjectReference, 0x544e4343) || !apObject)
        return;

    if (apObject == pPlayer_2->pCommandTarget)
        PlayerCharacter_SetCurrentCommandTarget(pPlayer_2, false);

    int32_t extraCount = ExtraDataList_GetAmmoCount(apObject->spExtraList);
    if (extraCount)
    {
        ExtraDataList_SetAmmoCount(apObject->spExtraList, 0);
        apObject->AddChange(0x800);
    }
    extraCount *= aiNumber;
    AddChange(0x20);

    ExtraDataPointer extra;
    extra = apObject->spExtraList;
    RemoveCountExtraData(extra.list);
    bool persistent = apObject->IsPersistent();
    TESNPC* npc = apObject->data_pObjectReference->formType == 0x2b ? static_cast<TESNPC*>(apObject->data_pObjectReference) : 0;
    if (extra.list->head)
    {
        if (!persistent)
        {
            void* memory = AllocateDefaultAlignedBytes(0x28);
            ExtraDataPointer copy(memory ? ExtraDataList_ctor(memory) : 0);
            ExtraDataList_DuplicateExtraListForContainer(copy.list, extra.list);
            if (ExtraDataList_GetExtraFlag(extra.list, EXTRA_FLAG_PLAYER_HAS_TAKEN))
                ExtraDataList_SetExtraFlag(copy.list, EXTRA_FLAG_PLAYER_HAS_TAKEN, true);
            extra = copy;
            ExtraDataList_ClearListFor(extra.list, ::ExtraDataList::CF_CONTAINER);
            copy.Release();
        }
        if (apObject->data_pObjectReference->formType != 0x2c && !(npc && (npc->category == 10 || npc->category == 11)))
            ExtraDataList_SetScale(extra.list, apObject->usRefScale * real_3c23d70a);
        ExtraDataList_CreateInstanceData(extra.list, apObject->data_pObjectReference, true);
    }
    if (persistent)
    {
        uint32_t referenceHandle;
        if (!(apObject->m_uiRefCount & 0x3ff))
            referenceHandle = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&referenceHandle, apObject);
        ExtraDataList_SetOriginalReferenceHandle(extra.list, &referenceHandle);
        uint32_t containerHandle;
        if (!(m_uiRefCount & 0x3ff))
            containerHandle = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&containerHandle, this);
        ExtraDataList_SetContainerReferenceHandle(apObject->spExtraList, &containerHandle);
        apObject->AddChange(0x400);
    }

    TESObjectREFR_AddInventoryItem(apObject->data_pObjectReference, extra, aiNumber, 0, 0, apObject);
    if (extraCount && npc)
    {
        TESObjectREFR_AddInventoryItem(npc->GetItem(extra.list), ExtraDataPointer(), extraCount, 0, 0, 0);
    }
    extra.Release();
}
}   // namespace ns_TESObjectREFR_AddReferenceItem

// @f4 0x1403f9750  shared/tesforms/world/TESObjectREFR.cpp:11638
namespace ns_TESObjectREFR_AddBoundObjectItem {
class TESBoundObject;
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock) throw();

// A reference-counted object with the count first (BSIntrusiveRefCounted) and a non-virtual destructor.
// src: reasoned name
void ExtraDataList_dtor(void* object) throw();

struct ExtraDataList {
    ~ExtraDataList() throw() { ExtraDataList_dtor(this); }

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    volatile long refCount;
};

// BSTSmartPointer<T, BSTIntrusivePolicy>.  src: modding community
struct ObjectPointer {
    ObjectPointer(const ObjectPointer& other) throw() : object(other.object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~ObjectPointer() throw()
    {
        ExtraDataList* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0)
            delete released;
    }

    ExtraDataList* object;
};

void* TESForm_GetFormComponent_2(void* container, uint32_t type) throw();

struct TESObjectREFR;
void TESObjectREFR_AddInventoryItem(TESObjectREFR* owner, void* target, ObjectPointer object, uint32_t count, void* extra, void* first,
                   void* second) throw();

// The owner's layout before +0xE0 is not known yet.
struct TESObjectREFR {
    void* GetData() const { return *(void* const*)(this + 0xE0); }
    void AddBoundObjectItem(TESBoundObject* target, ObjectPointer object, int count, TESObjectREFR* extra);
};

// Hands the object on only when the owner's data has a 'CCNT' (four-character code, bytes C C N T) entry.
void TESObjectREFR::AddBoundObjectItem(TESBoundObject* apObject, ObjectPointer aspExtra, int aiNumber, TESObjectREFR* apOldContainer)
{
    void* data = GetData();
    if (data && TESForm_GetFormComponent_2(data, 'TNCC'))
        TESObjectREFR_AddInventoryItem(this, apObject, aspExtra, aiNumber, apOldContainer, 0, 0);
}
}   // namespace ns_TESObjectREFR_AddBoundObjectItem

// @f4 0x1403fa4a0  shared/tesforms/world/TESObjectREFR.cpp:19525
namespace ns_TESObjectREFR_UniqueIDUpdate {
struct TESBoundObject {
    char padding00[0x14];
    uint32_t iFormID;
};

class ExtraDataList;
struct TESObjectREFR {
    char padding00[0x14];
    uint32_t iFormID;
    char padding18[0xc8];
    TESBoundObject* data_pObjectReference;
    char paddingE8[0x18];
    ExtraDataList* spExtraList;
};

class Handler {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Apply(Handler* origin, bool immediate,
                       TESBoundObject* reference, uint32_t mode,
                       uint32_t formId, uint16_t group);
};

void ExtraDataList_GetUniqueID(void* data, uint16_t* id, uint32_t* extra);
void ExtraDataList_SetUniqueID(void* data, uint16_t id, uint32_t extra);
void TESForm_SetFormRetainsID(TESObjectREFR* entry, bool reset);

void TESObjectREFR_Events_SendUniqueIDChange(uint16_t id, uint32_t extra, uint16_t mode, uint32_t formId, uint32_t referenceId);
void TESObjectREFR_UniqueIDUpdate(Handler* handler, TESObjectREFR* entry, int aiNumberDropped) {
    if (!entry)
        return;

    const uint32_t referenceId = entry->data_pObjectReference->iFormID;
    const uint32_t formId = entry->iFormID;
    uint16_t id = 0;
    uint32_t uioldbaseID = 0;
    ExtraDataList_GetUniqueID(entry->spExtraList, &id, &uioldbaseID);
    if (id != 0) {
        ExtraDataList_SetUniqueID(entry->spExtraList, 0, 0);
        TESForm_SetFormRetainsID(entry, true);
        TESObjectREFR_Events_SendUniqueIDChange(id, uioldbaseID, 0, formId, referenceId);
    }
    handler->Apply(handler, false, entry->data_pObjectReference, aiNumberDropped, formId, 0);
}
}   // namespace ns_TESObjectREFR_UniqueIDUpdate

// @f4 0x1403faf50  shared/tesforms/world/TESObjectREFR.cpp:11515
namespace ns_TESObjectREFR_AddWornOutfit {
struct TESObjectREFR;

struct TESObjectREFR
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    void AddWornOutfit();
};


void TESObjectREFR::AddWornOutfit()
{
    vf110();
}
}   // namespace ns_TESObjectREFR_AddWornOutfit

// @f4 0x1403faf60  shared/tesforms/world/TESObjectREFR.cpp:19039
// Does nothing (an empty override or callback).
void TESObjectREFR_AddWornOutfitImpl()
{
}

// @f4 0x1403faf70  shared/tesforms/world/TESObjectREFR.cpp:11526
namespace ns_TESObjectREFR_AddWornItem {
struct MemoryManager;
struct BoundObject;
struct InventoryList;
struct ContainerComponent;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Reference-counted extra data attached to an inventory stack.
struct ExtraDataList
{
    volatile long refCount;
};

void ExtraDataList_dtor(ExtraDataList* extra);

// Owning pointer to extra data.
struct ExtraDataPointer
{
    ExtraDataList* list;

    ExtraDataPointer(const ExtraDataPointer& other) : list(other.list)
    {
        if (list)
            _InterlockedIncrement(&list->refCount);
    }
    void Release()
    {
        ExtraDataList* current = list;
        if (current && _InterlockedExchangeAdd(&current->refCount, -1) - 1 == 0)
        {
            ExtraDataList_dtor(current);
            FreeMemory(current);
        }
    }
};

int32_t BGSInventoryList_GetCount(InventoryList* inventory, BoundObject* item);
ContainerComponent* TESForm_GetFormComponent_2(Container* container, uint32_t type);
int32_t TESContainer_GetObjectCount(ContainerComponent* component, BoundObject* item);
void BGSInventoryList_EquipItem(InventoryList* inventory, BoundObject* item, int32_t count, ExtraDataList* extra,
                   int32_t source, bool silent);

// Reference that owns an inventory or, before the inventory exists, a base container.
class TESObjectREFR
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk9A();
    virtual void Unk9B();
    virtual void Unk9C();
    virtual void Unk9D();
    virtual void Unk9E();
    virtual void Unk9F();
    virtual void UnkA0();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void UnkA3();
    virtual void UnkA4();
    virtual void UnkA5();
    virtual void UnkA6();
    virtual void InitInventoryFromContainer(ContainerComponent* component);

    char unk08[0xd8];
    Container* data_pObjectReference;
    char unke8[0x10];
    InventoryList* pInventoryList;

    void TESObjectREFR_AddInventoryItem(BoundObject* item, ExtraDataPointer extra, int32_t count, void* unused0, void* unused1,
                       void* unused2);
    bool TESObjectREFR_AddWornItem(BoundObject* item, ExtraDataPointer extra, int32_t count, bool silent, int32_t source);
};

// Adds the item to the inventory; when the inventory is first created from the base container the items are
// added through it.
bool TESObjectREFR::TESObjectREFR_AddWornItem(BoundObject* apObject, ExtraDataPointer aspExtra, int32_t aiNumber, bool abForceEquip,
                                    int32_t aEquipIndex)
{
    bool added = false;
    int32_t found = 0;
    if (apObject)
    {
        if (pInventoryList)
        {
            found = BGSInventoryList_GetCount(pInventoryList, apObject);
        }
        else if (data_pObjectReference)
        {
            ContainerComponent* component = TESForm_GetFormComponent_2(data_pObjectReference, 0x544e4343);
            if (component)
                found = TESContainer_GetObjectCount(component, apObject);
        }
    }
    if (!found)
        TESObjectREFR_AddInventoryItem(apObject, aspExtra, aiNumber, 0, 0, 0);
    if (!pInventoryList && data_pObjectReference)
    {
        ContainerComponent* component = TESForm_GetFormComponent_2(data_pObjectReference, 0x544e4343);
        if (component)
            InitInventoryFromContainer(component);
    }
    if (pInventoryList)
    {
        BGSInventoryList_EquipItem(pInventoryList, apObject, aiNumber, aspExtra.list, aEquipIndex, abForceEquip);
        added = true;
    }
    aspExtra.Release();
    return added;
}
}   // namespace ns_TESObjectREFR_AddWornItem

// @f4 0x1403fb0e0  shared/tesforms/world/TESObjectREFR.cpp:11653
// Does nothing (an empty override or callback).
void TESObjectREFR_DoTrap_TrapEntry()
{
}

// @f4 0x1403fb0f0  shared/tesforms/world/TESObjectREFR.cpp:11663
// Does nothing (an empty override or callback).
void TESObjectREFR_DoTrap_TrapData()
{
}

// @f4 0x1403fb100  shared/tesforms/world/TESObjectREFR.cpp:19116
namespace ns_TESObjectREFR_WearingObject {
class TESBoundObject;
struct Inner {
    uint8_t pad[1];
};

struct Query {
    void* key;
    int result;
    int extra;
};

struct Owner {
    uint8_t data[0xf8];
};

struct BGSInventoryList {
    uint8_t pad[0x58];
    uint8_t member58[0x20];
    uint8_t lock78[1];
};

struct TESObjectREFR {
    uint8_t pad0[0xf8];
    BGSInventoryList* pInventoryList;
    bool TESObjectREFR_WearingObject(TESBoundObject* key, uint32_t* out);
};

void BSReadWriteLock_LockForRead(void*);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4f497865(void*, void*);
void BSReadWriteLock_UnlockRead(void*);

bool TESObjectREFR::TESObjectREFR_WearingObject(TESBoundObject* apObject, uint32_t* apuiStackIndex)
{
    Query findObj;
    findObj.result = -1;
    findObj.key = apObject;
    BGSInventoryList* __restrict h = this->pInventoryList;
    (&findObj.extra)[0] = 0;
    if (h) {
        Query* qp;
        qp = &findObj;
        auto t1 = (uint8_t*)h;
        void* lock = (t1) + 0x78;
        BSReadWriteLock_LockForRead(lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4f497865(((uint8_t*)h) + 0x58, &qp);
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
    uint32_t r;
    r = findObj.result;
    if (apuiStackIndex) {
        if (r != -1) {
            *apuiStackIndex = r;
        }
    }
    return r != -1;
}
}   // namespace ns_TESObjectREFR_WearingObject

// @f4 0x1403fb380  shared/tesforms/world/TESObjectREFR.cpp:2665
namespace ns_TESObjectREFR_RegisterInventoryEventSink {
extern "C" void* TESForm_GetFormComponent_2(void* self, uint32_t type);
extern "C" void BSTEventSource_BGSInventoryListEvent_Event_RegisterSink(void* self, void* param);

struct TESObjectREFR
{
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t data_pObjectReference;
    uint64_t unkE8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
};

extern "C" void TESObjectREFR_RegisterInventoryEventSink(TESObjectREFR* self, void* apSink)
{
    if (self->pInventoryList == 0)
    {
        void* obj = (void*)self->data_pObjectReference;
        if (obj != nullptr)
        {
            void* result = TESForm_GetFormComponent_2(obj, 0x544e4343);
            if (result != nullptr)
            {
                void** vtable = (void**)self->unk00;
                typedef void (*FUN_VTABLE_FUNC)(void*, void*);
                FUN_VTABLE_FUNC func = (FUN_VTABLE_FUNC)vtable[0xA7];
                func(self, result);
            }
        }
    }

    void* target = (void*)self->pInventoryList;
    if (target != nullptr)
    {
        BSTEventSource_BGSInventoryListEvent_Event_RegisterSink(target, apSink);
    }
}
}   // namespace ns_TESObjectREFR_RegisterInventoryEventSink

// @f4 0x1403fb3f0  shared/tesforms/world/TESObjectREFR.cpp:2671
namespace ns_TESObjectREFR_UnregisterInventoryEventSink {
struct Part;
void BSTEventSource_BGSInventoryListEvent_Event_UnregisterSink(Part* part);

// An object with an optional part at +0xf8.  src: reasoned name
struct TESObjectREFR {
    char unknown000[0xf8];
    Part* pInventoryList;

    void TESObjectREFR_UnregisterInventoryEventSink();
};

// Hands the part on when there is one.
void TESObjectREFR::TESObjectREFR_UnregisterInventoryEventSink()
{
    if (pInventoryList)
        BSTEventSource_BGSInventoryListEvent_Event_UnregisterSink(pInventoryList);
}
}   // namespace ns_TESObjectREFR_UnregisterInventoryEventSink

// @f4 0x1403fb410  shared/tesforms/world/TESObjectREFR.cpp:19606
namespace ns_TESObjectREFR_GetInventoryDisplayFullName {
// TESObjectREFR_GetInventoryDisplayFullName: passes the call on to the object held at +0xF8.
// src: reasoned (name unknown)
struct BGSInventoryList {
    uint64_t mLock;  // 00

    void BGSInventoryList_GetDisplayFullName();
};

struct TESObjectREFR {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t mLock;  // 60
    uint64_t pSinksA_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pPendingRegistersA_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t pPendingUnregistersA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t data_pObjectReference;  // E0
    uint64_t unkE8;  // E8
    uint64_t pLoadedData;  // F0
    BGSInventoryList* inner;  // F8

    void TESObjectREFR_GetInventoryDisplayFullName();
};

void TESObjectREFR::TESObjectREFR_GetInventoryDisplayFullName()
{
    inner->BGSInventoryList_GetDisplayFullName();
}
}   // namespace ns_TESObjectREFR_GetInventoryDisplayFullName

// @f4 0x1403fb430  shared/tesforms/world/TESObjectREFR.cpp:18418
namespace ns_TESObjectREFR_FindAndWriteStackDataForInventoryItem_TESBoundObject {
class TESBoundObject;
class BGSInventoryList;
struct TESObjectREFR {
    uint8_t pad0[0xf8];
    BGSInventoryList* pInventoryList;
    void FindAndWriteStackDataForInventoryItem(TESBoundObject* a, void* b, void* c, void* d, bool flag);
};

void BGSInventoryList_FindAndWriteStackDataForItem_TESBoundObject(void* inner, void* a, void* b, void* c, void* d, uint8_t flag);

void TESObjectREFR::FindAndWriteStackDataForInventoryItem(TESBoundObject* apObject, void* arCompareFunc, void* arWriteFunc, void* apfObjCompFn, bool abAlwaysContinue)
{
    if (pInventoryList) {
        BGSInventoryList_FindAndWriteStackDataForItem_TESBoundObject(pInventoryList, apObject, arCompareFunc, arWriteFunc, apfObjCompFn, abAlwaysContinue);
    }
}
}   // namespace ns_TESObjectREFR_FindAndWriteStackDataForInventoryItem_TESBoundObject

// @f4 0x1403fb460  shared/tesforms/world/TESObjectREFR.cpp:18431
namespace ns_TESObjectREFR_FindAndWriteStackDataForInventoryItem {
// The object holding the wrapped component.  src: reasoned name
class BGSInventoryList;
struct TESObjectREFR
{
    uint8_t m_auGap00[0xf8];  // 0x00
    BGSInventoryList* pInventoryList;       // 0xf8
    void FindAndWriteStackDataForInventoryItem(void* arCompareFunc, void* arWriteFunc, bool abAlwaysContinue);
};

extern "C" void BGSInventoryList_FindAndWriteStackDataForItem(void* component, void* a2, void* a3, bool a4);

// Forwards the call to the wrapped component when there is one.
// src: reasoned name
void TESObjectREFR::FindAndWriteStackDataForInventoryItem(void* arCompareFunc, void* arWriteFunc, bool abAlwaysContinue)
{
    if (pInventoryList != NULL)
        BGSInventoryList_FindAndWriteStackDataForItem(pInventoryList, arCompareFunc, arWriteFunc, abAlwaysContinue);
}
}   // namespace ns_TESObjectREFR_FindAndWriteStackDataForInventoryItem

// @f4 0x1403fb480  shared/tesforms/world/TESObjectREFR.cpp:18440
namespace ns_TESObjectREFR_GetInventoryObjectCount {
// The owner searched for a conversion target.  src: reasoned name
class TESBoundObject;
class BGSInventoryList;
struct TESObjectREFR {
    char pad00[0xe0];
    TESBoundObject* data_pObjectReference;     // +0xe0
    char padE8[0x10];
    BGSInventoryList* pInventoryList;        // +0xf8
    void* GetInventoryObjectCount(void* arg);
};

extern "C" void* BGSInventoryList_GetCount(void* converter, void* arg);
extern "C" void* TESForm_GetFormComponent_2(void* converter, uint32_t type);
extern "C" void* TESContainer_GetObjectCount(void* converter, void* arg);

// Resolves the argument through the owner's converter, or through the typed
// converter when the direct one is absent.  src: reasoned name
void* TESObjectREFR::GetInventoryObjectCount(void* apObject)
{
    if (apObject == NULL)
        return NULL;

    if (pInventoryList != NULL)
        return BGSInventoryList_GetCount(pInventoryList, apObject);

    if (data_pObjectReference != NULL) {
        void* typed = TESForm_GetFormComponent_2(data_pObjectReference, 0x544e4343);
        if (typed != NULL)
            return TESContainer_GetObjectCount(typed, apObject);
    }

    return NULL;
}
}   // namespace ns_TESObjectREFR_GetInventoryObjectCount

// @f4 0x1403fb4e0  shared/tesforms/world/TESObjectREFR.cpp:19693
namespace ns_TESObjectREFR_GetInventoryCount {
struct TESObjectREFR;
struct BGSInventoryList;

class TESBoundObject;
struct TESObjectREFR
{
    uint8_t pad0[0xe0];
    TESBoundObject* data_pObjectReference;
    uint8_t pade8[0x10];
    BGSInventoryList* pInventoryList;
    int GetInventoryCount(bool abPlayableCount, bool abEquippedCount);
};

struct BGSInventoryList
{
    uint8_t pad0[0x58];
    unsigned char m58;
    uint8_t pad59[0x1f];
    unsigned char m78;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

struct StackObj20
{
    void* m0;
    int m8;
    unsigned char mc;
    unsigned char md;
};

extern "C" void* TESForm_GetFormComponent_2(void*, int);
extern "C" void* BGSInventoryItem_GetScratchItem();
extern "C" void* BSTArray_ForEach_CountInventoryFunctor(void*, void*);
extern "C" void* TESContainer_ForEachContainerObject_lambda_1ebd4f6f(void*, void*);
extern "C" void* BSReadWriteLock_LockForRead(void*);
extern "C" void* BSReadWriteLock_UnlockRead(void*);

int TESObjectREFR::GetInventoryCount(bool abPlayableCount, bool abEquippedCount)
{
    StackObj20 countInventory;
    StackObj30 tmp2;
    if (data_pObjectReference != 0)
    {
        void* result = TESForm_GetFormComponent_2(data_pObjectReference, 0x544e4343);
        if (result != 0)
        {
            countInventory.md = abEquippedCount;
            BGSInventoryList* pInventoryList2 = pInventoryList;
            countInventory.m0 = 0;
            countInventory.m8 = 0;
            countInventory.mc = abPlayableCount;
            if (pInventoryList2 != 0)
            {
                void* lock = &pInventoryList2->m78;
                BSReadWriteLock_LockForRead(lock);
                BSTArray_ForEach_CountInventoryFunctor(&pInventoryList2->m58, &countInventory);
                if (lock != 0)
                {
                    BSReadWriteLock_UnlockRead(lock);
                }
            }
            else
            {
                void* value9 = this;
                if (data_pObjectReference != 0)
                {
                    void* result5 = TESForm_GetFormComponent_2(data_pObjectReference, 0x544e4343);
                    if (result5 != 0)
                    {
                        void* result6 = BGSInventoryItem_GetScratchItem();
                        tmp2.m0 = result6;
                        tmp2.m8 = &countInventory;
                        TESContainer_ForEachContainerObject_lambda_1ebd4f6f(result5, &tmp2);
                    }
                    value9 = result5;
                }
            }
            return countInventory.m8;
        }
    }
    return -1;
}
}   // namespace ns_TESObjectREFR_GetInventoryCount

// @f4 0x1403fb5f0  shared/tesforms/world/TESObjectREFR.cpp:19706
namespace ns_TESObjectREFR_GetInventoryItemCount {
// Stand-in for the object whose 0x68 member is read.
struct SubObj68 {
    char pad[0x68];
    uint32_t value;
};

// Stand-in for the object whose 0x10 member is read.
struct SubObj10 {
    char pad[0x10];
    uint32_t value;
};

// Stand-in for the enclosing object with member pointers at 0xe0 and 0xf8.
class TESBoundObject;
class BGSInventoryList;
struct TESObjectREFR {
    char pad0[0xe0];
    TESBoundObject* data_pObjectReference;
    char pad1[0x10];
    BGSInventoryList* pInventoryList;
    int GetInventoryItemCount();
};

extern "C" void* TESForm_GetFormComponent_2(void* obj, uint32_t key);

int TESObjectREFR::GetInventoryItemCount() {
    SubObj68* first = (SubObj68*)pInventoryList;
    if (first) {
        return (int)first->value;
    }
    void* second = data_pObjectReference;
    if (second) {
        SubObj10* found = (SubObj10*)TESForm_GetFormComponent_2(second, 0x544e4343u);
        if (found) {
            return (int)found->value;
        }
    }
    return 0;
}
}   // namespace ns_TESObjectREFR_GetInventoryItemCount

// @f4 0x1403fb640  shared/tesforms/world/TESObjectREFR.cpp:18463
namespace ns_TESObjectREFR_CanUnequipObject {
class TESObjectREFR;
// Intrusive reference-counted object: vtable at +0, reference count at +8.
struct TESForm {
    void (**vtbl)(TESForm*, int);
    long refCount;
};

// Temporary filled by the lookup helper: a counted reference plus a result and a success flag.
struct PendingRef {
    uint64_t reserved;
    TESForm* ref;
    int32_t result;
    bool done;
};

bool TESContainer_ContainerCanHoldForm(TESForm* ref);
int32_t BGSEquipType_GetEquipSlotIndex(TESForm** slot, void* ctx);
void BGSObjectInstance_ctor(PendingRef* pending, TESForm** slot);
void TESObjectREFR_ForEachEquippedItem_BGSInventoryList(void* out, PendingRef* pending);

bool TESObjectREFR_CanUnequipObject(void* out, TESForm** arObject, void* apEquipSlot)
{
    TESForm* ref = *arObject;
    bool ok = ref != nullptr;
    if (ok && TESContainer_ContainerCanHoldForm(ref)) {
        int32_t result = BGSEquipType_GetEquipSlotIndex(arObject, apEquipSlot);
        PendingRef checkCanUnequip;
        BGSObjectInstance_ctor(&checkCanUnequip, arObject);
        checkCanUnequip.result = result;
        checkCanUnequip.done = true;
        TESObjectREFR_ForEachEquippedItem_BGSInventoryList(out, &checkCanUnequip);

        ok = checkCanUnequip.done;
        TESForm* held = checkCanUnequip.ref;
        if (held != nullptr && _InterlockedDecrement(&held->refCount) == 0)
            held->vtbl[0](held, 1);
    }
    return ok;
}
}   // namespace ns_TESObjectREFR_CanUnequipObject

// @f4 0x1403fb6f0  shared/tesforms/world/TESObjectREFR.cpp:18506
namespace ns_TESObjectREFR_IsObjectStackEquipped {
uint64_t TESObjectREFR_ForEachEquippedItem_IsObjectStackEquippedFunctor(uint64_t, uint64_t);

uint32_t TESObjectREFR_IsObjectStackEquipped(uint64_t self, uint64_t apObject, uint64_t auiStackID)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint8_t value3;
    };
    LocalHelperState1 isObjectStackEquipped;
    isObjectStackEquipped.value1 = apObject;
    isObjectStackEquipped.value2 = static_cast<uint32_t>(auiStackID);
    isObjectStackEquipped.value3 = 0;
    TESObjectREFR_ForEachEquippedItem_IsObjectStackEquippedFunctor(self, reinterpret_cast<uintptr_t>(&isObjectStackEquipped));
    const uint8_t value32 = isObjectStackEquipped.value3;
    return static_cast<uint32_t>(value32);
}
}   // namespace ns_TESObjectREFR_IsObjectStackEquipped

// @f4 0x1403fb720  shared/tesforms/world/TESObjectREFR.cpp:18513
namespace ns_TESObjectREFR_SetEquipStateLocked {
extern void BGSInventoryList_SetEquipStateLocked(void*, void* key, bool immediate);

// src: REASONED forwards the consumed call arguments only when the child reference is present.
void DispatchToOptionalChild(void* const* fields, void* apObject, bool abLock) {
    if (void* child = fields[31]) {
        BGSInventoryList_SetEquipStateLocked(child, apObject, abLock);
    }
}
}   // namespace ns_TESObjectREFR_SetEquipStateLocked

// @f4 0x1403fb8b0  shared/tesforms/world/TESObjectREFR.cpp:18582
namespace ns_TESObjectREFR_SendContainerChangedEvent_ExtraDataList {
class ExtraDataList;
class TESBoundObject;
extern "C" void ExtraDataList_GetUniqueID(void* self, uint16_t* id, uint32_t* count);
extern "C" uint64_t ExtraDataList_GetOriginalReferenceHandle(void* self, void* out);
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(uint64_t handle, void* out);

struct ResolvedSmartPtr {
    void* ptr;
    inline void* get() const { return ptr; }
};

struct BigVTable {
    char gap[0x398];
    void (*Send)(void* self, void* oldContainer, void* newContainer, void* base,
                 int count, uint32_t formId, uint16_t uniqueId);
};

// src: PC_PDB_2019 0x1403fb8b0
void TESObjectREFR_SendContainerChangedEvent_ExtraDataList(void* self, void* extra, void* apOldContainer, void* apNewContainer,
                   void* apBaseObject, int aiCount)
{
    uint16_t uniqueId = 0;
    uint32_t extraCount;
    uint32_t handleOut;
    ResolvedSmartPtr poriginalRef;
    uint32_t formId = 0;

    if (extra) {
        extraCount = 0;
        ExtraDataList_GetUniqueID(extra, &uniqueId, &extraCount);
        uint64_t handle = ExtraDataList_GetOriginalReferenceHandle(extra, &handleOut);
        poriginalRef.ptr = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, &poriginalRef);
        void* originalRef = poriginalRef.get();
        if (originalRef) {
            formId = *(uint32_t*)((char*)originalRef + 0x14);
            void* obj = (char*)originalRef + 0x20;
            long* counter = (long*)((char*)obj + 8);
            long previous = _InterlockedExchangeAdd(counter, -1);
            if (((previous - 1) & 0x3ff) == 0) {
                void** vt = *(void***)obj;
                reinterpret_cast<TESObjectREFR*>(obj)->GetFormComponentType();
            }
        }
    }

    BigVTable* vt = *(BigVTable**)self;
    vt->Send(self, apOldContainer, apNewContainer, apBaseObject, aiCount, formId, uniqueId);
}
}   // namespace ns_TESObjectREFR_SendContainerChangedEvent_ExtraDataList

// @f4 0x1403fb990  shared/tesforms/world/TESObjectREFR.cpp:18611
namespace ns_TESObjectREFR_SendContainerChangedEvent_uint {

struct TESBoundObject : TESForm
{
};

// Sends the container-change event to the game's event sinks.
extern void TESObjectREFR_Events_SendContainerChanged(unsigned int oldContainerFormID, unsigned int newContainerFormID,
                          unsigned int baseObjectFormID, int count,
                          unsigned int referenceFormID, unsigned short uniqueID);

struct TESObjectREFR : TESForm
{
	// Sends the container-change event to the listeners registered for this reference.
	void SendContainerChangedEvent(const TESObjectREFR* apOldContainer, const TESObjectREFR* apNewContainer,
	                               const TESBoundObject* apBaseObject, int aiCount,
	                               unsigned int auiReferenceFormID, unsigned short ausUniqueID);
};

// TESObjectREFR::SendContainerChangedEvent  // src: PDB 1.10.155
void TESObjectREFR::SendContainerChangedEvent(const TESObjectREFR* apOldContainer,
                                              const TESObjectREFR* apNewContainer,
                                              const TESBoundObject* apBaseObject, int aiCount,
                                              unsigned int auiReferenceFormID, unsigned short ausUniqueID)
{
	unsigned int baseObjectFormID = apBaseObject != nullptr ? apBaseObject->iFormID : 0;
	unsigned int oldContainerFormID = 0;
	unsigned int newContainerFormID = apNewContainer != nullptr ? apNewContainer->iFormID : 0;
	if (apOldContainer != nullptr)
		oldContainerFormID = apOldContainer->iFormID;
	TESObjectREFR_Events_SendContainerChanged(oldContainerFormID, newContainerFormID, baseObjectFormID, aiCount,
	              auiReferenceFormID, ausUniqueID);
}
}   // namespace ns_TESObjectREFR_SendContainerChangedEvent_uint

// @f4 0x1403fb9f0  shared/tesforms/world/TESObjectREFR.cpp:18628
namespace ns_TESObjectREFR_AddTemporaryInventoryItem {
class TESContainer;
class BGSInventoryList;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : iBits(arRhs.iBits) {}

    unsigned int iBits;   // 0x0
};


class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
};

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;   // the null handle

class BGSInventoryItem {
public:
    class StackDataCompareFunctor {
    public:
        virtual bool CompareData(const void* apStack);
    };

    class StackDataWriteFunctor {
    public:
        StackDataWriteFunctor(bool abShouldSplitStacks, bool abTransferEquipped) : bShouldSplitStacks(abShouldSplitStacks), bTransferEquippedToSplitStack(abTransferEquipped) {}
        virtual void WriteDataImpl(void* apStack);

        bool bShouldSplitStacks;              // 0x8
        bool bTransferEquippedToSplitStack;   // 0x9
    };

    class CheckStackIDFunctor : public StackDataCompareFunctor {
    public:
        CheckStackIDFunctor(unsigned int auiTargetIndex) : uiTargetIndex(auiTargetIndex) {}
        virtual bool CompareData(const void* apStack);

        unsigned int uiTargetIndex;   // 0x8
    };

    class SetFlagFunctor : public StackDataWriteFunctor {
    public:
        SetFlagFunctor(unsigned int auiFlag, bool abSet) : StackDataWriteFunctor(true, false), uiFlag(auiFlag), bSetFlag(abSet) {}
        virtual void WriteDataImpl(void* apStack);

        unsigned int uiFlag;   // 0x10
        bool bSetFlag;         // 0x14
    };

    bool FindAndWriteStackData(StackDataCompareFunctor& arCompare, StackDataWriteFunctor& arWrite, bool abSplit, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner);
};

class BGSInventoryList {
public:
    void AddItem(const BGSInventoryItem& arItem);
};

void* TESForm_GetFormComponent_2(TESForm* apForm, unsigned int auiType);   // TESForm::GetFormComponent

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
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
    virtual void Unk050();
    virtual void Unk051();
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
    virtual void Unk076();
    virtual void Unk077();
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
    virtual void Unk112();
    virtual void Unk113();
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
    virtual void Unk139();
    virtual void Unk140();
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
    virtual void Unk161();
    virtual void Unk162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void InitInventoryIfRequired(TESContainer* apContainer);   // slot 167 (+0x538)

    void AddTemporaryInventoryItem(BGSInventoryItem& arItem);
    bool HasHandle() const { return (uiHandleRefCount & 0x3ff) != 0; }
    ObjectRefHandle GetHandle()
    {
        if (!this || HasHandle()) {
            ObjectRefHandle hNew = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
            return hNew;
        }
        return BSUntypedPointerHandle_21_5_hNull;
    }

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    void* pHandleRefVtable;   // 0x20 (BSHandleRefObject)
    unsigned int uiHandleRefCount;   // 0x28
    unsigned int uiUnk2C;   // 0x2c
    uint64_t uiUnk30[22];   // 0x30
    TESForm* pBaseObject;   // 0xe0 (data.objectReference)
    uint64_t uiUnkE8;   // 0xe8
    uint64_t uiUnkF0;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;   // PlayerCharacter singleton

// src: PC_PDB_2019 0x1403fb9f0
void TESObjectREFR::AddTemporaryInventoryItem(BGSInventoryItem& arItem)
{
    BGSInventoryItem::CheckStackIDFunctor useTopStack(0);
    BGSInventoryItem::SetFlagFunctor makeTemporary(5, true);
    arItem.FindAndWriteStackData(useTopStack, makeTemporary, false, this == TESObjectREFR_pPlayerRefr ? GetHandle() : BSUntypedPointerHandle_21_5_hNull);
    if (!pInventoryList && pBaseObject) {
        TESContainer* pContainer = static_cast<TESContainer*>(TESForm_GetFormComponent_2(pBaseObject, 0x544e4343));
        if (pContainer)
            InitInventoryIfRequired(pContainer);
    }
    if (pInventoryList)
        pInventoryList->AddItem(arItem);
}
}   // namespace ns_TESObjectREFR_AddTemporaryInventoryItem

// @f4 0x1403fc730  shared/tesforms/world/TESObjectREFR.cpp:18899
namespace ns_TESObjectREFR_RemoveTemporaryInventoryItems {
extern void BGSInventoryList_RemoveTemporaryItems(void*);

// src: REASONED forwards the consumed call arguments only when the child reference is present.
void DispatchToOptionalChild(void* const* fields) {
    if (void* child = fields[31]) {
        BGSInventoryList_RemoveTemporaryItems(child);
    }
}
}   // namespace ns_TESObjectREFR_RemoveTemporaryInventoryItems

// @f4 0x1403fc990  shared/tesforms/world/TESObjectREFR.cpp:1218
namespace ns_TESObjectREFR_MakeInventoryChanges {
struct BaseForm;
struct Cell;
struct InventoryList;
struct LoadedReference;
struct EventSink;
struct ContainerData;

struct EventSinkArray
{
    EventSink** entries;
    uint32_t capacity;
    uint32_t count;
    void* allocator;
};

struct ActorValueEventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
    EventSinkArray sinks;
    EventSinkArray pendingAdds;
    EventSinkArray pendingRemovals;
    int8_t notificationDepth;
};

struct __declspec(align(16)) NiPoint3A
{
    float x;
    float y;
    float z;
    float alignment;
};

struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    BaseForm* pObjectReference;
};

class TESFileArray;
struct TESObjectREFR
{
    const void* formVtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    const void* handleVtable;
    uint32_t m_uiRefCount;
    const void* activeGraphSink;
    const void* animationGraphSink;
    const void* inventoryListSink;
    const void* animationGraphHolder;
    const void* keywordInterface;
    const void* actorValueInterface;
    ActorValueEventSource mLock;
    Cell* pParentCell;
    OBJ_REFR data;
    LoadedReference* pLoadedData;
    InventoryList* pInventoryList;
    uint32_t MakeInventoryChanges();
};


ContainerData* TESForm_GetFormComponent_2(BaseForm* form, uint32_t chunk);

typedef void (*ContainerInitializer)(TESObjectREFR* reference, ContainerData* container);

uint32_t TESObjectREFR::MakeInventoryChanges()
{
    if (!pInventoryList && data.pObjectReference)
    {
        const uint32_t containerChunk = 0x544e4343;
        ContainerData* container = TESForm_GetFormComponent_2(data.pObjectReference, containerChunk);
        if (container)
        {
            const ContainerInitializer* methods = static_cast<const ContainerInitializer*>(formVtable);
            methods[167](this, container);
        }
    }
    return pInventoryList ? 1u : 0u;
}
}   // namespace ns_TESObjectREFR_MakeInventoryChanges

// @f4 0x1403fc9f0  shared/tesforms/world/TESObjectREFR.cpp:1231
namespace ns_TESObjectREFR_RemoveInventoryChanges {
struct TESObjectREFR;

struct TESObjectREFR
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    void RemoveInventoryChanges();
};


void TESObjectREFR::RemoveInventoryChanges()
{
    vf168();
}
}   // namespace ns_TESObjectREFR_RemoveInventoryChanges

// @f4 0x1403fca00  shared/tesforms/world/TESObjectREFR.cpp:18381
namespace ns_TESObjectREFR_CopyInventoryList_BGSInventoryList {

struct ReadLockScope
{
    BSReadWriteLock* lock;
};

struct InventoryItem
{
    void* object;
    void* stackData;

    bool BGSInventoryItem_IsEquipped_uint(bool arg);
};

struct InventoryVisitor
{
    void BGSInventoryList_AddItem_BGSInventoryItem(InventoryItem* item);
};

struct InventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        InventoryItem* ptr;

        iterator(InventoryItem* p) : ptr(p) {}
        InventoryItem& operator*() const { return *ptr; }
        iterator& operator++()
        {
            ++ptr;
            return *this;
        }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    iterator begin()
    {
        InventoryItem* first = 0;
        if (size)
            first = static_cast<InventoryItem*>(data);
        return iterator(first);
    }
    iterator end()
    {
        InventoryItem* last = 0;
        if (size)
            last = static_cast<InventoryItem*>(data) + size;
        return iterator(last);
    }
};

struct BGSInventoryList
{
    uint8_t unk00[0x58];
    InventoryItemArray DataA;
    uint64_t unk70;
    BSReadWriteLock lock;
};

struct VisitContext
{
    bool includeAll;
    InventoryVisitor* visitor;
};

struct ChangesVisit
{
    void* unk00;
    VisitContext* context;
};

void* BGSInventoryItem_GetScratchItem();

struct ContainerChanges
{
    void TESContainer_ForEachContainerObject_lambda_ee2581b6(ChangesVisit& visit);
};

struct TESBoundObject
{
    ContainerChanges* TESForm_GetFormComponent_2(uint32_t type);
};

struct TESObjectREFR
{
    uint8_t unk00[0xe0];
    TESBoundObject* extraList;
    uint8_t unkE8[0x10];
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_CopyInventoryList_BGSInventoryList(InventoryVisitor* visitor, bool includeAll);
};

void TESObjectREFR::TESObjectREFR_CopyInventoryList_BGSInventoryList(InventoryVisitor* arCopyTarget, bool abWorn)
{
    VisitContext copyIt;
    copyIt.visitor = arCopyTarget;
    copyIt.includeAll = abWorn;
    BGSInventoryList* list = pInventoryList;
    if (list)
    {
        ReadLockScope scope = { &list->lock };
        scope.lock->LockForRead();
        for (InventoryItem& item : list->DataA)
        {
            if (copyIt.includeAll || !item.BGSInventoryItem_IsEquipped_uint(false))
                copyIt.visitor->BGSInventoryList_AddItem_BGSInventoryItem(&item);
        }
        if (scope.lock)
            scope.lock->UnlockRead();
    }
    else if (extraList)
    {
        ContainerChanges* changes = extraList->TESForm_GetFormComponent_2(0x544e4343);
        if (changes)
        {
            ChangesVisit visit = { BGSInventoryItem_GetScratchItem(), &copyIt };
            changes->TESContainer_ForEachContainerObject_lambda_ee2581b6(visit);
        }
    }
}
}   // namespace ns_TESObjectREFR_CopyInventoryList_BGSInventoryList

// @f4 0x1403fcb00  shared/tesforms/world/TESObjectREFR.cpp:18393
namespace ns_TESObjectREFR_CopyInventoryList {
extern "C" void* TESForm_GetFormComponent_2(void* self, uint32_t type);
extern "C" void BGSInventoryList_Clear(void* self);
extern "C" void TESObjectREFR_CopyInventoryList_BGSInventoryList(void* self, void* a, uint8_t b);

class TESBoundObject;
class BGSInventoryList;
struct TESObjectREFR {
    uint8_t unk00[0xe0];
    TESBoundObject* data_pObjectReference;
    uint8_t unk_e8[0x10];
    BGSInventoryList* pInventoryList;
};

extern "C" void TESObjectREFR_CopyInventoryList(void* self, TESObjectREFR* apCopyTargetREFR, bool abClearFirst, bool abWorn)
{
    if (apCopyTargetREFR == nullptr) {
        return;
    }
    if (apCopyTargetREFR->pInventoryList == nullptr && apCopyTargetREFR->data_pObjectReference != nullptr) {
        void* r = TESForm_GetFormComponent_2(apCopyTargetREFR->data_pObjectReference, 0x544e4343U);
        if (r != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(apCopyTargetREFR);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0xa7])(apCopyTargetREFR, r);
        }
    }
    void* p = apCopyTargetREFR->pInventoryList;
    if (p != nullptr) {
        if (abClearFirst != 0) {
            BGSInventoryList_Clear(p);
        }
        TESObjectREFR_CopyInventoryList_BGSInventoryList(self, apCopyTargetREFR->pInventoryList, abWorn);
    }
}
}   // namespace ns_TESObjectREFR_CopyInventoryList

// @f4 0x1403fcbb0  shared/tesforms/world/TESObjectREFR.cpp:16847
namespace ns_TESObjectREFR_AddCalcedObjectsToInventory {
class TESObjectREFR;

namespace BSContainer
{
    enum ForEachResult
    {
    };
}

class TESForm;
struct AddCalcedObjectToInventoryFunctor
{
    BSContainer::ForEachResult operator()(const CALCED_OBJECT& object);

    void* rRef;
    void* pLevItemSource;
    uint8_t bSilent;
};

struct ObjectList
{
    uint8_t rRef[0x8];
    CALCED_OBJECT* objects;
    uint8_t bSilent[0x8];
    uint32_t count;
};

void TESObjectREFR_AddCalcedObjectsToInventory(TESObjectREFR* data, const ObjectList* arObjects, bool abSilent, TESForm* apLevItemSource)
{
    AddCalcedObjectToInventoryFunctor addCalcedToInventory;
    uint32_t count = arObjects->count;
    CALCED_OBJECT* ending = 0;
    addCalcedToInventory.rRef = data;
    addCalcedToInventory.pLevItemSource = apLevItemSource;
    addCalcedToInventory.bSilent = abSilent;
    CALCED_OBJECT* beginning = 0;
    if (count != 0)
    {
        beginning = arObjects->objects;
        ending = beginning + count;
    }
    for (CALCED_OBJECT* object = beginning; object != ending; ++object)
    {
        if (addCalcedToInventory(*object) != ::BSContainer::Continue)
            break;
    }
}
}   // namespace ns_TESObjectREFR_AddCalcedObjectsToInventory

// @f4 0x1403fd140  shared/tesforms/world/TESObjectREFR.cpp:16946
// Does nothing (an empty override or callback).
void TESObjectREFR_UnequipArmorFromSlot()
{
}

// @f4 0x1403fdac0  shared/tesforms/world/TESObjectREFR.cpp:18341
namespace ns_TESObjectREFR_InitWorn {
struct InventoryVisitorState {
    void* reference;
    void* callbackContext;
    uint32_t itemFlags;
    uint32_t formType;
    void* currentForm;
    bool matched;
    bool handled;
};

struct BaseContainerVisitor {
    void* entry;
    InventoryVisitorState* state;
};

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
bool BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_InitWornFunctor(void* entries, InventoryVisitorState* state);
void* TESForm_GetFormComponent_2(void* baseForm, uint32_t componentId);
void* BGSInventoryItem_GetScratchItem();
bool TESContainer_ForEachContainerObject_lambda_ac7e0394(void* container, BaseContainerVisitor* visitor);

// src: REASONED visits live inventory entries or falls back to the base container.
void VisitReferenceInventoryEntries(unsigned char* reference, void* aspBipedAnim) {
    unsigned char* inventory = *reinterpret_cast<unsigned char**>(reference + 0xF8);
    InventoryVisitorState initWorn = {reference, aspBipedAnim, 0, 0, nullptr, false, false};
    if (inventory) {
        BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(inventory + 0x78);
        BSReadWriteLock_LockForRead(lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_InitWornFunctor(inventory + 0x58, &initWorn);
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    } else {
        void* baseForm = *reinterpret_cast<void**>(reference + 0xE0);
        if (baseForm) {
            const uint32_t containerComponent = 0x544E4343;  // CCNT
            void* container = TESForm_GetFormComponent_2(baseForm, containerComponent);
            if (container) {
                BaseContainerVisitor visitor = {BGSInventoryItem_GetScratchItem(), &initWorn};
                TESContainer_ForEachContainerObject_lambda_ac7e0394(container, &visitor);
            }
        }
    }
}
}   // namespace ns_TESObjectREFR_InitWorn

// @f4 0x1403fdb80  shared/tesforms/world/TESObjectREFR.cpp:18352
namespace ns_TESObjectREFR_InitFavorites {
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

struct EntryVisitor
{
	void* owner;
	void* target;
	uint32_t flags;
	uint32_t formType;
	void* current;
	bool active;
	bool handled;
};

struct BGSInventoryList
{
	uint8_t unk00[0x58];
	uint8_t entries[0x20];
	uint8_t lock[0x8];
};

struct ComponentContext
{
	void* data;
	EntryVisitor* visitor;
};

class TESBoundObject;
struct TESObjectREFR
{
	uint8_t unk00[0xe0];
	TESBoundObject* data_pObjectReference;
	uint8_t unk08[0x10];
	BGSInventoryList* pInventoryList;
    void InitFavorites(void* target, uint32_t flags);
};

uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_InitWornFunctor(void* entries, EntryVisitor* visitor);
void* TESForm_GetFormComponent_2(void* container, uint32_t signature);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_ac7e0394(void* component, ComponentContext* context);

// Visits the owner's entries: from its extra list under the list's lock, or from its container component.
void TESObjectREFR::InitFavorites(void* aspBipedAnim, uint32_t aeFormType)
{
	EntryVisitor initFavorites = { this, aspBipedAnim, aeFormType, 0, NULL, true, false };
	BGSInventoryList* list = pInventoryList;
	if (list)
	{
		void* lock = list->lock;
		BSReadWriteLock_LockForRead(lock);
		BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_InitWornFunctor(list->entries, &initFavorites);
		if (lock)
			BSReadWriteLock_UnlockRead(lock);
		return;
	}
	if (!data_pObjectReference)
		return;
	void* component = TESForm_GetFormComponent_2(data_pObjectReference, 'TNCC');
	if (!component)
		return;
	ComponentContext context = { BGSInventoryItem_GetScratchItem(), &initFavorites };
	TESContainer_ForEachContainerObject_lambda_ac7e0394(component, &context);
}
}   // namespace ns_TESObjectREFR_InitFavorites

// @f4 0x1403fdc40  shared/tesforms/world/TESObjectREFR.cpp:16990
namespace ns_TESObjectREFR_GetCalcLevel {
struct TESObjectREFR;
struct Object2;

class TESBoundObject;
struct TESObjectREFR
{
    bool pad0[0x1a];
    int8_t cFormType; // +0x1a
    uint8_t pad1b[0xc5];
    TESBoundObject* data_pObjectReference; // +0xe0
    TESObjectREFR(const TESObjectREFR& rhs_) : cFormType((&rhs_.cFormType)[0]) { memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(pad1b, (&rhs_.pad1b)[0], sizeof(pad1b)); }
    TESObjectREFR() {}
    void GetCalcLevel(void* apArg1);
};

struct Object2
{
    uint32_t pad0[0x1a];
    unsigned char m68; // +0x68
};

void TESActorBaseData_GetLevel(void*, void*, void*);
void TESObjectREFR_GetCalcLevel_bool(void*, unsigned char);

template<class T> inline T QLoad(const T& v) { return v;
}

void TESObjectREFR::GetCalcLevel(void* apArg1)
{
    Object2* value = (((&cFormType)[0] == 0x41 ? this : 0) != 0) ? ((Object2*)QLoad(data_pObjectReference)) : 0;
    if (value != 0)
    {
        TESActorBaseData_GetLevel(&value->m68, apArg1, this);
        return;
    }
    TESObjectREFR_GetCalcLevel_bool(this, 1);
}
}   // namespace ns_TESObjectREFR_GetCalcLevel

// @f4 0x1403fdc80  shared/tesforms/world/TESObjectREFR.cpp:17208
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectREFR_InitFromContainerExtra {
#define BSTARRAY_SPECIAL_MEMBERS

class TESBoundObject : public TESForm {};
class ContainerItemExtra;
struct ContainerObject {
    int i_count;
    TESBoundObject* pObj;
    ContainerItemExtra* pItemExtra;
};
class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned uiNumContainerObjects;
};
extern BaseFormComponent* TESForm_GetFormComponent_2(TESForm*, unsigned);

class BSTSmallArrayHeapAllocatorCore {
public:
    unsigned capacity : 31;
    unsigned local : 1;
    void Deallocate();
};
class SmallStackAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union { void* heap; unsigned stackIDs[4]; };
    SmallStackAllocator() { capacity = 0; local = 1; }
};
class StackArray : public SmallStackAllocator, public BSTArrayBase {
public:
    ~StackArray() {
        if (local || heap) { Deallocate(); size = 0; }
    }
};
class ExtraDataList {
public:
    ExtraDataList();
    ~ExtraDataList();
    long uiRefCount;
    char extraListData[0x24];
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size,0,false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory,false); }
};
template<class T> struct BSTSmartPointerIntrusiveRefCount {};
template<class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& rhs) : pObject(rhs.pObject) {
        if (pObject) _InterlockedIncrement(&pObject->uiRefCount);
    }
    ~BSTSmartPointer() {
        if (pObject && !_InterlockedDecrement(&pObject->uiRefCount)) delete pObject;
    }
    BSTSmartPointer& operator=(T* rhs) {
        if (pObject != rhs) {
            if (rhs) _InterlockedIncrement(&rhs->uiRefCount);
            if (pObject && !_InterlockedDecrement(&pObject->uiRefCount)) delete pObject;
            pObject = rhs;
        }
        return *this;
    }
    T* pObject;
};
class ContainerItemExtra {
public:
    bool IsDefault() const;
    void AddToExtraDataList(BSTSmartPointer<ExtraDataList> aspExtra, TESBoundObject* apBaseObject) const;
};
class TESObjectREFR;
class ObjectRefHandle {
public:
    unsigned bits;
};
struct INSTANCE_FILTER;
class TESObjectREFR : public TESForm {
public:
    struct RemoveItemData {
        StackArray StackData;
        TESBoundObject* pObject;
        int iCount;
        unsigned eReason;
        TESObjectREFR* pOtherContainer;
        const NiPoint3* pDropLoc;
        const NiPoint3* pRotate;
        RemoveItemData(TESBoundObject* object, int count)
            : pObject(object), iCount(count), eReason(0), pOtherContainer(0), pDropLoc(0), pRotate(0) {}
    };
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void slot76();
    virtual void slot77();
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
    virtual ObjectRefHandle RemoveItem(RemoveItemData& arData);
    char referenceData[0xc0];
    TESBoundObject* pObjectReference;
    void AddInventoryItem(TESBoundObject*, BSTSmartPointer<ExtraDataList>, unsigned, TESObjectREFR*, const INSTANCE_FILTER*, const TESObjectREFR*);
    void InitFromContainerExtra() throw();
};

// src: PC_PDB_2019 0x1403fdc80
void TESObjectREFR::InitFromContainerExtra() throw() {
    unsigned count = 0;
    TESContainer* container = pObjectReference ? static_cast<TESContainer*>(TESForm_GetFormComponent_2(pObjectReference, 0x544e4343)) : 0;
    ContainerObject** entries;
    if (container) {
        count = container->uiNumContainerObjects;
        entries = container->pContainerObjectsA;
    } else {
        entries = 0;
    }
    for (unsigned i = 0; i < count; ++i) {
        ContainerObject* entry = entries[i];
        if (entry->pObj && entry->pObj->cFormType != 0x38 && entry->pItemExtra && !entry->pItemExtra->IsDefault()) {
            RemoveItemData data(entry->pObj, entry->i_count);
            RemoveItem(data);
            BSTSmartPointer<ExtraDataList> extra;
            extra = new ExtraDataList;
            entry->pItemExtra->AddToExtraDataList(extra, entry->pObj);
            AddInventoryItem(entry->pObj, extra, entry->i_count, 0, 0, 0);
        }
    }
}
}   // namespace ns_TESObjectREFR_InitFromContainerExtra
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403fded0  shared/tesforms/world/TESObjectREFR.cpp:17238
extern void BGSInventoryList_SetItemOwnership(void*, void* key, uint32_t index, void* payload);

// src: REASONED forwards the consumed call arguments only when the child reference is present.
void DispatchToOptionalChild_1403fded0(void* const* fields, void* key, uint32_t index, void* payload) {
    if (void* child = fields[31]) {
        BGSInventoryList_SetItemOwnership(child, key, index, payload);
    }
}

// @f4 0x1403fdef0  shared/tesforms/world/TESObjectREFR.cpp:17248
uint64_t BGSInventoryList_SetItemOriginalReference(uint64_t, uint64_t);

void TESObjectREFR_SetItemOriginalReference(uint64_t self, uint64_t ahOriginalRef)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0xf8);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(ahOriginalRef);
    outputValue1 = value2;
    BGSInventoryList_SetItemOriginalReference(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    return;
}

// @f4 0x1403fdf20  shared/tesforms/world/TESObjectREFR.cpp:17257
namespace ns_TESObjectREFR_FindInventoryItemIndex {
extern "C" uint32_t BGSInventoryList_FindItemIndex(void* rcx);

extern "C" uint32_t TESObjectREFR_FindInventoryItemIndex(void* self)
{
    void* ptr = *(void* *)&((fields::TESObjectREFR *)self)->pInventoryList;
    if (ptr != nullptr)
    {
        return BGSInventoryList_FindItemIndex(ptr);
    }
    return 0xFFFFFFFF;
}
}   // namespace ns_TESObjectREFR_FindInventoryItemIndex

// @f4 0x1403fdf40  shared/tesforms/world/TESObjectREFR.cpp:17263
uint64_t TESObjectREFR_GetInventoryItemAt(uint64_t self, uint64_t auiIndex)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0xf8);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x68);
        if (!(static_cast<uint32_t>(auiIndex) >= value2)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x58);
            return ((static_cast<uint64_t>(static_cast<uint32_t>(auiIndex)) << 4) + value3);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}

// @f4 0x1403fdf70  shared/tesforms/world/TESObjectREFR.cpp:17271
namespace ns_TESObjectREFR_GetInventoryItem {
extern "C" uint32_t BGSInventoryList_FindItemIndex(void* container);


// The container that owns the entry array.  src: reasoned name
struct BGSInventoryList
{
    uint8_t m_auGap00[0x58];
    BGSInventoryItem* DataA_pBuffer;   // 0x58
    uint8_t m_auGap60[8];
    uint32_t DataA_iSize;  // 0x68
};

// The object that refers to the container.  src: reasoned name
struct TESObjectREFR
{
    uint8_t m_auGap00[0xf8];
    BGSInventoryList* pInventoryList;  // 0xf8
    BGSInventoryItem* GetInventoryItem();
};

// src: reasoned name — resolves an index and returns the matching entry.
BGSInventoryItem* TESObjectREFR::GetInventoryItem()
{
    if (pInventoryList != NULL)
    {
        uint32_t index = BGSInventoryList_FindItemIndex(pInventoryList);
        if (index < pInventoryList->DataA_iSize)
            return &pInventoryList->DataA_pBuffer[index];
    }

    return NULL;
}
}   // namespace ns_TESObjectREFR_GetInventoryItem

// @f4 0x1403fdfc0  shared/tesforms/world/TESObjectREFR.cpp:17279
namespace ns_TESObjectREFR_GetInventoryItemStack {
extern "C" int BGSInventoryList_FindItemIndex(void* self, void* arg);
extern "C" int BGSInventoryItem_GetInstanceDataStack(void* self, void* arg);

class BGSInventoryList;
struct TESObjectREFR {
    uint8_t unk00[0xf8];
    void* pInventoryList;
};

struct Vtbl_1403fdfc0 {
    uint8_t unk00[0x170];
    bool (*fn170)(void*);
};

struct Cls_1403fdfc0_b {
    uint8_t unk00[0x58];
    void* unk58;
    uint8_t unk60[8];
    uint32_t unk68;
};

extern "C" int TESObjectREFR_GetInventoryItemStack(const TESObjectREFR* self, void** arObject)
{
    void* rcx = arObject[0];
    if (rcx != nullptr) {
        Vtbl_1403fdfc0* vtbl = *reinterpret_cast<Vtbl_1403fdfc0**>(rcx);
        if (vtbl->fn170(rcx)) {
            void* p = self->pInventoryList;
            if (p != nullptr) {
                int idx = BGSInventoryList_FindItemIndex(p, arObject[0]);
                Cls_1403fdfc0_b* b = static_cast<Cls_1403fdfc0_b*>(self->pInventoryList);
                if (static_cast<uint32_t>(idx) < b->unk68) {
                    void* slot = reinterpret_cast<uint8_t*>(b->unk58) + (static_cast<uint64_t>(static_cast<uint32_t>(idx)) << 4);
                    if (slot != nullptr) {
                        return BGSInventoryItem_GetInstanceDataStack(slot, arObject[1]);
                    }
                }
            }
        }
    }
    return -1;
}
}   // namespace ns_TESObjectREFR_GetInventoryItemStack

// @f4 0x1403fe040  shared/tesforms/world/TESObjectREFR.cpp:17293
namespace ns_TESObjectREFR_HasInventoryItem {
// src: RTTI
// src: RTTI


TESContainer* TESForm_GetFormComponent_2(TESForm*, unsigned int);


// src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR
{
    char pad_0[0x20];
    TESForm* pObjectReference;
    char pad_28[8];
};

// src: PC_PDB_2019 0x1403fdfc0
class BGSInventoryList;
class TESObjectREFR
{
public:
    unsigned int GetInventoryItemStack(const BGSObjectInstance& arObject) const;  // src: PC_PDB_2019 0x1403fdfc0
    bool HasInventoryItem(const BGSObjectInstance& arObject) const;

    char pad_0[0xc0];
    OBJ_REFR data;
    char pad_f0[8];
    BGSInventoryList* pInventoryList;
};

inline TESContainer* GetContainer(TESForm* form)
{
    TESContainer* container = 0;
    if (form)
        container = TESForm_GetFormComponent_2(form, 'TNCC');
    return container;
}

inline bool BaseContainerHasObject(const TESContainer* container, const BGSObjectInstance& object)
{
    return container && !object.spInstanceData ? container->HasObject(reinterpret_cast<TESObject*>(object.pObject)) : false;
}

// src: PC_PDB_2019 0x1403fe040
bool TESObjectREFR::HasInventoryItem(const BGSObjectInstance& arObject) const
{
    TESContainer* container = GetContainer(data.pObjectReference);

    return pInventoryList ? GetInventoryItemStack(arObject) != 0xffffffff : BaseContainerHasObject(container, arObject);
}
}   // namespace ns_TESObjectREFR_HasInventoryItem

// @f4 0x1403fe0e0  shared/tesforms/world/TESObjectREFR.cpp:17304
namespace ns_TESObjectREFR_GetInventoryItemInstanceData {
// A 16-byte slot of the table.
struct TableSlot
{
    void* unk00;
    void* unk08;
};

// BSTArray<TableSlot, BSTArrayHeapAllocator>.
struct TableSlotArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TableSlot* items() const { return static_cast<TableSlot*>(data); }
};

// Keyed table: slots array at 0x58.
struct BGSInventoryList
{
    uint8_t unk00[0x58];
    TableSlotArray DataA;  // 0x58
};

uint32_t BGSInventoryList_FindItemIndex(BGSInventoryList* table, void* key);
#ifdef __clang__
// Preserve the manifest symbols while returning TBO_InstanceData* in RAX.
void* BGSInventoryItem_GetInstanceData(TableSlot* slot, uint32_t value)
    __asm__("?BGSInventoryItem_GetInstanceData@ns_TESObjectREFR_GetInventoryItemInstanceData@@YAIPEAUTableSlot@1@I@Z");
#else
uint32_t BGSInventoryItem_GetInstanceData(TableSlot* slot, uint32_t value);
#endif

// Owner of a slot table at 0xf8.
struct TESObjectREFR
{
    uint8_t unk00[0xf8];
    BGSInventoryList* pInventoryList;  // 0xf8
};

// Looks up the slot for key and applies value to it; returns 0 when there is no slot.
#ifdef __clang__
void* TESObjectREFR_GetInventoryItemInstanceData(TESObjectREFR* owner, void* key, uint32_t value)
    __asm__("?TESObjectREFR_GetInventoryItemInstanceData@ns_TESObjectREFR_GetInventoryItemInstanceData@@YAIPEAUTESObjectREFR@1@PEAXI@Z");
void* TESObjectREFR_GetInventoryItemInstanceData(TESObjectREFR* owner, void* apObject, uint32_t auiStackID)
#else
uint32_t TESObjectREFR_GetInventoryItemInstanceData(TESObjectREFR* owner, void* apObject, uint32_t auiStackID)
#endif
{
    if (owner->pInventoryList) {
        uint32_t index = BGSInventoryList_FindItemIndex(owner->pInventoryList, apObject);
        BGSInventoryList* table = owner->pInventoryList;
        if (index < table->DataA.size) {
            TableSlot* slot = &table->DataA.items()[index];
            if (slot)
                return BGSInventoryItem_GetInstanceData(slot, auiStackID);
        }
    }
    return 0;
}
}   // namespace ns_TESObjectREFR_GetInventoryItemInstanceData

// @f4 0x1403fe140  shared/tesforms/world/TESObjectREFR.cpp:17312
namespace ns_TESObjectREFR_GetInventoryValue {

// Holds a read lock for as long as it lives.
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* toLock) throw() : lock(toLock) { lock->LockForRead(); }
    ~BSAutoReadLock() throw()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class TESBoundObject;

// An object in an inventory with its stacks.  src: modding community
class BGSInventoryItem {
public:
    int GetInventoryValue(bool abUseStack) const throw();
    static BGSInventoryItem& GetScratchItem() throw();

    TESBoundObject* object;
    void* stackData;
};

// The running position in the item array.
struct ItemCursor { BGSInventoryItem* item; };

// Accumulates the value of every item it is shown.
struct InventoryValueAccumulator {
    int* value;

    void add(int itemValue) throw() { *value += itemValue; }
};

// Passed to a container visit: a scratch item and the caller's accumulator.
struct ContainerValueFunctor {
    BGSInventoryItem* ritem;
    const InventoryValueAccumulator* arFunctor;
};

// The items of an inventory, laid out as the engine's dynamic array.  src: modding community
struct InventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    BGSInventoryItem* begin() { return empty() ? 0 : static_cast<BGSInventoryItem*>(data); }
    BGSInventoryItem* end() { return empty() ? 0 : static_cast<BGSInventoryItem*>(data) + size; }
};

// An inventory: its items and the lock that guards them.  src: modding community
struct BGSInventoryList {
    uint64_t unk00;
    uint64_t pSinksA_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    InventoryItemArray items;  // +0x58
    uint64_t unk70;
    BSReadWriteLock lock;      // +0x78
};

class TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    TESBoundObject* pObjectReference;  // +0xe0
    uint64_t unkE8;
    uint64_t pLoadedData;
    BGSInventoryList* pInventoryList;  // +0xf8

public:
    int GetInventoryValue() const;
};

void* TESForm_GetFormComponent_2(const void* form, uint32_t componentId) throw();
void TESContainer_ForEachContainerObject_lambda_c493f158(const void* container, const void* functor) throw();

// Adds up the value of the reference's inventory, or of its plain container.  // src: PC_PDB_2019 0x1403fe140
int TESObjectREFR::GetInventoryValue() const
{
    int ivalue = 0;
    InventoryValueAccumulator accumulator;
    accumulator.value = &ivalue;

    BGSInventoryList* list = pInventoryList;
    if (list != nullptr) {
        BSAutoReadLock locker(&list->lock);
        ItemCursor cursor = { list->items.begin() };
        BGSInventoryItem* last = list->items.end();
        for (; cursor.item != last; ++cursor.item) {
            accumulator.add(cursor.item->GetInventoryValue(true));
        }
    } else {
        TESBoundObject* object = pObjectReference;
        if (object != nullptr) {
            void* container = TESForm_GetFormComponent_2(object, 0x544e4343);
            if (container != nullptr) {
                ContainerValueFunctor functor;
                functor.ritem = &BGSInventoryItem::GetScratchItem();
                functor.arFunctor = &accumulator;
                TESContainer_ForEachContainerObject_lambda_c493f158(container, &functor);
            }
        }
    }
    return ivalue;
}
}   // namespace ns_TESObjectREFR_GetInventoryValue

// @f4 0x1403fe230  shared/tesforms/world/TESObjectREFR.cpp:17326
namespace ns_TESObjectREFR_NotifyInventoryItemAdded {
// The event/argument record.  src: reasoned name
struct Arg
{
    uint8_t m_auGap00[0x1a];
    uint8_t m_ucType1a;            // 0x1a
    uint8_t m_auGap1b[0x2e0 - 0x1b];
    void* m_pField2e0;             // 0x2e0
};

struct TESObjectREFR;

// The owner's vtable, with the value accessor at 0x460.  src: reasoned name
struct OwnerVtbl
{
    void* m_auSlots[0x460 / 8];
    void* (*GetValue)(TESObjectREFR* self);   // 0x460
};

// The object handling the event.  src: reasoned name
class LOADED_REF_DATA;
struct TESObjectREFR
{
    OwnerVtbl* m_pVtbl;    // 0x00
    uint8_t m_auGap08[0xe8];
    LOADED_REF_DATA* pLoadedData;      // 0xf0
    void NotifyInventoryItemAdded(Arg* arg);
};

// Handles the event with the resolved value.  src: reasoned name
extern "C" void TESObjectREFR_AttachEmbeddedWeapon(TESObjectREFR* self, Arg* arg, void* value);

// src: reasoned name — forwards the event when its type and operands match.
void TESObjectREFR::NotifyInventoryItemAdded(Arg* apObject)
{
    if (apObject->m_ucType1a == 0x2b && apObject->m_pField2e0 != NULL && pLoadedData != NULL)
    {
        void* value = m_pVtbl->GetValue(this);
        TESObjectREFR_AttachEmbeddedWeapon(this, apObject, value);
    }
}
}   // namespace ns_TESObjectREFR_NotifyInventoryItemAdded

// @f4 0x1403fe290  shared/tesforms/world/TESObjectREFR.cpp:17335
namespace ns_TESObjectREFR_NotifyInventoryItemRemoved {
extern "C" void TESObjectREFR_DetachEmbeddedWeapon(void* self, void* a, void* b);

struct Cls_arg2 {
    uint8_t unk00[0x1a];
    uint8_t b1a;
    uint8_t unk1b[0x2e0 - 0x1b];
    void* p2e0;
};

class LOADED_REF_DATA;
struct TESObjectREFR {
    uint8_t unk00[0xf0];
    LOADED_REF_DATA* pLoadedData;
};

extern "C" void TESObjectREFR_NotifyInventoryItemRemoved(TESObjectREFR* self, Cls_arg2* apObject)
{
    if (apObject->b1a == 0x2b && apObject->p2e0 != nullptr && self->pLoadedData != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(self);
        typedef void* (*Fn)(TESObjectREFR*);
        void* result = reinterpret_cast<Fn>(vtbl[0x460 / 8])(self);
        TESObjectREFR_DetachEmbeddedWeapon(self, apObject, result);
    }
}
}   // namespace ns_TESObjectREFR_NotifyInventoryItemRemoved

// @f4 0x1403fe4f0  shared/tesforms/world/TESObjectREFR.cpp:17515
namespace ns_TESObjectREFR_GetEquipSlot {
// A 32-bit index passed by value.
struct BGSEquipIndex
{
    uint32_t uiIndex;
};

// A 16-byte entry.
struct Entry
{
    void* object;
    void* unk08;
};

struct Data
{
    uint8_t          unk000[0x5d8];
    Entry* entries; // 0x5d8
    uint8_t          unk5E0[8];
    uint32_t         count;   // 0x5e8
};

struct TESObjectREFR
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk2A();
    virtual void unk2B();
    virtual void unk2C();
    virtual void unk2D();
    virtual void unk2E();
    virtual void unk2F();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk3A();
    virtual void unk3B();
    virtual void unk3C();
    virtual void unk3D();
    virtual void unk3E();
    virtual void unk3F();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk4A();
    virtual void unk4B();
    virtual void unk4C();
    virtual void unk4D();
    virtual void unk4E();
    virtual void unk4F();
    virtual void unk50();
    virtual void unk51();
    virtual void unk52();
    virtual void unk53();
    virtual void unk54();
    virtual void unk55();
    virtual void unk56();
    virtual void unk57();
    virtual void unk58();
    virtual void unk59();
    virtual void unk5A();
    virtual void unk5B();
    virtual void unk5C();
    virtual void unk5D();
    virtual void unk5E();
    virtual void unk5F();
    virtual void unk60();
    virtual void unk61();
    virtual void unk62();
    virtual void unk63();
    virtual void unk64();
    virtual void unk65();
    virtual void unk66();
    virtual void unk67();
    virtual void unk68();
    virtual void unk69();
    virtual void unk6A();
    virtual void unk6B();
    virtual void unk6C();
    virtual void unk6D();
    virtual void unk6E();
    virtual void unk6F();
    virtual void unk70();
    virtual void unk71();
    virtual void unk72();
    virtual void unk73();
    virtual void unk74();
    virtual void unk75();
    virtual void unk76();
    virtual void unk77();
    virtual void unk78();
    virtual void unk79();
    virtual void unk7A();
    virtual void unk7B();
    virtual void unk7C();
    virtual void unk7D();
    virtual void unk7E();
    virtual void unk7F();
    virtual void unk80();
    virtual void unk81();
    virtual void unk82();
    virtual void unk83();
    virtual void unk84();
    virtual void unk85();
    virtual void unk86();
    virtual void unk87();
    virtual void unk88();
    virtual void unk89();
    virtual void unk8A();
    virtual void unk8B();
    virtual void unk8C();
    virtual void unk8D();
    virtual void unk8E();
    virtual void unk8F();
    virtual void unk90();
    virtual Data* GetData(); // slot 145

    void* TESObjectREFR_GetEquipSlot(BGSEquipIndex index);
};

void* TESObjectREFR::TESObjectREFR_GetEquipSlot(BGSEquipIndex aEquipIndex)
{
    Data* data = GetData();
    if (data && aEquipIndex.uiIndex < data->count)
    {
        return data->entries[aEquipIndex.uiIndex].object;
    }
    return NULL;
}
}   // namespace ns_TESObjectREFR_GetEquipSlot

// @f4 0x1403fe540  shared/tesforms/world/TESObjectREFR.cpp:17525
namespace ns_TESObjectREFR_GetEquipIndex {

struct EquipSlotEntry {
    const BGSEquipSlot* slot;
    uint64_t pad08;
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
};

struct RaceObj {
    uint8_t pad00[0x5D8];
    BSTArray<EquipSlotEntry> slots;
};

class TESObjectREFR {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B();
    virtual void V0C(); virtual void V0D(); virtual void V0E(); virtual void V0F();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1A(); virtual void V1B();
    virtual void V1C(); virtual void V1D(); virtual void V1E(); virtual void V1F();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V2A(); virtual void V2B();
    virtual void V2C(); virtual void V2D(); virtual void V2E(); virtual void V2F();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V3A(); virtual void V3B();
    virtual void V3C(); virtual void V3D(); virtual void V3E(); virtual void V3F();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V4A(); virtual void V4B();
    virtual void V4C(); virtual void V4D(); virtual void V4E(); virtual void V4F();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53();
    virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57();
    virtual void V58(); virtual void V59(); virtual void V5A(); virtual void V5B();
    virtual void V5C(); virtual void V5D(); virtual void V5E(); virtual void V5F();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67();
    virtual void V68(); virtual void V69(); virtual void V6A(); virtual void V6B();
    virtual void V6C(); virtual void V6D(); virtual void V6E(); virtual void V6F();
    virtual void V70(); virtual void V71(); virtual void V72(); virtual void V73();
    virtual void V74(); virtual void V75(); virtual void V76(); virtual void V77();
    virtual void V78(); virtual void V79(); virtual void V7A(); virtual void V7B();
    virtual void V7C(); virtual void V7D(); virtual void V7E(); virtual void V7F();
    virtual void V80(); virtual void V81(); virtual void V82(); virtual void V83();
    virtual void V84(); virtual void V85(); virtual void V86(); virtual void V87();
    virtual void V88(); virtual void V89(); virtual void V8A(); virtual void V8B();
    virtual void V8C(); virtual void V8D(); virtual void V8E(); virtual void V8F();
    virtual void V90();
    virtual RaceObj* GetRace() const; // 0x91 * 8 = 0x488
};

struct EquipIndex {
    uint32_t idx;
    EquipIndex() {}
    EquipIndex(uint32_t i) : idx(i) {}
    EquipIndex(const EquipIndex& o) : idx(o.idx) {}
};

extern "C" EquipIndex BGSEquipIndex_DEFAULT;

static __forceinline EquipIndex FindSlot(const RaceObj* race, const BGSEquipSlot* slot) {
    const BGSEquipSlot* base = slot->GetBaseSlot(0);
    uint32_t found = 0xFFFFFFFFu;
    uint32_t n = race->slots.size;
    for (uint32_t i = 0; i < n && found == 0xFFFFFFFFu; ++i) {
        if (race->slots[i].slot == base) {
            found = i;
        }
    }
    return EquipIndex(found);
}

extern "C" EquipIndex* TESObjectREFR_GetEquipIndex(const TESObjectREFR* self, EquipIndex* out, const BGSEquipSlot* apEquipSlot) {
    *out = BGSEquipIndex_DEFAULT;
    if (apEquipSlot) {
        const RaceObj* race = self->GetRace();
        *out = race ? FindSlot(race, apEquipSlot) : BGSEquipIndex_DEFAULT;
    }
    return out;
}
}   // namespace ns_TESObjectREFR_GetEquipIndex

// @f4 0x1403fe5f0  shared/tesforms/world/TESObjectREFR.cpp:17542
namespace ns_TESObjectREFR_InitDefaultWorn {
struct TESObjectREFR;

struct TESObjectREFR
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    void InitDefaultWorn();
};


void TESObjectREFR::InitDefaultWorn()
{
    vf196();
}
}   // namespace ns_TESObjectREFR_InitDefaultWorn

// @f4 0x1403fe6b0  shared/tesforms/world/TESObjectREFR.cpp:17820
namespace ns_TESObjectREFR_PostRemoveWornObject {
// Stand-in for the form half of the reference. The virtual entries are listed in
// the order the game's TESForm base vtable holds them, so that AddChange sits at
// slot 13 (byte offset 0x68 of the primary vtable).


void TESObjectREFR_PostRemoveWornObject(TESForm* form)
{
    form->AddChange(0x20);
}
}   // namespace ns_TESObjectREFR_PostRemoveWornObject

// @f4 0x1403ff2b0  shared/tesforms/world/TESObjectREFR.cpp:18168
namespace ns_TESObjectREFR_SetTorchTimer {
extern void BGSInventoryList_SetTorchTimer(void*, float value);

// src: REASONED forwards the consumed call arguments only when the child reference is present.
void DispatchToOptionalChild(void* const* fields, float afTime) {
    if (void* child = fields[31]) {
        BGSInventoryList_SetTorchTimer(child, afTime);
    }
}
}   // namespace ns_TESObjectREFR_SetTorchTimer

// @f4 0x140400050  shared/tesforms/world/TESObjectREFR.cpp:20407
uint64_t TESObjectREFR_GetKeywordItemCount(uint64_t, uint64_t, uint32_t, uint8_t, uint64_t);

bool TESObjectREFR_WornHasKeyword(uint64_t self, uint64_t apKeyword)
{
    const uint64_t callResult1 = TESObjectREFR_GetKeywordItemCount(self, apKeyword, NO_FORM, 1, static_cast<uint64_t>(0));
    return static_cast<uint32_t>(callResult1) != 0;
}

// @f4 0x1404002c0  shared/tesforms/world/TESObjectREFR.cpp:20305
namespace ns_TESObjectREFR_GetComponentItems {
class BGSComponent;
// BSReadWriteLock (write side used here).
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t uiWriterThread;
    volatile uint32_t lockCount;
};

// Holds the write lock for its scope.
struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Closure
{
    void** first;
    void* second;
};

struct ItemList
{
    void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8c8cb381(Closure* item) throw();
};

struct BGSInventoryList
{
    char pad00[0x58];
    ItemList DataA;           // 0x58
    char pad59[0x78 - 0x59];
    BSReadWriteLock RWLock;     // 0x78
};

struct PendingItem
{
    void* owner;
    Closure* item;
};

struct Component
{
    void TESContainer_ForEachContainerObject_lambda_a989d63b(PendingItem* pending);
};

Component* TESForm_GetFormComponent_2(void* form, uint32_t type);    // finds a component by type
void* BGSInventoryItem_GetScratchItem();

class TESBoundObject;
class TESObjectREFR
{
public:
    void TESObjectREFR_GetComponentItems(void* first, void* second);

    char pad00[0xE0];
    TESBoundObject* data_pObjectReference;                     // 0xE0
    char padE8[0xF8 - 0xE8];
    BGSInventoryList* pInventoryList;     // 0xF8
};

// Adds the item to the runtime list under its lock; without runtime data, queues it on the base form's 'CCNT' component.
void TESObjectREFR::TESObjectREFR_GetComponentItems(void* apComponent, void* arOutObjects)
{
    Closure closure = { &apComponent, arOutObjects };
    BGSInventoryList* data = pInventoryList;
    if (data)
    {
        BSAutoWriteLock guard(&data->RWLock);
        data->DataA.BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8c8cb381(&closure);
    }
    else if (data_pObjectReference)
    {
        Component* component = TESForm_GetFormComponent_2(data_pObjectReference, 'TNCC');
        if (component)
        {
            PendingItem pending = { BGSInventoryItem_GetScratchItem(), &closure };
            component->TESContainer_ForEachContainerObject_lambda_a989d63b(&pending);
        }
    }
}
}   // namespace ns_TESObjectREFR_GetComponentItems

// @f4 0x140400450  shared/tesforms/world/TESObjectREFR.cpp:18403
// Does nothing (an empty override or callback).
void TESObjectREFR_Set3DUpdateFlag()
{
}

// @f4 0x140400460  shared/tesforms/world/TESObjectREFR.cpp:18404
namespace ns_TESObjectREFR_ClearAll3DUpdateFlags {
// Does nothing (an empty override or callback).
void TESObjectREFR_ClearAll3DUpdateFlags()
{
}
}   // namespace ns_TESObjectREFR_ClearAll3DUpdateFlags

// @f4 0x140400590  shared/tesforms/world/TESObjectREFR.cpp:19827
// Returns the fourth float argument unchanged.
float TESObjectREFR_AdjustItemWeight(float, float, float, float value) { return value; }

// @f4 0x1404005a0  shared/tesforms/world/TESObjectREFR.cpp:22596
namespace ns_TESObjectREFR_GetActorValue {
// addr: 0x1404005a0
// src: FUN

struct ExtraData
{
    uint8_t unk00[0x18];
    uint8_t storage[0x08];
};

struct ExtraDataList
{
    uint8_t unk00[0x08];
    uint8_t baseExtraList[0x18];
    uint8_t readWriteLock[0x08];
};

struct TESObjectREFR
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual float getBase(const void* avInfo) const = 0;
    uint8_t unk08_pad[0xa0];
    ExtraDataList* extraList;
};

void BSReadWriteLock_LockForRead(void* lock);
ExtraData* BaseExtraList_GetExtraData(const void* baseExtraList, uint8_t type);
void BSReadWriteLock_UnlockRead(void* lock);
const float* ActorValueStorage_GetModifiers(const void* storage, const void* avInfo);
float Modifiers_GetSum(const float* modifiers);

struct BSAutoReadLock
{
    void* lock;
};

float TESObjectREFR_GetActorValue(const TESObjectREFR* owner, const void* arInfo)
{
    float value = owner->getBase(arInfo);
    ExtraDataList* extraList = owner->extraList;
    ExtraData* extra;
    {
        BSAutoReadLock guard = { &extraList->readWriteLock };
        BSReadWriteLock_LockForRead(guard.lock);
        extra = BaseExtraList_GetExtraData(&extraList->baseExtraList, 0xc2);
        if (guard.lock)
            BSReadWriteLock_UnlockRead(guard.lock);
    }
    if (extra)
    {
        void* storage = &extra->storage;
        if (storage)
        {
            const float* modifiers = ActorValueStorage_GetModifiers(storage, arInfo);
            value += modifiers ? Modifiers_GetSum(modifiers) : 0.0f;
        }
    }
    return value;
}
}   // namespace ns_TESObjectREFR_GetActorValue

// @f4 0x1404007a0  shared/tesforms/world/TESObjectREFR.cpp:22678
uint64_t CreateActorValueStorage(uint64_t);
uint64_t ActorValueStorage_SetBaseActorValue(uint64_t, uint64_t, float);
uint64_t TESObjectREFR_CheckActorValueStorage(uint64_t, uint64_t);
class DispatchInterface_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t BSTEventSource_ActorValueEvents_ActorValueChangedEvent_Notify(uint64_t, uint64_t);

uint64_t TESObjectREFR_SetBaseActorValue(uint64_t self, uint64_t arInfo, float afValue)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t callResult1 = CreateActorValueStorage(self - 0x58);
    ActorValueStorage_SetBaseActorValue(callResult1, arInfo, afValue);
    TESObjectREFR_CheckActorValueStorage(self - 0x58, arInfo);
    reinterpret_cast<DispatchInterface_4d*>(self - 0x58)->Invoke(0x80000000u);
    localState1.value1 = arInfo;
    localState1.value2 = self - 0x58;
    const uint64_t callResult5 = BSTEventSource_ActorValueEvents_ActorValueChangedEvent_Notify(self + 0x8, reinterpret_cast<uintptr_t>(&localState1));
    return callResult5;
}

// @f4 0x1404009d0  shared/tesforms/world/TESObjectREFR.cpp:22770
namespace ns_TESObjectREFR_RestoreActorValue {


class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;

    uint64_t pHead;
    uint64_t ppTail;
    uint64_t pFlags;
};

class ExtraDataList
{
public:
    uint64_t unk00;
    BaseExtraList baseExtraList;
    BSReadWriteLock lock;
};

struct LockHolder
{
    BSReadWriteLock* pLock;
};

class ActorValueInfo
{
public:
    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t strFullName_StringData_pData;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t pModifiedCallback__Impl;
    uint64_t cFormEditorID_pString;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t pDerivationFunction__Impl;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t strAbbreviation_StringData_pData;
    uint32_t iOldActorValue;
    uint32_t uFlags;
};

struct Modifiers
{
    uint32_t unk00;
    uint32_t unk04;
    float unk08;
};

class ActorValueStorage
{
public:
    const Modifiers* GetModifiers(const ActorValueInfo& arInfo) const;
};

class ExtraActorValueStorage : public BSExtraData
{
public:
    ActorValueStorage storage;
};

class TESObjectREFR
{
public:
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void ModifyActorValue(unsigned int aeType, const ActorValueInfo& arInfo, float afAmount);
    virtual void InitializeData();
    virtual void RestoreActorValue(const ActorValueInfo& arInfo, float afAmount);

    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0A0;
    ExtraDataList* unkA8;
};

// src: PC_PDB_2019 0x1404009d0
void TESObjectREFR::RestoreActorValue(const ActorValueInfo& arInfo, float afAmount)
{
    ExtraDataList* pExtraList = unkA8;
    LockHolder holder;
    holder.pLock = &pExtraList->lock;
    holder.pLock->LockForRead();
    BSExtraData* pExtra = pExtraList->baseExtraList.GetExtraData(0xC2);
    if (holder.pLock)
        holder.pLock->UnlockRead();
    if (!pExtra)
        return;
    ActorValueStorage* pStorage = &static_cast<ExtraActorValueStorage*>(pExtra)->storage;
    if (!pStorage)
        return;
    const Modifiers* pMods = pStorage->GetModifiers(arInfo);
    if (!pMods)
        return;
    if (afAmount > 0.0f && pMods->unk08 < 0.0f)
    {
    }
    else
    {
        uint8_t uBits = (uint8_t)(arInfo.uFlags >> 26);
        if ((uBits & 1) != 0 && afAmount > 0.0f)
            afAmount = -afAmount;
        else
            return;
    }
    ModifyActorValue(2, arInfo, afAmount);
}
}   // namespace ns_TESObjectREFR_RestoreActorValue

// @f4 0x140400b30  shared/tesforms/world/TESObjectREFR.cpp:18906
namespace ns_TESObjectREFR_FindRefFunctor_operator_call_ExtraDataList {
namespace BSContainer
{
enum ForEachResult
{
    kContinue = 0,
    kAbort = 1
};
}

struct TESObjectREFR;
struct ExtraDataList;

struct RefHolder
{
    uint8_t pad[0x28];
    unsigned refCount;
};

struct UIntHandle
{
    unsigned bits;
};

extern unsigned BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* handle, RefHolder* ref);
UIntHandle* ExtraDataList_GetOriginalReferenceHandle(const ExtraDataList* extra, uint32_t* out);

struct TESObjectREFR
{
    struct FindRefFunctor
    {
        RefHolder* ref;    // src: PDB 1.10.155
        uint8_t found;     // src: PDB 1.10.155
        uint32_t stackId;  // src: PDB 1.10.155

        BSContainer::ForEachResult operator()(const ExtraDataList& arExtra);  // src: PC_PDB_2019 0x140400b30
    };
};

BSContainer::ForEachResult TESObjectREFR::FindRefFunctor::operator()(const ExtraDataList& arExtra)
{
    UIntHandle h;
    RefHolder* ref = this->ref;
    if (ref != nullptr && (ref->refCount & 0x3ff) == 0)
        h.bits = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, ref);
        h.bits = resolved;
    }
    unsigned bits = h.bits;

    uint32_t out;
    UIntHandle* handle = ExtraDataList_GetOriginalReferenceHandle(&arExtra, &out);
    if (handle->bits == bits)
    {
        this->found = 1;
        return BSContainer::kContinue;
    }
    ++this->stackId;
    return BSContainer::kAbort;
}
}   // namespace ns_TESObjectREFR_FindRefFunctor_operator_call_ExtraDataList

// @f4 0x140400bc0  shared/tesforms/world/TESObjectREFR.cpp:18922
namespace ns_TESObjectREFR_FindRefFunctor_operator_call_BGSInventoryItem {
struct CallbackTableOwner {
  const void *const *vtable;
};
extern void BGSInventoryItem_ForEachExtraList_TESObjectREFR_FindRefFunctor(void *expected, CallbackTableOwner *owner);
// src: reasoned dispatch when the expected callback matches virtual slot 28.
uint32_t VisitMatchingCallback(CallbackTableOwner *owner, const void **arItem) {
  if (*arItem == owner->vtable[28]) {
    BGSInventoryItem_ForEachExtraList_TESObjectREFR_FindRefFunctor(arItem, owner);
    return BSContainer::Stop;
  }
  return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_FindRefFunctor_operator_call_BGSInventoryItem

// @f4 0x140400fb0  shared/tesforms/world/TESObjectREFR.cpp:16653
namespace ns_TESObjectREFR_HandleOutfitItemsFunctor_operator_call_BGSInventoryItem {
struct Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t count;
    uint32_t unk24;
    void* data;
};

void BGSInventoryItem_ForEachExtraList_TESObjectREFR_HandleOutfitItemsFunctor(Entry* source, Entry* entry);

int TESObjectREFR_HandleOutfitItemsFunctor_operator_call(Entry* entry, Entry* arItem)
{
    void* data = *reinterpret_cast<void**>(&arItem->unk00);

    entry->count = 0;
    entry->data = data;

    BGSInventoryItem_ForEachExtraList_TESObjectREFR_HandleOutfitItemsFunctor(arItem, entry);

    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_HandleOutfitItemsFunctor_operator_call_BGSInventoryItem

// @f4 0x140400fe0  shared/tesforms/world/TESObjectREFR.cpp:16662
namespace ns_TESObjectREFR_HandleOutfitItemsFunctor_operator_call_ExtraDataList {
// src: PC_PDB_2019 0x140400fe0


class ExtraOutfitItem : public BSExtraData {
public:
    uint32_t iID;
};

class ExtraDataList {
public:
    ExtraOutfitItem* GetOutfitItem() const;
};

class TESBoundObject;

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct OutfitArray : BSTArrayHeapAllocator, BSTArrayBase {
};

union SecondData {
    uint64_t value;
    void* ptr;
};

uint32_t BSTArray_Add_HandleOutfitItemsFunctor(OutfitArray* array, TESBoundObject* object, SecondData data);

// src: PC_PDB_2019 0x140400fe0
class TESObjectREFR {
public:
    class HandleOutfitItemsFunctor {
    public:
        virtual BSContainer::ForEachResult operator()(const BGSInventoryItem& item);
        BSContainer::ForEachResult operator()(const ExtraDataList& list);

        OutfitArray items;
        uint32_t index;
        uint32_t outfitID;
        TESBoundObject* object;
        TESObjectREFR* ref;
        void (*setSecondData)(ExtraDataList& list, uint32_t index, SecondData& data);
    };
};

// src: PC_PDB_2019 0x140400fe0
BSContainer::ForEachResult TESObjectREFR::HandleOutfitItemsFunctor::operator()(const ExtraDataList& list)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    ExtraOutfitItem* extra = list.GetOutfitItem();
    if (extra && extra->iID == outfitID) {
        SecondData data;
        setSecondData(const_cast<ExtraDataList&>(list), index, data);
        BSTArray_Add_HandleOutfitItemsFunctor(&items, object, data);
        result = BSContainer::kStop;
    } else {
        ++index;
    }
    return result;
}
}   // namespace ns_TESObjectREFR_HandleOutfitItemsFunctor_operator_call_ExtraDataList

// @f4 0x140401050  shared/tesforms/world/TESObjectREFR.cpp:16679
namespace ns_TESObjectREFR_HandleOutfitItemsFunctor_HandleCollectedItems {
struct HandleOutfitItemsFunctor {
    void* unk00;
    void* OutfitObjectCollectionA_pBuffer;
    void HandleCollectedItems();
};

void BSTArray_ForEach_HandleOutfitItemsFunctor(void** member, HandleOutfitItemsFunctor* owner);

// Hands the owner's second member, together with the owner, to the shared helper.
void HandleOutfitItemsFunctor::HandleCollectedItems()
{
    BSTArray_ForEach_HandleOutfitItemsFunctor(&OutfitObjectCollectionA_pBuffer, this);
}
}   // namespace ns_TESObjectREFR_HandleOutfitItemsFunctor_HandleCollectedItems

// @f4 0x140401070  shared/tesforms/world/TESObjectREFR.cpp:18476
struct RepeatSource
{
    void* unk00;
    void* unk08;
    RepeatSource* next;
    void* unk18;
    uint32_t unk20;
    uint8_t flags;
};

struct RepeatCounter
{
    void* unk00;
    uint32_t remaining;
    bool stopped;

    int TESObjectREFR_IsObjectStackEquippedFunctor_operator_call_Stack(const RepeatSource* source);
};

// Uses up one repeat; with none left (or unlimited), records whether the source is finished and keeps going only
// while an unlimited counter's source is not finished.
int RepeatCounter::TESObjectREFR_IsObjectStackEquippedFunctor_operator_call_Stack(const RepeatSource* source)
{
    int result = 1;
    bool unlimited = remaining == 0xFFFFFFFF;
    if (!unlimited && remaining != 0) {
        --remaining;
    } else {
        stopped = (source->flags & 7) != 0;
        if (stopped || !unlimited)
            result = 0;
    }
    return result;
}

// @f4 0x1404010b0  shared/tesforms/world/TESObjectREFR.cpp:18493
namespace ns_TESObjectREFR_IsObjectStackEquippedFunctor_operator_call {
// A keyed list walk: verify the key, then step the list while a counter drains.  src: reasoned name
struct Node {
    char unknown000[0x10];
    Node* next;
    char unknown018[0x0c];
    unsigned mask;
};

struct Holder {
    void* key;
    int count;
    bool flag;
};

struct Entry {
    void* key;
    Node* node;
};

int TESObjectREFR_IsObjectStackEquippedFunctor_operator_call(Holder* a_holder, Entry* arEquippedItem)
{
    if (arEquippedItem->key == a_holder->key)
    {
        Node* node = arEquippedItem->node;
        int keep = 1;
        do
        {
            if (!node)
                return BSContainer::Stop;
            int count = a_holder->count;
            bool atEnd = (count == -1);
            keep = 1;
            if (atEnd || count == 0)
            {
                bool set = (node->mask & 7) != 0;
                a_holder->flag = set;
                if (set || !atEnd)
                    keep = 0;
            }
            else
            {
                a_holder->count = count - 1;
            }
            node = node->next;
        } while (keep == 1);
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_IsObjectStackEquippedFunctor_operator_call

// @f4 0x140401120  shared/tesforms/world/TESObjectREFR.cpp:17006
namespace ns_TESObjectREFR_FindLeveledItemObjectFunctor_operator_call_Stack {
extern "C" int ExtraDataList_GetExtraLevelItemFormID(void* self);

struct Cls {
    uint32_t unk00;
    uint8_t unk04[0x4];
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

struct Cls_arg {
    uint8_t unk00[0x18];
    void* unk18;
    uint32_t unk20;
};

extern "C" int TESObjectREFR_FindLeveledItemObjectFunctor_operator_call_Stack(Cls* self, Cls_arg* arStack)
{
    int result = ExtraDataList_GetExtraLevelItemFormID(arStack->unk18);
    if (result == static_cast<int>(self->unk00)) {
        void** p = static_cast<void**>(self->unk10);
        self->unk08 = *p;
        self->unk1c = arStack->unk20;
        return BSContainer::Stop;
    }
    self->unk08 = nullptr;
    self->unk18++;
    self->unk1c = 0;
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_FindLeveledItemObjectFunctor_operator_call_Stack

// @f4 0x140401180  shared/tesforms/world/TESObjectREFR.cpp:17024
namespace ns_TESObjectREFR_FindLeveledItemObjectFunctor_operator_call {
extern "C" void BGSInventoryItem_ForEachStack_TESObjectREFR_FindLeveledItemObjectFunctor(void* self, void* param);

struct TESObjectREFR_FindLeveledItemObjectFunctor_operator_call_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

extern "C" uint32_t TESObjectREFR_FindLeveledItemObjectFunctor_operator_call(TESObjectREFR_FindLeveledItemObjectFunctor_operator_call_Struct* self, void* arItem)
{
    uint32_t result;
    self->unk10 = (uint64_t)arItem;
    self->unk18 = 0;
    BGSInventoryItem_ForEachStack_TESObjectREFR_FindLeveledItemObjectFunctor(arItem, self);
    result = (self->unk08 == 0) ? 1 : 0;
    return result;
}
}   // namespace ns_TESObjectREFR_FindLeveledItemObjectFunctor_operator_call

// @f4 0x1404011c0  shared/tesforms/world/TESObjectREFR.cpp:16625
namespace ns_TESObjectREFR_TESAudioAcousticSpaceAutoLocker_ctor {
void TESAudio_LockAcousticSpace(unsigned char);

void* TESObjectREFR_TESAudioAcousticSpaceAutoLocker_ctor(void* apArg1)
{
    TESAudio_LockAcousticSpace(1);
    return apArg1;
}
}   // namespace ns_TESObjectREFR_TESAudioAcousticSpaceAutoLocker_ctor

// @f4 0x1404011e0  shared/tesforms/world/TESObjectREFR.cpp:16626
extern void TESAudio_LockAcousticSpace(unsigned int value);
void TESObjectREFR_TESAudioAcousticSpaceAutoLocker_dtor()
{
    TESAudio_LockAcousticSpace(0);
}

// @f4 0x1404011f0  shared/tesforms/world/TESObjectREFR.cpp:1208
namespace ns_TESObjectREFR_HasContainer {
class TESBoundObject;
struct TESObjectREFR
{
    uint8_t unk00[0xe0];
    TESBoundObject* data_pObjectReference;
};

extern "C" void* TESForm_GetFormComponent_2(void* rcx, int32_t edx);

extern "C" void* TESObjectREFR_HasContainer(const TESObjectREFR* self)
{
    void* target = self->data_pObjectReference;

    if (target != nullptr)
    {
        return TESForm_GetFormComponent_2(target, 0x544e4343);
    }

    return 0;
}
}   // namespace ns_TESObjectREFR_HasContainer

// @f4 0x140401210  shared/tesforms/world/TESObjectREFR.cpp:19990
struct EntryRecord {
    uint32_t type;
    void* key;
    void* value;
};

struct EntryRecordList {
    void* unk00;
    EntryRecord** data;
    uint32_t size;
};

struct AddAliasContainerListFunctor {
    void* rRef;
    void* pQuest;
    uint32_t uiAliasID;
};

void AddAliasContainerListFunctor_AddAliasContainerObject(AddAliasContainerListFunctor* context, void* key, uint32_t type, void* value, void* userData, uint32_t flags,
                   void* extra);

// src: reasoned name (visits every record of a list with the same context)
void EntryRecordList_VisitAll(void* owner, EntryRecordList* list, void* userData, uint32_t flags) {
    if (list) {
        AddAliasContainerListFunctor context = {owner, userData, flags};
        for (uint32_t i = 0; i < list->size; ++i) {
            EntryRecord* record = list->data[i];
            AddAliasContainerListFunctor_AddAliasContainerObject(&context, record->key, record->type, record->value, context.pQuest, context.uiAliasID, 0);
        }
    }
}

// @f4 0x1404012a0  shared/tesforms/world/TESObjectREFR.cpp:20001
namespace ns_TESObjectREFR_RemoveNonAliasInventoryItems {
struct TESObjectREFR;
struct Actor;

struct BGSInventoryList
{
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t DataA_pBuffer;
    uint64_t unknown60;
    uint32_t pendingCount;
};

class TESFileArray;
struct TESObjectREFR
{
    typedef void (*StateFinished)(TESObjectREFR*);
    StateFinished* virtualFunctions;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;

    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unknowna0;
    uint64_t unknowna8;
    uint64_t unknownb0;
    uint64_t pParentCell;
    uint64_t unknownc0;
    uint64_t unknownc8;
    uint64_t unknownd0;
    uint64_t unknownd8;
    uint64_t data_pObjectReference;
    uint64_t unknowne8;
    uint64_t pLoadedData;
    BGSInventoryList* pInventoryList;

    void TESObjectREFR_RemoveNonAliasInventoryItems();
};

bool PowerArmor_QActorInPowerArmor(Actor* actor);
void PowerArmor_ResetActorInPowerArmor(Actor* actor, bool enabled);
void BGSInventoryList_RemoveNonAliasItems(BGSInventoryList* state);

void TESObjectREFR::TESObjectREFR_RemoveNonAliasInventoryItems()
{
    if (pInventoryList)
    {
        Actor* actor = cFormType == 0x41 ? reinterpret_cast<Actor*>(this) : 0;
        if (actor && PowerArmor_QActorInPowerArmor(actor))
        {
            PowerArmor_ResetActorInPowerArmor(actor, true);
        }

        BGSInventoryList_RemoveNonAliasItems(pInventoryList);
        if (pInventoryList->pendingCount == 0)
        {
            return virtualFunctions[0xa8](this);
        }
    }
}
}   // namespace ns_TESObjectREFR_RemoveNonAliasInventoryItems

// @f4 0x140401320  shared/tesforms/world/TESObjectREFR.cpp:22899
namespace ns_TESObjectREFR_CanCollectObject {

enum ENUM_FORM_ID
{
    kFormType_STAT = 0x24,
    kFormType_SCOL = 0x25
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t aucType);
    bool HasExtra(uint8_t aucType) const;
};


class TESForm
{
public:
    virtual ~TESForm();
    uint8_t pad08[0x08];
    uint32_t uiFormFlags;
    uint8_t pad14[0x06];
    uint8_t cFormType;

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }
    bool IsDisabled() const { return ((uiFormFlags >> 11) & 1) != 0; }
    bool IsNonOccluderOrCollected() const { return ((uiFormFlags >> 22) & 1) != 0; }
};

class TESBoundObject : public TESForm
{
};

class BGSDestructibleObjectForm
{
public:
    static bool IsDestructible(TESForm* apForm);
};

class TESObjectREFR;

namespace Workshop
{
    bool HasRecipe(const TESObjectREFR& arRef);
    TESObjectREFR* FindNearestValidWorkshop(const TESObjectREFR& arRef);
}

namespace TESHavokUtilities
{
    bool Should3DRagDoll(const TESObjectREFR* apRef, NiAVObject* apObj);
}

bool HasSafeLinkData(const ExtraDataList& arList);
void BSVisit_TraverseScenegraphAVObjects_lambda_1c3e61f1(NiAVObject* apObj, void* apVisitor);

class TESObjectREFR : public TESForm
{
public:
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void v028(); virtual void v030(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void v190(); virtual void v198();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void v260(); virtual void v268(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
    virtual void v380(); virtual void v388(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
    virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void v458();
    virtual NiAVObject* Get3D() const;

    uint8_t pad20[0x28];
    IAnimationGraphManagerHolder AnimGraphHolder;
    uint8_t pad50[0x90];
    TESBoundObject* pBaseObject;
    uint8_t padE8[0x18];
    ExtraDataList* spExtraList;

    bool IsSkyStaticRef() const;
    bool IsMarker() const;
    BGSLocationRefType* GetBaseLocationRefType() const;

    // src: PC_PDB_2019 0x140401320
    bool CanCollectObject() const;
};

// src: PC_PDB_2019 0x140401320
bool TESObjectREFR::CanCollectObject() const
{
    bool bcollectable = false;
    switch (pBaseObject->GetFormType())
    {
    case kFormType_STAT:
    case kFormType_SCOL:
        if (Get3D() && !IsDisabled() && !AnimGraphHolder.HasAnimationGraphManager() && !IsSkyStaticRef() && !IsMarker())
        {
            bcollectable = (!IsNonOccluderOrCollected() && !pBaseObject->IsNonOccluderOrCollected());
            bcollectable = bcollectable && (spExtraList->GetByType(0x6d) == nullptr);
            bcollectable = bcollectable && (!spExtraList->HasExtra(0x8b) && !GetBaseLocationRefType());
            bcollectable = bcollectable && HasSafeLinkData(*spExtraList);
            bcollectable = bcollectable && !spExtraList->HasExtra(0x36);
            bcollectable = bcollectable && (!spExtraList->HasExtra(0xac) && !spExtraList->HasExtra(0xad));
            bcollectable = bcollectable && !spExtraList->HasExtra(0x63);
            bcollectable = bcollectable && !BGSDestructibleObjectForm::IsDestructible(pBaseObject);
            bcollectable = bcollectable && !(Workshop::HasRecipe(*this) && Workshop::FindNearestValidWorkshop(*this));
            bcollectable = bcollectable && !TESHavokUtilities::Should3DRagDoll(this, Get3D());
            if (bcollectable)
            {
                bool bfoundtrishape = false;
                struct ScenegraphVisitor
                {
                    bool* pbCollectable;
                    bool* pbFoundTriShape;
                } kVisitor = { &bcollectable, &bfoundtrishape };
                BSVisit_TraverseScenegraphAVObjects_lambda_1c3e61f1(Get3D(), &kVisitor);
                bcollectable = (bcollectable && bfoundtrishape);
            }
        }
        break;
    default:
        break;
    }
    return bcollectable;
}
}   // namespace ns_TESObjectREFR_CanCollectObject

// @f4 0x140401940  shared/tesforms/world/TESObjectREFR.cpp:23394
namespace ns_TESObjectREFR_InvalidatesPreCalcDataForCell {
struct TESObjectREFR_InvalidatesPreCalcDataForCell_Form;
bool TESObjectCELL_IsCombinedObjectRef(TESObjectREFR_InvalidatesPreCalcDataForCell_Form* other, TESObjectREFR_InvalidatesPreCalcDataForCell_Form* form);

// Reasoned: whether the other form is from the same file (top byte of the id at 0x14) and passes the check.
struct TESObjectREFR_InvalidatesPreCalcDataForCell_Form
{
    bool TESObjectREFR_InvalidatesPreCalcDataForCell(TESObjectREFR_InvalidatesPreCalcDataForCell_Form* other);

    uint8_t  unk00[0x14];
    uint32_t formID; // 0x14
};

bool TESObjectREFR_InvalidatesPreCalcDataForCell_Form::TESObjectREFR_InvalidatesPreCalcDataForCell(TESObjectREFR_InvalidatesPreCalcDataForCell_Form* apCell)
{
    if (apCell && ((apCell->formID ^ formID) & 0xff000000) == 0)
        return TESObjectCELL_IsCombinedObjectRef(apCell, this);
    return false;
}
}   // namespace ns_TESObjectREFR_InvalidatesPreCalcDataForCell

// @f4 0x140402270  shared/tesforms/world/TESObjectREFR.cpp:12147
namespace ns_TESObjectREFR_QuickRelease_MagicUtilities {
class TESObjectREFR;
extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueQuickRelease(void*, void*, void*);

void TESObjectREFR_QuickRelease_MagicUtilities(TESObjectREFR* apArg1, void* arParams)
{
    TaskQueueInterface_QueueQuickRelease(TaskQueueInterface_pInstance, apArg1, arParams);
}
}   // namespace ns_TESObjectREFR_QuickRelease_MagicUtilities

// @f4 0x140402290  shared/tesforms/world/TESObjectREFR.cpp:12158
extern "C" void* TaskQueueInterface_pInstance;
extern "C" void TaskQueueInterface_QueueQuickRelease(void* self, void* a, void* b);

extern "C" void TESObjectREFR_QuickRelease_MagicItem(void* a, void* b, void* c, void* d)
{
    struct Local {
        void* p20;
        void* p28;
        void* p30;
        uint64_t q38;
        uint32_t d40;
        uint8_t b44;
    } local;
    local.p20 = b;
    local.p28 = c;
    local.q38 = 0;
    local.d40 = 0;
    local.b44 = 0;
    local.p30 = d;
    TaskQueueInterface_QueueQuickRelease(TaskQueueInterface_pInstance, a, &local);
}

// @f4 0x1404022e0  shared/tesforms/world/TESObjectREFR.cpp:12166
namespace ns_TESObjectREFR_GetVATStarget {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    TESFileArray* sourceFiles;
    struct {
        uint32_t : 24;
        uint32_t destructible : 1;
        uint32_t : 1;
        uint32_t invertVATSTarget : 1;
    } flags;
    bool InvertsVATSTarget() const { return flags.invertVATSTarget != 0; }
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};
class DestructibleObjectData {
public:
    uint32_t health;
    uint8_t stageCount;
    uint8_t flags;
};
class BGSDestructibleObjectForm {
public:
    virtual ~BGSDestructibleObjectForm();
    DestructibleObjectData* data;
    static BGSDestructibleObjectForm* GetDestructionForm(TESForm*);
};
class TESBoundObject : public TESForm {};
class TESObjectREFR : public TESForm {
public:
    TESBoundObject* BaseObject() const {
        return *reinterpret_cast<TESBoundObject* const*>(reinterpret_cast<const char*>(this) + 0xe0);
    }
    bool GetVATStarget();
};

// src: PC_PDB_2019 0x1404022e0
bool TESObjectREFR::GetVATStarget()
{
    bool targetable = false;
    if (flags.destructible) {
        BGSDestructibleObjectForm* destructible = BGSDestructibleObjectForm::GetDestructionForm(BaseObject());
        if (destructible)
            targetable = destructible->data && (destructible->data->flags & 1) > 0;
        if (InvertsVATSTarget())
            targetable = !targetable;
    }
    return targetable;
}
}   // namespace ns_TESObjectREFR_GetVATStarget

// @f4 0x140402350  shared/tesforms/world/TESObjectREFR.cpp:15412
namespace ns_TESObjectREFR_IsChild {
class TESObjectREFR;

bool TESObjectREFR_IsChild(const TESObjectREFR*)
{
    return false;
}
}   // namespace ns_TESObjectREFR_IsChild

// @f4 0x140402360  shared/tesforms/world/TESObjectREFR.cpp:12251
namespace ns_TESObjectREFR_ClampToGround {

class TESObjectCELL;
bool TESObjectCELL_GetLandHeight(TESObjectCELL* cell, const NiPoint3* position, float* height) throw();

// src: RTTI
class TESObjectREFR {
public:
    bool ClampToGround() throw();

    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    TESObjectCELL* parentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    NiPoint3 position;
};

void TESObjectREFR_SetLocationOnReference(TESObjectREFR* reference, const NiPoint3* position) throw();

// Moves the reference to the height its cell reports for where it stands; false when there is no cell or no height.
bool TESObjectREFR::ClampToGround() throw()
{
    TESObjectCELL* cell = parentCell;
    if (cell) {
        NiPoint3 pos(position);
        float fheight;
        if (TESObjectCELL_GetLandHeight(cell, &pos, &fheight)) {
            pos.z = fheight;
            TESObjectREFR_SetLocationOnReference(this, &pos);
            return true;
        }
    }
    return false;
}
}   // namespace ns_TESObjectREFR_ClampToGround

// @f4 0x140402520  shared/tesforms/world/TESObjectREFR.cpp:12345
namespace ns_TESObjectREFR_DetachHavok {

// Holds a read lock for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class TESObjectCELL;

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const throw();

    BSExtraData* pHead;
    void* ppTail;
    void* pPresence;
};

// src: PC_PDB_2019 (ExtraDataList: the base list at 0x8, its lock at 0x20)
class ExtraDataList;

namespace BGSWaterCollisionManager
{
    class BGSWaterUpdateI;
}

class ExtraDataList
{
public:
    virtual ~ExtraDataList();

    BGSWaterCollisionManager::BGSWaterUpdateI* GetWater() const;
    void SetWater(BGSWaterCollisionManager::BGSWaterUpdateI* apWater);

    BaseExtraList kList;                    // 0x08
    mutable BSReadWriteLock kExtraRWLock;   // 0x20
};

class TESObjectREFR;

// A listener told when the reference's physics goes away (names assumed).
class InitActionI
{
public:
    virtual ~InitActionI();
    virtual void unresolved_vfunc_1();
    virtual void OnDetachHavok(TESObjectREFR* apRef);   // slot 2 (+0x10)

    InitActionI* upNext;   // 0x08
};

// The extra data of type 0x16: its listeners at 0x18 (names assumed).
class ExtraHavokDetachListeners
{
public:
    char cExtraData[0x18];
    InitActionI* pListeners;   // 0x18
};

enum
{
    EXTRA_HAVOK_DETACH_LISTENERS = 0x16,
    FORM_TYPE_ACOUSTIC_SPACE = 0x13
};

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    void RemoveWaterObject(BGSWaterCollisionManager::BGSWaterUpdateI& arWater);
};

// src: PC_PDB_2019 (TESForm: its form type at 0x1a)
class TESForm
{
public:
    char cData00[0x1a];
    unsigned char ucFormType;   // 0x1a
};

// src: PC_PDB_2019 (LOADED_REF_DATA: its flags at 0x20)
struct LOADED_REF_DATA
{
    char cData00[0x20];
    unsigned short usFlags;   // 0x20: bit 0 = the physics is attached (name assumed)
};

namespace TESAudio
{
    void ExitAcousticSpaceBound(TESObjectREFR& arRef);
}

namespace BGSAcousticSpaceListener
{
    void Evict(TESObjectREFR& arRef);
}

// The visitor (a lambda in the game) that detaches the physics of each object of the scene graph.
struct DetachHavokVisitor
{
    bool bUnused;
};

bool BSVisit_TraverseScenegraphAVObjects_lambda_e7c79164(NiAVObject* apRoot, DetachHavokVisitor& arVisitor);   // BSVisit::TraverseScenegraphAVObjects<lambda>

// src: PC_PDB_2019 (TESObjectREFR: Get3D in vtable slot 140; the parent cell at 0xb8, the base object at 0xe0, the
// loaded data at 0xf0, the extra data list at 0x100)
class TESObjectREFR
{
public:
    virtual void unresolved_vfunc_000();
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)
    virtual bool DetachHavok(NiAVObject* ap3d);

    bool GeneratePhysicsSaveExtra();
    void ReleaseTriggers();

    // The detach listeners kept in the extra data, read under the list's lock.
    ExtraHavokDetachListeners* GetHavokDetachListeners() const
    {
        ExtraDataList* pList = spExtraList;
        BSAutoReadLock kLock(&pList->kExtraRWLock);
        return reinterpret_cast<ExtraHavokDetachListeners*>(pList->kList.GetExtraData(EXTRA_HAVOK_DETACH_LISTENERS));
    }

    char cRefData[0xb8 - 0x08];
    TESObjectCELL* pParentCell;          // 0xb8
    char cRefDataC0[0xe0 - 0xc0];
    TESForm* pObjectReference;           // 0xe0
    char cRefDataE8[0xf0 - 0xe8];
    LOADED_REF_DATA* pLoadedData;        // 0xf0
    char cRefDataF8[0x100 - 0xf8];
    ExtraDataList* spExtraList;          // 0x100
};

// Detaches the reference's physics: unless another object than its own 3D is given, it saves the physics state and
// releases what depends on it first.
// src: PC_PDB_2019 0x140402520
bool TESObjectREFR::DetachHavok(NiAVObject* ap3d)
{
    NiAVObject* pCurrent3D = Get3D();
    const bool bOther3D = ap3d && pCurrent3D && pCurrent3D != ap3d;
    NiAVObject* p3D = ap3d ? ap3d : pCurrent3D;
    if (!bOther3D)
    {
        GeneratePhysicsSaveExtra();
        if (pObjectReference && pObjectReference->ucFormType == FORM_TYPE_ACOUSTIC_SPACE)
        {
            TESAudio::ExitAcousticSpaceBound(*this);
            BGSAcousticSpaceListener::Evict(*this);
        }
        ReleaseTriggers();
        BGSWaterCollisionManager::BGSWaterUpdateI* pWater = spExtraList->GetWater();
        if (pWater)
        {
            if (pParentCell)
                pParentCell->RemoveWaterObject(*pWater);
            spExtraList->SetWater(0);
        }
        ExtraHavokDetachListeners* pListeners = GetHavokDetachListeners();
        if (pListeners)
        {
            for (InitActionI* pListener = pListeners->pListeners; pListener; pListener = pListener->upNext)
                pListener->OnDetachHavok(this);
        }
        if (pLoadedData)
            pLoadedData->usFlags &= ~1;
    }
    if (p3D)
    {
        DetachHavokVisitor kVisitor = {};
        BSVisit_TraverseScenegraphAVObjects_lambda_e7c79164(p3D, kVisitor);
        return true;
    }
    return false;
}
}   // namespace ns_TESObjectREFR_DetachHavok

// @f4 0x1404032a0  shared/tesforms/world/TESObjectREFR.cpp:12424
namespace ns_TESObjectREFR_ReleaseTriggers {
// src: PC_PDB_2019 0x1404032a0
struct BGSPrimitive; struct ZoneEntry; struct TESTrapListener;
extern BGSPrimitive* ExtraDataList_GetPrimitive(void* extraList);
extern TESTrapListener* TESTrapListener_GetListener(void* self);
extern void BGSZoneTargetListener_RemoveZoneEntry(TESTrapListener* l, ZoneEntry* e);
extern void ActiveTriggers_ClearCurrentRefs(void* handle);
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
struct Handle { unsigned int value; };
extern void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(Handle* out, void* ref);
struct TESObjectREFR {
    char pad[0x28]; unsigned int flags;
    char pad2[0xd4]; void* extraList;
    void ReleaseTriggers();
};
void TESObjectREFR::ReleaseTriggers() {

    if (!ExtraDataList_GetPrimitive(extraList)) return;
    TESTrapListener* l = TESTrapListener_GetListener(this);
    if (!l) return;
    Handle hhandle;
    unsigned int h;
    if (!(flags & 0x3ff)) h = BSUntypedPointerHandle_21_5_hNull;
    else { BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&hhandle, this); h = hhandle.value; }
    ZoneEntry* e = *(ZoneEntry**)((char*)l + 8);
    while (e && *(unsigned int*)((char*)e + 0x1c) != h)
        e = *(ZoneEntry**)((char*)e + 0x10);
    BGSZoneTargetListener_RemoveZoneEntry(l, e);
    hhandle.value = h; ActiveTriggers_ClearCurrentRefs(&hhandle);
}
}   // namespace ns_TESObjectREFR_ReleaseTriggers

// @f4 0x140403340  shared/tesforms/world/TESObjectREFR.cpp:12447
uint64_t TESTrapListener_GetListener();
uint64_t BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint64_t, uint64_t);
uint64_t ActiveTriggers_GetNumRefsInTrigger(uint64_t);

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

uint64_t TESObjectREFR_GetObjectsInZone(uint64_t self)
{
    uint32_t outputValue1;
    const uint64_t callResult91 = TESTrapListener_GetListener();
    if (!(callResult91 == 0)) {
        if ((!(self == 0)) && (!(((*reinterpret_cast<const uint32_t*>(self + 0x28)) & 0x3ff) != 0))) {
            const uint32_t value331 = BSUntypedPointerHandle_21_5_hNull;
            outputValue1 = value331;
            const uint64_t callResult481 = ActiveTriggers_GetNumRefsInTrigger(reinterpret_cast<uintptr_t>(&outputValue1));
            return callResult481;
        } else {
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(reinterpret_cast<uintptr_t>(&outputValue1), self);
            const uint64_t callResult771 = ActiveTriggers_GetNumRefsInTrigger(reinterpret_cast<uintptr_t>(&outputValue1));
            return callResult771;
        }
    } else {
        return callResult91;
    }
}

// @f4 0x1404033c0  shared/tesforms/world/TESObjectREFR.cpp:6199
namespace ns_TESObjectREFR_Is3DHighPriority {
// addr: 0x1404033c0
// src: reasoned from field offsets and the bound-size callee

class TESBoundObject
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual bool Check();

    char pad08[8];
    uint32_t flags;             // 0x10

    bool IsFlag15() const { return (flags >> 15) & 1; }
};

struct TESObjectREFR
{
    bool TESObjectREFR_Is3DHighPriority();

    char pad00[0x10];
    uint32_t flags;             // 0x10
    char pad14[6];
    uint8_t type;               // 0x1a
    char pad1b[0xe0 - 0x1b];
    TESBoundObject* ref;         // 0xe0
};

extern float real_442f0000;
float TESBoundObject_GetBoundSize(TESBoundObject* ref) throw();

bool TESObjectREFR::TESObjectREFR_Is3DHighPriority()
{
    bool result = false;
    if ((flags & 0x8000) || (ref && ref->IsFlag15()))
        result = true;
    if (!result && !(type == 0x41 ? this : 0) && !(ref && ref->Check()))
    {
        if (TESBoundObject_GetBoundSize(ref) > real_442f0000)
            result = true;
    }
    return result;
}
}   // namespace ns_TESObjectREFR_Is3DHighPriority

// @f4 0x140403460  shared/tesforms/world/TESObjectREFR.cpp:6220
// Does nothing (an empty override or callback).
void TESObjectREFR_AdjustQueuePriority()
{
}

// @f4 0x140404320  shared/tesforms/world/TESObjectREFR.cpp:6900
namespace ns_TESObjectREFR_QueueEmbeddedWeapons {

namespace TESModelDB
{
    class TESQueuedHandles;
}

namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType;
    };
}

namespace BGSMod
{
    namespace Attachment
    {
        // src: PC_PDB_2019 (BGSMod::Attachment::Mod)
        class Mod
        {
        public:
            unsigned int Queue(TESModelDB::TESQueuedHandles& arQueue, BSModelDB::DBTraits::ArgsType& arArgs, bool abSkipModels) const throw();
        };
    }
}


// Holds a read lock for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (TESForm: its type at 0x1a)
class TESForm
{
public:
    virtual void unresolved_vfunc_000();

    char cFormData[0x1a - 0x08];
    unsigned char cFormType;   // 0x1a
};

// src: PC_PDB_2019 (TESObjectWEAP: its flags at 0x2a8 (bit 19 = embedded weapon), the embedded weapon mod at 0x2e0)
class TESObjectWEAP : public TESForm
{
public:
    bool IsEmbeddedWeapon() const { return (uiWeaponFlags >> 19) & 1; }

    char cWeaponData[0x2a8 - sizeof(TESForm)];
    unsigned int uiWeaponFlags;                     // 0x2a8
    char cWeaponData2[0x2e0 - 0x2ac];
    const BGSMod::Attachment::Mod* pEmbeddedWeaponMod;   // 0x2e0
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes: the object first)
struct BGSInventoryItem
{
    TESForm* pObject;
    void* pStackData;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++() { ++pCurrent; return *this; }
        const T& operator*() const { return *pCurrent; }
        const T* operator->() const { return pCurrent; }

        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }
};

// src: PC_PDB_2019 (BGSInventoryList: the items at 0x58, the lock at 0x78)
class BGSInventoryList
{
public:
    char cListData[0x58];
    BSTArray<BGSInventoryItem> kData;      // 0x58
    char cListData2[0x78 - 0x70];
    mutable BSReadWriteLock kRWLock;       // 0x78
};

// src: PC_PDB_2019 (TESObjectREFR: Get3D in vtable slot 140, the inventory list at 0xf8)
class TESObjectREFR : public TESForm
{
public:
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)

    bool MakeInventoryChanges() throw();
    void QueueEmbeddedWeapons(TESModelDB::TESQueuedHandles& arQueue, BSModelDB::DBTraits::ArgsType& arArgs);

    char cRefData[0xf8 - sizeof(TESForm)];
    BGSInventoryList* pInventoryList;    // 0xf8
};

// Queues the models of the embedded weapons an actor carries in its inventory.
// src: PC_PDB_2019 0x140404320
void TESObjectREFR::QueueEmbeddedWeapons(TESModelDB::TESQueuedHandles& arQueue, BSModelDB::DBTraits::ArgsType& arArgs)
{
    TESObjectREFR* pActor = cFormType == 0x41 ? this : 0;
    if (pActor && Get3D() && MakeInventoryChanges())
    {
        BGSInventoryList* pList = pInventoryList;
        BSAutoReadLock kLock(&pList->kRWLock);
        BSTArray<BGSInventoryItem>::const_iterator it = pList->kData.begin();
        const BSTArray<BGSInventoryItem>::const_iterator itEnd = pList->kData.end();
        for (; it != itEnd; ++it)
        {
            TESForm* pObject = it->pObject;
            if (pObject->cFormType == 0x2b)
            {
                const TESObjectWEAP* pWeapon = static_cast<const TESObjectWEAP*>(pObject);
                if (pWeapon->IsEmbeddedWeapon() && pWeapon->pEmbeddedWeaponMod)
                    pWeapon->pEmbeddedWeaponMod->Queue(arQueue, arArgs, false);
            }
        }
    }
}
}   // namespace ns_TESObjectREFR_QueueEmbeddedWeapons

// @f4 0x1404044f0  shared/tesforms/world/TESObjectREFR.cpp:6960
namespace ns_TESObjectREFR_AttachEmbeddedWeapon {
struct TESObjectREFR;
struct Object2;
struct TESObjectWEAP;
struct Object4;
struct NiAVObject;

struct TESObjectREFR
{
    uint8_t pad0[0x1a];
    unsigned char cFormType; // +0x1a
    uint8_t pad1b[0xc5];
    Object2* data_pObjectReference; // +0xe0
    void AttachEmbeddedWeapon(TESObjectWEAP* apWeapon, NiAVObject* apRef3D);
};

struct Object2
{
    uint8_t pad0[0x1b8];
    void* m1b8; // +0x1b8
};

struct TESObjectWEAP
{
    uint8_t pad0[0xf0];
    unsigned char mf0; // +0xf0
    uint8_t padf1[0x1ef];
    void* pEmbeddedWeaponMod; // +0x2e0
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void* vf7(int);
};

struct NiAVObject
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
    virtual void IsSwitchNode();
    virtual void* IsFadeNode();
    uint8_t pad8[0x100];
    int m108; // +0x108
};

unsigned char BGSObjectInstanceExtra_AlreadyAttached(void*, void*, void*);
void* BGSMod_Attachment_Mod_TryAttach3DRecurse(void*, void*, void*, int);
void* GetNodeSuffix(void*);
void* BGSBodyPartData_GetBodyPart_BGSEquipSlot(void*, void*);
void* TESRace_GetBodyPartData(void*, void*, void*);
void* BSFixedString_QString(void*);

void TESObjectREFR::AttachEmbeddedWeapon(TESObjectWEAP* apWeapon, NiAVObject* apRef3D)
{
    void* value22 = 0;
    void* value23 = apRef3D;
    void* value24 = apWeapon;
    if ((cFormType == 0x41 ? this : 0) != 0)
    {
        auto t1 = data_pObjectReference->m1b8;
        void* result = TESRace_GetBodyPartData(t1, apWeapon, apRef3D);
        void* value18 = 0;
        void* value19 = apRef3D;
        void* value20 = apWeapon;
        void* value21 = result;
        if (((result != 0 && apWeapon != 0) && apWeapon->pEmbeddedWeaponMod != 0) && apRef3D != 0)
        {
            Object4* sub = (Object4*)&apWeapon->mf0;
            void* result2 = sub->vf7(0);
            void* result3 = BGSBodyPartData_GetBodyPart_BGSEquipSlot(result, result2);
            void* value15 = 0;
            void* value16 = apRef3D;
            void* value17 = apWeapon;
            if ((((uint8_t)(((unsigned __int64)apRef3D->m108) >> 14) & 1)) != 0)
            {
                void* result4 = apRef3D->IsFadeNode();
                void* value13 = 0;
                void* value14 = apWeapon;
                if (0 != result4)
                {
                    void* value9 = 0;
                    void* value10 = apWeapon->pEmbeddedWeaponMod;
                    if (0 != result3)
                    {
                        void* __restrict value6 = apWeapon->pEmbeddedWeaponMod;
                        void* result5 = BSFixedString_QString(result3);
                        void* result6 = GetNodeSuffix(result5);
                        value9 = result6;
                        value10 = value6;
                    }
                    unsigned char result7 = BGSObjectInstanceExtra_AlreadyAttached(result4, value10, value9);
                    if (result7 == 0)
                    {
                        BGSMod_Attachment_Mod_TryAttach3DRecurse(value10, result4, value9, 0);
                    }
                    value13 = value9;
                    value14 = value10;
                    value15 = value13;
                }
                value16 = result4;
                value17 = value14;
            }
            value18 = value15;
            value19 = value16;
            value20 = value17;
            value21 = result3;
        }
        value22 = value18;
        value23 = value19;
        value24 = value20;
    }
}
}   // namespace ns_TESObjectREFR_AttachEmbeddedWeapon

// @f4 0x140404600  shared/tesforms/world/TESObjectREFR.cpp:6984
namespace ns_TESObjectREFR_DetachEmbeddedWeapon {
struct TESObjectREFR;
struct Object2;
struct TESObjectWEAP;
struct Object4;
struct NiAVObject;

struct TESObjectREFR
{
    uint8_t pad0[0x1a];
    unsigned char cFormType;
    uint8_t pad1b[0xc5];
    Object2* data_pObjectReference;
    void DetachEmbeddedWeapon(TESObjectWEAP* apWeapon, NiAVObject* apRef3D);
};

struct Object2
{
    uint8_t pad0[0x1b8];
    void* m1b8;
};

struct TESObjectWEAP
{
    uint8_t pad0[0xf0];
    unsigned char mf0;
    uint8_t padf1[0x1ef];
    void* pEmbeddedWeaponMod;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void* vf7(int);
};

struct NiAVObject
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void* vf4();
};

struct StackObj20
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};

void* GetNodeSuffix(void*);
void* NiNode_ForEachChild_lambda_cbf364f3(void*, void*);
void* BGSBodyPartData_GetBodyPart_BGSEquipSlot(void*, void*);
void* TESRace_GetBodyPartData(void*, void*, void*);
void* BSFixedString_QString(void*);
extern "C" __declspec(dllimport) int __cdecl atoi(char const*);

void TESObjectREFR::DetachEmbeddedWeapon(TESObjectWEAP* apWeapon, NiAVObject* apRef3D)
{
    unsigned char ucattachmentIndex;
    StackObj20 tmp3;
    if ((cFormType == 0x41 ? this : 0) != 0)
    {
        void* hoist0 = data_pObjectReference->m1b8;
        void* result = TESRace_GetBodyPartData(hoist0, apWeapon, apRef3D);
        if (result != 0 && apWeapon != 0 && apWeapon->pEmbeddedWeaponMod != 0 && apRef3D != 0)
        {
            Object4* sub = (Object4*)&apWeapon->mf0;
            void* result2 = sub->vf7(0);
            void* result3 = BGSBodyPartData_GetBodyPart_BGSEquipSlot(result, result2);
            if (result3 != 0)
            {
                void* result4 = BSFixedString_QString(result3);
                void* result5 = GetNodeSuffix(result4);
                if (result5 != 0)
                {
                    ucattachmentIndex = (unsigned char)atoi((char const*)result5);
                }
                else
                {
                    ucattachmentIndex = 0xff;
                }
            }
            else
            {
                ucattachmentIndex = 0xff;
            }
            tmp3.m0 = &ucattachmentIndex;
            tmp3.m8 = &apWeapon;
            tmp3.m10 = this;
            tmp3.m18 = &apRef3D;
            void* result7 = apRef3D->vf4();
            NiNode_ForEachChild_lambda_cbf364f3(result7, &tmp3);
        }
    }
}
}   // namespace ns_TESObjectREFR_DetachEmbeddedWeapon

// @f4 0x140404710  shared/tesforms/world/TESObjectREFR.cpp:8061
namespace ns_TESObjectREFR_Release3DRelatedData {
class BaseExtraList;
class TES;
class TESForm;
class TESObjectREFR;

class RefHandle {
public:
    unsigned int uiHandle;
    RefHandle() {}
    RefHandle(unsigned int h) : uiHandle(h) {}
    RefHandle(const RefHandle& h) : uiHandle(h.uiHandle) {}
};
extern const RefHandle BSUntypedPointerHandle_21_5_hNull;


class ExtraDataList {
public:
    char pad00[8];
    char kBase[0x18];
    BSReadWriteLock kLock;
};

class PortalLinkedRefData {
public:
    unsigned int handles[2];
};

struct PortalNode {
    PortalNode* pNext;
    void* pad08;
    BSPortal* pData;
};

class BSMultiBoundRoomView {
public:
    char pad00[0x150];
    PortalNode* pPortalHead;
};

class TESObjectCELL {
public:
    char pad00[0x44];
    unsigned char cCellState;
};

class TESForm {
public:
    void* vtbl;
    char pad08[8];
    unsigned int uiFormFlags;
    char pad14[6];
    unsigned char cFormType;
    char pad1b[5];
};

class BSPortalView {
public:
    char pad00[0x130];
    void* pLink0;
    void* pLink1;
};

class TESBoundObject {
public:
    virtual void vf000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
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
    virtual void vf050();
    virtual void vf051();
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
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void vf078();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void vf082();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void vf094();
    virtual void vf095();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D(void* ap3D);
};
struct BaseVT {
    char pad[0x318];
    void (*pUnk318)(TESBoundObject*, void*);
};

extern void TES_DecrementPlaceableWaterCount(TES* self) throw();
extern RefHandle& BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(RefHandle& out, TESObjectREFR* apPtr) throw();
extern void AnimationObjects_ReleaseAnimationObjectForRef(AnimationObjects* self, RefHandle ahRef) throw();
extern bool TESObjectREFR_IsFurniture(TESObjectREFR const* self) throw();
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock* self) throw();
extern bool BaseExtraList_RemoveExtra_uchar(BaseExtraList* self, unsigned char acType) throw();
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock* self) throw();
extern bool TESForm_IsCreated(TESForm const* self) throw();
extern void BGSDecalGroup_RemoveAllDecals(BGSDecalGroup* self) throw();
extern void ExtraDataList_SetDecalGroup(ExtraDataList* self, BGSDecalGroup* apGroup) throw();
extern void TESObjectCELL_RemoveDecalRef(TESObjectCELL* self, RefHandle ahRef) throw();
extern void TESAudio_ExitAcousticSpaceBound(TESObjectREFR& arSpaceRef) throw();
extern void BGSAcousticSpaceListener_Evict(TESObjectREFR& arRef) throw();
extern void TESObjectCELL_RemoveFlightAvoidArea(TESObjectCELL* self, RefHandle ahRef) throw();
extern void TESObjectREFR_RemoveWaterRefFromWaterSystem(TESObjectREFR* self) throw();
extern void TESObjectCELL_RemoveAnimatedRef(TESObjectCELL* self, RefHandle ahRef, TESObjectREFR& arRef, bool abCheckQueue) throw();
extern void TESObjectCELL_RemoveEmittanceRef(TESObjectCELL* self, RefHandle ahRef) throw();
extern void TESObjectCELL_RemoveWaterRef(TESObjectCELL* self, RefHandle ahRef) throw();
extern BSPortalGraph* TESObjectCELL_GetPortalGraph(TESObjectCELL const* self) throw();
extern BSMultiBoundRoom* ExtraDataList_GetRoom(ExtraDataList* self) throw();
extern void BSPortalGraph_RemoveRoom(BSPortalGraph* self, BSMultiBoundRoom* apRoom) throw();
extern BSOcclusionShape* ExtraDataList_GetOcclusionShape(ExtraDataList* self) throw();
extern TESObjectREFR* ExtraDataList_GetMultiBoundRef(ExtraDataList const* self) throw();
extern void BSMultiBoundRoom_RemoveOccluder(BSMultiBoundRoom* self, BSOcclusionShape* apOccluder) throw();
extern void BSPortalGraph_RemoveOccluder(BSPortalGraph* self, BSOcclusionShape* apOccluder) throw();
extern BSPortal* ExtraDataList_GetPortal(ExtraDataList* self) throw();
extern PortalLinkedRefData* ExtraDataList_GetPortalLinkedRefData(ExtraDataList* self) throw();
extern BSMultiBoundRoomView* TESObjectREFR_GetMultiBoundRoom(RefHandle ahRef) throw();
extern BSPortal* NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_RemovePos(void* self, void*& kPos) throw();
extern void BSPortalGraph_RemovePortal(BSPortalGraph* self, BSPortal* apPortal) throw();

extern TES* tes_2;
extern AnimationObjects* BSTSingletonSDMBase_pinstanceS_AnimationObjects;
extern TESForm* FlightAvoidAreaObjDO_pForm;
extern TESForm* pRoomMarker;
extern TESForm* pPlaneMarker;
extern TESForm* pPortalMarker;

struct WriteLockGuard {
    BSReadWriteLock* pLock;
    WriteLockGuard(BSReadWriteLock* p) : pLock(p) { BSReadWriteLock_LockForWrite(pLock); }
    ~WriteLockGuard() { if (pLock) BSReadWriteLock_UnlockWrite(pLock); }
};

class TESObjectREFR : public TESForm {
public:
    char pad20[8];
    unsigned int uiHandleCount;
    char pad2c[0x8c];
    TESObjectCELL* pParentCell;
    char padB8[0x20];
    TESForm* pObjectReference;
    char padE8[0x18];
    ExtraDataList* spExtraList;

    void* Get3D() { return (*(void* (***)(TESObjectREFR*))this)[0x460 / 8](this); }
    bool IsWaterRef() { return (*(bool (***)(TESObjectREFR*))this)[0x188 / 8](this); }
    BGSDecalGroup* GetDecalGroup() { return (*(BGSDecalGroup* (***)(TESObjectREFR*))this)[0x618 / 8](this); }
    __forceinline RefHandle GetHandle()
    {
        if (!(uiHandleCount & 0x3ff))
            return BSUntypedPointerHandle_21_5_hNull;
        RefHandle h;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(h, this);
        return h;
    }
    void Release3DRelatedData();
};

class TESFormB : public TESForm {
public:
    char pad20[0x110];
    TESForm* pLinked;
    TESForm* GetLinked() const { return pLinked; }
};

class TESObjectREFR;
static inline TESForm* ResolveDecalForm(TESObjectREFR* r);

static inline BSPortal*& GetNext(PortalNode*& pos)
{
    BSPortal*& r = pos->pData;
    pos = pos->pNext;
    return r;
}

static inline PortalNode* FindPortalNode(PortalNode* pHead, BSPortal* pPortal)
{
    PortalNode* pos = pHead;
    while (pos) {
        PortalNode* cur = pos;
        if (pPortal == GetNext(pos))
            return cur;
    }
    return 0;
}

static inline TESForm* ResolveDecalForm(TESObjectREFR* r)
{
    TESForm* a = (r->pObjectReference && r->pObjectReference->cFormType == 9) ? r->pObjectReference : 0;
    if (a)
        return a;
    TESFormB* b = (r->pObjectReference && r->pObjectReference->cFormType == 0x33) ? (TESFormB*)r->pObjectReference : 0;
    return b ? b->GetLinked() : 0;
}

// src: PC_PDB_2019 0x140404710
void TESObjectREFR::Release3DRelatedData()
{
    if (!Get3D())
        return;
    bool bWater = IsWaterRef();
    if (bWater)
        TES_DecrementPlaceableWaterCount(tes_2);
    RefHandle hRef = GetHandle();
    if (BSTSingletonSDMBase_pinstanceS_AnimationObjects)
        AnimationObjects_ReleaseAnimationObjectForRef(BSTSingletonSDMBase_pinstanceS_AnimationObjects, hRef);
    if (TESObjectREFR_IsFurniture(this)) {
        ExtraDataList* pExtra = spExtraList;
        WriteLockGuard kGuard(&pExtra->kLock);
        BaseExtraList_RemoveExtra_uchar((BaseExtraList*)pExtra->kBase, 0xd4);
    }
    if (ResolveDecalForm(this) && !TESForm_IsCreated(this)) {
        BGSDecalGroup* pGroup = GetDecalGroup();
        if (pGroup) {
            BGSDecalGroup_RemoveAllDecals(pGroup);
            ExtraDataList_SetDecalGroup(spExtraList, 0);
        }
        if (pParentCell && pParentCell->cCellState != 1)
            TESObjectCELL_RemoveDecalRef(pParentCell, hRef);
    }
    if (pObjectReference && pObjectReference->cFormType == 0x13 && pParentCell) {
        TESAudio_ExitAcousticSpaceBound(*this);
        BGSAcousticSpaceListener_Evict(*this);
    }
    if (!pParentCell)
        return;
    if (FlightAvoidAreaObjDO_pForm == pObjectReference)
        TESObjectCELL_RemoveFlightAvoidArea(pParentCell, hRef);
    if (bWater)
        TESObjectREFR_RemoveWaterRefFromWaterSystem(this);
    if (pParentCell->cCellState != 1) {
        TESObjectCELL_RemoveAnimatedRef(pParentCell, hRef, *this, true);
        TESObjectCELL_RemoveEmittanceRef(pParentCell, hRef);
        if (bWater)
            TESObjectCELL_RemoveWaterRef(pParentCell, hRef);
    }
    if (pObjectReference)
        {
        TESBoundObject* pBase = (TESBoundObject*)pObjectReference;
        BaseVT* pVt = *(BaseVT**)pBase;
        pVt->pUnk318(pBase, Get3D());
    }
    BSPortalGraph* pGraph = TESObjectCELL_GetPortalGraph(pParentCell);
    if (!pGraph || !pObjectReference)
        return;
    if (pObjectReference == pRoomMarker) {
        if (!(unsigned char)((uiFormFlags >> 14) & 1)) {
            BSMultiBoundRoom* pRoom = ExtraDataList_GetRoom(spExtraList);
            if (pRoom)
                BSPortalGraph_RemoveRoom(pGraph, pRoom);
        }
    } else if (pObjectReference == pPlaneMarker) {
        BSOcclusionShape* pShape = ExtraDataList_GetOcclusionShape(spExtraList);
        if (pShape) {
            if (ExtraDataList_GetMultiBoundRef(spExtraList)) {
                TESObjectREFR* pBound = ExtraDataList_GetMultiBoundRef(spExtraList);
                BSMultiBoundRoom* pRoom = ExtraDataList_GetRoom(pBound->spExtraList);
                if (pRoom)
                    BSMultiBoundRoom_RemoveOccluder(pRoom, pShape);
                else
                    BSPortalGraph_RemoveOccluder(pGraph, pShape);
            } else {
                BSPortalGraph_RemoveOccluder(pGraph, pShape);
            }
        }
    } else if (pObjectReference == pPortalMarker) {
        BSPortal* pPortal = ExtraDataList_GetPortal(spExtraList);
        if (pPortal) {
            for (int i = 0; i < 2; i++) {
                PortalLinkedRefData* pData = ExtraDataList_GetPortalLinkedRefData(spExtraList);
                if (pData && pData->handles[i]) {
                    if (TESObjectREFR_GetMultiBoundRoom(RefHandle(pData->handles[i]))) {
                        BSMultiBoundRoomView* pRoom = TESObjectREFR_GetMultiBoundRoom(RefHandle(pData->handles[i]));
                        void* pPos = FindPortalNode(pRoom->pPortalHead, pPortal);
                        if (pPos)
                            NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_RemovePos(&pRoom->pPortalHead, pPos);
                        if (i == 0)
                            ((BSPortalView*)pPortal)->pLink0 = 0;
                        else
                            ((BSPortalView*)pPortal)->pLink1 = 0;
                    }
                } else {
                    BSPortalGraph_RemovePortal(pGraph, pPortal);
                }
            }
        }
    }
}
}   // namespace ns_TESObjectREFR_Release3DRelatedData

// @f4 0x140405a70  shared/tesforms/world/TESObjectREFR.cpp:8859
namespace ns_TESObjectREFR_Set3DVerySimple {

struct NiAVObject
{
    virtual void Slot00();
    virtual void Destroy();
    uint32_t m_uiRefCount;
};

struct LOADED_REF_DATA
{
    uint64_t HandleList;
    NiAVObject* m_spData3D;
};

struct TESObjectCELL
{
    uint64_t unk000;
    uint64_t SourceFiles;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t strFullName;
    uint64_t GrassCreateLock;
    uint64_t GrassTaskLock;
    uint32_t unk040;
    uint8_t cCellState;
};

struct TESObjectREFR
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual bool IsLocked();
    uint64_t SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    TESObjectCELL* pParentCell;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t data_pObjectReference;
    uint64_t unk0E8;
    LOADED_REF_DATA* pLoadedData;
    void Set3DVerySimple(NiAVObject* replacement);
};

void BSPreCulledObjects_UpdateIDto3DMap(uint32_t id, NiAVObject* object);
void TESObjectREFR_UnregisterFromPrecomputedVisibility(TESObjectREFR* owner);
void TESObjectREFR_CreateLoadedData(TESObjectREFR* owner);
void TESObjectREFR_RegisterWithPrecomputedVisibility(TESObjectREFR* owner);
bool TESObjectREFR_TracksLoadEvents(TESObjectREFR* owner);
void TESObjectREFR_Events_SendObjectLoaded(uint32_t id, bool flag);
void NiObjectGarbage_Add(NiAVObject** object);
void TESObjectREFR_FreeLoadedData(TESObjectREFR* owner);

void TESObjectREFR::Set3DVerySimple(NiAVObject* replacement)
{
    if (!(bool)((iFormFlags >> 14) & 1) && !IsLocked())
        BSPreCulledObjects_UpdateIDto3DMap(iFormID, replacement);
    if (pLoadedData && pLoadedData->m_spData3D)
        TESObjectREFR_UnregisterFromPrecomputedVisibility(this);
    if (replacement)
    {
        TESObjectREFR_CreateLoadedData(this);
        LOADED_REF_DATA* slot = pLoadedData;
        NiAVObject* old = slot->m_spData3D;
        if (old != replacement)
        {
            _InterlockedIncrement((long*)&replacement->m_uiRefCount);
            slot->m_spData3D = replacement;
            if (old)
            {
                uint32_t remaining = _InterlockedDecrement((long*)&old->m_uiRefCount);
                if (remaining == 0)
                    old->Destroy();
            }
        }
        TESObjectREFR_RegisterWithPrecomputedVisibility(this);
        if (TESObjectREFR_TracksLoadEvents(this) && pParentCell && pParentCell->cCellState == 8)
            TESObjectREFR_Events_SendObjectLoaded(iFormID, true);
    }
    else if (pLoadedData)
    {
        NiAVObject* current = pLoadedData->m_spData3D;
        if (current)
            _InterlockedIncrement((long*)&current->m_uiRefCount);
        NiObjectGarbage_Add(&current);
        NiAVObject* held = current;
        if (held)
        {
            uint32_t remaining = _InterlockedDecrement((long*)&held->m_uiRefCount);
            if (remaining == 0)
                held->Destroy();
        }
        TESObjectREFR_FreeLoadedData(this);
    }
}
}   // namespace ns_TESObjectREFR_Set3DVerySimple

// @f4 0x140405b90  shared/tesforms/world/TESObjectREFR.cpp:8956
namespace ns_TESObjectREFR_TracksLoadEvents {
// TESObjectREFR_TracksLoadEvents: unless the object or its base form has flag bit 22 set, requires flag 0x88 on
// the shared data (checked under the data's read lock). Then reports whether the data lacks
// state 4.


void BSReadWriteLock_LockForRead(ReadWriteLock* a_lock) throw();
void BSReadWriteLock_UnlockRead(ReadWriteLock* a_lock) throw();

struct ScopedReadLock
{
    explicit ScopedReadLock(ReadWriteLock* a_lock) throw() : lock(a_lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ScopedReadLock() throw()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    ReadWriteLock* lock;
};

struct BaseExtraList
{
    unsigned char pad00[0x18];
};

bool BaseExtraList_HasExtra(BaseExtraList* a_flags, unsigned char a_flag) throw();

struct ExtraDataList
{
    void* unk00;
    BaseExtraList ExtraData;
    ReadWriteLock lock;
};

bool ExtraDataList_GetExtraFlag(ExtraDataList* a_data, unsigned int a_state) throw();

struct TESBoundObject
{
    unsigned char pad00[0x10];
    unsigned int formFlags;
};

struct TESObjectREFR
{
    bool TESObjectREFR_TracksLoadEvents();

    unsigned char pad000[0x10];
    unsigned int formFlags;
    unsigned char pad014[0xcc];
    TESBoundObject* data_pObjectReference;
    unsigned char pad0e8[0x18];
    ExtraDataList* spExtraList;
};

inline bool HasFlag88(ExtraDataList* a_data) throw()
{
    ScopedReadLock locker(&a_data->lock);
    return BaseExtraList_HasExtra(&a_data->ExtraData, 0x88);
}

bool TESObjectREFR::TESObjectREFR_TracksLoadEvents()
{
    if (((static_cast<unsigned char>(formFlags >> 22) & 1) ||
         (static_cast<unsigned char>(data_pObjectReference->formFlags >> 22) & 1) || HasFlag88(spExtraList)) &&
        !ExtraDataList_GetExtraFlag(spExtraList, EXTRA_FLAG_BLOCK_LOAD_EVENTS)) {
        return true;
    }
    return false;
}
}   // namespace ns_TESObjectREFR_TracksLoadEvents

// @f4 0x140405c30  shared/tesforms/world/TESObjectREFR.cpp:8969
namespace ns_TESObjectREFR_ShouldBackgroundClone {
// Whether the reference's 3D should be cloned in the background: asks TES_IsCellLoaded of the object at tes_2 about the parent cell.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class TESObjectCELL;

extern void* tes_2;
bool TES_IsCellLoaded(void* owner, TESObjectCELL* cell, bool value);

// src: RTTI (TESObjectREFR), parentCell after CommonLibF4 TESObjectREFRs.h
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    bool ShouldBackgroundClone() const;   // src: CommonLibF4 TESObjectREFRs.h (TESObjectREFR slot 89; vtable from the f4decomp symbol map)

    unsigned char unknown008[0xB0];
    TESObjectCELL* parentCell;   // 0B8
};

bool TESObjectREFR::ShouldBackgroundClone() const
{
    return TES_IsCellLoaded(tes_2, parentCell, false);
}
}   // namespace ns_TESObjectREFR_ShouldBackgroundClone

// @f4 0x140405c50  shared/tesforms/world/TESObjectREFR.cpp:8978
class TESObjectREFR;

bool TESObjectREFR_IsReadyForAttach(const TESObjectREFR*)
{
    return true;
}

// @f4 0x140405e50  shared/tesforms/world/TESObjectREFR.cpp:7585
namespace ns_TESObjectREFR_Get3D {
// The object's 3D: this thread's override 3D when this is the thread's override reference, else the root node of
// its loaded data, or none when it is not loaded.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


struct LOADED_REF_DATA
{
    unsigned char unknown00[0x8];
    NiNode* rootNode;
};

class TESObjectREFR;

extern __declspec(thread) TESObjectREFR* TESObjectREFR_pBackgroundLoadingRef;   // the reference whose 3D this thread overrides
extern __declspec(thread) NiAVObject* TESObjectREFR_pBackgroundLoading3D;      // the 3D that stands in for it

// src: RTTI (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    NiAVObject* Get3D() const;

    unsigned char unknown008[0xE8];
    LOADED_REF_DATA* loadedData;
};

NiAVObject* TESObjectREFR::Get3D() const
{
    if (this == TESObjectREFR_pBackgroundLoadingRef)
        return TESObjectREFR_pBackgroundLoading3D;
    if (loadedData)
        return loadedData->rootNode;
    return 0;
}
}   // namespace ns_TESObjectREFR_Get3D

// @f4 0x140405ea0  shared/tesforms/world/TESObjectREFR.cpp:13011
namespace ns_TESObjectREFR_GetFullyLoaded3D {
// The part's value at +0x8.  src: reasoned name
class NiAVObject;
struct LOADED_REF_DATA {
    char unknown000[0x8];
    NiAVObject* value;
};

// An object with an optional part at +0xf0.  src: reasoned name
struct TESObjectREFR {
    char unknown000[0xf0];
    LOADED_REF_DATA* part;

    NiAVObject* TESObjectREFR_GetFullyLoaded3D() const;
};

// The part's value, or null when there is no part.
NiAVObject* TESObjectREFR::TESObjectREFR_GetFullyLoaded3D() const
{
    return part ? part->value : 0;
}
}   // namespace ns_TESObjectREFR_GetFullyLoaded3D

// @f4 0x140405ec0  shared/tesforms/world/TESObjectREFR.cpp:7607
namespace ns_TESObjectREFR_Get3D_BSScrapArray {
// The interface held at 0x48 (virtual 0x30).
class TESObjectREFR_Get3D_BSScrapArray_Interface
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();    virtual void Run();
};

// Reasoned: forwards to the interface member at 0x48.
struct TESObjectREFR
{
    void TESObjectREFR_Get3D_BSScrapArray();

    uint8_t           unk00[0x48];
    TESObjectREFR_Get3D_BSScrapArray_Interface part; // 0x48
};

void TESObjectREFR::TESObjectREFR_Get3D_BSScrapArray()
{
    part.Run();
}
}   // namespace ns_TESObjectREFR_Get3D_BSScrapArray

// @f4 0x140407d60  shared/tesforms/world/TESObjectREFR.cpp:7612
namespace ns_TESObjectREFR_GetRandomAnim {
// TESObjectREFR_GetRandomAnim: calls virtual function 28 of the object held at +0xE0.
// src: reasoned (name unknown)
class TESBoundObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();  // E0
};

struct TESObjectREFR {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t mLock;  // 60
    uint64_t pSinksA_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pPendingRegistersA_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t pPendingUnregistersA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    TESBoundObject* inner;  // E0

    void TESObjectREFR_GetRandomAnim();
};

void TESObjectREFR::TESObjectREFR_GetRandomAnim()
{
    inner->Unk1C();
}
}   // namespace ns_TESObjectREFR_GetRandomAnim

// @f4 0x1404081d0  shared/tesforms/world/TESObjectREFR.cpp:7756
namespace ns_TESObjectREFR_UpdateReference3DStencilRef {
// Finds the object currently tied to a reference (the thread's current one when it is the same
// reference), asks it for its target and, when that target is flagged, runs an update on it.

extern __declspec(thread) void* TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) void* TESObjectREFR_pBackgroundLoading3D;

class Handle;

class NiAVObject {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual Handle* GetTarget();  // +0x20
};

struct LOADED_REF_DATA {
    uint64_t HandleList;
    NiAVObject* m_spData3D;  // +0x08
};

struct TESObjectREFR {
    uint8_t unk00[0xf0];
    LOADED_REF_DATA* pLoadedData;  // +0xf0
    void UpdateReference3DStencilRef();
};

struct Info {
    uint8_t unk00[0x18];
    uint32_t flags;  // +0x18
};

Info* BSXFlags_Find(NiAVObject* owner);
void BSVisit_TraverseScenegraphNodes_lambda_6afb665b(Handle* target, uint8_t** result);

void TESObjectREFR::UpdateReference3DStencilRef()
{
    NiAVObject* owner;
    if (this == TESObjectREFR_pBackgroundLoadingRef) {
        owner = (NiAVObject*)TESObjectREFR_pBackgroundLoading3D;
    } else {
        owner = 0;
        if (pLoadedData)
            owner = pLoadedData->m_spData3D;
    }
    if (owner) {
        Handle* target = owner->GetTarget();
        if (target) {
            Info* info = BSXFlags_Find(owner);
            uint32_t bit = info ? (info->flags & 2) : 0;
            if (bit) {
                uint8_t bdynamic = 0;
                uint8_t* flagPtr = &bdynamic;
                BSVisit_TraverseScenegraphNodes_lambda_6afb665b(target, &flagPtr);
            }
        }
    }
}
}   // namespace ns_TESObjectREFR_UpdateReference3DStencilRef

// @f4 0x140408270  shared/tesforms/world/TESObjectREFR.cpp:9016
namespace ns_TESObjectREFR_ReplaceModel {
extern "C" void TESNPC_ReplaceRefModel(void* a, void* b);

class TESBoundObject;
struct TESObjectREFR {
    void** vtable;
    uint8_t unk08[0xd8];
    void* data_pObjectReference;
};

struct Cls_e0 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" bool TESObjectREFR_ReplaceModel(TESObjectREFR* self)
{
    void** vtbl = self->vtable;
    void* rdi = self->data_pObjectReference;
    void* rax = reinterpret_cast<void*(*)(void*)>(vtbl[0x510 / 8])(self);
    Cls_e0* rcx = static_cast<Cls_e0*>(self->data_pObjectReference);
    if (rcx->unk1a == 0x2d) {
        if (*reinterpret_cast<void**>(rax) != nullptr) {
            TESNPC_ReplaceRefModel(rdi, self);
            void** vtbl2 = self->vtable;
            reinterpret_cast<void(*)(void*)>(vtbl2[0x500 / 8])(self);
        }
        return true;
    }
    void** vtbl3 = *reinterpret_cast<void***>(rcx);
    return reinterpret_cast<bool(*)(void*)>(vtbl3[0x290 / 8])(rcx);
}
}   // namespace ns_TESObjectREFR_ReplaceModel

// @f4 0x1404082e0  shared/tesforms/world/TESObjectREFR.cpp:16291
namespace ns_TESObjectREFR_GetHasMandatoryAnimUpdate {
class TESObjectREFR {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual uint64_t Invoke() = 0;
};

uint8_t TESObjectREFR_GetHasMandatoryAnimUpdate(uint64_t self)
{
    uint8_t result;
    const uint64_t callResult121 = reinterpret_cast<TESObjectREFR*>(self)->Invoke();
    if (!(static_cast<uint8_t>(callResult121) == 0)) {
        result = 1;
    } else {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(self + 0xe0);
        const uint8_t value371 = *reinterpret_cast<const uint8_t*>(value301 + 0x1a);
        if (!(value371 != 0x20)) {
            const uint8_t value431 = *reinterpret_cast<const uint8_t*>(value301 + 0x130);
            result = ((static_cast<uint8_t>(static_cast<uint32_t>(value431)) >> 1) & 1);
        } else {
            result = 0;
        }
    }
    return result;
}
}   // namespace ns_TESObjectREFR_GetHasMandatoryAnimUpdate

// @f4 0x140408330  shared/tesforms/world/TESObjectREFR.cpp:9044
namespace ns_TESObjectREFR_GetModelLength {
class TESObjectREFR;
struct Result0;

class TESObjectREFR
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual Result0* V144();
public:
    void GetModelLength();
};

struct Member8_Result0
{
	char data[0x8];
};

struct Result0
{
	char pad00[0x8];
	Member8_Result0 k8;
};

void BSFixedString_QLength(void*);

void TESObjectREFR::GetModelLength()
{
	Result0* r0 = V144();
	Result0* v0 = r0;
	if (v0)
	{
	BSFixedString_QLength(&v0->k8);
	return;
	}
}
}   // namespace ns_TESObjectREFR_GetModelLength

// @f4 0x140408360  shared/tesforms/world/TESObjectREFR.cpp:9055
namespace ns_TESObjectREFR_GetModel {
struct TESModel {
    virtual void b0();
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void* target();
};

struct TESObjectREFR {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual void d53();
    virtual void d54();
    virtual void d55();
    virtual void d56();
    virtual void d57();
    virtual void d58();
    virtual void d59();
    virtual void d60();
    virtual void d61();
    virtual void d62();
    virtual void d63();
    virtual void d64();
    virtual void d65();
    virtual void d66();
    virtual void d67();
    virtual void d68();
    virtual void d69();
    virtual void d70();
    virtual void d71();
    virtual void d72();
    virtual void d73();
    virtual void d74();
    virtual void d75();
    virtual void d76();
    virtual void d77();
    virtual void d78();
    virtual void d79();
    virtual void d80();
    virtual void d81();
    virtual void d82();
    virtual void d83();
    virtual void d84();
    virtual void d85();
    virtual void d86();
    virtual void d87();
    virtual void d88();
    virtual void d89();
    virtual void d90();
    virtual void d91();
    virtual void d92();
    virtual void d93();
    virtual void d94();
    virtual void d95();
    virtual void d96();
    virtual void d97();
    virtual void d98();
    virtual void d99();
    virtual void d100();
    virtual void d101();
    virtual void d102();
    virtual void d103();
    virtual void d104();
    virtual void d105();
    virtual void d106();
    virtual void d107();
    virtual void d108();
    virtual void d109();
    virtual void d110();
    virtual void d111();
    virtual void d112();
    virtual void d113();
    virtual void d114();
    virtual void d115();
    virtual void d116();
    virtual void d117();
    virtual void d118();
    virtual void d119();
    virtual void d120();
    virtual void d121();
    virtual void d122();
    virtual void d123();
    virtual void d124();
    virtual void d125();
    virtual void d126();
    virtual void d127();
    virtual void d128();
    virtual void d129();
    virtual void d130();
    virtual void d131();
    virtual void d132();
    virtual void d133();
    virtual void d134();
    virtual void d135();
    virtual void d136();
    virtual void d137();
    virtual void d138();
    virtual void d139();
    virtual void d140();
    virtual void d141();
    virtual void d142();
    virtual void d143();
    virtual TESModel* getB();
    void* GetModel();
};

void* TESObjectREFR::GetModel() {
    void* r = 0;
    TESModel* p = getB();
    if (p) r = p->target();
    return r;
}
}   // namespace ns_TESObjectREFR_GetModel

// @f4 0x140408390  shared/tesforms/world/TESObjectREFR.cpp:9078
namespace ns_TESObjectREFR_GetModelBoundSize {
extern "C" float TESBoundObject_GetBoundSize(void* rcx);

extern "C" {
    extern float real_3f800000;
}

class TESBoundObject;
struct TESObjectREFR {
    uint8_t unk00[0xe0];
    TESBoundObject* data_pObjectReference;
};

extern "C" float TESObjectREFR_GetModelBoundSize(const TESObjectREFR* self)
{
    void* ptr = self->data_pObjectReference;
    if (ptr != nullptr)
    {
        return TESBoundObject_GetBoundSize(ptr);
    }
    return real_3f800000;
}
}   // namespace ns_TESObjectREFR_GetModelBoundSize

// @f4 0x1404083b0  shared/tesforms/world/TESObjectREFR.cpp:9085
namespace ns_TESObjectREFR_GetModelBoundXYSize {
extern "C" float TESBoundObject_GetBoundXYSize(void* rcx);

extern "C" {
    extern float real_3f800000;
}

class TESBoundObject;
struct TESObjectREFR {
    uint8_t unk00[0xe0];
    TESBoundObject* data_pObjectReference;
};

extern "C" float TESObjectREFR_GetModelBoundXYSize(const TESObjectREFR* self)
{
    void* ptr = self->data_pObjectReference;
    if (ptr != nullptr)
    {
        return TESBoundObject_GetBoundXYSize(ptr);
    }
    return real_3f800000;
}
}   // namespace ns_TESObjectREFR_GetModelBoundXYSize

// @f4 0x1404083d0  shared/tesforms/world/TESObjectREFR.cpp:9092
namespace ns_TESObjectREFR_GetModelBoundHeight {
class TESBoundObject
{
public:
    NiPoint3 TESBoundObject_GetBoundMax() const;     // maximum corner
    NiPoint3 TESBoundObject_GetBoundMin() const;     // minimum corner
};

extern float real_3f800000;             // 1.0

class TESObjectREFR
{
public:
    float TESObjectREFR_GetModelBoundHeight() const;

    char pad000[0xE0];
    TESBoundObject* data_pObjectReference;             // 0xE0
};

// Height of the bound (max z - min z), 1.0 without one.
float TESObjectREFR::TESObjectREFR_GetModelBoundHeight() const
{
    TESBoundObject* box = data_pObjectReference;
    if (box)
        return box->TESBoundObject_GetBoundMax().z - box->TESBoundObject_GetBoundMin().z;
    return real_3f800000;
}
}   // namespace ns_TESObjectREFR_GetModelBoundHeight

// @f4 0x140408430  shared/tesforms/world/TESObjectREFR.cpp:9099
namespace ns_TESObjectREFR_GetTESModel {

class TESFileArray;

class TESForm : public BaseFormComponent {
public:
    enum FormType { kNPC = 0x2d };
    FormType GetFormType() const { return static_cast<FormType>(cFormType); }

private:
    const TESFileArray* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESBoundObject : public TESForm {};

namespace BSResource {
struct ID;
}

class TESModel : public BaseFormComponent {
public:
    bool HasModel() const { return model.QLength() != 0; }

private:
    BSFixedString model;
    BSResource::ID* textures;
    BSResource::ID* materials;
    uint32_t* addons;
    uint8_t textureCount, alternateTextureCount, addonCount, materialCount;
    uint8_t flags;
};

class BGSModelMaterialSwap : public TESModel {
    BGSMaterialSwap* materialSwap;
    float colorRemappingIndex;
};

enum SEX { kMale, kFemale };

class TESNPC : public TESBoundObject {
public:
    SEX GetSex();
};

class TESRace : public TESForm {
public:
    char raceComponents[0xa0];
    TESModel pSkeletonModel[2];
};

class ExtraDataList {
public:
    TESModel* GetModelSwap() const;
};

class TESBipedModelForm {
public:
    BGSModelMaterialSwap* GetWorldTESModel(SEX sex);
};

struct ArmorFormView;
void* GetArmorComponentFromForm(ArmorFormView* form);

class TESObjectREFR : public TESForm {
public:
    virtual TESModel* GetTESModel() const;
    TESForm* GetOwner() const;

private:
    TESRace* GetRace() const
    {
        struct RaceVTable {
            const void* precedingMethods[145];
            TESRace* (*getRace)(const TESObjectREFR*);
        };
        return (*reinterpret_cast<const RaceVTable* const*>(this))->getRace(this);
    }

    char referenceFields[0xc0];
    TESBoundObject* objectReference;
    char beforeExtraList[0x18];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 0x140408430
TESModel* TESObjectREFR::GetTESModel() const
{
    TESModel* model = spExtraList->GetModelSwap();
    if (model)
        return model;

    TESBoundObject* base = objectReference;
    SEX sex = kMale;
    if (base) {
        if (base->GetFormType() != TESForm::kNPC) {
            model = dynamic_cast<TESModel*>(base);
        } else if (TESRace* race = GetRace()) {
            model = &race->pSkeletonModel[static_cast<TESNPC*>(base)->GetSex()];
            if (!model->HasModel())
                model = &race->pSkeletonModel[kMale];
        } else {
            model = nullptr;
        }
        if (model)
            return model;
    }
    TESBipedModelForm* armorModel = static_cast<TESBipedModelForm*>(
        GetArmorComponentFromForm(reinterpret_cast<ArmorFormView*>(objectReference)));
    if (armorModel) {
        TESForm* owner = GetOwner();
        if (owner && owner->GetFormType() == TESForm::kNPC)
            sex = static_cast<TESNPC*>(owner)->GetSex();
        return armorModel->GetWorldTESModel(sex);
    }
    return model;
}
}   // namespace ns_TESObjectREFR_GetTESModel

// @f4 0x140408550  shared/tesforms/world/TESObjectREFR.cpp:9140
uint64_t TESObjectREFR_GetVisualsRace(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0xe0);
    if (!(value1 == 0)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
        if (!(value2 != 0x2d)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x1b8);
            return value3;
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}

// @f4 0x140408580  shared/tesforms/world/TESObjectREFR.cpp:7841
namespace ns_TESObjectREFR_FindReferenceFor3D {

class ProcessListsVT {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00a();
    virtual void Unk00b();
    virtual void Unk00c();
    virtual void Unk00d();
    virtual void Unk00e();
    virtual void Unk00f();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01a();
    virtual void Unk01b();
    virtual void Unk01c();
    virtual void Unk01d();
    virtual void Unk01e();
    virtual void Unk01f();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02a();
    virtual void Unk02b();
    virtual void Unk02c();
    virtual void Unk02d();
    virtual void Unk02e();
    virtual void Unk02f();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03a();
    virtual void Unk03b();
    virtual void Unk03c();
    virtual void Unk03d();
    virtual void Unk03e();
    virtual void Unk03f();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04a();
    virtual void Unk04b();
    virtual void Unk04c();
    virtual void Unk04d();
    virtual void Unk04e();
    virtual void Unk04f();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05a();
    virtual void Unk05b();
    virtual void Unk05c();
    virtual void Unk05d();
    virtual void Unk05e();
    virtual void Unk05f();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06a();
    virtual void Unk06b();
    virtual void Unk06c();
    virtual void Unk06d();
    virtual void Unk06e();
    virtual void Unk06f();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07a();
    virtual void Unk07b();
    virtual void Unk07c();
    virtual void Unk07d();
    virtual void Unk07e();
    virtual void Unk07f();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08a();
    virtual TESObjectREFR* GetPlayer(bool full);
};

extern ProcessListsVT* pPlayer_2;

struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct OwnerData {
    uint8_t unk000[0xe0];
    TESForm* baseForm;
};

struct OwnerInfo {
    uint8_t unk000[0x110];
    OwnerData* owner;
};

class SceneNode {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual OwnerInfo* GetOwnerInfo();

    bool HasOwner() const { return (flags >> 14) & 1; }

    uint8_t unk008[0x20];
    SceneNode* parent;
    uint8_t unk030[0xd8];
    uint64_t flags;
};

// Finds the owner of the node's branch (the outermost one of type 0x2c).
OwnerData* TESObjectREFR_FindReferenceFor3D(SceneNode* apAVObjectIn) {
    OwnerData* result = 0;
    TESObjectREFR* player = 0;
    if (pPlayer_2) {
        player = pPlayer_2->GetPlayer(true);
    }
    for (; apAVObjectIn && !result; apAVObjectIn = apAVObjectIn->parent) {
        if (reinterpret_cast<TESObjectREFR*>(apAVObjectIn) == player) {
            return reinterpret_cast<OwnerData*>(pPlayer_2);
        }
        if (apAVObjectIn->HasOwner()) {
            OwnerInfo* info = apAVObjectIn->GetOwnerInfo();
            if (info) {
                result = info->owner;
                if (result) {
                    if (result->baseForm && result->baseForm->formType == 0x2c) {
                        OwnerData* outer = TESObjectREFR_FindReferenceFor3D(apAVObjectIn->parent);
                        if (outer) {
                            result = outer;
                        }
                    }
                    return result;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_TESObjectREFR_FindReferenceFor3D

// @f4 0x140408660  shared/tesforms/world/TESObjectREFR.cpp:23679
namespace ns_TESObjectREFR_ShouldAttachLightsFor3D {
extern "C" void* TESObjectREFR_FindReferenceFor3D();
extern "C" bool TES_IsCellLoaded(void* a, void* b, bool c);
extern "C" void* tes_2;

struct Cls {
    uint8_t unk00[0x20];
    uint8_t unk20[8];
    volatile long refCount;
    uint8_t unk2c[0x8c];
    void* unk_b8;
    uint8_t unk_c0[0x30];
    void* unk_f0;
};

extern "C" bool TESObjectREFR_ShouldAttachLightsFor3D()
{
    bool result = false;
    void* ptr = TESObjectREFR_FindReferenceFor3D();
    if (ptr != nullptr) {
        Cls* obj = static_cast<Cls*>(ptr);
        _InterlockedIncrement(&obj->refCount);
        void** vtbl = *reinterpret_cast<void***>(obj);
        void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(obj);
        if (r != nullptr) {
            void* rdx = obj->unk_b8;
            if (rdx != nullptr) {
                if (TES_IsCellLoaded(tes_2, rdx, true)) {
                    result = true;
                } else {
                    void* rax = obj->unk_f0;
                    if (rax != nullptr) {
                        *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(rax) + 0x20) |= 0x4000;
                    }
                }
            } else {
                void* rax = obj->unk_f0;
                if (rax != nullptr) {
                    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(rax) + 0x20) |= 0x4000;
                }
            }
        }
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            reinterpret_cast<TESObjectREFR*>(rc)->GetFormComponentType();
        }
    }
    return result;
}
}   // namespace ns_TESObjectREFR_ShouldAttachLightsFor3D

// @f4 0x140408700  shared/tesforms/world/TESObjectREFR.cpp:7909
namespace ns_TESObjectREFR_SetOrientation {

// Reference with its rotation angles at +0xC0; actors (form type 0x41) use the ZXY order.
struct TESObjectREFR
{
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[0xc0 - 0x1b];
    NiPoint3 angle;

    TESObjectREFR* AsActor() { return formType == 0x41 ? this : 0; }
    void SetOrientation(const NiMatrix3& rotation);
};

void TESObjectREFR::SetOrientation(const NiMatrix3& arRot)
{
    if (AsActor())
        arRot.ToEulerAnglesZXY(angle.z, angle.x, angle.y);
    else
        arRot.ToEulerAnglesXYZ(angle.x, angle.y, angle.z);
}
}   // namespace ns_TESObjectREFR_SetOrientation

// @f4 0x140408760  shared/tesforms/world/TESObjectREFR.cpp:7919
namespace ns_TESObjectREFR_SetOrientationSlow {


// The reference fields used here: the form type byte and the rotation angles.
struct RotatedReference {
    char formHeader[0x1a];
    uint8_t formType;
    char refrData[0xc0 - 0x1b];
    NiPoint3 angle;
};

// Matrix to Euler angles, in the actor's rotation order and in the general one.
void NiMatrix3_SlowToEulerAngleZXY(const NiMatrix3* rotation, NiPoint3* angle);
void NiMatrix3_SlowToEulerAngleXYZ(const NiMatrix3* rotation, NiPoint3* angle);

// src: reasoned name (actors, form type 0x41, convert the rotation in their own axis order)
void RotatedReference_SetAngleFromMatrix(RotatedReference* ref, const NiMatrix3* arRot)
{
    RotatedReference* actor = ref->formType == 0x41 ? ref : 0;
    if (actor) {
        NiMatrix3_SlowToEulerAngleZXY(arRot, &ref->angle);
    } else {
        NiMatrix3_SlowToEulerAngleXYZ(arRot, &ref->angle);
    }
}
}   // namespace ns_TESObjectREFR_SetOrientationSlow

// @f4 0x140408790  shared/tesforms/world/TESObjectREFR.cpp:7891
namespace ns_TESObjectREFR_GetOrientation {


struct OBJ_REFR
{
    NiPoint3 angle;
    NiPoint3 location;
    void* pObjectReference;
    uint64_t unk20;
    uint64_t unk28;
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual ~TESForm();

    uint32_t unk08;
    uint32_t unk0C;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t sInGameFormFlags;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;

    bool IsDead() const { return (formFlags >> 9) & 1; }
};


// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR : public TESForm
{
public:
    NiMatrix3& GetOrientation(NiMatrix3& arRot) const;

    const Actor* AsActor() const
    {
        return (formType == 0x41) ? reinterpret_cast<const Actor*>(this) : 0;
    }

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    OBJ_REFR data;
};

namespace ActorUtils
{
bool IsImmobile(const TESObjectREFR& arRef);
}

// src: PC_PDB_2019 0x140408790
NiMatrix3& TESObjectREFR::GetOrientation(NiMatrix3& arRot) const
{
    if (AsActor())
    {
        bool bUseFull = ActorUtils::IsImmobile(*this);
        if (!bUseFull)
        {
            const Actor* pActor = AsActor();
            if (pActor)
                bUseFull = IsDead();
        }
        if (bUseFull)
        {
            arRot.FromEulerAnglesZXY(data.angle.z, data.angle.x, data.angle.y);
        }
        else
        {
            arRot.FromEulerAnglesZXY(data.angle.z, 0.0f, 0.0f);
        }
    }
    else
    {
        arRot.FromEulerAnglesXYZ(data.angle.x, data.angle.y, data.angle.z);
    }
    return arRot;
}
}   // namespace ns_TESObjectREFR_GetOrientation

// @f4 0x140408850  shared/tesforms/world/TESObjectREFR.cpp:7928
uint64_t TESObjectREFR_GetOrientation();
float TESObjectREFR_GetScale(uint64_t);

float TESObjectREFR_GetTransform(uint64_t self, uint64_t arOutTransform)
{
    TESObjectREFR_GetOrientation();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0xd0);
    *reinterpret_cast<uint32_t*>(arOutTransform + 0x30) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(self + 0xd4);
    *reinterpret_cast<uint32_t*>(arOutTransform + 0x34) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(self + 0xd8);
    *reinterpret_cast<uint32_t*>(arOutTransform + 0x38) = value6;
    const float callResult2 = TESObjectREFR_GetScale(self);
    *reinterpret_cast<float*>(arOutTransform + 0x3c) = callResult2;
    return callResult2;
}

// @f4 0x1404088a0  shared/tesforms/world/TESObjectREFR.cpp:20413
namespace ns_TESObjectREFR_GetPhysicsTransform {
extern "C" void TESObjectREFR_GetOrientation(void* self);
extern "C" float TESObjectREFR_GetScale(void* self);

struct NiTransform {
    uint8_t unk00[0x30];
    uint32_t m_Translate_x;
    uint32_t m_Translate_y;
    uint32_t m_Translate_z;
    float m_fScale;
};

struct TESObjectREFR {
    uint8_t unk00[0xd0];
    uint32_t data_Location_x;
    uint32_t data_Location_y;
    uint32_t data_Location_z;
};

extern "C" void TESObjectREFR_GetPhysicsTransform(TESObjectREFR* self, NiTransform* arOutTransform)
{
    TESObjectREFR_GetOrientation(self);
    arOutTransform->m_Translate_x = self->data_Location_x;
    arOutTransform->m_Translate_y = self->data_Location_y;
    arOutTransform->m_Translate_z = self->data_Location_z;
    arOutTransform->m_fScale = TESObjectREFR_GetScale(self);
}
}   // namespace ns_TESObjectREFR_GetPhysicsTransform

// @f4 0x1404088f0  shared/tesforms/world/TESObjectREFR.cpp:7972
namespace ns_TESObjectREFR_GetBoundMin {

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}

    NiPoint3 operator-(const NiPoint3& kPt) const
    {
        NiPoint3 kDiff(*this);
        kDiff.x -= kPt.x;
        kDiff.y -= kPt.y;
        kDiff.z -= kPt.z;
        return kDiff;
    }

    float x;
    float y;
    float z;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    NiExtraData* NiObjectNET_GetExtraData(const BSFixedString& kKey) const;

    long m_uiRefCount;
};

class NiAVObject : public NiRefObject
{
};

class BSBound
{
public:
    char pad00[0x18];
    NiPoint3 kCenter;
    NiPoint3 kExtents;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~NiPointer()
    {
        if (m_pObject) {
            long lCount = _InterlockedDecrement(&m_pObject->m_uiRefCount);
            if (lCount == 0)
                m_pObject->DeleteThis();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESBoundObject
{
public:
    NiPoint3 TESBoundObject_GetBoundMin() const;
};

class TESObjectREFR;

struct LOADED_REF_DATA
{
    char pad00[0x8];
    NiAVObject* data3D;
};

extern __declspec(thread) NiAVObject* TESObjectREFR_pBackgroundLoading3D;
extern __declspec(thread) TESObjectREFR* TESObjectREFR_pBackgroundLoadingRef;

extern BSFixedString BSBound_TagS;

class TESObjectREFR
{
public:
    virtual NiPoint3 TESObjectREFR_GetBoundMin() const throw();

    NiAVObject* Get3D() const
    {
        NiAVObject* p3D = 0;
        if (this == TESObjectREFR_pBackgroundLoadingRef)
            p3D = TESObjectREFR_pBackgroundLoading3D;
        else if (loadedData)
            p3D = loadedData->data3D;
        return p3D;
    }

    char pad008[0xd8];
    TESBoundObject* pObjectReference;
    char pad0E8[0x8];
    LOADED_REF_DATA* loadedData;
};

NiPoint3 TESObjectREFR::TESObjectREFR_GetBoundMin() const throw()
{
    NiPointer<NiAVObject> sp3D(Get3D());
    if (sp3D) {
        BSBound* pBound = (BSBound*)sp3D->NiObjectNET_GetExtraData(BSBound_TagS);
        if (pBound) {
            NiPoint3 kMin = pBound->kCenter - pBound->kExtents;
            return kMin;
        }
    }
    return pObjectReference->TESBoundObject_GetBoundMin();
}
}   // namespace ns_TESObjectREFR_GetBoundMin

// @f4 0x1404089d0  shared/tesforms/world/TESObjectREFR.cpp:7995
namespace ns_TESObjectREFR_GetBoundMax {
// addr: 0x1404089d0
// src: PC_PDB_2019 0x1404089d0
// src: reasoned from the reference layout and bound extra data
// TESObjectREFR::GetBoundMax: the maximum corner of the reference's bounds, from the loaded 3D's bound extra data
// (center + extents) when there is one, else from the base object.


// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    NiPoint3 operator+(const NiPoint3& kPt) const
    {
        NiPoint3 kSum(*this);
        kSum.x += kPt.x;
        kSum.y += kPt.y;
        kSum.z += kPt.z;
        return kSum;
    }
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 (NiRefObject + LocalNiObjectNET, only what this function uses)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    // NiObjectNET::GetExtraData
    NiExtraData* NiObjectNET_GetExtraData(const BSFixedString& kKey) const;

    long m_uiRefCount;  // 08
};

class NiAVObject : public NiRefObject
{
};

// src: PC_PDB_2019 (BSBound extra data: a box as center + half extents)
class BSBound
{
public:
    char pad00[0x18];
    NiPoint3 kCenter;   // 18
    NiPoint3 kExtents;  // 24
};

// src: Gamebryo NiPointer
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~NiPointer()
    {
        if (m_pObject) {
            long lCount = _InterlockedDecrement(&m_pObject->m_uiRefCount);
            if (lCount == 0)
                m_pObject->DeleteThis();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};


// src: PC_PDB_2019
class TESBoundObject
{
public:
    NiPoint3 TESBoundObject_GetBoundMax() const;  // TESBoundObject::GetBoundMax (not in the symbol map yet)
};

class TESObjectREFR;

// src: PC_PDB_2019 (LocalTESObjectREFR::LoadedData, only what this function uses)
struct LOADED_REF_DATA
{
    char pad00[0x8];
    NiAVObject* data3D;  // 08
};

extern __declspec(thread) TESObjectREFR* TESObjectREFR_pBackgroundLoadingRef;  // this thread's player-in-first-person reference
extern __declspec(thread) NiAVObject* TESObjectREFR_pBackgroundLoading3D;     // its first-person 3D
extern BSFixedString BSBound_TagS;                      // "BBX" (the bound extra data's name)

// src: PC_PDB_2019 (LocalTESObjectREFR, only what this function uses)
class TESObjectREFR
{
public:
    virtual NiPoint3 TESObjectREFR_GetBoundMax() const throw();

    NiAVObject* Get3D() const
    {
        NiAVObject* p3D = 0;
        if (this == TESObjectREFR_pBackgroundLoadingRef)
            p3D = TESObjectREFR_pBackgroundLoading3D;
        else if (loadedData)
            p3D = loadedData->data3D;
        return p3D;
    }

    char pad008[0xd8];
    TESBoundObject* pObjectReference;  // 0e0
    char pad0E8[0x8];
    LOADED_REF_DATA* loadedData;       // 0f0
};

NiPoint3 TESObjectREFR::TESObjectREFR_GetBoundMax() const throw()
{
    NiPointer<NiAVObject> sp3D(Get3D());
    if (sp3D) {
        BSBound* pBound = (BSBound*)sp3D->NiObjectNET_GetExtraData(BSBound_TagS);
        if (pBound) {
            NiPoint3 kMax = pBound->kCenter + pBound->kExtents;
            return kMax;
        }
    }
    return pObjectReference->TESBoundObject_GetBoundMax();
}
}   // namespace ns_TESObjectREFR_GetBoundMax

// @f4 0x140408ab0  shared/tesforms/world/TESObjectREFR.cpp:8019
namespace ns_TESObjectREFR_GetBoundMax_NiAVObject {
// Type descriptor passed to the cast/lookup NiObjectNET_GetExtraData.
extern char BSBound_TagS;
// Default position (three consecutive floats), also used by MovementPlannerAgentReturnDataSmallDelta_ctor.
extern const float NiPoint3_ZERO;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;

struct Vec3
{
    float x, y, z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}

    Vec3 operator+(const Vec3& other) const
    {
        Vec3 sum;
        sum.x = x + other.x;
        sum.y = y + other.y;
        sum.z = z + other.z;
        return sum;
    }
};

struct Bound
{
    char pad00[0x18];
    Vec3 origin;   // 0x18
    Vec3 offset;   // 0x24
};

Bound* NiObjectNET_GetExtraData(void* object, void* type) throw();

// Returns origin + offset of the object's bound, or the default position when the object has none.
Vec3 TESObjectREFR_GetBoundMax_NiAVObject(void* apObj)
{
    Bound* bound = apObj ? NiObjectNET_GetExtraData(apObj, &BSBound_TagS) : 0;
    if (bound)
    {
        Vec3 origin = bound->origin;
        return origin + bound->offset;
    }
    return Vec3(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
}
}   // namespace ns_TESObjectREFR_GetBoundMax_NiAVObject

// @f4 0x140408b40  shared/tesforms/world/TESObjectREFR.cpp:8041
namespace ns_TESObjectREFR_GetBoundCenter {

class TESObjectREFR {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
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
    virtual void vfn58();
    virtual void vfn59();
    virtual void vfn60();
    virtual void vfn61();
    virtual void vfn62();
    virtual void vfn63();
    virtual void vfn64();
    virtual void vfn65();
    virtual void vfn66();
    virtual void vfn67();
    virtual void vfn68();
    virtual void vfn69();
    virtual void vfn70();
    virtual void vfn71();
    virtual void vfn72();
    virtual void vfn73();
    virtual void vfn74();
    virtual void vfn75();
    virtual void vfn76();
    virtual void vfn77();
    virtual void vfn78();
    virtual void vfn79();
    virtual void vfn80();
    virtual void vfn81();
    virtual void vfn82();
    virtual void vfn83();
    virtual void vfn84();
    virtual void vfn85();
    virtual void vfn86();
    virtual void vfn87();
    virtual void vfn88();
    virtual void vfn89();
    virtual void vfn90();
    virtual void vfn91();
    virtual void vfn92();
    virtual void vfn93();
    virtual void vfn94();
    virtual void vfn95();
    virtual void vfn96();
    virtual void vfn97();
    virtual void vfn98();
    virtual void vfn99();
    virtual void vfn100();
    virtual void vfn101();
    virtual void vfn102();
    virtual void vfn103();
    virtual void vfn104();
    virtual void vfn105();
    virtual void vfn106();
    virtual void vfn107();
    virtual void vfn108();
    virtual void vfn109();
    virtual void vfn110();
    virtual void vfn111();
    virtual void vfn112();
    virtual void vfn113();
    virtual void vfn114();
    virtual void vfn115();
    virtual void vfn116();
    virtual void vfn117();
    virtual void vfn118();
    virtual void vfn119();
    virtual void vfn120();
    virtual void vfn121();
    virtual void vfn122();
    virtual void vfn123();
    virtual void vfn124();
    virtual void vfn125();
    virtual void vfn126();
    virtual void vfn127();
    virtual void vfn128();
    virtual void vfn129();
    virtual void vfn130();
    virtual void vfn131();
    virtual void vfn132();
    virtual void vfn133();
    virtual void vfn134();
    virtual void vfn135();
    virtual void vfn136();
    virtual void vfn137();
    virtual void vfn138();
    virtual void vfn139();
    virtual void vfn140();
    virtual void vfn141();
    virtual void vfn142();
    virtual void vfn143();
    virtual void vfn144();
    virtual void vfn145();
    virtual void vfn146();
    virtual NiPoint3& GetBoundMax(NiPoint3& r) const;
    virtual NiPoint3& GetBoundMin(NiPoint3& r) const;
    NiPoint3& GetBoundCenter(NiPoint3& arBoundCenter) const;
};

// src: PC_PDB_2019 0x140408b40
NiPoint3& TESObjectREFR::GetBoundCenter(NiPoint3& arBoundCenter) const
{
    NiPoint3 pts[2];
    arBoundCenter = (GetBoundMin(pts[1]) + GetBoundMax(pts[0])) * 0.5f;
    return arBoundCenter;
}
}   // namespace ns_TESObjectREFR_GetBoundCenter

// @f4 0x140408bd0  shared/tesforms/world/TESObjectREFR.cpp:8050
namespace ns_TESObjectREFR_GetObjectCenter {
// src: PC_PDB_2019 0x140408bd0 (function name, parameter name, local name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; NiPoint3A and NiMatrix3::operator* as brief
//      023's proven forms have them)


// Private stand-ins until include/ has the types.


// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator+); a point held in one SSE
// register, 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(pt, *this)); }
};


// src: PDB 1.10.155 (member, operator*); column i is entry i
class NiMatrix3
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        return NiPoint3A(m_pEntry[0].m_pt[0] * pt.x + m_pEntry[1].m_pt[0] * pt.y + m_pEntry[2].m_pt[0] * pt.z,
                         m_pEntry[0].m_pt[1] * pt.x + m_pEntry[1].m_pt[1] * pt.y + m_pEntry[2].m_pt[1] * pt.z,
                         m_pEntry[0].m_pt[2] * pt.x + m_pEntry[1].m_pt[2] * pt.y + m_pEntry[2].m_pt[2] * pt.z);
    }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members)
struct OBJ_REFR
{
    NiPoint3A Angle;     // 00
    NiPoint3A Location;  // 10
    uint8_t InitComponent[0x10];
};

// src: PDB 1.10.155 (the destructor in slot 0, GetBoundMin / GetBoundMax in slots 147 / 148, GetOrientation,
// GetObjectCenter, member); the other slots by their offset
// An 8-byte primary base keeps the aligned transform at its original offset.
struct ReferenceBase { virtual ~ReferenceBase(); };
class TESObjectREFR : public ReferenceBase
{
public:
    virtual ~TESObjectREFR();
    virtual void unknownVirtual008();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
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
    virtual void unknown190();
    virtual void unknown198();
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
    virtual void unknown260();
    virtual void unknown268();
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
    virtual void unknown380();
    virtual void unknown388();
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
    virtual void unknown458();
    virtual void unknown460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;

    NiMatrix3& GetOrientation(NiMatrix3& arRot) const;
    NiPoint3& GetObjectCenter(NiPoint3& arObjectCenter) const;

    uint8_t unknown008[0xB8];
    OBJ_REFR data;  // C0
};

// The centre of the reference's bound box in the world: the box's middle, turned by the reference's orientation and
// moved to its location.
NiPoint3& TESObjectREFR::GetObjectCenter(NiPoint3& arObjectCenter) const
{
    NiMatrix3 orientation;
    arObjectCenter = data.Location + GetOrientation(orientation) * ((GetBoundMax() + GetBoundMin()) * 0.5f);
    return arObjectCenter;
}
}   // namespace ns_TESObjectREFR_GetObjectCenter

// @f4 0x140408d20  shared/tesforms/world/TESObjectREFR.cpp:16334
namespace ns_TESObjectREFR_ProcessEvent_BGSInventoryListEvent {
// An inventory object as far as this handler looks at it.
struct BoundObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    void* unk2E0;
};

// What changed in an inventory: the kind of change and the object it affected.
struct Event {
    uint16_t ChangeType;
    BoundObject* pObjAffected;
};

struct Biped;

// The part of a reference that comes before its inventory event sink.
class ReferenceBase {
public:
    virtual void Unknown000();
    virtual void Unknown001();
    virtual void Unknown002();
    virtual void Unknown003();
    virtual void Unknown004();
    virtual void Unknown005();
    virtual void Unknown006();
    virtual void Unknown007();
    virtual void Unknown008();
    virtual void Unknown009();
    virtual void Unknown010();
    virtual void Unknown011();
    virtual void Unknown012();
    virtual void Unknown013();
    virtual void Unknown014();
    virtual void Unknown015();
    virtual void Unknown016();
    virtual void Unknown017();
    virtual void Unknown018();
    virtual void Unknown019();
    virtual void Unknown020();
    virtual void Unknown021();
    virtual void Unknown022();
    virtual void Unknown023();
    virtual void Unknown024();
    virtual void Unknown025();
    virtual void Unknown026();
    virtual void Unknown027();
    virtual void Unknown028();
    virtual void Unknown029();
    virtual void Unknown030();
    virtual void Unknown031();
    virtual void Unknown032();
    virtual void Unknown033();
    virtual void Unknown034();
    virtual void Unknown035();
    virtual void Unknown036();
    virtual void Unknown037();
    virtual void Unknown038();
    virtual void Unknown039();
    virtual void Unknown040();
    virtual void Unknown041();
    virtual void Unknown042();
    virtual void Unknown043();
    virtual void Unknown044();
    virtual void Unknown045();
    virtual void Unknown046();
    virtual void Unknown047();
    virtual void Unknown048();
    virtual void Unknown049();
    virtual void Unknown050();
    virtual void Unknown051();
    virtual void Unknown052();
    virtual void Unknown053();
    virtual void Unknown054();
    virtual void Unknown055();
    virtual void Unknown056();
    virtual void Unknown057();
    virtual void Unknown058();
    virtual void Unknown059();
    virtual void Unknown060();
    virtual void Unknown061();
    virtual void Unknown062();
    virtual void Unknown063();
    virtual void Unknown064();
    virtual void Unknown065();
    virtual void Unknown066();
    virtual void Unknown067();
    virtual void Unknown068();
    virtual void Unknown069();
    virtual void Unknown070();
    virtual void Unknown071();
    virtual void Unknown072();
    virtual void Unknown073();
    virtual void Unknown074();
    virtual void Unknown075();
    virtual void Unknown076();
    virtual void Unknown077();
    virtual void Unknown078();
    virtual void Unknown079();
    virtual void Unknown080();
    virtual void Unknown081();
    virtual void Unknown082();
    virtual void Unknown083();
    virtual void Unknown084();
    virtual void Unknown085();
    virtual void Unknown086();
    virtual void Unknown087();
    virtual void Unknown088();
    virtual void Unknown089();
    virtual void Unknown090();
    virtual void Unknown091();
    virtual void Unknown092();
    virtual void Unknown093();
    virtual void Unknown094();
    virtual void Unknown095();
    virtual void Unknown096();
    virtual void Unknown097();
    virtual void Unknown098();
    virtual void Unknown099();
    virtual void Unknown100();
    virtual void Unknown101();
    virtual void Unknown102();
    virtual void Unknown103();
    virtual void Unknown104();
    virtual void Unknown105();
    virtual void Unknown106();
    virtual void Unknown107();
    virtual void Unknown108();
    virtual void Unknown109();
    virtual void Unknown110();
    virtual void Unknown111();
    virtual void Unknown112();
    virtual void Unknown113();
    virtual void Unknown114();
    virtual void Unknown115();
    virtual void Unknown116();
    virtual void Unknown117();
    virtual void Unknown118();
    virtual void Unknown119();
    virtual void Unknown120();
    virtual void Unknown121();
    virtual void Unknown122();
    virtual void Unknown123();
    virtual void Unknown124();
    virtual void Unknown125();
    virtual void Unknown126();
    virtual void Unknown127();
    virtual void Unknown128();
    virtual void Unknown129();
    virtual void Unknown130();
    virtual void Unknown131();
    virtual void Unknown132();
    virtual void Unknown133();
    virtual void Unknown134();
    virtual void Unknown135();
    virtual void Unknown136();
    virtual void Unknown137();
    virtual void Unknown138();
    virtual void Unknown139();
    virtual Biped* GetBiped();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

// Receives inventory events.  src: modding community (BSTEventSink, ProcessEvent in slot 1)
class InventoryEventSink {
public:
    virtual void Unknown0();
    virtual uint32_t ProcessEvent(const Event& event, void* source);
};

class TESObjectREFR;
void TESObjectREFR_AttachEmbeddedWeapon(TESObjectREFR* reference, BoundObject* object, Biped* biped);
void TESObjectREFR_DetachEmbeddedWeapon(TESObjectREFR* reference, BoundObject* object, Biped* biped);

// A placed object in the world.  src: RTTI (the class owning this virtual function)
class LOADED_REF_DATA;
class TESObjectREFR : public ReferenceBase, public InventoryEventSink {
public:
    virtual uint32_t ProcessEvent(const Event& event, void* source);

    // Reacts to a change of kind 2 to an object.
    void OnObjectChange2(BoundObject* object)
    {
        if (ShowsObject(object)) {
            TESObjectREFR_AttachEmbeddedWeapon(this, object, GetBiped());
        }
    }

    // Reacts to a change of kind 3 to an object.
    void OnObjectChange3(BoundObject* object)
    {
        if (ShowsObject(object)) {
            TESObjectREFR_DetachEmbeddedWeapon(this, object, GetBiped());
        }
    }

    // Whether a change to the object concerns what this reference shows: a weapon (form type 0x2B) with data at
    // 0x2E0, while the reference has data at 0xF0.
    bool ShowsObject(const BoundObject* object) const { return object->formType == 0x2B && object->unk2E0 && pLoadedData; }

    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t data_pObjectReference;
    uint64_t unkE8;
    LOADED_REF_DATA* pLoadedData;
};

// Handles an inventory event: changes of kind 2 and 3 to a shown weapon update the reference through the two
// routines. Always lets the event continue (0).
// src: modding community (BSTEventSink virtual function 1, ProcessEvent)
uint32_t TESObjectREFR::ProcessEvent(const Event& arEvtC, void* source)
{
    if (arEvtC.ChangeType == BGSInventoryListEvent::AddNewItem) {
        OnObjectChange2(arEvtC.pObjAffected);
    } else if (arEvtC.ChangeType == BGSInventoryListEvent::RemoveItem) {
        OnObjectChange3(arEvtC.pObjAffected);
    }
    return Continue;
}
}   // namespace ns_TESObjectREFR_ProcessEvent_BGSInventoryListEvent

// @f4 0x140408de0  shared/tesforms/world/TESObjectREFR.cpp:13054
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESObjectREFR_IsLocationInsidePrimitive {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;

struct __declspec(align(16)) AlignedPoint : NiPoint3 {
  float padding;
  AlignedPoint(const NiPoint3 &p) : NiPoint3(p) {}
  AlignedPoint(float x, float y, float z) : NiPoint3(x, y, z) {}
  AlignedPoint(__m128 v) { _mm_store_ps(&x, v); }
  operator __m128() const { return _mm_load_ps(&x); }
  AlignedPoint operator*(float s) const { return _mm_mul_ps(*this, _mm_set1_ps(s)); }
  AlignedPoint operator+(const AlignedPoint &p) const { return _mm_add_ps(*this, p); }
};
struct __declspec(align(16)) PackedVector {
  float cells[4];
  PackedVector(__m128 v) { _mm_store_ps(cells, v); }
  operator __m128() const { return _mm_load_ps(cells); }
};

struct RotationRows {
  struct Row {
    float cells[4];
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];

  AlignedPoint apply(const NiPoint3 &v) const {
    return AlignedPoint(v.x * row[0].cells[0] + v.y * row[1].cells[0] + v.z * row[2].cells[0],
                        v.x * row[0].cells[1] + v.y * row[1].cells[1] + v.z * row[2].cells[1],
                        v.x * row[0].cells[2] + v.y * row[1].cells[2] + v.z * row[2].cells[2]);
  }
  PackedVector rotate(__m128 v) const {
    RotationRows weighted;
    weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
    weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
    weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(
        _mm_add_ps(static_cast<__m128>(weighted.row[0]), static_cast<__m128>(weighted.row[1])),
        static_cast<__m128>(weighted.row[2]));
  }
};

extern const NiTransform NiTransform_IDENTITY;

// Keep the inverse in aligned rows until the scalar point multiplication.
struct PackedTransform {
  RotationRows rotation;
  NiPoint3 translate;
  float scale;
  PackedTransform() : scale(1.0f) {}
  static PackedTransform inverse(const NiTransform &world) {
    RotationRows matrix;
    matrix.row[0] = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
    matrix.row[1] = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
    matrix.row[2] = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
    RotationRows inv;
    const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
    PackedVector ab = _mm_shuffle_ps(matrix.row[0], matrix.row[1], 0x44);
    PackedVector abHigh = _mm_shuffle_ps(matrix.row[0], matrix.row[1], 0xee);
    PackedVector cd = _mm_shuffle_ps(matrix.row[2], fourth, 0x44);
    __m128 origin = _mm_load_ps(&world.m_Translate.x);
    PackedVector cdHigh = _mm_shuffle_ps(matrix.row[2], fourth, 0xee);
    inv.row[0] = _mm_shuffle_ps(ab, cd, 0x88);
    inv.row[1] = _mm_shuffle_ps(ab, cd, 0xdd);
    inv.row[2] = _mm_shuffle_ps(abHigh, cdHigh, 0x88);
    __m128 reciprocal = _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(origin, origin, 0xff));
    __m128 negative = _mm_sub_ps(_mm_setzero_ps(), origin);
    __m128 offset = inv.rotate(negative);
    offset = _mm_mul_ps(offset, reciprocal);
    offset = _mm_shuffle_ps(offset, offset, 0x27);
    offset = _mm_move_ss(offset, reciprocal);
    __m128 translated = _mm_shuffle_ps(offset, offset, 0x27);

    PackedTransform result;
    result.rotation = inv;
    _mm_store_ps(&result.translate.x, translated);
    return result;
  }
  NiPoint3 apply(const NiPoint3 &p) const {
    return (AlignedPoint(rotation.apply(p)) * scale) + AlignedPoint(translate);
  }
};

extern BGSPrimitive *ExtraDataList_GetPrimitive(const ExtraDataList *self);
extern NiMatrix3 &TESObjectREFR_GetOrientation(const TESObjectREFR *self, NiMatrix3 &arRot);
extern float TESObjectREFR_GetScale(const TESObjectREFR *self);

// The shared class omits this method. Its first argument is the reference being tested.
// src: PC_PDB_2019 0x140408de0
bool IsLocationInsidePrimitive(const TESObjectREFR *self, const NiPoint3 &arLocation) {
  BGSPrimitive *primitive = ExtraDataList_GetPrimitive(self->spExtraList.pPtr);
  bool hit = false;
  if (primitive) {
    NiTransform primTransform;
    primTransform.m_Rotate = NiTransform_IDENTITY.m_Rotate;
    primTransform.m_fScale = 1.0f;
    _mm_store_ps(&primTransform.m_Translate.x, _mm_load_ps(&NiTransform_IDENTITY.m_Translate.x));
    TESObjectREFR_GetOrientation(self, primTransform.m_Rotate);
    primTransform.m_Translate = self->data.Location;
    primTransform.m_fScale = TESObjectREFR_GetScale(self);
    PackedTransform invTransform = PackedTransform::inverse(primTransform);
    NiPoint3 untransformedPoint = invTransform.apply(arLocation);
    hit = primitive->IsInside(untransformedPoint);
  }
  return hit;
}
}   // namespace ns_TESObjectREFR_IsLocationInsidePrimitive
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140409470  shared/tesforms/world/TESObjectREFR.cpp:5867
// Always false (a trivial override).
bool TESObjectREFR_IsEditorMarker()
{
    return false;
}

// @f4 0x140409480  shared/tesforms/world/TESObjectREFR.cpp:23540
namespace ns_TESObjectREFR_TalkingSequenceStart {
struct TESObjectREFR;

// Thread-local talking state.  // src: PDB 1.10.155
extern "C" __declspec(thread) TESObjectREFR* TESObjectREFR_pBackgroundLoadingRef;
extern "C" __declspec(thread) NiObjectNET* TESObjectREFR_pBackgroundLoading3D;

extern "C" const float real_3f800000;


// src: PDB 1.10.155
struct LOADED_REF_DATA {
    char pad[8];
    NiObjectNET* m_pObject;
};


// src: PDB 1.10.155
struct TESObjectREFR {
    char pad0[0xe0];
    TESForm* pObjectReference;
    char pad1[8];
    LOADED_REF_DATA* pLoadedData;
    char pad2[8];
    ExtraDataList* spExtraList;
    void TalkingSequenceStart();
};


// GetSayToTopicInfoExtraData  // src: PDB 1.10.155
extern "C" ExtraSayToTopicInfo* ExtraDataList_GetSayToExtra(const ExtraDataList* aList);
// NiControllerManager::GetNiControllerManager  // src: PDB 1.10.155
extern "C" NiControllerManager* NiControllerManager_GetNiControllerManager(NiObjectNET* aObject);
// NiControllerManager::GetSequenceByName  // src: PDB 1.10.155
extern "C" NiControllerSequence* NiControllerManager_GetSequenceByName(NiControllerManager* aManager, const BSFixedString* aName);
// BSFixedString::BSFixedString  // src: PDB 1.10.155
extern "C" BSFixedString* BSFixedString_ctor_char(BSFixedString* aString, const char* aText);
// BSFixedString::~BSFixedString  // src: PDB 1.10.155
extern "C" void BSFixedString_dtor(BSFixedString* aString);
// NiControllerSequence::Activate  // src: PDB 1.10.155
extern "C" void NiControllerSequence_Activate(NiControllerSequence* aSequence, bool aFlags, bool aImmediate,
                              float aTime, float aEase, void* aPartner, bool aOverwrite);
// NiControllerSequence::Update  // src: PDB 1.10.155
extern "C" void NiControllerSequence_Update(NiControllerSequence* aSequence, float aTime, bool aImmediate);

// TESObjectREFR::TalkingSequenceStart  // src: PDB 1.10.155
void TESObjectREFR::TalkingSequenceStart()
{
    NiObjectNET* pObject = nullptr;
    if (this == TESObjectREFR_pBackgroundLoadingRef) {
        pObject = TESObjectREFR_pBackgroundLoading3D;
    } else {
        LOADED_REF_DATA* pLoadedData = this->pLoadedData;
        if (pLoadedData != nullptr)
            pObject = pLoadedData->m_pObject;
    }

    ExtraSayToTopicInfo* pSayTo = ExtraDataList_GetSayToExtra(spExtraList);
    if (pSayTo == nullptr)
        return;
    if (pObjectReference->cFormType != 28)
        return;
    if (pObject == nullptr)
        return;

    NiControllerManager* pManager = NiControllerManager_GetNiControllerManager(pObject);
    if (pManager == nullptr)
        return;

    BSFixedString name;
    pSayTo->pTalkingSequence = NiControllerManager_GetSequenceByName(pManager, BSFixedString_ctor_char(&name, "Talking"));
    BSFixedString_dtor(&name);

    NiControllerSequence* pSequence = pSayTo->pTalkingSequence;
    if (pSequence == nullptr)
        return;

    const bool immediate = true;
    NiControllerSequence_Activate(pSequence, immediate, immediate, real_3f800000, 0.0f, nullptr, false);
    NiControllerSequence_Update(pSayTo->pTalkingSequence, 0.0f, true);
}
}   // namespace ns_TESObjectREFR_TalkingSequenceStart

// @f4 0x1404095a0  shared/tesforms/world/TESObjectREFR.cpp:23563
namespace ns_TESObjectREFR_TalkingSequenceUpdate {
// src: PC_PDB_2019 0x1404095a0
// TESObjectREFR::TalkingSequenceUpdate (Shared/TESForms/World/TESObjectREFR.cpp): drives the talking animation
// sequence of a speaking reference, from the lip-sync phonemes of the playing line when its lip file is loaded,
// otherwise by sweeping the sequence back and forth.


// src: PC_PDB_2019 (LipSynchAnim, reduced)
class LipSynchAnim
{
public:
    bool GetPhonemesForTime(float fTime, float* pPhonemes, unsigned int uiNumPhonemes, SEX eSex);

    void* pVTable;              // 00
    unsigned int uiNumPhonemes; // 08
};

// src: PC_PDB_2019 (BSResource entry holding a lip-sync animation, reduced)
struct LipSynchAnimEntry
{
    char m_unk00[0xc];
    volatile unsigned int uiCtrl;   // 0c
    char m_unk10[0x10];
    LipSynchAnim* pData;        // 20

    // Loaded or loaded-and-in-use: the animation can be read.
    bool IsLoaded() const
    {
        unsigned int uiState = uiCtrl & 0x70000000;
        return uiState == 0x30000000 || uiState == 0x40000000;
    }
};

// src: PC_PDB_2019 (ExtraSayToTopicInfo, reduced)
class ExtraSayToTopicInfo
{
public:
    char m_unk00[0x30];
    BSSoundHandle SoundHandle;              // 30
    char m_unk3c[0x1c];
    NiControllerSequence* pSequence;        // 58
    LipSynchAnimEntry* pLipEntry;           // 60
};

BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* apList);

extern float appTimer_fDelta;         // seconds since the last frame
extern const float real_3a83126f;   // 0.001f, milliseconds to seconds
extern bool bdirectionUp;          // bdirectionUp

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    void TalkingSequenceUpdate();

    char m_unk00[0x100];
    ExtraDataList* spExtraList;     // 100
};

void TESObjectREFR::TalkingSequenceUpdate()
{
    ExtraDataList* pList = spExtraList;
    ExtraSayToTopicInfo* pSayTo = (ExtraSayToTopicInfo*)GetSayToTopicInfoExtraData(pList);
    if (pSayTo && pSayTo->pSequence && pSayTo->pSequence->m_eState != NiControllerSequence::INACTIVE)
    {
        float fDelta = appTimer_fDelta;
        float fTime = 0.0f;
        float fLength = (pSayTo->pSequence->m_fEndKeyTime - pSayTo->pSequence->m_fBeginKeyTime) / pSayTo->pSequence->m_fFrequency;
        if (pSayTo->pLipEntry)
        {
            if (pSayTo->pLipEntry->IsLoaded())
            {
                LipSynchAnim* pLip = pSayTo->pLipEntry->pData;
                float fPosition = pSayTo->SoundHandle.GetPlaybackPosition() * real_3a83126f;
                unsigned int uiCount = pLip->uiNumPhonemes;
                if (fPosition >= 0.0f)
                {
                    float fphoneme[44];
                    pLip->GetPhonemesForTime(fPosition, fphoneme, uiCount, SEX_MALE);
                    for (unsigned int i = 0; i < uiCount; ++i)
                    {
                        if (fphoneme[i] > fTime)
                            fTime = fphoneme[i];
                    }
                    fTime *= fLength;
                }
            }
        }
        else
        {
            fTime = pSayTo->pSequence->m_fLastTime;
            if (bdirectionUp)
            {
                fTime += fDelta;
                if (fTime >= fLength)
                {
                    fTime = fLength;
                    bdirectionUp = false;
                }
            }
            else
            {
                fTime -= fDelta;
                if (!(fTime >= 0.0f))
                {
                    fTime = 0.0f;
                    bdirectionUp = true;
                }
            }
        }
        pSayTo->pSequence->Update(fTime, true);
    }
}
}   // namespace ns_TESObjectREFR_TalkingSequenceUpdate

// @f4 0x1404097b0  shared/tesforms/world/TESObjectREFR.cpp:23635
namespace ns_TESObjectREFR_TalkingSequenceStop {
struct TESObjectREFR;
struct Object2;
struct LOADED_REF_DATA;
struct NiControllerSequence;

class ExtraDataList;
struct TESObjectREFR
{
    uint8_t pad0[0xf0];
    LOADED_REF_DATA* pLoadedData; // +0xf0
    uint8_t padf8[0x8];
    ExtraDataList* spExtraList_pPtr; // +0x100
    void TalkingSequenceStop();
};

struct Object2
{
    uint8_t pad0[0x58];
    NiControllerSequence* m58; // +0x58
};

class NiAVObject;
struct LOADED_REF_DATA
{
    uint8_t pad0[0x8];
    NiAVObject* m_spData3D; // +0x8
};

struct NiControllerSequence
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void* vf40(float, int);
};

struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    __int64 m10; // +0x10
    int m18; // +0x18
};

extern __declspec(thread) void* TESObjectREFR_pBackgroundLoading3D;
extern __declspec(thread) void* TESObjectREFR_pBackgroundLoadingRef;
Object2* ExtraDataList_GetSayToExtra(void*);
void* NiAVObject_UpdateSelected(void*, void*);
void* NiControllerSequence_Update(void*, float, unsigned char);

void TESObjectREFR::TalkingSequenceStop()
{
    StackObj20 updateData;
    Object2* result;
    void* result2;
    void* result3;
    void* result4;
    result = ExtraDataList_GetSayToExtra(spExtraList_pPtr);
    if (result != 0 && result->m58 != 0)
    {
        result2 = NiControllerSequence_Update(result->m58, 0.0f, 1);
        void* value3;
        if (this == TESObjectREFR_pBackgroundLoadingRef)
        {
            value3 = TESObjectREFR_pBackgroundLoading3D;
        }
        else
        {
            if (pLoadedData == 0)
            {
                goto L_a2;
            }
            value3 = pLoadedData->m_spData3D;
        }
        if (value3 != 0)
        {
            updateData.m0 = 0;
            updateData.m8 = 0;
            updateData.m10 = 3;
            updateData.m18 = 0;
            result3 = NiAVObject_UpdateSelected(value3, &updateData);
        }
        L_a2: ;
        result4 = result->m58->vf40(0.0f, 0);
        result->m58 = 0;
    }
}
}   // namespace ns_TESObjectREFR_TalkingSequenceStop

// @f4 0x140409880  shared/tesforms/world/TESObjectREFR.cpp:10291
extern int S47_TESObjectREFR;
extern void* spanim_TESObjectREFR;
void atexit_atonexit(void (*)());
void atexit_TESObjectREFR_GetBiped_spanim();

void* TESObjectREFR_GetBiped()
{
    if ((S47_TESObjectREFR & 1) == 0)
    {
        spanim_TESObjectREFR = 0;
        S47_TESObjectREFR = S47_TESObjectREFR | 1;
        atexit_atonexit(atexit_TESObjectREFR_GetBiped_spanim);
    }
    return &spanim_TESObjectREFR;
}

// @f4 0x1404098c0  shared/tesforms/world/TESObjectREFR.cpp:10304
namespace ns_TESObjectREFR_GetCurrentBiped {
struct TESObjectREFR;

struct TESObjectREFR
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
};


void TESObjectREFR_GetCurrentBiped(TESObjectREFR* apArg1)
{
    apArg1->vf162();
}
}   // namespace ns_TESObjectREFR_GetCurrentBiped

// @f4 0x1404098d0  shared/tesforms/world/TESObjectREFR.cpp:10311
namespace ns_TESObjectREFR_SetBiped {
// Does nothing (an empty override or callback).
void TESObjectREFR_SetBiped()
{
}
}   // namespace ns_TESObjectREFR_SetBiped

// @f4 0x1404098e0  shared/tesforms/world/TESObjectREFR.cpp:10194
namespace ns_TESObjectREFR_SetDismembered {
class BGSBodyPartDefs
{
public:
    enum LIMB_ENUM { LIMB_NONE = -1 };
    enum CAUSE_OF_DEATH { COD_NONE = 0 };
};

class TESObjectREFR;

class BGSObjectInstance
{
public:
    TESForm* pObject;           // 0x00
    TBO_InstanceData* spInstanceData;       // 0x08
};

class ExtraDismemberedLimbs
{
public:
    char pad00[0x38];
    TESForm* pDeathObject;                          // 0x38
    BGSBodyPartDefs::CAUSE_OF_DEATH eDeath;         // 0x40
    BGSBodyPartDefs::LIMB_ENUM eLastHitLimb;        // 0x44

    void Dismember(TESObjectREFR* apRef, BGSBodyPartDefs::LIMB_ENUM aeLimb, bool abExplodedLimb, const BSFixedString& arSeverRoot, float afOffset);
};

class ExtraDataList
{
public:
    ExtraDismemberedLimbs* AddDismembermentExtra();
};

class TESObjectREFR
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void SetChanged(uint32_t auiFlags);

    char pad08[0x100 - 8];
    ExtraDataList* spExtraList;     // 0x100

    void SetDismembered(BGSBodyPartDefs::LIMB_ENUM aeLimb, const BGSObjectInstance& arDeathObject, BGSBodyPartDefs::CAUSE_OF_DEATH aeDeath, BGSBodyPartDefs::LIMB_ENUM aeLastHitLimb, bool abExplodedLimb, const BSFixedString& arSeverRoot, float afOffset);
};

// src: PC_PDB_2019 0x1404098e0
void TESObjectREFR::SetDismembered(BGSBodyPartDefs::LIMB_ENUM aeLimb, const BGSObjectInstance& arDeathObject, BGSBodyPartDefs::CAUSE_OF_DEATH aeDeath, BGSBodyPartDefs::LIMB_ENUM aeLastHitLimb, bool abExplodedLimb, const BSFixedString& arSeverRoot, float afOffset)
{
    ExtraDataList* list = spExtraList;
    ExtraDismemberedLimbs* extra = list->AddDismembermentExtra();
    if (aeLimb != BGSBodyPartDefs::LIMB_NONE)
        extra->Dismember(this, aeLimb, abExplodedLimb, arSeverRoot, afOffset);
    extra->eDeath = aeDeath;
    extra->pDeathObject = arDeathObject.pObject;
    extra->eLastHitLimb = (aeLimb == BGSBodyPartDefs::LIMB_NONE) ? aeLastHitLimb : aeLimb;
    SetChanged(0x20000);
}
}   // namespace ns_TESObjectREFR_SetDismembered

// @f4 0x140409990  shared/tesforms/world/TESObjectREFR.cpp:10212
extern "C" void* ExtraDataList_GetDismembermentExtra(const void* list);
extern "C" void ExtraDismemberedLimbs_RemoveLimb(void* self, uint32_t a, uint8_t b);

extern "C" void TESObjectREFR_SetLimbRemoved(void* self, uint32_t a, uint8_t b)
{
    void* data = ExtraDataList_GetDismembermentExtra(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x100));
    if (data != nullptr) {
        ExtraDismemberedLimbs_RemoveLimb(data, a, b);
    }
}

// @f4 0x1404099d0  shared/tesforms/world/TESObjectREFR.cpp:10221
namespace ns_TESObjectREFR_GetDismembered {
class TESObjectREFR;
extern "C" void* ExtraDataList_GetDismembermentExtra(const void* extraDataList);

struct ExtraData {
    uint8_t unk00[0x18];
    uint16_t flags;
    uint8_t unk1a[0x16];
    uint32_t unk30;
};

extern "C" bool TESObjectREFR_GetDismembered(TESObjectREFR* self, uint32_t aeLimb)
{
    ExtraData* data = static_cast<ExtraData*>(ExtraDataList_GetDismembermentExtra(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x100)));
    if (data == nullptr) {
        return false;
    }
    if (aeLimb == BGSBodyPartDefs::LIMB_COUNT) {
        return data->unk30 != 0;
    }
    return (data->flags & (1U << aeLimb)) != 0;
}
}   // namespace ns_TESObjectREFR_GetDismembered

// @f4 0x140409a20  shared/tesforms/world/TESObjectREFR.cpp:10232
namespace ns_TESObjectREFR_SetDismembermentAppliedTo3D {


BSExtraData* GetDismemberedLimbsExtraData(const ExtraDataList* list);

// src: RTTI
class ExtraDismemberedLimbs : public BSExtraData
{
public:
    uint16_t sLimbs;
    uint16_t limbs; // 0x1A, one bit per dismembered limb
};

struct TESObjectREFR
{
    void TESObjectREFR_SetDismembermentAppliedTo3D(int32_t limb);

    uint8_t        unk000[0x100];
    ExtraDataList* spExtraList; // 0x100
};

// Marks the limb as dismembered when the reference has dismemberment data.
void TESObjectREFR::TESObjectREFR_SetDismembermentAppliedTo3D(int32_t aeLimb)
{
    ExtraDismemberedLimbs* data = static_cast<ExtraDismemberedLimbs*>(GetDismemberedLimbsExtraData(spExtraList));
    if (data && aeLimb != BGSBodyPartDefs::LIMB_NONE)
    {
        data->limbs |= static_cast<uint16_t>(1 << aeLimb);
    }
}
}   // namespace ns_TESObjectREFR_SetDismembermentAppliedTo3D

// @f4 0x140409a60  shared/tesforms/world/TESObjectREFR.cpp:10243
namespace ns_TESObjectREFR_GetDismembermentAppliedTo3D {
    struct TESObjectREFR { char pad00[0x100]; void* extraData;
    bool GetDismembermentAppliedTo3D(int32_t part);
};
struct LimbFlags { char pad00[0x1a]; uint16_t bits; char pad1c[0x14]; int32_t field30; };
extern "C" void* ExtraDataList_GetDismembermentExtra(void* extraDataList);
bool TESObjectREFR::GetDismembermentAppliedTo3D(int32_t aeLimb)
{
    LimbFlags* data = (LimbFlags*)ExtraDataList_GetDismembermentExtra(extraData);
    if (data == NULL)
        return false;

    if (aeLimb == BGSBodyPartDefs::LIMB_COUNT)
        return data->field30 != 0;

    return (data->bits & (1u << aeLimb)) != 0;
}
}   // namespace ns_TESObjectREFR_GetDismembermentAppliedTo3D

// @f4 0x140409ab0  shared/tesforms/world/TESObjectREFR.cpp:10254
namespace ns_TESObjectREFR_GetCauseofDeath {
uint64_t ExtraDataList_GetDismembermentExtra(uint64_t);

uint32_t TESObjectREFR_GetCauseofDeath(TESObjectREFR* self)
{
    const uint64_t value1 = reinterpret_cast<uint64_t>(self->spExtraList.pPtr);
    const uint64_t callResult1 = ExtraDataList_GetDismembermentExtra(value1);
    if (!(callResult1 == 0)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x40);
        return value3;
    }
    return (static_cast<uint32_t>(callResult1) | 0xffffffffu);
}
}   // namespace ns_TESObjectREFR_GetCauseofDeath

// @f4 0x140409ae0  shared/tesforms/world/TESObjectREFR.cpp:10267
namespace ns_TESObjectREFR_GetDeathObject {
class DismemberedLimbData;

BSExtraData* GetDismemberedLimbsExtraData(const ExtraDataList* list);

// The extra data this getter returns: its payload at +0x38.  src: reasoned name (registry getter)
struct ExtraDismemberedLimbs {
    char unknown000[0x38];
    DismemberedLimbData* limbs;
};

// A reference with its extra data list at +0x100.  src: reasoned name
struct TESObjectREFR {
    char unknown000[0x100];
    ExtraDataList* spExtraList;

    DismemberedLimbData* TESObjectREFR_GetDeathObject();
};

DismemberedLimbData* TESObjectREFR::TESObjectREFR_GetDeathObject()
{
    ExtraDismemberedLimbs* extra = (ExtraDismemberedLimbs*)GetDismemberedLimbsExtraData(spExtraList);
    if (extra)
        return extra->limbs;
    return 0;
}
}   // namespace ns_TESObjectREFR_GetDeathObject

// @f4 0x140409b10  shared/tesforms/world/TESObjectREFR.cpp:10275
uint64_t ExtraDataList_GetDismembermentExtra(uint64_t);

uint32_t TESObjectREFR_GetLastHitLimb(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x100);
    const uint64_t callResult1 = ExtraDataList_GetDismembermentExtra(value1);
    if (!(callResult1 == 0)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x44);
        return value3;
    }
    return (static_cast<uint32_t>(callResult1) | 0xffffffffu);
}

// @f4 0x140409b40  shared/tesforms/world/TESObjectREFR.cpp:9155
namespace ns_TESObjectREFR_AttachWeapon {
// src: PC_PDB_2019 0x140409b40

struct TESObjectREFR;
struct BipedAnim;

extern __declspec(thread) TESObjectREFR* TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) BipedAnim* TESObjectREFR_pBackgroundLoading3D;

class TESForm
{
public:
    virtual ~TESForm();
};

struct BipedAnim
{
    unsigned int refCount;
};

struct BipedHolder
{
    BipedAnim* ptr;
};

struct LOADED_REF_DATA
{
    uint8_t pad[8];
    BipedAnim* m_spData3D;
};

struct ObjectVTable
{
    void* pad[161];
    BipedHolder* (*slot161)(TESForm* self, bool value);
    BipedHolder* (*slot162)(TESForm* self);
};


struct WeaponInstance
{
    uint8_t pad[8];
    TESForm* form;
};

struct TESObjectREFR : public TESForm
{
    uint8_t pad[0xe8];
    LOADED_REF_DATA* loadedData;
    uint8_t rest[0x180];

    void AttachWeapon(const WeaponInstance& weapon, BGSEquipIndex index);
};

extern "C" void PlayerCharacter_RemovePlayerLights(void* player);
extern "C" void BipedAnim_AttachBipedWeapon(BipedAnim* biped, const WeaponInstance& weapon, BGSEquipIndex index);
extern "C" void BipedAnim_dtor(BipedAnim* biped);
extern "C" void MemoryManager_Deallocate(void* buffer, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* buffer, void* fence);
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" void* pPlayer_2;

void TESObjectREFR::AttachWeapon(const WeaponInstance& arWeapon, BGSEquipIndex aEquipIndex)
{
    TESObjectREFR* self = this;
    BipedAnim* biped = nullptr;
    if (self == TESObjectREFR_pBackgroundLoadingRef)
    {
        biped = TESObjectREFR_pBackgroundLoading3D;
    }
    else
    {
        LOADED_REF_DATA* data = self->loadedData;
        if (!data)
            return;
        biped = data->m_spData3D;
    }
    if (!biped)
        return;

    BipedAnim* current = nullptr;
    if (self == TESObjectREFR_pPlayerRefr)
    {
        PlayerCharacter_RemovePlayerLights(pPlayer_2);
        BipedHolder* holder = ((ObjectVTable*)*(void**)self)->slot161(self, true);
        BipedAnim* raw = holder->ptr;
        if (raw)
        {
            current = raw;
            _InterlockedIncrement((long*)&raw->refCount);
            BipedAnim_AttachBipedWeapon(raw, arWeapon, aEquipIndex);
        }
        BipedHolder* secondHolder = ((ObjectVTable*)*(void**)self)->slot161(self, false);
        BipedAnim* second = secondHolder->ptr;
        if (second != current)
        {
            BipedAnim* old = current;
            current = second;
            if (second)
                _InterlockedIncrement((long*)&second->refCount);
            if (old)
            {
                if (_InterlockedDecrement((long*)&old->refCount) == 0)
                {
                    BipedAnim_dtor(old);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, old, false);
                }
            }
        }
        biped = current;
    }
    else
    {
        BipedHolder* holder = ((ObjectVTable*)*(void**)self)->slot162(self);
        BipedAnim* first = holder->ptr;
        if (!first)
            return;
        _InterlockedIncrement((long*)&first->refCount);
        biped = first;
    }

    if (!biped)
        return;
    BipedAnim_AttachBipedWeapon(biped, arWeapon, aEquipIndex);
    if (_InterlockedDecrement((long*)&biped->refCount) == 0)
    {
        BipedAnim_dtor(biped);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, biped, false);
    }
}
}   // namespace ns_TESObjectREFR_AttachWeapon

// @f4 0x140409ce0  shared/tesforms/world/TESObjectREFR.cpp:9191
// Does nothing (an empty override or callback).
void TESObjectREFR_RemoveWeapon()
{
}

// @f4 0x14040a370  shared/tesforms/world/TESObjectREFR.cpp:1237
namespace ns_TESObjectREFR_CreateInventoryList {
class TESContainer;
extern int MemoryManager_Instance_uiinitFence;
extern int BSUntypedPointerHandle_21_5_hNull;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(void*, void*);
void* BGSInventoryList_ctor(void*, void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void BSTEventSource_BGSInventoryListEvent_Event_RegisterSink(void*, void*);

struct TESObjectREFR;

class BGSInventoryList;
struct TESObjectREFR
{
    uint8_t pad0[0x40];
    unsigned char m40;
    uint8_t pad41[0xb7];
    void* pInventoryList;
};

void TESObjectREFR_CreateInventoryList(TESObjectREFR* apArg1, void* apContainer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x80, 0, 0);
    void* value7;
    if (result != 0)
    {
        int tmp;
        if (!(apArg1 != 0 && ((*(int *)&((fields::TESObjectREFR *)apArg1)->m_uiRefCount) & 0x3ff) == 0))
        {
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&tmp, apArg1);
            void* result5 = BGSInventoryList_ctor(result, apContainer, &tmp);
            value7 = result5;
        }
        else
        {
            tmp = BSUntypedPointerHandle_21_5_hNull;
            void* result3 = BGSInventoryList_ctor(result, apContainer, &tmp);
            value7 = result3;
        }
    }
    else
    {
        value7 = result;
    }
    apArg1->pInventoryList = value7;
    BSTEventSource_BGSInventoryListEvent_Event_RegisterSink(apArg1->pInventoryList, &apArg1->m40);
}
}   // namespace ns_TESObjectREFR_CreateInventoryList

// @f4 0x14040a430  shared/tesforms/world/TESObjectREFR.cpp:1244
namespace ns_TESObjectREFR_DestroyInventoryList {
struct InventoryEventSource;
struct InventoryEventSink
{
    const void* vtable;
};

struct ReferencePosition
{
    float x;
    float y;
    float z;
};

class TESFileArray;
struct TESObjectREFR
{
    const void* formVtable;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formRuntimeData;
    const void* handleVtable;
    uint32_t handleReferences;
    const void* inactiveGraphEventVtable;
    const void* animationEventVtable;
    InventoryEventSink inventoryEvents;
    const void* animationGraphManagerVtable;
    const void* keywordFormVtable;
    const void* actorValueOwnerVtable;
    const void* actorValueEventSourceVtable;
    void* baseObject;
    ReferencePosition rotation;
    ReferencePosition position;
    void* parentCell;
    void* loadedData;
    void* extraData;
    uint64_t referenceStorageA0;
    uint64_t referenceStorageA8;
    uint64_t referenceStorageB0;
    uint64_t referenceStorageB8;
    uint64_t referenceStorageC0;
    uint64_t referenceStorageC8;
    uint64_t referenceStorageD0;
    uint64_t referenceStorageD8;
    uint64_t referenceStorageE0;
    uint64_t referenceStorageE8;
    uint64_t referenceStorageF0;
    InventoryEventSource* inventoryEventSource;

    void DestroyInventoryList();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTEventSource_BGSInventoryListEvent_Event_UnregisterSink(InventoryEventSource* inventoryEventSource, InventoryEventSink* sink);
void BGSInventoryList_dtor(InventoryEventSource* inventoryEventSource);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void DestroyInventoryEventSource(InventoryEventSource* inventoryEventSource)
{
    if (inventoryEventSource)
    {
        BGSInventoryList_dtor(inventoryEventSource);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, inventoryEventSource, false);
    }
}

void TESObjectREFR::DestroyInventoryList()
{
    if (inventoryEventSource)
    {
        BSTEventSource_BGSInventoryListEvent_Event_UnregisterSink(inventoryEventSource, &inventoryEvents);
        DestroyInventoryEventSource(inventoryEventSource);
        inventoryEventSource = 0;
    }
}
}   // namespace ns_TESObjectREFR_DestroyInventoryList

// @f4 0x14040a4c0  shared/tesforms/world/TESObjectREFR.cpp:15074
namespace ns_TESObjectREFR_UpdateMultiBoundPrimitive {
struct TESObjectREFR;
struct BGSPrimitive;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct NiRefObject;
struct Object8;
struct NiMatrix3;

struct TESObjectREFR
{
    uint8_t pad0[0xc0];
    unsigned char mc0;
    uint8_t padc1[0xf];
    int data_Location_x;
    int data_Location_y;
    int data_Location_z;
    uint8_t paddc[0x24];
    ExtraDataList* spExtraList_pPtr;
    void UpdateMultiBoundPrimitive();
};

struct BGSPrimitive
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual Object3* vf4(void*);
    int eType;
};

struct __declspec(align(16)) NiPoint4
{
    float m0;
    float v_y;
    float v_z;
    float v_w;
    void Set(float a, float b, float c, float d) { m0 = a; v_y = b; v_z = c; v_w = d; }
    NiPoint4& operator=(const NiPoint4& other) { Set(other.m0, other.v_y, other.v_z, other.v_w); return *this; }
};

struct NiMatrix3
{
    NiPoint4 mRow[3];
};

struct Object3Base { virtual void vf0(); };
struct Object3 : Object3Base
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual int vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void* vf48(void*);
    int m8;
    uint8_t padc[0x34];
    NiMatrix3 m40; // +0x40
};

struct Object4
{
    int m0;
    float m4;
    float m8;
    float mc;
    int m10;
    float m14;
    float m18;
    float m1c;
    int m20;
    float m24;
    float m28;
    float m2c;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
    uint8_t padc[0xc];
    NiRefObject* m18;
};

struct Object6
{
    uint8_t pad0[0x8];
    int m8;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* vf1();
    int m_uiRefCount;
};

struct Object8
{
    uint8_t pad0[0x10];
    int m10;
    int m14;
    int m18;
    uint8_t pad1c[0x4];
    int m20;
    float m24;
    float m28;
    float m2c;
    int m30;
    float m34;
    float m38;
    float m3c;
    int m40;
    float m44;
    float m48;
    float m4c;
    uint8_t pad50[0x4];
    unsigned char m54;
};

extern "C" void* operator_new(int);
extern "C" Object5* ExtraDataList_GetMultiBound(void*);
extern "C" void* ExtraDataList_SetMultiBound(void*, void*);
extern "C" Object8* ExtraDataList_GetOcclusionShape(void*);
extern "C" BGSPrimitive* ExtraDataList_GetPrimitive(void*);
extern "C" NiMatrix3* TESObjectREFR_GetOrientation(void*, void*);
extern "C" Object6* BSMultiBound_ctor(void*);

void TESObjectREFR::UpdateMultiBoundPrimitive()
{
    NiMatrix3 rot;
    NiMatrix3 rot2;
    BGSPrimitive* primitive = ExtraDataList_GetPrimitive(spExtraList_pPtr);
    Object5* multibound = (Object5*)primitive;
    if (primitive != 0)
    {
        Object5* result = ExtraDataList_GetMultiBound(spExtraList_pPtr);
        Object5* value30 = (Object5*)primitive;
        if (result != 0 && primitive->eType != 2)
        {
            ExtraDataList_SetMultiBound(spExtraList_pPtr, 0);
            Object3* shape = primitive->vf4((uint8_t*)this + 0xc0);
            shape->vf48((uint8_t*)this + 0xd0);
            int kind = shape->vf40();
            if (kind == 2)
            {
                NiMatrix3& orientation = *TESObjectREFR_GetOrientation(this, &rot);
                shape->m40 = orientation;
            }
            Object5* newMultiBound = ExtraDataList_GetMultiBound(spExtraList_pPtr);
            Object5* value26;
            if (newMultiBound != 0)
            {
                _InterlockedIncrement((long*)&newMultiBound->m8);
                value26 = newMultiBound;
            }
            else
            {
                void* memory = operator_new(0x20);
                if (memory != 0)
                {
                    Object6* created = BSMultiBound_ctor(memory);
                    if (created != 0)
                    {
                        _InterlockedIncrement((long*)&created->m8);
                        newMultiBound = (Object5*)created;
                    }
                }
                ExtraDataList_SetMultiBound(spExtraList_pPtr, newMultiBound);
                value26 = newMultiBound;
            }
            if ((void*)value26->m18 != shape)
            {
                NiRefObject* oldShape = value26->m18;
                _InterlockedIncrement((long*)&shape->m8);
                value26->m18 = (NiRefObject*)shape;
                if (oldShape != 0)
                {
                    long oldCount = _InterlockedDecrement((long*)&oldShape->m_uiRefCount);
                    if (oldCount == 0)
                    {
                        oldShape->vf1();
                    }
                }
            }
            long newCount = _InterlockedDecrement((long*)&value26->m8);
            if (newCount == 0)
            {
                value26->vf1();
            }
            value30 = value26;
        }
        multibound = value30;
    }
    Object8* occlusion = ExtraDataList_GetOcclusionShape(spExtraList_pPtr);
    if (occlusion != 0)
    {
        occlusion->m10 = data_Location_x;
        occlusion->m14 = data_Location_y;
        occlusion->m18 = data_Location_z;
        (&occlusion->m54)[0] = 1;
        NiMatrix3& orientation2 = *TESObjectREFR_GetOrientation(this, &rot2);
        *(NiMatrix3*)&occlusion->m20 = orientation2;
        (&occlusion->m54)[0] = 1;
    }
}
}   // namespace ns_TESObjectREFR_UpdateMultiBoundPrimitive

// @f4 0x14040b440  shared/tesforms/world/TESObjectREFR.cpp:1256
namespace ns_TESObjectREFR_GetIsOfType {
struct TESObjectREFR;

struct TESObjectREFR
{
	char pad00[0xe0];
	unsigned __int64 data_pObjectReference;
	char pade8[0x18];
	unsigned __int64 spExtraList;
    unsigned char GetIsOfType(unsigned __int64 auiArg1);
};

unsigned __int64 ExtraDataList_GetLevCreaOriginalBase(unsigned __int64);
unsigned __int64 ExtraDataList_GetLevCreaTemplate(unsigned __int64, unsigned int);

unsigned char TESObjectREFR::GetIsOfType(unsigned __int64 apObj)
{
	unsigned __int64 u1002 = ExtraDataList_GetLevCreaOriginalBase(spExtraList);
	unsigned __int64 v0 = u1002;
	unsigned __int64 levCreaTemplate = ExtraDataList_GetLevCreaTemplate(spExtraList, 0);
	unsigned __int64 v1 = levCreaTemplate;
	if (data_pObjectReference != apObj)
	{
	if (v0 != apObj)
	{
	if (v1 != apObj)
	{
	return 0;
	}
	}
	}
	return 1;
}
}   // namespace ns_TESObjectREFR_GetIsOfType

// @f4 0x14040b4b0  shared/tesforms/world/TESObjectREFR.cpp:1268
namespace ns_TESObjectREFR_SetAltered {
struct TESObjectCELL
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148(uint8_t value);
};

struct TESObjectREFR
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460();
    virtual void unk468();
    virtual void unk470();
    virtual void unk478();
    virtual void unk480();
    virtual void unk488();
    virtual void unk490();
    virtual void unk498();
    virtual void unk4a0();
    virtual void unk4a8();
    virtual void unk4b0();
    virtual void unk4b8();
    virtual void unk4c0();
    virtual void unk4c8();
    virtual void unk4d0();
    virtual void unk4d8();
    virtual void unk4e0();
    virtual void unk4e8();
    virtual void unk4f0();
    virtual void unk4f8();
    virtual void unk500();
    virtual void unk508();
    virtual void unk510();
    virtual void unk518();
    virtual void unk520();
    virtual void unk528();
    virtual void unk530();
    virtual void unk538();
    virtual void unk540();
    virtual void unk548();
    virtual void unk550();
    virtual void unk558();
    virtual void unk560();
    virtual void unk568();
    virtual void unk570();
    virtual void unk578();
    virtual void unk580();
    virtual void unk588();
    virtual void unk590();
    virtual void unk598();
    virtual void unk5a0();
    virtual void unk5a8();
    virtual void unk5b0();
    virtual void unk5b8();
    virtual void unk5c0();
    virtual void unk5c8();
    virtual void unk5d0();
    virtual void unk5d8();
    virtual void unk5e0();
    virtual void unk5e8();
    virtual TESObjectCELL* unk5f0();

    uint64_t SourceFiles;
    uint32_t iFormFlags;
};

void TESForm_SetAltered(TESObjectREFR* self, uint8_t flag);

void TESObjectREFR_SetAltered(TESObjectREFR* self, bool altered)
{
    uint8_t bit = static_cast<uint8_t>(self->iFormFlags >> 14);
    if ((bit & 1) == 0 && altered != 0) {
        TESObjectCELL* child = self->unk5f0();
        if (child != 0) {
            child->unk148(1);
        }
    }
    TESForm_SetAltered(self, altered);
}
}   // namespace ns_TESObjectREFR_SetAltered

// @f4 0x14040b510  shared/tesforms/world/TESObjectREFR.cpp:1283
namespace ns_TESObjectREFR_GetFormEditorID {
extern const char str_empty[]; // ""

struct TESObjectREFR_GetFormEditorID_Manager
{
    uint8_t unk0000[0x100d];
    bool    disabled; // 0x100d
};

extern TESObjectREFR_GetFormEditorID_Manager* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// A form with a name (GetFullName is virtual 0x1d0).
class TESBoundObject
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void        Unk039();
    virtual const char* GetFullName(); // 0x1d0
};

TESBoundObject* ExtraDataList_GetLevCreaOriginalBase(void* baseForm); // the base form as a named form

// Reasoned: a reference; virtual 0x1c8 reports whether it is deleted/disabled.
class ExtraDataList;
class TESObjectREFR
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual int32_t     IsUnavailable(); // 0x1c8

    const char* TESObjectREFR_GetFormEditorID();

    uint8_t              unk08[0xd8];
    TESBoundObject* extraName; // 0xe0
    uint8_t              unkE8[0x18];
    ExtraDataList*                spExtraList;  // 0x100
};

// The display name: the reference's own name, or its base form's, or "".
const char* TESObjectREFR::TESObjectREFR_GetFormEditorID()
{
    if (IsUnavailable() == 0 && extraName && BSTSingletonSDMBase_pinstanceS_TESDataHandler && !BSTSingletonSDMBase_pinstanceS_TESDataHandler->disabled)
    {
        const char* name = extraName->GetFullName();
        if (!name || !*name)
        {
            TESBoundObject* base = ExtraDataList_GetLevCreaOriginalBase(spExtraList);
            if (base)
                name = base->GetFullName();
        }
        return name;
    }
    return str_empty;
}
}   // namespace ns_TESObjectREFR_GetFormEditorID

// @f4 0x14040b5b0  shared/tesforms/world/TESObjectREFR.cpp:1425
namespace ns_TESObjectREFR_GetFormDetailedString {
// src: PC_PDB_2019 0x14040b5b0
// TESObjectREFR::GetFormDetailedString: "<type> Form '<editor id>' (<form id>) to <base> in Cell <cell>".

extern FORM_ENUM_STRING formEnumString[];
extern const char str_empty[];   // ""

// src: PC_PDB_2019 (TESForm vtable slot 26 is GetFormDetailedString, slot 58 GetFormEditorID)
class TESFileArray;
class TESForm
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual const char* GetFormEditorID() const;

    TESFileArray* pSourceFiles;             // 08
    unsigned int iFormFlags;        // 10
    unsigned int iFormID;           // 14
    unsigned short sInGameFormFlags; // 18
    unsigned char cFormType;        // 1a
};

// src: PC_PDB_2019 (TESObjectCELL, fields this function uses)
class TESObjectCELL : public TESForm
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }

    char cellBases[0x40 - 0x20];    // 20 TESFullName
    unsigned char cCellFlags;       // 40
    char cellData[0xc8 - 0x41];     // 41
    TESForm* pWorldSpace;           // c8
};

// src: PC_PDB_2019 (OBJ_REFR, only the base object is used)
struct OBJ_REFR
{
    float fAngle[4];                // 00
    float fLocation[4];             // 10
    TESForm* pObjectReference;      // 20
};

// src: PC_PDB_2019 (TESObjectREFR: TESForm at 0, then BSHandleRefObject, event sinks and interfaces)
class TESObjectREFR : public TESForm
{
public:
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    // slot 190: the cell this reference is saved in (reasoned name)
    virtual TESObjectCELL* GetSaveParentCell() const;

    virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;

    char refBases[0xb8 - 0x20];     // 20 BSHandleRefObject, event sinks, interfaces
    TESObjectCELL* pParentCell;     // b8
    OBJ_REFR data;                  // c0
};

// src: PC_PDB_2019 0x1400431d0
int FormatTextBuffer(char* apDest, size_t auiSize, const char* apFormat, ...);

// src: PC_PDB_2019 0x14040b5b0
void TESObjectREFR::GetFormDetailedString(char* apDest, unsigned int auiSize) const
{
    char pbasestring[260];
    pbasestring[0] = 0;
    TESForm* pBase = data.pObjectReference;
    if (pBase)
    {
        unsigned int uiFormID = pBase->iFormID;
        const char* pTypeName = formEnumString[pBase->cFormType].pFormString;
        FormatTextBuffer(pbasestring, 260, " to %s form '%s' (%08X)", pTypeName, pBase->GetFormEditorID(), uiFormID);
    }

    char pworldstring[260];
    pworldstring[0] = 0;
    TESObjectCELL* pCell = pParentCell ? pParentCell : GetSaveParentCell();
    if (pCell && !pCell->IsInterior() && pCell->pWorldSpace)
    {
        TESForm* pWorld = pCell->pWorldSpace;
        unsigned int uiWorldID = pWorld->iFormID;
        FormatTextBuffer(pworldstring, 260, " in WorldSpace '%s' (%08X)", pWorld->GetFormEditorID(), uiWorldID);
    }

    char cellString[512];
    cellString[0] = 0;
    if (pParentCell)
    {
        pParentCell->GetFormDetailedString(cellString, 512);
    }

    FormatTextBuffer(apDest, auiSize, "%s Form '%s' (%08X)%s in Cell %s", formEnumString[cFormType].pFormString,
                     str_empty, iFormID, pbasestring, cellString);
}
}   // namespace ns_TESObjectREFR_GetFormDetailedString

// @f4 0x14040b730  shared/tesforms/world/TESObjectREFR.cpp:1307
namespace ns_TESObjectREFR_SetTextData {
extern "C" {
    void ExtraDataList_SetTextData(void* param1);
}

class ExtraDataList;
struct TESObjectREFR {
    void* vtable;
    uint64_t SourceFiles;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t pParentCell;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t data_pObjectReference;
    uint64_t unk_field_29;
    uint64_t pLoadedData;
    uint16_t unk_field_31;
    ExtraDataList* spExtraList;
    void SetTextData();
};

void TESObjectREFR::SetTextData() {
    void* arg_rcx = spExtraList;
    ExtraDataList_SetTextData(arg_rcx);

    void* vtable = this->vtable;
    int32_t arg_edx = 0x80000000;

    typedef void (*VirtualFuncPtr)(TESObjectREFR*, int32_t);
    const void** vtable_ptr = static_cast<const void**>(vtable);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);
    func(this, arg_edx);
}
}   // namespace ns_TESObjectREFR_SetTextData

// @f4 0x14040baa0  shared/tesforms/world/TESObjectREFR.cpp:1388
namespace ns_TESObjectREFR_HasDisplayFullName {
// A lock taken and released through the two routines.
struct BSReadWriteLock {
    void BSReadWriteLock_LockForRead() throw();
    void BSReadWriteLock_UnlockRead() throw();
};

// Holds a lock for the length of a scope.
struct DataLockGuard {
    DataLockGuard(BSReadWriteLock& target) throw() : lock(&target) { lock->BSReadWriteLock_LockForRead(); }
    ~DataLockGuard() throw()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

struct BaseExtraList {
    bool BaseExtraList_HasExtra(uint8_t type) const throw();
};

// The extra data attached to a reference, guarded by its lock.
struct ExtraDataList {
    // Whether the list has data of the given type.
    bool HasType(uint8_t type) throw()
    {
        DataLockGuard guard(lock);
        return table.BaseExtraList_HasExtra(type);
    }

    uint64_t unk00;
    BaseExtraList table;
    uint8_t unk09;
    uint16_t unk0A;
    uint32_t unk0C;
    uint64_t ExtraData_ppTail;
    uint64_t ExtraData_pFlags;
    BSReadWriteLock lock;
};

struct BaseForm;
const char* TESFullName_GetFullName_TESForm(BaseForm* form) throw();

struct TESObjectREFR {
    bool TESObjectREFR_HasDisplayFullName();

    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    BaseForm* data_pObjectReference;
    uint64_t unkE8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    ExtraDataList* extraList;
};

// Whether the reference has extra data of type 0x99 or, failing that, its base form has a non-empty text.
bool TESObjectREFR::TESObjectREFR_HasDisplayFullName()
{
    if (!extraList->HasType(0x99)) {
        const char* text = TESFullName_GetFullName_TESForm(data_pObjectReference);
        if (!text || *text == 0) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_TESObjectREFR_HasDisplayFullName

// @f4 0x14040bbf0  shared/tesforms/world/TESObjectREFR.cpp:23450
namespace ns_TESObjectREFR_IsAshPile {
class BGSKeyword;
extern BGSKeyword* IsAshPile_DO_pForm;

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const void* apInstanceData) const;
};


class TESForm;

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static const BGSKeywordForm* GetFormAsKeywordFormConst(const TESForm* apForm);
};

class TESForm
{
public:
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v05();
    virtual void v06();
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
    virtual bool IsBoundObject() const;
    virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void* AsReference() const;
};

class TESObjectREFR : public TESForm
{
public:
    static bool IsAshPile(const TESForm& arForm);

    char pad8[0xe0 - 8];
    TESForm* pBaseObject;
};

// src: PC_PDB_2019 0x14040bbf0
bool TESObjectREFR::IsAshPile(const TESForm& arForm)
{
    const BGSKeywordForm* pKeywords;
    if (arForm.AsReference())
        pKeywords = BGSKeywordForm::GetFormAsKeywordFormConst(static_cast<const TESObjectREFR*>(&arForm)->pBaseObject);
    else if (arForm.IsBoundObject())
        pKeywords = BGSKeywordForm::GetFormAsKeywordFormConst(&arForm);
    else
        return false;
    if (!pKeywords)
        return false;
    return pKeywords->HasKeyword(IsAshPile_DO_pForm, 0);
}
}   // namespace ns_TESObjectREFR_IsAshPile

// @f4 0x14040bc60  shared/tesforms/world/TESObjectREFR.cpp:1417
namespace ns_TESObjectREFR_GetBaseFullName {
// TESObjectREFR_GetBaseFullName: passes the call on to the object held at +0xE0.
// src: reasoned (name unknown)
struct TESBoundObject {
    uint64_t unk00;  // 00

    void TESFullName_GetFullName_TESForm();
};

struct TESObjectREFR {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t mLock;  // 60
    uint64_t pSinksA_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pPendingRegistersA_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t pPendingUnregistersA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    TESBoundObject* inner;  // E0

    void TESObjectREFR_GetBaseFullName();
};

void TESObjectREFR::TESObjectREFR_GetBaseFullName()
{
    inner->TESFullName_GetFullName_TESForm();
}
}   // namespace ns_TESObjectREFR_GetBaseFullName

// @f4 0x14040bc80  shared/tesforms/world/TESObjectREFR.cpp:11669
extern void *ExtraDataList_GetLevCreaOriginalBase(void *extraData);
// src: reasoned — resolves extra data first and falls back to the base
// reference field.
void *ResolveExtraOrBaseReferenceData(const void *reference) {
  const uint8_t *data = static_cast<const uint8_t *>(reference);
  void *result = ExtraDataList_GetLevCreaOriginalBase(*reinterpret_cast<void *const *>(data + 0x100));
  if (!result)
    result = *reinterpret_cast<void *const *>(data + 0xE0);
  return result;
}

// @f4 0x14040bcb0  shared/tesforms/world/TESObjectREFR.cpp:11677
namespace ns_TESObjectREFR_GetWorldLocation {
// src: reasoned (stand-in layout)
class TESForm { public: char pad[0x40]; };
class TESObjectCELL : public TESForm { public: char pad2[0x88]; TESForm* pWorld;
    TESForm* GetWorldSpace() { if (*(uint8_t*)((char*)this + 0x40) & 1) return 0; return pWorld; } };
class ExtraDataList { public: TESObjectCELL* GetPersistentCell() const; };
class BGSWorldLocation { public: float x, y, z; TESForm* pSpace; };
class TESObjectREFR {
public:
    char pad[0xb8];
    TESObjectCELL* pParentCell;
    char pad2[0x10];
    float px, py, pz;
    char pad3[0x24];
    ExtraDataList* spExtraList;
    BGSWorldLocation GetWorldLocation() const;
};
static_assert(sizeof(TESForm) == 0x40, "");

// src: PC_PDB_2019 0x14040bcb0
BGSWorldLocation TESObjectREFR::GetWorldLocation() const {
    TESForm* space;
    TESObjectCELL* cell = pParentCell;
    if (cell) {
        space = cell->GetWorldSpace();
        if (!space) space = cell;
    } else {
        TESObjectCELL* pc = spExtraList->GetPersistentCell();
        space = pc ? pc->GetWorldSpace() : 0;
    }
    BGSWorldLocation r;
    r.x = px; r.y = py; r.z = pz; r.pSpace = space;
    return r;
}
}   // namespace ns_TESObjectREFR_GetWorldLocation

// @f4 0x14040bd40  shared/tesforms/world/TESObjectREFR.cpp:11685
namespace ns_TESObjectREFR_SetObjectReference {
// Sets the reference's base object, then marks the reference destructible or not as the object is.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESBoundObject)
class TESBoundObject;

bool BGSDestructibleObjectForm_IsDestructible(TESBoundObject* object);   // whether an object is destructible

// src: RTTI (TESObjectREFR); data.objectReference after CommonLibF4 TESObjectREFRs.h (OBJ_REFR at +0xC0)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    void SetObjectReference(TESBoundObject* object);
    void TESForm_SetDestructible(bool destructible);   // marks the reference destructible or not

    unsigned char unknown008[0xD8];
    TESBoundObject* objectReference;   // 0E0 (data.objectReference)
};

void TESObjectREFR::SetObjectReference(TESBoundObject* apObject)
{
    objectReference = apObject;
    TESForm_SetDestructible(BGSDestructibleObjectForm_IsDestructible(apObject));
}
}   // namespace ns_TESObjectREFR_SetObjectReference

// @f4 0x14040c190  shared/tesforms/world/TESObjectREFR.cpp:11826
namespace ns_TESObjectREFR_SetLocationOnReferenceZ {
class TESObjectREFR;
extern "C" void TESObjectREFR_SetLocationOnReference(void* self, float* vec);

extern "C" void TESObjectREFR_SetLocationOnReferenceZ(TESObjectREFR* self, float afZ)
{
    float* p = reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 0xD0);
    float loc[3];
    loc[0] = p[0];
    loc[1] = p[1];
    loc[2] = afZ;
    TESObjectREFR_SetLocationOnReference(self, loc);
}
}   // namespace ns_TESObjectREFR_SetLocationOnReferenceZ

// @f4 0x14040c1d0  shared/tesforms/world/TESObjectREFR.cpp:11835
namespace ns_TESObjectREFR_SetLocationOnReferenceX {
extern "C" void TESObjectREFR_SetLocationOnReference(void* self, void* vec);

struct TESObjectREFR {
    uint8_t unk00[0xd0];
    float data_Location_x;
    float data_Location_y;
    float data_Location_z;
};

extern "C" void TESObjectREFR_SetLocationOnReferenceX(TESObjectREFR* self, float afX)
{
    self->data_Location_x = afX;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    float y = self->data_Location_y;
    float z = self->data_Location_z;
    float loc[4];
    loc[1] = y;
    loc[2] = z;
    loc[0] = afX;
    TESObjectREFR_SetLocationOnReference(self, loc);
}
}   // namespace ns_TESObjectREFR_SetLocationOnReferenceX

// @f4 0x14040c220  shared/tesforms/world/TESObjectREFR.cpp:11845
namespace ns_TESObjectREFR_SetLocationOnReferenceY {
struct NiPoint3
{
    volatile float x;
    volatile float y;
    volatile float z;
};

struct OBJ_REFR
{
    uint8_t pad0[0x10];
    NiPoint3 loc;
};

struct TESObjectREFR
{
    uint8_t pad0[0xc0];
    OBJ_REFR data;
    void SetLocationOnReferenceY(float afY);
};

extern "C" void TESObjectREFR_SetLocationOnReference(TESObjectREFR*, const NiPoint3&);

void TESObjectREFR::SetLocationOnReferenceY(float afY)
{
    data.loc.y = afY;
    float xValue = data.loc.x;
    float zValue = data.loc.z;
    NiPoint3 loc;
    loc.x = xValue;
    loc.z = zValue;
    loc.y = afY;
    TESObjectREFR_SetLocationOnReference(this, loc);
}
}   // namespace ns_TESObjectREFR_SetLocationOnReferenceY

// @f4 0x14040c4c0  shared/tesforms/world/TESObjectREFR.cpp:14013
namespace ns_TESObjectREFR_MoveHavok {
void bhkNPCollisionObject_ResetSim(void* object, uint8_t value);

struct TESObjectREFR
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void* unknown460();
};

void TESObjectREFR_MoveHavok(TESObjectREFR* object, bool abForceRec)
{
    void* result = object->unknown460();
    bhkNPCollisionObject_ResetSim(result, abForceRec);
}
}   // namespace ns_TESObjectREFR_MoveHavok

// @f4 0x14040c5f0  shared/tesforms/world/TESObjectREFR.cpp:16389
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESObjectREFR_ApplyMovementDelta {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    explicit NiPoint3A(DirectX::FXMVECTOR value) { _mm_store_ps(&x, value); }
    operator DirectX::XMVECTOR() const { return _mm_load_ps(&x); }

};


class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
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
    void SetAngleOnReferenceZ(float);
    void SetLocationOnReference(const NiPoint3&);
    virtual void ApplyMovementDelta(float, const NiPoint3A&, const NiPoint3&);

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

// src: DirectXMath (XMMatrixRotationZ, the SSE form of the Windows 8.0 SDK; g_XMNegateX and g_XMIdentityR2
// are spelled out as literals so this file defines them nowhere)
inline DirectX::XMMATRIX RotationZ(float Angle)
{
    float SinAngle;
    float CosAngle;
    DirectX::XMScalarSinCos(&SinAngle, &CosAngle, Angle);

    DirectX::XMVECTOR vSin = _mm_set_ss(SinAngle);
    DirectX::XMVECTOR vCos = _mm_set_ss(CosAngle);
    // x = cos,y = sin,z = 0, w = 0
    vCos = _mm_unpacklo_ps(vCos, vSin);
    DirectX::XMMATRIX M;
    M.r[0] = vCos;
    // x = sin,y = cos,z = 0, w = 0
    vCos = XM_PERMUTE_PS(vCos, _MM_SHUFFLE(3, 2, 0, 1));
    // x = cos,y = -sin,z = 0, w = 0
    vCos = _mm_mul_ps(vCos, _mm_set_ps(1.0f, 1.0f, 1.0f, -1.0f));
    M.r[1] = vCos;
    M.r[2] = _mm_set_ps(0.0f, 1.0f, 0.0f, 0.0f);
    return M;
}

// src: PC_PDB_2019 0x14040c5f0
void TESObjectREFR::ApplyMovementDelta(float afTimeDelta, const NiPoint3A& arDelta, const NiPoint3& arAngleDelta)
{
    using namespace DirectX;
    const float angle = data.Angle.z + arAngleDelta.z;
    SetAngleOnReferenceZ(angle);
    const XMMATRIX rotation = RotationZ(-angle);
    const XMVECTOR x = XMVectorSplatX(arDelta) * rotation.r[0];
    const XMVECTOR y = XMVectorSplatY(arDelta) * rotation.r[1];
    const XMVECTOR z = XMVectorSplatZ(arDelta) * rotation.r[2];
    const NiPoint3A rotated((x + y) + z);
    const NiPoint3A newPos(XMVectorAdd(data.Location, rotated));
    SetLocationOnReference(newPos);
}
}   // namespace ns_TESObjectREFR_ApplyMovementDelta
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14040c6d0  shared/tesforms/world/TESObjectREFR.cpp:23439
namespace ns_TESObjectREFR_IsActivationBlocked {
class BGSKeyword;
class TBO_InstanceData;
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};
enum EXTRA_FLAGS_ENUM { kBlockActivation = 1 };
class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
    bool GetExtraFlag(EXTRA_FLAGS_ENUM) const;
};
extern "C" BGSKeyword* ActivationBlockedKeywordObject_pForm;
class TESObjectREFR {
public:
    const IKeywordFormBase& KeywordForm() const { return *reinterpret_cast<const IKeywordFormBase*>(reinterpret_cast<const char*>(this) + 0x50); }
    const ExtraDataList* ExtraData() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
    bool IsActivationBlocked() const;
};

// src: PC_PDB_2019 0x14040c6d0
bool TESObjectREFR::IsActivationBlocked() const
{
    const BGSKeyword* keyword = ActivationBlockedKeywordObject_pForm;
    bool blockedByKeyword;
    if (keyword) {
        const TBO_InstanceData* instance = ExtraData()->GetInstanceData();
        blockedByKeyword = KeywordForm().HasKeyword(keyword, instance);
    } else {
        blockedByKeyword = false;
    }
    return ExtraData()->GetExtraFlag(kBlockActivation) || blockedByKeyword;
}
}   // namespace ns_TESObjectREFR_IsActivationBlocked

// @f4 0x14040ec60  shared/tesforms/world/TESObjectREFR.cpp:6171
namespace ns_TESObjectREFR_GetRefRespawns {
// False when TESForm_IsCreated holds; otherwise asks the base object (+0xe0) by its form type: type 0x1f answers with
// bit 1 of its byte at +0x149, type 0x2d with bit 3 of +0x70, anything else is true unless bit 30 of this
// reference's flags (+0x10) is set. Real names unknown.

struct BaseObject
{
    uint32_t GetFormType() const { return formType; }
    bool IsFlag70Bit3() const { return (flags70 >> 3) & 1; }
    bool IsFlag149Bit1() const { return ((uint32_t)flags149 >> 1) & 1; }

    char unk000[0x1a];
    uint8_t formType;     // 1a
    char unk01b[0x70 - 0x1b];
    uint32_t flags70;     // 70
    char unk074[0x149 - 0x74];
    int8_t flags149;      // 149
};

struct TESObjectREFR
{
    bool TESObjectREFR_GetRefRespawns();
    bool TESForm_IsCreated();
    bool IsFlagBit30() const { return (iFormFlags >> 30) & 1; }

    char unk000[0x10];
    uint32_t iFormFlags;          // 10
    char unk014[0xe0 - 0x14];
    BaseObject* data_pObjectReference;   // e0
};

bool TESObjectREFR::TESObjectREFR_GetRefRespawns()
{
    if (!TESForm_IsCreated()) {
        BaseObject* object = data_pObjectReference;
        bool result;
        switch (object->GetFormType()) {
        case 0x1f:
            result = object->IsFlag149Bit1();
            break;
        case 0x2d:
            result = object->IsFlag70Bit3();
            break;
        default:
            result = !IsFlagBit30();
            break;
        }
        return result;
    }
    return false;
}
}   // namespace ns_TESObjectREFR_GetRefRespawns

// @f4 0x14040ee00  shared/tesforms/world/TESObjectREFR.cpp:9359
namespace ns_TESObjectREFR_MarkAsDeleted {
struct Vtbl {
    uint8_t unk00[0x140];
    void (__fastcall *fn140)(void* self, bool flag);
    void (__fastcall *fn148)(void* self, bool flag);
    uint8_t unk150[0x440 - 0x150];
    void (__fastcall *fn440)(void* self, int a, bool b);
};

struct TESObjectREFR {
    Vtbl* vtable;
};

extern "C" void TESObjectREFR_MarkAsDeleted(TESObjectREFR* self)
{
    self->vtable->fn140(self, true);
    self->vtable->fn148(self, true);
    self->vtable->fn440(self, 0, true);
}
}   // namespace ns_TESObjectREFR_MarkAsDeleted

// @f4 0x14040ee40  shared/tesforms/world/TESObjectREFR.cpp:20569
namespace ns_TESObjectREFR_IsMarker {
// Answers a yes/no question.  src: reasoned name
struct TESBoundObject {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual void Unknown58();
    virtual void Unknown59();
    virtual void Unknown60();
    virtual void Unknown61();
    virtual void Unknown62();
    virtual void Unknown63();
    virtual void Unknown64();
    virtual void Unknown65();
    virtual void Unknown66();
    virtual void Unknown67();
    virtual void Unknown68();
    virtual void Unknown69();
    virtual void Unknown70();
    virtual void Unknown71();
    virtual void Unknown72();
    virtual void Unknown73();
    virtual void Unknown74();
    virtual void Unknown75();
    virtual void Unknown76();
    virtual void Unknown77();
    virtual void Unknown78();
    virtual void Unknown79();
    virtual bool Check() = 0;  // vtable +0x280
};

// An object with an optional part at +0xe0.  src: reasoned name
struct TESObjectREFR {
    char unknown000[0xe0];
    TESBoundObject* part;

    bool TESObjectREFR_IsMarker() const;
};

// True when there is a part and it says yes.
bool TESObjectREFR::TESObjectREFR_IsMarker() const
{
    return part && part->Check();
}
}   // namespace ns_TESObjectREFR_IsMarker

// @f4 0x14040ee80  shared/tesforms/world/TESObjectREFR.cpp:16424
namespace ns_TESObjectREFR_IsHazard {
struct FormTypeData {
    char pad00[0x1a];
    uint8_t formType;
};

struct ContainerObject {
    char pad00[0xe0];
    FormTypeData* pFormTypeData;
};

void* TESObjectREFR_IsHazard(ContainerObject* pContainer) {
    FormTypeData* pFormTypeData = pContainer->pFormTypeData;
    void* result = 0;
    if (pFormTypeData != NULL) {
        if (pFormTypeData->formType == 0x34)
            result = pContainer;
    }
    return result;
}
}   // namespace ns_TESObjectREFR_IsHazard

// @f4 0x14040eea0  shared/tesforms/world/TESObjectREFR.cpp:16435
namespace ns_TESObjectREFR_IsHazard_2 {
struct FormTypeData {
    char pad00[0x1a];
    uint8_t formType;
};

struct ContainerObject {
    char pad00[0xe0];
    FormTypeData* pFormTypeData;
};

void* TESObjectREFR_IsHazard_2(ContainerObject* pContainer) {
    FormTypeData* pFormTypeData = pContainer->pFormTypeData;
    void* result = 0;
    if (pFormTypeData != NULL) {
        if (pFormTypeData->formType == 0x34)
            result = pContainer;
    }
    return result;
}
}   // namespace ns_TESObjectREFR_IsHazard_2

// @f4 0x14040eec0  shared/tesforms/world/TESObjectREFR.cpp:16419
class TESObjectREFR;

bool TESObjectREFR_OnAddCellPerformQueueReference(const TESObjectREFR*)
{
    return true;
}

// @f4 0x14040eed0  shared/tesforms/world/TESObjectREFR.cpp:15683
namespace ns_TESObjectREFR_SaveGameTest {
class TESObjectREFR;
void* TESObjectREFR_GetLock(void*);
void TESObjectREFR_UnLock(void*);

void TESObjectREFR_SaveGameTest(TESObjectREFR* object)
{
    if (TESObjectREFR_GetLock(object) != 0) {
        TESObjectREFR_UnLock(object);
    }
}
}   // namespace ns_TESObjectREFR_SaveGameTest

// @f4 0x14040eff0  shared/tesforms/world/TESObjectREFR.cpp:11916
namespace ns_TESObjectREFR_GetCurrentLocation {
// The location a reference is in: the player's current location for the player; otherwise the location of its
// parent cell, or, for an exterior cell found through slot BE, the world space's location at the reference's
// position, or else the location its extra data holds.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4 (TESObjectREFRs.h, TESForms.h,
// PlayerCharacter.h); virtual slots CommonLibF4 does not name here are named by their offsets.
class TESWorldSpace;   // src: RTTI

// src: CommonLibF4 NiPoint3.h (a NiPoint3 aligned to 16 bytes)
struct __declspec(align(16)) NiPoint3A : NiPoint3
{
};

class TESBoundObject;   // src: RTTI

// src: CommonLibF4 TESObjectREFRs.h
struct OBJ_REFR
{
    NiPoint3A angle;                   // 00
    NiPoint3A location;                // 10
    TESBoundObject* objectReference;   // 20
};

// src: RTTI (TESObjectCELL); fields after CommonLibF4 TESForms.h
class TESObjectCELL
{
public:
    uint8_t unknown000[0x40];
    uint16_t cellFlags;          // 40 (bit 0: interior)
    uint8_t unknown042[0x86];
    TESWorldSpace* worldSpace;   // C8
};

// src: RTTI (PlayerCharacter); currentLocation after CommonLibF4 PlayerCharacter.h
class PlayerCharacter
{
public:
    uint8_t unknown000[0xCC8];
    BGSLocation* currentLocation;   // CC8
};

// PlayerCharacter::singleton (src: CommonLibF4 PlayerCharacter.h id 303410; F4SE 0.6.23 g_player)
extern PlayerCharacter* pPlayer_2;

// src: RTTI (TESObjectREFR); fields and slot BE after CommonLibF4 TESObjectREFRs.h and TESForms.h (TESForm formID)
// Keep the vfptr in an 8-byte base so Clang starts unknown008 before the aligned OBJ_REFR.
struct ReferenceBase { virtual ~ReferenceBase(); };
class TESObjectREFR : public ReferenceBase
{
public:
    virtual ~TESObjectREFR();
    virtual void unknownVirtual008();
    virtual void InitializeDataComponent();
    virtual void unknownVirtual018();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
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
    virtual void unknownVirtual0F0();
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
    virtual void unknown190();
    virtual void unknown198();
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
    virtual void unknown260();
    virtual void unknown268();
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
    virtual void unknown380();
    virtual void unknown388();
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
    virtual void unknown458();
    virtual void unknown460();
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
    virtual void unknown508();
    virtual void unknown510();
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
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual TESObjectCELL* GetSaveParentCell() const;   // BE

    BGSLocation* GetCurrentLocation() const;

    uint8_t unknown008[0xC];
    uint32_t formID;                // 14
    uint8_t unknown018[0xA0];
    TESObjectCELL* parentCell;      // B8
    OBJ_REFR data;                  // C0
    uint8_t unknown0F0[0x10];
    ExtraDataList* extraList;       // 100 (a BSTSmartPointer in CommonLibF4)
};

BGSLocation* TESObjectCELL_GetLocation(TESObjectCELL* cell);                                   // the cell's location
BGSLocation* TESWorldSpace_GetLocationForWorldCoord(TESWorldSpace* worldSpace, const NiPoint3& position);   // the location at a position
BGSLocation* ExtraDataList_GetLocation(ExtraDataList* extraList);                              // the location the extra data holds

static_assert(offsetof(TESObjectREFR, parentCell) == 0xB8, "parent cell offset");
BGSLocation* TESObjectREFR::GetCurrentLocation() const
{
    if (formID == 0x14) {
        return pPlayer_2->currentLocation;
    }
    if (parentCell) {
        return TESObjectCELL_GetLocation(parentCell);
    }
    TESObjectCELL* cell = GetSaveParentCell();
    if (cell && !(cell->cellFlags & 1) && cell->worldSpace) {
        return TESWorldSpace_GetLocationForWorldCoord(cell->worldSpace, data.location);
    }
    return ExtraDataList_GetLocation(extraList);
}
}   // namespace ns_TESObjectREFR_GetCurrentLocation

// @f4 0x14040f1d0  shared/tesforms/world/TESObjectREFR.cpp:11902
uint64_t ExtraDataList_GetPersistentCell(uint64_t);

int64_t TESObjectREFR_GetSpace(int64_t self)

{

  int64_t value1;

  int64_t value2;

  value1 = *(int64_t *)&((fields::TESObjectREFR *)self)->pParentCell;

  if (value1 != 0) {

    if (((*(uint8_t *)(value1 + 0x40) & 1) != 0) ||

       (value2 = *(int64_t *)(value1 + 200), *(int64_t *)(value1 + 200) == 0)) {

      value2 = value1;

    }

    return value2;

  }

  value1 = ExtraDataList_GetPersistentCell((uint64_t)(*(uint64_t *)&((fields::TESObjectREFR *)self)->spExtraList_pPtr));

  if ((value1 != 0) && ((*(uint8_t *)(value1 + 0x40) & 1) == 0)) {

    return *(int64_t *)(value1 + 200);

  }

  return 0;

}

// @f4 0x14040f230  shared/tesforms/world/TESObjectREFR.cpp:12038
namespace ns_TESObjectREFR_GetInterior {
struct TESObjectCELL
{
    uint8_t stateHeader[0x40];
    uint8_t flags;
    uint8_t stateData[0x87];
    void* pWorldSpace;
};

struct TESObjectREFR;

struct ReferenceDispatch
{
    void* earlierMethods[190];
    TESObjectCELL* (*GetFallbackState)(TESObjectREFR* reference);
};

struct TESObjectREFR
{
    ReferenceDispatch* dispatch;
    uint8_t referenceData[0xb0];
    TESObjectCELL* state;

    uint8_t TESObjectREFR_GetInterior();
};

uint8_t TESObjectREFR::TESObjectREFR_GetInterior()
{
    uint8_t allowed = 1;
    if (state)
    {
        allowed &= state->flags;
    }
    else
    {
        TESObjectCELL* fallback = dispatch->GetFallbackState(this);
        if (fallback && !(fallback->flags & 1))
            allowed = fallback->pWorldSpace ? 0 : allowed;
    }
    return allowed;
}
}   // namespace ns_TESObjectREFR_GetInterior

// @f4 0x14040f290  shared/tesforms/world/TESObjectREFR.cpp:12059
namespace ns_TESObjectREFR_GetWorldSpace {
class TESObjectREFR;
class TESWorldSpace;

// A cell: bit 0 of its flags marks an interior, and an exterior cell knows its worldspace.  src: F4SE 0.6.23 (GameForms.h)
class TESObjectCELL {
public:
    char unk00[0x40];
    uint32_t flags;
    char unk44[0xc8 - 0x44];
    TESWorldSpace* worldSpace;
};

struct TESObjectREFR_vtbl {
    void* unk000[190];
    TESObjectCELL* (*GetSaveParentCell)(TESObjectREFR* self);
};

class TESObjectREFR {
public:
    TESObjectREFR_vtbl* vtbl;
    char unk08[0xb8 - 0x08];
    TESObjectCELL* parentCell;

    TESWorldSpace* GetWorldspace();
};

// The worldspace the reference stands in; none in an interior.  src: F4SE 0.6.23 (GameReferences.h)
TESWorldSpace* TESObjectREFR::GetWorldspace()
{
    TESObjectCELL* cell = parentCell;
    if (!cell) {
        cell = vtbl->GetSaveParentCell(this);
        if (!cell)
            return nullptr;
    }
    return (cell->flags & 1) ? nullptr : cell->worldSpace;
}
}   // namespace ns_TESObjectREFR_GetWorldSpace

// @f4 0x14040f2d0  shared/tesforms/world/TESObjectREFR.cpp:12076
namespace ns_TESObjectREFR_GetSaveParentCell {
uint64_t ExtraDataList_GetPersistentCell(uint64_t, uint32_t, uint32_t, uint64_t);

uint64_t TESObjectREFR_GetSaveParentCell(uint64_t self, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0xb8);
    if ((static_cast<uint8_t>((value1 >> 10)) & 1) != 0) {
        if (value2 == 0) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x100);
            return ExtraDataList_GetPersistentCell(value3, (value1 >> 10), value1, arg4);
        }
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x40);
        if ((value3 & 1) != 0) {
            return value2;
        }
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x100);
        return ExtraDataList_GetPersistentCell(value4, (value1 >> 10), value1, arg4);
    }
    if ((static_cast<uint8_t>((value1 >> 14)) & 1) == 0) {
        return value2;
    }
    if (value2 == 0) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x100);
        return ExtraDataList_GetPersistentCell(value3, (value1 >> 10), (value1 >> 14), arg4);
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x40);
    if ((value3 & 1) != 0) {
        return value2;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x100);
    return ExtraDataList_GetPersistentCell(value4, (value1 >> 10), (value1 >> 14), arg4);
}
}   // namespace ns_TESObjectREFR_GetSaveParentCell

// @f4 0x14040f310  shared/tesforms/world/TESObjectREFR.cpp:11860
namespace ns_TESObjectREFR_SetParentCell {
class NiNode;
class TESObjectREFR;
class TESBoundObject;
class TESFileArray;
class ModelLoader {
public:
    bool IsReferenceQueued(const TESObjectREFR* reference) const;
};
extern const ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern const float real_ff7fffff;

class TESForm {
public:
    virtual ~TESForm();

    enum { kVisibleWhenDistant = 0x8000, kActorReference = 0x41 };

    bool IsVisibleWhenDistant() const { return (formFlags >> 15) & 1; }

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESObjectCELL : public TESForm {
public:
    NiNode* Get3D() const;
    void DecQueuedRefCount();
    void DecCriticalQueuedRefCount();
    void DecQueuedDistantRefCount(TESObjectREFR* reference);
    void IncQueuedRefCount();
    void IncCriticalQueuedRefCount();
    void IncQueuedDistantRefCount(TESObjectREFR* reference);
    float GetExteriorWaterHeight();
    bool HasWater() const { return (cellFlags >> 1) & 1; }

    char cellComponents[0x20];
    uint16_t cellFlags;
};

class TESBoundObject : public TESForm {};

struct LOADED_REF_DATA {
    char precedingData[0x18];
    float fRelevantWaterHeight;
    char waterReferences[6];
    uint16_t iUnderwaterCount;
};

class TESObjectREFR : public TESForm {
public:
    virtual void SetParentCell(TESObjectCELL* cell);

private:
    Actor* AsActor() { return formType == kActorReference ? reinterpret_cast<Actor*>(this) : nullptr; }
    bool UsesDistant3D() const
    {
        return (formFlags & kVisibleWhenDistant) || (baseObject && baseObject->IsVisibleWhenDistant());
    }

    char referenceComponents[0x98];
    TESObjectCELL* parentCell;
    char rotationAndPosition[0x20];
    TESBoundObject* baseObject;
    void* referenceRuntime;
    LOADED_REF_DATA* loadedData;
};

// src: PC_PDB_2019 0x14040f310
void TESObjectREFR::SetParentCell(TESObjectCELL* apCell)
{
    if (BSTSingletonSDMBase_pinstanceS_ModelLoader->IsReferenceQueued(this)) {
        if (parentCell && parentCell->Get3D()) {
            parentCell->DecQueuedRefCount();
            if (!AsActor()) {
                parentCell->DecCriticalQueuedRefCount();
            }
            if (UsesDistant3D()) {
                parentCell->DecQueuedDistantRefCount(this);
            }
        }
        if (!apCell) {
            goto setParentCell;
        }
        if (apCell->Get3D()) {
            apCell->IncQueuedRefCount();
            if (!AsActor()) {
                apCell->IncCriticalQueuedRefCount();
            }
            if (UsesDistant3D()) {
                apCell->IncQueuedDistantRefCount(this);
            }
        }
    }

    if (apCell && loadedData && loadedData->iUnderwaterCount == 0) {
        float waterHeight;
        if (apCell->HasWater()) {
            waterHeight = apCell->GetExteriorWaterHeight();
        } else {
            waterHeight = real_ff7fffff;
        }
        loadedData->fRelevantWaterHeight = waterHeight;
    }
setParentCell:
    parentCell = apCell;
}
}   // namespace ns_TESObjectREFR_SetParentCell

// @f4 0x14040f470  shared/tesforms/world/TESObjectREFR.cpp:11893
namespace ns_TESObjectREFR_UpdateParentCell {
extern "C" void* TESDataHandler_SelectCell(void* a, float* pos, void* out, uint32_t flags);
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(void* out, void* self);
extern "C" void TESObjectCELL_AddReference_BSPointerHandle(void* self, void* handle, uint32_t flags);
extern "C" void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

class TESObjectCELL;
struct TESObjectREFR {
    uint8_t unk00[0x28];
    uint32_t m_uiRefCount;
    uint8_t unk2c[0x8c];
    TESObjectCELL* pParentCell;
    uint8_t unk_c0[0x10];
    float data_Location_x;
    float data_Location_y;
    float data_Location_z;
};

extern "C" void TESObjectREFR_UpdateParentCell(TESObjectREFR* self)
{
    float pos[3];
    pos[0] = self->data_Location_x;
    pos[1] = self->data_Location_y;
    pos[2] = self->data_Location_z;
    uint8_t out = 0;
    void* handle = TESDataHandler_SelectCell(BSTSingletonSDMBase_pinstanceS_TESDataHandler, pos, &out, 0);
    if (handle != nullptr && handle != self->pParentCell) {
        uint32_t token;
        if ((self->m_uiRefCount & 0x3ff) == 0) {
            token = BSUntypedPointerHandle_21_5_hNull;
        } else {
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&token, self);
        }
        TESObjectCELL_AddReference_BSPointerHandle(handle, &token, 0);
    }
}
}   // namespace ns_TESObjectREFR_UpdateParentCell

// @f4 0x14040f520  shared/tesforms/world/TESObjectREFR.cpp:9375
namespace ns_TESObjectREFR_IsDead {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    TESFileArray* sourceFiles;
    struct {
        uint32_t : 9;
        uint32_t editorDead : 1;
        uint32_t : 13;
        uint32_t destroyed : 1;
    } flags;
    bool IsDestroyed() const { return flags.destroyed != 0; }
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};
class TESObjectREFR : public TESForm {
public:
    virtual bool IsDead(bool notEssential) const;
};
class Actor : public TESObjectREFR {};

// src: PC_PDB_2019 0x14040f520
bool TESObjectREFR::IsDead(bool) const
{
    bool dead = false;
    const Actor* actor = formType == 0x41 ? static_cast<const Actor*>(this) : 0;
    if (actor && formID != 7)
        dead = flags.editorDead != 0;
    else if (IsDestroyed())
        dead = true;
    return dead;
}
}   // namespace ns_TESObjectREFR_IsDead

// @f4 0x14040f5b0  shared/tesforms/world/TESObjectREFR.cpp:9689
namespace ns_TESObjectREFR_GetDistanceSqFromPoint {
union Vec4
{
    __m128 m;
    float f[4];
};

class TESObjectREFR
{
public:
    float GetDistanceSqFromPoint(const NiPoint3& aPt) const;

    char pad0[0xd0];
    NiPoint3 kPosition;
};

// src: PC_PDB_2019 0x14040f5b0
float TESObjectREFR::GetDistanceSqFromPoint(const NiPoint3& aPt) const
{
    Vec4 kDiff;
    kDiff.f[0] = aPt.x - kPosition.x;
    kDiff.f[1] = aPt.y - kPosition.y;
    kDiff.f[2] = aPt.z - kPosition.z;
    __m128 sq = _mm_mul_ps(kDiff.m, kDiff.m);
    __m128 t = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    sq = _mm_add_ss(sq, t);
    return _mm_cvtss_f32(sq);
}
}   // namespace ns_TESObjectREFR_GetDistanceSqFromPoint

// @f4 0x14040f6f0  shared/tesforms/world/TESObjectREFR.cpp:9769
namespace ns_TESObjectREFR_GetDistanceSqFromReference {
// addr: 0x14040f6f0
// src: public symbol name, PC_PDB_2019 0x14040f6f0
// TESObjectREFR::GetDistanceSqFromReference(apRef, abDisabled, abSameSpace, abDiffZHeight)

extern const float real_7f7fffff;

struct TESObjectREFR
{
    char padFlags[0x10];
    unsigned int iFormFlags;
    char padPosition[0xd0 - 0x14];
    __m128 position;
    char padTail[272 - 0xe0];
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abDisabled, bool abSameSpace, bool abDiffZHeight) const;
};

// TESObjectREFR_Util::ExistInSameSpace
bool TESObjectREFR_Util_ExistInSameSpace(const TESObjectREFR* apA, const TESObjectREFR* apB, bool aCheckSpace);

float TESObjectREFR::GetDistanceSqFromReference(const TESObjectREFR* apRef,
                    bool abDisabled, bool abSameSpace, bool abDiffZHeight) const
{
    float result = real_7f7fffff;

    if (apRef != 0) {
        do {
            unsigned int flags = apRef->iFormFlags;
            bool bDisabled = (flags >> 11) & 1;
            if (bDisabled && !abDisabled)
                break;
            {
                unsigned int flags2 = apRef->iFormFlags;
                bool bDeleted = (flags2 >> 5) & 1;
                if (bDeleted)
                    break;
            }
            if (!abSameSpace && !TESObjectREFR_Util_ExistInSameSpace(this, apRef, true))
                break;

            __m128 vDot;
            __m128 vTemp;
            __m128 vDiff;
            __m128 vSq;
            result = abDiffZHeight
                ? (vDot = _mm_sub_ps(apRef->position, position),
                   vDot = _mm_mul_ps(vDot, vDot),
                   vTemp = _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(2, 1, 2, 1)),
                   vDot = _mm_add_ss(vDot, vTemp),
                   vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1)),
                   vDot = _mm_add_ss(vDot, vTemp),
                   _mm_cvtss_f32(_mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(0, 0, 0, 0))))
                : (vDiff = _mm_sub_ps(apRef->position, position),
                   vSq = _mm_mul_ss(vDiff, vDiff),
                   vDiff = _mm_shuffle_ps(vDiff, vDiff, _MM_SHUFFLE(1, 1, 1, 1)),
                   _mm_cvtss_f32(_mm_add_ss(vSq, _mm_mul_ss(vDiff, vDiff))));
        } while (0);
    }
    return result;
}
}   // namespace ns_TESObjectREFR_GetDistanceSqFromReference

// @f4 0x14040f7e0  shared/tesforms/world/TESObjectREFR.cpp:9791
namespace ns_TESObjectREFR_GetDeltaForAngle {
namespace DirectX {
    typedef __m128 XMVECTOR;
    // Left out of line by the game build.
    void XMScalarSinCos(float* pSin, float* pCos, float Value);

    struct XMMATRIX {
        XMVECTOR r[4];
    };

    struct XMVECTORF32 {
        union {
            float f[4];
            XMVECTOR v;
        };
        operator XMVECTOR() const { return v; }
    };

    extern const XMVECTORF32 DirectX_g_XMNegateX;     // DirectX_g_XMNegateX (-1, 1, 1, 1)
    extern const XMVECTORF32 DirectX_g_XMIdentityR2;  // DirectX_g_XMIdentityR2 (0, 0, 1, 0)
    extern const XMVECTORF32 DirectX_g_XMInfinity;    // DirectX_g_XMInfinity

    inline XMMATRIX XMMatrixRotationZ(float Angle)
    {
        float fSinAngle;
        float fCosAngle;
        XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);

        XMVECTOR vSin = _mm_set_ss(fSinAngle);
        XMVECTOR vCos = _mm_set_ss(fCosAngle);
        vCos = _mm_unpacklo_ps(vCos, vSin);
        XMMATRIX M;
        M.r[0] = vCos;
        vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
        vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateX);
        M.r[1] = vCos;
        M.r[2] = DirectX_g_XMIdentityR2;
        return M;
    }

    inline XMVECTOR XMVector3TransformNormal(XMVECTOR V, const XMMATRIX& M)
    {
        XMVECTOR vX = _mm_shuffle_ps(V, V, _MM_SHUFFLE(0, 0, 0, 0));
        XMVECTOR vY = _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
        XMVECTOR vZ = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
        XMVECTOR vResult = _mm_add_ps(_mm_add_ps(_mm_mul_ps(vX, M.r[0]), _mm_mul_ps(vY, M.r[1])), _mm_mul_ps(vZ, M.r[2]));
        return vResult;
    }

    inline XMVECTOR XMVector3Normalize(XMVECTOR V)
    {
        XMVECTOR vLengthSq = _mm_mul_ps(V, V);
        XMVECTOR vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(2, 1, 2, 1));
        vLengthSq = _mm_add_ss(vLengthSq, vTemp);
        vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
        vLengthSq = _mm_add_ss(vLengthSq, vTemp);
        vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));
        XMVECTOR vResult = _mm_sqrt_ps(vLengthSq);
        XMVECTOR vZeroMask = _mm_setzero_ps();
        vZeroMask = _mm_cmpneq_ps(vResult, vZeroMask);
        XMVECTOR vInfMask = _mm_cmpneq_ps(vResult, DirectX_g_XMInfinity);
        vResult = _mm_div_ps(V, vResult);
        vResult = _mm_and_ps(vResult, vZeroMask);
        vResult = _mm_and_ps(vResult, vInfMask);
        return vResult;
    }
}


// DEG_360: 360 degrees (bss, runtime-initialized).
extern const float DEG_360_TESObjectREFR;

class TESFileArray;
class TESObjectCELL;
class TESObjectREFR {
public:
    NiPoint3 GetDeltaForAngle(float afAngle);

    void* pUnknown00;
    TESFileArray* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    TESObjectCELL* pUnknownB8;
    OBJ_REFR data;    // +0xc0
};

// src: PC_PDB_2019 0x14040f7e0
NiPoint3 TESObjectREFR::GetDeltaForAngle(float afAngle)
{
    float fAngle = fmodf(afAngle + data.Angle.z, DEG_360_TESObjectREFR);
    if (!(fAngle >= 0.0f)) {
        fAngle += DEG_360_TESObjectREFR;
    }
    DirectX::XMVECTORF32 kForward;
    kForward.f[0] = 0.0f;
    kForward.f[1] = 1.0f;
    kForward.f[2] = 0.0f;
    DirectX::XMVECTOR delta = DirectX::XMVector3Normalize(
        DirectX::XMVector3TransformNormal(kForward, DirectX::XMMatrixRotationZ(-fAngle)));
    NiPoint3 kResult;
    kResult.x = delta.m128_f32[0];
    kResult.y = delta.m128_f32[1];
    kResult.z = delta.m128_f32[2];
    return kResult;
}
}   // namespace ns_TESObjectREFR_GetDeltaForAngle

// @f4 0x14040f910  shared/tesforms/world/TESObjectREFR.cpp:13082
extern __declspec(thread) uint64_t DeferTransChange_pCallbackCmdA;

void TESObjectREFR_BeginDeferredTransChangeCallback(uint64_t arDeferredCallbacksA)
{
    DeferTransChange_pCallbackCmdA = arDeferredCallbacksA;
}

// @f4 0x14040f940  shared/tesforms/world/TESObjectREFR.cpp:13091
namespace ns_TESObjectREFR_FinishDeferredTransChangeCallback {
struct PendingCall
{
    void* object;                   // 0x00
    uint32_t value;                 // 0x08
};

struct PendingList
{
    void* unknown00;                // 0x00
    PendingCall* data;    // 0x08
    uint32_t capacity;              // 0x10
    uint32_t pad14;
    uint32_t size;                  // 0x18

    PendingCall* begin() { return size == 0 ? 0 : data; }
    PendingCall* end() { return size == 0 ? 0 : data + size; }
};

extern __declspec(thread) PendingList* DeferTransChange_pCallbackCmdA;

void TESObjectREFR_TransChangeCallback(void* object, uint32_t value);

// Takes the thread's pending list and runs TESObjectREFR_TransChangeCallback for each entry.
void TESObjectREFR_FinishDeferredTransChangeCallback()
{
    PendingList* list = DeferTransChange_pCallbackCmdA;
    DeferTransChange_pCallbackCmdA = 0;
    for (PendingCall* it = list->begin(), *last = list->end(); it != last; ++it)
        TESObjectREFR_TransChangeCallback(it->object, it->value);
}
}   // namespace ns_TESObjectREFR_FinishDeferredTransChangeCallback

// @f4 0x140410430  shared/tesforms/world/TESObjectREFR.cpp:14872
namespace ns_TESObjectREFR_AttachSound {
class TESFileArray;
class BGSInventoryList;


class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }


class TESBoundObject : public TESForm
{
};

struct OBJ_REFR
{
    uint64_t uiUnknown00;               // meaning unknown
    uint64_t uiUnknown08;               // meaning unknown
    uint64_t uiUnknown10;               // meaning unknown
    uint64_t uiUnknown18;               // meaning unknown
    TESBoundObject* pUnknown20;         // +20 the base object (name unknown)
    uint64_t uiUnknown28;               // meaning unknown
};

class LOADED_REF_DATA
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    NiAVObject* p3D;        // +08 name is a guess
    uint64_t uiUnknown10;   // meaning unknown
    float fUnknown18;       // meaning unknown
    float fUnknown1C;       // meaning unknown
    uint16_t usFlags;       // name is a guess
};

class TESObjectREFR;
class Actor;


struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:


    T* pPtr;
};

namespace TESObjectACTIDefs
{
    struct RadioReceiverData
    {
        RadioReceiverData() : pOutputOverride(0), fFrequency(0.0f), fVolume(1.0f), bActive(true), NoStatic(false) {}

        BGSSoundOutput* pOutputOverride;    // +00
        float fFrequency;                   // +08
        float fVolume;                      // +0C
        bool bActive;                       // +10
        bool NoStatic;                      // +11
    };
}

// Per-thread: the reference whose 3D this thread is building, and that 3D (names are guesses).
extern __declspec(thread) NiAVObject* TESObjectREFR_pBackgroundLoading3D;
extern __declspec(thread) TESObjectREFR* TESObjectREFR_pBackgroundLoadingRef;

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
    // Placeholders for TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual250(), UnknownVirtual258(), UnknownVirtual260(), UnknownVirtual268(), UnknownVirtual270(), UnknownVirtual278();
    virtual void UnknownVirtual280(), UnknownVirtual288(), UnknownVirtual290(), UnknownVirtual298(), UnknownVirtual2A0(), UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(), UnknownVirtual2B8(), UnknownVirtual2C0(), UnknownVirtual2C8(), UnknownVirtual2D0(), UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(), UnknownVirtual2E8(), UnknownVirtual2F0(), UnknownVirtual2F8(), UnknownVirtual300(), UnknownVirtual308();
    virtual void UnknownVirtual310(), UnknownVirtual318(), UnknownVirtual320(), UnknownVirtual328(), UnknownVirtual330(), UnknownVirtual338();
    virtual void UnknownVirtual340(), UnknownVirtual348(), UnknownVirtual350(), UnknownVirtual358(), UnknownVirtual360(), UnknownVirtual368();
    virtual void UnknownVirtual370(), UnknownVirtual378(), UnknownVirtual380(), UnknownVirtual388(), UnknownVirtual390(), UnknownVirtual398();
    virtual void UnknownVirtual3A0(), UnknownVirtual3A8(), UnknownVirtual3B0(), UnknownVirtual3B8(), UnknownVirtual3C0(), UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(), UnknownVirtual3D8(), UnknownVirtual3E0(), UnknownVirtual3E8(), UnknownVirtual3F0(), UnknownVirtual3F8();
    virtual void UnknownVirtual400(), UnknownVirtual408(), UnknownVirtual410(), UnknownVirtual418(), UnknownVirtual420(), UnknownVirtual428();
    virtual void UnknownVirtual430(), UnknownVirtual438(), UnknownVirtual440(), UnknownVirtual448(), UnknownVirtual450();
    // MSVC places the later-declared overload first: Get3D(bool) at 0x458, Get3D() at 0x460.
    virtual NiAVObject* Get3D() const
    {
        if (this == TESObjectREFR_pBackgroundLoadingRef)
            return TESObjectREFR_pBackgroundLoading3D;
        return pLoadedData ? pLoadedData->p3D : 0;
    }
    virtual NiAVObject* Get3D(bool abBackground) const;
    virtual void UnknownVirtual468(), UnknownVirtual470(), UnknownVirtual478(), UnknownVirtual480(), UnknownVirtual488(), UnknownVirtual490();
    virtual void UnknownVirtual498(), UnknownVirtual4A0(), UnknownVirtual4A8(), UnknownVirtual4B0(), UnknownVirtual4B8(), UnknownVirtual4C0();
    virtual void UnknownVirtual4C8(), UnknownVirtual4D0(), UnknownVirtual4D8(), UnknownVirtual4E0(), UnknownVirtual4E8(), UnknownVirtual4F0();
    virtual void UnknownVirtual4F8(), UnknownVirtual500(), UnknownVirtual508(), UnknownVirtual510(), UnknownVirtual518(), UnknownVirtual520();
    virtual void UnknownVirtual528(), UnknownVirtual530(), UnknownVirtual538(), UnknownVirtual540(), UnknownVirtual548(), UnknownVirtual550();
    virtual void UnknownVirtual558(), UnknownVirtual560(), UnknownVirtual568(), UnknownVirtual570(), UnknownVirtual578(), UnknownVirtual580();
    virtual void UnknownVirtual588(), UnknownVirtual590(), UnknownVirtual598(), UnknownVirtual5A0(), UnknownVirtual5A8(), UnknownVirtual5B0();
    virtual void UnknownVirtual5B8(), UnknownVirtual5C0(), UnknownVirtual5C8(), UnknownVirtual5D0(), UnknownVirtual5D8(), UnknownVirtual5E0();
    virtual void UnknownVirtual5E8(), UnknownVirtual5F0(), UnknownVirtual5F8();
    virtual bool IsDead(bool abNotEssential) const;

    void AttachSound(bool abAttach);
    void StartSavedAnimSounds();
    bool GetCurrentReceiverData(TESObjectACTIDefs::RadioReceiverData& arData) const;
    void UpdateAddonNodeSounds(bool abDetach)
    {
        NiAVObject* p3D = TESObjectREFR::Get3D();
        if (p3D)
        {
            bool bFlag1 = pLoadedData ? ((pLoadedData->usFlags >> 1) & 1) != 0 : false;   // flag meaning unknown
            if (bFlag1)
                UpdateAddonNodeSoundsRecursive(p3D, abDetach);
        }
    }
    void UpdateAddonNodeSoundsRecursive(NiAVObject* apObject, bool abDetach);

protected:
    void ReleaseAllAnimSounds();

public:
    TESObjectCELL* pParentCell;                     // +B8
    OBJ_REFR data;                                  // +C0
    LOADED_REF_DATA* pLoadedData;                   // +F0
    BGSInventoryList* pInventoryList;               // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;     // +100
    unsigned short usRefScale;                      // +108
    unsigned char eModelState;                      // +10A
    bool bPredestroyed;                             // +10B
};

class Actor : public TESObjectREFR
{
};

namespace TESAudio
{
    bool HandleParentedSoundMarkers(TESObjectREFR& arRef, bool abAttach);
    void RegisterRepeaterRef(TESObjectREFR& arRef);
    void UnregisterRepeaterRef(TESObjectREFR& arRef);
}

namespace RefrAudioUtils
{
    void InitRefrLoopingSound(TESObjectREFR& arRef);
    void KillRefrLoopingSound(TESObjectREFR& arRef);
}

namespace RadioManager
{
    void RegisterRadioReceiver(TESObjectREFR& arRef, const TESObjectACTIDefs::RadioReceiverData& arData);
    void UnregisterRadioReceiver(TESObjectREFR& arRef);
}

namespace ActorSounds
{
    void UpdateAwakeSound(Actor& arActor);
    void StopAllLoopingFireSounds(const Actor& arActor);
    void ReleaseAllWeaponIdleSounds(const Actor& arActor, bool abImmediate);
}

// src: PC_PDB_2019 0x140410430
void TESObjectREFR::AttachSound(bool abAttach)
{
    if (!data.pUnknown20)
        return;

    bool bDisabled = ((iFormFlags >> 11) & 1) != 0;   // name is a guess
    bool bFlag23 = ((iFormFlags >> 23) & 1) != 0;       // flag meaning unknown
    bool bAttach = abAttach && !bDisabled && !bFlag23 && !IsDead(false);
    bool bHandled = TESAudio::HandleParentedSoundMarkers(*this, bAttach);
    if (bAttach)
    {
        if (!bHandled)
        {
            RefrAudioUtils::InitRefrLoopingSound(*this);
            StartSavedAnimSounds();
            TESAudio::RegisterRepeaterRef(*this);

            TESObjectACTIDefs::RadioReceiverData receiverData;
            if (GetCurrentReceiverData(receiverData))
                RadioManager::RegisterRadioReceiver(*this, receiverData);

            Actor* pActor = cFormType == 0x41 ? static_cast<Actor*>(this) : 0;
            if (pActor)
                ActorSounds::UpdateAwakeSound(*pActor);
        }
    }
    else
    {
        // Base forms that carry a looping sound.
        switch (data.pUnknown20->cFormType)
        {
        case 0x12:
        case 0x1B:
        case 0x20:
        case 0x22:
        case 0x26:
        case 0x37:
            RefrAudioUtils::KillRefrLoopingSound(*this);
            break;
        }
        TESAudio::UnregisterRepeaterRef(*this);

        TESObjectACTIDefs::RadioReceiverData receiverData;
        if (GetCurrentReceiverData(receiverData))
            RadioManager::UnregisterRadioReceiver(*this);

        Actor* pActor = cFormType == 0x41 ? static_cast<Actor*>(this) : 0;
        if (pActor)
        {
            spExtraList.pPtr->EndCreatureAwakeSound();
            ActorSounds::StopAllLoopingFireSounds(*pActor);
            ActorSounds::ReleaseAllWeaponIdleSounds(*pActor, true);
        }
        ReleaseAllAnimSounds();
    }

    if (TESObjectREFR::Get3D())
        UpdateAddonNodeSounds(!bAttach);
}
}   // namespace ns_TESObjectREFR_AttachSound

// @f4 0x1404106a0  shared/tesforms/world/TESObjectREFR.cpp:14954
namespace ns_TESObjectREFR_ShouldPlaySound {
struct TESObjectREFR;

struct TESObjectREFR
{
	char pad00[0x10];
	unsigned int iFormFlags;
    unsigned char ShouldPlaySound();
};

unsigned char TESObjectREFR::ShouldPlaySound()
{
	unsigned int u102 = iFormFlags;
	if (!((unsigned char)(u102 >> 0xb) & 1))
	{
	if (!((unsigned char)(u102 >> 5) & 1))
	{
	if (!((unsigned char)(u102 >> 0x17) & 1))
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_TESObjectREFR_ShouldPlaySound

// @f4 0x1404106d0  shared/tesforms/world/TESObjectREFR.cpp:14963
namespace ns_TESObjectREFR_UpdateAddonNodeSounds {
// src: PC_PDB_2019 0x1404106d0

extern "C" __declspec(thread) void* TESObjectREFR_pBackgroundLoading3D;
extern "C" __declspec(thread) void* TESObjectREFR_pBackgroundLoadingRef;


struct LOADED_REF_DATA {
    void* HandleList_pHead;
    NiAVObject* pAddonNode;
    unsigned char pad[0x10];
    unsigned char flags;
};

class TESObjectREFR {
public:
    unsigned char pad[0xf0];
    LOADED_REF_DATA* pLoadedData;
    void UpdateAddonNodeSounds(bool abDetachAll);
    void UpdateAddonNodeSoundsRecursive(NiAVObject* node, bool abDetachAll);
};

void TESObjectREFR::UpdateAddonNodeSounds(bool abDetachAll)
{
    NiAVObject* node;
    if (this == TESObjectREFR_pBackgroundLoadingRef)
        node = (NiAVObject*)TESObjectREFR_pBackgroundLoading3D;
    else {
        LOADED_REF_DATA* data = pLoadedData;
        if (!data) return;
        node = data->pAddonNode;
    }
    if (!node) return;

    LOADED_REF_DATA* data = pLoadedData;
    if (!data) return;

    unsigned char f = data->flags;
    unsigned char bit = (unsigned char)((f >> 1) & 1);
    if (bit == 0) return;
    if (bit != 1) return;

    UpdateAddonNodeSoundsRecursive(node, abDetachAll);
}
}   // namespace ns_TESObjectREFR_UpdateAddonNodeSounds

// @f4 0x1404108a0  shared/tesforms/world/TESObjectREFR.cpp:15018
namespace ns_TESObjectREFR_PlayOneShotSoundAtRef {
class NiAVObject
{
public:
    virtual void vf000();
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    NiPoint3 kWorldTranslate;
};

class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual void vf000();
};


class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
public:
};

class BSSoundHandle
{
public:
    bool SetPosition(const NiPoint3& akPos);
    bool Play();

    uint32_t uiSoundID;
    uint8_t bAssumeSuccess;
    uint8_t eState;
};

class BSAudioManager
{
public:
    float GetListenerDistance(const NiPoint3& akPos) const;
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apData);
};

class TESObjectREFR;

namespace TESAudio
{
bool SoundDistanceTest(const BGSSoundDescriptorForm& arSound, const TESObjectREFR& arRef, const NiPoint3* apPos);
}

BSAudioManager* BSAudioManager_QInstance();

class TESObjectREFR
{
public:
    virtual void vf000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf028();
    virtual void vf030();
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
    virtual void vf190();
    virtual void vf198();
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
    virtual void vf260();
    virtual void vf268();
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
    virtual void vf380();
    virtual void vf388();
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
    virtual void vf458();
    virtual NiAVObject* Get3D();

    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8, unkc0, unkc8;
    NiPoint3 kLocation;

    void PlayOneShotSoundAtRef(BGSSoundDescriptorForm& arSound);
};

// src: PC_PDB_2019 0x1404108a0
void TESObjectREFR::PlayOneShotSoundAtRef(BGSSoundDescriptorForm& arSound)
{
    NiAVObject* node = Get3D();
    NiPoint3* pos = &node->kWorldTranslate;
    if (node == 0)
        pos = &kLocation;

    if (!TESAudio::SoundDistanceTest(arSound, *this, pos))
        return;

    BSSoundHandle hsound;
    hsound.uiSoundID = 0xffffffff;
    hsound.bAssumeSuccess = 0;
    hsound.eState = 0;

    float distance = BSAudioManager_QInstance()->GetListenerDistance(*pos);
    BSISoundDescriptor* descriptor = &arSound;
    BSAudioManager_QInstance()->GetSoundHandle(hsound, *descriptor, distance, 0x10, 0);
    hsound.SetPosition(*pos);
    hsound.Play();
}
}   // namespace ns_TESObjectREFR_PlayOneShotSoundAtRef

// @f4 0x140410980  shared/tesforms/world/TESObjectREFR.cpp:15135
namespace ns_TESObjectREFR_CullChildMarkers {
void CullChildMarkersOn3D_GlobalFunc(void* object, uint8_t value);

struct TESObjectREFR
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void* unknown460();
    void CullChildMarkers(bool value);
};

void TESObjectREFR::CullChildMarkers(bool abCull)
{
    void* result = unknown460();
    CullChildMarkersOn3D_GlobalFunc(result, abCull);
}
}   // namespace ns_TESObjectREFR_CullChildMarkers

// @f4 0x1404109b0  shared/tesforms/world/TESObjectREFR.cpp:15233
namespace ns_TESObjectREFR_AddWaterRefToWaterSystem {
// Hands a water reference's 3D to the water system once it is loaded.

class BSMultiBoundAABB;


extern TESWaterSystem* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern float real_7f7fffff;

namespace BSPreCulledObjects
{
    void UpdateIDto3DMap(unsigned int auiFormID, NiAVObject* apObject);
}

class TESBoundObject
{
public:
    virtual ~TESBoundObject();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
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
    virtual void Unk190();
    virtual void Unk198();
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
    virtual void IsBoundAnimObject();
    virtual TESWaterForm* GetWaterType_() const;   // 0x258

    char pad008[0x138];
    unsigned char ucWaterFlags;   // 0x140
};

struct LOADED_REF_DATA
{
    char pad00[0x20];
    unsigned short usFlags;   // 0x20
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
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
    virtual bool IsWaterObject_() const;   // 0x188
    virtual void Unk190();
    virtual void Unk198();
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
    virtual void Unk260();
    virtual void Unk268();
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
    virtual void Unk380();
    virtual void Unk388();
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
    virtual void Unk458();
    virtual NiAVObject* Get3D() const;   // 0x460

    void AddWaterRefToWaterSystem();
    bool UsesStaticVisibility(bool* apbResult) const;

    char pad008[0xc];
    unsigned int uiFormID;   // 0x14
    char pad018[0xc8];
    TESBoundObject* pObjectReference;   // 0xe0
    char pad0e8[0x8];
    LOADED_REF_DATA* pLoadedData;   // 0xf0
};

// src: PC_PDB_2019 0x1404109b0
void TESObjectREFR::AddWaterRefToWaterSystem()
{
    if (!IsWaterObject_() || !Get3D())
        return;
    bool bAdded = pLoadedData ? (static_cast<unsigned char>(pLoadedData->usFlags >> 3) & 1) != 0 : false;
    if (bAdded)
        return;

    TESBoundObject* pBase = pObjectReference;
    bool bFlag1 = IsWaterObject_() ? ((pObjectReference->ucWaterFlags >> 2) & 1) != 0 : false;
    TESWaterSystem* pWaterSystem = BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
    pWaterSystem->AddWaterRecurse(Get3D(), pBase->GetWaterType_(), real_7f7fffff, nullptr, (pBase->ucWaterFlags & 1) != 0, bFlag1);
    if (pLoadedData)
        pLoadedData->usFlags |= 8;
    if (UsesStaticVisibility(nullptr))
    {
        unsigned int uiID = uiFormID;
        BSPreCulledObjects::UpdateIDto3DMap(uiID, Get3D());
    }
}
}   // namespace ns_TESObjectREFR_AddWaterRefToWaterSystem

// @f4 0x140410af0  shared/tesforms/world/TESObjectREFR.cpp:15248
namespace ns_TESObjectREFR_RemoveWaterRefFromWaterSystem {
// src: PC_PDB_2019 0x140410af0 (Shared/TESForms/World/TESObjectREFR.cpp)
// TESObjectREFR::RemoveWaterRefFromWaterSystem: when this water reference's 3D was registered with the water system,
// removes it from there, clears the registered flag and refreshes the pre-culled 3D map entry of the reference.


// TESWaterSystem::pinstanceS
extern TESWaterSystem* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;

namespace BSPreCulledObjects
{
    void UpdateIDto3DMap(unsigned int auiFormID, NiAVObject* apObject);
}

// src: PC_PDB_2019 (LOADED_REF_DATA, the flags used here)
struct LOADED_REF_DATA
{
    char unk00[0x20];
    bool IsAddedToWaterSystem() const { return (usFlags >> 3) & 1; }

    unsigned short usFlags;   // 20
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual bool IsBoundObject() const;    // 46
    virtual bool IsObject() const;         // 47
    virtual bool IsMagicItem() const;      // 48
    virtual bool IsWater() const;          // 49

    uint64_t sourceFiles;   // 08
    uint32_t formFlags;     // 10
    uint32_t formID;        // 14
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR : public TESForm
{
public:
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual NiAVObject* Get3D() const;     // 140

    void RemoveWaterRefFromWaterSystem();
    bool IsWaterRefInWaterSystem() const { return pLoadedData ? pLoadedData->IsAddedToWaterSystem() : false; }

    char unk18[0xf0 - 0x18];
    LOADED_REF_DATA* pLoadedData;   // f0
};

// src: PC_PDB_2019 0x140410af0
void TESObjectREFR::RemoveWaterRefFromWaterSystem()
{
    if (IsWater() && IsWaterRefInWaterSystem())
    {
        TESWaterSystem* pWaterSystem = BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
        pWaterSystem->RemoveWaterRecurse(Get3D());
        if (pLoadedData)
            pLoadedData->usFlags &= ~8;
        BSPreCulledObjects::UpdateIDto3DMap(formID, 0);
    }
}
}   // namespace ns_TESObjectREFR_RemoveWaterRefFromWaterSystem

// @f4 0x140410bc0  shared/tesforms/world/TESObjectREFR.cpp:16355
namespace ns_TESObjectREFR_ProcessInWater {
struct TESObjectCELL;

struct hknpBodyId {
    uint32_t m_value;
};

class hknpBSWorld;
struct bhkWorld {
    char unk00[0x60];
    hknpBSWorld* spWorldNP;
};

struct TESObjectREFR {
    char unk00[0xb8];
    TESObjectCELL* pParentCell;
};

bhkWorld* TESObjectCELL_GetbhkWorld(TESObjectCELL* cell);
bool BGSWaterCollisionManager_ShouldProcessBody(hknpBodyId id, void* world, float first);
uint32_t BGSWaterCollisionManager_ProcessBody(hknpBodyId id, void* world, float second, float first);

// src: reasoned name (TESObjectREFR virtual slot 193; tests the id against the parent cell's world)
bool TESObjectREFR_ProcessInWater(TESObjectREFR* ref, hknpBodyId aBodyId, float afWaterHeight, float afDeltaTime) {
    void* world;
    if (ref->pParentCell)
        world = TESObjectCELL_GetbhkWorld(ref->pParentCell)->spWorldNP;
    else
        world = 0;
    bool result = false;
    if (BGSWaterCollisionManager_ShouldProcessBody(aBodyId, world, afWaterHeight)) {
        uint32_t state = BGSWaterCollisionManager_ProcessBody(aBodyId, world, afDeltaTime, afWaterHeight);
        result = state == 2 || state == 3;
    }
    return result;
}
}   // namespace ns_TESObjectREFR_ProcessInWater

// @f4 0x140410c50  shared/tesforms/world/TESObjectREFR.cpp:16378
namespace ns_TESObjectREFR_ApplyCurrent {
class TESObjectREFR;

bool TESObjectREFR_ApplyCurrent(const TESObjectREFR*)
{
    return false;
}
}   // namespace ns_TESObjectREFR_ApplyCurrent

// @f4 0x140410c60  shared/tesforms/world/TESObjectREFR.cpp:15276
namespace ns_TESObjectREFR_QUnderwater {
struct LOADED_REF_DATA
{
    uint8_t unk00[0x22];
    int16_t count; // 0x22
};

// Reasoned: whether the data at 0xf0 has a positive count.
struct TESObjectREFR
{
    bool TESObjectREFR_QUnderwater() const;

    uint8_t             unk00[0xf0];
    LOADED_REF_DATA* data; // 0xf0
};

bool TESObjectREFR::TESObjectREFR_QUnderwater() const
{
    return data ? data->count > 0 : false;
}
}   // namespace ns_TESObjectREFR_QUnderwater

// @f4 0x140410c80  shared/tesforms/world/TESObjectREFR.cpp:15284
namespace ns_TESObjectREFR_SetUnderwater {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct WaterData
{
    uint8_t unknown000[0x22];
    int16_t level;
};

struct TESForm
{
    uint8_t unknown000[0x1a];
    uint8_t flags;
    uint8_t unknown01b[0xc5];
    TESForm* unknown0e0;
    uint8_t unknown0e8[0x8];
    WaterData* water;

    void SetInPlaceableWater(bool value);
};

struct TESObjectREFR : TESForm
{
    void SetUnderwater(bool underwater);
};

void TESObjectREFR::SetUnderwater(bool abVal)
{
    if (water == 0)
        return;

    water->level += abVal ? 1 : -1;

    if (water->level < 0)
        water->level = 0;

    TESObjectREFR* form = (flags == 0x41) ? this : 0;
    if (form != 0)
        return;

    if (unknown0e0->flags == 0x20)
        return;

    if (water->level < 2)
        SetInPlaceableWater(water->level != 0);
}
}   // namespace ns_TESObjectREFR_SetUnderwater

// @f4 0x140411410  shared/tesforms/world/TESObjectREFR.cpp:15676
namespace ns_TESObjectREFR_GetHandle {
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(void* out, void* src);

struct TESObjectREFR_GetHandle_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" uint32_t* TESObjectREFR_GetHandle(TESObjectREFR_GetHandle_Struct* self, uint32_t* out)
{
    if (self != nullptr && (self->unk28 & 0x3FF) == 0) {
        *out = BSUntypedPointerHandle_21_5_hNull;
        return out;
    }
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(out, self);
    return out;
}
}   // namespace ns_TESObjectREFR_GetHandle

// @f4 0x140411460  shared/tesforms/world/TESObjectREFR.cpp:16281
namespace ns_TESObjectREFR_CullOrShowReferencesFunctor_operator_call {
struct Cls {
    uint8_t unk00[0x460];
};

extern "C" void* TESObjectREFR_CullOrShowReferencesFunctor_operator_call(Cls* self, void* apRef)
{
    if (apRef != nullptr) {
        void** vtable = *reinterpret_cast<void***>(apRef);
        void* result = reinterpret_cast<void* (__fastcall*)(void*)>(vtable[0x460 / 8])(apRef);
        if (result != nullptr) {
            void** vtable2 = *reinterpret_cast<void***>(apRef);
            void* result2 = reinterpret_cast<void* (__fastcall*)(void*)>(vtable2[0x460 / 8])(apRef);
            bool flag = (*reinterpret_cast<uint8_t*>(self) == 0);
            void** vtable3 = *reinterpret_cast<void***>(result2);
            reinterpret_cast<void (__fastcall*)(void*, bool)>(vtable3[0x168 / 8])(result2, flag);
        }
    }
    return reinterpret_cast<void*>(1);
}
}   // namespace ns_TESObjectREFR_CullOrShowReferencesFunctor_operator_call

// @f4 0x1404115c0  shared/tesforms/world/TESObjectREFR.cpp:8771
class TESObjectREFR;
void TESForm_SetInGameFormFlags(TESObjectREFR* reference, uint16_t flags, bool enabled);
bool TESForm_IsCreated(TESObjectREFR* reference);
void BGSLocation_ClearCreatedRef(TESObjectREFR* reference);

// src: TESObjectREFR::SetWantsDelete in CommonLibF4 and reference-handle cleanup callers.
void SetReferenceWantsDelete(TESObjectREFR* reference, bool wantsDelete)
{
    TESForm_SetInGameFormFlags(reference, 1, wantsDelete);
    if (wantsDelete && TESForm_IsCreated(reference))
        BGSLocation_ClearCreatedRef(reference);
}

// @f4 0x140411610  shared/tesforms/world/TESObjectREFR.cpp:8784
namespace ns_TESObjectREFR_AttachStaticAvoidNode {
struct TESObjectREFR {
    uint8_t unk00[0x10];
    uint32_t iFormFlags;
    void AttachStaticAvoidNode(bool condition, float value);
};


struct IStaticAvoidNodeManager {
    virtual void unk00();
    virtual void unk08(BSPathingLocation* event, float value, int flag);
    virtual void unk10(BSPathingLocation* event, float value, int flag);
};

extern void* BSTSingletonSDMBase_pinstanceS_Pathing;
extern IStaticAvoidNodeManager* BSTSingletonExplicit_IStaticAvoidNodeManager_QinstancePtr_pInstanceS;

void Pathing_MakePathingLocation_TESObjectREFR(void* source, BSPathingLocation* out, TESObjectREFR* self);
void BSPathingLocation_ResolveNavMeshLocation(BSPathingLocation* event);
void BSPathingLocation_dtor(BSPathingLocation* event);

void TESObjectREFR::AttachStaticAvoidNode(bool aAttach, float aRadius)
{
    if (aAttach) {
        uint32_t flags = iFormFlags;
        if ((uint8_t)(flags >> 0xB) & 1)
            return;
        BSPathingLocation pathingLoc;
        Pathing_MakePathingLocation_TESObjectREFR(BSTSingletonSDMBase_pinstanceS_Pathing, &pathingLoc, this);
        BSPathingLocation_ResolveNavMeshLocation(&pathingLoc);
        BSTSingletonExplicit_IStaticAvoidNodeManager_QinstancePtr_pInstanceS->unk08(&pathingLoc, aRadius, 1);
        BSPathingLocation_dtor(&pathingLoc);
    } else {
        BSPathingLocation pathingLoc;
        Pathing_MakePathingLocation_TESObjectREFR(BSTSingletonSDMBase_pinstanceS_Pathing, &pathingLoc, this);
        BSPathingLocation_ResolveNavMeshLocation(&pathingLoc);
        BSTSingletonExplicit_IStaticAvoidNodeManager_QinstancePtr_pInstanceS->unk10(&pathingLoc, aRadius, 1);
        BSPathingLocation_dtor(&pathingLoc);
    }
}
}   // namespace ns_TESObjectREFR_AttachStaticAvoidNode

// @f4 0x1404116d0  shared/tesforms/world/TESObjectREFR.cpp:16305
namespace ns_TESObjectREFR_GetDecalGroup {
// TESObjectREFR_GetDecalGroup: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct ExtraDataList {
    uint64_t unk00;  // 00

    void ExtraDataList_GetDecalGroup();
};

struct TESObjectREFR {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t mLock;  // 60
    uint64_t pSinksA_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pPendingRegistersA_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t pPendingUnregistersA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t data_pObjectReference;  // E0
    uint64_t unkE8;  // E8
    uint64_t pLoadedData;  // F0
    uint64_t pInventoryList;  // F8
    ExtraDataList* inner;  // 100

    void TESObjectREFR_GetDecalGroup();
};

void TESObjectREFR::TESObjectREFR_GetDecalGroup()
{
    inner->ExtraDataList_GetDecalGroup();
}
}   // namespace ns_TESObjectREFR_GetDecalGroup

// @f4 0x1404116f0  shared/tesforms/world/TESObjectREFR.cpp:16465
namespace ns_TESObjectREFR_IsSkyStaticRef {
extern "C" bool TESObjectSTAT_QIsSkyObject(void* self);

class TESBoundObject;
struct TESObjectREFR {
    uint8_t unk00[0xE0];
    TESBoundObject* data_pObjectReference;
};

extern "C" bool TESObjectREFR_IsSkyStaticRef(const TESObjectREFR* self)
{
    void* p = self->data_pObjectReference;
    if (p != nullptr) {
        void* r = (reinterpret_cast<uint8_t*>(p)[0x1A] == 0x24) ? p : nullptr;
        if (r != nullptr) {
            if (TESObjectSTAT_QIsSkyObject(r)) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_TESObjectREFR_IsSkyStaticRef

// @f4 0x1404117d0  shared/tesforms/world/TESObjectREFR.cpp:7795
namespace ns_TESObjectREFR_InitCollisionObject {
class TESObjectREFR;
struct TESBoundObject;
struct Result0;

class TESObjectREFR
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual Result0* V144();
	char pad08[0xd8];
	TESBoundObject* data_pObjectReference;
public:
    void InitCollisionObject();
};

struct TESBoundObject
{
	char pad00[0x1a];
	unsigned char cFormType;
};

struct Member8_Result0
{
	char data[0x8];
};

struct Result0
{
	char pad00[0x8];
	Member8_Result0 k8;
};

void BSFixedString_QLength(void*);

void TESObjectREFR::InitCollisionObject()
{
	if (data_pObjectReference->cFormType == 0x22)
	{
	Result0* r0 = V144();
	Result0* v0 = r0;
	if (v0)
	{
	BSFixedString_QLength(&r0->k8);
	return;
	}
	}
}
}   // namespace ns_TESObjectREFR_InitCollisionObject

// @f4 0x140411810  shared/tesforms/world/TESObjectREFR.cpp:8664
namespace ns_TESObjectREFR_NotifyObstacleManagerOn3DChange {
class NiAVObject;
extern "C" void* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
extern "C" void NavMeshObstacleManager_AddObstacleForReference(void* self, void* obj);
extern "C" void NavMeshObstacleManager_RemoveObstacleForReference(void* self, void* obj);
extern "C" void NavMeshObstacleManager_OnDoorRemove(void* self, void* obj);

struct TESObjectREFR {
    uint8_t unk00[0xe0];
    uint8_t* data_pObjectReference;
};

extern "C" void TESObjectREFR_NotifyObstacleManagerOn3DChange(TESObjectREFR* self, NiAVObject* ap3D)
{
    if (BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager == nullptr) {
        return;
    }
    if (self->data_pObjectReference == nullptr) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(self);
    typedef bool (*Fn_110)(TESObjectREFR*);
    bool al = reinterpret_cast<Fn_110>(vtbl[0x110 / 8])(self);
    if (al) {
        if (ap3D != nullptr) {
            NavMeshObstacleManager_AddObstacleForReference(BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager, self);
        } else {
            NavMeshObstacleManager_RemoveObstacleForReference(BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager, self);
        }
    }
    if (ap3D != nullptr) {
        return;
    }
    uint8_t* p = self->data_pObjectReference;
    if (p[0x1a] != 0x20) {
        return;
    }
    NavMeshObstacleManager_OnDoorRemove(BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager, self);
}
}   // namespace ns_TESObjectREFR_NotifyObstacleManagerOn3DChange

// @f4 0x140411ba0  shared/tesforms/world/TESObjectREFR.cpp:11712
namespace ns_TESObjectREFR_AddMoveChangeFlag {
struct LOADED_REF_DATA
{
    char pad[0x20];
    union
    {
        uint16_t flags;
        struct { uint16_t low:4; uint16_t bit4:1; } bits;
    };
    bool IsSet() const { return bits.bit4; }
};

class TESObjectREFR
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual bool Process(uint32_t mode);

    void TESObjectREFR_AddMoveChangeFlag();

    char pad[0xf0 - 8];
    LOADED_REF_DATA* data;
};

void TESObjectREFR::TESObjectREFR_AddMoveChangeFlag()
{
    if (!data) { Process(2); return; }
    if (!data->IsSet()) { if (Process(2)) data->flags |= 0x10; }
}
}   // namespace ns_TESObjectREFR_AddMoveChangeFlag

// @f4 0x1404120b0  shared/tesforms/world/TESObjectREFR.cpp:9425
namespace ns_TESObjectREFR_HasKeywordHelper {
class BGSKeyword;
class TBO_InstanceData;
extern "C" void* ExtraDataList_GetInstanceData(void* self);
extern "C" void* BGSKeywordForm_GetFormAsKeywordForm(void* self);
extern "C" void ExtraDataList_HasKeyWordOnAlias(void* self, void* a);

class TESBoundObject;
class ExtraDataList;
struct TESObjectREFR {
    uint8_t unk00[0xe0];
    TESBoundObject* data_pObjectReference;
    uint8_t unk_e8[0x18];
    ExtraDataList* spExtraList;
};

extern "C" void TESObjectREFR_HasKeywordHelper(TESObjectREFR* self, void* apKeyword, void* apData)
{
    void* rdi = apData;
    void* rsi = apKeyword;
    if (rdi == nullptr) {
        rdi = ExtraDataList_GetInstanceData(self->spExtraList);
    }
    void* rax = BGSKeywordForm_GetFormAsKeywordForm(self->data_pObjectReference);
    if (rax != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(rax) + 8);
        typedef bool (*Fn)(void*, void*, void*);
        bool ok = reinterpret_cast<Fn>(vtbl[1])(reinterpret_cast<uint8_t*>(rax) + 8, rsi, rdi);
        if (ok) {
            return;
        }
    }
    ExtraDataList_HasKeyWordOnAlias(self->spExtraList, rsi);
}
}   // namespace ns_TESObjectREFR_HasKeywordHelper

// @f4 0x140412240  shared/tesforms/world/TESObjectREFR.cpp:15620
namespace ns_TESObjectREFR_FreeLoadedData {
// src: PC_PDB_2019 0x140412240 (declaration types; members are read and written at byte offsets)

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
uint8_t* ExtraDataList_GetSayToExtra(uint8_t*);
void BSModelDB_HandleListHead_Clear(uint8_t*);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

void TESObjectREFR_FreeLoadedData(uint8_t* self)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    int32_t interlockedDecrement;
    uint64_t t3;
    uint8_t* sayToExtra;
    t0 = *(uint64_t *)&((fields::TESObjectREFR *)self)->pLoadedData;
    if ((t0 != (uint64_t)0)) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8);
        if ((t1 != (uint64_t)0)) {
            interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            if ((interlockedDecrement == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
            }
        }
        BSModelDB_HandleListHead_Clear((uint8_t*)t0);
        if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t0, false);
        *(uint64_t *)&((fields::TESObjectREFR *)self)->pLoadedData = (uint64_t)0;
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    t3 = *(uint64_t *)&((fields::TESObjectREFR *)self)->spExtraList_pPtr;
    sayToExtra = ExtraDataList_GetSayToExtra((uint8_t*)t3);
    if (((uint64_t)sayToExtra != (uint64_t)0)) {
        ((void (*)(uint8_t*, uint8_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x308))(self, (uint8_t)0x1);
    }
}
}   // namespace ns_TESObjectREFR_FreeLoadedData

// @f4 0x1404122e0  shared/tesforms/world/TESObjectREFR.cpp:14325
namespace ns_TESObjectREFR_SpeakSoundHelper {


namespace BSResource {
    // A resource path split into directory, file and extension.
    struct ID {
        ID(const char* apName);
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };
    const char* PrepareName(char* apBuffer, unsigned int auiBufferSize, const char* apName, const char* apPrefix);
}


class BSAudioManager {
public:
    void GetSoundHandleByFile(BSSoundHandle& arHandle, const BSResource::ID& arID, unsigned int auiFlags, unsigned char aucPriority, const char* apName);
};

// BSAudioManager::QPlatformInstance
BSAudioManager* BSAudioManager_QInstance();

class BGSDefaultObjectManager {
public:
    uint8_t pad00[0x620];
    BGSSoundOutput* pDefaultSoundOutput;
};


class TESObjectREFR : public TESForm {
public:
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk_4C();
    virtual void Unk_4D();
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
    virtual BGSScene* GetCurrentScene() const;   // slot 92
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
    virtual void Unk_70();
    virtual void Unk_71();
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
    virtual void Unk_8B();
    virtual NiAVObject* Get3D() const;   // slot 140

private:
    void SpeakSoundHelper(const char* apSoundFile, BSSoundHandle& arSoundHand, BGSSoundOutput* apOutputType, TESTopic* apTopic);
};

namespace TESAudio {
    void CategorizeVoice(TESObjectREFR& arRef, BSSoundHandle& arHandle, BGSScene* apScene, TESTopic* apTopic, const BGSSoundOutput* apOutput);
}

extern const char str_sound[7];   // "sound\\"

// src: PC_PDB_2019 0x1404122e0
void TESObjectREFR::SpeakSoundHelper(const char* apSoundFile, BSSoundHandle& arSoundHand, BGSSoundOutput* apOutputType, TESTopic* apTopic)
{
    if (apSoundFile) {
        if (!apOutputType)
            apOutputType = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pDefaultSoundOutput;
        struct {
            char acBuffer[0x104];
            const char* pName;
        } path;
        path.pName = BSResource::PrepareName(path.acBuffer, 0x104, apSoundFile, str_sound);
        BSResource::ID tmpID(path.pName);
        BSAudioManager_QInstance()->GetSoundHandleByFile(arSoundHand, tmpID, 0x91, 0x80, apSoundFile);
        arSoundHand.SetPriority(0x40);
        arSoundHand.SetOutputModel(apOutputType);
        arSoundHand.SetObjectToFollow(Get3D());
        TESAudio::CategorizeVoice(*this, arSoundHand, GetCurrentScene(), apTopic, apOutputType);
        arSoundHand.Play();
    }
}
}   // namespace ns_TESObjectREFR_SpeakSoundHelper

// @f4 0x140412510  shared/tesforms/world/TESObjectREFR.cpp:15705
namespace ns_AnimationUtils_SetBipTransform {
// src: PC_PDB_2019 NiPoint3 layout
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    NiPoint3& operator-=(const NiPoint3& point)
    {
        x -= point.x;
        y -= point.y;
        z -= point.z;
        return *this;
    }
};

// src: reasoned from the four-component rotation rows
class NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;

    NiPoint4& operator=(const NiPoint4& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        w = point.w;
        return *this;
    }
};

// src: reasoned from the rotation layout
class NiMatrix3
{
public:
    NiPoint4 m_akEntry[3];

    NiMatrix3& operator=(const NiMatrix3& matrix)
    {
        for (unsigned int row = 0; row < 3; ++row) {
            m_akEntry[row] = matrix.m_akEntry[row];
        }
        return *this;
    }
};

// src: reasoned from the transform layout
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiNode;
class NiTimeController;

// src: reasoned from the initialized update data
struct NiUpdateData
{
    float time;
    NiCamera* updateContext;
    void* controllerContext;
    unsigned int flags;

    NiUpdateData() : time(0.0f), updateContext(nullptr), controllerContext(nullptr), flags(0) {}
};

class NiObject : public NiRefObject
{
};

class NiObjectNET : public NiObject
{
private:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtraData;
};

// src: PC_PDB_2019 NiAVObject layout
class NiAVObject : public NiObjectNET
{
public:
    // src: reasoned names for unresolved virtual slots preceding UpdateWorldData
    virtual void UnresolvedVirtual02();
    virtual void UnresolvedVirtual03();
    virtual void UnresolvedVirtual04();
    virtual void UnresolvedVirtual05();
    virtual void UnresolvedVirtual06();
    virtual void UnresolvedVirtual07();
    virtual void UnresolvedVirtual08();
    virtual void UnresolvedVirtual09();
    virtual void UnresolvedVirtual10();
    virtual void UnresolvedVirtual11();
    virtual void UnresolvedVirtual12();
    virtual void UnresolvedVirtual13();
    virtual void UnresolvedVirtual14();
    virtual void UnresolvedVirtual15();
    virtual void UnresolvedVirtual16();
    virtual void UnresolvedVirtual17();
    virtual void UnresolvedVirtual18();
    virtual void UnresolvedVirtual19();
    virtual void UnresolvedVirtual20();
    virtual void UnresolvedVirtual21();
    virtual void UnresolvedVirtual22();
    virtual void UnresolvedVirtual23();
    virtual void UnresolvedVirtual24();
    virtual void UnresolvedVirtual25();
    virtual void UnresolvedVirtual26();
    virtual void UnresolvedVirtual27();
    virtual void UnresolvedVirtual28();
    virtual void UnresolvedVirtual29();
    virtual void UnresolvedVirtual30();
    virtual void UnresolvedVirtual31();
    virtual void UnresolvedVirtual32();
    virtual void UnresolvedVirtual33();
    virtual void UnresolvedVirtual34();
    virtual void UnresolvedVirtual35();
    virtual void UnresolvedVirtual36();
    virtual void UnresolvedVirtual37();
    virtual void UnresolvedVirtual38();
    virtual void UnresolvedVirtual39();
    virtual void UnresolvedVirtual40();
    virtual void UnresolvedVirtual41();
    virtual void UnresolvedVirtual42();
    virtual void UnresolvedVirtual43();
    virtual void UnresolvedVirtual44();
    virtual void UnresolvedVirtual45();
    virtual void UnresolvedVirtual46();
    virtual void UnresolvedVirtual47();
    virtual void UnresolvedVirtual48();
    virtual void UnresolvedVirtual49();
    virtual void UnresolvedVirtual50();
    virtual void UnresolvedVirtual51();

    // src: PC_PDB_2019 0x141ba40f0
    virtual void UpdateWorldData(NiUpdateData* updateData);

    // src: reasoned from the local and world transform fields
    const NiTransform& GetWorldTransform() const { return m_kWorld; }
    const NiPoint3& GetLocalTranslate() const { return m_kLocal.m_Translate; }
    void SetLocalTranslate(const NiPoint3& translation) { m_kLocal.m_Translate = translation; }
    void SetLocalRotate(const NiMatrix3& rotation) { m_kLocal.m_Rotate = rotation; }

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

// src: PC_PDB_2019 0x141d7f370
class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* object);
};

namespace AnimationUtils
{
// src: PC_PDB_2019 0x140412510
void SetBipTransform(NiAVObject* apObject, NiAVObject* apObjectNonAccum, NiPoint3& arDelta, bool abZeroZ)
{
    if (apObject && apObjectNonAccum && bhkNPCollisionObject::GetbhkNPCollisionObject(apObjectNonAccum)) {
        NiTransform transform;
        transform.m_Rotate = apObjectNonAccum->GetWorldTransform().m_Rotate;
        transform.m_Translate = apObjectNonAccum->GetWorldTransform().m_Translate;
        if (abZeroZ) {
            transform.m_Translate.z = apObject->GetLocalTranslate().z;
        }

        arDelta = transform.m_Translate;
        arDelta -= apObject->GetLocalTranslate();
        apObject->SetLocalTranslate(transform.m_Translate);
        apObject->SetLocalRotate(transform.m_Rotate);

        if (abZeroZ) {
            apObject->UpdateWorldData(nullptr);
            NiUpdateData UpdateData;
            apObject->UpdateWorldData(&UpdateData);
        }
    }
}
}
}   // namespace ns_AnimationUtils_SetBipTransform

// @f4 0x140412cb0  shared/tesforms/world/TESObjectREFR.cpp:14730
extern "C" uint16_t uiParentedMarkerSoundFadeTimeMS_uValue_str;
extern "C" void StartLoopingSoundOnRefr(void* self, uint16_t value);
extern "C" void StopLoopingSoundOnRefr(void* self, uint16_t value);
extern "C" void TESAudio_RegisterRepeaterRef(void* self);
extern "C" void TESAudio_UnregisterRepeaterRef(void* self);

extern "C" void RefrAudioUtils_ControlParentedMarkers(void* self, uint8_t flag, uint8_t useDefault)
{
    uint16_t value;
    if (useDefault) {
        value = 0;
    } else {
        value = uiParentedMarkerSoundFadeTimeMS_uValue_str;
    }
    if (flag) {
        StartLoopingSoundOnRefr(self, value);
        TESAudio_RegisterRepeaterRef(self);
    } else {
        StopLoopingSoundOnRefr(self, value);
        TESAudio_UnregisterRepeaterRef(self);
    }
}

// @f4 0x140412d00  shared/tesforms/world/TESObjectREFR.cpp:14774
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_RefrAudioUtils_InitRefrLoopingSound {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS


namespace RefrAudioUtils
{
    // src: PDB 1.10.155 - the looping sound started on one reference
    class RefrLoopingSoundEntry
    {
    public:
        long uiRefCount;                        // 0x00 (intrusive reference count)
        const BGSSoundDescriptorForm* pSound;   // 0x08
        float MaxDistSq;                        // 0x10
        bool Active;                            // 0x14

        RefrLoopingSoundEntry(const BGSSoundDescriptorForm* apSound, float afMaxDistSq, bool abActive)
            : uiRefCount(0), pSound(apSound), MaxDistSq(afMaxDistSq), Active(abActive)
        {
        }

        static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    };
}

// The map's value type: the smart pointer that keeps an entry alive while the map holds it.
struct RefrLoopingSoundEntryPtr
{
    RefrAudioUtils::RefrLoopingSoundEntry* pPtr;    // 0x00
};

// src: PDB 1.10.155 BSTScatterTableEntry<BSPointerHandle<TESObjectREFR>,BSTSmartPointer<RefrLoopingSoundEntry> >
// The key is the reference's handle, the value the entry's smart pointer, the chain link sits at 0x10.
struct RefrLoopingSoundTableEntry
{
    unsigned int iBits;             // 0x00 (BSPointerHandle<TESObjectREFR> key)
    unsigned int uiGap04;           // 0x04
    RefrLoopingSoundEntryPtr Value; // 0x08
    RefrLoopingSoundTableEntry* pNext;  // 0x10
};

// src: PDB 1.10.155 (BSTScatterTableKernel layout; the empty policy bases leave the gaps)
struct RefrLoopingSoundTable
{
    unsigned int uiGap00;                       // 0x00
    unsigned int uiSize;                        // 0x04
    unsigned int uiFree;                        // 0x08
    unsigned int uiLastFree;                    // 0x0c
    RefrLoopingSoundTableEntry* pTerminator;    // 0x10
    unsigned __int64 uiGap18;                   // 0x18
    RefrLoopingSoundTableEntry* pTable;         // 0x20
};


extern const float real_3f8ccccd;                    // 1.1f
extern const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;  // the null reference handle
extern BSSpinLock RefrAudioUtils_RefrLoopLock;                     // RefrAudioUtils::RefrLoopLock
extern unsigned char MemoryManager_Instance_cbuffer[];                // MemoryManager::Instance()'s buffer
extern unsigned int MemoryManager_Instance_uiinitFence;                   // MemoryManager::Instance()'s init fence
extern RefrLoopingSoundTable RefrAudioUtils_RefrLoopingSoundMap_at_8;          // RefrAudioUtils::RefrLoopingSoundMap


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetHandle(T* apObject);
};

// @f4-second-body 0x14000aac0
template <class T, class Manager>
inline BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > BSPointerHandleManagerInterface<T, Manager>::GetHandle(T* apObject)
{
    if (apObject && !(apObject->BSHandleRefObject::GetRefCount() & 0x3FF))
        return BSUntypedPointerHandle_21_5_hNull;
    return CreateHandle(apObject);
}

void BSCRC32_GenerateCRC_2(unsigned int& uiResult, unsigned int uiValue, unsigned int uiStart); // BSCRC32::GenerateCRC
const BGSSoundDescriptorForm* GetSoundForBaseObj(const TESObjectREFR& arRef);               // GetSoundForBaseObj
bool BGSSoundDescriptorForm_GetIsLoop(const BGSSoundDescriptorForm* pSound);                             // BGSSoundDescriptorForm::GetIsLoop
BSAudioManager* BSAudioManager_QInstance();                                                      // BSAudioManager::QInstance
void StartLoopingSoundOnRefr(TESObjectREFR& arRef, unsigned short usMode);                      // StartLoopingSoundOnRefr
bool BSTScatterTableKernel_SetAt_TESObjectREFR(RefrLoopingSoundTable* pTable, RefrLoopingSoundTableEntry* pEntries, unsigned int uiHash,
                   const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& refKey,
                   const RefrLoopingSoundEntryPtr& spValue, NoOpPreviousValueFunctor& prevValue);  // SetAt
void BSTScatterTableBase_Rehash_RefrAudioUtils(RefrLoopingSoundTable* pTable);                                    // Rehash
void MemoryManager_UpdateInitState(unsigned char* pBuffer, unsigned int* puiInitFence);               // MemoryManager::UpdateInitState
void MemoryManager_Deallocate(unsigned char* pBuffer, void* pMemory, bool bAligned);             // MemoryManager::Deallocate

namespace RefrAudioUtils
{
    void InitRefrLoopingSound(TESObjectREFR& arRef);
}

typedef RefrAudioUtils::RefrLoopingSoundEntry LoopEntry;
static_assert(sizeof(LoopEntry)==24, "loop size");
static_assert(offsetof(LoopEntry,uiRefCount)==0, "reference count");
static_assert(offsetof(LoopEntry,pSound)==8, "descriptor");
static_assert(offsetof(LoopEntry,MaxDistSq)==16, "distance");
static_assert(offsetof(LoopEntry,Active)==20, "active flag");
static_assert(sizeof(RefrLoopingSoundTableEntry)==24, "slot stride");
static_assert(offsetof(RefrLoopingSoundTableEntry,pNext)==16, "link");
static_assert(offsetof(RefrLoopingSoundTable,pTable)==32, "slots");
static_assert(offsetof(RefrLoopingSoundTable,uiSize)==4, "capacity");
static inline unsigned int HashLoopHandle(unsigned int bits)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_2(hash,bits,0);
    return hash;
}
// src: PC_PDB_2019 0x140412d00
// Starts the looping sound the reference's base object asks for and records it in the looping sound map.
void RefrAudioUtils::InitRefrLoopingSound(TESObjectREFR& arRef)
{
    RefrAudioUtils_RefrLoopLock.Lock();

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > refHndl =
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(&arRef);

    // Q14: Keep the lookup key in its handle type and refresh it after retaining the entry.
    BSUntypedPointerHandle<21, 5> lookupKey = refHndl;
    const unsigned int aiCRC = HashLoopHandle(lookupKey.iBits);

    RefrLoopingSoundTableEntry* pExisting = nullptr;  // Q14: entry found by the walk, kept for the bytes (the PDB lists no such local)
    RefrLoopingSoundTableEntry* pTable = RefrAudioUtils_RefrLoopingSoundMap_at_8.pTable;
    if (pTable != nullptr)
    {
        RefrLoopingSoundTableEntry* pEntry = &pTable[aiCRC & (RefrAudioUtils_RefrLoopingSoundMap_at_8.uiSize - 1)];
        if (pEntry != nullptr && pEntry->pNext != nullptr)
        {
            do
            {
                if (pEntry->iBits == lookupKey.iBits)
                {
                    pExisting = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (pEntry == nullptr)
                {
                    break;
                }
            } while (pEntry != RefrAudioUtils_RefrLoopingSoundMap_at_8.pTerminator);
        }
    }

    if (pExisting == nullptr)
    {
        const BGSSoundDescriptorForm* pSound = GetSoundForBaseObj(arRef);
        if (pSound != nullptr)
        {
            float fMaxAudibleDistance = pSound->GetMaxAudibleDistance() * real_3f8ccccd;
            float fMaxDistSq = fMaxAudibleDistance * fMaxAudibleDistance;
            bool bActive = fMaxDistSq >= BSAudioManager_QInstance()->GetListenerDistanceSq(arRef.data.Location);

            if (BGSSoundDescriptorForm_GetIsLoop(pSound))
            {
                if (bActive)
                    StartLoopingSoundOnRefr(arRef, 0);

                RefrAudioUtils::RefrLoopingSoundEntry* pEntry =
                    new RefrAudioUtils::RefrLoopingSoundEntry(pSound, fMaxDistSq, bActive);

                RefrLoopingSoundEntryPtr newEntry;
                newEntry.pPtr = pEntry;
                if (pEntry != nullptr)
                {
                    _InterlockedIncrement(&pEntry->uiRefCount);
                    lookupKey = refHndl;
                }

                const unsigned int insertHash = HashLoopHandle(lookupKey.iBits);
                NoOpPreviousValueFunctor prevValue;
                while (!BSTScatterTableKernel_SetAt_TESObjectREFR(&RefrAudioUtils_RefrLoopingSoundMap_at_8, RefrAudioUtils_RefrLoopingSoundMap_at_8.pTable, insertHash, refHndl, newEntry, prevValue))
                {
                    BSTScatterTableBase_Rehash_RefrAudioUtils(&RefrAudioUtils_RefrLoopingSoundMap_at_8);
                }

                if (pEntry != nullptr && _InterlockedDecrement(&pEntry->uiRefCount) == 0)
                {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pEntry, false);
                }
            }
            else if (bActive)
            {
                StartLoopingSoundOnRefr(arRef, 0);
            }
        }
    }

    RefrAudioUtils_RefrLoopLock.Unlock();
}
static_assert(offsetof(RefrLoopingSoundTableEntry, iBits) == 0, "RefrLoopingSoundTableEntry iBits");
static_assert(offsetof(RefrLoopingSoundTableEntry, Value) == 8, "RefrLoopingSoundTableEntry Value");
static_assert(offsetof(RefrLoopingSoundTable, pTerminator) == 16, "RefrLoopingSoundTable pTerminator");
static_assert(sizeof(RefrLoopingSoundEntryPtr) == 8, "RefrLoopingSoundEntryPtr size");

}   // namespace ns_RefrAudioUtils_InitRefrLoopingSound
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x140413120  shared/tesforms/world/TESObjectREFR.cpp:14820
namespace ns_RefrAudioUtils_UpdateRefrLoopingSounds {
extern BSSpinLock RefrAudioUtils_RefrLoopLock;
extern uint32_t RefrAudioUtils_RefrLoopLock_uiLockCount;
extern uint8_t RefrAudioUtils_RefrLoopingSoundMap_at_8;

void BSSpinLock_Lock(BSSpinLock* lock, int flags);
void BSTScatterTableBase_ConditionalRemoveImpl_RefrAudioUtils(void* object, uint64_t* out);

void RefrAudioUtils_UpdateRefrLoopingSounds()
{
    BSSpinLock_Lock(&RefrAudioUtils_RefrLoopLock, 0);

    uint64_t scratch;
    BSTScatterTableBase_ConditionalRemoveImpl_RefrAudioUtils(&RefrAudioUtils_RefrLoopingSoundMap_at_8, &scratch);

    uint32_t count = RefrAudioUtils_RefrLoopLock_uiLockCount;
    uint32_t next = count - 1;
    if (next == 0)
    {
        RefrAudioUtils_RefrLoopLock.owningThread = next;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&RefrAudioUtils_RefrLoopLock_uiLockCount, next, count);
    }
    else
    {
        _InterlockedDecrement((long*)&RefrAudioUtils_RefrLoopLock_uiLockCount);
    }
}
}   // namespace ns_RefrAudioUtils_UpdateRefrLoopingSounds

// @f4 0x140413180  shared/tesforms/world/TESObjectREFR.cpp:14853
extern long RefrAudioUtils_RefrLoopLock;
extern long RefrAudioUtils_RefrLoopLock_uiLockCount;
extern uint8_t RefrAudioUtils_RefrLoopingSoundMap_at_8[];

void BSSpinLock_Lock(long*, int);
void BSTScatterTableBase_KillTable_lambda_d477fbaf(uint8_t*, uint8_t*, bool);

void RefrAudioUtils_RevertRefrLoopingSounds()
{
    BSSpinLock_Lock(&RefrAudioUtils_RefrLoopLock, 0);
    uint8_t storage[8];
    BSTScatterTableBase_KillTable_lambda_d477fbaf(RefrAudioUtils_RefrLoopingSoundMap_at_8, storage, true);
    long count = RefrAudioUtils_RefrLoopLock_uiLockCount;
    long remaining = count - 1;
    if (remaining == 0)
    {
        RefrAudioUtils_RefrLoopLock = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&RefrAudioUtils_RefrLoopLock_uiLockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&RefrAudioUtils_RefrLoopLock_uiLockCount);
    }
}

// @f4 0x140413210  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int TESObjectREFR_lambda_12ff0d54_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x140413240  shared/tesforms/character/BGSBaseAlias.h:166
namespace ns_TESObjectREFR_lambda_12ff0d54_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int TESObjectREFR_lambda_12ff0d54_helper_func_cdecl(BGSBaseAlias* apAlias)
{
    if (apAlias != NULL) {
        apAlias->close();
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_12ff0d54_helper_func_cdecl

// @f4 0x140413280  shared/extradata/ExtraInitActions.h:136
class TESObjectREFR_lambda_0f865b12_operator_call_Visitor
{
public:
    virtual void Unk000();    virtual void Visit(void* object); // 0x8
};

// Reasoned: presents the held object to a visitor; returns true.
struct TESObjectREFR_lambda_0f865b12_operator_call_Ref
{
    void* object;
    bool TESObjectREFR_lambda_0f865b12_operator_call(TESObjectREFR_lambda_0f865b12_operator_call_Visitor* visitor);
};

bool TESObjectREFR_lambda_0f865b12_operator_call_Ref::TESObjectREFR_lambda_0f865b12_operator_call(TESObjectREFR_lambda_0f865b12_operator_call_Visitor* visitor)
{
    visitor->Visit(object);
    return true;
}

// @f4 0x1404132b0  shared/extradata/ExtraInitActions.h:139
namespace ns_TESObjectREFR_lambda_4ddae766_operator_call {
struct InitActionI
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Visit(void* object);
};

struct ObjectHolder
{
    void* object;
};

// Hands the held object to the visitor; always reports success.
bool TESObjectREFR_lambda_4ddae766_operator_call(ObjectHolder* holder, InitActionI* arAction)
{
    arAction->Visit(holder->object);
    return true;
}
}   // namespace ns_TESObjectREFR_lambda_4ddae766_operator_call

// @f4 0x1404132e0  shared/extradata/ExtraInitActions.h:150
class TESObjectREFR_lambda_3d87b4a0_operator_call_Visitor
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();    virtual void Visit(void* object); // 0x28
};

// Reasoned: presents the held object to a visitor; returns true.
struct TESObjectREFR_lambda_3d87b4a0_operator_call_Ref
{
    void* object;
    bool TESObjectREFR_lambda_3d87b4a0_operator_call(TESObjectREFR_lambda_3d87b4a0_operator_call_Visitor* visitor);
};

bool TESObjectREFR_lambda_3d87b4a0_operator_call_Ref::TESObjectREFR_lambda_3d87b4a0_operator_call(TESObjectREFR_lambda_3d87b4a0_operator_call_Visitor* visitor)
{
    visitor->Visit(object);
    return true;
}

// @f4 0x140413340  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:450
namespace ns_hknpClosestPointFuncs_convexVsConvex_TESObjectREFR {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    hkRefCountedProperties* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};


class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};


struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f g_vectorfConstants_2_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_38_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_3_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_33_m128_f32_0;
extern "C" const float real_3fb33333;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


namespace anon {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x140413340
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_38_m128_f32_0);
        hkVector4f hi; hi.setXYZ_W(g_vectorfConstants_3_m128_f32_0, g_vectorfConstants_33_m128_f32_0);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = real_3fb33333;
        input.m_coreCollisionTolerance.m_real = g_vectorfConstants_33_m128_f32_0.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon
}   // namespace ns_hknpClosestPointFuncs_convexVsConvex_TESObjectREFR

// @f4 0x140413da0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:588
namespace ns_hknpClosestPointFuncs_externMeshVsShape_TESObjectREFR {
class hknpCollisionQueryCollector;
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct hknpShapeKeyPath
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// The query being run (0x38 bytes).
class hknpCollisionFilter;
class hknpShape;
class hknpBody;
struct hknpClosestPointsQuery
{
    hknpCollisionFilter* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    hknpBody* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
class hkTransformf;
class hknpShapeKeyMask;
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    hknpBody* unk00;                // 0x00
    hknpShape* unk08;                // 0x08
    hknpShape* unk10;                // 0x10
    hknpShapeKeyPath path;     // 0x18
    hkTransformf* unk20;                // 0x20
    hknpShapeKeyMask* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

void hknpTriangleShape_setVertices(ChildShape* child, ChildData* data, ChildData* out0,
                   ChildData* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker* walker, hknpClosestPointsQuery* query, hknpShapeQueryInfo* context,
                   const Filter* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape_TESObjectREFR(Walker* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
                   const Filter* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    Shape* shape = (Shape*)query.shape;
    ChildCollection* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData triangleVertices;
        children->GetChild(i, &triangleVertices);
        ChildShape* child = queryContext->childShape;
        ChildBounds bounds;
        hknpTriangleShape_setVertices(child, &triangleVertices, &bounds.lower, &bounds.upper);
        child->filterInfo = targetShape->filterInfo;

        hknpShapeQueryInfo triangleShapeInfo(queryShapeInfo);
        triangleShapeInfo.path.Append(i, shape->keyBits);

        hknpClosestPointsQuery childQuery = query;
        childQuery.shape = child;

        if (queryContext->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            queryContext->listener->OnChild(childKey, 4, queryShapeInfo.unk00, queryShapeInfo.unk08, shape, triangleShapeInfo.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext->dispatcher, queryContext, &childQuery, &triangleShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_externMeshVsShape_TESObjectREFR

// @f4 0x140413fe0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:635
namespace ns_hknpClosestPointFuncs_compoundVsShape_TESObjectREFR {
class hknpCollisionQueryCollector;
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransformf {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransformf& a, const hkTransformf& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransformf& out, const hkTransformf& aTb, const hkTransformf& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)
extern const hkVector4 g_vectorfConstants_35_m128_f32_0;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransformf m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};


// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransformf*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
};


struct hknpClosestPointsQuery {
    uint64_t m_filter;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t m_body;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void overrideInitialFilterData();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransformf& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape_TESObjectREFR(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const void* targetShapeFilterData, const void* targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)query.m_shape;
    for (hknpStaticCompoundShape::Iterator iter(*shape); iter.isValid(); iter.next()) {
        const hknpShapeInstance& instance = shape->m_instances[iter.getIndex()];

        hkTransformf queryChildToTarget;
        queryChildToTarget.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransformf queryChildToWorld;
        SetMul(queryChildToWorld, *queryShapeInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceShapeInfo = queryShapeInfo;
        instanceShapeInfo.m_shapeKeyPath.appendSubKey(iter.getIndex(), shape->m_numShapeKeyBits);
        instanceShapeInfo.m_shapeToWorld = &queryChildToWorld;
        instanceShapeInfo.m_shapeAabb = 0;
        instanceShapeInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 scale = instance.m_scale.m_quad;
        __m128 diff = _mm_sub_ps(scale, g_vectorfConstants_3_m128_f32_0.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, g_vectorfConstants_35_m128_f32_0.m_quad)) & 7) != 7) {
            instanceShapeInfo.m_shapeIsScaled = 1;
            instanceShapeInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceShapeInfo.m_shapeScale.m_quad = scale;
            instanceShapeInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        hknpClosestPointsQuery childQuery = query;
        childQuery.m_shape = childShape;
        if (queryContext->m_shapeTagCodec)
            queryContext->m_shapeTagCodec->decode(instance.m_shapeTag, 4, queryShapeInfo.m_body, queryShapeInfo.m_rootShape, shape,
                instanceShapeInfo.m_shapeKeyPath.m_key, childShape, &childQuery.m_filterData);

        queryContext->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext, childQuery, instanceShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
            queryChildToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_TESObjectREFR

// @f4 0x140414320  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:694
namespace ns_hknpClosestPointFuncs_compoundVsCompound_TESObjectREFR {
struct hknpCollisionQueryContext;
void hknpClosestPointFuncs_getClosestPointsFlipped_TESObjectREFR(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_TESObjectREFR(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_TESObjectREFR(hknpCollisionQueryContext* queryContext, DispatchSource* query, void* queryShapeInfo, DispatchField* targetShape, uint64_t targetShapeFilterData, uint64_t targetShapeInfo, uint64_t queryToTarget, bool queryAndTargetSwapped, uint64_t collector)
{
    if (query->unknown020->unknown012 > targetShape->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_TESObjectREFR(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    else
        hknpClosestPointFuncs_compoundVsShape_TESObjectREFR(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsCompound_TESObjectREFR
