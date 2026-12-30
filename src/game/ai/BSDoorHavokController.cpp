// Functions of game/ai/BSDoorHavokController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <stdint.h>
#include "shared/ManagedObject.h"
#include "types/NiRTTI.h"

// @f4 0x140e90a80  game/ai/BSDoorHavokController.cpp:170
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned short u10;
};

void NiTimeController_CopyMembers();

void BSDoorHavokController_CopyMembers(void*, Arg1* apArg1)
{
	NiTimeController_CopyMembers();
	apArg1->u10 = apArg1->u10 & 0xfff7;
}

// @f4 0x140e90ab0  game/ai/BSDoorHavokController.cpp:40
namespace ns_BSDoorHavokController_ctor {
struct BSDoorHavokController
{
	void** pVtable;
	char pad08[0x40];
	unsigned char bFirst;
};
extern void* BSDoorHavokController_vftable[];
void NiTimeController_ctor(BSDoorHavokController* apThis);

BSDoorHavokController* BSDoorHavokController_ctor(BSDoorHavokController* apThis)
{
	NiTimeController_ctor(apThis);
	apThis->pVtable = BSDoorHavokController_vftable;
	apThis->bFirst = 0;
	return apThis;
}
}   // namespace ns_BSDoorHavokController_ctor

// @f4 0x140e90b00  game/ai/BSDoorHavokController.cpp:52
namespace ns_BSDoorHavokController_AttachController {
extern "C" void* NiObjectNET_GetController(void* self, void* type);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t align, bool a);
extern "C" void NiTimeController_ctor(void* self);
extern "C" void* BSDoorHavokController_ms_RTTI;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint8_t BSDoorHavokController_vftable;

struct TESObjectREFR {
    uint8_t unk00[0x10];
    uint16_t flags;
    uint8_t unk12[0x36];
    uint8_t unk48;
};

extern "C" void BSDoorHavokController_AttachController(TESObjectREFR* apDoor)
{
    if (apDoor == nullptr) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(apDoor);
    void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(apDoor);
    if (r == nullptr) {
        return;
    }
    void** vtbl2 = *reinterpret_cast<void***>(r);
    void* obj = reinterpret_cast<void*(*)(void*)>(vtbl2[4])(r);
    if (obj == nullptr) {
        return;
    }
    void* found = NiObjectNET_GetController(obj, &BSDoorHavokController_ms_RTTI);
    if (found != nullptr) {
        *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(found) + 0x10) |= 8;
        *(reinterpret_cast<uint8_t*>(found) + 0x48) = 1;
        return;
    }
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, false);
    void* nb;
    if (mem != nullptr) {
        NiTimeController_ctor(mem);
        *(reinterpret_cast<uint8_t*>(mem) + 0x48) = 0;
        *reinterpret_cast<void**>(mem) = &BSDoorHavokController_vftable;
        nb = mem;
    } else {
        nb = nullptr;
    }
    void** nvtbl = *reinterpret_cast<void***>(nb);
    reinterpret_cast<void(*)(void*, void*)>(nvtbl[0x2b])(nb, obj);
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(nb) + 0x10) |= 8;
    *(reinterpret_cast<uint8_t*>(nb) + 0x48) = 1;
}
}   // namespace ns_BSDoorHavokController_AttachController

