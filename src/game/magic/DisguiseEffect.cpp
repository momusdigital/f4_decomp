// Functions of game/magic/DisguiseEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <type_traits>
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RefCounted.h"
#include "enums/EffectArchetypes.h"
#include "Actor.h"

// @f4 0x140c5b200  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DisguiseEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool DisguiseEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DisguiseEffect_lambda_3917b636_operator_call

// @f4 0x140c5b250  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DisguiseEffect_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DisguiseEffect_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_DisguiseEffect_lambda_4b841932_operator_call

// @f4 0x140c5b2a0  game/magic/DisguiseEffect.cpp:110
namespace ns_DisguiseEffect_EvaluateActiveStatus {
// src: PC_PDB_2019 0x140c5b2a0

class DisguiseEffect;

class MagicTarget
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void OnActiveStatusChanged(DisguiseEffect* apEffect);   // 11
};

struct EFFECT_STATUS
{
    unsigned int uiStatus : 15;          // 0x00  bits 0-14
    unsigned int bInactive : 1;          // bit 15
    unsigned int uiStatus2 : 16;         // bits 16-31
};

class ActiveEffect
{
public:
    virtual void Unused00();                                             // 0
    virtual void Unused01();                                             // 1
    virtual void Unused02();                                             // 2
    virtual void Unused03();                                             // 3
    virtual void Unused04();                                             // 4
    virtual void Unused05();                                             // 5
    virtual void Unused06();                                             // 6
    virtual void EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate);   // 7

    uint8_t pad08[0x50];                 // 0x08
    MagicTarget* pListener;           // 0x58
    uint8_t pad60[0x24];                 // 0x60
    EFFECT_STATUS status;                // 0x84
};

class DisguiseEffect : public ActiveEffect
{
public:
    virtual void EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate);

    uint8_t pad88[0x10];                 // 0x88
    int eState;                          // 0x98
};

void DisguiseEffect::EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate)
{
    bool bWasActive = !status.bInactive;

    ActiveEffect::EvaluateActiveStatus(afTimeDelta, abForceUpdate);

    bool bIsActive = !status.bInactive;
    if (bIsActive && eState == 2)
        status.bInactive = false;
    else
        status.bInactive = true;

    bool bNowActive = !status.bInactive;
    if (pListener != 0 && bNowActive != bWasActive)
        pListener->OnActiveStatusChanged(this);
}
}   // namespace ns_DisguiseEffect_EvaluateActiveStatus

// @f4 0x140c5b330  game/magic/DisguiseEffect.cpp:126
namespace ns_DisguiseEffect_SaveGame {
// Saves the effect as any active effect, then the value at +0x98.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSSaveFormBuffer)
class BGSSaveFormBuffer
{
public:
    void BGSSaveGameBuffer_SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t option);   // writes data
};

// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    void SaveGame(BGSSaveFormBuffer* buffer) const;   // the active effect's own SaveGame
};

// src: RTTI (DisguiseEffect); the value is named by its offset
class DisguiseEffect : public ActiveEffect
{
public:
    void SaveGame(BGSSaveFormBuffer* buffer) const;   // SaveGame

    unsigned char unknown008[0x90];
    uint32_t eState;   // 098
};

void DisguiseEffect::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    ActiveEffect::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->BGSSaveGameBuffer_SaveDataEndian(&eState, 4, 4, 0);
}
}   // namespace ns_DisguiseEffect_SaveGame

// @f4 0x140c5b380  game/magic/DisguiseEffect.cpp:134
namespace ns_DisguiseEffect_LoadGame {
struct DisguiseEffect;

struct Member98_Object
{
	char data[0x8];
};

struct DisguiseEffect
{
	char pad00[0x98];
	Member98_Object k98;
};

void ActiveEffect_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void DisguiseEffect_LoadGame(DisguiseEffect* apThis, unsigned __int64 apLoadGameBuffer)
{
	ActiveEffect_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k98, 4, 4);
}
}   // namespace ns_DisguiseEffect_LoadGame

