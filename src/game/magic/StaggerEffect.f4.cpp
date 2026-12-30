// Functions of game/magic/StaggerEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "TESForm.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "ActorValueOwner.h"
#include "TESObjectREFR.h"
#include "BSTSingletonImplicit.h"

// @f4 0x140c842d0  game/magic/StaggerEffect.cpp:58
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};








class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }

class BGSAction : public TESForm {};
class HitData;
enum STAGGER_MAGNITUDE : int;

class Actor : public TESObjectREFR
{
public:
    void Stagger(STAGGER_MAGNITUDE, BGSAction*, const HitData*);
};

struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager (layout as read by GetSmartPointer 0x140023870)

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class MagicTarget
{
public:
    Actor* GetTargetAsActor();
};

class CombatFormulas
{
public:
    static STAGGER_MAGNITUDE CalcStagger(ActorValueOwner*, ActorValueOwner*, int);
};


class BGSDefaultObjectManager : public TESForm
{
public:
    // ClearAllData clears the 394 default form pointers as one array.
    TESForm* objects[394];

    enum { kActionStaggerStart = 63 }; // Default object AAS1, "Action Stagger Start".

    // Accessor name inferred.
    template <class T>
    T* GetObject(unsigned int index) const
    {
        return static_cast<T*>(objects[index]);
    }
};

class ActiveEffect;
class MagicItem;
class EffectItem;
class ActiveEffectReferenceEffectController {
public:
    virtual ~ActiveEffectReferenceEffectController();
    ActiveEffect* effect;
    float fUnknown10; // meaning unknown
    float fUnknown14; // meaning unknown
    float fUnknown18; // meaning unknown
    BSPointerHandle<TESObjectREFR> targetHandle; // Name inferred from SaveGame.
    uint32_t uiUnknown20; // meaning unknown
    uint16_t uiUnknown24; // meaning unknown
};

// Field names besides casterHandle and target follow the Skyrim ActiveEffect layout: guesses.
class NiNode;
class ActiveEffect {
public:
    virtual ~ActiveEffect();
    uint32_t refCount;
    ActiveEffectReferenceEffectController controller;
    BSPointerHandle<Actor> casterHandle;
    NiNode* uiUnknown40; // meaning unknown
    MagicItem* spell;
    EffectItem* effect;
    MagicTarget* target;
    float GetMagnitude() const;
};

class StaggerEffect : public ActiveEffect
{
protected:
    virtual void Start();
};

// src: PC_PDB_2019 0x140c842d0
void StaggerEffect::Start()
{
    Actor* targetActor = target->GetTargetAsActor();
    if (targetActor)
    {
        BSPointerHandle<Actor> handle = casterHandle;
        NiPointer<Actor> spcaster;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spcaster);
        targetActor->Stagger(
            CombatFormulas::CalcStagger(spcaster, targetActor, static_cast<int>(GetMagnitude())),
            BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().GetObject<BGSAction>(
                BGSDefaultObjectManager::kActionStaggerStart),
            0);
    }
}