// @f4 0x140e90bf0  game/ai/BSDoorHavokController.cpp:83
namespace ns_BSDoorHavokController_Update {
struct NiObject {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual __int64 s4();
};

extern unsigned char imp_LeaveCriticalSection[];
extern unsigned char imp_EnterCriticalSection[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
extern unsigned char FixedStrings_strOpenString;
extern unsigned char FixedStrings_strCloseString[];
extern unsigned char DoorsToReenable[];
extern unsigned char DoorsToReenable_m_pkNext[];
extern unsigned char BSDoorHavokController_ListCritSection[];
extern "C" __int64 NiControllerManager_GetSequenceByName(__int64, __int64);
extern "C" __int64 TESObjectREFR_FindReferenceFor3D(__int64);
extern "C" __int64 MemoryManager_Allocate(__int64, int, int, int);
__declspec(noalias) void MemoryManager_UpdateInitState(__int64, __int64);
extern "C" __int64 NiControllerManager_GetNiControllerManager(__int64);

void BSDoorHavokController_Update(__int64 self, int unusedArg2)
{
    unsigned int v1004;

    unsigned char v1006;
    __int64 v1008;
    __int64 v1014;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 niControllerManager;

    __int64 v1040;

    __int64 sequenceByName;
    __int64 v1055;

    __int64 sequenceByName2;
    unsigned int v1070;
    __int64 v1071;
    __int64 referenceFor3D;

    __int64 v1086;
    __int64 v1100;
    __int64 v1101;
    unsigned int v1115;
    __int64 v1116;
    unsigned int v1117;
    unsigned int v1118;
    __int64 allocate;
    __int64 v1133;
    __int64 v1132;
    __int64 v1134;
    __int64 v1135;
    unsigned char t1;
    v1004 = (unsigned int)(*(unsigned char*)((char*)((__int64)(self)) + 16));

    v1006 = (unsigned char)((unsigned char)(v1004) >> (unsigned char)3);
    t1 = (v1006 & (unsigned char)1);
    if ((v1006 & t1) != (unsigned char)0) {
        if ((unsigned char)*(unsigned char*)((char*)((__int64)(self)) + 72) != (unsigned char)0) {
            *(unsigned char*)((char*)((__int64)(self)) + 72) = (unsigned char)((unsigned char)0);
            return;
        }
        v1008 = (__int64)((*(__int64*)((char*)((__int64)(self)) + 56)));
        if (v1008 != (__int64)0) {
            (*(__int64*)((char*)(v1008)));
            v1014 = (__int64)((NiObject*)(v1008))->s4();
            v1023 = (__int64)(v1014);
            if (v1014 == (__int64)0) goto LocalL;
            if ((unsigned short)*(unsigned short*)((char*)(v1014) + 306) <= (unsigned short)0) goto LocalL;
            auto t2 = *(__int64*)((char*)(v1014) + 296);
            v1024 = (__int64)(t2);
            v1025 = (__int64)(*(__int64*)((char*)(v1024)));
            goto LCopy;
        }
        v1023 = (unsigned int)((int)0);
        LocalL:;
        v1025 = (unsigned int)((unsigned int)0);
        LCopy:;
        niControllerManager = (__int64)NiControllerManager_GetNiControllerManager((__int64)(v1025));

        if (niControllerManager != (__int64)0) {
            v1040 = (__int64)((__int64)(&FixedStrings_strOpenString));

            sequenceByName = (__int64)NiControllerManager_GetSequenceByName((__int64)(niControllerManager), (__int64)(v1040));
            if (sequenceByName != (__int64)0) {
                if ((int)*(int*)((char*)(sequenceByName) + 104) != (int)1) {
                    v1055 = (__int64)((__int64)FixedStrings_strCloseString);

                    sequenceByName2 = (__int64)NiControllerManager_GetSequenceByName((__int64)(niControllerManager), (__int64)(v1055));
                    if (sequenceByName2 != (__int64)0) {
                        if ((int)*(int*)((signed char*)(sequenceByName2) + 104) != (int)1) {
                            v1070 = (unsigned int)((int)65527);
                            v1071 = (__int64)(v1023);
                            *(unsigned short*)((char*)(self) + 16) &= (unsigned short)(v1070);
                            referenceFor3D = (__int64)TESObjectREFR_FindReferenceFor3D((__int64)(v1071));

                            if (referenceFor3D != (__int64)0) {
                                v1086 = (__int64)((__int64)BSDoorHavokController_ListCritSection);
                                ((void (*)(__int64))((__int64)(*(__int64*)imp_EnterCriticalSection)))((__int64)(v1086));
                                if ((__int64)(*(__int64*)DoorsToReenable) != (__int64)0) {
                                    if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
                                        v1100 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
                                        v1101 = ((__int64)MemoryManager_Instance_cbuffer);
                                        MemoryManager_UpdateInitState((__int64)(v1101), (__int64)(v1100));
                                    }
                                    v1115 = (int)((unsigned int)0);
                                    v1116 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                                    v1117 = (unsigned int)((unsigned int)0);
                                    v1118 = (unsigned int)(v1115 + (unsigned int)16);
                                    allocate = (__int64)MemoryManager_Allocate((__int64)(v1116), (int)((int)(v1118)), (int)((int)(v1117)), (int)((int)(v1115)));
                                    v1132 = (__int64)(allocate);
                                    if (allocate != (__int64)0) {
                                        v1133 = (__int64)((__int64)(*(__int64*)DoorsToReenable));
                                        *(__int64*)((char*)(allocate) + 8) = (__int64)((__int64)0);
                                        *(__int64*)((char*)(allocate)) = (__int64)(v1133);
                                    } else {
                                        v1132 = (unsigned int)((unsigned int)0);
                                    }
                                    v1134 = (__int64)((__int64)(*(__int64*)DoorsToReenable_m_pkNext));
                                    *(__int64*)((char*)(v1132) + 8) = (__int64)(v1134);
                                    *(__int64*)DoorsToReenable_m_pkNext = (__int64)(v1132);
                                }
                                *(__int64*)DoorsToReenable = (__int64)(referenceFor3D);
                                v1135 = (__int64)((__int64)BSDoorHavokController_ListCritSection);
                                ((void (*)(__int64))((__int64)(*(__int64*)imp_LeaveCriticalSection)))((__int64)(v1135));
                            }
                        }
                    }
                }
            }
        }
    }
    return;
}
}   // namespace ns_BSDoorHavokController_Update