// @f4 0x140c5b3c0  game/magic/DisguiseEffect.cpp:142
namespace ns_DisguiseEffect_FinishLoadGame {
void ActiveEffect_FinishLoadGame();
void DisguiseEffect_InitiateDetectionCheck(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void DisguiseEffect_FinishLoadGame(char* self)
{
    ActiveEffect_FinishLoadGame();
    uint32_t value2 = *reinterpret_cast<uint32_t*>((self + 0x98));
    if (value2 <= 1) {
        DisguiseEffect_InitiateDetectionCheck(self);
    }
}
}   // namespace ns_DisguiseEffect_FinishLoadGame

// @f4 0x140c5b3f0  game/magic/DisguiseEffect.cpp:210
namespace ns_DisguiseEffect_InitiateDetectionCheck {
struct DisguiseEffect;
class Result2;
struct Local8;
struct Actor;

struct DisguiseEffect
{
	char pad00[0x48];
	unsigned __int64 u48;
	unsigned __int64 u50;
	char pad58[0x40];
	unsigned int u98;
    void InitiateDetectionCheck();
};

class Result2
{

public:
	virtual void V0();
	virtual void DeleteThis();
	volatile long u8;
	char pad0c[0x24];
	unsigned __int64 u30;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Member110_Result5
{
	char data[0x8];
};

struct Actor
{
	char pad00[0x110];
	Member110_Result5 k110;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern unsigned __int64 pPlayer_2;
void MemoryManager_UpdateInitState(void*, void*);
Result2* DisguiseEffect_DetectionChecker_ctor(unsigned __int64, DisguiseEffect*);
void ProcessLists_ForHighProcessArray_DisguiseEffect(unsigned __int64, void*);
void DetectionCollector_Start(Result2*);
Actor* PlayerCharacter_GetAssumedIdentity(unsigned __int64);
void MagicTarget_Dispel_EffectItem(void*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

void DisguiseEffect::InitiateDetectionCheck()
{
	Local8 initiateDetection;
	u98 = 0;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false);
	Result2* v0;
	if (r1)
	{
	Result2* r2 = DisguiseEffect_DetectionChecker_ctor(r1, this);
	if (r2)
	{
	_InterlockedIncrement(&r2->u8);
	}
	v0 = r2;
	}
	else
	{
	v0 = 0;
	}
	unsigned __int64 v1 = BSTSingletonSDMBase_pinstanceS_ProcessLists;
	initiateDetection.u0 = (unsigned __int64)v0;
	ProcessLists_ForHighProcessArray_DisguiseEffect(v1, &initiateDetection);
	DetectionCollector_Start(v0);
	v0->u30 = 0;
	Actor* assumedIdentity = PlayerCharacter_GetAssumedIdentity(pPlayer_2);
	if (assumedIdentity)
	{
	MagicTarget_Dispel_EffectItem(&assumedIdentity->k110, u50, u48, pPlayer_2, 0);
	}
	if (!u98)
	{
	u98 = 1;
	}
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->DeleteThis();
	}
}
}   // namespace ns_DisguiseEffect_InitiateDetectionCheck

// @f4 0x140c5b4f0  game/magic/DisguiseEffect.cpp:154
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* DisguiseEffect_vftable[];
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall ActiveEffect_ctor(void* mem, void* a, void* b, void* c);
void __fastcall DisguiseEffect_InitiateDetectionCheck(void* obj);
}

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~AutoTag() { etMemContextS = prev; }
};

struct Effect {
    void* vtbl;
    uint8_t pad08[0x90];
    uint32_t f98;
};

// Allocates, constructs, and initializes an active effect instance under guarded TLS tag 0x5c.
// src: PC_PDB_2019 0x140c5b4f0
void* CreateEffect(void* a, void* b, void* c) {
    AutoTag guard(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Effect* obj = reinterpret_cast<Effect*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xa0, 0, false));
    if (obj) {
        ActiveEffect_ctor(obj, a, b, c);
        obj->f98 = 0;
        obj->vtbl = DisguiseEffect_vftable;
    } else {
        obj = 0;
    }
    DisguiseEffect_InitiateDetectionCheck(obj);
    return obj;
}

