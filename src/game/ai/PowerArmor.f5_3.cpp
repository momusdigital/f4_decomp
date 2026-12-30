// Functions of game/ai/PowerArmor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "types/TESObject.h"
#include "types/BGSKeyword.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/ExtraDataList.h"

// @f4 0x1409cfa50  game/ai/PowerArmor.cpp:3791
namespace ns_PowerArmor_BatteryModifiedCallback {
template <int A, int B> class BSUntypedPointerHandle {
  public:
    unsigned handle;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESBoundObject;
class PlayerCharacter;
class ActorValueInfo;

extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *self);
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> &arFunctor,
                          unsigned auiReserveSize, unsigned auiElemSize);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore *self);

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  public:
    BSScrapArray(unsigned reserve, unsigned elemSize) {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, reserve, elemSize);
    }
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};

class ActorValueOwner {
  public:
    virtual void v0();
    virtual void GetActorValue();
    virtual void GetPermanentActorValue();
    virtual float GetValue(const ActorValueInfo &arInfo);
    virtual void SetBaseActorValue();
    virtual void ModBaseActorValue();
    virtual void ModifyValue(int aeModifier, const ActorValueInfo &arInfo, float afDelta);
    virtual void GetModifier();
    virtual void RestoreActorValue();
    virtual void SetBaseValue(const ActorValueInfo &arInfo, float afValue);
};

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
  public:
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void *heap;
        char buffer[Bytes];
    };
    void Deallocate() { BSTSmallArrayHeapAllocatorCore_Deallocate(reinterpret_cast<BSTSmallArrayHeapAllocatorCore *>(this)); }
};
struct SmallArray {
    BSTSmallArrayHeapAllocator<16> alloc;
    BSTArrayBase base;
    SmallArray() {
        alloc.capacity = 0;
        alloc.local = 1;
        BSTArrayBase_ctor(&base);
    }
    ~SmallArray() {
        if (alloc.local || alloc.heap) {
            alloc.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
    void push(unsigned value) {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(&alloc);
        unsigned index = base.AddUninitialized(functor, alloc.capacity, 4);
        if (index != 0xFFFFFFFF) {
            unsigned *p = (alloc.local ? reinterpret_cast<unsigned *>(alloc.buffer) : static_cast<unsigned *>(alloc.heap)) + index;
            if (p)
                *p = value;
        }
    }
};
struct RemoveItemData {
    SmallArray stackData;
    TESBoundObject *object;
    int count;
    int reason;
    TESObjectREFR *otherContainer;
    void *dropLoc;
    void *rotate;
    RemoveItemData(TESBoundObject *apObject, int aiCount, int aeReason, TESObjectREFR *apOther)
        : object(apObject), count(aiCount), reason(aeReason), otherContainer(apOther), dropLoc(0), rotate(0) {}
};

class Actor {
  public:
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void a45();
    virtual void a46();
    virtual void a47();
    virtual void a48();
    virtual void a49();
    virtual void a50();
    virtual void a51();
    virtual void a52();
    virtual void a53();
    virtual void a54();
    virtual void a55();
    virtual void a56();
    virtual void a57();
    virtual void a58();
    virtual void a59();
    virtual void a60();
    virtual void a61();
    virtual void a62();
    virtual void a63();
    virtual void a64();
    virtual void a65();
    virtual void a66();
    virtual void a67();
    virtual void a68();
    virtual void a69();
    virtual void a70();
    virtual void a71();
    virtual void a72();
    virtual void a73();
    virtual void a74();
    virtual void a75();
    virtual void a76();
    virtual void a77();
    virtual void a78();
    virtual void a79();
    virtual void a80();
    virtual void a81();
    virtual void a82();
    virtual void a83();
    virtual void a84();
    virtual void a85();
    virtual void a86();
    virtual void a87();
    virtual void a88();
    virtual void a89();
    virtual void a90();
    virtual void a91();
    virtual void a92();
    virtual void a93();
    virtual void a94();
    virtual void a95();
    virtual void a96();
    virtual void a97();
    virtual void a98();
    virtual void a99();
    virtual void a100();
    virtual void a101();
    virtual void a102();
    virtual void a103();
    virtual void a104();
    virtual void a105();
    virtual void a106();
    virtual void a107();
    virtual void a108();
    virtual ObjectRefHandle RemoveItem(RemoveItemData &arData);
    char padData[0x58 - 8];
    ActorValueOwner avOwner;
};

class BGSInventoryItem {
  public:
    TESBoundObject *object;
};
class ActorValue {
  public:
    char pad[0x190];
    ActorValueInfo *pBatteryInfo;
};

extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
extern void FusionCoreConsumed_NotifyOfFusionCoreConsumed();
extern BGSSoundDescriptorForm *PowerArmor_GetBatteryDepletedSound();
extern void PowerArmor_PlaySoundAtPlayer(BGSSoundDescriptorForm &arSoundDescriptor);
extern BGSKeyword *PowerArmor_GetBatteryKeyword();
extern unsigned TESObjectREFR_GetKeywordItemCount(Actor *self, BGSKeyword const *apKeyword, int aeFilterType, bool abEquippedOnly,
                              BSScrapArray<TESForm *> *apOutObjects);
extern BGSInventoryItem const *TESObjectREFR_GetInventoryItem(Actor *self, TESBoundObject const *apObject);
extern ExtraDataList const *BGSInventoryItem_GetExtraDataAt(BGSInventoryItem const *self, unsigned auiIndex);
extern float ExtraDataList_GetHealthPerc(ExtraDataList const *self);
extern void Actor_DeleteModifiers(Actor *self, ActorValueInfo const &arInfo);
extern void PlayerCharacter_AddPlayerRemoveItemEvent(PlayerCharacter *self, TESObject *pObject, TESObjectREFR *apRef, TESObjectREFR *apOwner,
                          int aeType);
extern BGSSoundDescriptorForm *PowerArmor_GetBatteryAutoLoadSound();
extern BGSSoundDescriptorForm *PowerArmor_GetBatteryMaximumSound();
extern void PowerArmor_AddRemoveBatteryMod(Actor &arWearer, bool abAdd);
extern BGSSoundDescriptorForm *PowerArmor_GetBatteryCriticalSound();
extern void Actor_ForceUpdateCachedMovementType(Actor *self);
extern Actor *TESObjectREFR_pPlayerRefr;
extern PlayerCharacter *pPlayer_2;
extern float PowerArmor_fNewBatteryCapacity_uValue_str;
extern float fPowerArmorLowBatterySoundThreshold_uValue_str;

namespace PowerArmor {
// src: PC_PDB_2019 0x1409cfa50
void BatteryModifiedCallback(Actor *apActor, const ActorValueInfo &, float afOriginalValue, float afDelta,
                             const ActorValueInfo &) {
    if (!apActor)
        return;
    const ActorValueInfo &battery = *BSTSingletonImplicit_ActorValue_QInstance().pBatteryInfo;
    float current = apActor->avOwner.GetValue(battery);
    bool bUpdate = false;
    float afNewValue = afOriginalValue + afDelta;
    if (afOriginalValue >= 0.0f && afNewValue <= 0.01f && current > 0.0f) {
        FusionCoreConsumed_NotifyOfFusionCoreConsumed();
        if (apActor == TESObjectREFR_pPlayerRefr) {
            if (PowerArmor_GetBatteryDepletedSound())
                PowerArmor_PlaySoundAtPlayer(*PowerArmor_GetBatteryDepletedSound());
        }
        BSScrapArray<TESForm *> batteryList(1, 8);
        unsigned count = TESObjectREFR_GetKeywordItemCount(apActor, PowerArmor_GetBatteryKeyword(), NO_FORM, false, &batteryList);
        if (count) {
            const BGSInventoryItem *item = TESObjectREFR_GetInventoryItem(apActor, reinterpret_cast<TESBoundObject *>(batteryList[0]));
            if (item) {
                const ExtraDataList *extra = BGSInventoryItem_GetExtraDataAt(item, 0);
                float healthPerc = extra ? ExtraDataList_GetHealthPerc(extra) : -1.0f;
                Actor_DeleteModifiers(apActor, *BSTSingletonImplicit_ActorValue_QInstance().pBatteryInfo);
                float base = PowerArmor_fNewBatteryCapacity_uValue_str;
                const ActorValueInfo &setInfo = *BSTSingletonImplicit_ActorValue_QInstance().pBatteryInfo;
                apActor->avOwner.SetBaseValue(setInfo, base);
                if (healthPerc >= 0.0f) {
                    float full = PowerArmor_fNewBatteryCapacity_uValue_str;
                    const ActorValueInfo &modInfo = *BSTSingletonImplicit_ActorValue_QInstance().pBatteryInfo;
                    apActor->avOwner.ModifyValue(2, modInfo, full * healthPerc - full);
                }
                if (apActor == TESObjectREFR_pPlayerRefr) {
                    PlayerCharacter_AddPlayerRemoveItemEvent(pPlayer_2, reinterpret_cast<TESObject *>(item->object), 0, 0, 2);
                    if (PowerArmor_GetBatteryAutoLoadSound())
                        PowerArmor_PlaySoundAtPlayer(*PowerArmor_GetBatteryAutoLoadSound());
                    if (PowerArmor_GetBatteryMaximumSound())
                        PowerArmor_PlaySoundAtPlayer(*PowerArmor_GetBatteryMaximumSound());
                }
                RemoveItemData data(item->object, 1, 0, 0);
                data.stackData.push(0);
                apActor->RemoveItem(data);
            }
        } else {
            PowerArmor_AddRemoveBatteryMod(*apActor, false);
            bUpdate = true;
        }
    } else if (apActor == TESObjectREFR_pPlayerRefr && afDelta < 0.0f && afNewValue < fPowerArmorLowBatterySoundThreshold_uValue_str &&
               afOriginalValue > fPowerArmorLowBatterySoundThreshold_uValue_str) {
        if (PowerArmor_GetBatteryCriticalSound())
            PowerArmor_PlaySoundAtPlayer(*PowerArmor_GetBatteryCriticalSound());
    }
    if (bUpdate || (!(afOriginalValue > -1.0f) && afNewValue != -1.0f))
        Actor_ForceUpdateCachedMovementType(apActor);
    if (afNewValue < -1.0f)
        Actor_DeleteModifiers(apActor, *BSTSingletonImplicit_ActorValue_QInstance().pBatteryInfo);
}
} // namespace PowerArmor
}   // namespace ns_PowerArmor_BatteryModifiedCallback