// @f4 0x140e90d70  game/ai/BSDoorHavokController.cpp:130
namespace ns_BSDoorHavokController_ReenableDoors {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();
void BSSimpleList_TESObjectREFR_dtor(BSSimpleList<class TESObjectREFR*>* node) throw();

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
    virtual void v112();
    virtual void v113();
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
    virtual void Reenable();
};

extern BSSimpleList<TESObjectREFR*> DoorsToReenable;   // DoorsToReenable

class BSDoorHavokController
{
public:
    static void ReenableDoors();
};

// src: PC_PDB_2019 0x140e90d70
void BSDoorHavokController::ReenableDoors()
{
    BSSimpleList<TESObjectREFR*>* node = DoorsToReenable.m_pkNext;
    TESObjectREFR* item = DoorsToReenable.m_item;
    while (node || item)
    {
        item->Reenable();
        node = DoorsToReenable.m_pkNext;
        if (node)
        {
            DoorsToReenable.m_pkNext = node->m_pkNext;
            DoorsToReenable.m_item = node->m_item;
            node->m_pkNext = 0;
            BSSimpleList_TESObjectREFR_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(node, false);
        }
        else
        {
            DoorsToReenable.m_item = 0;
        }
        item = DoorsToReenable.m_item;
        node = DoorsToReenable.m_pkNext;
    }
}
}   // namespace ns_BSDoorHavokController_ReenableDoors

// @f4 0x140e90e20  game/ai/BSDoorHavokController.cpp:144
namespace ns_BSDoorHavokController_ReleaseDoor {
// src: PC_PDB_2019 0x140e90e20
class TESObjectREFR;extern BSSimpleList<TESObjectREFR*>DoorsToReenable;
extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Heap MemoryManager_Instance_cbuffer;void BSSimpleList_TESObjectREFR_dtor(BSSimpleList<TESObjectREFR*>*);
class BSDoorHavokController:public BSSimpleList<TESObjectREFR*>{public:static void ReleaseDoor(TESObjectREFR*);};
void BSDoorHavokController::ReleaseDoor(TESObjectREFR*apDoor){if(apDoor){BSSimpleList<TESObjectREFR*>*next=DoorsToReenable.m_pkNext;if(next||DoorsToReenable.m_item){BSSimpleList<TESObjectREFR*>*current=&DoorsToReenable;BSSimpleList<TESObjectREFR*>*previous=current;while(current){if(current->m_item==apDoor)break;previous=current;current=current->m_pkNext;}if(current){if(current==&DoorsToReenable){if(next){DoorsToReenable.m_pkNext=next->m_pkNext;DoorsToReenable.m_item=next->m_item;next->m_pkNext=0;BSSimpleList_TESObjectREFR_dtor(next);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(next,false);}else DoorsToReenable.m_item=0;}else{previous->m_pkNext=current->m_pkNext;current->m_pkNext=0;BSSimpleList_TESObjectREFR_dtor(current);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(current,false);}}}
}}
}   // namespace ns_BSDoorHavokController_ReleaseDoor

// @f4 0x140e90f50  game/ai/BSDoorHavokController.cpp:152
struct T {
    virtual void t0();
    virtual void t1();
    virtual void t2();
    virtual void t3();
    virtual void* r4();
};
struct A {
    void* unk00; void* unk08; void* unk10; void* unk18;
    void* unk20; void* unk28; void* unk30;
    T* unk38;
};
bool BSDoorHavokController_TargetIsRequiredType(A* self) {
    T* t = self->unk38;
    return t ? t->r4() != nullptr : false;
}

// @f4 0x140e90f90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSDoorHavokController_lambda_dc15e7d0_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BSDoorHavokController_lambda_dc15e7d0_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSDoorHavokController_lambda_dc15e7d0_operator_call

// @f4 0x140e91010  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSDoorHavokController_lambda_ad5662b7_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BSDoorHavokController_lambda_ad5662b7_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSDoorHavokController_lambda_ad5662b7_operator_call

// @f4 0x140e910a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDoorHavokController_lambda_92620c8a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSDoorHavokController_lambda_92620c8a_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSDoorHavokController_lambda_92620c8a_operator_call

// @f4 0x140e910f0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSDoorHavokController_lambda_92620c8a_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140e91170  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDoorHavokController_lambda_bda9dc37_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BSDoorHavokController_lambda_bda9dc37_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSDoorHavokController_lambda_bda9dc37_operator_call

// @f4 0x140e91190  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDoorHavokController_lambda_bda9dc37_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BSDoorHavokController_lambda_bda9dc37_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BSDoorHavokController_lambda_bda9dc37_helper_func_cdecl

// @f4 0x140e911c0
namespace ns_BSDoorHavokController_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiTimeController_dtor(void* object);

// src: RTTI (BSDoorHavokController, vtable slot 0 is its scalar deleting destructor)
class BSDoorHavokController
{
public:
	virtual ~BSDoorHavokController() { NiTimeController_dtor(this); }

	void* BSDoorHavokController_scalar_deleting_dtor(unsigned int flags);
};

void* BSDoorHavokController::BSDoorHavokController_scalar_deleting_dtor(unsigned int flags)
{
	this->BSDoorHavokController::~BSDoorHavokController();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSDoorHavokController_scalar_deleting_dtor

// @f4 0x140e91220  game/ai/BSDoorHavokController.h:45
namespace ns_BSDoorHavokController_GetRTTI {
extern const NiRTTI BSDoorHavokController_ms_RTTI;

class BSDoorHavokController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDoorHavokController::GetRTTI() const
{
    return &BSDoorHavokController_ms_RTTI;
}
}   // namespace ns_BSDoorHavokController_GetRTTI

// @f4 0x142aa9400  game/ai/BSDoorHavokController.cpp:33
namespace ns_init_BSDoorHavokController_ListCritSection {
extern unsigned char BSDoorHavokController_ListCritSection[];
extern unsigned char atexit_BSDoorHavokController_ListCritSection[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_BSDoorHavokController_ListCritSection()
{
    InitializeCriticalSection(&BSDoorHavokController_ListCritSection);
    atexit_atonexit((void (*)())&atexit_BSDoorHavokController_ListCritSection);
}
}   // namespace ns_init_BSDoorHavokController_ListCritSection

// @f4 0x142aa9450  game/ai/BSDoorHavokController.cpp:36
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSDoorHavokController_ms_RTTI;
extern uint8_t NiTimeController_ms_RTTI;
}

// src: string BSDoorHavokController; registers this Gamebryo type.
void RegisterType_BSDoorHavokController()
{
    NiRTTI_ctor(&BSDoorHavokController_ms_RTTI, "BSDoorHavokController", &NiTimeController_ms_RTTI);
}

// @f4 0x142aa9470  game/ai/BSDoorHavokController.cpp:31
namespace ns_init_DoorsToReenable {
void atexit_DoorsToReenable();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_DoorsToReenable()
{
    atexit_atonexit(atexit_DoorsToReenable);
}
}   // namespace ns_init_DoorsToReenable

// @f4 0x142aa9480  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSDoorHavokController[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSDoorHavokController()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSDoorHavokController, 0);
}

// @f4 0x142bdff90
namespace ns_atexit_BSDoorHavokController_ListCritSection {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION BSDoorHavokController_ListCritSection;

void atexit_BSDoorHavokController_ListCritSection()
{
    DeleteCriticalSection(&BSDoorHavokController_ListCritSection);
}
}   // namespace ns_atexit_BSDoorHavokController_ListCritSection

// @f4 0x142bdffc0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DoorsToReenable;
void BSSimpleList_TESObjectREFR_dtor(void *object);

void atexit_DoorsToReenable() { BSSimpleList_TESObjectREFR_dtor(&DoorsToReenable); }