// @f4 0x140c5b6b0  game/magic/DisguiseEffect.cpp:248
namespace ns_DisguiseEffect_DetectionChecker_ctor {
class DisguiseEffect;
extern "C" void DetectionCollector_ctor(void* self, int a);
extern "C" void* MagicTarget_GetTargetAsActor(void* self);
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(void* out, void* self);
extern "C" void* DisguiseEffect_DetectionChecker_vftable;
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

struct DetectionChecker {
    void* vftable;
    uint8_t unk08[0x28];
    void* pDisguiseEffect;
    uint32_t hEffectTarget;
};

extern "C" DetectionChecker* DisguiseEffect_DetectionChecker_ctor(DetectionChecker* self, DisguiseEffect* apEffect)
{
    DetectionCollector_ctor(self, 8);
    self->pDisguiseEffect = apEffect;
    self->vftable = &DisguiseEffect_DetectionChecker_vftable;
    self->hEffectTarget = 0;
    if (apEffect != nullptr) {
        void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(apEffect) + 0x58);
        if (rcx != nullptr) {
            void* rax = MagicTarget_GetTargetAsActor(rcx);
            if (rax != nullptr && (*(reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax) + 0x28)) & 0x3ff) == 0) {
                self->hEffectTarget = BSUntypedPointerHandle_21_5_hNull;
                return self;
            }
            uint32_t out;
            BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&out, rax);
            self->hEffectTarget = out;
        }
    }
    return self;
}
}   // namespace ns_DisguiseEffect_DetectionChecker_ctor

// @f4 0x140c5b740  game/magic/DisguiseEffect.cpp:256
namespace ns_DisguiseEffect_DetectionChecker_DetectionFinished {
struct DetectionChecker;
struct Object2;
struct Object3;
struct NiRefObject;
struct DisguiseEffect;
struct MagicItem;

struct DetectionChecker
{
    uint8_t pad0[0x2c];
    unsigned int uiFlags; // +0x2c
    DisguiseEffect* pDisguiseEffect; // +0x30
    unsigned char m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct DisguiseEffect
{
    uint8_t pad0[0x48];
    MagicItem* m48; // +0x48
    uint8_t pad50[0x48];
    int m98; // +0x98
};

struct MagicItem
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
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
    virtual void vf50();
    virtual void vf51();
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
    virtual void vf78();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void vf82();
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
    virtual void vf94();
    virtual void vf95();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual int GetSpellType();
};


extern void* pPlayer_2;
void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);
void* ActiveEffect_Dispel(void*, int);
void* MagicTarget_FindEffect(void*, int, unsigned char);
void PlayerCharacter_PlayMagicFailureSound(void*, int);

void DisguiseEffect_DetectionChecker_DetectionFinished(DetectionChecker* apThis)
{
    {
        Object2* tmp;
        if (apThis->pDisguiseEffect == 0)
        {
            tmp = 0;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&apThis->m38, &tmp);
            void* value7 = tmp;
            if (tmp != 0)
            {
                Object3* value2 = (Object3*)tmp;
                void* result2 = MagicTarget_FindEffect(&tmp->m110, 0x2c, 1);
                apThis->pDisguiseEffect = (DisguiseEffect*)result2;
                NiRefObject* sub = (NiRefObject*)&value2->m20;
                long result3 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
                if (((result3 - 1) & 0x3ff) == 0)
                {
                    sub->DeleteThis();
                }
                value7 = value2;
            }
        }
    }
    if (apThis->pDisguiseEffect != 0)
    {
        if ((((uint8_t)(apThis->uiFlags >> 2) & 1)) != 0)
        {
            if (apThis->pDisguiseEffect->m98 == 1)
            {
                ActiveEffect_Dispel(apThis->pDisguiseEffect, 0);
            }
            apThis->pDisguiseEffect->m98 = 3;
            void* value10 = pPlayer_2;
            int result6 = apThis->pDisguiseEffect->m48->GetSpellType();
            PlayerCharacter_PlayMagicFailureSound(value10, result6);
            return;
        }
        apThis->pDisguiseEffect->m98 = 2;
    }
}
}   // namespace ns_DisguiseEffect_DetectionChecker_DetectionFinished

// @f4 0x140c5b820  game/magic/DisguiseEffect.cpp:298
namespace ns_DisguiseEffect_InitiatePlayerDetectionFunctor_operator_call {
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* self, void** out);
extern "C" void Actor_AddDetectionListener(void* self, void* a, void* b, int c);
extern "C" void* pPlayer_2;

struct Cls {
    void* unk00;
};

