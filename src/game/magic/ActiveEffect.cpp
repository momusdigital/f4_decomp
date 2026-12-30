// Functions of game/magic/ActiveEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSSoundHandle.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <atomic>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <stddef.h>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <new>
#include <string.h>
#include <ctype.h>
#include "BSScrapArray.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/BSAudio.h"
#include "shared/BSAudioManager.h"
#include "shared/EntryManager.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RefCounted.h"
#include "shared/ValueChainNode.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "BSTSingletonImplicit.h"
#include "NiPointer.h"
#include "MagicTarget.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "BSPointerHandle.h"
#include "shared/BSISoundDescriptor.h"
#include "types/ActiveEffect.h"
#include "types/BGSLoadFormBuffer.h"
#include "shared/BGSLocalizedString.h"
#include "types/NiNode.h"
#include "types/EffectItem.h"
#include "types/ActiveEffectReferenceEffectController.h"
#include "types/ScrapHeap.h"
#include "shared/BSStringT.h"
#include "types/EffectSetting.h"
#include "enums/BSContainer.h"
#include "enums/MagicSystem.h"

// @f4 0x140c4e190  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActiveEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ActiveEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ActiveEffect_lambda_3917b636_operator_call

// @f4 0x140c4e1e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActiveEffect_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool ActiveEffect_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_ActiveEffect_lambda_4b841932_operator_call

// @f4 0x140c4e550  game/magic/ActiveEffect.cpp:177
namespace ns_ActiveEffect_dtor {


// A handle to a playing sound.
struct SoundHandle {
    bool BSSoundHandle_IsValid() const throw();
    void BSSoundHandle_Stop() throw();
    void BSSoundHandle_Release(bool flag) throw();

    uint64_t unk00;
    uint64_t unk08;
};

struct ActiveEffectReferenceEffectController;
void ActiveEffectReferenceEffectController_dtor(ActiveEffectReferenceEffectController* list) throw();

// The member at 0x10, destroyed by ActiveEffectReferenceEffectController_dtor.
struct ActiveEffectReferenceEffectController {
    ~ActiveEffectReferenceEffectController() throw() { ActiveEffectReferenceEffectController_dtor(this); }

    uint64_t unk00;
    uint64_t pEffect;
    uint64_t unk10;
    uint64_t unk18;
};

struct MagicItem {
    bool TESForm_IsCreated() throw();

    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

struct PlayerState {
    // Whether bit 1 of the flags at 0x360 is set.
    bool HasFlag1() const { return (flags >> 1) & 1; }

    uint64_t unk00;
    uint64_t unk08;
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
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint32_t flags;
};

extern PlayerState* pSaveLoadGame;

struct SourceTracker {
    void BGSCreatedObjectManager_DecrementRef(MagicItem* source) throw();
};

extern SourceTracker* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;

// A magic effect that is active on a target.  src: RTTI
class MagicTarget;
class ActiveEffect {
public:
    virtual ~ActiveEffect() throw();

    void ActiveEffect_StopHitEffects() throw();

    uint64_t unk08;
    ActiveEffectReferenceEffectController unk10;
    SoundHandle sound;
    NiPointer<NiRefObject> unk40;
    MagicItem* source;
    uint64_t pEffect;
    MagicTarget* pTarget;
};

// src: RTTI (the vtable this destructor installs)
ActiveEffect::~ActiveEffect() throw()
{
    if (pTarget) {
        ActiveEffect_StopHitEffects();
    }
    if (sound.BSSoundHandle_IsValid()) {
        sound.BSSoundHandle_Stop();
        sound.BSSoundHandle_Release(true);
    }
    if (source && source->cFormType == 0x30 && source->TESForm_IsCreated()) {
        if (!(pSaveLoadGame && pSaveLoadGame->HasFlag1())) {
            BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager->BGSCreatedObjectManager_DecrementRef(source);
        }
    }
}
}   // namespace ns_ActiveEffect_dtor

// @f4 0x140c4e610  game/magic/ActiveEffect.cpp:1032
namespace ns_ActiveEffect_StopHitEffects {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

class Unknown_Item;

// One node of a singly linked list; the head node is allocated too.
struct Unknown_Node {
    Unknown_Item* item;
    Unknown_Node* next;
};

void BSSimpleList_ReferenceEffect_dtor(Unknown_Node* node);

inline void Unknown_Free(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(block, false);
}

inline void Unknown_Delete(Unknown_Node* node)
{
    BSSimpleList_ReferenceEffect_dtor(node);
    Unknown_Free(node);
}

// Visits the items of a list.  src: RTTI (StopHitEffectsVisitor)
// The class lives in an anonymous namespace, so its vtable is referenced by address.
struct StopHitEffectsVisitor {
    typedef int (*VisitFunction)(StopHitEffectsVisitor* visitor, Unknown_Item* item);

    const void* const* vtable;
};

// StopHitEffectsVisitor vtable.
extern const void* StopHitEffectsVisitor_vftable[];

inline void Unknown_Visit(Unknown_Node* node, StopHitEffectsVisitor& visitor)
{
    int result = 1;
    while (node && (node->next || node->item) && result == 1) {
        result = reinterpret_cast<StopHitEffectsVisitor::VisitFunction>(visitor.vtable[1])(&visitor, node->item);
        node = node->next;
    }
}

class ActiveEffect {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t HitEffectController_pEffect;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t PersistentSound;
    uint64_t unk38;
    uint64_t spSourceNode;
    uint64_t pSpell;
    uint64_t pEffect;
    uint64_t pTarget;
    uint64_t pSource;
    Unknown_Node* pHitEffects;

    void ActiveEffect_StopHitEffects();
};

// Stops the hit effects of every item in the list at 0x68, then frees the list.
void ActiveEffect::ActiveEffect_StopHitEffects()
{
    StopHitEffectsVisitor visitor;
    visitor.vtable = StopHitEffectsVisitor_vftable;
    Unknown_Visit(pHitEffects, visitor);
    Unknown_Node* list = pHitEffects;
    if (list) {
        if (list->next) {
            Unknown_Node* next;
            do {
                Unknown_Node* node = list->next;
                next = node->next;
                node->next = nullptr;
                if (list->next) {
                    Unknown_Delete(list->next);
                }
                list->next = next;
            } while (next);
        }
        list->item = nullptr;
        if (pHitEffects) {
            Unknown_Delete(pHitEffects);
        }
        pHitEffects = nullptr;
    }
}
}   // namespace ns_ActiveEffect_StopHitEffects

// @f4 0x140c4e750  game/magic/ActiveEffect.cpp:201
namespace ns_ActiveEffect_CheckTargetActorsOnly {
struct CheckTargetArgs;

struct CheckTargetArgs
{
	unsigned __int64 pTarget;
};

unsigned __int64 MagicTarget_GetTargetAsActor(unsigned __int64);

unsigned char ActiveEffect_CheckTargetActorsOnly(CheckTargetArgs* arArgs)
{
	unsigned __int64 v0 = arArgs->pTarget;
	if (v0)
	{
	unsigned __int64 targetAsActor = MagicTarget_GetTargetAsActor(v0);
	unsigned __int64 v1 = targetAsActor;
	if (v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_ActiveEffect_CheckTargetActorsOnly

// @f4 0x140c4e860  game/magic/ActiveEffect.cpp:896
namespace ns_ActiveEffect_AdjustForPerks {
class MagicItem;
class PlayerCharacter;
class EffectItem;

class BSIntrusiveRefCounted {
public:
  long refCount;
  long DecRef() throw() { return _InterlockedDecrement(&refCount); }
};
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};
struct BSTSmartPointerIntrusiveRefCount {
  template <class T> static void Release(T *ptr) throw() {
    if (!ptr->DecRef())
      delete ptr;
  }
};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pointer;
  ~BSTSmartPointer() throw() {
    T *old = pointer;
    if (old)
      Policy::Release(old);
  }
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
};

class EffectSetting {
public:
  char pad[0x70];
  unsigned int uiFlags; // 0x70
  bool GetFlag(unsigned bit) const throw() { return ((uiFlags >> bit) & 1) != 0; }
};
class EffectItem {
public:
  char pad[0x10];
  EffectSetting *pEffectSetting; // 0x10
};

extern Actor *MagicTarget_GetTargetAsActor(MagicTarget *self) throw();
extern bool BGSEntryPoint_HandleEntryPoint(int arg0, Actor *arg1, ...) throw();
extern bool EffectItem_IsHostile(EffectItem *self) throw();
extern int PlayerCharacter_GetDifficultyLevel(const PlayerCharacter *self) throw();
extern void GamePlayFormulas_GetDifficultyEffectMultipliers(int aDifficulty, bool aHostile, float &arfMagnitudeMult, float &arfDurationMult) throw();
extern Actor *TESObjectREFR_pPlayerRefr;
extern PlayerCharacter *pPlayer_2;

class ActiveEffect {
public:
  virtual ~ActiveEffect();
  virtual void AdjustForPerks(Actor *apCaster, MagicTarget *apTarget);
  char pad08[0x48 - 8];
  MagicItem *pSpell;   // 0x48
  EffectItem *pEffect; // 0x50
  char pad58[0x7c - 0x58];
  float fDuration;  // 0x7c
  float fMagnitude; // 0x80
};

// src: PC_PDB_2019 0x140c4e860
void ActiveEffect::AdjustForPerks(Actor *apCaster, MagicTarget *apTarget) {
  Actor *ptarget = apTarget ? MagicTarget_GetTargetAsActor(apTarget) : 0;
  BGSObjectInstance spellInstance(reinterpret_cast<TESForm *>(pSpell), 0);
  BGSObjectInstance targetInstance(ptarget, 0);
  if (apCaster) {
    BGSEntryPoint_HandleEntryPoint(0x1e, apCaster, &spellInstance, &targetInstance, &fDuration);
    BGSEntryPoint_HandleEntryPoint(0x1d, apCaster, &spellInstance, &targetInstance, &fMagnitude);
  }
  if (ptarget) {
    BGSEntryPoint_HandleEntryPoint(0x2a, ptarget, &spellInstance, &fDuration);
    BGSEntryPoint_HandleEntryPoint(0x29, ptarget, &spellInstance, &fMagnitude);
    if (ptarget == TESObjectREFR_pPlayerRefr &&
        (pEffect->pEffectSetting->GetFlag(19) || pEffect->pEffectSetting->GetFlag(20))) {
      float magnitudeMult = 1.0f;
      float durationMult = 1.0f;
      PlayerCharacter *pplayer = pPlayer_2;
      GamePlayFormulas_GetDifficultyEffectMultipliers(PlayerCharacter_GetDifficultyLevel(pplayer), EffectItem_IsHostile(pEffect), magnitudeMult, durationMult);
      if (pEffect->pEffectSetting->GetFlag(19))
        fMagnitude *= magnitudeMult;
      if (pEffect->pEffectSetting->GetFlag(20))
        fDuration *= durationMult;
    }
  }
}
}   // namespace ns_ActiveEffect_AdjustForPerks

// @f4 0x140c4eb60  game/magic/ActiveEffect.cpp:1252
namespace ns_ActiveEffect_GetVisualsTarget {
class TESObjectREFR;
// Hands out a value.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void* Get() = 0;  // vtable +0x10
};

// An object with an optional part at +0x58.  src: reasoned name
struct ActiveEffect {
    char unknown000[0x58];
    MagicTarget* part;

    void* ActiveEffect_GetVisualsTarget();
};

// The part's value, or null when there is no part.
void* ActiveEffect::ActiveEffect_GetVisualsTarget()
{
    return part ? part->Get() : 0;
}
}   // namespace ns_ActiveEffect_GetVisualsTarget

// @f4 0x140c4eb80  game/magic/ActiveEffect.cpp:255
namespace ns_ActiveEffect_QEffectSetting {
// ActiveEffect_QEffectSetting: returns the pointer at +0x10 of the object held at +0x50.
// src: reasoned (name unknown)
struct EffectItem {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    EffectSetting*    value;  // 10
};

struct ActiveEffect {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t HitEffectController_pEffect;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t PersistentSound;  // 30
    uint64_t unk38;  // 38
    uint64_t spSourceNode;  // 40
    uint64_t pSpell;  // 48
    EffectItem* pEffect;  // 50

    EffectSetting* ActiveEffect_QEffectSetting();
};

EffectSetting* ActiveEffect::ActiveEffect_QEffectSetting()
{
    return pEffect->value;
}
}   // namespace ns_ActiveEffect_QEffectSetting

// @f4 0x140c4eb90  game/magic/ActiveEffect.cpp:818
namespace ns_ActiveEffect_GetMagnitude {
class MagicFormulas {
public:
    static float CalcActiveEffectMagnitude(float afMagnitude, float afTimeRemaining, float afTaperCurve, float afTaperWeight, float afTaperDuration);
};class EffectSetting {
public:
    uint8_t pad00[0x70];
    uint32_t flags;
    uint8_t pad74[0x2c];
    float taperWeight;
    uint8_t pada4[0x20];
    float taperDuration;
    float taperCurve;
    float GetTaperWeight() const { if (!(flags & 0x600)) return taperWeight; return 0.0f; }
    float GetTaperDuration() const { if (!(flags & 0x600)) return taperDuration; return 0.0f; }
    float GetTaperCurve() const { if (!(flags & 0x600)) return taperCurve; return 0.0f; }
};
class EffectItem { public: uint8_t pad00[0x10]; EffectSetting* pEffectSetting; };
class ActiveEffect {
public:
    uint8_t pad00[0x50];
    EffectItem* pEffect;
    uint8_t pad58[0x20];
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;
    float GetMagnitude() const;
};
// src: PC_PDB_2019 0x140c4eb90
float ActiveEffect::GetMagnitude() const {
    if (((uint8_t)(uiFlags >> 9) & 1) != 0) return fMagnitude;
    return MagicFormulas::CalcActiveEffectMagnitude(
        fMagnitude,
        fDuration - fElapsedSeconds,
        pEffect->pEffectSetting->GetTaperCurve(),
        pEffect->pEffectSetting->GetTaperWeight(),
        pEffect->pEffectSetting->GetTaperDuration());
}
}   // namespace ns_ActiveEffect_GetMagnitude

// @f4 0x140c4ed30  game/magic/ActiveEffect.cpp:232
namespace ns_ActiveEffect_SetEnchantmentSource {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ActiveEffect_SetEnchantmentSource(char* self, char* apSource, bool abWornEnchantment)
{
    *reinterpret_cast<char**>((self + 0x60)) = apSource;
    if (abWornEnchantment != 0) {
        *reinterpret_cast<uint32_t*>((self + 0x84)) |= 0x100;
        return;
    }
    *reinterpret_cast<uint32_t*>((self + 0x84)) &= 0xFFFFFEFF;
}
}   // namespace ns_ActiveEffect_SetEnchantmentSource

// @f4 0x140c4ed60  game/magic/ActiveEffect.cpp:287
namespace ns_ActiveEffect_CheckDisplacementSpellOnTarget {
struct Result {
    uint8_t unk00[0x18];
    uint8_t counter;
};

struct MagicTarget {
    virtual void unk00() = 0;
    virtual void AddTarget() = 0;
    virtual void GetTargetStatsObject() = 0;
    virtual void MagicTargetIsActor() = 0;
    virtual void IsInvulnerable() = 0;
    virtual void InvalidateCommandedActorEffect() = 0;
    virtual void CanAddActiveEffect() = 0;
    virtual Result* GetActiveEffectList() = 0;
};

class MagicItem;
struct ActiveEffect {
    uint8_t unk00[0x48];
    MagicItem* pSpell;
    uint8_t unk50[0x8];
    MagicTarget* pTarget;
    uint8_t unk60[0x10];
    MagicItem* pDisplacementSpell;
    bool CheckDisplacementSpellOnTarget();
};

struct Local {
    void* unk00;
    void* unk08;
    bool unk10;
};

void BSTArray_ForEach_FindAppropriateDisplaceEffect(Result* result, Local* local);

bool ActiveEffect::CheckDisplacementSpellOnTarget()
{
    MagicTarget* node = pTarget;
    if (node)
    {
        Local visitor;
        visitor.unk00 = pDisplacementSpell;
        visitor.unk08 = pSpell;
        bool flag = false;
        visitor.unk10 = flag;

        Result* result = node->GetActiveEffectList();
        if (result)
        {
            ++result->counter;
            BSTArray_ForEach_FindAppropriateDisplaceEffect(result, &visitor);
            --result->counter;
            flag = visitor.unk10;
        }
        return flag;
    }
    return false;
}
}   // namespace ns_ActiveEffect_CheckDisplacementSpellOnTarget

// @f4 0x140c4ede0  game/magic/ActiveEffect.cpp:240

extern "C" {
char ActiveEffect_ShouldUpdate(ActiveEffect *pEffect); // src: PDB 1.10.155 (ShouldUpdate)
void ActiveEffect_UpdateEffect(ActiveEffect *pEffect, float afValue); // reasoned (UpdateEffect)
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
}


void ActiveEffect_Dispel(ActiveEffect *pEffect, char abForceNow) // src: PDB 1.10.155 (Dispel)
{
    unsigned int uiFlags = pEffect->uiFlags;
    if (((unsigned char)((unsigned int)uiFlags >> 0x12) & 1) == 0)
    {
        uiFlags |= 0x40000;
        pEffect->uiFlags = uiFlags;
        if (abForceNow
            || *(unsigned int *)((unsigned __int64)BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer + 0x1E0) > 0
            || !ActiveEffect_ShouldUpdate(pEffect))
        {
            ActiveEffect_UpdateEffect(pEffect, 0.0f);
        }
    }
}

// @f4 0x140c4f010  game/magic/ActiveEffect.cpp:336
namespace ns_ActiveEffect_EvaluateActiveStatus {
class MagicTarget
{
public:
    virtual void v00(); virtual void AddTarget(); virtual void GetTargetStatsObject(); virtual void MagicTargetIsActor();
    virtual void IsInvulnerable(); virtual void InvalidateCommandedActorEffect(); virtual void CanAddActiveEffect(); virtual void GetActiveEffectList();
    virtual void CheckResistance(); virtual void EffectAdded(); virtual void EffectRemoved();
    virtual void OnActiveChanged(void* effect);     // 0x58
};

// src: RTTI
class AbsorbEffect
{
public:
    virtual void v00(); virtual void AdjustForPerks(); virtual void OnAdd();
    virtual void OnRemove(); virtual void GetVisualsTarget(); virtual void v05();
    virtual void Update();                          // 0x30
    virtual void ActiveEffect_EvaluateActiveStatus();                   // 0x38

    bool IsActive() const { return (~(flags >> 15)) & 1; }
    bool IsBit17() const { return (flags >> 17) & 1; }
    bool IsBit18() const { return (flags >> 18) & 1; }

    char pad08[0x50];
    MagicTarget* listener;   // 0x58
    char pad60[0x84 - 0x60];
    uint32_t flags;                 // 0x84
    uint32_t count;                 // 0x88
};

void ActiveEffect_StopHitEffects(AbsorbEffect* effect);

void AbsorbEffect::ActiveEffect_EvaluateActiveStatus()
{
    bool wasActive = IsActive();
    Update();
    if (count)
    {
        if (!IsActive() && IsBit17() && !IsBit18())
            flags &= 0xfffcffff;
    }
    if (count == 0)
        flags |= 0x8000;
    else
        flags &= 0xffff7fff;
    if (!IsActive() && wasActive)
        ActiveEffect_StopHitEffects(this);
    else if (IsActive() && !wasActive)
        flags &= 0xfffffff1;
    if (listener)
    {
        if (IsActive() != wasActive)
            listener->OnActiveChanged(this);
    }
}
}   // namespace ns_ActiveEffect_EvaluateActiveStatus

// @f4 0x140c4f0f0  game/magic/ActiveEffect.cpp:1062
namespace ns_ActiveEffect_ShouldUpdate {
// src: PC_PDB_2019 0x140c4f0f0

// Slot 103 is pure in MagicItem; SpellItem's override returns the dword at +0x110 (a type code).
class MagicItem {
public:
    virtual ~MagicItem();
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
    virtual int VirtualSlot103() const;
};

class EffectSetting {
public:
    bool GetFlag(unsigned int uiBit) const { return ((uiFlags >> uiBit) & 1) != 0; }

    void* pUnknown000[14];  // 0x00 .. 0x6F
    unsigned int uiFlags;   // 0x70
};

class EffectItem {
public:
    float fMagnitude;               // 0x00
    unsigned int uiArea;            // 0x04
    unsigned int uiDuration;        // 0x08
    EffectSetting* pEffectSetting;  // 0x10
};

class NiNode;
class MagicTarget;
class TESBoundObject;
class ActiveEffect {
public:
    virtual ~ActiveEffect();

    bool ShouldUpdate() const;

    bool GetFlag(unsigned int uiBit) const { return ((uiFlags >> uiBit) & 1) != 0; }

    // The slot-103 type codes the extra checks below apply to.
    static bool IsCheckedSpellType(int iType) { return iType == 1 || iType == 4 || iType == 10; }

    unsigned int uiRefCount;          // 0x08 (BSIntrusiveRefCounted)
    void* HitEffectController[4];     // 0x10 (ActiveEffectReferenceEffectController)
    unsigned int PersistentSound[2];  // 0x30 (BSSoundHandle)
    unsigned int hCaster;             // 0x38
    NiNode* spSourceNode;               // 0x40
    MagicItem* pSpell;                // 0x48
    EffectItem* pEffect;              // 0x50
    MagicTarget* pTarget;                    // 0x58
    TESBoundObject* pSource;                    // 0x60
    void* pHitEffects;                // 0x68
    MagicItem* pDisplacementSpell;    // 0x70
    float fElapsedSeconds;            // 0x78
    float fDuration;                  // 0x7C
    float fMagnitude;                 // 0x80
    unsigned int uiFlags;             // 0x84
};

bool ActiveEffect::ShouldUpdate() const {
    const bool bUpdate = !GetFlag(31);
    if (bUpdate && pSpell && IsCheckedSpellType(pSpell->VirtualSlot103()) && pEffect->pEffectSetting->GetFlag(1) && GetFlag(16)) {
        if (GetFlag(7) || pDisplacementSpell || GetFlag(18) || GetFlag(6) || GetFlag(5)) {
            return true;
        }
        return false;
    }
    return bUpdate;
}
}   // namespace ns_ActiveEffect_ShouldUpdate

// @f4 0x140c4f340  game/magic/ActiveEffect.cpp:1046
namespace ns_ActiveEffect_EnableAudioVisuals {
// src: PC_PDB_2019 0x140c4f340
struct ActiveEffect {
    virtual void Slot0();
    char pad[0x84 - 8];
    uint32_t uiFlags;
    void SetBit(uint32_t m, bool on) { if (on) uiFlags |= m; else uiFlags &= ~m; }
    void EnableAudioVisuals(bool abOn);
};
void ActiveEffect::EnableAudioVisuals(bool abOn)
{
    SetBit(4, !abOn); SetBit(2, !abOn); SetBit(8, !abOn);
}
}   // namespace ns_ActiveEffect_EnableAudioVisuals

// @f4 0x140c4f380  game/magic/ActiveEffect.cpp:1054
namespace ns_ActiveEffect_SetLoadCasting {
struct Flags {
    uint32_t value;
    void Set(uint32_t mask) { value |= mask; }
    void Clear(uint32_t mask) { value &= mask; }
};

struct ActiveEffect {
    uint8_t unk00[0x84];
    Flags flags;
};

extern "C" void ActiveEffect_SetLoadCasting(ActiveEffect* self, bool abLoadCast)
{
    if (abLoadCast) {
        self->flags.Set(4);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        self->flags.Set(0x10);
    } else {
        self->flags.Clear(0xfffffffb);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        self->flags.Clear(0xffffffef);
    }
}
}   // namespace ns_ActiveEffect_SetLoadCasting

// @f4 0x140c4f3b0  game/magic/ActiveEffect.cpp:1243


bool ActiveEffect::IsCausingHealthDamage()
{
    return false;
}


// @f4 0x140c4f3c0  game/magic/ActiveEffect.cpp:1247


bool ActiveEffect::IsCausingRadDamage()
{
    return false;
}


// @f4 0x140c4f3d0  game/magic/ActiveEffect.cpp:640
namespace ns_ActiveEffect_SaveGame {
class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *, unsigned);
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void SaveDataEndian(const void *source, unsigned bytes, unsigned elementSize,
                     unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        BGSSaveGameBuffer_ExpandBuffer(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      SaveDataEndian(source, bytes, sizeof(T), flags);
    }
  }
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

class Actor : public TESForm {
public:
    BSHandleRefObject handleRef;
};
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void *aHandle, void *spSmartPointerOut);
extern void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer *, TESForm const *, unsigned);
extern unsigned MagicTarget_GetMagicTargetFormID(MagicTarget *);
extern void BGSSaveGameBuffer_SaveFormID(BGSSaveGameBuffer *, unsigned, unsigned);
extern unsigned BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer *);
extern void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveGameBuffer *, unsigned, unsigned);

struct ReferenceEffect {
    struct Methods {
        void *baseMethods[47];
        unsigned (*GetType)(ReferenceEffect *);
        void (*SaveGame)(ReferenceEffect *, BGSSaveFormBuffer *);
    } *methods;
};
struct EffectListIterator {
    typedef BSSimpleList<ReferenceEffect *> Node;
    Node *node;
    EffectListIterator(Node *p) : node(p) {}
    ReferenceEffect *operator*() const { return node->m_item; }
    void operator++() { node = node->m_pkNext; }
    bool operator!=(const EffectListIterator &end) const { return node != end.node; }
};
struct ActiveEffectReferenceEffectController {
    struct Methods {
        void *baseMethods[33];
        void (*SaveGame)(const ActiveEffectReferenceEffectController *, BGSSaveFormBuffer *);
    } *methods;
    char effectState[24];
};
class ActiveEffect {
    char refCount[8];
    ActiveEffectReferenceEffectController HitEffectController;
    char PersistentSound[8];
    unsigned hCaster;
    void *spSourceNode, *pSpell, *pEffect;
    MagicTarget *pTarget;
    TESForm *pSource;
    BSSimpleList<ReferenceEffect *> *pHitEffects;
    TESForm *pDisplacementSpell;
    float fElapsedSeconds, fDuration, fMagnitude;
    unsigned uiFlags, eConditionStatus;
    unsigned short usUniqueID;
    unsigned eCastingSource;
public:
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x140c4f3d0
void ActiveEffect::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveData(&fElapsedSeconds, sizeof(float));
    apSaveGameBuffer->SaveData(&fMagnitude, sizeof(float));
    apSaveGameBuffer->SaveData(&fDuration, sizeof(float));
    unsigned uisaveFlags = uiFlags & ~0xc00u;
    apSaveGameBuffer->SaveData(&uisaveFlags, sizeof(uisaveFlags));
    unsigned handle = hCaster;
    Actor *resolved = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &resolved);
    Actor *caster = resolved;
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, caster, 0);
    if (caster)
        caster->handleRef.DecRefCount();
    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, pTarget ? MagicTarget_GetMagicTargetFormID(pTarget) : 0, 0);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, pDisplacementSpell, 0);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, pSource, 0);

    unsigned count = 0;
    unsigned position = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
    for (EffectListIterator node(pHitEffects), end(0); node != end; ++node) {
        ReferenceEffect *effect = *node;
        if (effect) {
            unsigned char chitEffectType = static_cast<unsigned char>(effect->methods->GetType(effect));
            apSaveGameBuffer->SaveData(&chitEffectType, sizeof(chitEffectType));
            effect->methods->SaveGame(effect, apSaveGameBuffer);
            ++count;
        }
    }
    BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, count, position);
    apSaveGameBuffer->SaveDataEndian(&eConditionStatus, 4, 4, 0);
    apSaveGameBuffer->SaveData(&usUniqueID, sizeof(usUniqueID));
    HitEffectController.methods->SaveGame(&HitEffectController, apSaveGameBuffer);
    apSaveGameBuffer->SaveDataEndian(&eCastingSource, 4, 4, 0);
}
}   // namespace ns_ActiveEffect_SaveGame

// @f4 0x140c4fa00  game/magic/ActiveEffect.cpp:738
namespace ns_ActiveEffect_FinishLoadGame {
class BSTempEffect;

struct EffectSetting
{
    uint8_t unk00[0x70];
    uint32_t data_iFlags;
};

struct EffectItem
{
    uint8_t unk00[0x10];
    EffectSetting* pEffectSetting;
};

struct ListEntry
{
    BSTempEffect* node;
    ListEntry* next;
};

class BSTempEffect
{
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual void Update();
    virtual void Get3D();
    virtual void GetManagerHandlesSaveLoad();
    virtual void GetClearWhenCellIsUnloaded();
    virtual void GetType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void FinishLoadGame(void* arg);
};

struct ActiveEffect
{
    uint8_t unk00[0x50];
    EffectItem* pEffect;
    uint8_t IsDynamicTriShape[0x10];
    ListEntry* pHitEffects;
};

extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;

void ActiveEffect_StartSound(ActiveEffect* root, void* arg);
void ProcessLists_AddTempEffect(void* manager, BSTempEffect* node);

void ActiveEffect_FinishLoadGame(ActiveEffect* root, BGSLoadFormBuffer* apLoadGameBuffer)
{
    EffectSetting* inner = root->pEffect->pEffectSetting;
    uint32_t flags = inner->data_iFlags;
    if ((uint8_t)(flags >> 0xc) & 1)
        ActiveEffect_StartSound(root, apLoadGameBuffer);

    for (ListEntry* entry = root->pHitEffects; entry != 0; entry = entry->next)
    {
        BSTempEffect* node = entry->node;
        if (node != 0)
        {
            node->FinishLoadGame(apLoadGameBuffer);
            ProcessLists_AddTempEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, node);
        }
    }
}
}   // namespace ns_ActiveEffect_FinishLoadGame

// @f4 0x140c4fa80  game/magic/ActiveEffect.cpp:752
namespace ns_ActiveEffect_Revert {
// src: REASONED sets the field to the observed constant.
void SetDwordAt90To4(uint32_t* fields) {
    fields[36] = 0x4;
}
}   // namespace ns_ActiveEffect_Revert

// @f4 0x140c4faa0  game/magic/ActiveEffect.cpp:760
namespace ns_ActiveEffect_SaveActiveEffect {
// src: PC_PDB_2019 0x140c4faa0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names, slots, bases, layouts, the save
// helpers' layering)

class TESForm;

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveData overload
// used here and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any
// other size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned char 0x140043f00; SaveSimpleData<unsigned char> 0x1400419d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned char* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned char))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned char), aiUnusuedMetaDataArg);
    }
    unsigned int GetBufferPosition() const { return iBufferPosition; }
    unsigned int StartVariableSizedValue();
    void SaveVariableSizedValue(unsigned int aiVariableValue);
    void SaveVariableSizedValue(unsigned int aiVariableValue, unsigned int aiPosition);
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};


// src: PDB 1.10.155 (the virtual destructor)
class TESForm
{
public:
    virtual ~TESForm();
};

namespace EffectArchetypes
{
    // src: PDB 1.10.155 (the enumeration's name; its enumerators are not needed here)
    enum ArchetypeID
    {
    };
}

// src: PDB 1.10.155 (base, the archetype in its data, QEffectArchetype; the size of the part used here)
class EffectSetting : public TESForm
{
public:
    EffectArchetypes::ArchetypeID QEffectArchetype() const { return eArchetype; }

private:
    uint8_t unknown008[0xC8];
    EffectArchetypes::ArchetypeID eArchetype;
};

// src: PDB 1.10.155 (member; the size, 0x28)
class EffectItem
{
public:
    uint8_t unknown000[0x10];
    EffectSetting* pEffectSetting;
    uint8_t OnRemove[0x10];
};

// src: PDB 1.10.155 (base, GetEffectItemIndex)
class MagicItem : public TESForm
{
public:
    unsigned int GetEffectItemIndex(EffectItem* apEffect) const;
};

// src: PDB 1.10.155 (the virtual destructor, slots 1 to 10, SaveGame and LoadGame in slots 11 and 12, members,
// SaveActiveEffect; the size, 0x98)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void unknownVirtual008();
    virtual void OnAdd();
    virtual void OnRemove();
    virtual void GetVisualsTarget();
    virtual void Update();
    virtual void EvaluateConditions();
    virtual void EvaluateActiveStatus();
    virtual void IsCausingHealthDamage();
    virtual void IsCausingRadDamage();
    virtual void SetLocation();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    void SaveActiveEffect(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown008[0x40];
    MagicItem* pSpell;
    EffectItem* pEffect;
    uint8_t unknown058[0x40];
};

// Saves the effect's spell and the index of its effect item in the spell, the effect's archetype, then the effect's
// own data behind a size reserved in front of it and filled in after it. The metadata argument is unused by these
// writes and the game's code shows no value for it: written 0.
void ActiveEffect::SaveActiveEffect(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveFormID(pSpell, 0);
    unsigned char ceffectIndex = static_cast<unsigned char>(pSpell->GetEffectItemIndex(pEffect));
    apSaveGameBuffer->SaveData(&ceffectIndex, sizeof(ceffectIndex), 0);
    apSaveGameBuffer->SaveVariableSizedValue(pEffect->pEffectSetting->QEffectArchetype());
    unsigned int sizePosition = apSaveGameBuffer->StartVariableSizedValue();
    unsigned int dataStart = apSaveGameBuffer->GetBufferPosition();
    SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveVariableSizedValue(apSaveGameBuffer->GetBufferPosition() - dataStart, sizePosition);
}
}   // namespace ns_ActiveEffect_SaveActiveEffect

// @f4 0x140c4fb60  game/magic/ActiveEffect.cpp:780
namespace ns_ActiveEffect_LoadActiveEffect {
class TESBoundObject;
class TESForm {
public:
    virtual ~TESForm();
};
struct EffectSetting {
    char effectState[0xd0];
    int archetype;
};
class EffectItem {
public:
    char effectData[0x10];
    EffectSetting* pEffectSetting;
};
class MagicItem : public TESForm {
    char formState[0x90];
    struct Effects : BSTArrayHeapAllocator, BSTArrayBase {} effects;
public:
    EffectItem* GetEffectItemByIndex(unsigned index) const {
        return index < effects.size ? static_cast<EffectItem**>(effects.data)[index] : 0;
    }
};
class BGSLoadGameBuffer {
public:
    char bufferState[0x24];
    unsigned currentOffset;
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
extern bool BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer* self, unsigned& aiFormID);
extern TESForm* TESForm_GetFormByNumericID(unsigned aiSearchID);
extern void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer* self, void* apData, unsigned auiSize, unsigned auiElementSize);
extern unsigned BGSLoadGameBuffer_LoadVariableSizedValue(BGSLoadGameBuffer* self);
class ActiveEffect {
public:
    struct Methods {
        void* effectMethods[12];
        void (*LoadGame)(ActiveEffect*, BGSLoadFormBuffer*);
    } *methods;
    static ActiveEffect* LoadActiveEffect(BGSLoadFormBuffer* apLoadGameBuffer);
};
extern ActiveEffect* ActiveEffectFactory_Activate(Actor* apCaster,int aeCastingSource,MagicItem* apSpell,EffectItem* apEffectItem,TESBoundObject* apSource,bool abWornEnchantment);
extern const char str_Could_not_load_active_effect_with_effect[];
extern void SaveGameWarning_char(const char* format,...);

// src: PC_PDB_2019 0x140c4fb60
ActiveEffect* ActiveEffect::LoadActiveEffect(BGSLoadFormBuffer* apLoadGameBuffer) {
    unsigned formID = 0;
    BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, formID);
    MagicItem* spell = dynamic_cast<MagicItem*>(TESForm_GetFormByNumericID(formID));
    unsigned char ceffectIndex = 0;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &ceffectIndex, 1, 1);
    unsigned savedArchetype = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    EffectItem* effect = spell ? spell->GetEffectItemByIndex(ceffectIndex) : 0;
    int archetype = effect ? effect->pEffectSetting->archetype : -1;
    unsigned size = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    unsigned start = apLoadGameBuffer->currentOffset;
    ActiveEffect* result = 0;
    if (static_cast<unsigned>(archetype) == savedArchetype) {
        result = ActiveEffectFactory_Activate(0, MagicSystem::CASTING_SOURCE_COUNT, spell, effect, 0, false);
        result->methods->LoadGame(result, apLoadGameBuffer);
    }
    if (apLoadGameBuffer->currentOffset < start + size)
        apLoadGameBuffer->currentOffset = start + size;
    if (!result)
        SaveGameWarning_char(str_Could_not_load_active_effect_with_effect, ceffectIndex, savedArchetype);
    return result;
}
}   // namespace ns_ActiveEffect_LoadActiveEffect

// @f4 0x140c4fcb0  game/magic/ActiveEffect.cpp:811
namespace ns_ActiveEffect_IsCaster {
class ActiveEffect;
class Actor;
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void* a, void* b);

struct RefCountBase {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct RefCounted {
    uint8_t unk00[0x20];
    RefCountBase base;
};

extern "C" bool ActiveEffect_IsCaster(void* self, void* other)
{
    uint32_t id = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x38);
    void* result = nullptr;
    uint32_t key = id;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&key, &result);
    RefCounted* obj = static_cast<RefCounted*>(result);
    bool same = (obj == other);
    if (obj != nullptr) {
        RefCountBase* base = &obj->base;
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3FF) == 0) {
            void** vtbl = base->vtable;
            reinterpret_cast<void(*)(RefCountBase*)>(vtbl[1])(base);
        }
    }
    return same;
}
}   // namespace ns_ActiveEffect_IsCaster

// @f4 0x140c4fd20  game/magic/ActiveEffect.cpp:833
namespace ns_ActiveEffect_Compare {

// Effect setting flags used for sorting: bit 9 flags an effect without a duration,
// bit 10 one without a magnitude. Both sort as if they held the largest value.
class TESFileArray;
class TESBoundObject;
class EffectSetting
{
public:
	bool	IsNoDuration() const { return (uiFlags & 0x200) != 0; }
	bool	IsNoMagnitude() const { return (uiFlags & 0x400) != 0; }

	void*		pUnk00;			// 00
	TESFileArray*		pUnk08;			// 08
	void*		pUnk10;			// 10
	void*		pUnk18;			// 18
	void*		pUnk20;			// 20
	void*		pUnk28;			// 28
	void*		pUnk30;			// 30
	TESBoundObject*		pUnk38;			// 38
	void*		pUnk40;			// 40
	void*		pUnk48;			// 48
	void*		pUnk50;			// 50
	void*		pUnk58;			// 58
	void*		pUnk60;			// 60
	void*		pUnk68;			// 68
	unsigned int	uiFlags;		// 70
};

class EffectItem
{
public:
	void*				pUnk00;			// 00
	void*				pUnk08;			// 08
	EffectSetting*			pEffectSetting;		// 10

	const BGSLocalizedString&	GetEffectName() const;
};

class MagicItem;
class ActiveEffect
{
public:
	virtual int	Compare(ActiveEffect* apCompare);	// 00
	void*		pUnk08;			// 08
	void*		pUnk10;			// 10
	ActiveEffect*		pUnk18;			// 18
	void*		pUnk20;			// 20
	void*		pUnk28;			// 28
	void*		unkPersistentSound;	// 30
	void*		hCaster;		// 38
	NiNode*		spSourceNode;		// 40
	MagicItem*		pSpell;			// 48
	EffectItem*	pEffect;		// 50
	MagicTarget*		pTarget;		// 58
	TESBoundObject*		pSource;		// 60
	void*		pHitEffects;		// 68
	MagicItem*		pDisplacementSpell;	// 70
	float		fElapsedSeconds;	// 78
	float		fDuration;		// 7c
	float		fMagnitude;		// 80
	unsigned int	uiFlags;		// 84
	int		eConditionStatus;	// 88
	unsigned short	usUniqueID;		// 8c
	int		eCastingSource;		// 90

	float		GetMagnitude() const;
};

int BSsprintf(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

// src: PC_PDB_2019 0x140c4fd20
int ActiveEffect::Compare(ActiveEffect* apCompare)
{
	char		ucompare2[0x100];
	char		ucompare1[0x100];
	EffectItem*	pEffect;

	pEffect = this->pEffect;
	BSsprintf(ucompare1, 0x100, "%c%.30s%.1f%.1f", 'A',
		pEffect->GetEffectName().QString(),
		pEffect->pEffectSetting->IsNoMagnitude() ? 1000.0f : this->GetMagnitude(),
		pEffect->pEffectSetting->IsNoDuration() ? 1000.0f : this->fDuration);

	pEffect = apCompare->pEffect;
	BSsprintf(ucompare2, 0x100, "%c%.30s%.1f%.1f", 'A',
		pEffect->GetEffectName().QString(),
		pEffect->pEffectSetting->IsNoMagnitude() ? 1000.0f : apCompare->GetMagnitude(),
		pEffect->pEffectSetting->IsNoDuration() ? 1000.0f : apCompare->fDuration);

	return _stricmp(ucompare1, ucompare2);
}
}   // namespace ns_ActiveEffect_Compare

// @f4 0x140c4fe80  game/magic/ActiveEffect.cpp:937
namespace ns_ActiveEffect_ForEachHitEffect {
class ReferenceEffect;

class ActiveEffect
{
public:
    class HitEffectVisitor
    {
    public:
        virtual ~HitEffectVisitor();
        virtual int Visit(ReferenceEffect* apEffect);
    };

    void ForEachHitEffect(HitEffectVisitor& arVisitor);

    char pad0[0x68];
    BSSimpleList<ReferenceEffect*>* pHitEffects;
};

// src: PC_PDB_2019 0x140c4fe80
void ActiveEffect::ForEachHitEffect(HitEffectVisitor& arVisitor)
{
    int result = 1;
    for (BSSimpleList<ReferenceEffect*>* node = pHitEffects; node && (node->m_pkNext || node->m_item) && result == 1; node = node->m_pkNext)
        result = arVisitor.Visit(node->m_item);
}
}   // namespace ns_ActiveEffect_ForEachHitEffect

// @f4 0x140c4fee0  game/magic/ActiveEffect.cpp:979
namespace ns_ActiveEffect_InRange {
class Actor;
class MagicItem;
class MagicTarget;


// src: PC_PDB_2019 GetSmartPointer declaration
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};


template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& handle,
                                NiPointer<T>& pointer) throw();
};


// src: modding community and the position member access
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // Partial layout. Only the inherited reference count and position are used.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    __m128 position;
};

// src: PC_PDB_2019 Actor layout
class Actor : public TESObjectREFR {};


// src: PC_PDB_2019 callee declaration
class MagicTarget {
public:
    Actor* GetTargetAsActor();
};

extern const float fMagicUnitsPerFoot_uValue_str;

// src: PC_PDB_2019 ActiveEffect layout
class ActiveEffect : public BSIntrusiveRefCounted {
public:
    virtual ~ActiveEffect();
    bool InRange(Actor* apCasterOverride) const;

private:
    // src: reasoned accessors for effect range and participants
    int GetArea() const { return pEffect ? pEffect->GetArea() : 0; }
    Actor* GetTargetActor() const { return pTarget ? pTarget->GetTargetAsActor() : nullptr; }

    Actor* ResolveCaster(Actor* caster) const
    {
        if (!caster) {
            NiPointer<Actor> spcaster;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                decltype(hCaster)(hCaster), spcaster);
            caster = spcaster.get();
        }
        return caster;
    }

    static bool ContainsTarget(Actor* caster, Actor* target, int area)
    {
        if (!target || !caster || (area <= 0 && target != caster))
            return false;

        const float range = static_cast<float>(area) * fMagicUnitsPerFoot_uValue_str;
        __m128 displacement = _mm_sub_ps(caster->position, target->position);
        displacement = _mm_mul_ps(displacement, displacement);
        __m128 yz = _mm_shuffle_ps(displacement, displacement, _MM_SHUFFLE(2, 1, 2, 1));
        displacement = _mm_add_ss(displacement, yz);
        yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
        displacement = _mm_add_ss(displacement, yz);
        return range * range >= _mm_cvtss_f32(displacement);
    }

    ActiveEffectReferenceEffectController HitEffectController;
    BSSoundHandle PersistentSound;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hCaster;
    NiPointer<NiNode> spSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
};

// src: PC_PDB_2019 0x140c4fee0
bool ActiveEffect::InRange(Actor* apCasterOverride) const
{
    return ContainsTarget(ResolveCaster(apCasterOverride), GetTargetActor(), GetArea());
}
}   // namespace ns_ActiveEffect_InRange

// @f4 0x140c4ffd0  game/magic/ActiveEffect.cpp:1161
namespace ns_ActiveEffect_ShouldDispelOnDeath {
// src: reasoned (effect setting data; flag bit 28 at 0x70)
struct EffectSetting
{
    bool IsDetrimental() const { return (flags >> 28) & 1; }

    uint8_t  unk00[0x70];
    uint32_t flags; // 0x70
};

// src: reasoned
struct EffectItem
{
    uint8_t                  unk00[0x10];
    EffectSetting* setting; // 0x10
};

// src: RTTI
class AbsorbEffect
{
public:
    bool ActiveEffect_ShouldDispelOnDeath() const;

    uint8_t               unk00[0x50];
    EffectItem* effect; // 0x50
};

// Virtual slot 19: whether the effect is beneficial (setting flag bit 28 clear).
bool AbsorbEffect::ActiveEffect_ShouldDispelOnDeath() const
{
    return !effect->setting->IsDetrimental();
}
}   // namespace ns_ActiveEffect_ShouldDispelOnDeath

// @f4 0x140c4fff0  game/magic/ActiveEffect.cpp:1168


bool ActiveEffect::GetAllowMultipleCastingSourceStacking() const
{
    return false;
}


// @f4 0x140c50000  game/magic/ActiveEffect.cpp:1237
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ActiveEffect_SetExplosionLocation(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x10));
    (*reinterpret_cast<void (***)(char*)>((self + 0x10)))[30]((self + 0x10));
}

// @f4 0x140c50020  game/magic/ActiveEffect.cpp:156
void ActiveEffect_StopHitEffects();
extern char* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ActiveEffect_ClearTarget(char* self)
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    uint8_t value2 = *((value1 + 0x100D));
    if (value2 == 0) {
        ActiveEffect_StopHitEffects();
        char* value4 = *reinterpret_cast<char**>((self + 0x58));
        if (value4 != 0) {
            char* value5 = *reinterpret_cast<char**>(self);
            (*reinterpret_cast<void (***)(char*)>(self))[21](self);
            *reinterpret_cast<char**>((self + 0x58)) = 0;
        }
    }
}

// @f4 0x140c50070  game/magic/ActiveEffect.cpp:173


// src: RTTI (slot 21 of ActiveEffect's vtable, shared with 16 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ActiveEffect::ClearTargetImpl()
{
}


// @f4 0x140c50150  game/magic/ActiveEffect.cpp:967
namespace ns_ActiveEffect_CanFinish {
// Whether the effect may finish: when none of the flag bits 0x60 is set, when bit 15 is set, or when the object at
// +0x48 passes MagicItem_IsPermanent.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// The object at +0x48 of an active effect (its type is not named by an allowed source)
class MagicItem
{
public:
    bool MagicItem_IsPermanent() const;
};

// src: RTTI (ActiveEffect); fields are named by their offset
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    bool IsBitClear(uint32_t bit) const { return (~(uiFlags >> bit) & 1) != 0; }
    bool CanFinish() const;

    unsigned char unknown008[0x40];
    MagicItem* pSpell;   // 048
    unsigned char unknown050[0x34];
    uint32_t uiFlags;                 // 084 (flags)
};

bool ActiveEffect::CanFinish() const
{
    if (!(uiFlags & 0x60) || !IsBitClear(15) || pSpell->MagicItem_IsPermanent())
        return true;
    return false;
}
}   // namespace ns_ActiveEffect_CanFinish

// @f4 0x140c50830  game/magic/ActiveEffect.cpp:576
namespace ns_ActiveEffect_StartSound {
class BSSoundHandle {
public:
    unsigned instance;
    bool assumeSuccess;
    unsigned char state;
    BSSoundHandle() : instance(~0u), assumeSuccess(false), state(0) {}
};
class BGSSoundDescriptorForm { public: char base[0x20]; BSISoundDescriptor descriptor; };
class Actor { public: BSSoundHandle PlayASound(const BGSSoundDescriptorForm &, bool); };
class MagicTarget {
public:
    struct Table { void *base[2]; TESObjectREFR *(*GetTargetStatsObject)(MagicTarget *); } *table;
};
class MagicItem {
public:
    struct Table { void *base[0x67]; int (*GetSpellType)(MagicItem *); } *table;
};
class EffectSetting { public: char base[0x70]; unsigned flags; };
class EffectItem { public: char data[0x10]; EffectSetting *pEffectSetting; };
extern BGSSoundDescriptorForm *EffectSetting_GetSound(const EffectSetting *, int);
extern Actor *MagicTarget_GetTargetAsActor(MagicTarget *);
extern BSAudio &BSAudioManager_QInstance();
extern float BSAudioManager_GetListenerDistance(const BSAudioManager *, const NiPoint3 &);
extern bool BSAudioManager_GetSoundHandle(BSAudioManager *, BSSoundHandle &, const BSISoundDescriptor &, float, unsigned, void *);
extern bool BSSoundHandle_SetPosition(BSSoundHandle *, const NiPoint3 &);
extern bool BSSoundHandle_Play(BSSoundHandle *);
extern unsigned BSSoundHandle_IsValid(const BSSoundHandle *);
extern bool BSSoundHandle_Stop(BSSoundHandle *);
extern bool BSSoundHandle_Release(BSSoundHandle *, bool);
class NiNode;
class ActiveEffect {
    char base[0x30];
    BSSoundHandle PersistentSound;
    unsigned hCaster;
    NiNode* spSourceNode;
    MagicItem *pSpell;
    EffectItem *pEffect;
    MagicTarget *pTarget;
    EffectSetting *GetBaseObject() const { return pEffect->pEffectSetting; }
protected:
    void StartSound();
};

// src: PC_PDB_2019 0x140c50830
void ActiveEffect::StartSound() {
    BGSSoundDescriptorForm *sound = EffectSetting_GetSound(GetBaseObject(), MagicSystem::ESSID_HIT);
    if (sound && pTarget && pSpell->table->GetSpellType(pSpell) != 4) {
        BSSoundHandle soundHandle;
        Actor *actor = MagicTarget_GetTargetAsActor(pTarget);
        bool persistent = (GetBaseObject()->flags & 0x1000) != 0;
        if (actor) {
            soundHandle = actor->PlayASound(*sound, true);
        } else if (TESObjectREFR *target = pTarget->table->GetTargetStatsObject(pTarget)) {
            const NiPoint3 &position = target->data.Location;
            float distance = BSAudioManager_GetListenerDistance(&BSAudioManager_QInstance(), position);
            BSAudioManager_GetSoundHandle(&BSAudioManager_QInstance(), soundHandle, sound->descriptor, distance, 0x10, 0);
            BSSoundHandle_SetPosition(&soundHandle, position);
            BSSoundHandle_Play(&soundHandle);
        }
        if (persistent) {
            if (BSSoundHandle_IsValid(&PersistentSound) & 0xff) {
                BSSoundHandle_Stop(&PersistentSound);
                BSSoundHandle_Release(&PersistentSound, true);
            }
            PersistentSound = soundHandle;
        }
    }
}
}   // namespace ns_ActiveEffect_StartSound

// @f4 0x140c50990  game/magic/ActiveEffect.cpp:369
namespace ns_ActiveEffect_StartHitEffects {
class ActiveEffectReferenceEffectController {
public:
    virtual void Unk00();
    virtual void HandleEvent();
    virtual void GetElapsedTime();
    virtual void GetScale();
    virtual void SwitchAttachedRoot();
    virtual void GetSourcePosition();
    virtual void GetUseSourcePosition();
    virtual void GetNoInitialFlare();
    virtual void GetEffectPersists();
    virtual void GetGoryVisuals();
    virtual void RemoveHitEffect();
    virtual void GetTargetReference();
    virtual void* GetPrimary();
    virtual void* GetSecondary();
};

class ActiveEffect {
public:
    virtual void Unk00();
    virtual void AdjustForPerks();
    virtual void OnAdd();
    virtual void OnRemove();
    virtual void* GetTarget();

    uint64_t unk08;
    ActiveEffectReferenceEffectController HitEffectController;
public:
    void StartHitEffects();
};

bool PlayerCharacter_AllowHitEffects(ActiveEffect* owner);
void ActiveEffectReferenceEffectController_SetTarget(ActiveEffectReferenceEffectController* handle, void* target);
void TaskQueueInterface_QueueMHEInstantiateHitEffects(void* manager, ActiveEffect* owner);
extern void* TaskQueueInterface_pInstance;

// When the handle holds something and the owner is ready, rebinds the handle to the owner's target and notifies the manager.
void ActiveEffect::StartHitEffects() {
    if (HitEffectController.GetPrimary() || HitEffectController.GetSecondary()) {
        if (PlayerCharacter_AllowHitEffects(this)) {
            ActiveEffectReferenceEffectController_SetTarget(&HitEffectController, GetTarget());
            TaskQueueInterface_QueueMHEInstantiateHitEffects(TaskQueueInterface_pInstance, this);
        }
    }
}
}   // namespace ns_ActiveEffect_StartHitEffects

// @f4 0x140c50c20  game/magic/ActiveEffect.cpp:1226


bool ActiveEffect::CheckCustomSkillUseConditions() const
{
    return true;
}


// @f4 0x140c50c30  game/magic/ActiveEffect.cpp:1231
namespace ns_ActiveEffect_GetCustomSkillUseMagnitudeMultiplier {
float ActiveEffect_GetCustomSkillUseMagnitudeMultiplier()
{
    return 1.0f;
}
}   // namespace ns_ActiveEffect_GetCustomSkillUseMagnitudeMultiplier

// @f4 0x140c50d70  game/magic/ActiveEffect.cpp:394
void* TESObjectREFR_Get3D(void*);

bool ShouldDeferAudioVisual(void* object)
{
    if (object != 0) {
        if (TESObjectREFR_Get3D(object) == 0) {
            return true;
        }
    }
    return false;
}

// @f4 0x140c50da0  game/magic/ActiveEffect.cpp:1351
namespace ns_ActiveEffect_ResetMagnitude_MagicTarget_IPostCreationModification {
extern "C" float EffectItem_GetMagnitude(void* self);
extern "C" void ActiveEffect_Adjust(void* self, float a, uint32_t b);
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void* a, void* b);

struct ActiveEffect {
    void** vtbl;
    uint8_t unk08[0x30];
    uint32_t hCaster;
    uint8_t unk3c[0x14];
    EffectItem* pEffect;
    MagicTarget* pTarget;
    uint8_t unk60[0x20];
    float fMagnitude;
};

extern "C" void ActiveEffect_ResetMagnitude_MagicTarget_IPostCreationModification(ActiveEffect* self, float afResistance, void* r8, void* apCallback)
{
    float f = EffectItem_GetMagnitude(self->pEffect);
    self->fMagnitude = f;
    if (apCallback != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(apCallback);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[1])(apCallback, self);
    }
    ActiveEffect_Adjust(self, afResistance, 0);
    void* rdi = r8;
    if (rdi == nullptr) {
        uint32_t v = self->hCaster;
        void* out = nullptr;
        uint32_t key = v;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&key, &out);
        rdi = out;
        if (rdi != nullptr) {
            RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rdi) + 0x20);
            long old = _InterlockedExchangeAdd(&rc->refCount, -1);
            long val = old - 1;
            if ((val & 0x3ff) == 0) {
                void** vtbl2 = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
            }
        }
    }
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*, void*, void*)>(vtbl[1])(self, rdi, self->pTarget);
    void** vtbl3 = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*, void*)>(vtbl3[2])(self, self->pTarget);
}
}   // namespace ns_ActiveEffect_ResetMagnitude_MagicTarget_IPostCreationModification

// @f4 0x140c50e80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActiveEffect_lambda_7bad845e_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool ActiveEffect_lambda_7bad845e_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_ActiveEffect_lambda_7bad845e_operator_call

// @f4 0x140c50f00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActiveEffect_lambda_e66890e6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ActiveEffect_lambda_e66890e6_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ActiveEffect_lambda_e66890e6_operator_call

// @f4 0x140c50f80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActiveEffect_lambda_1501d0e5_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ActiveEffect_lambda_1501d0e5_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ActiveEffect_lambda_1501d0e5_operator_call

// @f4 0x140c51010  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActiveEffect_lambda_1f7cfdda_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActiveEffect_lambda_1f7cfdda_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ActiveEffect_lambda_1f7cfdda_operator_call

// @f4 0x140c51060  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActiveEffect_lambda_1f7cfdda_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActiveEffect_lambda_1f7cfdda_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ActiveEffect_lambda_1f7cfdda_helper_func_cdecl

// @f4 0x140c510e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActiveEffect_lambda_a1f69a2a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ActiveEffect_lambda_a1f69a2a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ActiveEffect_lambda_a1f69a2a_operator_call

// @f4 0x140c51100  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActiveEffect_lambda_a1f69a2a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool ActiveEffect_lambda_a1f69a2a_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_ActiveEffect_lambda_a1f69a2a_helper_func_cdecl

// @f4 0x140c51130  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActiveEffect_lambda_45f838bf_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool ActiveEffect_lambda_45f838bf_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_ActiveEffect_lambda_45f838bf_operator_call

// @f4 0x140c51180  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActiveEffect_lambda_45f838bf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActiveEffect_lambda_45f838bf_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ActiveEffect_lambda_45f838bf_helper_func_cdecl

// @f4 0x140c51200  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_FindAppropriateDisplaceEffect {
namespace MagicSystem
{
    enum SpellType
    {
        kSpell,
        kDisease,
        kPower,
        kLesserPower,
        kAbility,
        kPoison,
        kEnchantment,
        kAlchemy
    };
}

class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void Unk005(); virtual void Unk006();
    virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm();
    virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame();
    virtual void InitLoadGame(); virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap();
    virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound();
    virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem();
    virtual void IsWater(); virtual void Unk050(); virtual void Unk051(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm();
    virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName();
    virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl();
    virtual void GetDesirability(); virtual void IsBoundAnimObject(); virtual void GetWaterType(); virtual void IsAutoCalc(); virtual void SetAutoCalc(); virtual void Unk078();
    virtual void UnClone3D(); virtual void IsMarker(); virtual void IsOcclusionMarker(); virtual void Unk082(); virtual void IncRef(); virtual void DecRef();
    virtual void LoadGraphics(); virtual void CreateInstanceData(); virtual void GetBaseInstanceData(); virtual void GetAttachedMarkersVisible(); virtual void SetAttachedMarkersVisible(); virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType(); virtual void GetObjectVoiceType(); virtual void GetSoundForTag(); virtual void Unk094(); virtual void Unk095(); virtual void GetActivateText();
    virtual void CalculateDoFavor(); virtual void HandleRemoveItemFromContainer(); virtual void OnRemove3D(); virtual void OnCheckModels(); virtual void OnCopyReference(); virtual void OnFinishScale();
    virtual MagicSystem::SpellType GetSpellType() const;
};

class AlchemyItem : public MagicItem
{
public:
    struct Data
    {
        int32_t iCostOverride;
        uint32_t uiFlags;
        MagicItem* pAddictionItem;
    };

    uint8_t baseClasses[0x1a0];
    Data data;
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    bool IsActive() const
    {
        return static_cast<uint8_t>(~(uiFlags >> 15)) & 1;
    }

    uint64_t unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40;
    MagicItem* pSpell;
    uint64_t unknown50, unknown58, unknown60, unknown68, unknown70;
    uint64_t unknown78;
    uint32_t fMagnitude;
    uint32_t uiFlags;
};

enum ForEachResult { kStop, kContinue };

struct FindAppropriateDisplaceEffect
{
    MagicItem* spell;
    MagicItem* addiction;
    bool found;

    ForEachResult operator()(ActiveEffect* const& apEffect)
    {
        found = apEffect && apEffect->IsActive() &&
                (apEffect->pSpell == spell ||
                 (apEffect->pSpell->GetSpellType() == MagicSystem::kAlchemy &&
                  static_cast<AlchemyItem*>(apEffect->pSpell)->data.pAddictionItem == addiction));
        return found ? kStop : kContinue;
    }
};

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(ActiveEffect** apEntry) : entry(apEntry) {}
        ActiveEffect*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        ActiveEffect** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data));
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data) + size);
    }

    ForEachResult BSTArray_ForEach_FindAppropriateDisplaceEffect(FindAppropriateDisplaceEffect& arFunctor) const;
};

// src: PC_PDB_2019 0x140c51200 (BSTArray<BSTSmartPointer<ActiveEffect>>::ForEach<FindAppropriateDisplaceEffect>; placeholder name)
ForEachResult ActiveEffectList::BSTArray_ForEach_FindAppropriateDisplaceEffect(FindAppropriateDisplaceEffect& functor) const
{
    ForEachResult result = kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_FindAppropriateDisplaceEffect

// @f4 0x140c512d0  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_FindAppropriateDisplaceEffect {
class TESObjectREFR;

void BSTArray_ForEach_FindAppropriateDisplaceEffect(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_FindAppropriateDisplaceEffect();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_FindAppropriateDisplaceEffect()
{
    unk18++;
    BSTArray_ForEach_FindAppropriateDisplaceEffect(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_FindAppropriateDisplaceEffect

// @f4 0x140c512f0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_CollectUsedUniqueIDsFunctor {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// An effect running on a magic target.  src: PC_PDB_2019 ActiveEffect (usUniqueID at 0x8c)
class MagicItem;
class TESBoundObject;

// A reference to an ActiveEffect.  src: PC_PDB_2019 BSTSmartPointer<ActiveEffect>
struct Unknown_Ptr {
    ActiveEffect* pObject;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown_Result {
    kStop = 0,
    kContinue = 1,
};

// Collects the unique ids of the effects.  src: PC_PDB_2019 (anonymous namespace)::CollectUsedUniqueIDsFunctor
struct CollectUsedUniqueIDsFunctor {
    Unknown_Result operator()(const Unknown_Ptr& effect)
    {
        if (effect.pObject) {
            uint16_t id = effect.pObject->usUniqueID;
            if (id) {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.allocator = &allocator;
                uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint16_t));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                uint16_t* slot = static_cast<uint16_t*>(allocator.data) + index;
                if (slot) {
                    *slot = id;
                }
            }
        }
        return kContinue;
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Ptr* item) : item(item) {}
    Unknown_Ptr*& Get() { return item; }
    Unknown_Ptr& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Ptr* item;
};

// A BSTArray<BSTSmartPointer<ActiveEffect>> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        Unknown_Ptr* first = nullptr;
        if (size) {
            first = static_cast<Unknown_Ptr*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Ptr*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    // Visits every effect until the functor stops.  src: PC_PDB_2019 0x140c512f0 (BSTArray::ForEach)
    Unknown_Result BSTArray_ForEach_CollectUsedUniqueIDsFunctor(CollectUsedUniqueIDsFunctor& functor);
};

Unknown_Result Unknown_Array::BSTArray_ForEach_CollectUsedUniqueIDsFunctor(CollectUsedUniqueIDsFunctor& functor)
{
    Unknown_Result result = kContinue;
    for (auto& item : *this) {
        result = functor(item);
        if (result != kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_CollectUsedUniqueIDsFunctor

// @f4 0x140c513c0  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_CollectUsedUniqueIDsFunctor {
class TESObjectREFR;

void BSTArray_ForEach_CollectUsedUniqueIDsFunctor(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_CollectUsedUniqueIDsFunctor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_CollectUsedUniqueIDsFunctor()
{
    unk18++;
    BSTArray_ForEach_CollectUsedUniqueIDsFunctor(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_CollectUsedUniqueIDsFunctor

// @f4 0x140c513e0  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_FindAppropriateDisplaceEffect {
extern "C" void BSTArray_ForEach_FindAppropriateDisplaceEffect(void* object, void* argument);

// A reference-counted object with a byte liveness count.  src: reasoned name
struct RefCounted18
{
    void* m_pVtable;       // 0x00
    uint8_t m_auGap08[0x10];
    uint8_t m_uRefCount;   // 0x18
};

// The host's virtual getter.  src: reasoned name
struct GetterVtbl
{
    void* m_apSlots[7];
    RefCounted18* (*m_pfnGet)(void* self);
};

// The object the getter is called on.  src: reasoned name
struct MagicTarget
{
    GetterVtbl* m_pVtable;  // 0x00
    void ForEachActiveEffect(void* argument);
};

// src: reasoned name — calls the getter and applies the argument to a live result.
void MagicTarget::ForEachActiveEffect(void* arFunc)
{
    RefCounted18* result = m_pVtable->m_pfnGet(this);
    if (result)
    {
        ++result->m_uRefCount;
        BSTArray_ForEach_FindAppropriateDisplaceEffect(result, arFunc);
        --result->m_uRefCount;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_FindAppropriateDisplaceEffect

// @f4 0x140c51420  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_CollectUsedUniqueIDsFunctor {
void BSTArray_ForEach_CollectUsedUniqueIDsFunctor(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MagicTarget_ForEachActiveEffect_CollectUsedUniqueIDsFunctor(char* self, char* arFunc)
{
    char* value1 = *reinterpret_cast<char**>(self);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(self))[7](self);
    if (result2 != 0) {
        *((result2 + 0x18)) += 1;
        BSTArray_ForEach_CollectUsedUniqueIDsFunctor(result2, arFunc);
        *((result2 + 0x18)) -= 1;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_CollectUsedUniqueIDsFunctor

// @f4 0x140c51460  shared/misc/GlobalFunc.h:166
namespace ns_ReplaceTagsWithText_ActiveEffectReplaceTagsFunc {
// ReplaceTagsWithText<ActiveEffectReplaceTagsFunc> (src: PC_PDB_2019 0x140c51460): copies the text into a scrap buffer, then rebuilds
// it with each <tag.member=label> replaced by what the functor gives for it ("Cap" in the member capitalizes
// the first letter of the replacement); a tag the functor does not know, and any other '<', is copied as it is.
// The body is the one of its sibling instance ReplaceTagsWithText<EffectItemReplaceTagsFunc> (0x14006da50).
// src: f4decomp symbol map (ScrapHeap::Allocate and Deallocate, MemoryManager::GetThreadScrapHeap and
//      UpdateInitState, BSStringT::Set, QLength and operator+=, ActiveEffectReplaceTagsFunc::operator())
// src: PDB 1.10.155 (MemoryManager::Instance, BSStringT's template arguments, members and member functions,
//      the parameter names)


extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};


template <>
class BSStringT<char, -1, DynamicMemoryManagementPol>
{
public:
    bool Set(const char* apString, size_t aMaxLength);
    const char* QString() const { return pString ? pString : ""; }
    size_t QByteLength() const { return sLen == 0xFFFF ? strlen(pString) : sLen; }
    size_t QByteLengthWithNull() const { return QByteLength() + 1; }
    size_t QLength() const { return sLen == 0xFFFF ? static_cast<unsigned int>(strlen(pString)) : sLen; }
    void SetLength(size_t auiLength) { sLen = static_cast<unsigned short>(auiLength <= 0xFFFF ? auiLength : 0xFFFF); }
    void SetChar(size_t auiIndex, const char& arChar)
    {
        if (pString && auiIndex < QLength())
        {
            pString[auiIndex] = arChar;
            if (arChar == 0)
                SetLength(auiIndex);
        }
    }
    BSStringT& operator+=(const char* apString);

    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 0x140c51a50 (its operator(), defined in the game's ActiveEffect.cpp)
class ActiveEffectReplaceTagsFunc
{
public:
    const char* operator()(const char* apTag, const char* apMember, const char* apLabel);
};

template <class ReplaceFunc>
void ReplaceTagsWithText(BSString& aInOutText, ReplaceFunc& arReplaceFunc);

template <>
void ReplaceTagsWithText<ActiveEffectReplaceTagsFunc>(BSString& aInOutText, ActiveEffectReplaceTagsFunc& arReplaceFunc)
{
    if (!strchr(aInOutText.QString(), '<'))
        return;

    unsigned int uiBufferSize = static_cast<unsigned int>(aInOutText.QByteLengthWithNull());
    char* pBuffer = static_cast<char*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiBufferSize, 8));
    strcpy_s(pBuffer, uiBufferSize, aInOutText.QString());
    aInOutText.Set("", 0);

    char* pText = pBuffer;
    char* pTagStart = strchr(pBuffer, '<');
    while (pTagStart)
    {
        bool bReplaced = false;
        char* pTagEnd = strchr(pTagStart, '>');
        if (pTagEnd)
        {
            *pTagEnd = 0;
            char* pMember = strchr(pTagStart, '.');
            if (pMember && pMember > pTagEnd)
                pMember = NULL;
            char* pLabel = strchr(pTagStart, '=');
            if (pLabel && pLabel > pTagEnd)
                pLabel = NULL;
            if (pMember)
                *pMember++ = 0;
            if (pLabel)
                *pLabel++ = 0;

            bool bCapitalize = false;
            if (pMember)
            {
                char* pCap = strstr(pMember, "Cap");
                if (pCap)
                {
                    bCapitalize = true;
                    *pCap = 0;
                }
            }

            const char* pReplacement = arReplaceFunc(pTagStart + 1, pMember, pLabel);
            if (pReplacement)
            {
                *pTagStart = 0;
                aInOutText += pText;
                unsigned int uiStart = 0;
                if (bCapitalize)
                    uiStart = static_cast<unsigned int>(aInOutText.QLength());
                aInOutText += pReplacement;
                if (bCapitalize && *pReplacement && !isupper(static_cast<unsigned char>(*pReplacement)))
                    aInOutText.SetChar(uiStart, static_cast<char>(toupper(static_cast<unsigned char>(*pReplacement))));
                pText = pTagEnd + 1;
                bReplaced = true;
            }
            else
            {
                *pTagEnd = '>';
                if (pMember)
                    pMember[-1] = '.';
                if (pLabel)
                    pLabel[-1] = '=';
            }
        }
        if (!bReplaced)
        {
            *pTagStart = 0;
            aInOutText += pText;
            aInOutText += "<";
            pText = pTagStart + 1;
        }
        pTagStart = strchr(pText, '<');
    }
    aInOutText += pText;
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pBuffer);
}
}   // namespace ns_ReplaceTagsWithText_ActiveEffectReplaceTagsFunc

// @f4 0x140c51790  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_unsigned_short_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<ushort>: a BSTArray<ushort, BSScrapArrayAllocator>.
class UshortScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    UshortScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
UshortScrapArray* UshortScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(uint16_t));
    return this;
}
}   // namespace ns_BSScrapArray_unsigned_short_ctor_uint

// @f4 0x140c51820  bscore/BSTArray.inl:56
namespace ns_BSTArray_unsigned_short_BSScrapArrayAllocator_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<ushort, BSScrapArrayAllocator>
class UshortScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    UshortScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
UshortScrapBSTArray* UshortScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, sizeof(uint16_t));
    return this;
}
}   // namespace ns_BSTArray_unsigned_short_BSScrapArrayAllocator_ctor_uint

// @f4 0x140c518f0  game/magic/ActiveEffect.cpp:62
namespace ns_CollectUsedUniqueIDsFunctor_ctor {
void BSTArrayBase_ctor(char*);
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* CollectUsedUniqueIDsFunctor_ctor(char* self)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<char**>(((self + 0x18) - 0x18)) = 0;
    *reinterpret_cast<char**>(((self + 0x18) - 0x10)) = 0;
    *reinterpret_cast<uint32_t*>(((self + 0x18) - 0x8)) = 0;
    BSTArrayBase_ctor((self + 0x18));
    out1.f0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    out1.f8 = self;
    BSTArrayBase_InitialReserve((self + 0x18), &out1, 0x100, 2);
    return self;
}
}   // namespace ns_CollectUsedUniqueIDsFunctor_ctor

// @f4 0x140c519a0
namespace ns_ActiveEffectReplaceTagsFunc_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void ActiveEffectReplaceTagsFunc_dtor(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace ns_ActiveEffectReplaceTagsFunc_dtor

// @f4 0x140c51a00
void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);

// src: REASONED; Releases the small array storage and base.
void CollectUsedUniqueIDsFunctor_dtor(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        BSScrapArrayAllocator_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x18);
}

// @f4 0x140c51a50  game/magic/ActiveEffect.cpp:1268
namespace ns_ActiveEffectReplaceTagsFunc_operator_call {
// Replaces one tag of an active effect's description text: the magnitude
// (adjusted for negation, percentage display and difficulty), the duration
// (rounded), the area, or the value of a named global; any other tag is kept
// as it is. The result is written between the prefix and suffix and returned.


extern char str_empty[];

template <class CharT, int Capacity, class Policy>
class BSStringT
{
public:
    bool Set(const CharT* text, size_t length);

    const CharT* c_str() const { return data ? data : str_empty; }

    CharT*   data;
    uint16_t size;
    uint16_t capacity;
};

class BSString : public BSStringT<char, -1, DynamicMemoryManagementPol>
{
};

int FormatBSString(BSString* out, const char* format, ...);

class ActorValueInfo
{
public:
    uint8_t  pad000[0x16c];
    uint32_t flags;

    bool IsPercentage() const { return ((flags >> 23) & 1) != 0; }
};

class EffectSetting
{
public:
    bool ShouldNegateMagnitude(const ActorValueInfo& actorValue);

    uint8_t         pad000[0x70];
    uint32_t        flags;
    uint8_t         pad074[0x64];
    ActorValueInfo* primaryActorValue;

    bool IsDetrimental() const { return ((flags >> 1) & 1) != 0; }
    bool HidesDuration() const { return ((flags >> 9) & 1) != 0; }
    bool HidesMagnitude() const { return ((flags >> 10) & 1) != 0; }
    bool HidesArea() const { return ((flags >> 11) & 1) != 0; }
};

class Effect
{
public:
    uint32_t GetHostileFlag() const;
    bool IsHostile() const { return static_cast<uint8_t>(GetHostileFlag()) != 0; }
};

class EffectItem : public Effect
{
public:
    int GetArea() const;

    uint8_t        pad000[0x10];
    EffectSetting* setting;
};

class ActiveEffect
{
public:
    float GetMagnitude() const;

    uint8_t     pad000[0x50];
    EffectItem* effect;
    uint8_t     pad058[0x24];
    float       duration;
};


class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    uint8_t         pad000[0xd8];
    ActorValueInfo* health;
};


struct TESForm
{
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct TESGlobal : TESForm
{
    uint8_t pad1b[0x15];
    float   value;
};

extern Actor* pPlayer_2;
extern char str_MAG[];
extern char str_DUR[];
extern const float real_42c80000;
extern const float real_3f000000;

TESForm* TESForm_GetFormByEditorID_char(const char* editorID);

inline float RoundToNearest(float value)
{
    int whole = static_cast<int>(value);
    return static_cast<float>(whole + (value - static_cast<float>(whole) >= real_3f000000));
}

struct ActiveEffectReplaceTagsFunc
{
    BSString      text;
    ActiveEffect* activeEffect;
    const char*   prefix;
    const char*   suffix;

    const char* ActiveEffectReplaceTagsFunc_operator_call(const char* tag, const char* unused, const char* label);
};

const char* ActiveEffectReplaceTagsFunc::ActiveEffectReplaceTagsFunc_operator_call(const char* apTag, const char* unused, const char* apLabel)
{
    text.Set(str_empty, 0);
    if (activeEffect)
    {
        if (!_stricmp(apTag, str_MAG))
        {
            if (!activeEffect->effect->setting->HidesMagnitude())
            {
                float magnitude = activeEffect->GetMagnitude();
                ActorValueInfo* actorValue = activeEffect->effect->setting->primaryActorValue;
                if (actorValue)
                {
                    if (activeEffect->effect->setting->ShouldNegateMagnitude(*actorValue))
                        magnitude = -magnitude;
                    if (actorValue->IsPercentage())
                        magnitude *= real_42c80000;
                }
                if (ActorValue::QInstance().health == actorValue && activeEffect->effect->IsHostile() &&
                    !activeEffect->effect->setting->IsDetrimental())
                    magnitude = pPlayer_2->DifficultyLevelAdjustHealthModifier(magnitude);
                FormatBSString(&text, "%s%u%s", prefix, static_cast<uint32_t>(magnitude), suffix);
            }
        }
        else if (!_stricmp(apTag, str_DUR))
        {
            if (!activeEffect->effect->setting->HidesDuration())
                FormatBSString(&text, "%s%u%s", prefix, static_cast<uint32_t>(RoundToNearest(activeEffect->duration)), suffix);
        }
        else if (!_stricmp(apTag, "AREA"))
        {
            if (!activeEffect->effect->setting->HidesArea())
                FormatBSString(&text, "%s%d%s", prefix, activeEffect->effect->GetArea(), suffix);
        }
        else if (!_stricmp(apTag, "GLOBAL"))
        {
            TESForm* form = TESForm_GetFormByEditorID_char(apLabel);
            if (form && form->formType == 0xb)
                FormatBSString(&text, "%s%u%s", prefix, static_cast<uint32_t>(static_cast<TESGlobal*>(form)->value), suffix);
        }
        else
        {
            FormatBSString(&text, "%s%s%s", prefix, apTag, suffix);
        }
    }
    return text.c_str();
}
}   // namespace ns_ActiveEffectReplaceTagsFunc_operator_call

// @f4 0x140c51ce0  game/magic/ActiveEffect.cpp:96
namespace ns_CollectUsedUniqueIDsFunctor_operator_call {
struct ScrapArray16 : BSScrapArrayAllocator {
    BSTArrayBase base;
};
struct Source {
    char pad[0x8c];
    uint16_t value;
};

int CollectUsedUniqueIDsFunctor_operator_call(ScrapArray16* array, Source** arspEffect) {
    Source* s = *arspEffect;
    if (s) {
        uint16_t value = s->value;
        if (value) {
            uint32_t capacity = array->capacity;
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
            uint32_t index = array->base.AddUninitialized(functor, capacity, 2);
            uint16_t* slot = (uint16_t*)array->data + index;
            if (slot)
                *slot = value;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CollectUsedUniqueIDsFunctor_operator_call

// @f4 0x140c51d70  game/magic/ActiveEffect.cpp:266
namespace ns_FindAppropriateDisplaceEffect_operator_call {
class Ref {
public:
    virtual ~Ref();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V028();
    virtual void V030();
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
    virtual void V190();
    virtual void V198();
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
    virtual void V270();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void V290();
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
    virtual void V2f0();
    virtual void V2f8();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual int GetType();
    unsigned char pad08[0x1a8];
    void* pOwner;
};

struct Effect {
    unsigned char pad00[0x48];
    Ref* pRef;
    unsigned char pad50[0x34];
    uint32_t uiFlags;
    bool IsActive() const { return (~(uiFlags >> 15) & 1) != 0; }
};

struct Matcher {
    Ref* pTarget;
    void* pOwner;
    bool bMatched;
};

// src: PC_PDB_2019 0x140c51d70
int FindAppropriateDisplaceEffect_operator_call(Matcher* apMatcher, Effect** arspEffect)
{
    Effect* pEffect = *arspEffect;
    apMatcher->bMatched = pEffect && pEffect->IsActive() &&
        (pEffect->pRef == apMatcher->pTarget ||
         (pEffect->pRef->GetType() == 7 && (*arspEffect)->pRef->pOwner == apMatcher->pOwner));
    return apMatcher->bMatched ? 0 : 1;
}
}   // namespace ns_FindAppropriateDisplaceEffect_operator_call

// @f4 0x140c51df0  game/magic/ActiveEffect.cpp:1022
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t StopHitEffectsVisitor_operator_call(void* arg0, char* arg1)
{
    *((arg1 + 0x40)) = 0x1;
    *reinterpret_cast<char**>((arg1 + 0x30)) = 0;
    return 1;
}

// @f4 0x140c51e10
namespace ns_ActiveEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ActiveEffect;

void ActiveEffect_dtor(ActiveEffect* object);  // ActiveEffect's destructor

// src: RTTI (slot 0 of ActiveEffect's vtable, .?AVActiveEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActiveEffect* object, unsigned int flags)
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
}   // namespace ns_ActiveEffect_scalar_deleting_dtor

// @f4 0x140c51e70
namespace ns_ActiveEffectReferenceEffectController_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ActiveEffectReferenceEffectController;

void ActiveEffectReferenceEffectController_dtor(ActiveEffectReferenceEffectController* object);  // ActiveEffectReferenceEffectController's destructor

// src: RTTI (slot 0 of ActiveEffectReferenceEffectController's vtable, .?AVActiveEffectReferenceEffectController@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActiveEffectReferenceEffectController* object, unsigned int flags)
{
    ActiveEffectReferenceEffectController_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ActiveEffectReferenceEffectController_scalar_deleting_dtor

// @f4 0x140c51ed0
namespace ns_ActiveEffect_ForEachHitEffectVisitor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVForEachHitEffectVisitor@ActiveEffect@@)
class ActiveEffect {
public:
    class ForEachHitEffectVisitor {
    public:
        virtual ~ForEachHitEffectVisitor() {}
    };
};

// src: RTTI (slot 0 of ActiveEffect::ForEachHitEffectVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActiveEffect::ForEachHitEffectVisitor* object, unsigned int flags)
{
    object->ActiveEffect::ForEachHitEffectVisitor::~ForEachHitEffectVisitor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ActiveEffect_ForEachHitEffectVisitor_scalar_deleting_dtor

// @f4 0x140c51f20
namespace ns_StopHitEffectsVisitor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVForEachHitEffectVisitor@ActiveEffect@@)
class ActiveEffect {
public:
    class ForEachHitEffectVisitor {
    public:
        virtual ~ForEachHitEffectVisitor() {}
    };
};

// src: RTTI (.?AVStopHitEffectsVisitor@?A0xfc20e86a@@; in an anonymous namespace in the original)
class StopHitEffectsVisitor : public ActiveEffect::ForEachHitEffectVisitor {
public:
    virtual ~StopHitEffectsVisitor() {}
};

// src: RTTI (slot 0 of StopHitEffectsVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(StopHitEffectsVisitor* object, unsigned int flags)
{
    object->StopHitEffectsVisitor::~StopHitEffectsVisitor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_StopHitEffectsVisitor_scalar_deleting_dtor

// @f4 0x140c51f70  bscore/BSTArray.inl:602
namespace ns_BSTArray_unsigned_short_BSScrapArrayAllocator_Add_ActiveEffect {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned short u0;
};

struct Elem2_8
{
	unsigned short u0;
};

unsigned int BSTArray_unsigned_short_BSScrapArrayAllocator_Add_ActiveEffect(Object* apThis, Arg1* amValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, capacity2, 2);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned short)amValue->u0;
	}
	return r0;
}
}   // namespace ns_BSTArray_unsigned_short_BSScrapArrayAllocator_Add_ActiveEffect

// @f4 0x140c51fd0  bscore/BSSimpleList.inl:93
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_ReferenceEffect_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}

// @f4 0x140c52070  game/magic/ActiveEffect.h:334


// src: RTTI (slot 23 of ActiveEffect's vtable, shared with 9 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ActiveEffect::Finish()
{
}


// @f4 0x140c52080  game/magic/ActiveEffect.h:242
namespace ns_ActiveEffect_FromWornEnchantment {
struct ActiveEffect {
    char m_pad_0x0[0x84];
    unsigned uiFlags;
    unsigned FromWornEnchantment();
};

unsigned ActiveEffect::FromWornEnchantment() { return (uiFlags >> 8) & 1; }
}   // namespace ns_ActiveEffect_FromWornEnchantment

// @f4 0x140c52090  shared/magic/MagicItem.h:370
namespace ns_MagicItem_GetEffect_int {
class EffectItem;
// MagicItem_GetEffect_int: entry a_index of the pointer array at +0x98, or null when a_index is not below the count at +0xA8.
// src: reasoned (name unknown)
struct MagicItem {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t ObjectTemplate_ItemA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t PreviewTransform_pTransform;  // 58
    uint64_t SoundTagComponent;  // 60
    uint64_t unk68;  // 68
    uint64_t strFullName;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t pKeywordsA;  // 88
    uint64_t unk90;  // 90
    void**   listOfEffects_pBuffer;  // 98
    uint32_t listOfEffects_iAllocSize;  // A0
    uint32_t unkA4;  // A4
    uint32_t listOfEffects_iSize;  // A8

    void* MagicItem_GetEffect_int(uint32_t a_index);
};

void* MagicItem::MagicItem_GetEffect_int(uint32_t ai)
{
    return ai < listOfEffects_iSize ? listOfEffects_pBuffer[ai] : 0;
}
}   // namespace ns_MagicItem_GetEffect_int

// @f4 0x140c520b0  shared/magic/MagicItem.h:369
namespace ns_MagicItem_GetEffect_uint {
class EffectItem;
// MagicItem_GetEffect_uint: entry a_index of the pointer array at +0x98, or null when a_index is not below the count at +0xA8.
// src: reasoned (name unknown)
struct MagicItem {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t ObjectTemplate_ItemA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t PreviewTransform_pTransform;  // 58
    uint64_t SoundTagComponent;  // 60
    uint64_t unk68;  // 68
    uint64_t strFullName;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t pKeywordsA;  // 88
    uint64_t unk90;  // 90
    void**   listOfEffects_pBuffer;  // 98
    uint32_t listOfEffects_iAllocSize;  // A0
    uint32_t unkA4;  // A4
    uint32_t listOfEffects_iSize;  // A8

    void* MagicItem_GetEffect_uint(uint32_t a_index);
};

void* MagicItem::MagicItem_GetEffect_uint(uint32_t ai)
{
    return ai < listOfEffects_iSize ? listOfEffects_pBuffer[ai] : 0;
}
}   // namespace ns_MagicItem_GetEffect_uint

// @f4 0x140c520d0  bscore/BSSimpleList.inl:86
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_ReferenceEffect_GetNext(UnkObject* self) {
    return self->unk08;
}

// @f4 0x140c520e0  game/magic/ActiveEffect.cpp:67
namespace ns_CollectUsedUniqueIDsFunctor_GetUnusedID {
extern "C" void QuickSort_unsigned_short_BSScrapArrayAllocator(void* object);

// A sorted table of 16-bit ids with one spare slot.  src: reasoned name
struct CollectUsedUniqueIDsFunctor
{
    uint8_t m_auGap00[8];
    uint16_t* kUsedIDs_pBuffer;       // 0x08
    uint8_t m_auGap10[8];
    uint32_t kUsedIDs_iSize;     // 0x18
    uint16_t GetUnusedID();
};

// src: reasoned name — returns the first id that the table does not contain.
uint16_t CollectUsedUniqueIDsFunctor::GetUnusedID()
{
    QuickSort_unsigned_short_BSScrapArrayAllocator(this);

    uint16_t result = 0;
    uint16_t highest = 0;

    for (uint32_t i = 0; i < kUsedIDs_iSize; ++i)
    {
        if (result != 0)
            break;

        if (kUsedIDs_pBuffer[i] > highest + 1)
            result = highest + 1;
        else
            highest = kUsedIDs_pBuffer[i];
    }

    if (result == 0 && highest < 0xffff)
        result = highest + 1;

    return result;
}
}   // namespace ns_CollectUsedUniqueIDsFunctor_GetUnusedID

// @f4 0x140c52170  bscore/BSTArray.inl:1486
namespace ns_BSTArray_unsigned_short_BSScrapArrayAllocator_InitialReserve {
// BSTArray_unsigned_short_BSScrapArrayAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 2-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_unsigned_short_BSScrapArrayAllocator_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_unsigned_short_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 2);
}
}   // namespace ns_BSTArray_unsigned_short_BSScrapArrayAllocator_InitialReserve

// @f4 0x140c522f0  game/magic/ActiveEffect.h:329


// src: RTTI (slot 22 of ActiveEffect's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ActiveEffect::Start()
{
}


// @f4 0x140c52300  game/magic/ActiveEffect.h:193
namespace ns_ActiveEffect_Update {
class ActiveEffect;

// src: RTTI (slot 5 of ActiveEffect's vtable, shared with 8 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ActiveEffect_Update(ActiveEffect* object)
{
}
}   // namespace ns_ActiveEffect_Update

// @f4 0x142a942b0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActiveEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActiveEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActiveEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActiveEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActiveEffect

// @f4 0x142a942e0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActiveEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a942f0  bsresource/BSResourceEntryDB.h:534
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_ActiveEffect {
// A 3x3 rotation stored as three padded rows.
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the static matrix to the identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_ActiveEffect()
{
    for (int row = 0; row < 3; ++row)
        for (int column = 0; column < 4; ++column)
            Scaleform_Render_Matrix3x4_float_Identity.entry[row][column] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_ActiveEffect

// @f4 0x142a94340  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActiveEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActiveEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActiveEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActiveEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActiveEffect

// @f4 0x142a94350  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActiveEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActiveEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActiveEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActiveEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActiveEffect

// @f4 0x142a94360  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActiveEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActiveEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActiveEffect);
}

// @f4 0x142a94370  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActiveEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActiveEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActiveEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActiveEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActiveEffect

// @f4 0x142a94380  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM_ActiveEffect {
void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_ActiveEffect();

void init_BSAttachTechniques_AttachTechniqueM_ActiveEffect()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_ActiveEffect);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_ActiveEffect

// @f4 0x142a94390  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ActiveEffect {
extern float DEG_1_ActiveEffect;
extern float real_41700000;
extern float DEG_15_ActiveEffect;

void init_DEG_15_ActiveEffect()
{
	DEG_15_ActiveEffect = real_41700000 * DEG_1_ActiveEffect;
}
}   // namespace ns_init_DEG_15_ActiveEffect

// @f4 0x142a943b0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ActiveEffect {
extern float DEG_TO_RAD_ActiveEffect;
extern float DEG_1_ActiveEffect;

void init_DEG_1_ActiveEffect()
{
    DEG_1_ActiveEffect = DEG_TO_RAD_ActiveEffect;
}
}   // namespace ns_init_DEG_1_ActiveEffect

// @f4 0x142a943d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ActiveEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ActiveEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ActiveEffect, 0);
}

// @f4 0x142a943e0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ActiveEffect {
extern float fHk2BSScaleSC_ActiveEffect;
extern float fBS2HkScaleSC_ActiveEffect;

float init_bhkConvert_fBS2HkScaleSC_ActiveEffect()
{
    fBS2HkScaleSC_ActiveEffect = 1.0f / fHk2BSScaleSC_ActiveEffect;
    return 1.0f / fHk2BSScaleSC_ActiveEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ActiveEffect

// @f4 0x142a94400  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActiveEffect {
extern float DEG_15_ActiveEffect;
extern float fMaxAngleToConsiderForwardC_ActiveEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ActiveEffect()
{
    fMaxAngleToConsiderForwardC_ActiveEffect = DEG_15_ActiveEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActiveEffect

// @f4 0x142a94420  bspathfinding/MovementDefines.h:205
extern float DEG_1_ActiveEffect;
extern float fSmallAngleS_ActiveEffect;

void init_Movement_Constants_fSmallAngleS_ActiveEffect()
{
    fSmallAngleS_ActiveEffect = DEG_1_ActiveEffect;
}

// @f4 0x142a94440  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActiveEffect {
extern float DEG_1_ActiveEffect;
extern float fSmallAngleSpeedS_ActiveEffect;

void init_Movement_Constants_fSmallAngleSpeedS_ActiveEffect()
{
    fSmallAngleSpeedS_ActiveEffect = DEG_1_ActiveEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActiveEffect

// @f4 0x142a94460  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ActiveEffect {
extern float fBS2HkScaleSC_ActiveEffect;
extern float vBS2HkScaleSC_ActiveEffect;
extern float vBS2HkScaleSC_m128_f32_1_ActiveEffect;
extern float vBS2HkScaleSC_m128_f32_2_ActiveEffect;

void init_bhkConvert_vBS2HkScaleSC_ActiveEffect()
{
	vBS2HkScaleSC_ActiveEffect = fBS2HkScaleSC_ActiveEffect;
	vBS2HkScaleSC_m128_f32_1_ActiveEffect = fBS2HkScaleSC_ActiveEffect;
	vBS2HkScaleSC_m128_f32_2_ActiveEffect = fBS2HkScaleSC_ActiveEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ActiveEffect

// @f4 0x142a94490  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ActiveEffect {
extern float fHk2BSScaleSC_ActiveEffect;
extern float vHk2BSScaleSC_ActiveEffect;
extern float vHk2BSScaleSC_m128_f32_1_ActiveEffect;
extern float vHk2BSScaleSC_m128_f32_2_ActiveEffect;

void init_bhkConvert_vHk2BSScaleSC_ActiveEffect()
{
	vHk2BSScaleSC_ActiveEffect = fHk2BSScaleSC_ActiveEffect;
	vHk2BSScaleSC_m128_f32_1_ActiveEffect = fHk2BSScaleSC_ActiveEffect;
	vHk2BSScaleSC_m128_f32_2_ActiveEffect = fHk2BSScaleSC_ActiveEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ActiveEffect

// @f4 0x142bd47a0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActiveEffect {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActiveEffect

// @f4 0x142bd4800
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActiveEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActiveEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActiveEffect

// @f4 0x142bd4810
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActiveEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActiveEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActiveEffect

// @f4 0x142bd4820
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActiveEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActiveEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActiveEffect

// @f4 0x142bd4830
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActiveEffect()
{
}

// @f4 0x142bd4840
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_ActiveEffect {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_ActiveEffect;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_ActiveEffect() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_ActiveEffect); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_ActiveEffect
