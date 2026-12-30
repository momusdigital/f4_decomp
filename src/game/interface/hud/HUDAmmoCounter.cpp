// Functions of game/interface/hud/HUDAmmoCounter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <type_traits>
#include <atomic>
#include <stdarg.h>
#include <string.h>
#include <stdio.h>
#include "shared/BSTArrayIterator.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/BSTValueState.h"
#include "shared/EntryManager.h"
#include "shared/EventSourceSpinLock.h"
#include "shared/GlobalEventSourceHolder.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OptionalEventValue.h"
#include "shared/RegisteredObject.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/SinkFlag.h"
#include "shared/SinkLock.h"
#include "BSTEventSource.h"
#include "shared/BSTValueEvent.h"
#include "BSTEventSink.h"
#include "WEAPON_STATE.h"
#include "shared/BSTValueRequestEvent.h"
#include "shared/BSGFxDisplayObject.h"
#include "types/HUDComponentBase.h"
#include "types/PlayerAmmoCounts.h"
#include "types/PlayerSetWeaponStateEvent.h"
#include "types/PlayerAmmoCountEvent.h"
#include "types/HUDExplosiveAmmoCounterData.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140a0e4d0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* HUDAmmoCounter_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140a0e4f0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool HUDAmmoCounter_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::HUDAmmoCounter_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140a0e6a0  game/interface/hud/HUDAmmoCounter.cpp:60
namespace ns_HUDAmmoCounter_UpdateDisplayObject {
template <class T> struct BSTOptional {
  T value;
  bool engaged;
  BSTOptional() : engaged(false) {}
  void set(const T &v) {
    if (engaged)
      value = v;
    else {
      value = v;
      engaged = true;
    }
  }
};
template <class T, class Inputs> struct LazyValue {
  BSTOptional<T> cached;
  Inputs inputs;
  explicit LazyValue(const Inputs &dependencies) : inputs(dependencies) {}
};

struct AmmoCounts {
  unsigned clip, reserve;
};
template <class T> struct EventData {
  struct {
    T value;
    bool engaged;
  } current;
  bool received;
};
enum CrosshairMode : unsigned;
class HUDComponentBase {
public:
  virtual void UpdateDisplayObject();
  bool IsWidgetDisplayEnabled() const;
  void EnableWidgetDisplayMS(unsigned);
  char componentState[0xf0];
};
class HUDAmmoCounter : public HUDComponentBase {
protected:
  virtual void UpdateDisplayObject();
  BSGFxDisplayObject ClipCount_tf, ReserveCount_tf;
  BSTOptional<unsigned> CurrentClipCount, CurrentReserveCount;
  BSTOptional<CrosshairMode> CurrentCrosshairMode;
  BSTOptional<WEAPON_STATE> CurrentWeaponState;
};
extern void HUDComponentBase_DisableWidgetDisplay(HUDComponentBase *);
extern SettingT<INISettingCollection> uAmmoCounterFadeTimeMS;
extern const char str_empty[];

struct FixedText {
  char buffer[64];
  char *data;
  unsigned short length, capacity;
  FixedText() : data(0), length(0), capacity(0) {}
  const char *c_str() const { return data ? data : str_empty; }
};
extern int BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(FixedText *, const char *, ...);

struct AmmoEventInputs {
  HUDAmmoCounter *counter;
};
typedef LazyValue<EventData<AmmoCounts>, AmmoEventInputs> AmmoEvent;

struct AmmoEventReceivedInputs {
  AmmoEvent &ammoEvent;
};
typedef LazyValue<bool, AmmoEventReceivedInputs> AmmoEventReceived;

struct HasAmmoValueInputs {
  AmmoEvent &ammoEvent;
};
typedef LazyValue<bool, HasAmmoValueInputs> HasAmmoValue;

struct AmmoCountStructInputs {
  AmmoEvent &ammoEvent;
};
typedef LazyValue<AmmoCounts, AmmoCountStructInputs> AmmoCountStruct;

struct ClipAmmoInputs {
  AmmoCountStruct &ammoCountStruct;
};
typedef LazyValue<unsigned, ClipAmmoInputs> ClipAmmo;

struct ReserveAmmoInputs {
  AmmoCountStruct &ammoCountStruct;
};
typedef LazyValue<unsigned, ReserveAmmoInputs> ReserveAmmo;

struct PlayerOutOfAmmoInputs {
  HasAmmoValue &hasAmmoValue;
  ClipAmmo &clipAmmo;
  ReserveAmmo &reserveAmmo;
};
typedef LazyValue<bool, PlayerOutOfAmmoInputs> PlayerOutOfAmmo;

struct LimitedClipAmmoInputs {
  ClipAmmo &clipAmmo;
};
typedef LazyValue<unsigned, LimitedClipAmmoInputs> LimitedClipAmmo;

struct LimitedReserveAmmoInputs {
  ReserveAmmo &reserveAmmo;
};
typedef LazyValue<unsigned, LimitedReserveAmmoInputs> LimitedReserveAmmo;

struct WeaponReloadedInputs {
  HUDAmmoCounter *counter;
};
typedef LazyValue<bool, WeaponReloadedInputs> WeaponReloaded;

struct WeaponStateEventInputs {
  HUDAmmoCounter *counter;
};
typedef LazyValue<EventData<WEAPON_STATE>, WeaponStateEventInputs>
    WeaponStateEvent;

struct HasWeaponStateInputs {
  WeaponStateEvent &weaponStateEvent;
};
typedef LazyValue<bool, HasWeaponStateInputs> HasWeaponState;

struct WeaponStateInputs {
  WeaponStateEvent &weaponStateEvent;
};
typedef LazyValue<WEAPON_STATE, WeaponStateInputs> WeaponState;

struct CrosshairEventInputs {
  HUDAmmoCounter *counter;
};
typedef LazyValue<EventData<CrosshairMode>, CrosshairEventInputs>
    CrosshairEvent;

struct HasCrosshairModeInputs {
  CrosshairEvent &crosshairEvent;
};
typedef LazyValue<bool, HasCrosshairModeInputs> HasCrosshairMode;

struct NextCrosshairModeInputs {
  CrosshairEvent &crosshairEvent;
};
typedef LazyValue<CrosshairMode, NextCrosshairModeInputs> NextCrosshairMode;

struct ClipCountChangedInputs {
  HasAmmoValue &hasAmmoValue;
  HUDAmmoCounter *counter;
  LimitedClipAmmo &limitedClipAmmo;
};
typedef LazyValue<bool, ClipCountChangedInputs> ClipCountChanged;
extern bool HUDAmmoCounter_lambda_464fb854_operator_call(ClipCountChangedInputs *);

struct TotalCountChangedInputs {
  HasAmmoValue &hasAmmoValue;
  HUDAmmoCounter *counter;
  LimitedReserveAmmo &limitedReserveAmmo;
};
typedef LazyValue<bool, TotalCountChangedInputs> TotalCountChanged;
extern bool HUDAmmoCounter_lambda_2a04e074_operator_call(TotalCountChangedInputs *);

struct WeaponStateChangedInputs {
  HasWeaponState &hasWeaponState;
  HUDAmmoCounter *counter;
  WeaponState &weaponState;
};
typedef LazyValue<bool, WeaponStateChangedInputs> WeaponStateChanged;
extern bool HUDAmmoCounter_lambda_f729c8d8_operator_call(WeaponStateChangedInputs *);

struct CrosshairModeChangedInputs {
  HasCrosshairMode &hasCrosshairMode;
  HUDAmmoCounter *counter;
  NextCrosshairMode &nextCrosshairMode;
};
typedef LazyValue<bool, CrosshairModeChangedInputs> CrosshairModeChanged;
extern bool HUDAmmoCounter_lambda_6c63619a_operator_call(CrosshairModeChangedInputs *);

struct HasWeaponReticleInputs {
  HUDAmmoCounter *counter;
};
typedef LazyValue<bool, HasWeaponReticleInputs> HasWeaponReticle;

struct NextIsWeaponReticleInputs {
  NextCrosshairMode &nextCrosshairMode;
};
typedef LazyValue<bool, NextIsWeaponReticleInputs> NextIsWeaponReticle;

struct WeaponReticleStateChangedInputs {
  HUDAmmoCounter *counter;
  HasWeaponReticle &hasWeaponReticle;
  CrosshairModeChanged &crosshairModeChanged;
  NextIsWeaponReticle &nextIsWeaponReticle;
};
typedef LazyValue<bool, WeaponReticleStateChangedInputs>
    WeaponReticleStateChanged;

struct SuppressAmmoCounterInputs {
  HasAmmoValue &hasAmmoValue;
  HasCrosshairMode &hasCrosshairMode;
  HasWeaponState &hasWeaponState;
  WeaponState &weaponState;
  HUDAmmoCounter *counter;
};
typedef LazyValue<bool, SuppressAmmoCounterInputs> SuppressAmmoCounter;
extern bool HUDAmmoCounter_lambda_d6ba5849_operator_call(SuppressAmmoCounterInputs *);

struct DisplayAndWeaponEvents {
  SuppressAmmoCounter &suppressAmmoCounter;
  AmmoEventReceived &ammoEventReceived;
  WeaponReloaded &weaponReloaded;
  WeaponStateChanged &weaponStateChanged;
};
struct ReticleAndAmmoState {
  WeaponReticleStateChanged &weaponReticleStateChanged;
  PlayerOutOfAmmo &playerOutOfAmmo;
  ClipCountChanged &clipCountChanged;
  TotalCountChanged &totalCountChanged;
};
struct RefreshTimerInputs {
  DisplayAndWeaponEvents display;
  ReticleAndAmmoState changes;
  RefreshTimerInputs(const DisplayAndWeaponEvents &events,
                     const ReticleAndAmmoState &state)
      : display(events), changes(state) {}
  RefreshTimerInputs(const RefreshTimerInputs &other)
      : display(other.display), changes(other.changes) {}
};
typedef LazyValue<bool, RefreshTimerInputs> RefreshTimer;
extern bool HUDAmmoCounter_lambda_6f50c1c6_operator_call(RefreshTimerInputs *);

// src: PC_PDB_2019 0x140a0e6a0
void HUDAmmoCounter::UpdateDisplayObject() {
  AmmoEventInputs ammoEventInputs = {this};
  AmmoEvent ammoEvent(ammoEventInputs);
  AmmoEventReceivedInputs ammoEventReceivedInputs = {ammoEvent};
  AmmoEventReceived ammoEventReceived(ammoEventReceivedInputs);
  HasAmmoValueInputs hasAmmoValueInputs = {ammoEvent};
  HasAmmoValue hasAmmoValue(hasAmmoValueInputs);
  AmmoCountStructInputs ammoCountStructInputs = {ammoEvent};
  AmmoCountStruct ammoCountStruct(ammoCountStructInputs);
  ClipAmmoInputs clipAmmoInputs = {ammoCountStruct};
  ClipAmmo clipAmmo(clipAmmoInputs);
  ReserveAmmoInputs reserveAmmoInputs = {ammoCountStruct};
  ReserveAmmo reserveAmmo(reserveAmmoInputs);
  PlayerOutOfAmmoInputs playerOutOfAmmoInputs = {hasAmmoValue, clipAmmo,
                                                 reserveAmmo};
  PlayerOutOfAmmo playerOutOfAmmo(playerOutOfAmmoInputs);
  LimitedClipAmmoInputs limitedClipAmmoInputs = {clipAmmo};
  LimitedClipAmmo limitedClipAmmo(limitedClipAmmoInputs);
  LimitedReserveAmmoInputs limitedReserveAmmoInputs = {reserveAmmo};
  LimitedReserveAmmo limitedReserveAmmo(limitedReserveAmmoInputs);
  WeaponReloadedInputs weaponReloadedInputs = {this};
  WeaponReloaded weaponReloaded(weaponReloadedInputs);
  WeaponStateEventInputs weaponStateEventInputs = {this};
  WeaponStateEvent weaponStateEvent(weaponStateEventInputs);
  HasWeaponStateInputs hasWeaponStateInputs = {weaponStateEvent};
  HasWeaponState hasWeaponState(hasWeaponStateInputs);
  WeaponStateInputs weaponStateInputs = {weaponStateEvent};
  WeaponState weaponState(weaponStateInputs);
  CrosshairEventInputs crosshairEventInputs = {this};
  CrosshairEvent crosshairEvent(crosshairEventInputs);
  HasCrosshairModeInputs hasCrosshairModeInputs = {crosshairEvent};
  HasCrosshairMode hasCrosshairMode(hasCrosshairModeInputs);
  NextCrosshairModeInputs nextCrosshairModeInputs = {crosshairEvent};
  NextCrosshairMode nextCrosshairMode(nextCrosshairModeInputs);
  ClipCountChangedInputs clipCountChangedInputs = {hasAmmoValue, this,
                                                   limitedClipAmmo};
  ClipCountChanged clipCountChanged(clipCountChangedInputs);
  clipCountChanged.cached.set(HUDAmmoCounter_lambda_464fb854_operator_call(&clipCountChanged.inputs));
  TotalCountChangedInputs totalCountChangedInputs = {hasAmmoValue, this,
                                                     limitedReserveAmmo};
  TotalCountChanged totalCountChanged(totalCountChangedInputs);
  totalCountChanged.cached.set(HUDAmmoCounter_lambda_2a04e074_operator_call(&totalCountChanged.inputs));
  WeaponStateChangedInputs weaponStateChangedInputs = {hasWeaponState, this,
                                                       weaponState};
  WeaponStateChanged weaponStateChanged(weaponStateChangedInputs);
  weaponStateChanged.cached.set(HUDAmmoCounter_lambda_f729c8d8_operator_call(&weaponStateChanged.inputs));
  CrosshairModeChangedInputs crosshairModeChangedInputs = {
      hasCrosshairMode, this, nextCrosshairMode};
  CrosshairModeChanged crosshairModeChanged(crosshairModeChangedInputs);
  crosshairModeChanged.cached.set(HUDAmmoCounter_lambda_6c63619a_operator_call(&crosshairModeChanged.inputs));
  {
    HasWeaponReticleInputs hasWeaponReticleInputs = {this};
    HasWeaponReticle hasWeaponReticle(hasWeaponReticleInputs);
    NextIsWeaponReticleInputs nextIsWeaponReticleInputs = {nextCrosshairMode};
    NextIsWeaponReticle nextIsWeaponReticle(nextIsWeaponReticleInputs);
    WeaponReticleStateChangedInputs weaponReticleStateChangedInputs = {
        this, hasWeaponReticle, crosshairModeChanged, nextIsWeaponReticle};
    WeaponReticleStateChanged weaponReticleStateChanged(
        weaponReticleStateChangedInputs);
    SuppressAmmoCounterInputs suppressAmmoCounterInputs = {
        hasAmmoValue, hasCrosshairMode, hasWeaponState, weaponState, this};
    SuppressAmmoCounter suppressAmmoCounter(suppressAmmoCounterInputs);
    DisplayAndWeaponEvents display = {suppressAmmoCounter, ammoEventReceived,
                                      weaponReloaded, weaponStateChanged};
    ReticleAndAmmoState changes = {weaponReticleStateChanged, playerOutOfAmmo,
                                   clipCountChanged, totalCountChanged};
    RefreshTimerInputs refreshTimerInputs(display, changes);
    RefreshTimer refreshTimer(refreshTimerInputs);
    suppressAmmoCounter.cached.set(HUDAmmoCounter_lambda_d6ba5849_operator_call(&suppressAmmoCounter.inputs));
    if (suppressAmmoCounter.cached.value && IsWidgetDisplayEnabled())
      HUDComponentBase_DisableWidgetDisplay(this);
    if (HUDAmmoCounter_lambda_6f50c1c6_operator_call(&refreshTimer.inputs))
      EnableWidgetDisplayMS(uAmmoCounterFadeTimeMS.uValue.u);
  }
  if (!clipCountChanged.cached.engaged)
    clipCountChanged.cached.set(HUDAmmoCounter_lambda_464fb854_operator_call(&clipCountChanged.inputs));
  if (clipCountChanged.cached.value) {
    FixedText clipText;
    BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(&clipText, "%03u", CurrentClipCount.value);
    ClipCount_tf.SetText(clipText.c_str());
  }
  if (!totalCountChanged.cached.engaged)
    totalCountChanged.cached.set(HUDAmmoCounter_lambda_2a04e074_operator_call(&totalCountChanged.inputs));
  if (totalCountChanged.cached.value) {
    FixedText reserveText;
    BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(&reserveText, "%03u", CurrentReserveCount.value);
    ReserveCount_tf.SetText(reserveText.c_str());
  }
  HUDComponentBase::UpdateDisplayObject();
}
}   // namespace ns_HUDAmmoCounter_UpdateDisplayObject

// @f4 0x140a0ec30  game/interface/hud/HUDAmmoCounter.cpp:153
namespace ns_HUDExplosiveAmmoCounter_dtor {
struct HudEventSource {};
struct HudEventSink
{
    const void* dispatch;
};

struct HudEventRegistry
{
    void* dispatch;
    void* eventQueue;
    HudEventSource source;
};

extern HudEventRegistry* BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData;
extern const void* const HUDExplosiveAmmoCounter_vftable_BSGFxDisplayObject[];
extern const void* const HUDExplosiveAmmoCounter_vftable_BSTEventSink[];
extern const void* const HUDExplosiveAmmoCounter_vftable[];
extern const void* const BSTEventSink_HUDExplosiveAmmoCounterData_vftable[];


struct HUDExplosiveAmmoCounter
{
    const void* dispatch;
    uint8_t menuState[0x48];
    HudEventSink menuEvents;
    uint8_t counterState[0xa0];
    HudEventSink dataEvents;
    void* dataModel;
    void* hudBinding;
    BSGFxDisplayObject countDisplay;
    BSGFxDisplayObject ammoDisplay;

    void HUDExplosiveAmmoCounter_dtor();
};

void BSTEventSource_HUDExplosiveAmmoCounterData_UnregisterSink(HudEventSource* source, HudEventSink* sink);
void BSGFxDisplayObject_dtor(BSGFxDisplayObject* value);
void HUDComponentBase_dtor(HUDExplosiveAmmoCounter* counter);

void HUDExplosiveAmmoCounter::HUDExplosiveAmmoCounter_dtor()
{
    dispatch = HUDExplosiveAmmoCounter_vftable_BSGFxDisplayObject;
    menuEvents.dispatch = HUDExplosiveAmmoCounter_vftable_BSTEventSink;
    dataEvents.dispatch = HUDExplosiveAmmoCounter_vftable;

    HudEventRegistry* registry = BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData;
    if (registry)
        BSTEventSource_HUDExplosiveAmmoCounterData_UnregisterSink(&registry->source, &dataEvents);

    BSGFxDisplayObject_dtor(&ammoDisplay);
    BSGFxDisplayObject_dtor(&countDisplay);
    dataEvents.dispatch = BSTEventSink_HUDExplosiveAmmoCounterData_vftable;
    return HUDComponentBase_dtor(this);
}
}   // namespace ns_HUDExplosiveAmmoCounter_dtor

// @f4 0x140a0ecc0  game/interface/hud/HUDAmmoCounter.cpp:158
namespace ns_HUDExplosiveAmmoCounter_UpdateDisplayObject {
// A small formatted string with inline storage.
struct LocalString {
    LocalString() : data(0), length(0) {}
    const char* c_str() const;

    char buffer[0x40];
    char* data;
    uint32_t length;
};

extern const char str_u[];
extern const char str_empty[];

inline const char* LocalString::c_str() const {
    return data ? data : str_empty;
}
extern uint32_t uAmmoCounterFadeTimeMS_uValue_str;
void BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(LocalString* string, const char* format, uint32_t value);
struct LabelText;
struct Counter;
void BSGFxDisplayObject_SetText(LabelText* text, const char* value);
void BSGFxDisplayObject_GotoAndStopI(Counter* counter, uint32_t value);

struct HUDExplosiveAmmoCounter {
    void HUDExplosiveAmmoCounter_UpdateDisplayObject();
    void HUDComponentBase_EnableWidgetDisplayMS(uint32_t color);
    void HUDComponentBase_UpdateDisplayObject();

    uint8_t unk000[0x100];
    uint32_t ExplosiveCount;
    uint32_t ExplosiveType;
    bool ShowCount;
    uint8_t unk109[7];
    uint8_t label[0x50];
    uint8_t counter[0x10];
};

// Refreshes the count label when it changed, then redraws.
void HUDExplosiveAmmoCounter::HUDExplosiveAmmoCounter_UpdateDisplayObject() {
    if (ShowCount) {
        LocalString availableText;
        BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(&availableText, str_u, ExplosiveCount > 99 ? 99 : ExplosiveCount);
        BSGFxDisplayObject_SetText(reinterpret_cast<LabelText*>(label), availableText.c_str());
        BSGFxDisplayObject_GotoAndStopI(reinterpret_cast<Counter*>(counter), ExplosiveType);
        HUDComponentBase_EnableWidgetDisplayMS(uAmmoCounterFadeTimeMS_uValue_str);
        ShowCount = false;
    }
    HUDComponentBase_UpdateDisplayObject();
}
}   // namespace ns_HUDExplosiveAmmoCounter_UpdateDisplayObject