extern "C" bool DisguiseEffect_InitiatePlayerDetectionFunctor_operator_call(Cls* self, void* ahActor)
{
    void* spactor = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ahActor, &spactor);
    void* ptr = spactor;
    if (ptr != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        bool r = reinterpret_cast<bool(*)(void*, int)>(vtbl[0xc0])(ptr, 0);
        if (!r) {
            Actor_AddDetectionListener(ptr, pPlayer_2, self->unk00, 3);
        }
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            reinterpret_cast<Actor*>(rc)->GetFormComponentType();
        }
    }
    return true;
}
}   // namespace ns_DisguiseEffect_InitiatePlayerDetectionFunctor_operator_call

// @f4 0x140c5b8b0  game/magic/DisguiseEffect.cpp:183
namespace ns_DisguiseEffect_Start {
extern "C" void* MagicTarget_GetTargetAsActor(void* self);
extern "C" void PlayerCharacter_SetAssumedIdentity(void* a, void* b);
extern "C" bool Actor_IsInCombatWithActor(void* self, void* a);
extern "C" void* pPlayer_2;

struct DisguiseEffect {
    uint8_t unk00[0x58];
    void* pTarget;
};

extern "C" void DisguiseEffect_Start(DisguiseEffect* self)
{
    void* rcx = self->pTarget;
    if (rcx == nullptr) {
        return;
    }
    void* rbx = MagicTarget_GetTargetAsActor(rcx);
    if (rbx == nullptr) {
        return;
    }
    PlayerCharacter_SetAssumedIdentity(pPlayer_2, rbx);
    if (!Actor_IsInCombatWithActor(rbx, pPlayer_2)) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(rbx);
    reinterpret_cast<void(*)(void*)>(vtbl[0x100])(rbx);
}
}   // namespace ns_DisguiseEffect_Start

// @f4 0x140c5b920  game/magic/DisguiseEffect.cpp:200
namespace ns_DisguiseEffect_Finish {
uint64_t MagicTarget_GetTargetAsActor(uint64_t);
uint64_t PlayerCharacter_ClearAssumedIdentity(uint64_t, uint64_t);

extern uint64_t pPlayer_2;

void DisguiseEffect_Finish(uint64_t self)
{
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(self + 0x58);
    if (!(value41 == 0)) {
        const uint64_t value181 = pPlayer_2;
        const uint64_t callResult251 = MagicTarget_GetTargetAsActor(value41);
        PlayerCharacter_ClearAssumedIdentity(value181, callResult251);
    }
}
}   // namespace ns_DisguiseEffect_Finish

// @f4 0x140c5b980  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DisguiseEffect_lambda_fa607854_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool DisguiseEffect_lambda_fa607854_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DisguiseEffect_lambda_fa607854_operator_call

// @f4 0x140c5ba00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DisguiseEffect_lambda_ae603fb1_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool DisguiseEffect_lambda_ae603fb1_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DisguiseEffect_lambda_ae603fb1_operator_call

// @f4 0x140c5ba80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DisguiseEffect_lambda_9ef6b578_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool DisguiseEffect_lambda_9ef6b578_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DisguiseEffect_lambda_9ef6b578_operator_call

// @f4 0x140c5bb10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DisguiseEffect_lambda_0cb161a9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DisguiseEffect_lambda_0cb161a9_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_DisguiseEffect_lambda_0cb161a9_operator_call

// @f4 0x140c5bb60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DisguiseEffect_lambda_0cb161a9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DisguiseEffect_lambda_0cb161a9_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_DisguiseEffect_lambda_0cb161a9_helper_func_cdecl

// @f4 0x140c5bbe0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DisguiseEffect_lambda_77bbf315_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool DisguiseEffect_lambda_77bbf315_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_DisguiseEffect_lambda_77bbf315_operator_call

// @f4 0x140c5bc00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DisguiseEffect_lambda_77bbf315_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool DisguiseEffect_lambda_77bbf315_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_DisguiseEffect_lambda_77bbf315_helper_func_cdecl

// @f4 0x140c5bc30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DisguiseEffect_lambda_2b534564_operator_call {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(AssetRegistry* registry, Asset* asset);

