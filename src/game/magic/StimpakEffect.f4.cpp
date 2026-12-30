// Functions of game/magic/StimpakEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "BSTSingletonImplicit.h"
#include "ActorValueOwner.h"

// @f4 0x140c84f70  game/magic/StimpakEffect.cpp:88
class Actor;
class ActorValueInfo;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCountAndHandle) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};



struct ReferenceInterfaces {
    virtual ~ReferenceInterfaces();
    uint8_t entries[0x20];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject,
                      public ReferenceInterfaces, public ActorValueOwner {};

class Actor : public TESObjectREFR {
public:
    void RestoreFullHealthAndConditions();
    void SetEssentialDown(bool down);

    bool IsPlayerTeammate() const { return playerTeammate; }
    bool IsEssential() const { return essential; }

    bool BlocksEssentialRecovery()
    {
        typedef bool (*RecoveryPredicate)(Actor*);
        struct ActorVirtuals {
            void* precedingSlots[0x7f0 / sizeof(void*)];
            RecoveryPredicate blocksEssentialRecovery;
        };
        const ActorVirtuals* virtuals = *reinterpret_cast<const ActorVirtuals* const*>(this);
        return virtuals->blocksEssentialRecovery(this);
    }

    uint8_t referenceData[0xd0];
    uint32_t lifeStateFlags;
    uint8_t actorData[0x19c];
    unsigned int precedingTeammateFlags : 26;
    unsigned int playerTeammate : 1;
    unsigned int followingTeammateFlags : 5;
    uint8_t essentialStateData[0x168];
    unsigned int precedingEssentialFlags : 5;
    unsigned int essential : 1;
    unsigned int followingEssentialFlags : 26;
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefHandle();
    }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};


class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    uint8_t precedingValues[0xd8];
    ActorValueInfo* health;
};

class ActiveEffect {
public:
    void Dispel(bool force);

protected:
    virtual void Start();

    uint8_t precedingCaster[0x30];
    BSPointerHandle<Actor> caster;
    uint8_t precedingMagnitude[0x44];
    float magnitude;
    uint8_t effectData[0x14];
};

class ValueModifierEffect : public ActiveEffect {
protected:
    Actor* GetTarget();
    virtual void Start();

    ActorValueInfo* actorValue;
    uint8_t modifierData[0x10];
};

class DualValueModifierEffect : public ValueModifierEffect {
protected:
    float secondaryWeight;
};

class StimpakEffect : public DualValueModifierEffect {
protected:
    virtual void Start();

    bool EssentialTeammate;
};

extern "C" const float fMagicVACNoPartTargetedMult_uValue_str;

// src: PC_PDB_2019 0x140c84f70
void StimpakEffect::Start()
{
    const BSPointerHandle<Actor> casterHandle = caster;
    NiPointer<Actor> spcaster;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(casterHandle, spcaster);

    Actor* target = GetTarget();
    if (target && target->IsPlayerTeammate() && (target->lifeStateFlags & 0x1e0000) == 0xe0000 &&
        target->IsEssential() && !target->BlocksEssentialRecovery()) {
        EssentialTeammate = true;
        target->RestoreFullHealthAndConditions();
        target->SetEssentialDown(false);
        Dispel(false);
    } else {
        ActorValue& values = ActorValue::QInstance();
        const float weight = fMagicVACNoPartTargetedMult_uValue_str;
        const float oldMagnitude = magnitude;
        ActorValueInfo* health = values.health;
        actorValue = health;
        secondaryWeight = weight;
        magnitude = target->GetPermanentActorValue(*health) * oldMagnitude * 0.01f;
        ValueModifierEffect::Start();
    }
}
