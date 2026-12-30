// src/f4staging/f4blk_140db0000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiAVObject.h"

// @f4 0x140db49c0
namespace f4m_140db49c0 {
class Actor;
class ActorValueInfo;
class BSExtraData;
class BSFaceGenNiNode;
class ExtraDataList;
class NiNode;
class TaskQueueInterface;
class TESObjectCELL;
class bhkWorld;
class hknpBSWorld;

class NiNode : public NiAVObject {};

// Actor values are kept in a singleton table of ActorValueInfo pointers.
class ActorValue {
public:
    char pad000[0x320];
    ActorValueInfo* Paralysis;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSBodyPartDefs {
public:
    enum LIMB_ENUM : int { kLimbNone = 0 };
};

namespace bhkUtilFunctions {
struct DetachCollisionObjectsMassMode {
    enum Enum { kKeepMass = 0, kMassFromRoot = 1 };
};
void DetachCollisionObjects(NiAVObject* root, DetachCollisionObjectsMassMode::Enum mode);
}

// One dismembered limb of an actor.
struct DismemberedLimbData {
    char pad00[0x24];
    uint8_t limb;
    bool bDamaged;
    char pad26[2];
    bool bDismembered;
};

// The extra data that lists an actor's dismembered limbs.
class ExtraDismemberedLimbs {
public:
    char pad00[0x20];
    BSTArrayHeapAllocator limbStorage;
    BSTArrayBase limbs;
};

BSExtraData* GetDismemberedLimbsExtraData(const ExtraDataList* extraList);

class AIProcess {
public:
    void SetFaceSkinnedNode(BSFaceGenNiNode* node);
    void ClearNodes();
    void ClearFaceAnimationData();
    NiNode* GetDamageNode(BGSBodyPartDefs::LIMB_ENUM limb) const;
    void FinishDying(Actor* actor);
};

class TaskQueueInterface {
public:
    void QueueActorKnockParalyze(Actor* __restrict actor, bool paralyze);
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class bhkWorld {
public:
    char pad00[0x60];
    hknpBSWorld* pWorld;
};

extern "C" void FUN_141d6d890(hknpBSWorld* world);
extern "C" void FUN_141d6d8b0(hknpBSWorld* world);
extern "C" void FUN_141d6d8f0(hknpBSWorld* world);
extern "C" void FUN_141d6d8d0(hknpBSWorld* world);

extern __declspec(thread) bool DAT_146a8d539;

// Holds a Havok world's read or write lock for the lifetime of the object (kNone while locking is disabled).
class bhkWorldLock {
public:
    enum Mode { kRead = 0, kWrite = 1, kNone = 2 };

    bhkWorldLock(bhkWorld* world, Mode mode) : eMode(mode) {
        if (!DAT_146a8d539) {
            if (world) {
                pWorld = world->pWorld;
                if (pWorld) {
                    if (eMode == kRead) {
                        FUN_141d6d8d0(pWorld);
                    } else {
                        FUN_141d6d890(pWorld);
                    }
                }
            } else {
                pWorld = nullptr;
            }
        } else {
            eMode = kNone;
            pWorld = nullptr;
        }
    }
    ~bhkWorldLock() {
        if (pWorld) {
            if (eMode == kRead) {
                FUN_141d6d8f0(pWorld);
            } else {
                FUN_141d6d8b0(pWorld);
            }
        }
    }

    hknpBSWorld* pWorld;
    Mode eMode;
};

// The actor-value interface of a reference.
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo* info);
    virtual float GetPermanentActorValue(const ActorValueInfo* info);
    virtual float GetBaseActorValue(const ActorValueInfo* info);
    virtual void SetBaseActorValue(const ActorValueInfo* info, float value);
    virtual void ModBaseActorValue(const ActorValueInfo* info, float delta);
    virtual void ModActorValue(int modifier, const ActorValueInfo* info, float delta);
};

enum ACTOR_CRITICAL_STAGE {
    CRITICAL_STAGE_NONE = 0,
    CRITICAL_STAGE_GOO_START = 1,
    CRITICAL_STAGE_GOO_END = 2,
    CRITICAL_STAGE_DISINTEGRATE_START = 3,
    CRITICAL_STAGE_DISINTEGRATE_END = 4,
    CRITICAL_STAGE_FREEZE_START = 5,
    CRITICAL_STAGE_FREEZE_END = 6
};

// The part of a reference that precedes its actor-value interface.
class TESObjectREFRBase {
public:
    virtual ~TESObjectREFRBase();
    char pad008[0x58 - 0x08];
};

class Actor : public TESObjectREFRBase, public ActorValueOwner {
public:
    void DoDeathStuff();
    NiAVObject* GetRoot3D() const;

    // Virtual functions of the reference, called through their vtable slots; the names are reasoned from use.

    void* GetCurrent3D() {
        typedef void* (*Fn)(Actor*);
        return reinterpret_cast<Fn*>(*reinterpret_cast<void***>(this))[0x460 / 8](this);
    }
    void UpdateCritical(int flags) {
        typedef void (*Fn)(Actor*, int);
        reinterpret_cast<Fn*>(*reinterpret_cast<void***>(this))[0x600 / 8](this, flags);
    }
    void Set3DCulled(int flags, bool culled) {
        typedef void (*Fn)(Actor*, int, bool);
        reinterpret_cast<Fn*>(*reinterpret_cast<void***>(this))[0x440 / 8](this, flags, culled);
    }
    void Update3D(int flags) {
        typedef void (*Fn)(Actor*, int);
        reinterpret_cast<Fn*>(*reinterpret_cast<void***>(this))[0x420 / 8](this, flags);
    }
    NiAVObject* Get3D(bool firstPerson) {
        typedef NiAVObject* (*Fn)(Actor*, bool);
        return reinterpret_cast<Fn*>(*reinterpret_cast<void***>(this))[0x458 / 8](this, firstPerson);
    }

    char pad060[0xb8 - 0x60];
    TESObjectCELL* parentCell;
    char pad0c0[0x100 - 0xc0];
    ExtraDataList* extraList;
    char pad108[0x130 - 0x108];
    uint32_t uiStateFlags;
    char pad134[0x300 - 0x134];
    AIProcess* pCurrentProcess;
    char pad308[0x378 - 0x308];
    ACTOR_CRITICAL_STAGE eCriticalStage;

protected:
    void DoApplyCriticalStage();
};

extern "C" Actor* DAT_1459d6fd0;
extern "C" Actor* DAT_145aa4388;
extern "C" TaskQueueInterface* DAT_145ac64f0;

// src: PC_PDB_2019 0x140db49c0
void Actor::DoApplyCriticalStage() {
    if (!GetCurrent3D()) {
        return;
    }
    UpdateCritical(0);

    switch (eCriticalStage) {
    case CRITICAL_STAGE_GOO_END:
    case CRITICAL_STAGE_DISINTEGRATE_END: {
        NiNode* damageNode = nullptr;
        ExtraDismemberedLimbs* dismembered =
            reinterpret_cast<ExtraDismemberedLimbs*>(GetDismemberedLimbsExtraData(extraList));
        if (dismembered && pCurrentProcess) {
            uint32_t count = dismembered->limbs.size;
            for (uint32_t i = 0; i < count; ++i) {
                if (damageNode) {
                    break;
                }
                DismemberedLimbData* limb = static_cast<DismemberedLimbData**>(dismembered->limbStorage.data)[i];
                if (limb->bDismembered) {
                    limb->bDamaged = true;
                    damageNode = pCurrentProcess->GetDamageNode(static_cast<BGSBodyPartDefs::LIMB_ENUM>(limb->limb));
                }
            }
        }
        if (damageNode) {
            damageNode->SetAppCulled(true);
            eCriticalStage = CRITICAL_STAGE_NONE;
            return;
        }
        if (pCurrentProcess) {
            pCurrentProcess->SetFaceSkinnedNode(nullptr);
            pCurrentProcess->ClearNodes();
            pCurrentProcess->ClearFaceAnimationData();
        }
        if (this == DAT_1459d6fd0) {
            DAT_145aa4388->Get3D(true)->SetAppCulled(true);
            DAT_145aa4388->Get3D(false)->SetAppCulled(true);
        } else {
            Set3DCulled(0, true);
        }
        Update3D(0);
        if ((uiStateFlags & 0x1e0000) == 0x20000) {
            DoDeathStuff();
            if (pCurrentProcess) {
                pCurrentProcess->FinishDying(this);
            }
        }
        return;
    }
    case CRITICAL_STAGE_FREEZE_START:
    {
        ActorValue& actorValues = BSTSingletonImplicit<ActorValue>::QInstance();
        ModActorValue(1, actorValues.Paralysis, 1.0f);
        DAT_145ac64f0->QueueActorKnockParalyze(this, true);
        return;
    }
    case CRITICAL_STAGE_FREEZE_END: {
        ActorValue& actorValues = BSTSingletonImplicit<ActorValue>::QInstance();
        ModActorValue(1, actorValues.Paralysis, -1.0f);
        ActorValue& actorValuesAgain = BSTSingletonImplicit<ActorValue>::QInstance();
        if (GetActorValue(actorValuesAgain.Paralysis) == 0.0f) {
            bhkWorldLock lock(parentCell ? parentCell->GetHavokWorld() : nullptr, bhkWorldLock::kWrite);
            bhkUtilFunctions::DetachCollisionObjects(GetRoot3D(),
                                                     bhkUtilFunctions::DetachCollisionObjectsMassMode::kMassFromRoot);
        }
        eCriticalStage = CRITICAL_STAGE_NONE;
        return;
    }
    default:
        return;
    }
}
}   // namespace f4m_140db49c0