bool DisguiseEffect_lambda_2b534564_operator_call(const void*, Asset* const& aHandle)
{
    Asset* asset = aHandle;
    AssetManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    const uint32_t kindMask = 0x70000000u;
    const uint32_t kind = asset->referenceState & kindMask;
    // The first two reference states can be registered.
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace ns_DisguiseEffect_lambda_2b534564_operator_call

// @f4 0x140c5bc80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DisguiseEffect_lambda_2b534564_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DisguiseEffect_lambda_2b534564_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_DisguiseEffect_lambda_2b534564_helper_func_cdecl

// @f4 0x140c5bdc0  game/magic/DisguiseEffect.cpp:48
// The constructor of DisguiseEffect: builds the base part, sets its own vtable and clears the 32-bit value at +0x98.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x140c4e360, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base {
public:
    Base() { ActiveEffect_ctor(); }
    virtual ~Base();

    void ActiveEffect_ctor();  // the base part's constructor body

    uint64_t unk08;  // 08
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
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
};

// src: RTTI
class DisguiseEffect : public Base {
public:
    DisguiseEffect();
    virtual ~DisguiseEffect();

    uint32_t value;  // 98
};

DisguiseEffect::DisguiseEffect() : value(0)
{
}

// @f4 0x140c5be60
namespace ns_DisguiseEffect_DetectionChecker_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void DetectionCollector_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* DisguiseEffect_DetectionChecker_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    DetectionCollector_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_DisguiseEffect_DetectionChecker_scalar_deleting_dtor

// @f4 0x140c5bec0
namespace ns_DisguiseEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class DisguiseEffect;

void ActiveEffect_dtor(DisguiseEffect* object);  // DisguiseEffect's destructor

// src: RTTI (slot 0 of DisguiseEffect's vtable, .?AVDisguiseEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DisguiseEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_DisguiseEffect_scalar_deleting_dtor

// @f4 0x140c5bf30  game/ai/detection/DetectionListener.h:32
class DetectionListener;

// src: RTTI (slot 4 of DetectionListener's vtable, shared with 3 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void DetectionListener_DetectionListenerRemoved(DetectionListener* object)
{
}

// @f4 0x140c5bf40  game/magic/DisguiseEffect.cpp:68
namespace ns_DisguiseEffect_DetectionChecker_InvalidateStoredEffect {
// DisguiseEffect_DetectionChecker_InvalidateStoredEffect: clears the pointer at +0x30.
// src: reasoned (name unknown)
struct DetectionChecker {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t KnowledgeArray_pBuffer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    void*    pDisguiseEffect;  // 30

    void DisguiseEffect_DetectionChecker_InvalidateStoredEffect();
};

void DetectionChecker::DisguiseEffect_DetectionChecker_InvalidateStoredEffect()
{
    pDisguiseEffect = 0;
}
}   // namespace ns_DisguiseEffect_DetectionChecker_InvalidateStoredEffect

// @f4 0x140c5bf50  game/ai/detection/DetectionListener.h:55
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
};
bool DetectionCollector_QFlag(const Record* record, unsigned int mask)
{
    return (record->unk2c & mask) != 0;
}

// @f4 0x140c5bf60  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_DisguiseEffect_DetectionChecker_Release {
// NiPointer_DisguiseEffect_DetectionChecker_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class DetectionChecker {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_DisguiseEffect_DetectionChecker_Release(DetectionChecker* a_object);
};

void Object::NiPointer_DisguiseEffect_DetectionChecker_Release(DetectionChecker* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->DeleteThis();
    }
}
}   // namespace ns_NiPointer_DisguiseEffect_DetectionChecker_Release

// @f4 0x142a95830  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DisguiseEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DisguiseEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DisguiseEffect);
}

// @f4 0x142a95860  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DisguiseEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a95870  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DisguiseEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DisguiseEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DisguiseEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DisguiseEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DisguiseEffect

// @f4 0x142a95880  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisguiseEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisguiseEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisguiseEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisguiseEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisguiseEffect

// @f4 0x142a95890  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisguiseEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisguiseEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisguiseEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisguiseEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisguiseEffect

// @f4 0x142a958a0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_DisguiseEffect {
extern float DEG_1_DisguiseEffect;
extern float real_41700000;
extern float DEG_15_DisguiseEffect;

void init_DEG_15_DisguiseEffect()
{
	DEG_15_DisguiseEffect = real_41700000 * DEG_1_DisguiseEffect;
}
}   // namespace ns_init_DEG_15_DisguiseEffect

// @f4 0x142a958c0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_DisguiseEffect {
extern float DEG_TO_RAD_DisguiseEffect;
extern float DEG_1_DisguiseEffect;

void init_DEG_1_DisguiseEffect()
{
    DEG_1_DisguiseEffect = DEG_TO_RAD_DisguiseEffect;
}
}   // namespace ns_init_DEG_1_DisguiseEffect

// @f4 0x142a958e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_DisguiseEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DisguiseEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DisguiseEffect, 0);
}

// @f4 0x142a958f0  game/magic/DisguiseEffect.cpp:99
extern unsigned char disguiseRegistrar[];

void DisguiseEffect_Instantiate();
void DisguiseEffect_CheckTarget();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_disguiseRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(disguiseRegistrar, EffectArchetypes::DISGUISE, DisguiseEffect_Instantiate, 0, DisguiseEffect_CheckTarget);
}

// @f4 0x142a95920  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_DisguiseEffect {
extern float fHk2BSScaleSC_DisguiseEffect;
extern float fBS2HkScaleSC_DisguiseEffect;

float init_bhkConvert_fBS2HkScaleSC_DisguiseEffect()
{
    fBS2HkScaleSC_DisguiseEffect = 1.0f / fHk2BSScaleSC_DisguiseEffect;
    return 1.0f / fHk2BSScaleSC_DisguiseEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_DisguiseEffect

// @f4 0x142a95940  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DisguiseEffect {
extern float DEG_15_DisguiseEffect;
extern float fMaxAngleToConsiderForwardC_DisguiseEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_DisguiseEffect()
{
    fMaxAngleToConsiderForwardC_DisguiseEffect = DEG_15_DisguiseEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DisguiseEffect

// @f4 0x142a95960  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_DisguiseEffect {
extern float DEG_1_DisguiseEffect;
extern float fSmallAngleS_DisguiseEffect;

void init_Movement_Constants_fSmallAngleS_DisguiseEffect()
{
    fSmallAngleS_DisguiseEffect = DEG_1_DisguiseEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_DisguiseEffect

// @f4 0x142a95980  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DisguiseEffect {
extern float DEG_1_DisguiseEffect;
extern float fSmallAngleSpeedS_DisguiseEffect;

void init_Movement_Constants_fSmallAngleSpeedS_DisguiseEffect()
{
    fSmallAngleSpeedS_DisguiseEffect = DEG_1_DisguiseEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DisguiseEffect

// @f4 0x142a959a0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_DisguiseEffect {
extern float fBS2HkScaleSC_DisguiseEffect;
extern float vBS2HkScaleSC_DisguiseEffect;
extern float vBS2HkScaleSC_m128_f32_1_DisguiseEffect;
extern float vBS2HkScaleSC_m128_f32_2_DisguiseEffect;

void init_bhkConvert_vBS2HkScaleSC_DisguiseEffect()
{
	vBS2HkScaleSC_DisguiseEffect = fBS2HkScaleSC_DisguiseEffect;
	vBS2HkScaleSC_m128_f32_1_DisguiseEffect = fBS2HkScaleSC_DisguiseEffect;
	vBS2HkScaleSC_m128_f32_2_DisguiseEffect = fBS2HkScaleSC_DisguiseEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_DisguiseEffect

// @f4 0x142a959d0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_DisguiseEffect {
extern float fHk2BSScaleSC_DisguiseEffect;
extern float vHk2BSScaleSC_DisguiseEffect;
extern float vHk2BSScaleSC_m128_f32_1_DisguiseEffect;
extern float vHk2BSScaleSC_m128_f32_2_DisguiseEffect;

void init_bhkConvert_vHk2BSScaleSC_DisguiseEffect()
{
	vHk2BSScaleSC_DisguiseEffect = fHk2BSScaleSC_DisguiseEffect;
	vHk2BSScaleSC_m128_f32_1_DisguiseEffect = fHk2BSScaleSC_DisguiseEffect;
	vHk2BSScaleSC_m128_f32_2_DisguiseEffect = fHk2BSScaleSC_DisguiseEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_DisguiseEffect

// @f4 0x142bd4ed0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bd4f30
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DisguiseEffect()
{
}

// @f4 0x142bd4f40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisguiseEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisguiseEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisguiseEffect

// @f4 0x142bd4f50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisguiseEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisguiseEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisguiseEffect
