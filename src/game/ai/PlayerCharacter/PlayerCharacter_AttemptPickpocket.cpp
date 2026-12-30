#include "f4_common.h"
#include "Actor.h"
#include "ActorValue.h"
#include "Setting.h"
#include "NiPointer.h"

class TBO_InstanceData;
class BGSObjectInstance;
class ActorValueInfo;

// src: PC_PDB_2019 TESBoundObject (a TESForm; only the type is needed here)
class TESBoundObject : public TESForm {
};

// Actor::IsKnockedOut and Actor::PickpocketAlarm are absent from the shared declaration.
bool Actor_IsKnockedOut(const Actor*);  // Actor::IsKnockedOut
void Actor_PickpocketAlarm(Actor*, TESObjectREFR*, BGSObjectInstance*, int);  // Actor::PickpocketAlarm

class InventoryUserUIInterfaceEntry;
class BGSInventoryItem;

class PlayerCharacter : public Actor {
public:
    bool AttemptPickpocket(TESObjectREFR* apContainerRef, const InventoryUserUIInterfaceEntry& arEntry,
                           const BGSInventoryItem& arItem, int aiNumber, bool abFromContainer);

private:
    // src: PC_PDB_2019 PlayerCharacter::uiValueStolen, not yet in the shared headers.
    unsigned int& StolenValue()
    {
        return *reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(this) + 0xBB0);
    }
};

namespace InventoryInterface {
    struct Handle { unsigned int id; };
}

// src: PC_PDB_2019 BSTSmallArray<unsigned short,4>
class BSTSmallArray_ushort4 {
public:
    const unsigned short& operator[](unsigned int i) const
    {
        return ((uiCapacity & 0x80000000) ? kLocal : pHeap)[i];
    }
    unsigned int uiCapacity;   // 0x0 (top bit: local storage)
    union {
        unsigned short* pHeap;
        unsigned short kLocal[4];
    };                         // 0x8
    unsigned int uiSize;       // 0x10
};

class InventoryUserUIInterfaceEntry {
public:
    InventoryInterface::Handle hInvHandle;   // 0x0
    BSTSmallArray_ushort4 usStackIndexA;     // 0x8
};

class BGSInventoryItem {
public:
    TESBoundObject* GetObject() const { return pObject; }
    TESBoundObject* pObject;   // 0x0
};

static_assert(sizeof(InventoryUserUIInterfaceEntry) == 0x20, "Inventory entry layout");

class BGSInventoryInterface {
public:
    unsigned int GetStealValue(const unsigned int& arHandle, unsigned int auiStack, TESObjectREFR* apContainer,
                               int aiNumber, bool abFromContainer) const;
};

class TESWeightForm {
public:
    static float GetFormWeight(const TESForm* apForm, const TBO_InstanceData* apInstance);
};

class AiFormulas {
public:
    static int ComputePickpocketSuccess(float afPlayerSkill, float afTargetSkill, unsigned int auiValue,
                                        float afWeight, Actor* apPlayer, Actor* apTarget, TESForm* apItem,
                                        bool abPlacingItem);
};

namespace BSRandom {
    int Int(int aiMin, int aiMax);
}
namespace SendHUDMessage {
    void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}
namespace TESObjectREFR_Events {
    void SendPickpocketFailed(const NiPointer<TESObjectREFR>& arspRef);
}

class BGSPickPocket {
public:
    BGSPickPocket(TESObjectREFR* apActor, unsigned int auiSuccess);
    unsigned int uiHandleID;   // 0x0
    unsigned int uiSuccess;    // 0x4
};

// src: reasoned: the typed AddEvent forwards to the protected untyped one with the event's type id
class BGSStoryEventManager {
public:
    unsigned int AddEvent(const BGSPickPocket& arEvent);
protected:
    unsigned int AddEvent(unsigned int auiType, const void* apEvent);
};

extern unsigned int BGSPickPocket_uiIndex;   // the pickpocket story event type
inline unsigned int BGSStoryEventManager::AddEvent(const BGSPickPocket& arEvent)
{
    return AddEvent(BGSPickPocket_uiIndex, &arEvent);
}

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern NiPointer<PlayerCharacter> pPlayer;
extern SettingT<GameSettingCollection> sPickpocketFail;

static inline const ActorValueInfo& PickpocketPerception() { return *ActorValue::QInstance().pPERCEPTION; }
static inline const ActorValueInfo& PickpocketAgility() { return *ActorValue::QInstance().pAGILITY; }

// src: PC_PDB_2019 0x140eb4d40
bool PlayerCharacter::AttemptPickpocket(TESObjectREFR* apContainerRef, const InventoryUserUIInterfaceEntry& arEntry,
                                        const BGSInventoryItem& arItem, int aiNumber, bool abFromContainer)
{
    const unsigned char actorFormType = 0x41;
    bool bSuccess = true;

    // Q14: Check for a non-null actor reference before downcasting.
    Actor* pTarget = (apContainerRef && (apContainerRef->cFormType == actorFormType ? apContainerRef : 0))
        ? static_cast<Actor*>(apContainerRef) : 0;

    const unsigned int uiSteal = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->GetStealValue(
        arEntry.hInvHandle.id, arEntry.usStackIndexA[0], apContainerRef, aiNumber, abFromContainer);
    const unsigned int uiValue = uiSteal > 1 ? uiSteal : 1;

    // Unconscious targets do not detect either taking or placing an item.
    if (pTarget && !Actor_IsKnockedOut(pTarget) && uiValue) {
        const float fWeight = TESWeightForm::GetFormWeight(arItem.GetObject(), 0) * aiNumber;
        const int iChance = AiFormulas::ComputePickpocketSuccess(
            pPlayer->GetActorValue(PickpocketAgility()), pTarget->GetActorValue(PickpocketPerception()),
            uiValue, fWeight, pPlayer, pTarget, arItem.GetObject(), !abFromContainer);
        if (BSRandom::Int(0, 100) < iChance) {
            StolenValue() += uiValue;
        } else {
            Actor_PickpocketAlarm(this, pTarget, 0, 0);
            SendHUDMessage::ShowHUDMessage(sPickpocketFail.uValue.str, 0, true, true);
            TESObjectREFR_Events::SendPickpocketFailed(NiPointer<TESObjectREFR>(pTarget));
            bSuccess = false;
        }
    }

    // The story system receives the outcome even when the roll was skipped.
    BGSPickPocket pickEvent(apContainerRef, bSuccess);
    BSTSingletonImplicit<BGSStoryEventManager>::QInstance().AddEvent(pickEvent);
    return bSuccess;
}