// @f4 0x140a0ed60  game/interface/hud/HUDAmmoCounter.cpp:178
namespace ns_HUDExplosiveAmmoCounter_ProcessEvent {
struct HUDExplosiveAmmoCounter;


struct HUDExplosiveAmmoCounter
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned char u10;
};

unsigned int HUDExplosiveAmmoCounter_ProcessEvent(HUDExplosiveAmmoCounter* apThis, HUDExplosiveAmmoCounterData* arEvent)
{
	apThis->u8 = arEvent->Count;
	unsigned int v0 = arEvent->Type;
	apThis->u10 = 1;
	apThis->uc = v0;
	return Continue;
}
}   // namespace ns_HUDExplosiveAmmoCounter_ProcessEvent

// @f4 0x140a0ed80  game/interface/hud/HUDAmmoCounter.cpp:61
void* HUDAmmoCounter_lambda_31be82fb_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x140a0ed90  game/interface/hud/HUDAmmoCounter.cpp:61
namespace ns_HUDAmmoCounter_lambda_31be82fb_operator_call {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name); // lock

// Holds a spin lock until released.
struct Locker
{
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }
    void Release()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Result
{
    uint64_t value;    // 0x00
    bool     hasValue; // 0x08
    uint8_t  pad09[3];
    bool     changed;  // 0x0C
};

struct State
{
    uint8_t    unk000[0x1C0];
    uint64_t   value;    // 0x1C0
    bool       hasValue; // 0x1C8
    uint8_t    pad1C9[3];
    bool       changed;  // 0x1CC
    uint8_t    pad1CD[3];
    BSSpinLock lock;     // 0x1D0
};

struct Owner
{
    Result* HUDAmmoCounter_lambda_31be82fb_operator_call(Result* result);

    State* state; // 0x00
};

// Takes, under the lock, a copy of the state's value and its changed flag, clearing the flag.
Result* Owner::HUDAmmoCounter_lambda_31be82fb_operator_call(Result* result)
{
    State* source = state;
    Locker locker(&source->lock);
    result->hasValue = false;
    if (source->hasValue)
    {
        new (&result->value) uint64_t(source->value);
        result->hasValue = true;
    }
    result->changed = source->changed;
    source->changed = false;
    locker.Release();
    return result;
}
}   // namespace ns_HUDAmmoCounter_lambda_31be82fb_operator_call

// @f4 0x140a0ee40  game/interface/hud/HUDAmmoCounter.cpp:62
namespace ns_HUDAmmoCounter_lambda_ce88a556_operator_call {
class ByteLookupKey;

// src: reasoned name. The record the lookup returns; the test reads its byte at +0xc.
struct ByteLookupRecord {
    char unk00[0xc];
    bool value;  // c
};

ByteLookupRecord* BSTCachedCalculation_lambda_31be82fb_operator_call(ByteLookupKey* key);  // finds the record for the key

// src: reasoned name (one instance of a getter template). Looks the held key up and returns the record's flag.
bool HUDAmmoCounter_lambda_ce88a556_operator_call(ByteLookupKey** holder)
{
    return BSTCachedCalculation_lambda_31be82fb_operator_call(*holder)->value;
}
}   // namespace ns_HUDAmmoCounter_lambda_ce88a556_operator_call

// @f4 0x140a0ee70  game/interface/hud/HUDAmmoCounter.cpp:63
namespace ns_HUDAmmoCounter_lambda_6ea7338b_operator_call {
class LookupKey;

// src: reasoned name. The record the lookup returns; the walk reads its byte at +0x8.
struct LookupRecord {
    char unk00[0x8];
    uint8_t value;  // 8
};

LookupRecord* BSTCachedCalculation_lambda_31be82fb_operator_call(LookupKey* key);  // finds the record for the key

// src: reasoned name. Holds the key of a record.
struct LookupHolder {
    LookupKey* key;  // 00
};

// src: reasoned name (one instance of a field getter template). Returns the byte at +0x8 of the record found for
// the held key.
uint8_t HUDAmmoCounter_lambda_6ea7338b_operator_call(const LookupHolder* holder)
{
    return BSTCachedCalculation_lambda_31be82fb_operator_call(holder->key)->value;
}
}   // namespace ns_HUDAmmoCounter_lambda_6ea7338b_operator_call

// @f4 0x140a0eea0  game/interface/hud/HUDAmmoCounter.cpp:64
namespace ns_HUDAmmoCounter_lambda_1450c01c_operator_call {
struct Object;
struct Result0;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
};

struct Result0
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

Result0* BSTCachedCalculation_lambda_31be82fb_operator_call(unsigned __int64);

Arg1* HUDAmmoCounter_lambda_1450c01c_operator_call(Object* apThis, Arg1* apArg1)
{
	Result0* r0 = BSTCachedCalculation_lambda_31be82fb_operator_call(apThis->u0);
	apArg1->u0 = r0->u0;
	return apArg1;
}
}   // namespace ns_HUDAmmoCounter_lambda_1450c01c_operator_call

// @f4 0x140a0eee0  game/interface/hud/HUDAmmoCounter.cpp:65
namespace ns_HUDAmmoCounter_lambda_ffbf4f07_operator_call {
uint64_t BSTCachedCalculation_lambda_31be82fb_operator_call(uint64_t);

uint64_t HUDAmmoCounter_lambda_ffbf4f07_operator_call(uint64_t *self)

{

  uint64_t *destination1;

  uint64_t *value2;

  uint64_t value3;

  destination1 = (uint64_t *)*self;

  if ((char)destination1[1] == '\0') {

    value2 = (uint64_t *)BSTCachedCalculation_lambda_31be82fb_operator_call((uint64_t)(destination1[2]));

    value3 = *value2 & 0xffffffff;

    *destination1 = *value2;

    if ((char)destination1[1] == '\0') {

      *(uint8_t *)(destination1 + 1) = 1;

      return value3;

    }

  }

  else {

    value3 = (uint64_t)(uint32_t)*destination1;

  }

  return value3;

}
}   // namespace ns_HUDAmmoCounter_lambda_ffbf4f07_operator_call

// @f4 0x140a0ef30  game/interface/hud/HUDAmmoCounter.cpp:66
namespace ns_HUDAmmoCounter_lambda_03cacf6b_operator_call {
// src: reasoned name. Two 32-bit halves read together.
struct TwoHalves {
    uint32_t low;   // 00
    uint32_t high;  // 04
};

// src: reasoned name. A lazily read pair of halves: the value, whether it is set, and where it comes from.
struct LazyHalves {
    TwoHalves value;  // 00
    bool isSet;       // 08
    void* source;     // 10
};

const TwoHalves* BSTCachedCalculation_lambda_31be82fb_operator_call(void* source);  // reads the halves

// src: reasoned name. A functor holding the lazy halves.
struct LazyHalvesHolder {
    LazyHalves* halves;  // 00
};

// src: reasoned name (one instance of a template). Reads the halves the first time; returns the high one.
uint32_t HUDAmmoCounter_lambda_03cacf6b_operator_call(LazyHalvesHolder* holder)
{
    LazyHalves* halves = holder->halves;
    if (!halves->isSet) {
        halves->value = *BSTCachedCalculation_lambda_31be82fb_operator_call(halves->source);
        if (!halves->isSet) {
            halves->isSet = true;
        }
    }
    return halves->value.high;
}
}   // namespace ns_HUDAmmoCounter_lambda_03cacf6b_operator_call

// @f4 0x140a0ef90  game/interface/hud/HUDAmmoCounter.cpp:67
namespace ns_HUDAmmoCounter_lambda_1a1f376f_operator_call {
struct AmmoCounterCache
{
    uint64_t ammoInfo;
    bool hasAmmoInfo;

    bool HasAmmoInfo() const { return hasAmmoInfo; }
};

struct AmmoInfoCalculation;
struct AmmoCountCalculation;

struct AmmoCounterState
{
    bool ready;
    bool initialized;
    AmmoInfoCalculation* source;

    void Emplace(bool value)
    {
        if (initialized)
            ready = value;
        else
        {
            new (&ready) bool(value);
            initialized = true;
        }
    }
};

struct AmmoCounterHandle
{
    AmmoCounterState* state;
    AmmoCountCalculation* first;
    AmmoCountCalculation* second;
};

extern "C" const AmmoCounterCache& BSTCachedCalculation_lambda_31be82fb_operator_call(AmmoInfoCalculation* source);
extern "C" const int& BSTCachedCalculation_lambda_ffbf4f07_operator_call(AmmoCountCalculation* source);
extern "C" const int& BSTCachedCalculation_lambda_03cacf6b_operator_call(AmmoCountCalculation* source);

// src: PC_PDB_2019 0x140a0ef90
bool HUDAmmoCounter_lambda_1a1f376f_operator_call(AmmoCounterHandle* handle)
{
    AmmoCounterState* state = handle->state;
    if (!state->initialized)
        state->Emplace(BSTCachedCalculation_lambda_31be82fb_operator_call(state->source).HasAmmoInfo());

    if (state->ready &&
        BSTCachedCalculation_lambda_ffbf4f07_operator_call(handle->first) == 0 &&
        BSTCachedCalculation_lambda_03cacf6b_operator_call(handle->second) == 0)
        return true;

    return false;
}
}   // namespace ns_HUDAmmoCounter_lambda_1a1f376f_operator_call

// @f4 0x140a0f010  game/interface/hud/HUDAmmoCounter.cpp:68
namespace ns_HUDAmmoCounter_lambda_e0edfe61_operator_call {
template <class T>
struct Optional
{
    T value;
    bool engaged;

    Optional& operator=(const T& other)
    {
        if (engaged)
            value = other;
        else
        {
            value = other;
            engaged = true;
        }
        return *this;
    }
};

const uint64_t& BSTCachedCalculation_lambda_31be82fb_operator_call(void* source);

// Value computed from its source on first use.
struct LazySourceValue
{
    Optional<uint64_t> cached;
    void* source;

    const uint64_t& Get()
    {
        if (!cached.engaged)
            cached = BSTCachedCalculation_lambda_31be82fb_operator_call(source);
        return cached.value;
    }
};

struct LazyCount
{
    Optional<uint32_t> cached;
    LazySourceValue* source;

    uint32_t Get()
    {
        if (!cached.engaged)
            cached = static_cast<uint32_t>(source->Get());
        return cached.value;
    }
};

struct CountQuery
{
    LazyCount* count;

    uint32_t HUDAmmoCounter_lambda_e0edfe61_operator_call();
};

uint32_t CountQuery::HUDAmmoCounter_lambda_e0edfe61_operator_call()
{
    uint32_t value = count->Get();
    return value > 999 ? 999 : value;
}
}   // namespace ns_HUDAmmoCounter_lambda_e0edfe61_operator_call

// @f4 0x140a0f090  game/interface/hud/HUDAmmoCounter.cpp:69
namespace ns_HUDAmmoCounter_lambda_8a64afcb_operator_call {
// src: PC_PDB_2019 0x140a0f090

template <class T>
struct Optional {
    Optional& operator=(const T& v)
    {
        if (hasValue) {
            value = v;
        } else {
            ::new (&value) T(v);
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

struct Value {
    uint32_t unk0;
    uint32_t count;
};

struct Source;

const Value& BSTCachedCalculation_lambda_31be82fb_operator_call(Source* source);

struct Inner {
    const Value& Get()
    {
        if (!cached.hasValue) {
            cached = BSTCachedCalculation_lambda_31be82fb_operator_call(source);
        }
        return cached.value;
    }

    Optional<Value> cached;
    Source* source;
};

struct Outer {
    void SetCount(uint32_t v)
    {
        count = v;
        if (!hasCount) {
            hasCount = true;
        }
    }

    uint32_t GetCount()
    {
        if (!hasCount) {
            SetCount(inner->Get().count);
        }
        return count;
    }

    uint32_t count;
    bool hasCount;
    Inner* inner;
};

uint32_t HUDAmmoCounter_lambda_8a64afcb_operator_call(Outer** self)
{
    uint32_t count = (*self)->GetCount();
    return count > 999 ? 999 : count;
}
}   // namespace ns_HUDAmmoCounter_lambda_8a64afcb_operator_call

// @f4 0x140a0f110  game/interface/hud/HUDAmmoCounter.cpp:71
namespace ns_HUDAmmoCounter_lambda_e2dcf18f_operator_call {
// addr: 0x140a0f110
// src: public symbol name, PC_PDB_2019 0x140a0f110
// HUDAmmoCounter lambda: takes and clears the pending flag under the data lock.

struct LocalHUDAmmoCounter
{
    char base[0x1e2];
    bool pendingUpdate;
    char pad[1];
    BSSpinLock dataLock;
};

struct Lambda
{
    bool HUDAmmoCounter_lambda_e2dcf18f_operator_call();

    LocalHUDAmmoCounter* self;
};

bool Lambda::HUDAmmoCounter_lambda_e2dcf18f_operator_call()
{
    LocalHUDAmmoCounter* owner = self;
    BSAutoLock<BSSpinLock> locker(owner->dataLock);
    bool result[3];
    result[2] = owner->pendingUpdate;
    owner->pendingUpdate = false;
    return result[2];
}
}   // namespace ns_HUDAmmoCounter_lambda_e2dcf18f_operator_call

// @f4 0x140a0f1a0  game/interface/hud/HUDAmmoCounter.cpp:73
struct SpinLockGuard {
    explicit SpinLockGuard(BSSpinLock* spinLock) : target(spinLock) { target->Lock(); }
    ~SpinLockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct OutputRecord {
    uint32_t value;
    uint8_t found;
    uint8_t reserved[3];
    uint8_t extra;
};


uint32_t * HUDAmmoCounter_lambda_4010ab3c_operator_call(int64_t *argument1,uint32_t *argument2)
{
  OutputRecord *out;
  uint32_t *value1;
  int64_t value2;
  uint8_t *foundSlot;

  value2 = *argument1;
  value1 = (uint32_t *)(value2 + 0x224);
  SpinLockGuard guard((BSSpinLock *)(value1));
  out = (OutputRecord *)argument2;
  foundSlot = &out->found;
  *foundSlot = 0;
  if (*(char *)(value2 + 0x21c) != '\0') {
    out->value = *(uint32_t *)(value2 + 0x218);
    *foundSlot = 1;
  }
  out->extra = *(uint8_t *)(value2 + 0x220);
  *(uint8_t *)(value2 + 0x220) = 0;

  return argument2;
}

// @f4 0x140a0f250  game/interface/hud/HUDAmmoCounter.cpp:74
namespace ns_HUDAmmoCounter_lambda_1c90b0f7_operator_call {
class LookupKey;

// src: reasoned name. The record the lookup returns; the walk reads its byte at +0x4.
struct LookupRecord {
    char unk00[0x4];
    uint8_t value;  // 4
};

LookupRecord* BSTCachedCalculation_lambda_4010ab3c_operator_call(LookupKey* key);  // finds the record for the key

// src: reasoned name. Holds the key of a record.
struct LookupHolder {
    LookupKey* key;  // 00
};

// src: reasoned name (one instance of a field getter template). Returns the byte at +0x4 of the record found for
// the held key.
uint8_t HUDAmmoCounter_lambda_1c90b0f7_operator_call(const LookupHolder* holder)
{
    return BSTCachedCalculation_lambda_4010ab3c_operator_call(holder->key)->value;
}
}   // namespace ns_HUDAmmoCounter_lambda_1c90b0f7_operator_call

// @f4 0x140a0f280  game/interface/hud/HUDAmmoCounter.cpp:75
namespace ns_HUDAmmoCounter_lambda_789b706f_operator_call {
class LookupKeyF280;
uint32_t* BSTCachedCalculation_lambda_4010ab3c_operator_call(LookupKeyF280* key);  // finds the value for the key

// src: reasoned name. Looks the held key up and returns the 32-bit value found.
uint32_t HUDAmmoCounter_lambda_789b706f_operator_call(LookupKeyF280* const* holder)
{
    return *BSTCachedCalculation_lambda_4010ab3c_operator_call(*holder);
}
}   // namespace ns_HUDAmmoCounter_lambda_789b706f_operator_call

// @f4 0x140a0f2b0  game/interface/hud/HUDAmmoCounter.cpp:77
namespace ns_HUDAmmoCounter_lambda_2e96cedd_operator_call {
struct OptionalValue
{
    OptionalValue() throw() : hasValue(false) {}
    OptionalValue(const OptionalValue& other) throw() : hasValue(false)
    {
        if (other.hasValue) {
            new (&value) uint32_t(other.value);
            hasValue = true;
        }
    }
    uint32_t value;
    bool hasValue;
};

struct Result
{
    Result(const OptionalValue& o) throw() : optional(o) {}
    OptionalValue optional;   // 0x00
    bool flag;                          // 0x08
};

struct SharedData
{
    char pad00[0x1f8];
    OptionalValue optional;   // 0x1f8
    bool flag;                  // 0x200
    char pad201[3];
    BSSpinLock lock;            // 0x204
};

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* l) throw() : lock(l) { lock->Lock(0); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }
    BSSpinLock* lock;
};

// src: PC_PDB_2019 0x140a0f2b0 (HUDAmmoCounter.cpp lambda operator(); returns the optional value + flag under the lock)
struct Handle
{
    SharedData* data;

    Result HUDAmmoCounter_lambda_2e96cedd_operator_call();
};

Result Handle::HUDAmmoCounter_lambda_2e96cedd_operator_call()
{
    SharedData* d = data;
    BSAutoLock guard(&d->lock);
    Result result(d->optional);
    result.flag = d->flag;
    d->flag = false;
    return result;
}
}   // namespace ns_HUDAmmoCounter_lambda_2e96cedd_operator_call

// @f4 0x140a0f360  game/interface/hud/HUDAmmoCounter.cpp:78
namespace ns_HUDAmmoCounter_lambda_452f7903_operator_call {
class LookupKey;

// src: reasoned name. The record the lookup returns; the walk reads its byte at +0x4.
struct LookupRecord {
    char unk00[0x4];
    uint8_t value;  // 4
};

LookupRecord* BSTCachedCalculation_lambda_2e96cedd_operator_call(LookupKey* key);  // finds the record for the key

// src: reasoned name. Holds the key of a record.
struct LookupHolder {
    LookupKey* key;  // 00
};

// src: reasoned name (one instance of a field getter template). Returns the byte at +0x4 of the record found for
// the held key.
uint8_t HUDAmmoCounter_lambda_452f7903_operator_call(const LookupHolder* holder)
{
    return BSTCachedCalculation_lambda_2e96cedd_operator_call(holder->key)->value;
}
}   // namespace ns_HUDAmmoCounter_lambda_452f7903_operator_call

// @f4 0x140a0f390  game/interface/hud/HUDAmmoCounter.cpp:79
namespace ns_HUDAmmoCounter_lambda_863e09c6_operator_call {
class LookupKeyF390;
uint32_t* BSTCachedCalculation_lambda_2e96cedd_operator_call(LookupKeyF390* key);  // finds the value for the key

// src: reasoned name. Looks the held key up and returns the 32-bit value found.
uint32_t HUDAmmoCounter_lambda_863e09c6_operator_call(LookupKeyF390* const* holder)
{
    return *BSTCachedCalculation_lambda_2e96cedd_operator_call(*holder);
}
}   // namespace ns_HUDAmmoCounter_lambda_863e09c6_operator_call

// @f4 0x140a0f3d0  game/interface/hud/HUDAmmoCounter.cpp:81
namespace ns_HUDAmmoCounter_lambda_464fb854_operator_call {
// Template matching BSTOptional<T> layout in HUDAmmoCounter (0x140a0e530 / 0x140a13e60).
template <class T>
class BSTOptional {
public:
    bool HasValue() const { return bHasValue; }
    const T& GetValue() const { return value; }
    T& GetValue() { return value; }

    void SetValue(const T& arValue) {
        if (bHasValue) {
            value = arValue;
        } else {
            new (&value) T(arValue);
            bHasValue = true;
        }
    }

    bool operator==(const T& arOther) const {
        return bHasValue && value == arOther;
    }

    bool operator!=(const T& arOther) const {
        return !(*this == arOther);
    }

    bool SetValueIfDifferent(const T& arValue) {
        const bool bChanged = (*this != arValue);
        if (bChanged) {
            SetValue(arValue);
        }
        return bChanged;
    }

private:
    T value;
    bool bHasValue;
};


template <class T>
struct BSTValueEventSink {
    struct BSTEventValueData {
        uint32_t clipCount;
        uint32_t reserveCount;
        bool bShowAmmo;
    };
};

struct PlayerAmmoCountCalculation {
    typedef BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData ResultType;
};

template <class Func>
class BSTCachedCalculation {
public:
    typedef typename Func::ResultType ValueType;

    const ValueType& operator()() {
        if (!cachedValue.HasValue()) {
            cachedValue.SetValue(func());
        }
        return cachedValue.GetValue();
    }

private:
    BSTOptional<ValueType> cachedValue;
    Func func;
};

template <>
class BSTCachedCalculation<PlayerAmmoCountCalculation> {
public:
    BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData& operator()();
};

struct ShowAmmoCalculation {
    typedef bool ResultType;
    BSTCachedCalculation<PlayerAmmoCountCalculation>* pAmmoCalc;

