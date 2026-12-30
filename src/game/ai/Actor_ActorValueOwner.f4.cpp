// Functions of game/ai/Actor_ActorValueOwner in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <cstdint>
#include "shared/BGSEquipIndex.h"
#include "Modifiers.h"

// @f4 0x140df6c50  game/ai/Actor_ActorValueOwner.cpp:515
namespace ns_Actor_GetActorValue {
struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(etMemContextS) { etMemContextS = c; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};


class ActorValueInfo {
public:
    float ClampActorValue(float afValue) const;
    bool GetCached() const { return ((uFlags >> 4) & 1) != 0; }
    bool GetClamped() const { return ((uFlags >> 6) & 1) != 0; }
    char cPad[0x16c];
    unsigned int uFlags;
};

class CachedValues {
public:
    bool GetCachedActorValue(const ActorValueInfo& arInfo, float& arValue);
    void SetCachedActorValue(const ActorValueInfo& arInfo, float afValue);
};

class AIProcess {
public:
    char cPad[0x58];
    CachedValues* GetCachedValues() const { return pCachedValues; }
    CachedValues* pCachedValues;
};

class ActorValueStorage {
public:
    const Modifiers* GetModifiers(const ActorValueInfo& arInfo) const;
    char cPad[0x38];
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
};

class TESObjectREFRBase {
public:
    virtual ~TESObjectREFRBase();
    char cPad[0x50];
};

class Actor : public TESObjectREFRBase, public ActorValueOwner {
public:
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
protected:
    Modifiers* GetLocalModifiers(const ActorValueInfo& arInfo) const;
public:
    char cPad2[0x300 - 0x60];
    AIProcess* pCurrentProcess;
    char cPad3[0x338 - 0x308];
    ActorValueStorage AVStorage;
};

// src: PC_PDB_2019 0x140df6c50
float Actor::GetActorValue(const ActorValueInfo& arInfo) const
{
    bool bUseCache = arInfo.GetCached() && pCurrentProcess && pCurrentProcess->pCachedValues;
    float fcachedValue = 0.0f;
    float fValue = 0.0f;
    if (bUseCache && pCurrentProcess->GetCachedValues()->GetCachedActorValue(arInfo, fcachedValue)) {
        fValue = fcachedValue;
    } else {
        MemoryContextScope kScope(0x65);
        const Actor* pActor = this;
        float fBase = pActor->GetBaseActorValue(arInfo);
        const Modifiers* pModifiers = pActor->GetLocalModifiers(arInfo);
        if (!pModifiers)
            pModifiers = pActor->AVStorage.GetModifiers(arInfo);
        if (pModifiers)
            fValue = pModifiers->GetSum();
        fValue += fBase;
        if (bUseCache)
            pCurrentProcess->pCachedValues->SetCachedActorValue(arInfo, fValue);
    }
    if (arInfo.GetClamped())
        return arInfo.ClampActorValue(fValue);
    return fValue;
}
}   // namespace ns_Actor_GetActorValue

// @f4 0x140df79c0  game/ai/Actor_ActorValueOwner.cpp:789
namespace ns_Actor_WeapReloadSpeedModifiedCallback {
// src: PC_PDB_2019 0x140df79c0
// Actor::WeapReloadSpeedModifiedCallback (Game/AI/Actor_ActorValueOwner.cpp): when the reload-speed actor value
// changes, scales it by the current weapon's reload speed and hands it to every animation graph of the actor.

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>; the count is at +8)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (TBO_InstanceData : BSIntrusiveRefCounted)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (TESObjectWEAP, only the reload speed)
class TESObjectWEAP
{
public:
    // src: PC_PDB_2019 (TESObjectWEAP::InstanceData)
    class InstanceData : public TBO_InstanceData
    {
    public:
        char pad10[0xc4 - 0x10];
        float fReloadSpeed;   // c4
    };

    char pad00[0x198];
    InstanceData weaponData;   // 198
};

// src: PC_PDB_2019 (BGSObjectInstanceT<T>: a form and its instance data)
template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;                                       // 00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;   // 08
};

extern BGSEquipIndex BGSEquipIndex_DEFAULT;   // the default (right hand) equip index

class ActorValueInfo;

// The lambda the callback hands to every graph: it captures the new reload speed.
struct ReloadSpeedGraphFunctor
{
    float* pfReloadSpeed;
};

// src: PC_PDB_2019 (BSAnimationGraphManager, reduced)
class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    // ForEachAnimationGraph<lambda const>
    void ForEachAnimationGraph(const ReloadSpeedGraphFunctor& arFunctor);

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (IAnimationGraphManagerHolder; slot order from CommonLibF4)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;
};

// src: PC_PDB_2019 (TESForm .. the bases of TESObjectREFR before IAnimationGraphManagerHolder at +0x48)
class TESObjectREFRBases
{
public:
    virtual ~TESObjectREFRBases();

    char pad08[0x48 - 0x08];
};

// src: PC_PDB_2019 (Actor, reduced)
class Actor : public TESObjectREFRBases, public IAnimationGraphManagerHolder
{
public:
    static void WeapReloadSpeedModifiedCallback(Actor* apActor, const ActorValueInfo&, float afOriginalValue, float afDelta,
        Actor*);
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};

void Actor::WeapReloadSpeedModifiedCallback(Actor* apActor, const ActorValueInfo&, float afOriginalValue, float afDelta,
    Actor*)
{
    float freloadSpeed = afOriginalValue + 1.0f + afDelta;
    BGSObjectInstanceT<TESObjectWEAP> weapon = apActor->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
    if (weapon.pObject)
    {
        TESObjectWEAP::InstanceData* pData = static_cast<TESObjectWEAP::InstanceData*>(weapon.spInstanceData.get());
        float fWeaponSpeed = pData ? pData->fReloadSpeed : weapon.pObject->weaponData.fReloadSpeed;
        freloadSpeed *= fWeaponSpeed;
    }
    ReloadSpeedGraphFunctor functor = { &freloadSpeed };
    BSTSmartPointer<BSAnimationGraphManager> spManager;
    if (apActor->GetAnimationGraphManagerImpl(spManager))
        spManager->ForEachAnimationGraph(functor);
}
}   // namespace ns_Actor_WeapReloadSpeedModifiedCallback

// @f4 0x140dfb4f0  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2498440 {
extern __declspec(thread) uint32_t etMemContextS;

struct MemTagGuard {
    uint32_t oldTag;
    explicit MemTagGuard(uint32_t tag) : oldTag(etMemContextS) { etMemContextS = tag; }
    ~MemTagGuard() { etMemContextS = oldTag; }
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct SmallArr_dfb4f0 {
    uint32_t capacity;
    uint32_t unk04;
    union {
        void** ptr;
        void* inlineBuf[1];
    };
    uint32_t size;

    void** Data() { return (capacity & 0x80000000) ? inlineBuf : ptr; }
};

struct Obj {
    uint8_t unk00[0x40];
    SmallArr_dfb4f0 arr40;
    uint8_t unk54[0x70];
    BSSpinLock lock_c8;

    void TargetFunc(float** valPtr);
};

extern "C" void* FixedStrings_strReloadSpeedMult;

extern "C" bool BShkbAnimationGraph_SetVariableImpl_float(void* graph, void* name, float val);

void Obj::TargetFunc(float** arFunctor) {
    MemTagGuard tag(0x73);
    LockGuard guard(&lock_c8);
    for (uint32_t i = 0; i < arr40.size; ++i) {
        void* graph = arr40.Data()[i];
        if (graph) {
            BShkbAnimationGraph_SetVariableImpl_float(graph, &FixedStrings_strReloadSpeedMult, **arFunctor);
        }
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2498440

// @f4 0x142aa6b00  game/ai/Actor_ActorValueOwner.cpp:58
namespace ns_init_bPlayerUnequipAttackCondition {
// src: PC_PDB_2019 0x142aa6b00: bPlayerUnequipAttackCondition. One definition, two functions: its dynamic initializer 0x142aa6b00 and its atexit
// destructor 0x142bde870.
SettingT<INISettingCollection> bPlayerUnequipAttackCondition("bPlayerUnequipAttackCondition:Combat", true);
}   // namespace ns_init_bPlayerUnequipAttackCondition

// @f4 0x142bde870
// src: PC_PDB_2019 0x142aa6b00: bPlayerUnequipAttackCondition. One definition, two functions: its dynamic initializer 0x142aa6b00 and its atexit
// destructor 0x142bde870.
SettingT<INISettingCollection> bPlayerUnequipAttackCondition("bPlayerUnequipAttackCondition:Combat", true);