    bool operator()() const {
        return (*pAmmoCalc)().bShowAmmo;
    }
};

extern "C" uint32_t HUDAmmoCounter_lambda_e0edfe61_operator_call(const void* apCalculation);

struct AmmoCountCalculation {
    typedef uint32_t ResultType;
    void* pSource;

    uint32_t operator()() const {
        return HUDAmmoCounter_lambda_e0edfe61_operator_call(this);
    }
};



class HUDAmmoCounter : public HUDComponentBase {
public:
    BSGFxDisplayObject ClipCount_tf;
    BSGFxDisplayObject ReserveCount_tf;
    BSTOptional<uint32_t> cachedClipCount;
};

struct AmmoDisplayCheckFunctor {
    BSTCachedCalculation<ShowAmmoCalculation>* pbShowAmmo;
    HUDAmmoCounter* pCounter;
    BSTCachedCalculation<AmmoCountCalculation>* puAmmoCount;
};

// src: PC_PDB_2019 0x140a0f3d0
extern "C" bool HUDAmmoCounter_lambda_464fb854_operator_call(const AmmoDisplayCheckFunctor* apContext) {
    return (*apContext->pbShowAmmo)() &&
           apContext->pCounter->cachedClipCount.SetValueIfDifferent((*apContext->puAmmoCount)());
}
}   // namespace ns_HUDAmmoCounter_lambda_464fb854_operator_call

// @f4 0x140a0f4c0  game/interface/hud/HUDAmmoCounter.cpp:82
namespace ns_HUDAmmoCounter_lambda_2a04e074_operator_call {
template <class T>
class BSTOptional
{
public:
    bool HasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    bool operator==(const T& arValue) const { return hasValue && QValue() == arValue; }

    bool SetValueIfDifferent(const T& arValue)
    {
        bool bDifferent = !(*this == arValue);
        if (bDifferent)
            SetValue(arValue);
        return bDifferent;
    }

    std::_Align_type<T, sizeof(T)> AlignedBuffer;   // 00
    bool                           hasValue;
};

template <class T, class F>
class BSTCachedCalculation
{
public:
    const T& operator()()
    {
        if (!Value.HasValue())
            Value.SetValue(Function());
        return Value.QValue();
    }

    BSTOptional<T> Value;
    F              Function;
};

// Stand-in for BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData: only the flag at +8 is read here.
struct PlayerAmmoCountEventValueData
{
    void* pad00;
    bool  bValue;   // 08
};

// Stand-in for BSTCachedCalculation<PlayerAmmoCountCalculation> (0x140a145c0).
struct PlayerAmmoCountCachedCalculation;
PlayerAmmoCountEventValueData& BSTCachedCalculation_lambda_31be82fb_operator_call(PlayerAmmoCountCachedCalculation* apCalc);

// Stand-in for <lambda_8a64afcbe7eaa393d672becf32ca09da> (0x140a0f090).
struct AmmoCountLambda
{
    uint32_t HUDAmmoCounter_lambda_8a64afcb_operator_call() const;
    uint32_t operator()() const { return HUDAmmoCounter_lambda_8a64afcb_operator_call(); }

    void* pCapture;
};

// Stand-in for the lambda the cached flag is built on.
struct ShownLambda
{
    bool operator()() const { return BSTCachedCalculation_lambda_31be82fb_operator_call(pCalc).bValue; }

    PlayerAmmoCountCachedCalculation* pCalc;
};

struct HUDAmmoCounterData
{
    char                  pad000[0x1a0];
    BSTOptional<uint32_t> optAmmoCount;   // 1a0
};

// Stand-in for <lambda_2a04e074e365a5cb3761d51edc823ce2> (HUDAmmoCounter.cpp): captures by reference.
struct UpdateAmmoCountLambda
{
    bool HUDAmmoCounter_lambda_2a04e074_operator_call() const;

    BSTCachedCalculation<bool, ShownLambda>&         rShown;
    HUDAmmoCounterData&                              rData;
    BSTCachedCalculation<uint32_t, AmmoCountLambda>& rAmmoCount;
};

// src: PC_PDB_2019 0x140a0f4c0 (<lambda_2a04e074e365a5cb3761d51edc823ce2>::operator())
bool UpdateAmmoCountLambda::HUDAmmoCounter_lambda_2a04e074_operator_call() const
{
    return rShown() && rData.optAmmoCount.SetValueIfDifferent(rAmmoCount());
}
}   // namespace ns_HUDAmmoCounter_lambda_2a04e074_operator_call

// @f4 0x140a0f5b0  game/interface/hud/HUDAmmoCounter.cpp:83
namespace ns_HUDAmmoCounter_lambda_f729c8d8_operator_call {
template <class T>
class BSTOptional
{
public:
    bool HasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    bool operator==(const T& arValue) const { return hasValue && QValue() == arValue; }

    bool SetValueIfDifferent(const T& arValue)
    {
        bool bDifferent = !(*this == arValue);
        if (bDifferent)
            SetValue(arValue);
        return bDifferent;
    }

    std::_Align_type<T, sizeof(T)> AlignedBuffer;   // 00
    bool                           hasValue;
};

template <class T, class F>
class BSTCachedCalculation
{
public:
    const T& operator()()
    {
        if (!Value.HasValue())
            Value.SetValue(Function());
        return Value.QValue();
    }

    BSTOptional<T> Value;
    F              Function;
};

// Stand-in for BSTCachedCalculation<<lambda_4010ab3c44c4d08979c12be5f16558a0> > (0x140a146d0): returns an optional count.
struct AmmoEventCachedCalculation;
const BSTOptional<uint32_t>& BSTCachedCalculation_lambda_4010ab3c_operator_call(AmmoEventCachedCalculation* apCalc);

// Stand-in for the lambda the cached flag is built on.
struct HasCountLambda
{
    bool operator()() const { return BSTCachedCalculation_lambda_4010ab3c_operator_call(pCalc).HasValue(); }

    AmmoEventCachedCalculation* pCalc;
};

// Stand-in for the lambda the cached count is built on.
struct CountLambda
{
    uint32_t operator()() const { return BSTCachedCalculation_lambda_4010ab3c_operator_call(pCalc).QValue(); }

    AmmoEventCachedCalculation* pCalc;
};

struct HUDAmmoCounterData
{
    char                  pad000[0x1b0];
    BSTOptional<uint32_t> optAmmoCount;   // 1b0
};

// Stand-in for <lambda_f729c8d81003cfa60821a82fa9c49dc2> (HUDAmmoCounter.cpp): captures by reference.
struct UpdateAmmoCountLambda
{
    bool HUDAmmoCounter_lambda_f729c8d8_operator_call() const;

    BSTCachedCalculation<bool, HasCountLambda>&      rShown;
    HUDAmmoCounterData&                              rData;
    BSTCachedCalculation<uint32_t, CountLambda>&     rAmmoCount;
};

// src: PC_PDB_2019 0x140a0f5b0 (<lambda_f729c8d81003cfa60821a82fa9c49dc2>::operator())
bool UpdateAmmoCountLambda::HUDAmmoCounter_lambda_f729c8d8_operator_call() const
{
    return rShown() && rData.optAmmoCount.SetValueIfDifferent(rAmmoCount());
}
}   // namespace ns_HUDAmmoCounter_lambda_f729c8d8_operator_call

// @f4 0x140a0f6a0  game/interface/hud/HUDAmmoCounter.cpp:84
namespace ns_HUDAmmoCounter_lambda_6c63619a_operator_call {
// Template matching BSTOptional<T> layout in HUDAmmoCounter (0x140a0e530 / 0x140a13e60).
template <class T>
class BSTOptional {
public:
    bool HasValue() const { return bHasValue; }
    const T& GetValue() const { return value; }
    T& GetValue() { return value; }

    void SetValue(const T& arValue) {
        if (bHasValue) {
            value = arValue;
        } else {
            new (&value) T(arValue);
            bHasValue = true;
        }
    }

    bool operator==(const T& arOther) const {
        return bHasValue && value == arOther;
    }

    bool operator!=(const T& arOther) const {
        return !(*this == arOther);
    }

    bool SetValueIfDifferent(const T& arValue) {
        const bool bChanged = (*this != arValue);
        if (bChanged) {
            SetValue(arValue);
        }
        return bChanged;
    }

private:
    T value;
    bool bHasValue;
};

struct EventData {
    uint32_t value;
    bool bFlag;
};

template <class T>
struct LocalBSTOptional : public T {};

class EventSink {
public:
    const LocalBSTOptional<EventData>& GetEventData();
};

template <class Func>
class BSTCachedCalculation {
public:
    typedef typename Func::ResultType ValueType;

    const ValueType& operator()() {
        if (!cachedValue.HasValue()) {
            cachedValue.SetValue(func());
        }
        return cachedValue.GetValue();
    }

private:
    BSTOptional<ValueType> cachedValue;
    Func func;
};

struct ShowFlagCalculation {
    typedef bool ResultType;
    EventSink* pEventSink;

    bool operator()() const {
        return pEventSink->GetEventData().bFlag;
    }
};

struct ValueCalculation {
    typedef uint32_t ResultType;
    EventSink* pEventSink;

    uint32_t operator()() const {
        return pEventSink->GetEventData().value;
    }
};



class HUDAmmoCounter : public HUDComponentBase {
public:
    BSGFxDisplayObject ClipCount_tf;
    BSGFxDisplayObject ReserveCount_tf;
    BSTOptional<uint32_t> cachedClipCount;
    BSTOptional<uint32_t> cachedReserveCount;
    BSTOptional<uint32_t> cachedAmmoDisplay;
};

struct AmmoReserveCheckFunctor {
    BSTCachedCalculation<ShowFlagCalculation>* pbShouldShow;
    HUDAmmoCounter* pCounter;
    BSTCachedCalculation<ValueCalculation>* puValue;
};

// src: PC_PDB_2019 0x140a0f6a0
extern "C" bool HUDAmmoCounter_lambda_6c63619a_operator_call(const AmmoReserveCheckFunctor* apContext) {
    return (*apContext->pbShouldShow)() &&
           apContext->pCounter->cachedAmmoDisplay.SetValueIfDifferent((*apContext->puValue)());
}
}   // namespace ns_HUDAmmoCounter_lambda_6c63619a_operator_call

// @f4 0x140a0f7c0  game/interface/hud/HUDAmmoCounter.cpp:86
namespace ns_HUDAmmoCounter_lambda_75014462_operator_call {
struct Object;
struct Type1_0;
struct Result0;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	unsigned int u0;
	unsigned char u4;
	char pad05[0x3];
	unsigned __int64 u8;
};

struct Result0
{
	unsigned int u0;
};

Result0* BSTCachedCalculation_lambda_2e96cedd_operator_call(unsigned __int64);

unsigned char HUDAmmoCounter_lambda_75014462_operator_call(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u4)
	{
	Result0* r0 = BSTCachedCalculation_lambda_2e96cedd_operator_call(v0->u8);
	v0->u0 = r0->u0;
	if (!v0->u4)
	{
	v0->u4 = 1;
	}
	}
	return (v0->u0 - 1) <= 5;
}
}   // namespace ns_HUDAmmoCounter_lambda_75014462_operator_call

// @f4 0x140a0f820  game/interface/hud/HUDAmmoCounter.cpp:87
namespace ns_HUDAmmoCounter_lambda_ba15a9ef_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object2* m0;
    Object3* m8;
    Object5* m10;
    Object6* m18;
};

struct Object2
{
    uint8_t pad0[0x1ac];
    unsigned char m1ac;
};

struct Object3
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x1a8];
    int m1a8;
    unsigned char m1ac;
};

struct Object5
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    unsigned char m8;
};

struct Object6
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object7* m8;
};

struct Object7
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object8
{
    int m0;
};

extern "C" unsigned char HUDAmmoCounter_lambda_6c63619a_operator_call(void*);
extern "C" Object8* BSTCachedCalculation_lambda_2e96cedd_operator_call(void*);

bool HUDAmmoCounter_lambda_ba15a9ef_operator_call(Object* apArg1)
{
    Object3* value3;
    Object3* value2;
    Object5* value6;
    Object5* value4;
    Object6* value15;
    Object7* value11;
    Object6* value12;
    Object7* value7;
    Object8* result2;
    if (apArg1->m0->m1ac != 0)
    {
        value3 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            unsigned char value;
            if (apArg1->m8->m8->m1ac == 0 || ((unsigned int)(apArg1->m8->m8->m1a8 - 1)) > 5)
            {
                value = 0;
            }
            else
            {
                value = 1;
            }
            value2 = apArg1->m8;
            apArg1->m8->m0 = value;
            value2->m1 = 1;
            value3 = value2;
        }
        if (value3->m0 == 0)
        {
            goto L_c5;
        }
    }
    value6 = apArg1->m10;
    if (apArg1->m10->m1 == 0)
    {
        value4 = apArg1->m10;
        value4->m0 = HUDAmmoCounter_lambda_6c63619a_operator_call(&apArg1->m10->m8);
        if (value4->m1 == 0)
        {
            value4->m1 = 1;
        }
        value6 = value4;
    }
    if (value6->m0 == 0)
    {
        goto L_c5;
    }
    value15 = apArg1->m18;
    if (apArg1->m18->m1 == 0)
    {
        value11 = apArg1->m18->m8;
        value12 = apArg1->m18;
        if (apArg1->m18->m8->m4 == 0)
        {
            value7 = apArg1->m18->m8;
            result2 = BSTCachedCalculation_lambda_2e96cedd_operator_call(apArg1->m18->m8->m8);
            value7->m0 = result2->m0;
            if (value7->m4 == 0)
            {
                value7->m4 = 1;
            }
            value11 = value7;
        }
        value12->m0 = (((unsigned int)(value11->m0 - 1)) <= 5);
        if (value12->m1 == 0)
        {
            value12->m1 = 1;
        }
        value15 = value12;
    }
    if (value15->m0 == 0)
    {
        goto L_c5;
    }
    return true;
    L_c5: ;
    return false;
}
}   // namespace ns_HUDAmmoCounter_lambda_ba15a9ef_operator_call

// @f4 0x140a0f930  game/interface/hud/HUDAmmoCounter.cpp:98
namespace ns_HUDAmmoCounter_lambda_d6ba5849_operator_call {
struct CachedResult4 {
    int32_t value0;
    bool flag4;
};

struct CachedResult8 {
    char pad0[8];
    bool flag8;
};

extern CachedResult4* BSTCachedCalculation_lambda_2e96cedd_operator_call(void* ctx);
extern CachedResult8* BSTCachedCalculation_lambda_31be82fb_operator_call(void* ctx);
extern CachedResult4* BSTCachedCalculation_lambda_4010ab3c_operator_call(void* ctx);

template <typename T>
struct CachedValue {
    T value;
    bool valid;
    void* ctx;

    void set(T v) {
        if (valid) {
            value = v;
        } else {
            value = v;
            valid = true;
        }
    }
};

struct HUDAmmoCounter {
    char pad0[0x1a8];
    uint32_t count;
    bool flag;
};

struct AmmoCounterLambda {
    CachedValue<bool>* check1;
    CachedValue<bool>* check2;
    CachedValue<bool>* check3;
    CachedValue<int32_t>* check4;
    HUDAmmoCounter* counter;
};

// src: PC_PDB_2019 0x140a0f930
bool HUDAmmoCounter_lambda_d6ba5849_operator_call(AmmoCounterLambda* self) {
    CachedValue<bool>* c1 = self->check1;
    if (!c1->valid) {
        c1->set(BSTCachedCalculation_lambda_31be82fb_operator_call(c1->ctx)->flag8);
    }
    if (!c1->value) {
        return true;
    }

    CachedValue<bool>* c2 = self->check2;
    if (!c2->valid) {
        c2->set(BSTCachedCalculation_lambda_2e96cedd_operator_call(c2->ctx)->flag4);
    }
    if (!c2->value) {
        return true;
    }

    CachedValue<bool>* c3 = self->check3;
    if (!c3->valid) {
        c3->set(BSTCachedCalculation_lambda_4010ab3c_operator_call(c3->ctx)->flag4);
    }
    if (!c3->value) {
        return true;
    }

    CachedValue<int32_t>* c4 = self->check4;
    if (!c4->valid) {
        c4->set(BSTCachedCalculation_lambda_4010ab3c_operator_call(c4->ctx)->value0);
    }
    if (c4->value == 5) {
        return true;
    }

    HUDAmmoCounter* hud = self->counter;
    if (!hud->flag || hud->count <= 3) {
        return true;
    }

    return false;
}
}   // namespace ns_HUDAmmoCounter_lambda_d6ba5849_operator_call

// @f4 0x140a0fa70  game/interface/hud/HUDAmmoCounter.cpp:108
namespace ns_HUDAmmoCounter_lambda_6f50c1c6_operator_call {
// generated by the f4d team's rule-based decompiler (v46), checked by kylechoidev; no PDB entry for this address, so the placeholder name stays

struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
    Object5* m10; // +0x10
    Object6* m18; // +0x18
    Object7* m20; // +0x20
    Object8* m28; // +0x28
    Object9* m30; // +0x30
    Object10* m38; // +0x38
};

struct Object2
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object3
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0xc];
    unsigned char mc; // +0xc
};

struct Object5
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object6
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object7
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object8
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object9
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object10
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

unsigned char HUDAmmoCounter_lambda_1a1f376f_operator_call(void*);
unsigned char HUDAmmoCounter_lambda_e2dcf18f_operator_call(void*);
unsigned char HUDAmmoCounter_lambda_464fb854_operator_call(void*);
unsigned char HUDAmmoCounter_lambda_2a04e074_operator_call(void*);
unsigned char HUDAmmoCounter_lambda_f729c8d8_operator_call(void*);
unsigned char HUDAmmoCounter_lambda_ba15a9ef_operator_call(void*);
unsigned char HUDAmmoCounter_lambda_d6ba5849_operator_call(void*);
Object4* BSTCachedCalculation_lambda_31be82fb_operator_call(void*);

bool HUDAmmoCounter_lambda_6f50c1c6_operator_call(Object* apArg1)
{
    Object2* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        unsigned char result = HUDAmmoCounter_lambda_d6ba5849_operator_call(&apArg1->m0->m8);
        value->m0 = result;
        if (value->m1 == 0)
        {
            value->m1 = 1;
        }
        value3 = value;
    }
    if (value3->m0 == 0)
    {
        Object3* value7 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object3* value4 = apArg1->m8;
            Object4* result2 = BSTCachedCalculation_lambda_31be82fb_operator_call(apArg1->m8->m8);
            value4->m0 = result2->mc;
            if (value4->m1 == 0)
            {
                value4->m1 = 1;
            }
            value7 = value4;
        }
        void* value31 = value7;
        if (value7->m0 == 0)
        {
            Object5* value10 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                Object5* value8 = apArg1->m10;
                unsigned char result3 = HUDAmmoCounter_lambda_e2dcf18f_operator_call(&apArg1->m10->m8);
                value8->m0 = result3;
                if (value8->m1 == 0)
                {
                    value8->m1 = 1;
                }
                value10 = value8;
            }
            void* value30 = value10;
            if (value10->m0 == 0)
            {
                Object6* value13 = apArg1->m18;
                if (apArg1->m18->m1 == 0)
                {
                    Object6* value11 = apArg1->m18;
                    unsigned char result4 = HUDAmmoCounter_lambda_f729c8d8_operator_call(&apArg1->m18->m8);
                    value11->m0 = result4;
                    if (value11->m1 == 0)
                    {
                        value11->m1 = 1;
                    }
                    value13 = value11;
                }
                void* value29 = value13;
                if (value13->m0 == 0)
                {
                    Object7* value16 = apArg1->m20;
                    if (apArg1->m20->m1 == 0)
                    {
                        Object7* value14 = apArg1->m20;
                        unsigned char result5 = HUDAmmoCounter_lambda_ba15a9ef_operator_call(&apArg1->m20->m8);
                        value14->m0 = result5;
                        if (value14->m1 == 0)
                        {
                            value14->m1 = 1;
                        }
                        value16 = value14;
                    }
                    void* value28 = value16;
                    if (value16->m0 == 0)
                    {
                        Object8* value19 = apArg1->m28;
                        if (apArg1->m28->m1 == 0)
                        {
                            Object8* value17 = apArg1->m28;
                            unsigned char result6 = HUDAmmoCounter_lambda_1a1f376f_operator_call(&apArg1->m28->m8);
                            value17->m0 = result6;
                            if (value17->m1 == 0)
                            {
                                value17->m1 = 1;
                            }
                            value19 = value17;
                        }
                        void* value27 = value19;
                        if (value19->m0 == 0)
                        {
                            Object9* value22 = apArg1->m30;
                            if (apArg1->m30->m1 == 0)
                            {
                                Object9* value20 = apArg1->m30;
                                unsigned char result7 = HUDAmmoCounter_lambda_464fb854_operator_call(&apArg1->m30->m8);
                                value20->m0 = result7;
                                if (value20->m1 == 0)
                                {
                                    value20->m1 = 1;
                                }
                                value22 = value20;
                            }
                            void* value26 = value22;
                            if (value22->m0 == 0)
                            {
                                Object10* value25 = apArg1->m38;
                                if (apArg1->m38->m1 == 0)
                                {
                                    Object10* value23 = apArg1->m38;
                                    unsigned char result8 = HUDAmmoCounter_lambda_2a04e074_operator_call(&apArg1->m38->m8);
                                    value23->m0 = result8;
                                    if (value23->m1 == 0)
                                    {
                                        value23->m1 = 1;
                                    }
                                    value25 = value23;
                                }
                                if (value25->m0 == 0)
                                {
                                    return false;
                                }
                                value26 = value25;
                            }
                            value27 = value26;
                        }
                        value28 = value27;
                    }
                    value29 = value28;
                }
                value30 = value29;
            }
            value31 = value30;
        }
        return true;
    }
    return false;
}
}   // namespace ns_HUDAmmoCounter_lambda_6f50c1c6_operator_call

// @f4 0x140a0fbf0  game/interface/hud/HUDAmmoCounter.cpp:110
namespace ns_HUDAmmoCounter_lambda_a675ec88_operator_call {
// HUDAmmoCounter_lambda_a675ec88_operator_call: computes a cached flag once (on first use) and returns it combined with a second check.
// src: reasoned (name unknown)

struct Source
{
	uint64_t unk00;  // 00
};
struct Target;

bool HUDAmmoCounter_lambda_d6ba5849_operator_call(Source* a_source);
bool HUDComponentBase_IsWidgetDisplayEnabled(Target* a_target);

struct CachedFlag
{
	bool     value;     // 00
	bool     computed;  // 01
	uint16_t unk02;     // 02
	uint32_t unk04;     // 04
	Source source;  // 08
};

struct Check
{
	CachedFlag* cache;   // 00
	Target*     target;  // 08

	bool HUDAmmoCounter_lambda_a675ec88_operator_call();
};

bool Check::HUDAmmoCounter_lambda_a675ec88_operator_call()
{
	CachedFlag* c = cache;
	if (!c->computed) {
		c->value = HUDAmmoCounter_lambda_d6ba5849_operator_call(&c->source);
		if (!c->computed) {
			c->computed = true;
		}
	}
	return c->value && HUDComponentBase_IsWidgetDisplayEnabled(target);
}
}   // namespace ns_HUDAmmoCounter_lambda_a675ec88_operator_call

// @f4 0x140a0fc60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDAmmoCounter_lambda_83e1562e_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDAmmoCounter_lambda_83e1562e_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDAmmoCounter_lambda_83e1562e_operator_call

// @f4 0x140a0fce0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDAmmoCounter_lambda_eb9a17ac_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDAmmoCounter_lambda_eb9a17ac_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDAmmoCounter_lambda_eb9a17ac_operator_call

// @f4 0x140a0fd70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDAmmoCounter_lambda_94639596_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HUDAmmoCounter_lambda_94639596_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_HUDAmmoCounter_lambda_94639596_operator_call

// @f4 0x140a0fdc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDAmmoCounter_lambda_94639596_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDAmmoCounter_lambda_94639596_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDAmmoCounter_lambda_94639596_helper_func_cdecl

// @f4 0x140a0fe40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDAmmoCounter_lambda_80f60251_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDAmmoCounter_lambda_80f60251_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDAmmoCounter_lambda_80f60251_operator_call

// @f4 0x140a0fe60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDAmmoCounter_lambda_80f60251_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDAmmoCounter_lambda_80f60251_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDAmmoCounter_lambda_80f60251_helper_func_cdecl

// @f4 0x140a10350  bscore/bstarrayalg.h:197
namespace ns_Find_HUDExplosiveAmmoCounterData_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_HUDExplosiveAmmoCounterData_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HUDExplosiveAmmoCounterData_ArrayEqualFunctor

// @f4 0x140a103a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HUDExplosiveAmmoCounterData {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_HUDExplosiveAmmoCounterData(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HUDExplosiveAmmoCounterData

// @f4 0x140a103f0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_PlayerAmmoCountEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_BSTValueRequestEvent_PlayerAmmoCountEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_PlayerAmmoCountEvent_ArrayEqualFunctor

// @f4 0x140a10440  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_PlayerAmmoCountEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_BSTValueRequestEvent_PlayerAmmoCountEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_PlayerAmmoCountEvent

// @f4 0x140a10490  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_PlayerCrosshairModeEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_BSTValueRequestEvent_PlayerCrosshairModeEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_PlayerCrosshairModeEvent_ArrayEqualFunctor

// @f4 0x140a104e0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_PlayerCrosshairModeEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_BSTValueRequestEvent_PlayerCrosshairModeEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_PlayerCrosshairModeEvent

// @f4 0x140a10530  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_PlayerSetWeaponStateEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_BSTValueRequestEvent_PlayerSetWeaponStateEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_PlayerSetWeaponStateEvent_ArrayEqualFunctor

// @f4 0x140a10580  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_PlayerSetWeaponStateEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_BSTValueRequestEvent_PlayerSetWeaponStateEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_PlayerSetWeaponStateEvent

// @f4 0x140a105d0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_PlayerWeaponReloadEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_BSTValueRequestEvent_PlayerWeaponReloadEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_PlayerWeaponReloadEvent_ArrayEqualFunctor

// @f4 0x140a10620  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_PlayerWeaponReloadEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_BSTValueRequestEvent_PlayerWeaponReloadEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_PlayerWeaponReloadEvent

// @f4 0x140a10670  bscore/bstarrayalg.h:197
namespace ns_Find_PlayerAmmoCountEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_PlayerAmmoCountEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerAmmoCountEvent_ArrayEqualFunctor

// @f4 0x140a106c0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PlayerAmmoCountEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_PlayerAmmoCountEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_PlayerAmmoCountEvent

// @f4 0x140a10710  bscore/bstarrayalg.h:197
namespace ns_Find_PlayerCrosshairModeEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_PlayerCrosshairModeEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCrosshairModeEvent_ArrayEqualFunctor

// @f4 0x140a10760  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PlayerCrosshairModeEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_PlayerCrosshairModeEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_PlayerCrosshairModeEvent

// @f4 0x140a107b0  bscore/bstarrayalg.h:197
namespace ns_Find_PlayerSetWeaponStateEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_PlayerSetWeaponStateEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerSetWeaponStateEvent_ArrayEqualFunctor

// @f4 0x140a10800  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PlayerSetWeaponStateEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_PlayerSetWeaponStateEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_PlayerSetWeaponStateEvent

// @f4 0x140a10850  bscore/bstarrayalg.h:197
namespace ns_Find_PlayerWeaponReloadEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_PlayerWeaponReloadEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerWeaponReloadEvent_ArrayEqualFunctor

// @f4 0x140a108a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PlayerWeaponReloadEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_PlayerWeaponReloadEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_PlayerWeaponReloadEvent

// @f4 0x140a108f0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_HUDExplosiveAmmoCounterData {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_HUDExplosiveAmmoCounterData_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_HUDExplosiveAmmoCounterData;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_HUDExplosiveAmmoCounterData(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData) {
        BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData = BSTGlobalEvent_EventSource_HUDExplosiveAmmoCounterData_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDExplosiveAmmoCounterData, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_HUDExplosiveAmmoCounterData

// @f4 0x140a10920  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_PlayerAmmoCountEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_PlayerAmmoCountEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerAmmoCountEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_PlayerAmmoCountEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent = BSTGlobalEvent_EventSource_ctor_PlayerAmmoCountEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerAmmoCountEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_PlayerAmmoCountEvent

// @f4 0x140a10950  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_PlayerCrosshairModeEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_PlayerCrosshairModeEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCrosshairModeEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_PlayerCrosshairModeEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent = BSTGlobalEvent_EventSource_ctor_PlayerCrosshairModeEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCrosshairModeEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_PlayerCrosshairModeEvent

// @f4 0x140a10980  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_PlayerSetWeaponStateEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_PlayerSetWeaponStateEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerSetWeaponStateEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_PlayerSetWeaponStateEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent = BSTGlobalEvent_EventSource_ctor_PlayerSetWeaponStateEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerSetWeaponStateEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_PlayerSetWeaponStateEvent

// @f4 0x140a109b0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_PlayerWeaponReloadEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_PlayerWeaponReloadEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerWeaponReloadEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_PlayerWeaponReloadEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent = BSTGlobalEvent_EventSource_ctor_PlayerWeaponReloadEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerWeaponReloadEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_PlayerWeaponReloadEvent

// @f4 0x140a109e0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_PlayerAmmoCountEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_PlayerAmmoCountEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerAmmoCountEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTGlobalEvent_PlayerAmmoCountEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent = BSTGlobalEvent_EventSource_PlayerAmmoCountEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerAmmoCountEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_PlayerAmmoCountEvent

// @f4 0x140a10a10  bscore/bstsingleton.h:186
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_PlayerCrosshairModeEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerCrosshairModeEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTGlobalEvent_PlayerCrosshairModeEvent(LazyArgument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent = BSTGlobalEvent_EventSource_PlayerCrosshairModeEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerCrosshairModeEvent, argument);
    }
}

// @f4 0x140a10a40  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_PlayerSetWeaponStateEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_PlayerSetWeaponStateEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerSetWeaponStateEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTGlobalEvent_PlayerSetWeaponStateEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent = BSTGlobalEvent_EventSource_PlayerSetWeaponStateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerSetWeaponStateEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_PlayerSetWeaponStateEvent

// @f4 0x140a10a70  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_PlayerWeaponReloadEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_PlayerWeaponReloadEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerWeaponReloadEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTGlobalEvent_PlayerWeaponReloadEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent = BSTGlobalEvent_EventSource_PlayerWeaponReloadEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerWeaponReloadEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_PlayerWeaponReloadEvent

// @f4 0x140a10aa0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_HUDExplosiveAmmoCounterData {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_HUDExplosiveAmmoCounterData_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_HUDExplosiveAmmoCounterData;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_HUDExplosiveAmmoCounterData(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData) {
        BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData = BSTGlobalEvent_EventSource_HUDExplosiveAmmoCounterData_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDExplosiveAmmoCounterData, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_HUDExplosiveAmmoCounterData

// @f4 0x140a10ad0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PlayerAmmoCountEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_PlayerAmmoCountEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerAmmoCountEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PlayerAmmoCountEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent = BSTGlobalEvent_EventSource_ctor_PlayerAmmoCountEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerAmmoCountEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PlayerAmmoCountEvent

// @f4 0x140a10b00  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PlayerCrosshairModeEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_PlayerCrosshairModeEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCrosshairModeEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PlayerCrosshairModeEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent = BSTGlobalEvent_EventSource_ctor_PlayerCrosshairModeEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCrosshairModeEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PlayerCrosshairModeEvent

// @f4 0x140a10b30  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PlayerSetWeaponStateEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_PlayerSetWeaponStateEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerSetWeaponStateEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PlayerSetWeaponStateEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent = BSTGlobalEvent_EventSource_ctor_PlayerSetWeaponStateEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerSetWeaponStateEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PlayerSetWeaponStateEvent

// @f4 0x140a10b60  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PlayerWeaponReloadEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_PlayerWeaponReloadEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerWeaponReloadEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PlayerWeaponReloadEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent = BSTGlobalEvent_EventSource_ctor_PlayerWeaponReloadEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerWeaponReloadEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PlayerWeaponReloadEvent

// @f4 0x140a10b90  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_PlayerAmmoCountEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_PlayerAmmoCountEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerAmmoCountEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_EventSource_PlayerAmmoCountEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent = BSTGlobalEvent_EventSource_PlayerAmmoCountEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerAmmoCountEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_PlayerAmmoCountEvent

// @f4 0x140a10bc0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_PlayerCrosshairModeEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_PlayerCrosshairModeEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerCrosshairModeEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_EventSource_PlayerCrosshairModeEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent = BSTGlobalEvent_EventSource_PlayerCrosshairModeEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerCrosshairModeEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_PlayerCrosshairModeEvent

// @f4 0x140a10bf0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_PlayerSetWeaponStateEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_PlayerSetWeaponStateEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerSetWeaponStateEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_EventSource_PlayerSetWeaponStateEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent = BSTGlobalEvent_EventSource_PlayerSetWeaponStateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerSetWeaponStateEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_PlayerSetWeaponStateEvent

// @f4 0x140a10c20  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_PlayerWeaponReloadEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_PlayerWeaponReloadEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerWeaponReloadEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_EventSource_PlayerWeaponReloadEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent = BSTGlobalEvent_EventSource_PlayerWeaponReloadEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerWeaponReloadEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_PlayerWeaponReloadEvent

// @f4 0x140a10c50  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HUDExplosiveAmmoCounterData_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_HUDExplosiveAmmoCounterData_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_HUDExplosiveAmmoCounterData_ArrayEqualFunctor

// @f4 0x140a10cb0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HUDExplosiveAmmoCounterData {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_HUDExplosiveAmmoCounterData(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_HUDExplosiveAmmoCounterData

// @f4 0x140a10d10  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_PlayerAmmoCountEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTValueRequestEvent_PlayerAmmoCountEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_PlayerAmmoCountEvent_ArrayEqualFunctor

// @f4 0x140a10d70  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_PlayerAmmoCountEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_PlayerAmmoCountEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_PlayerAmmoCountEvent

// @f4 0x140a10dd0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_PlayerCrosshairModeEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTValueRequestEvent_PlayerCrosshairModeEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_PlayerCrosshairModeEvent_ArrayEqualFunctor

// @f4 0x140a10e30  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_PlayerCrosshairModeEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_PlayerCrosshairModeEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_PlayerCrosshairModeEvent

// @f4 0x140a10e90  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_PlayerSetWeaponStateEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTValueRequestEvent_PlayerSetWeaponStateEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_PlayerSetWeaponStateEvent_ArrayEqualFunctor

// @f4 0x140a10ef0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_PlayerSetWeaponStateEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_PlayerSetWeaponStateEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_PlayerSetWeaponStateEvent

// @f4 0x140a10f50  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_PlayerWeaponReloadEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTValueRequestEvent_PlayerWeaponReloadEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_PlayerWeaponReloadEvent_ArrayEqualFunctor

// @f4 0x140a10fb0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_PlayerWeaponReloadEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_PlayerWeaponReloadEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_PlayerWeaponReloadEvent

// @f4 0x140a11010  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PlayerAmmoCountEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_PlayerAmmoCountEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_PlayerAmmoCountEvent_ArrayEqualFunctor

// @f4 0x140a11070  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PlayerAmmoCountEvent {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t Find(void* const& key) const
    {
        uint32_t position = UINT32_MAX;
        const uint32_t length = count;
        for (uint32_t index = 0; index < length; ++index)
        {
            if (position != UINT32_MAX)
                break;
            if (entries[index] == key)
                position = index;
        }
        return position;
    }

    bool IsInArray_BSTEventSink_PlayerAmmoCountEvent(void* const& key) const;
};

bool PointerArray::IsInArray_BSTEventSink_PlayerAmmoCountEvent(void* const& arValue) const
{
    return Find(arValue) != UINT32_MAX;
}
}   // namespace ns_IsInArray_BSTEventSink_PlayerAmmoCountEvent

// @f4 0x140a110d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PlayerCrosshairModeEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_PlayerCrosshairModeEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_PlayerCrosshairModeEvent_ArrayEqualFunctor

// @f4 0x140a11130  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PlayerCrosshairModeEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_PlayerCrosshairModeEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_PlayerCrosshairModeEvent

// @f4 0x140a11190  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PlayerSetWeaponStateEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_PlayerSetWeaponStateEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_PlayerSetWeaponStateEvent_ArrayEqualFunctor

// @f4 0x140a111f0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PlayerSetWeaponStateEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_PlayerSetWeaponStateEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_PlayerSetWeaponStateEvent

// @f4 0x140a11250  bscore/bstarrayalg.h:305
struct Form;

struct FormArray
{
    Form** entries;
    uint64_t capacity;
    uint32_t count;

    bool IsInArray_PlayerWeaponReloadEvent_ArrayEqualFunctor(Form* const& form) const;
};

bool FormArray::IsInArray_PlayerWeaponReloadEvent_ArrayEqualFunctor(Form* const& form) const
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = 0; index < count && found == UINT32_MAX; ++index)
    {
        if (entries[index] == form)
            found = index;
    }
    return found != UINT32_MAX;
}

// @f4 0x140a112b0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PlayerWeaponReloadEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_PlayerWeaponReloadEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_PlayerWeaponReloadEvent

// @f4 0x140a11310  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_PlayerAmmoCountEvent {
// 0x140a11310: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerAmmoCountEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" void* BSTGlobalEvent_EventSource_ctor_PlayerAmmoCountEvent(void*, void*);
extern "C" void BSTEventSource_BSTValueRequestEvent_PlayerAmmoCountEvent_Notify(void*, void*);

void BSTGlobalEvent_Notify_BSTValueRequestEvent_PlayerAmmoCountEvent(void* arEvent) {
    void* p = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent;
    if (!p) {
        p = BSTGlobalEvent_EventSource_ctor_PlayerAmmoCountEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerAmmoCountEvent, (char*)BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent = p;
    }
    BSTEventSource_BSTValueRequestEvent_PlayerAmmoCountEvent_Notify((char*)p + 0x10, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_PlayerAmmoCountEvent

// @f4 0x140a11360  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_PlayerCrosshairModeEvent {
// 0x140a11360: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCrosshairModeEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" void* BSTGlobalEvent_EventSource_ctor_PlayerCrosshairModeEvent(void*, void*);
extern "C" void BSTEventSource_BSTValueRequestEvent_PlayerCrosshairModeEvent_Notify(void*, void*);

void BSTGlobalEvent_Notify_BSTValueRequestEvent_PlayerCrosshairModeEvent(void* arEvent) {
    void* p = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent;
    if (!p) {
        p = BSTGlobalEvent_EventSource_ctor_PlayerCrosshairModeEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCrosshairModeEvent, (char*)BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent = p;
    }
    BSTEventSource_BSTValueRequestEvent_PlayerCrosshairModeEvent_Notify((char*)p + 0x10, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_PlayerCrosshairModeEvent

// @f4 0x140a113b0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_PlayerSetWeaponStateEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerSetWeaponStateEvent[];
Manager* BSTGlobalEvent_EventSource_ctor_PlayerSetWeaponStateEvent(void* storage, void* source);
void BSTEventSource_BSTValueRequestEvent_PlayerSetWeaponStateEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_PlayerSetWeaponStateEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_PlayerSetWeaponStateEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerSetWeaponStateEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent = manager;
    }
    BSTEventSource_BSTValueRequestEvent_PlayerSetWeaponStateEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_PlayerSetWeaponStateEvent

// @f4 0x140a11400  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_PlayerWeaponReloadEvent {
// 0x140a11400: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerWeaponReloadEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" void* BSTGlobalEvent_EventSource_ctor_PlayerWeaponReloadEvent(void*, void*);
extern "C" void BSTEventSource_BSTValueRequestEvent_PlayerWeaponReloadEvent_Notify(void*, void*);

void BSTGlobalEvent_Notify_BSTValueRequestEvent_PlayerWeaponReloadEvent(void* arEvent) {
    void* p = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent;
    if (!p) {
        p = BSTGlobalEvent_EventSource_ctor_PlayerWeaponReloadEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerWeaponReloadEvent, (char*)BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent = p;
    }
    BSTEventSource_BSTValueRequestEvent_PlayerWeaponReloadEvent_Notify((char*)p + 0x10, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_PlayerWeaponReloadEvent

// @f4 0x140a116d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_HUDExplosiveAmmoCounterData {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_HUDExplosiveAmmoCounterData(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_HUDExplosiveAmmoCounterData

// @f4 0x140a116f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_PlayerAmmoCountEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerAmmoCountEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerAmmoCountEvent

// @f4 0x140a11710  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_PlayerCrosshairModeEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_PlayerCrosshairModeEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_PlayerCrosshairModeEvent

// @f4 0x140a11730  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_PlayerSetWeaponStateEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_PlayerSetWeaponStateEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_PlayerSetWeaponStateEvent

// @f4 0x140a11750  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_PlayerWeaponReloadEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerWeaponReloadEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerWeaponReloadEvent

// @f4 0x140a11770  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_PlayerAmmoCountEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_PlayerAmmoCountEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerAmmoCountEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140a11790  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_PlayerCrosshairModeEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_PlayerCrosshairModeEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_PlayerCrosshairModeEvent

// @f4 0x140a117b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_PlayerSetWeaponStateEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_PlayerSetWeaponStateEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_PlayerSetWeaponStateEvent

// @f4 0x140a117d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_PlayerWeaponReloadEvent_BSTArrayHeapAllocator_ctor {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
};

struct ArrayHeader
{
    ArrayStorage storage;
    uint32_t count;
};

void BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
void BSTArrayBase_ctor(uint32_t* count);

ArrayHeader* BSTArray_BSTEventSink_PlayerWeaponReloadEvent_BSTArrayHeapAllocator_ctor(ArrayHeader* array)
{
    BSTArrayHeapAllocator_ctor(&array->storage);
    BSTArrayBase_ctor(&array->count);
    return array;
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerWeaponReloadEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140a11b40  bscore/bstevent.h:126
namespace ns_BSTEventSource_HUDExplosiveAmmoCounterData_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A11B40 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A11B40();
};

// Starts unlocked with empty lists.
LockedLists140A11B40::LockedLists140A11B40() : flag(false)
{
}
}   // namespace ns_BSTEventSource_HUDExplosiveAmmoCounterData_ctor

// @f4 0x140a11bb0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerAmmoCountEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A11BB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A11BB0();
};

// Starts unlocked with empty lists.
LockedLists140A11BB0::LockedLists140A11BB0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerAmmoCountEvent_ctor

// @f4 0x140a11c20  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerCrosshairModeEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A11C20 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A11C20();
};

// Starts unlocked with empty lists.
LockedLists140A11C20::LockedLists140A11C20() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerCrosshairModeEvent_ctor

// @f4 0x140a11c90  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerSetWeaponStateEvent_ctor {
struct ArrayStorage
{
    void* data;
    uint32_t capacity;
};

struct ArraySize
{
    uint32_t count;
};

struct WorkArray
{
    ArrayStorage storage;
    ArraySize size;
};

struct BSSpinLock
{
    uint32_t owner;
    volatile uint32_t depth;

    BSSpinLock() : owner(0), depth(0) {}
};

struct WorkQueues
{
    BSSpinLock lock;
    WorkArray pending;
    WorkArray running;
    WorkArray completed;
    bool stopped;

    WorkQueues();
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArraySize* BSTArrayBase_ctor(ArraySize* size);

inline void InitializeArray(WorkArray& array)
{
    BSTArrayHeapAllocator_ctor(&array.storage);
    BSTArrayBase_ctor(&array.size);
}

WorkQueues::WorkQueues()
{
    InitializeArray(pending);
    InitializeArray(running);
    InitializeArray(completed);
    stopped = false;
}

WorkQueues* BSTEventSource_BSTValueRequestEvent_PlayerSetWeaponStateEvent_ctor(WorkQueues* queues)
{
    queues->WorkQueues::WorkQueues();
    return queues;
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerSetWeaponStateEvent_ctor

// @f4 0x140a11d00  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerWeaponReloadEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
LocalBSTEventSource::LocalBSTEventSource() : notifying(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerWeaponReloadEvent_ctor

// @f4 0x140a11d70  bscore/bstevent.h:126
namespace ns_BSTEventSource_PlayerAmmoCountEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A11D70 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A11D70();
};

// Starts unlocked with empty lists.
LockedLists140A11D70::LockedLists140A11D70() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PlayerAmmoCountEvent_ctor

// @f4 0x140a11de0  bscore/bstevent.h:126
namespace ns_BSTEventSource_PlayerCrosshairModeEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A11DE0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A11DE0();
};

// Starts unlocked with empty lists.
LockedLists140A11DE0::LockedLists140A11DE0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PlayerCrosshairModeEvent_ctor

// @f4 0x140a11e50  bscore/bstevent.h:126
namespace ns_BSTEventSource_PlayerSetWeaponStateEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A11E50 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A11E50();
};

// Starts unlocked with empty lists.
LockedLists140A11E50::LockedLists140A11E50() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PlayerSetWeaponStateEvent_ctor

// @f4 0x140a11ec0  bscore/bstevent.h:126
namespace ns_BSTEventSource_PlayerWeaponReloadEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A11EC0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A11EC0();
};

// Starts unlocked with empty lists.
LockedLists140A11EC0::LockedLists140A11EC0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PlayerWeaponReloadEvent_ctor

// @f4 0x140a12410  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_PlayerAmmoCountEvent_ctor {
// vtable of BSTValueEventSink<PlayerAmmoCountEvent> (src: RTTI)
extern const void* const BSTValueEventSink_PlayerAmmoCountEvent_vftable[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot {
    const void* const* vtable;
    SinkVtableSlot() : vtable(BSTValueEventSink_PlayerAmmoCountEvent_vftable) {}
};

// BSTValueEventSink<PlayerAmmoCountEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_PlayerAmmoCountEvent {
public: // members
    BSTValueEventSink_PlayerAmmoCountEvent();

    SinkVtableSlot vtable;
    uint8_t value[8];
    SinkFlag hasValue;
    uint8_t pad11[3];
    SinkFlag pending;
    uint8_t pad15[3];
    SinkLock lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerAmmoCountEvent[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerAmmoCountEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
char* BSTGlobalEvent_EventSource_PlayerAmmoCountEvent_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_PlayerAmmoCountEvent(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_PlayerAmmoCountEvent_RegisterSink(void* source, BSTValueEventSink_PlayerAmmoCountEvent* sink);
void BSTEventSource_BSTValueRequestEvent_PlayerAmmoCountEvent_Notify(void* source, BSTValueEventSink_PlayerAmmoCountEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<PlayerAmmoCountEvent> (registers with the value event source)
BSTValueEventSink_PlayerAmmoCountEvent::BSTValueEventSink_PlayerAmmoCountEvent()
{
    char* source = BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent;
    if (!source) {
        source = BSTGlobalEvent_EventSource_PlayerAmmoCountEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerAmmoCountEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent = source;
    }
    BSTEventSource_PlayerAmmoCountEvent_RegisterSink(source + 0x10, this);
    BSTValueEventSink_PlayerAmmoCountEvent* self = this;
    char* requests = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_PlayerAmmoCountEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerAmmoCountEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent = requests;
    }
    BSTEventSource_BSTValueRequestEvent_PlayerAmmoCountEvent_Notify(requests + 0x10, &self);
}
}   // namespace ns_BSTValueEventSink_PlayerAmmoCountEvent_ctor

// @f4 0x140a124c0  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_PlayerCrosshairModeEvent_ctor {
// Value event for the player crosshair mode.  src: RTTI
class PlayerCrosshairModeEvent {
public:
    int mode;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and whether it is set.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false) {}

    T value;
    bool hasValue;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    bool requested;
    ValueLock lock;
};

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerCrosshairModeEvent[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCrosshairModeEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_PlayerCrosshairModeEvent_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_PlayerCrosshairModeEvent(void* buffer, void* manager);
void BSTEventSource_PlayerCrosshairModeEvent_RegisterSink(void* source, BSTEventSink<PlayerCrosshairModeEvent>* sink);
void BSTEventSource_BSTValueRequestEvent_PlayerCrosshairModeEvent_Notify(void* source, BSTValueRequestEvent<PlayerCrosshairModeEvent>* event);

template <>
BSTValueEventSink<PlayerCrosshairModeEvent>::BSTValueEventSink() : requested(false)
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_PlayerCrosshairModeEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerCrosshairModeEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent = holder;
    }
    BSTEventSource_PlayerCrosshairModeEvent_RegisterSink(holder->source, this);

    BSTValueRequestEvent<PlayerCrosshairModeEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_PlayerCrosshairModeEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCrosshairModeEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_PlayerCrosshairModeEvent_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_PlayerCrosshairModeEvent_ctor

// @f4 0x140a12570  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_PlayerSetWeaponStateEvent_ctor {
// Value event PlayerSetWeaponStateEvent.  src: RTTI
class PlayerSetWeaponStateEvent {
public:
    int value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and whether it is set.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false) {}

    T value;
    bool hasValue;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    bool requested;
    ValueLock lock;
};

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerSetWeaponStateEvent[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerSetWeaponStateEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_PlayerSetWeaponStateEvent_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_PlayerSetWeaponStateEvent(void* buffer, void* manager);
void BSTEventSource_PlayerSetWeaponStateEvent_RegisterSink(void* source, BSTEventSink<PlayerSetWeaponStateEvent>* sink);
void BSTEventSource_BSTValueRequestEvent_PlayerSetWeaponStateEvent_Notify(void* source, BSTValueRequestEvent<PlayerSetWeaponStateEvent>* event);

template <>
BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTValueEventSink() : requested(false)
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_PlayerSetWeaponStateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerSetWeaponStateEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent = holder;
    }
    BSTEventSource_PlayerSetWeaponStateEvent_RegisterSink(holder->source, this);

    BSTValueRequestEvent<PlayerSetWeaponStateEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_PlayerSetWeaponStateEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerSetWeaponStateEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_PlayerSetWeaponStateEvent_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_PlayerSetWeaponStateEvent_ctor

// @f4 0x140a12620  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_PlayerWeaponReloadEvent_ctor {
// Value event PlayerWeaponReloadEvent.  src: RTTI
class PlayerWeaponReloadEvent {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerWeaponReloadEvent[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerWeaponReloadEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_PlayerWeaponReloadEvent_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_PlayerWeaponReloadEvent(void* buffer, void* manager);
void BSTEventSource_PlayerWeaponReloadEvent_RegisterSink(void* source, BSTEventSink<PlayerWeaponReloadEvent>* sink);
void BSTEventSource_BSTValueRequestEvent_PlayerWeaponReloadEvent_Notify(void* source, BSTValueRequestEvent<PlayerWeaponReloadEvent>* event);

template <>
BSTValueEventSink<PlayerWeaponReloadEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_PlayerWeaponReloadEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerWeaponReloadEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent = holder;
    }
    BSTEventSource_PlayerWeaponReloadEvent_RegisterSink(holder->source, this);

    BSTValueRequestEvent<PlayerWeaponReloadEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_PlayerWeaponReloadEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerWeaponReloadEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_PlayerWeaponReloadEvent_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_PlayerWeaponReloadEvent_ctor

// @f4 0x140a12e50  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_HUDExplosiveAmmoCounterData {
struct BSTEventSinkHUDExplosiveAmmoCounterData;  // BSTEventSink<HUDExplosiveAmmoCounterData>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDExplosiveAmmoCounterDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_HUDExplosiveAmmoCounterData();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDExplosiveAmmoCounterDataPtrArray::BSTArray_dtor_HUDExplosiveAmmoCounterData()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_HUDExplosiveAmmoCounterData

// @f4 0x140a12e90  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_PlayerAmmoCountEvent {
struct BSTEventSinkBSTValueRequestEventPlayerAmmoCountEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerAmmoCountEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerAmmoCountEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPlayerAmmoCountEventPtrArray::BSTArray_dtor_PlayerAmmoCountEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerAmmoCountEvent

// @f4 0x140a12ed0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_PlayerCrosshairModeEvent {
struct BSTEventSinkBSTValueRequestEventPlayerCrosshairModeEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerCrosshairModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_PlayerCrosshairModeEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPlayerCrosshairModeEventPtrArray::BSTArray_dtor_BSTValueRequestEvent_PlayerCrosshairModeEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_PlayerCrosshairModeEvent

// @f4 0x140a12f10  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_PlayerSetWeaponStateEvent {
struct BSTEventSinkBSTValueRequestEventPlayerSetWeaponStateEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerSetWeaponStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_PlayerSetWeaponStateEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPlayerSetWeaponStateEventPtrArray::BSTArray_dtor_BSTValueRequestEvent_PlayerSetWeaponStateEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_PlayerSetWeaponStateEvent

// @f4 0x140a12f50  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_PlayerWeaponReloadEvent {
struct BSTEventSinkBSTValueRequestEventPlayerWeaponReloadEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerWeaponReloadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerWeaponReloadEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPlayerWeaponReloadEventPtrArray::BSTArray_dtor_PlayerWeaponReloadEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerWeaponReloadEvent

// @f4 0x140a12f90  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_PlayerAmmoCountEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkPlayerAmmoCountEvent;  // BSTEventSink<PlayerAmmoCountEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerAmmoCountEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAmmoCountEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_PlayerAmmoCountEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerAmmoCountEventPtrArray::BSTArray_BSTEventSink_PlayerAmmoCountEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerAmmoCountEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140a12fd0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_PlayerCrosshairModeEvent {
struct BSTEventSinkPlayerCrosshairModeEvent;  // BSTEventSink<PlayerCrosshairModeEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerCrosshairModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCrosshairModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_PlayerCrosshairModeEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerCrosshairModeEventPtrArray::BSTArray_dtor_BSTEventSink_PlayerCrosshairModeEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_PlayerCrosshairModeEvent

// @f4 0x140a13010  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_PlayerSetWeaponStateEvent {
struct BSTEventSinkPlayerSetWeaponStateEvent;  // BSTEventSink<PlayerSetWeaponStateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerSetWeaponStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerSetWeaponStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_PlayerSetWeaponStateEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerSetWeaponStateEventPtrArray::BSTArray_dtor_BSTEventSink_PlayerSetWeaponStateEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_PlayerSetWeaponStateEvent

// @f4 0x140a13050  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_PlayerWeaponReloadEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkPlayerWeaponReloadEvent;  // BSTEventSink<PlayerWeaponReloadEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerWeaponReloadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerWeaponReloadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_PlayerWeaponReloadEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerWeaponReloadEventPtrArray::BSTArray_BSTEventSink_PlayerWeaponReloadEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerWeaponReloadEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140a13330
namespace ns_BSTEventSource_HUDExplosiveAmmoCounterData_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_HUDExplosiveAmmoCounterData_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_HUDExplosiveAmmoCounterData_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_HUDExplosiveAmmoCounterData_dtor

// @f4 0x140a133d0
namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerAmmoCountEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_BSTValueRequestEvent_PlayerAmmoCountEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_BSTValueRequestEvent_PlayerAmmoCountEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerAmmoCountEvent_dtor

// @f4 0x140a13470
namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerCrosshairModeEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_BSTValueRequestEvent_PlayerCrosshairModeEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_BSTValueRequestEvent_PlayerCrosshairModeEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerCrosshairModeEvent_dtor

// @f4 0x140a13510
namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerSetWeaponStateEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_BSTValueRequestEvent_PlayerSetWeaponStateEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_BSTValueRequestEvent_PlayerSetWeaponStateEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerSetWeaponStateEvent_dtor

// @f4 0x140a135b0
namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerWeaponReloadEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_BSTValueRequestEvent_PlayerWeaponReloadEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_BSTValueRequestEvent_PlayerWeaponReloadEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerWeaponReloadEvent_dtor

// @f4 0x140a13650
namespace ns_BSTEventSource_PlayerAmmoCountEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_PlayerAmmoCountEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_PlayerAmmoCountEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_PlayerAmmoCountEvent_dtor

// @f4 0x140a136f0
namespace ns_BSTEventSource_PlayerCrosshairModeEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_PlayerCrosshairModeEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_PlayerCrosshairModeEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_PlayerCrosshairModeEvent_dtor

// @f4 0x140a13790
namespace ns_BSTEventSource_PlayerSetWeaponStateEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_PlayerSetWeaponStateEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_PlayerSetWeaponStateEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_PlayerSetWeaponStateEvent_dtor

// @f4 0x140a13830
namespace ns_BSTEventSource_PlayerWeaponReloadEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_PlayerWeaponReloadEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_PlayerWeaponReloadEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_PlayerWeaponReloadEvent_dtor

// @f4 0x140a13b20  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_PlayerAmmoCountEvent_dtor {

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (PlayerAmmoCountEvent): the event, seen only as its 0x8 bytes.
class PlayerAmmoCountEvent {
public:
    char unk[0x8];
};

struct LazyResult;
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent;  // the event's value source (declared as elsewhere in this unit)

void BSTEventSource_PlayerAmmoCountEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// src: reasoned name. Forgets a sink's kept value as it goes out of scope.
struct KeptValueForget {
    ~KeptValueForget()
    {
        if (*present) {
            *present = false;
        }
    }

    bool* present;
};

// Takes the sink off the value source; the kept value is forgotten last.
template <>
inline BSTValueEventSink<PlayerAmmoCountEvent>::~BSTValueEventSink()
{
    KeptValueForget forget = { &hasValue };
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent) {
        BSTEventSource_PlayerAmmoCountEvent_UnregisterSink(reinterpret_cast<BSTValueEventSourceSingleton<PlayerAmmoCountEvent>*>(BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent)->eventSource, this);
    }
}

// src: RTTI (BSTValueEventSink<PlayerAmmoCountEvent>'s destructor, written out as a free function).
void BSTValueEventSink_PlayerAmmoCountEvent_dtor(BSTValueEventSink<PlayerAmmoCountEvent>* sink)
{
    sink->BSTValueEventSink<PlayerAmmoCountEvent>::~BSTValueEventSink();
}
}   // namespace ns_BSTValueEventSink_PlayerAmmoCountEvent_dtor

// @f4 0x140a13b70  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_PlayerCrosshairModeEvent_dtor {
// BSTValueEventSink<PlayerCrosshairModeEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_PlayerCrosshairModeEvent {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<PlayerCrosshairModeEvent> and of its base BSTEventSink<PlayerCrosshairModeEvent> (src: RTTI)
extern const void* const BSTValueEventSink_PlayerCrosshairModeEvent_vftable[];
extern const void* const BSTEventSink_PlayerCrosshairModeEvent_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent;
// BSTEventSource<PlayerCrosshairModeEvent>::UnregisterSink
void BSTEventSource_PlayerCrosshairModeEvent_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<PlayerCrosshairModeEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_PlayerCrosshairModeEvent(BSTValueEventSink_PlayerCrosshairModeEvent* sink)
{
    sink->vtable = BSTValueEventSink_PlayerCrosshairModeEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent) {
        BSTEventSource_PlayerCrosshairModeEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_PlayerCrosshairModeEvent_vftable;
}
}   // namespace ns_BSTValueEventSink_PlayerCrosshairModeEvent_dtor

// @f4 0x140a13bc0  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_PlayerSetWeaponStateEvent_dtor {
// BSTValueEventSink<PlayerSetWeaponStateEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_PlayerSetWeaponStateEvent {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<PlayerSetWeaponStateEvent> and of its base BSTEventSink<PlayerSetWeaponStateEvent> (src: RTTI)
extern const void* const BSTValueEventSink_PlayerSetWeaponStateEvent_vftable[];
extern const void* const BSTEventSink_PlayerSetWeaponStateEvent_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent;
// BSTEventSource<PlayerSetWeaponStateEvent>::UnregisterSink
void BSTEventSource_PlayerSetWeaponStateEvent_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<PlayerSetWeaponStateEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_PlayerSetWeaponStateEvent(BSTValueEventSink_PlayerSetWeaponStateEvent* sink)
{
    sink->vtable = BSTValueEventSink_PlayerSetWeaponStateEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent) {
        BSTEventSource_PlayerSetWeaponStateEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_PlayerSetWeaponStateEvent_vftable;
}
}   // namespace ns_BSTValueEventSink_PlayerSetWeaponStateEvent_dtor

// @f4 0x140a13c10  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_PlayerWeaponReloadEvent_dtor {
// BSTValueEventSink<PlayerWeaponReloadEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_PlayerWeaponReloadEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<PlayerWeaponReloadEvent> and of its base BSTEventSink<PlayerWeaponReloadEvent> (src: RTTI)
extern const void* const BSTValueEventSink_PlayerWeaponReloadEvent_vftable[];
extern const void* const BSTEventSink_PlayerWeaponReloadEvent_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent;
// BSTEventSource<PlayerWeaponReloadEvent>::UnregisterSink
void BSTEventSource_PlayerWeaponReloadEvent_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<PlayerWeaponReloadEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_PlayerWeaponReloadEvent(BSTValueEventSink_PlayerWeaponReloadEvent* sink)
{
    sink->vtable = BSTValueEventSink_PlayerWeaponReloadEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent) {
        BSTEventSource_PlayerWeaponReloadEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_PlayerWeaponReloadEvent_vftable;
}
}   // namespace ns_BSTValueEventSink_PlayerWeaponReloadEvent_dtor

// @f4 0x140a13c60
namespace ns_BSTGlobalEvent_EventSource_HUDExplosiveAmmoCounterData_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_HUDExplosiveAmmoCounterData_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_HUDExplosiveAmmoCounterData_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_HUDExplosiveAmmoCounterData_dtor()
{
    BSTEventSource_HUDExplosiveAmmoCounterData_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDExplosiveAmmoCounterData_dtor

// @f4 0x140a13c90
namespace ns_BSTGlobalEvent_EventSource_dtor_PlayerAmmoCountEvent {
void BSTEventSource_BSTValueRequestEvent_PlayerAmmoCountEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent;

void BSTGlobalEvent_EventSource_dtor_PlayerAmmoCountEvent(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_PlayerAmmoCountEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_PlayerAmmoCountEvent

// @f4 0x140a13cc0
namespace ns_BSTGlobalEvent_EventSource_dtor_PlayerCrosshairModeEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_PlayerCrosshairModeEvent();
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_PlayerCrosshairModeEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_dtor_PlayerCrosshairModeEvent()
{
    BSTEventSource_BSTValueRequestEvent_PlayerCrosshairModeEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_PlayerCrosshairModeEvent

// @f4 0x140a13cf0
void BSTEventSource_BSTValueRequestEvent_PlayerSetWeaponStateEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent;

void BSTGlobalEvent_EventSource_dtor_PlayerSetWeaponStateEvent(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_PlayerSetWeaponStateEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent = nullptr;
}

// @f4 0x140a13d20
namespace ns_BSTGlobalEvent_EventSource_dtor_PlayerWeaponReloadEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_PlayerWeaponReloadEvent();
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_PlayerWeaponReloadEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_dtor_PlayerWeaponReloadEvent()
{
    BSTEventSource_BSTValueRequestEvent_PlayerWeaponReloadEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_PlayerWeaponReloadEvent

// @f4 0x140a13d50
namespace ns_BSTGlobalEvent_EventSource_PlayerAmmoCountEvent_dtor {
void BSTEventSource_PlayerAmmoCountEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent;

void BSTGlobalEvent_EventSource_PlayerAmmoCountEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_PlayerAmmoCountEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerAmmoCountEvent_dtor

// @f4 0x140a13d80
namespace ns_BSTGlobalEvent_EventSource_PlayerCrosshairModeEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_PlayerCrosshairModeEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_PlayerCrosshairModeEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_PlayerCrosshairModeEvent_dtor()
{
    BSTEventSource_PlayerCrosshairModeEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerCrosshairModeEvent_dtor

// @f4 0x140a13db0
namespace ns_BSTGlobalEvent_EventSource_PlayerSetWeaponStateEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_PlayerSetWeaponStateEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_PlayerSetWeaponStateEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_PlayerSetWeaponStateEvent_dtor()
{
    BSTEventSource_PlayerSetWeaponStateEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerSetWeaponStateEvent_dtor

// @f4 0x140a13de0
namespace ns_BSTGlobalEvent_EventSource_PlayerWeaponReloadEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_PlayerWeaponReloadEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_PlayerWeaponReloadEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_PlayerWeaponReloadEvent_dtor()
{
    BSTEventSource_PlayerWeaponReloadEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerWeaponReloadEvent_dtor

// @f4 0x140a13e60
namespace ns_HUDAmmoCounter_dtor {
struct HUDAmmoCounter;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

static inline void ClearOptional(unsigned char* a_flag)
{
    if (*a_flag != 0)
    {
        *a_flag = 0;
    }
}

struct HUDAmmoCounter
{
    uint8_t pad0[0xf8];
    unsigned char mf8;
    uint8_t padf9[0x4f];
    unsigned char m148;
    uint8_t pad149[0x53];
    unsigned char CurrentClipCount_hasValue;
    uint8_t pad19d[0x7];
    unsigned char CurrentReserveCount_hasValue;
    uint8_t pad1a5[0x7];
    unsigned char CurrentCrosshairMode_hasValue;
    uint8_t pad1ad[0x7];
    unsigned char CurrentWeaponState_hasValue;
    uint8_t pad1b5[0x3];
    void* m1b8;
    uint8_t pad1c0[0x8];
    unsigned char NextAmmoCount_EventDataStruct_OptionalValue_hasValue;
    uint8_t pad1c9[0xf];
    void* m1d8;
    uint8_t pad1e0[0x1];
    unsigned char PlayerReloadedEvent_EventDataStruct_OptionalValue_hasValue;
    uint8_t pad1e2[0xe];
    void* m1f0;
    uint8_t pad1f8[0x4];
    unsigned char CrosshairModeEvent_EventDataStruct_OptionalValue_hasValue;
    uint8_t pad1fd[0x13];
    void* m210;
    uint8_t pad218[0x4];
    unsigned char WeaponStateEvent_EventDataStruct_OptionalValue_hasValue;
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object5
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

extern Object2* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent;
extern Object3* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent;
extern Object4* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent;
extern Object5* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent;
extern unsigned char BSTEventSink_PlayerAmmoCountEvent_vftable[];
extern unsigned char BSTValueEventSink_PlayerAmmoCountEvent_vftable[];
extern unsigned char BSTEventSink_PlayerWeaponReloadEvent_vftable[];
extern unsigned char BSTValueEventSink_PlayerWeaponReloadEvent_vftable[];
extern unsigned char BSTEventSink_PlayerCrosshairModeEvent_vftable[];
extern unsigned char BSTValueEventSink_PlayerCrosshairModeEvent_vftable[];
extern unsigned char BSTEventSink_PlayerSetWeaponStateEvent_vftable[];
extern unsigned char BSTValueEventSink_PlayerSetWeaponStateEvent_vftable[];
void HUDComponentBase_dtor(void*);
void* BSTEventSource_PlayerAmmoCountEvent_UnregisterSink(void*, void*);
void* BSTEventSource_PlayerCrosshairModeEvent_UnregisterSink(void*, void*);
void* BSTEventSource_PlayerSetWeaponStateEvent_UnregisterSink(void*, void*);
void* BSTEventSource_PlayerWeaponReloadEvent_UnregisterSink(void*, void*);
void* BSGFxDisplayObject_dtor(void*);

void HUDAmmoCounter_dtor(HUDAmmoCounter* apThis)
{
    apThis->m210 = BSTValueEventSink_PlayerSetWeaponStateEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent != 0)
    {
        BSTEventSource_PlayerSetWeaponStateEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent->m10, &apThis->m210);
    }
    if (apThis->WeaponStateEvent_EventDataStruct_OptionalValue_hasValue != 0)
    {
        apThis->WeaponStateEvent_EventDataStruct_OptionalValue_hasValue = 0;
    }
    apThis->m210 = BSTEventSink_PlayerSetWeaponStateEvent_vftable;
    apThis->m1f0 = BSTValueEventSink_PlayerCrosshairModeEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent != 0)
    {
        BSTEventSource_PlayerCrosshairModeEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent->m10, &apThis->m1f0);
    }
    if (apThis->CrosshairModeEvent_EventDataStruct_OptionalValue_hasValue != 0)
    {
        apThis->CrosshairModeEvent_EventDataStruct_OptionalValue_hasValue = 0;
    }
    apThis->m1f0 = BSTEventSink_PlayerCrosshairModeEvent_vftable;
    apThis->m1d8 = BSTValueEventSink_PlayerWeaponReloadEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent != 0)
    {
        BSTEventSource_PlayerWeaponReloadEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent->m10, &apThis->m1d8);
    }
    if (apThis->PlayerReloadedEvent_EventDataStruct_OptionalValue_hasValue != 0)
    {
        apThis->PlayerReloadedEvent_EventDataStruct_OptionalValue_hasValue = 0;
    }
    apThis->m1d8 = BSTEventSink_PlayerWeaponReloadEvent_vftable;
    apThis->m1b8 = BSTValueEventSink_PlayerAmmoCountEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent != 0)
    {
        BSTEventSource_PlayerAmmoCountEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent->m10, &apThis->m1b8);
    }
    if (apThis->NextAmmoCount_EventDataStruct_OptionalValue_hasValue != 0)
    {
        apThis->NextAmmoCount_EventDataStruct_OptionalValue_hasValue = 0;
    }
    apThis->m1b8 = BSTEventSink_PlayerAmmoCountEvent_vftable;
    ClearOptional(&apThis->CurrentWeaponState_hasValue);
    ClearOptional(&apThis->CurrentCrosshairMode_hasValue);
    ClearOptional(&apThis->CurrentReserveCount_hasValue);
    ClearOptional(&apThis->CurrentClipCount_hasValue);
    BSGFxDisplayObject_dtor(&apThis->m148);
    BSGFxDisplayObject_dtor(&apThis->mf8);
    HUDComponentBase_dtor(apThis);
}
}   // namespace ns_HUDAmmoCounter_dtor

// @f4 0x140a14360  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_03cacf6b_operator_call {
// Bethesda's optional value: the value storage and a flag. Assigning to an
// empty one constructs the value in place, otherwise it assigns.
template <class T>
struct BSTOptional
{
    T value;
    bool hasValue;

    BSTOptional& operator=(const T& a_value)
    {
        if (hasValue)
            value = a_value;
        else
        {
            ::new (&value) T(a_value);
            hasValue = true;
        }
        return *this;
    }
};

struct Pair
{
    uint32_t lo;
    uint32_t hi;
};

const Pair& BSTCachedCalculation_lambda_31be82fb_operator_call(void* source);

struct InnerCalc
{
    BSTOptional<Pair> cache;
    void* source;

    const Pair& operator()()
    {
        if (!cache.hasValue)
            cache = BSTCachedCalculation_lambda_31be82fb_operator_call(source);
        return cache.value;
    }
};

struct OuterCalc
{
    BSTOptional<uint32_t> cache;
    InnerCalc* inner;

    uint32_t& BSTCachedCalculation_lambda_03cacf6b_operator_call();
};

// BSTCachedCalculation<lambda>::operator(): computes the value once through the
// captured inner calculation, stores it and marks the cache valid.
uint32_t& OuterCalc::BSTCachedCalculation_lambda_03cacf6b_operator_call()
{
    if (!cache.hasValue)
    {
        cache.value = (*inner)().hi;
        if (!cache.hasValue)
            cache.hasValue = true;
    }
    return cache.value;
}
}   // namespace ns_BSTCachedCalculation_lambda_03cacf6b_operator_call

// @f4 0x140a143c0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_1450c01c_operator_call {
extern "C" void* BSTCachedCalculation_lambda_31be82fb_operator_call(void* self);

struct BSTCachedCalculation_lambda_1450c01c_operator_call_Struct {
    void* unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    void* unk10;
};

extern "C" BSTCachedCalculation_lambda_1450c01c_operator_call_Struct* BSTCachedCalculation_lambda_1450c01c_operator_call(BSTCachedCalculation_lambda_1450c01c_operator_call_Struct* self)
{
    if (self->unk08 == 0) {
        void* result = BSTCachedCalculation_lambda_31be82fb_operator_call(self->unk10);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        self->unk00 = *reinterpret_cast<void**>(result);
        if (self->unk08 == 0) {
            self->unk08 = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_1450c01c_operator_call

// @f4 0x140a14400  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_1a1f376f_operator_call {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t HUDAmmoCounter_lambda_1a1f376f_operator_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedByte* BSTCachedCalculation_lambda_1a1f376f_operator_call(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDAmmoCounter_lambda_1a1f376f_operator_call(&cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_1a1f376f_operator_call

// @f4 0x140a14440  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_1c90b0f7_operator_call {
// src: reasoned name. The record the lookup returns; its byte at +4 is cached.
struct CachedByteSourceRecord {
    uint32_t unk00;  // 00
    uint8_t value;   // 04
};

class CachedByteKey;

CachedByteSourceRecord* BSTCachedCalculation_lambda_4010ab3c_operator_call(CachedByteKey* key);  // the record for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByte {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByte(LookupCachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByte* BSTCachedCalculation_lambda_1c90b0f7_operator_call(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, BSTCachedCalculation_lambda_4010ab3c_operator_call(cache->key)->value);
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_1c90b0f7_operator_call

// @f4 0x140a14480  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_2a04e074_operator_call {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t HUDAmmoCounter_lambda_2a04e074_operator_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedByte* BSTCachedCalculation_lambda_2a04e074_operator_call(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDAmmoCounter_lambda_2a04e074_operator_call(&cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_2a04e074_operator_call

// @f4 0x140a147d0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_452f7903_operator_call {
// src: reasoned name. The record the lookup returns; its byte at +0x4 is cached.
struct CachedByteSourceRecord4 {
    char unk00[0x4];
    uint8_t value;   // 4
};

class CachedByteKey;

CachedByteSourceRecord4* BSTCachedCalculation_lambda_2e96cedd_operator_call(CachedByteKey* key);  // the record for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByte {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByte(LookupCachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByte* BSTCachedCalculation_lambda_452f7903_operator_call(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, BSTCachedCalculation_lambda_2e96cedd_operator_call(cache->key)->value);
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_452f7903_operator_call

// @f4 0x140a14810  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_464fb854_operator_call {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t HUDAmmoCounter_lambda_464fb854_operator_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedByte* BSTCachedCalculation_lambda_464fb854_operator_call(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDAmmoCounter_lambda_464fb854_operator_call(&cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_464fb854_operator_call

// @f4 0x140a14850  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_6c63619a_operator_call {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t HUDAmmoCounter_lambda_6c63619a_operator_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedByte* BSTCachedCalculation_lambda_6c63619a_operator_call(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDAmmoCounter_lambda_6c63619a_operator_call(&cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_6c63619a_operator_call

// @f4 0x140a14890  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_6ea7338b_operator_call {
// src: reasoned name. The record the lookup returns; its byte at +0x8 is cached.
struct CachedByteSourceRecord8 {
    char unk00[0x8];
    uint8_t value;   // 8
};

class CachedByteKey;

CachedByteSourceRecord8* BSTCachedCalculation_lambda_31be82fb_operator_call(CachedByteKey* key);  // the record for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByte {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByte(LookupCachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByte* BSTCachedCalculation_lambda_6ea7338b_operator_call(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, BSTCachedCalculation_lambda_31be82fb_operator_call(cache->key)->value);
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_6ea7338b_operator_call

// @f4 0x140a148d0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_6f50c1c6_operator_call {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t HUDAmmoCounter_lambda_6f50c1c6_operator_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedByte* BSTCachedCalculation_lambda_6f50c1c6_operator_call(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDAmmoCounter_lambda_6f50c1c6_operator_call(&cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_6f50c1c6_operator_call

// @f4 0x140a14910  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_75014462_operator_call {
class LazySource;

uint32_t* BSTCachedCalculation_lambda_2e96cedd_operator_call(LazySource* source);  // the value slot for the source

// src: reasoned name. A 32-bit value read on first use through the source held at +8.
struct LazyDerefWord {
    uint32_t value;        // 00
    bool present;          // 04
    char unk05[3];
    LazySource* source;    // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyDerefWord* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns its value.
inline uint32_t GetCached(LazyDerefWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, *BSTCachedCalculation_lambda_2e96cedd_operator_call(cache->source));
    }
    return cache->value;
}

// src: reasoned name. A bool computed on first use from the inner cache held at +8.
struct LazyTestOver_W {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    LazyDerefWord* inner;        // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyTestOver_W* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Whether the inner value is between 1 and 6, computed
// the first time; returns the cache.
LazyTestOver_W* BSTCachedCalculation_lambda_75014462_operator_call(LazyTestOver_W* test)
{
    if (!test->present) {
        LazyDerefWord* cache = test->inner;
        AssignCached(test, GetCached(cache) - 1 <= 5);
    }
    return test;
}
}   // namespace ns_BSTCachedCalculation_lambda_75014462_operator_call

// @f4 0x140a14980  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_789b706f_operator_call {
class LazySource;

uint32_t* BSTCachedCalculation_lambda_4010ab3c_operator_call(LazySource* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_u32_4_ptr8 {
    uint32_t value;  // 00
    bool present;  // 4
    char unk5[0x3];
    LazySource* source;  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_u32_4_ptr8* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyValue_u32_4_ptr8* BSTCachedCalculation_lambda_789b706f_operator_call(LazyValue_u32_4_ptr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, *BSTCachedCalculation_lambda_4010ab3c_operator_call(cache->source));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_789b706f_operator_call

// @f4 0x140a14a00  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_863e09c6_operator_call {
class LazySource;

uint32_t* BSTCachedCalculation_lambda_2e96cedd_operator_call(LazySource* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_u32_4_ptr8 {
    uint32_t value;  // 00
    bool present;  // 4
    char unk5[0x3];
    LazySource* source;  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_u32_4_ptr8* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyValue_u32_4_ptr8* BSTCachedCalculation_lambda_863e09c6_operator_call(LazyValue_u32_4_ptr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, *BSTCachedCalculation_lambda_2e96cedd_operator_call(cache->source));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_863e09c6_operator_call

// @f4 0x140a14a40  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_8a64afcb_operator_call {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint32_t HUDAmmoCounter_lambda_8a64afcb_operator_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedWord {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedWord* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedWord* BSTCachedCalculation_lambda_8a64afcb_operator_call(CachedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDAmmoCounter_lambda_8a64afcb_operator_call(&cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_8a64afcb_operator_call

// @f4 0x140a14a80  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_a675ec88_operator_call {

struct InnerLambda;
extern "C" bool HUDAmmoCounter_lambda_d6ba5849_operator_call(InnerLambda* self);

struct InnerLambda {
    void* capture;
    bool operator()() {
        return HUDAmmoCounter_lambda_d6ba5849_operator_call(this);
    }
};

template <typename Fn>
class BSTCachedCalculation {
public:
    bool value;
    bool bCalculated;
    Fn fn;

    bool& operator()() {
        if (!bCalculated) {
            value = fn();
            if (!bCalculated) {
                bCalculated = true;
            }
        }
        return value;
    }
};

struct OuterLambda {
    BSTCachedCalculation<InnerLambda>* inner;
    const HUDComponentBase* hud;

    bool operator()() {
        if ((*inner)() && hud->IsWidgetDisplayEnabled()) {
            return true;
        }
        return false;
    }
};

// src: PC_PDB_2019 0x140a14a80
template bool& BSTCachedCalculation<OuterLambda>::operator()();
}   // namespace ns_BSTCachedCalculation_lambda_a675ec88_operator_call

// @f4 0x140a14af0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_ba15a9ef_operator_call {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t HUDAmmoCounter_lambda_ba15a9ef_operator_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedByte* BSTCachedCalculation_lambda_ba15a9ef_operator_call(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDAmmoCounter_lambda_ba15a9ef_operator_call(&cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_ba15a9ef_operator_call

// @f4 0x140a14b30  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_ce88a556_operator_call {
// src: reasoned name. The record the lookup returns; its byte at +0xc is cached.
struct CachedByteSourceRecordc {
    char unk00[0xc];
    uint8_t value;   // c
};

class CachedByteKey;

CachedByteSourceRecordc* BSTCachedCalculation_lambda_31be82fb_operator_call(CachedByteKey* key);  // the record for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByte {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByte(LookupCachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByte* BSTCachedCalculation_lambda_ce88a556_operator_call(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, BSTCachedCalculation_lambda_31be82fb_operator_call(cache->key)->value);
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_ce88a556_operator_call

// @f4 0x140a14b70  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_d6ba5849_operator_call {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t HUDAmmoCounter_lambda_d6ba5849_operator_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedByte* BSTCachedCalculation_lambda_d6ba5849_operator_call(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDAmmoCounter_lambda_d6ba5849_operator_call(&cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_d6ba5849_operator_call

// @f4 0x140a14bb0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_e0edfe61_operator_call {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint32_t HUDAmmoCounter_lambda_e0edfe61_operator_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedWord {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedWord* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedWord* BSTCachedCalculation_lambda_e0edfe61_operator_call(CachedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDAmmoCounter_lambda_e0edfe61_operator_call(&cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_e0edfe61_operator_call

// @f4 0x140a14bf0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_e2dcf18f_operator_call {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t HUDAmmoCounter_lambda_e2dcf18f_operator_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedByte* BSTCachedCalculation_lambda_e2dcf18f_operator_call(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDAmmoCounter_lambda_e2dcf18f_operator_call(&cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_e2dcf18f_operator_call

// @f4 0x140a14c30  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_f729c8d8_operator_call {
struct CachedCondition;
struct CachedState;
struct EvaluationTarget;

struct ConditionEvaluator
{
    CachedCondition* prerequisite;
    EvaluationTarget* target;
    CachedState* state;
};

struct CachedCondition
{
    bool value;
    bool evaluated;
    ConditionEvaluator evaluator;
};

bool HUDAmmoCounter_lambda_f729c8d8_operator_call(ConditionEvaluator* evaluator);

CachedCondition* BSTCachedCalculation_lambda_f729c8d8_operator_call(CachedCondition* condition)
{
    if (!condition->evaluated)
    {
        condition->value = HUDAmmoCounter_lambda_f729c8d8_operator_call(&condition->evaluator);
        if (!condition->evaluated)
            condition->evaluated = true;
    }
    return condition;
}
}   // namespace ns_BSTCachedCalculation_lambda_f729c8d8_operator_call

// @f4 0x140a14c70  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_ffbf4f07_operator_call {
extern "C" void* BSTCachedCalculation_lambda_31be82fb_operator_call(void* self);

struct Cls {
    uint32_t value;
    uint8_t flag04;
    uint8_t unk_field_1[3];
    void* ptr08;
};

struct Node {
    uint64_t value;
    uint8_t flag08;
    uint8_t unk_field_3[7];
    void* ptr10;
};

extern "C" Cls* BSTCachedCalculation_lambda_ffbf4f07_operator_call(Cls* self)
{
    if (self->flag04 == 0) {
        Node* node = static_cast<Node*>(self->ptr08);
        if (node->flag08 == 0) {
            void* p = BSTCachedCalculation_lambda_31be82fb_operator_call(node->ptr10);
            std::atomic_signal_fence(std::memory_order_seq_cst);
            node->value = *static_cast<uint64_t*>(p);
            if (node->flag08 == 0) {
                node->flag08 = 1;
            }
        }
        self->value = static_cast<uint32_t>(node->value);
        if (self->flag04 == 0) {
            self->flag04 = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_ffbf4f07_operator_call

// @f4 0x140a14cf0
namespace ns_BSTEventSink_HUDExplosiveAmmoCounterData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct HUDExplosiveAmmoCounterData;

// src: RTTI (BSTEventSink<HUDExplosiveAmmoCounterData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_HUDExplosiveAmmoCounterData_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDExplosiveAmmoCounterData>::BSTEventSink_HUDExplosiveAmmoCounterData_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_HUDExplosiveAmmoCounterData_scalar_deleting_dtor

// @f4 0x140a14d40
namespace ns_BSTEventSink_PlayerAmmoCountEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class PlayerAmmoCountEvent;

// src: RTTI (BSTEventSink<PlayerAmmoCountEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_PlayerAmmoCountEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<PlayerAmmoCountEvent>::BSTEventSink_PlayerAmmoCountEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_PlayerAmmoCountEvent_scalar_deleting_dtor

// @f4 0x140a14d90
namespace ns_BSTEventSink_PlayerCrosshairModeEvent_scalar_deleting_dtor {
class PlayerCrosshairModeEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

struct CrosshairModeEventSink : BSTEventSink<PlayerCrosshairModeEvent>
{
    CrosshairModeEventSink* BSTEventSink_PlayerCrosshairModeEvent_scalar_deleting_dtor(uint32_t deletionFlags);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

CrosshairModeEventSink* CrosshairModeEventSink::BSTEventSink_PlayerCrosshairModeEvent_scalar_deleting_dtor(uint32_t deletionFlags)
{
    BSTEventSink<PlayerCrosshairModeEvent>::~BSTEventSink();
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTEventSink_PlayerCrosshairModeEvent_scalar_deleting_dtor

// @f4 0x140a14de0
namespace ns_BSTEventSink_PlayerSetWeaponStateEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class PlayerSetWeaponStateEvent;

// src: RTTI (BSTEventSink<PlayerSetWeaponStateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_PlayerSetWeaponStateEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<PlayerSetWeaponStateEvent>::BSTEventSink_PlayerSetWeaponStateEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_PlayerSetWeaponStateEvent_scalar_deleting_dtor

// @f4 0x140a14e30
namespace ns_BSTEventSink_PlayerWeaponReloadEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class PlayerWeaponReloadEvent;

// src: RTTI (BSTEventSink<PlayerWeaponReloadEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_PlayerWeaponReloadEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<PlayerWeaponReloadEvent>::BSTEventSink_PlayerWeaponReloadEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_PlayerWeaponReloadEvent_scalar_deleting_dtor

// @f4 0x140a14e80
namespace ns_BSTValueEventSink_PlayerAmmoCountEvent_scalar_deleting_dtor {
extern "C" void* BSTValueEventSink_PlayerAmmoCountEvent_vftable;
extern "C" void* BSTEventSink_PlayerAmmoCountEvent_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void BSTEventSource_PlayerAmmoCountEvent_UnregisterSink(void* self, void* sink);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

struct BSTValueEventSink {
    void* vtable;
    uint64_t unk08;
    uint8_t unk10;
    uint32_t unk_field_1;
    uint16_t unk_field_2;
    uint8_t unk_field_3;
};

extern "C" BSTValueEventSink* BSTValueEventSink_PlayerAmmoCountEvent_scalar_deleting_dtor(BSTValueEventSink* self, uint32_t flags)
{
    self->vtable = &BSTValueEventSink_PlayerAmmoCountEvent_vftable;
    void* reg = BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent;
    if (reg != nullptr) {
        BSTEventSource_PlayerAmmoCountEvent_UnregisterSink(reinterpret_cast<uint8_t*>(reg) + 0x10, self);
    }
    if (self->unk10 != 0) {
        self->unk10 = 0;
    }
    self->vtable = &BSTEventSink_PlayerAmmoCountEvent_vftable;
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTValueEventSink_PlayerAmmoCountEvent_scalar_deleting_dtor

// @f4 0x140a14f10
namespace ns_BSTValueEventSink_PlayerCrosshairModeEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (PlayerCrosshairModeEvent): the event; its value is four bytes.
class PlayerCrosshairModeEvent {
public:
    uint32_t value;
};

extern BSTValueEventSourceSingleton<PlayerCrosshairModeEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent;  // the event's value source

void BSTEventSource_PlayerCrosshairModeEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<PlayerCrosshairModeEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent) {
        BSTEventSource_PlayerCrosshairModeEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<PlayerCrosshairModeEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<PlayerCrosshairModeEvent>* BSTValueEventSink_PlayerCrosshairModeEvent_scalar_deleting_dtor(BSTValueEventSink<PlayerCrosshairModeEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<PlayerCrosshairModeEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_PlayerCrosshairModeEvent_scalar_deleting_dtor

// @f4 0x140a14fa0
namespace ns_BSTValueEventSink_PlayerSetWeaponStateEvent_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

extern const void* BSTValueEventSink_PlayerSetWeaponStateEvent_vftable[];
extern const void* BSTEventSink_PlayerSetWeaponStateEvent_vftable[];

struct WeaponStateSink
{
    const void* dispatch;
    uint32_t weaponState;
    bool hasValue;
};

struct WeaponStateListeners;
struct WeaponStateEventSource
{
    void* dispatch;
    void* eventContext;
    WeaponStateListeners& GetListeners()
    {
        return *reinterpret_cast<WeaponStateListeners*>(this + 1);
    }
};

extern WeaponStateEventSource* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent;
void BSTEventSource_PlayerSetWeaponStateEvent_UnregisterSink(WeaponStateListeners* listeners, WeaponStateSink* sink);

WeaponStateSink* BSTValueEventSink_PlayerSetWeaponStateEvent_scalar_deleting_dtor(WeaponStateSink* sink, uint32_t flags)
{
    sink->dispatch = BSTValueEventSink_PlayerSetWeaponStateEvent_vftable;
    WeaponStateEventSource* source = BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent;
    if (source)
        BSTEventSource_PlayerSetWeaponStateEvent_UnregisterSink(&source->GetListeners(), sink);
    if (sink->hasValue)
        sink->hasValue = false;
    sink->dispatch = BSTEventSink_PlayerSetWeaponStateEvent_vftable;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_PlayerSetWeaponStateEvent_scalar_deleting_dtor

// @f4 0x140a15030
namespace ns_BSTValueEventSink_PlayerWeaponReloadEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (PlayerWeaponReloadEvent): the event; its value is one byte.
class PlayerWeaponReloadEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<PlayerWeaponReloadEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent;  // the event's value source

void BSTEventSource_PlayerWeaponReloadEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<PlayerWeaponReloadEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent) {
        BSTEventSource_PlayerWeaponReloadEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<PlayerWeaponReloadEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<PlayerWeaponReloadEvent>* BSTValueEventSink_PlayerWeaponReloadEvent_scalar_deleting_dtor(BSTValueEventSink<PlayerWeaponReloadEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<PlayerWeaponReloadEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_PlayerWeaponReloadEvent_scalar_deleting_dtor

// @f4 0x140a150c0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDExplosiveAmmoCounterData {
extern void* BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_HUDExplosiveAmmoCounterData_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDExplosiveAmmoCounterData; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDExplosiveAmmoCounterData(void* object, uint32_t flags) {
    BSTEventSource_HUDExplosiveAmmoCounterData_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDExplosiveAmmoCounterData

// @f4 0x140a15130
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_PlayerAmmoCountEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_PlayerAmmoCountEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventPlayerAmmoCountEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventPlayerAmmoCountEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_PlayerAmmoCountEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_PlayerAmmoCountEvent

// @f4 0x140a151a0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_PlayerCrosshairModeEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_PlayerCrosshairModeEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventPlayerCrosshairModeEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventPlayerCrosshairModeEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_PlayerCrosshairModeEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_PlayerCrosshairModeEvent

// @f4 0x140a15210
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_PlayerSetWeaponStateEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_PlayerSetWeaponStateEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventPlayerSetWeaponStateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventPlayerSetWeaponStateEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_PlayerSetWeaponStateEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_PlayerSetWeaponStateEvent

// @f4 0x140a15280
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_PlayerWeaponReloadEvent {
// Virtual slot 0 of the player weapon reload value-event source: tears the event source down and,
// when asked to, frees the instance through the memory manager.
// src: RTTI

extern void* BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];          // vtable of the sink base
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent;            // the singleton slot holding this instance
extern unsigned char MemoryManager_Instance_cbuffer[];  // memory manager initialization buffer
extern unsigned MemoryManager_Instance_uiinitFence;         // memory manager initialization fence

void BSTEventSource_BSTValueRequestEvent_PlayerWeaponReloadEvent_dtor(void* source);  // ~BSTEventSource<...>
void MemoryManager_Deallocate(void* buffer, const void* memory, bool aligned);
void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);

// BSTEventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>  src: PDB 1.10.155
struct BSSpinLock
{
    char state[8];
};

// The singleton base carries the vtable, the event source follows it.  src: PDB 1.10.155
struct BSTGlobalEventSource
{
    void** __vftable;
    __int64 unk08;
    BSSpinLock source;
};

void* BSTGlobalEvent_EventSource_scalar_deleting_dtor_PlayerWeaponReloadEvent(BSTGlobalEventSource* self, int flags)
{
    BSTEventSource_BSTValueRequestEvent_PlayerWeaponReloadEvent_dtor(&self->source);
    self->__vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent = nullptr;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_PlayerWeaponReloadEvent

// @f4 0x140a152f0
namespace ns_BSTGlobalEvent_EventSource_PlayerAmmoCountEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_PlayerAmmoCountEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfPlayerAmmoCountEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfPlayerAmmoCountEvent(void* object, uint32_t flags) {
    BSTEventSource_PlayerAmmoCountEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerAmmoCountEvent_scalar_deleting_dtor

// @f4 0x140a15360
namespace ns_BSTGlobalEvent_EventSource_PlayerCrosshairModeEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_PlayerCrosshairModeEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfPlayerCrosshairModeEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfPlayerCrosshairModeEvent(void* object, uint32_t flags) {
    BSTEventSource_PlayerCrosshairModeEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerCrosshairModeEvent_scalar_deleting_dtor

// @f4 0x140a153d0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_PlayerSetWeaponStateEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_scalar_deleting_dtor_PlayerSetWeaponStateEvent(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_PlayerSetWeaponStateEvent_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_scalar_deleting_dtor_PlayerSetWeaponStateEvent(uint32_t flags)
{
    BSTEventSource_PlayerSetWeaponStateEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_PlayerSetWeaponStateEvent

// @f4 0x140a15440
namespace ns_BSTGlobalEvent_EventSource_PlayerWeaponReloadEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_PlayerWeaponReloadEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfPlayerWeaponReloadEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfPlayerWeaponReloadEvent(void* object, uint32_t flags) {
    BSTEventSource_PlayerWeaponReloadEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerWeaponReloadEvent_scalar_deleting_dtor

// @f4 0x140a154b0
namespace ns_BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_PlayerAmmoCountEvent {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name. A heap object whose only non-trivial member is an optional value with its flag at +0x8.
struct OptionalHolderF8 {
    char unk00[0x8];
    bool present;  // 8
};

// src: reasoned name (the scalar deleting destructor of such an object, written out). Clears the optional's flag
// and returns the memory to the engine heap when bit 0 of flags is set.
OptionalHolderF8* BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_PlayerAmmoCountEvent(OptionalHolderF8* holder, uint32_t flags)
{
    if (holder->present) {
        holder->present = false;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_PlayerAmmoCountEvent

// @f4 0x140a15500
namespace ns_BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_PlayerCrosshairModeEvent {
extern "C" {
void MemoryManager_UpdateInitState(void* a, uint32_t* b);
void MemoryManager_Deallocate(void* a, void* sink, uint32_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct Sink {
    uint32_t pad;
    uint8_t initialized;
};

// BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_PlayerCrosshairModeEvent: clear the init flag and optionally register the sink.
void* BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_PlayerCrosshairModeEvent(Sink* self, uint8_t flags)
{
    if (self->initialized) self->initialized = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_PlayerCrosshairModeEvent

// @f4 0x140a15550
namespace ns_BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_PlayerSetWeaponStateEvent {
extern "C" {
void MemoryManager_UpdateInitState(void* a, uint32_t* b);
void MemoryManager_Deallocate(void* a, void* sink, uint32_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct Sink {
    uint32_t pad;
    uint8_t initialized;
};

// BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_PlayerSetWeaponStateEvent: clear the init flag and optionally register the sink.
void* BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_PlayerSetWeaponStateEvent(Sink* self, uint8_t flags)
{
    if (self->initialized) self->initialized = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_PlayerSetWeaponStateEvent

// @f4 0x140a155a0
namespace ns_HUDAmmoCounter_scalar_deleting_dtor {
void HUDAmmoCounter_dtor(void* object);
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// Scalar deleting destructor: runs the destructor, then returns the memory to the pool when asked.
void* HUDAmmoCounter_scalar_deleting_dtor(void* object, uint32_t flags)
{
    HUDAmmoCounter_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_HUDAmmoCounter_scalar_deleting_dtor

// @f4 0x140a15600
namespace ns_HUDExplosiveAmmoCounter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDExplosiveAmmoCounter_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDExplosiveAmmoCounter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDExplosiveAmmoCounter_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDExplosiveAmmoCounter_scalar_deleting_dtor

// @f4 0x140a15660  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_HUDExplosiveAmmoCounterData {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_HUDExplosiveAmmoCounterData(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_HUDExplosiveAmmoCounterData

// @f4 0x140a156c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_PlayerAmmoCountEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_PlayerAmmoCountEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_PlayerAmmoCountEvent

// @f4 0x140a15720  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_PlayerCrosshairModeEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_PlayerCrosshairModeEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_PlayerCrosshairModeEvent

// @f4 0x140a15780  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTValueRequestEvent_PlayerSetWeaponStateEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTValueRequestEvent_PlayerSetWeaponStateEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTValueRequestEvent_PlayerSetWeaponStateEvent

// @f4 0x140a157e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_PlayerWeaponReloadEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_PlayerWeaponReloadEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_PlayerWeaponReloadEvent

// @f4 0x140a15840  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_PlayerAmmoCountEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_PlayerAmmoCountEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerAmmoCountEvent_BSTArrayHeapAllocator_Add

// @f4 0x140a158a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_PlayerCrosshairModeEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_PlayerCrosshairModeEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerCrosshairModeEvent_BSTArrayHeapAllocator_Add

// @f4 0x140a15900  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTEventSink_PlayerSetWeaponStateEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_PlayerSetWeaponStateEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_PlayerSetWeaponStateEvent

// @f4 0x140a15960  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_PlayerWeaponReloadEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_PlayerWeaponReloadEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerWeaponReloadEvent_BSTArrayHeapAllocator_Add

// @f4 0x140a159c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_HUDExplosiveAmmoCounterData {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_HUDExplosiveAmmoCounterData(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_HUDExplosiveAmmoCounterData

// @f4 0x140a15a00  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_PlayerAmmoCountEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTValueRequestEvent_PlayerAmmoCountEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_PlayerAmmoCountEvent

// @f4 0x140a15a40  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_PlayerCrosshairModeEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTValueRequestEvent_PlayerCrosshairModeEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_PlayerCrosshairModeEvent

// @f4 0x140a15a80  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_PlayerSetWeaponStateEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTValueRequestEvent_PlayerSetWeaponStateEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_PlayerSetWeaponStateEvent

// @f4 0x140a15ac0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_PlayerWeaponReloadEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTValueRequestEvent_PlayerWeaponReloadEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_PlayerWeaponReloadEvent

// @f4 0x140a15b00  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_PlayerAmmoCountEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTEventSink_PlayerAmmoCountEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_PlayerAmmoCountEvent

// @f4 0x140a15b40  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_PlayerCrosshairModeEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTEventSink_PlayerCrosshairModeEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_PlayerCrosshairModeEvent

// @f4 0x140a15b80  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_PlayerSetWeaponStateEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTEventSink_PlayerSetWeaponStateEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_PlayerSetWeaponStateEvent

// @f4 0x140a15bc0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_PlayerWeaponReloadEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTEventSink_PlayerWeaponReloadEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_PlayerWeaponReloadEvent

// @f4 0x140a15c10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_HUDExplosiveAmmoCounterData {
struct BSTEventSinkHUDExplosiveAmmoCounterData;  // BSTEventSink<HUDExplosiveAmmoCounterData>

// BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDExplosiveAmmoCounterDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDExplosiveAmmoCounterDataPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_HUDExplosiveAmmoCounterData

// @f4 0x140a15c40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_PlayerAmmoCountEvent {
struct BSTEventSinkBSTValueRequestEventPlayerAmmoCountEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerAmmoCountEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventPlayerAmmoCountEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerAmmoCountEvent

// @f4 0x140a15c70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_PlayerCrosshairModeEvent {
struct BSTEventSinkBSTValueRequestEventPlayerCrosshairModeEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerCrosshairModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventPlayerCrosshairModeEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_PlayerCrosshairModeEvent

// @f4 0x140a15ca0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_PlayerSetWeaponStateEvent {
struct BSTEventSinkBSTValueRequestEventPlayerSetWeaponStateEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerSetWeaponStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventPlayerSetWeaponStateEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_PlayerSetWeaponStateEvent

// @f4 0x140a15cd0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_PlayerWeaponReloadEvent {
struct BSTEventSinkBSTValueRequestEventPlayerWeaponReloadEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerWeaponReloadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventPlayerWeaponReloadEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_PlayerWeaponReloadEvent

// @f4 0x140a15d00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_PlayerAmmoCountEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkPlayerAmmoCountEvent;  // BSTEventSink<PlayerAmmoCountEvent>

// BSTArray<BSTEventSink<PlayerAmmoCountEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAmmoCountEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerAmmoCountEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerAmmoCountEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140a15d30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_PlayerCrosshairModeEvent {
struct BSTEventSinkPlayerCrosshairModeEvent;  // BSTEventSink<PlayerCrosshairModeEvent>

// BSTArray<BSTEventSink<PlayerCrosshairModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCrosshairModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerCrosshairModeEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_PlayerCrosshairModeEvent

// @f4 0x140a15d60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_PlayerSetWeaponStateEvent {
struct BSTEventSinkPlayerSetWeaponStateEvent;  // BSTEventSink<PlayerSetWeaponStateEvent>

// BSTArray<BSTEventSink<PlayerSetWeaponStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerSetWeaponStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerSetWeaponStateEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_PlayerSetWeaponStateEvent

// @f4 0x140a15d90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_PlayerWeaponReloadEvent {
struct BSTEventSinkPlayerWeaponReloadEvent;  // BSTEventSink<PlayerWeaponReloadEvent>

// BSTArray<BSTEventSink<PlayerWeaponReloadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerWeaponReloadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerWeaponReloadEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_PlayerWeaponReloadEvent

// @f4 0x140a15e60  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_PlayerAmmoCountEvent_CopyEventData {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}


template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x08
};




template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<PlayerAmmoCounts> OptionalValue;     // +0x00
        bool EventReceived;     // +0x0c
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x18
};

// src: PC_PDB_2019 0x140a15e60
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData
BSTValueEventSink<PlayerAmmoCountEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace ns_BSTValueEventSink_PlayerAmmoCountEvent_CopyEventData

// @f4 0x140a15f00  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_PlayerCrosshairModeEvent_CopyEventData_CopyEventDataAction {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

enum CrosshairMode { kCrosshairModeNone = 0 };

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x04
};


class PlayerCrosshairModeEvent : public BSTValueEvent<CrosshairMode> {};


template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<CrosshairMode> OptionalValue;     // +0x00
        bool EventReceived;                           // +0x08
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x14
};

// src: PC_PDB_2019 0x140a15f00
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData
BSTValueEventSink<PlayerCrosshairModeEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace ns_BSTValueEventSink_PlayerCrosshairModeEvent_CopyEventData_CopyEventDataAction

// @f4 0x140a15fa0  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_PlayerSetWeaponStateEvent_CopyEventData {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}


template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x04
};




template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<WEAPON_STATE> OptionalValue;     // +0x00
        bool EventReceived;     // +0x08
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x14
};

// src: PC_PDB_2019 0x140a15fa0
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData
BSTValueEventSink<PlayerSetWeaponStateEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace ns_BSTValueEventSink_PlayerSetWeaponStateEvent_CopyEventData

// @f4 0x140a16040  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_PlayerWeaponReloadEvent_CopyEventData {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

struct BSTOptionalBool {
    char value;
    bool hasValue;
};

struct BSTEventValueData {
    BSTOptionalBool OptionalValue;
    bool EventReceived;
};

// BSTValueEventSink<PlayerWeaponReloadEvent>  // src: PDB 1.10.155
struct BSTValueEventSink {
    void* vftable;
    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;

    BSTEventValueData* CopyEventData(BSTEventValueData* result, int eActionFlag);
};

BSTEventValueData* BSTValueEventSink::CopyEventData(BSTEventValueData* result, int eActionFlag)
{
    BSSpinLock* p_DataLock = &DataLock;
    BSSpinLock_Lock(p_DataLock, nullptr);
    result->OptionalValue.hasValue = false;
    if (EventDataStruct.OptionalValue.hasValue)
    {
        result->OptionalValue.value = EventDataStruct.OptionalValue.value;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->OptionalValue.hasValue = true;
    }
    result->EventReceived = EventDataStruct.EventReceived;
    if (0 != (eActionFlag & 1))
        EventDataStruct.EventReceived = false;
    if (0 != (eActionFlag & 2) && EventDataStruct.OptionalValue.hasValue)
        EventDataStruct.OptionalValue.hasValue = false;
    if (p_DataLock != nullptr)
    {
        long lockCount = (long)p_DataLock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            p_DataLock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&p_DataLock->lockCount, last, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&p_DataLock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_BSTValueEventSink_PlayerWeaponReloadEvent_CopyEventData

// @f4 0x140a16420  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_HUDExplosiveAmmoCounterData {
struct ManagedObject;

struct ManagedObjectDispatch
{
    void (*destroy)(ManagedObject* object, uint32_t deletionFlags);
};

struct ManagedObject
{
    const ManagedObjectDispatch* dispatch;
};

extern ManagedObject* BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData;

void BSTSingletonSDM_KillSDM_HUDExplosiveAmmoCounterData()
{
    ManagedObject* object = BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData;
    if (object)
    {
        object->dispatch->destroy(object, 0);
        BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_HUDExplosiveAmmoCounterData

// @f4 0x140a16450  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_PlayerAmmoCountEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_PlayerAmmoCountEvent

// @f4 0x140a16480  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_PlayerCrosshairModeEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_PlayerCrosshairModeEvent

// @f4 0x140a164b0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_PlayerSetWeaponStateEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_PlayerSetWeaponStateEvent

// @f4 0x140a164e0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_PlayerWeaponReloadEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_PlayerWeaponReloadEvent

// @f4 0x140a16510  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_PlayerAmmoCountEvent {
struct ManagedObject;
struct ManagedObjectDispatch
{
    void (*destroy)(ManagedObject* object, uint32_t flags);
};

struct ManagedObject
{
    const ManagedObjectDispatch* dispatch;
};

extern ManagedObject* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent;

void BSTSingletonSDM_KillSDM_PlayerAmmoCountEvent()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent->dispatch->destroy(BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent, 0);
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_PlayerAmmoCountEvent

// @f4 0x140a16540  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_PlayerCrosshairModeEvent {
// BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent();
};

extern BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePlayerCrosshairModeEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerCrosshairModeEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent->~BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_PlayerCrosshairModeEvent

// @f4 0x140a16570  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_PlayerSetWeaponStateEvent {
// BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent();
};

extern BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePlayerSetWeaponStateEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerSetWeaponStateEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent->~BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_PlayerSetWeaponStateEvent

// @f4 0x140a165a0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_PlayerWeaponReloadEvent {
// BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent();
};

extern BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePlayerWeaponReloadEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerWeaponReloadEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent->~BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_PlayerWeaponReloadEvent

// @f4 0x140a165d0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_HUDExplosiveAmmoCounterData {
// BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDExplosiveAmmoCounterData {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDExplosiveAmmoCounterData();
};

extern BSTGlobalEvent_EventSourceHUDExplosiveAmmoCounterData* BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>>>>
struct BSTGlobalEvent_EventSourceHUDExplosiveAmmoCounterDataSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDExplosiveAmmoCounterDataSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData_global) {
        BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData_global->~BSTGlobalEvent_EventSourceHUDExplosiveAmmoCounterData();
        BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_HUDExplosiveAmmoCounterData

// @f4 0x140a16600  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_PlayerAmmoCountEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_PlayerAmmoCountEvent

// @f4 0x140a16630  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_PlayerCrosshairModeEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_PlayerCrosshairModeEvent

// @f4 0x140a16660  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_PlayerSetWeaponStateEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_PlayerSetWeaponStateEvent

// @f4 0x140a16690  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_PlayerWeaponReloadEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_PlayerWeaponReloadEvent

// @f4 0x140a166c0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_PlayerAmmoCountEvent {
// BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerAmmoCountEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerAmmoCountEvent();
};

extern BSTGlobalEvent_EventSourcePlayerAmmoCountEvent* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerAmmoCountEventSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerAmmoCountEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent_global->~BSTGlobalEvent_EventSourcePlayerAmmoCountEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_PlayerAmmoCountEvent

// @f4 0x140a166f0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_PlayerCrosshairModeEvent {
// BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent();
};

extern BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerCrosshairModeEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerCrosshairModeEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent->~BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_PlayerCrosshairModeEvent

// @f4 0x140a16720  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_PlayerSetWeaponStateEvent {
// BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent();
};

extern BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerSetWeaponStateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerSetWeaponStateEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent->~BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_PlayerSetWeaponStateEvent

// @f4 0x140a16750  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_PlayerWeaponReloadEvent {
// BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent();
};

extern BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerWeaponReloadEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerWeaponReloadEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent->~BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_PlayerWeaponReloadEvent

// @f4 0x140a16780  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_HUDExplosiveAmmoCounterData {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_HUDExplosiveAmmoCounterData(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_HUDExplosiveAmmoCounterData

// @f4 0x140a167b0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_PlayerAmmoCountEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_BSTValueRequestEvent_PlayerAmmoCountEvent(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_PlayerAmmoCountEvent

// @f4 0x140a167e0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_PlayerCrosshairModeEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_BSTValueRequestEvent_PlayerCrosshairModeEvent(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_PlayerCrosshairModeEvent

// @f4 0x140a16810  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_PlayerSetWeaponStateEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_BSTValueRequestEvent_PlayerSetWeaponStateEvent(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_PlayerSetWeaponStateEvent

// @f4 0x140a16840  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_PlayerWeaponReloadEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_BSTValueRequestEvent_PlayerWeaponReloadEvent(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_PlayerWeaponReloadEvent

// @f4 0x140a16870  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_PlayerAmmoCountEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_BSTEventSink_PlayerAmmoCountEvent(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_PlayerAmmoCountEvent

// @f4 0x140a168a0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_PlayerCrosshairModeEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_BSTEventSink_PlayerCrosshairModeEvent(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_PlayerCrosshairModeEvent

// @f4 0x140a168d0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_PlayerSetWeaponStateEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_BSTEventSink_PlayerSetWeaponStateEvent(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_PlayerSetWeaponStateEvent

// @f4 0x140a16900  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_PlayerWeaponReloadEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_BSTEventSink_PlayerWeaponReloadEvent(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_PlayerWeaponReloadEvent

// @f4 0x140a16930  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerAmmoCountEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSTValueRequestEvent_PlayerAmmoCountEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_PlayerAmmoCountEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerAmmoCountEvent_Notify

// @f4 0x140a16c30  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerCrosshairModeEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSTValueRequestEvent_PlayerCrosshairModeEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_PlayerCrosshairModeEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerCrosshairModeEvent_Notify

// @f4 0x140a16f30  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerSetWeaponStateEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSTValueRequestEvent_PlayerSetWeaponStateEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_PlayerSetWeaponStateEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerSetWeaponStateEvent_Notify

// @f4 0x140a17230  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerWeaponReloadEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSTValueRequestEvent_PlayerWeaponReloadEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_PlayerWeaponReloadEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerWeaponReloadEvent_Notify

// @f4 0x140a17610  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_PlayerAmmoCountEvent_OnEventReceived {
struct LockGuard {
    BSSpinLock* m_lock;
    LockGuard(BSSpinLock* lock) : m_lock(lock) {
        m_lock->Lock(0);
    }
    ~LockGuard() {
        if (m_lock) {
            m_lock->Unlock();
        }
    }
};

struct Opt {
    uint64_t m_o0;
    uint8_t m_o8;
};

struct Obj {
    uint64_t m_o0;
    uint64_t m_o8;
    uint8_t m_o10;
    uint8_t m_o11;
    uint16_t m_o12;
    uint8_t m_o14;
    BSSpinLock m_o18;
};

void BSTValueEventSink_PlayerAmmoCountEvent_OnEventReceived(Obj* pThis, const Opt* arRHS) {
    LockGuard guard(&pThis->m_o18);
    Opt* pDst = (Opt*)&pThis->m_o8;
    if (arRHS != pDst) {
        if (arRHS->m_o8) {
            if (pDst->m_o8) {
                pDst->m_o0 = arRHS->m_o0;
            } else {
                pDst->m_o0 = arRHS->m_o0;
                pDst->m_o8 = 1;
            }
        } else if (pDst->m_o8) {
            pDst->m_o8 = 0;
        }
    }
    pThis->m_o14 = 1;
}
}   // namespace ns_BSTValueEventSink_PlayerAmmoCountEvent_OnEventReceived

// @f4 0x140a176b0  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_PlayerCrosshairModeEvent_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (PlayerCrosshairModeEvent): the event; its value is four bytes.
class PlayerCrosshairModeEvent {
public:
    uint32_t value;
};

// src: reasoned name (BSTValueEventSink<PlayerCrosshairModeEvent>, called from its ProcessEvent at 0x140a178a0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_PlayerCrosshairModeEvent_OnEventReceived(ValueEventSinkFields<PlayerCrosshairModeEvent>* sink, const OptionalEventValue<PlayerCrosshairModeEvent>* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *arRHS;
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_PlayerCrosshairModeEvent_OnEventReceived

// @f4 0x140a17750  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_PlayerSetWeaponStateEvent_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (PlayerSetWeaponStateEvent): the event; its value is four bytes.
class PlayerSetWeaponStateEvent {
public:
    uint32_t value;
};

// src: reasoned name (BSTValueEventSink<PlayerSetWeaponStateEvent>, called from its ProcessEvent at 0x140a178b0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_PlayerSetWeaponStateEvent_OnEventReceived(ValueEventSinkFields<PlayerSetWeaponStateEvent>* sink, const OptionalEventValue<PlayerSetWeaponStateEvent>* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *arRHS;
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_PlayerSetWeaponStateEvent_OnEventReceived

// @f4 0x140a177f0  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_PlayerWeaponReloadEvent_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);  // BSSpinLock::Lock  // src: PDB 1.10.155

struct BSTEventValueData  // src: PDB 1.10.155
{
    uint8_t value;        // OptionalValue._Val
    uint8_t hasValue;     // OptionalValue.hasValue
    bool EventReceived;
};

struct BSTValueEventSink_PlayerWeaponReloadEvent  // src: PDB 1.10.155
{
    void* vftable;                        // BSTEventSink base
    BSTEventValueData EventDataStruct;    // +8
    uint8_t pad0;                         // +0xb
    BSSpinLock DataLock;                  // +0xc

    void BSTValueEventSink_PlayerWeaponReloadEvent_OnEventReceived(BSTEventValueData* arRHS);
};

// BSTValueEventSink<PlayerWeaponReloadEvent>::OnEventReceived  // src: PDB 1.10.155
void BSTValueEventSink_PlayerWeaponReloadEvent::BSTValueEventSink_PlayerWeaponReloadEvent_OnEventReceived(BSTEventValueData* arRHS)
{
    BSSpinLock* p_DataLock = &this->DataLock;
    BSSpinLock_Lock(&this->DataLock, nullptr);

    BSTEventValueData* eventData = &this->EventDataStruct;
    if (arRHS != eventData)
    {
        if (arRHS->hasValue)
        {
            bool wasSet = !eventData->hasValue;
            eventData->value = arRHS->value;
            if (wasSet)
                eventData->hasValue = true;
        }
        else if (eventData->hasValue)
        {
            eventData->hasValue = false;
        }
    }
    this->EventDataStruct.EventReceived = true;

    if (p_DataLock != nullptr)
    {
        long lockCount = p_DataLock->lockCount;
        if (lockCount - 1 == 0)
        {
            p_DataLock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&p_DataLock->lockCount, 0, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&p_DataLock->lockCount);
        }
    }
}
}   // namespace ns_BSTValueEventSink_PlayerWeaponReloadEvent_OnEventReceived

// @f4 0x140a17890  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_PlayerAmmoCountEvent_ProcessEvent {
void BSTValueEventSink_PlayerAmmoCountEvent_OnEventReceived();

int BSTValueEventSink_PlayerAmmoCountEvent_ProcessEvent()
{
    BSTValueEventSink_PlayerAmmoCountEvent_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_PlayerAmmoCountEvent_ProcessEvent

// @f4 0x140a178a0  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_PlayerCrosshairModeEvent_ProcessEvent {
void BSTValueEventSink_PlayerCrosshairModeEvent_OnEventReceived();

int BSTValueEventSink_PlayerCrosshairModeEvent_ProcessEvent()
{
    BSTValueEventSink_PlayerCrosshairModeEvent_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_PlayerCrosshairModeEvent_ProcessEvent

// @f4 0x140a178b0  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_PlayerSetWeaponStateEvent_ProcessEvent {
void BSTValueEventSink_PlayerSetWeaponStateEvent_OnEventReceived();

int BSTValueEventSink_PlayerSetWeaponStateEvent_ProcessEvent()
{
    BSTValueEventSink_PlayerSetWeaponStateEvent_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_PlayerSetWeaponStateEvent_ProcessEvent

// @f4 0x140a178c0  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_PlayerWeaponReloadEvent_ProcessEvent {
void BSTValueEventSink_PlayerWeaponReloadEvent_OnEventReceived();

int BSTValueEventSink_PlayerWeaponReloadEvent_ProcessEvent()
{
    BSTValueEventSink_PlayerWeaponReloadEvent_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_PlayerWeaponReloadEvent_ProcessEvent

// @f4 0x140a178d0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_HUDExplosiveAmmoCounterData_ProcessEvent {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData;
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_HUDExplosiveAmmoCounterData_ProcessEvent(void* source, void*, void* apEventSource) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(apEventSource, source);
    if (BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData) {
        BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDExplosiveAmmoCounterData_ProcessEvent

// @f4 0x140a17910  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_PlayerAmmoCountEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};



class PlayerAmmoCountEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAmmoCountEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_PlayerAmmoCountEvent

// @f4 0x140a17950  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_PlayerCrosshairModeEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class PlayerCrosshairModeEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_PlayerCrosshairModeEvent

// @f4 0x140a17990  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_PlayerSetWeaponStateEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class PlayerSetWeaponStateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerSetWeaponStateEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_PlayerSetWeaponStateEvent

// @f4 0x140a179d0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_PlayerWeaponReloadEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class PlayerWeaponReloadEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerWeaponReloadEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_PlayerWeaponReloadEvent

// @f4 0x140a17a10  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_PlayerAmmoCountEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class PlayerAmmoCountEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<PlayerAmmoCountEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PlayerAmmoCountEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerAmmoCountEvent_ProcessEvent

// @f4 0x140a17a50  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_PlayerCrosshairModeEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class PlayerCrosshairModeEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerCrosshairModeEvent_ProcessEvent

// @f4 0x140a17a90  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_PlayerSetWeaponStateEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class PlayerSetWeaponStateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerSetWeaponStateEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerSetWeaponStateEvent_ProcessEvent

// @f4 0x140a17ad0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_PlayerWeaponReloadEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class PlayerWeaponReloadEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerWeaponReloadEvent_ProcessEvent

// @f4 0x140a18090  bscore/bstevent.h:131
namespace ns_BSTEventSource_HUDExplosiveAmmoCounterData_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_HUDExplosiveAmmoCounterData_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_HUDExplosiveAmmoCounterData_RegisterSink

// @f4 0x140a18240  bscore/bstevent.h:131
namespace ns_BSTEventSource_PlayerAmmoCountEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_PlayerAmmoCountEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerAmmoCountEvent_RegisterSink

// @f4 0x140a183f0  bscore/bstevent.h:131
namespace ns_BSTEventSource_PlayerCrosshairModeEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_PlayerCrosshairModeEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerCrosshairModeEvent_RegisterSink

// @f4 0x140a185a0  bscore/bstevent.h:131
namespace ns_BSTEventSource_PlayerSetWeaponStateEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_PlayerSetWeaponStateEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerSetWeaponStateEvent_RegisterSink

// @f4 0x140a18750  bscore/bstevent.h:131
namespace ns_BSTEventSource_PlayerWeaponReloadEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_PlayerWeaponReloadEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerWeaponReloadEvent_RegisterSink

// @f4 0x140a18900  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_HUDExplosiveAmmoCounterData {
void BSTArray_RemoveFast_HUDExplosiveAmmoCounterData(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_HUDExplosiveAmmoCounterData

// @f4 0x140a18960  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_PlayerAmmoCountEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x140a189c0  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_PlayerCrosshairModeEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x140a18a20  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_PlayerSetWeaponStateEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x140a18a80  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_PlayerWeaponReloadEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x140a18ae0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_PlayerAmmoCountEvent {
void BSTArray_RemoveFast_BSTEventSink_PlayerAmmoCountEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_PlayerAmmoCountEvent

// @f4 0x140a18b40  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_PlayerCrosshairModeEvent {
void BSTArray_RemoveFast_BSTEventSink_PlayerCrosshairModeEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_PlayerCrosshairModeEvent

// @f4 0x140a18ba0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_PlayerSetWeaponStateEvent {
void BSTArray_RemoveFast_BSTEventSink_PlayerSetWeaponStateEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_PlayerSetWeaponStateEvent

// @f4 0x140a18c00  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_PlayerWeaponReloadEvent {
void BSTArray_RemoveFast_BSTEventSink_PlayerWeaponReloadEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_PlayerWeaponReloadEvent

// @f4 0x140a18c60  bscore/bsstring.h:813
namespace ns_BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF {
void BSStringT_char_64_FixedLengthMemoryManagementPol_VSPrintF(void* target, const char* format, va_list arguments);  // the va_list form

// src: reasoned name (one instance of a variadic forwarder). Collects the arguments after the format and hands
// them to 0x140a19880.
void BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(void* target, const char* apFormat, ...)
{
    va_list arguments;
    va_start(arguments, apFormat);
    BSStringT_char_64_FixedLengthMemoryManagementPol_VSPrintF(target, apFormat, arguments);
}
}   // namespace ns_BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF

// @f4 0x140a18c90  bscore/bsstring.h:717
struct StaticString {
    char buf[0x40];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set(const char* src, size_t maxLen);
};


bool StaticString::Set(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x40;
        if (maxLen > 0x40) {
            maxLen = 0x40;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}

// @f4 0x140a19060  bscore/bstevent.h:166
namespace ns_BSTEventSource_HUDExplosiveAmmoCounterData_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_HUDExplosiveAmmoCounterData(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_HUDExplosiveAmmoCounterData(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_HUDExplosiveAmmoCounterData_UnregisterSink

// @f4 0x140a19200  bscore/bstevent.h:166
namespace ns_BSTEventSource_PlayerAmmoCountEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_PlayerAmmoCountEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTEventSink_PlayerAmmoCountEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_PlayerAmmoCountEvent_UnregisterSink

// @f4 0x140a193a0  bscore/bstevent.h:166
namespace ns_BSTEventSource_PlayerCrosshairModeEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_PlayerCrosshairModeEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTEventSink_PlayerCrosshairModeEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_PlayerCrosshairModeEvent_UnregisterSink

// @f4 0x140a19540  bscore/bstevent.h:166
namespace ns_BSTEventSource_PlayerSetWeaponStateEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_PlayerSetWeaponStateEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTEventSink_PlayerSetWeaponStateEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_PlayerSetWeaponStateEvent_UnregisterSink

// @f4 0x140a196e0  bscore/bstevent.h:166
namespace ns_BSTEventSource_PlayerWeaponReloadEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_PlayerWeaponReloadEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTEventSink_PlayerWeaponReloadEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_PlayerWeaponReloadEvent_UnregisterSink

// @f4 0x140a19880  bscore/bsstring.h:779
namespace ns_BSStringT_char_64_FixedLengthMemoryManagementPol_VSPrintF {
struct FixedString64 {
    uint64_t b00;
    uint64_t b08;
    uint64_t b10;
    uint64_t b18;
    uint64_t b20;
    uint64_t b28;
    uint64_t b30;
    uint64_t b38;
    char* data;
    uint16_t size;
    uint16_t capacity;

    int BSStringT_char_64_FixedLengthMemoryManagementPol_VSPrintF(char* fmt, va_list args);
};

// Formats a va_list string into a 4KB stack buffer and assigns it to the fixed-capacity string.
// src: reasoned name
int FixedString64::BSStringT_char_64_FixedLengthMemoryManagementPol_VSPrintF(char* apFormat, va_list aList) {
    char pstring[4096];
    if (strlen(apFormat) > 4096) {
        apFormat[4095] = '\0';
    }
    int res = vsprintf_s(pstring, sizeof(pstring), apFormat, aList);
    size_t len = strlen(pstring);
    size_t needed = len + 1;
    size_t curCap = capacity;
    if (needed > curCap) {
        data = reinterpret_cast<char*>(this);
        capacity = 64;
        if (needed > 64) {
            needed = 64;
        }
    }
    if (needed <= len) {
        len = needed - 1;
    }
    if (data) {
        uint16_t cap16 = capacity;
        if (cap16 >= 1) {
            size_t capSz = cap16;
            size_t copyLen = (capSz < len) ? capSz : len;
            if (pstring + len > data && data + copyLen > pstring) {
                memmove_s(data, copyLen, pstring, len);
            } else {
                memcpy_s(data, copyLen, pstring, len);
            }
            data[len] = '\0';
            size = static_cast<uint16_t>(len <= 0xffff ? len : 0xffff);
        } else {
            size = 0;
        }
    }
    return res;
}
}   // namespace ns_BSStringT_char_64_FixedLengthMemoryManagementPol_VSPrintF

// @f4 0x142a784a0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDAmmoCounter {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDAmmoCounter();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDAmmoCounter() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDAmmoCounter);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDAmmoCounter

// @f4 0x142a784d0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDAmmoCounter()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a784e0  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a78530  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDAmmoCounter {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDAmmoCounter;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDAmmoCounter()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDAmmoCounter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDAmmoCounter

// @f4 0x142a78540  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDAmmoCounter {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDAmmoCounter;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDAmmoCounter()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDAmmoCounter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDAmmoCounter

// @f4 0x142a78550  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDAmmoCounter[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDAmmoCounter()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDAmmoCounter, 0);
}

// @f4 0x142bc8030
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

// @f4 0x142bc8090
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDAmmoCounter()
{
}

// @f4 0x142bc80a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDAmmoCounter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDAmmoCounter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDAmmoCounter
