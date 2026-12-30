// Functions of game/interface/hud/HUDActiveEffectsDisplay in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include "shared/ArrayCount.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/ObjectData.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/SinkFlag.h"
#include "shared/SinkLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/BSTValueRequestEvent.h"
#include "types/ScrapHeap.h"
#include "types/PlayerActiveEffectIconsEvent.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140a06b60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDActiveEffectsDisplay_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDActiveEffectsDisplay_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDActiveEffectsDisplay_lambda_3917b636_operator_call

// @f4 0x140a06bb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDActiveEffectsDisplay_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDActiveEffectsDisplay_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDActiveEffectsDisplay_lambda_4b841932_operator_call

// @f4 0x140a06fb0  game/interface/hud/HUDActiveEffectsDisplay.cpp:114
namespace ns_HUDActiveEffectsDisplay_UpdateDisplayObject {
class BSScrapArrayAllocator {
public:
  BSScrapArrayAllocator() throw() : scrapHeap(0), data(0), capacity(0) {}
  ScrapHeap* scrapHeap;
  void* data;
  unsigned capacity;
};
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator*) throw();
extern void BSTArrayBase_ctor(BSTArrayBase*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() { BSTArrayBase_ctor(this); }
  ~BSScrapArray() throw() {
    if (this->data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T& operator[](unsigned i) throw() { return static_cast<T*>(data)[i]; }
};

struct ActiveEffectIcon {
  unsigned uiFrame;
  int eColor;
};
enum EffectIconColor {};

struct PlayerActiveEffectIcons {
  PlayerActiveEffectIcons(const PlayerActiveEffectIcons&) throw();
  bool HasIcons() const throw();
  void GetIconArray(BSScrapArray<ActiveEffectIcon>& arOutArray) const throw();
  char iconData[0x20];
};

template <class T> struct BSTOptional {
  BSTOptional(const BSTOptional& o) throw() : engaged(false) {
    if (o.engaged) {
      new (storage) T(*reinterpret_cast<const T*>(o.storage));
      engaged = true;
    }
  }
  T* operator->() throw() { return reinterpret_cast<T*>(storage); }
  __declspec(align(8)) char storage[sizeof(T)];
  bool engaged;
};

template <class T> struct BSTValueEventSinkData {
  BSTOptional<T> value;
  bool changed;
};

template <class E> class BSTValueEventSink : public BSTEventSink<E> {
public:
  __forceinline BSTValueEventSinkData<PlayerActiveEffectIcons> ConsumeData() throw() {
    BSAutoLock<BSSpinLock> locker(lock);
    BSTValueEventSinkData<PlayerActiveEffectIcons> copy(data);
    data.changed = false;
    return copy;
  }
  BSTValueEventSinkData<PlayerActiveEffectIcons> data;
  BSSpinLock lock;
};

class BSGFxObject {
public:
  char value[0x30];
  void SetMemberUInt(const char* apMemberName, unsigned int aValue) throw();
  void SetMemberBool(const char* apMemberName, bool aValue) throw();
};
class BSGFxDisplayObject : public BSGFxObject {
public:
  virtual ~BSGFxDisplayObject();
  char displayState[16];
};
class BSGFxShaderFXTarget : public BSGFxDisplayObject {
public:
  char shaderState[0xb0 - 0x48];
};
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
  virtual void UpdateDisplayObject() throw();
  void SetWidgetDisplayEnabled(bool aEnabled) throw();
  char componentState[0xf8 - 0xb0];
};
class PowerArmorGeometry {
public:
  bool GetPowerArmorShouldBeVisible() const throw();
};
extern PowerArmorGeometry* BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry;

template <class T> struct UniquePtr {
  T* ptr;
  T* get() const throw() { return ptr; }
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T& operator[](unsigned i) throw() { return static_cast<T*>(data)[i]; }
};

class HUDActiveEffectsDisplay : public HUDComponentBase {
public:
  BSTValueEventSink<PlayerActiveEffectIconsEvent> CurrentActiveEffectIcons;
  BSGFxShaderFXTarget ClipHolderInternal_mc;
  BSTArray<UniquePtr<BSGFxShaderFXTarget> > ActiveEffectClipsA;
  const char* ClipFlashClass;
  const unsigned int MaxNumClips;
  const float ClipHeight;
  const float ClipSpacer;
  bool bInPowerArmorMode;

private:
  virtual void UpdateDisplayObject() throw();
  void SetIconColor(BSGFxShaderFXTarget& arClip, EffectIconColor eColor) throw();
};

// src: PC_PDB_2019 0x140a06fb0
void HUDActiveEffectsDisplay::UpdateDisplayObject()
{
  HUDComponentBase::UpdateDisplayObject();
  BSTValueEventSinkData<PlayerActiveEffectIcons> sinkCopy(CurrentActiveEffectIcons.ConsumeData());
  if (sinkCopy.changed) {
    bool bhasIcons = sinkCopy.value.engaged && sinkCopy.value->HasIcons();
    SetWidgetDisplayEnabled(bhasIcons);
    BSScrapArray<ActiveEffectIcon> effectIconsA;
    if (bhasIcons)
      sinkCopy.value->GetIconArray(effectIconsA);
    for (unsigned int i = 0; i < ActiveEffectClipsA.size; ++i) {
      BSGFxShaderFXTarget* pclip = ActiveEffectClipsA[i].get();
      if (i < effectIconsA.size) {
        ActiveEffectIcon& icon = effectIconsA[effectIconsA.size - i - 1];
        pclip->SetMemberUInt("IconFrame", icon.uiFrame);
        SetIconColor(*pclip, (EffectIconColor)icon.eColor);
      } else {
        pclip->SetMemberUInt("IconFrame", 1);
      }
    }
  }
  bool bvisible = BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry->GetPowerArmorShouldBeVisible();
  if (bInPowerArmorMode != bvisible) {
    bInPowerArmorMode = bvisible;
    SetMemberBool("bInPowerArmorMode", bvisible);
  }
}
}   // namespace ns_HUDActiveEffectsDisplay_UpdateDisplayObject

// @f4 0x140a07190  game/interface/hud/HUDActiveEffectsDisplay.cpp:71
// Does nothing (an empty override or callback).
void HUDActiveEffectsDisplay_SetColor()
{
}

// @f4 0x140a071a0  game/interface/hud/HUDActiveEffectsDisplay.cpp:80
namespace ns_HUDActiveEffectsDisplay_SetIconColor {
enum EffectIconColor
{
    EFFECT_ICON_COLOR_DEFAULT = 0,
    EFFECT_ICON_COLOR_POSITIVE = 1,
    EFFECT_ICON_COLOR_NEGATIVE = 2,
    EFFECT_ICON_COLOR_WARNING = 3
};

enum HUDColorTypes
{
    HUD_COLOR_TYPE_STANDARD = 2,
    HUD_COLOR_TYPE_WARNING = 5
};

class BSGFxShaderFXTarget
{
public:
    void CreateAndSetFiltersToHUD(HUDColorTypes aType, float afBrightness);
    void CreateAndSetFiltersToColor(unsigned int auiR, unsigned int auiG, unsigned int auiB, float afBrightness);
};

class HUDActiveEffectsDisplay
{
private:
    void SetIconColor(BSGFxShaderFXTarget& arClip, EffectIconColor eColor);
};

extern unsigned int iDialogueSC_Easy_TintR_uValue_str;
extern unsigned int iDialogueSC_Easy_TintG_uValue_str;
extern unsigned int iDialogueSC_Easy_TintB_uValue_str;
extern unsigned int iDialogueSC_Med_TintR_uValue_str;
extern unsigned int iDialogueSC_Med_TintG_uValue_str;
extern unsigned int iDialogueSC_Med_TintB_uValue_str;

// src: PC_PDB_2019 0x140a071a0
void HUDActiveEffectsDisplay::SetIconColor(BSGFxShaderFXTarget& arClip, EffectIconColor eColor)
{
    switch (eColor)
    {
    case EFFECT_ICON_COLOR_DEFAULT:
        arClip.CreateAndSetFiltersToHUD(HUD_COLOR_TYPE_STANDARD, 1.0f);
        break;
    case EFFECT_ICON_COLOR_POSITIVE:
        arClip.CreateAndSetFiltersToColor(iDialogueSC_Easy_TintR_uValue_str, iDialogueSC_Easy_TintG_uValue_str, iDialogueSC_Easy_TintB_uValue_str, 1.0f);
        break;
    case EFFECT_ICON_COLOR_NEGATIVE:
        arClip.CreateAndSetFiltersToColor(iDialogueSC_Med_TintR_uValue_str, iDialogueSC_Med_TintG_uValue_str, iDialogueSC_Med_TintB_uValue_str, 1.0f);
        break;
    case EFFECT_ICON_COLOR_WARNING:
        arClip.CreateAndSetFiltersToHUD(HUD_COLOR_TYPE_WARNING, 1.0f);
        break;
    default:
        break;
    }
}
}   // namespace ns_HUDActiveEffectsDisplay_SetIconColor

// @f4 0x140a07260  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDActiveEffectsDisplay_lambda_1c79e480_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDActiveEffectsDisplay_lambda_1c79e480_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDActiveEffectsDisplay_lambda_1c79e480_operator_call

// @f4 0x140a072e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDActiveEffectsDisplay_lambda_72808d3d_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDActiveEffectsDisplay_lambda_72808d3d_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDActiveEffectsDisplay_lambda_72808d3d_operator_call

// @f4 0x140a07370  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDActiveEffectsDisplay_lambda_245eefe2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDActiveEffectsDisplay_lambda_245eefe2_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDActiveEffectsDisplay_lambda_245eefe2_operator_call

// @f4 0x140a073c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDActiveEffectsDisplay_lambda_245eefe2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDActiveEffectsDisplay_lambda_245eefe2_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDActiveEffectsDisplay_lambda_245eefe2_helper_func_cdecl

// @f4 0x140a07440  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDActiveEffectsDisplay_lambda_da5c692c_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDActiveEffectsDisplay_lambda_da5c692c_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDActiveEffectsDisplay_lambda_da5c692c_operator_call

// @f4 0x140a07460  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDActiveEffectsDisplay_lambda_da5c692c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDActiveEffectsDisplay_lambda_da5c692c_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDActiveEffectsDisplay_lambda_da5c692c_helper_func_cdecl

// @f4 0x140a07490  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_unique_ptr_BSGFxShaderFXTarget {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_unique_ptr_BSGFxShaderFXTarget(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_unique_ptr_BSGFxShaderFXTarget

// @f4 0x140a07660  bscore/bstarrayalg.h:197
namespace ns_Find_PlayerActiveEffectIconsEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_PlayerActiveEffectIconsEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerActiveEffectIconsEvent_ArrayEqualFunctor

// @f4 0x140a076b0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PlayerActiveEffectIconsEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_PlayerActiveEffectIconsEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_PlayerActiveEffectIconsEvent

// @f4 0x140a07700  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_ArrayEqualFunctor

// @f4 0x140a07750  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_PlayerActiveEffectIconsEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_BSTValueRequestEvent_PlayerActiveEffectIconsEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_PlayerActiveEffectIconsEvent

// @f4 0x140a077a0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_PlayerActiveEffectIconsEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_PlayerActiveEffectIconsEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerActiveEffectIconsEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTGlobalEvent_PlayerActiveEffectIconsEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent = BSTGlobalEvent_EventSource_PlayerActiveEffectIconsEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerActiveEffectIconsEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_PlayerActiveEffectIconsEvent

// @f4 0x140a077d0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_PlayerActiveEffectIconsEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_PlayerActiveEffectIconsEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerActiveEffectIconsEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_PlayerActiveEffectIconsEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent = BSTGlobalEvent_EventSource_ctor_PlayerActiveEffectIconsEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerActiveEffectIconsEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_PlayerActiveEffectIconsEvent

// @f4 0x140a07800  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_PlayerActiveEffectIconsEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_PlayerActiveEffectIconsEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerActiveEffectIconsEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_EventSource_PlayerActiveEffectIconsEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent = BSTGlobalEvent_EventSource_PlayerActiveEffectIconsEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerActiveEffectIconsEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_PlayerActiveEffectIconsEvent

// @f4 0x140a07830  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PlayerActiveEffectIconsEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_PlayerActiveEffectIconsEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerActiveEffectIconsEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PlayerActiveEffectIconsEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent = BSTGlobalEvent_EventSource_ctor_PlayerActiveEffectIconsEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerActiveEffectIconsEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PlayerActiveEffectIconsEvent

// @f4 0x140a07860  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PlayerActiveEffectIconsEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_PlayerActiveEffectIconsEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_PlayerActiveEffectIconsEvent_ArrayEqualFunctor

// @f4 0x140a078c0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PlayerActiveEffectIconsEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_PlayerActiveEffectIconsEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_PlayerActiveEffectIconsEvent

// @f4 0x140a07920  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_ArrayEqualFunctor

// @f4 0x140a07980  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_PlayerActiveEffectIconsEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_PlayerActiveEffectIconsEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_PlayerActiveEffectIconsEvent

// @f4 0x140a079e0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_PlayerActiveEffectIconsEvent {
// 0x140a079e0: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerActiveEffectIconsEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" void* BSTGlobalEvent_EventSource_ctor_PlayerActiveEffectIconsEvent(void*, void*);
extern "C" void BSTEventSource_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_Notify(void*, void*);

void BSTGlobalEvent_Notify_BSTValueRequestEvent_PlayerActiveEffectIconsEvent(void* arEvent) {
    void* p = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent;
    if (!p) {
        p = BSTGlobalEvent_EventSource_ctor_PlayerActiveEffectIconsEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerActiveEffectIconsEvent, (char*)BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent = p;
    }
    BSTEventSource_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_Notify((char*)p + 0x10, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_PlayerActiveEffectIconsEvent

// @f4 0x140a07a30  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_PlayerActiveEffectIconsEvent {
struct RegistryData
{
    void* lock;
};
struct RegistryKey;
struct RegistryStorage;
struct RegistrySource
{
    void* dispatch;
    uint64_t state;
    RegistryKey* key;
};
struct Registry
{
    void* dispatch;
    uint64_t state;
    RegistryData data;
};
struct RegistryListener;

extern Registry* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;
extern RegistrySource* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern RegistryStorage BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerActiveEffectIconsEvent;

Registry* BSTGlobalEvent_EventSource_PlayerActiveEffectIconsEvent_ctor(RegistryStorage* storage, RegistryKey** key);
void BSTEventSource_PlayerActiveEffectIconsEvent_RegisterSink(RegistryData* data, RegistryListener* listener);

void BSTGlobalEvent_RegisterSink_PlayerActiveEffectIconsEvent(RegistryListener* apSink)
{
    Registry* registry = BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;
    if (!registry)
    {
        registry = BSTGlobalEvent_EventSource_PlayerActiveEffectIconsEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerActiveEffectIconsEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->key);
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent = registry;
    }
    return BSTEventSource_PlayerActiveEffectIconsEvent_RegisterSink(&registry->data, apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_PlayerActiveEffectIconsEvent

// @f4 0x140a07aa0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_ActiveEffectIcon_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_ActiveEffectIcon_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_ActiveEffectIcon_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_ActiveEffectIcon_ctor

// @f4 0x140a07ad0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_PlayerActiveEffectIconsEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_PlayerActiveEffectIconsEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_PlayerActiveEffectIconsEvent

// @f4 0x140a07af0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_PlayerActiveEffectIconsEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_PlayerActiveEffectIconsEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_PlayerActiveEffectIconsEvent

// @f4 0x140a07b10  bscore/BSTArray.inl:43
namespace ns_BSTArray_ActiveEffectIcon_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_ActiveEffectIcon_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_ActiveEffectIcon_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_ActiveEffectIcon_BSScrapArrayAllocator_ctor

// @f4 0x140a07b40  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_unique_ptr_BSGFxShaderFXTarget {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_unique_ptr_BSGFxShaderFXTarget(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_unique_ptr_BSGFxShaderFXTarget

// @f4 0x140a07b90  bscore/bstevent.h:126
namespace ns_BSTEventSource_PlayerActiveEffectIconsEvent_ctor {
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
struct LockedLists140A07B90 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A07B90();
};

// Starts unlocked with empty lists.
LockedLists140A07B90::LockedLists140A07B90() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PlayerActiveEffectIconsEvent_ctor

// @f4 0x140a07c00  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_ctor {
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
struct LockedLists140A07C00 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A07C00();
};

// Starts unlocked with empty lists.
LockedLists140A07C00::LockedLists140A07C00() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_ctor

// @f4 0x140a07c70  bscore/BSTOptional.h:142
namespace ns_BSTOptional_PlayerActiveEffectIcons_ctor_HUDActiveEffectsDisplay {
// src: reasoned name. An optional value with its flag at +0x20.
struct OptionalCopiedF20 {
    char value[0x20];  // 00
    bool present;       // 20
};

void PlayerActiveEffectIcons_ctor(OptionalCopiedF20* optional, const OptionalCopiedF20* other);  // copy-constructs the value

// src: reasoned name (one instance of an optional copy constructor template). Starts empty and copies the other
// value when it holds one.
OptionalCopiedF20* BSTOptional_PlayerActiveEffectIcons_ctor_HUDActiveEffectsDisplay(OptionalCopiedF20* optional, const OptionalCopiedF20* arRHS)
{
    optional->present = false;
    if (arRHS->present) {
        PlayerActiveEffectIcons_ctor(optional, arRHS);
        optional->present = true;
    }
    return optional;
}
}   // namespace ns_BSTOptional_PlayerActiveEffectIcons_ctor_HUDActiveEffectsDisplay

// @f4 0x140a07d90  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_PlayerActiveEffectIconsEvent_ctor {
// vtable of BSTValueEventSink<PlayerActiveEffectIconsEvent> (src: RTTI)
extern const void* const BSTValueEventSink_PlayerActiveEffectIconsEvent_vftable[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot {
    const void* const* vtable;
    SinkVtableSlot() : vtable(BSTValueEventSink_PlayerActiveEffectIconsEvent_vftable) {}
};

// BSTValueEventSink<PlayerActiveEffectIconsEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_PlayerActiveEffectIconsEvent {
public: // members
    BSTValueEventSink_PlayerActiveEffectIconsEvent();

    SinkVtableSlot vtable;
    uint8_t value[0x20];
    SinkFlag hasValue;
    uint8_t pad29[7];
    SinkFlag pending;
    uint8_t pad31[7];
    SinkLock lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerActiveEffectIconsEvent[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerActiveEffectIconsEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
char* BSTGlobalEvent_EventSource_PlayerActiveEffectIconsEvent_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_PlayerActiveEffectIconsEvent(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_PlayerActiveEffectIconsEvent_RegisterSink(void* source, BSTValueEventSink_PlayerActiveEffectIconsEvent* sink);
void BSTEventSource_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_Notify(void* source, BSTValueEventSink_PlayerActiveEffectIconsEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<PlayerActiveEffectIconsEvent> (registers with the value event source)
BSTValueEventSink_PlayerActiveEffectIconsEvent::BSTValueEventSink_PlayerActiveEffectIconsEvent()
{
    char* source = BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;
    if (!source) {
        source = BSTGlobalEvent_EventSource_PlayerActiveEffectIconsEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerActiveEffectIconsEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent = source;
    }
    BSTEventSource_PlayerActiveEffectIconsEvent_RegisterSink(source + 0x10, this);
    BSTValueEventSink_PlayerActiveEffectIconsEvent* self = this;
    char* requests = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_PlayerActiveEffectIconsEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerActiveEffectIconsEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent = requests;
    }
    BSTEventSource_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_Notify(requests + 0x10, &self);
}
}   // namespace ns_BSTValueEventSink_PlayerActiveEffectIconsEvent_ctor

// @f4 0x140a07fe0
namespace ns_BSTValueEventSink_BSTEventValueData_ctor_PlayerActiveEffectIconsEvent {
// src: reasoned name. An optional 0x20-byte value (flag at +0x20) followed by a byte at +0x28.
struct OptionalWithByte_20_28 {
    char value[0x20];      // 00
    bool present;           // 20
    char unk21[0x7];  // 21
    uint8_t trailing;       // 28
};

void PlayerActiveEffectIcons_ctor(OptionalWithByte_20_28* optional, const OptionalWithByte_20_28* other);  // copy-constructs the value

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the optional
// value when the other has one, then the trailing byte; returns the copy.
OptionalWithByte_20_28* BSTValueEventSink_BSTEventValueData_ctor_PlayerActiveEffectIconsEvent(OptionalWithByte_20_28* optional, const OptionalWithByte_20_28* other)
{
    optional->present = false;
    if (other->present) {
        PlayerActiveEffectIcons_ctor(optional, other);
        optional->present = true;
    }
    optional->trailing = other->trailing;
    return optional;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_ctor_PlayerActiveEffectIconsEvent

// @f4 0x140a08030
namespace ns_Scaleform_ArrayBase_dtor_MemberValue {
void Scaleform_ConstructorCPP_Scaleform_GFx_MemberValue_DestructArray(void* first, void* second);

struct MemoryHeap
{
    virtual void unknown000();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown048();
    virtual void unknown050();
    virtual void Realloc();
    virtual void Free(void* entry);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_dtor_MemberValue(ObjectData* object)
{
    Scaleform_ConstructorCPP_Scaleform_GFx_MemberValue_DestructArray(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        Scaleform_Memory_pGlobalHeap->Free(entry);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_MemberValue

// @f4 0x140a08070
namespace ns_Scaleform_ArrayCPP_dtor_MemberValue {
// src: reasoned name (Scaleform::MemoryHeap, seen through the global heap pointer). Free is vtable slot 12; the
// slots before it are not modelled.
class MemoryHeap {
public:
    virtual void Unknown00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Realloc();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap (reasoned name)

// src: reasoned name (Scaleform::ArrayDataBase): the block of items and how many there are.
struct ScaleformArrayData {
    void* data;     // 00
    uint64_t size;  // 08
};

void Scaleform_ConstructorCPP_Scaleform_GFx_MemberValue_DestructArray(void* items, uint64_t count);  // destroys count items

// src: reasoned name (Scaleform::ArrayDataBase<T>::~ArrayDataBase, one instance of the template, written out as a
// free function). Destroys the items, then frees the block to the global heap when there is one.
void Scaleform_ArrayCPP_dtor_MemberValue(ScaleformArrayData* array)
{
    Scaleform_ConstructorCPP_Scaleform_GFx_MemberValue_DestructArray(array->data, array->size);
    if (array->data) {
        Scaleform_Memory_pGlobalHeap->Free(array->data);
    }
}
}   // namespace ns_Scaleform_ArrayCPP_dtor_MemberValue

// @f4 0x140a080b0
namespace ns_Scaleform_ArrayData_dtor_MemberValue {
// src: reasoned name (Scaleform::MemoryHeap, seen through the global heap pointer). Free is vtable slot 12; the
// slots before it are not modelled.
class MemoryHeap {
public:
    virtual void Unknown00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Realloc();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap (reasoned name)

// src: reasoned name (Scaleform::ArrayDataBase): the block of items and how many there are.
struct ScaleformArrayData {
    void* data;     // 00
    uint64_t size;  // 08
};

void Scaleform_ConstructorCPP_Scaleform_GFx_MemberValue_DestructArray(void* items, uint64_t count);  // destroys count items

// src: reasoned name (Scaleform::ArrayDataBase<T>::~ArrayDataBase, one instance of the template, written out as a
// free function). Destroys the items, then frees the block to the global heap when there is one.
void Scaleform_ArrayData_dtor_MemberValue(ScaleformArrayData* array)
{
    Scaleform_ConstructorCPP_Scaleform_GFx_MemberValue_DestructArray(array->data, array->size);
    if (array->data) {
        Scaleform_Memory_pGlobalHeap->Free(array->data);
    }
}
}   // namespace ns_Scaleform_ArrayData_dtor_MemberValue

// @f4 0x140a080f0  Scaleform/src/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_MemberValue {
// src: reasoned name (Scaleform::MemoryHeap, seen through the global heap pointer). Free is vtable slot 12; the
// slots before it are not modelled.
class MemoryHeap {
public:
    virtual void Unknown00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Realloc();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap (reasoned name)

// src: reasoned name (Scaleform::ArrayDataBase): the block of items and how many there are.
struct ScaleformArrayData {
    void* data;     // 00
    uint64_t size;  // 08
};

void Scaleform_ConstructorCPP_Scaleform_GFx_MemberValue_DestructArray(void* items, uint64_t count);  // destroys count items

// src: reasoned name (Scaleform::ArrayDataBase<T>::~ArrayDataBase, one instance of the template, written out as a
// free function). Destroys the items, then frees the block to the global heap when there is one.
void Scaleform_ArrayDataBase_dtor_MemberValue(ScaleformArrayData* array)
{
    Scaleform_ConstructorCPP_Scaleform_GFx_MemberValue_DestructArray(array->data, array->size);
    if (array->data) {
        Scaleform_Memory_pGlobalHeap->Free(array->data);
    }
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_MemberValue

// @f4 0x140a08130
namespace ns_BSScrapArray_ActiveEffectIcon_dtor {
struct ActiveEffectIcon;  // ActiveEffectIcon
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<ActiveEffectIcon, BSScrapArrayAllocator>
struct ActiveEffectIconArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_ActiveEffectIcon_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void ActiveEffectIconArrayScrap::BSScrapArray_ActiveEffectIcon_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_ActiveEffectIcon_dtor

// @f4 0x140a08160  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_PlayerActiveEffectIconsEvent {
struct BSTEventSinkPlayerActiveEffectIconsEvent;  // BSTEventSink<PlayerActiveEffectIconsEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActiveEffectIconsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_PlayerActiveEffectIconsEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerActiveEffectIconsEventPtrArray::BSTArray_dtor_BSTEventSink_PlayerActiveEffectIconsEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_PlayerActiveEffectIconsEvent

// @f4 0x140a081a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_PlayerActiveEffectIconsEvent {
struct BSTEventSinkBSTValueRequestEventPlayerActiveEffectIconsEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerActiveEffectIconsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_PlayerActiveEffectIconsEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPlayerActiveEffectIconsEventPtrArray::BSTArray_dtor_BSTValueRequestEvent_PlayerActiveEffectIconsEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_PlayerActiveEffectIconsEvent

// @f4 0x140a081e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_ActiveEffectIcon_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_ActiveEffectIcon_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_ActiveEffectIcon_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_ActiveEffectIcon_BSScrapArrayAllocator_dtor

// @f4 0x140a08210  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_unique_ptr_BSGFxShaderFXTarget {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_dtor(BSTArrayBase* base);                  // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// src: reasoned name (the destructor of a BSTArray that owns its items, one instance of the template, written out
// as a free function). Deletes every item, frees the block, then runs the base destructors.
void BSTArray_dtor_unique_ptr_BSGFxShaderFXTarget(OwnedItemArray* array)
{
    BSGFxShaderFXTarget** items = static_cast<BSGFxShaderFXTarget**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        array->Deallocate();
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace ns_BSTArray_dtor_unique_ptr_BSGFxShaderFXTarget

// @f4 0x140a082b0
namespace ns_BSTEventSource_PlayerActiveEffectIconsEvent_dtor {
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
    void BSTEventSource_PlayerActiveEffectIconsEvent_dtor();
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

void ObjectStub::BSTEventSource_PlayerActiveEffectIconsEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_PlayerActiveEffectIconsEvent_dtor

// @f4 0x140a08350
namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_dtor {
struct ArrayStorage {
    void* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

extern "C" {
    void BSTArrayHeapAllocator_Deallocate(ArrayStorage*);
    void BSTArrayBase_dtor(uint32_t*);
    void BSTArrayHeapAllocator_dtor(ArrayStorage*);
}

struct ArrayGroup {
    void* dispatch;
    ArrayStorage primary;
    ArrayStorage secondary;
    ArrayStorage pending;
};

inline void DestroyArray(ArrayStorage& storage)
{
    if (storage.entries) {
        BSTArrayHeapAllocator_Deallocate(&storage);
        storage.count = 0;
    }
    BSTArrayBase_dtor(&storage.count);
    BSTArrayHeapAllocator_dtor(&storage);
}

void BSTEventSource_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_dtor(ArrayGroup* group)
{
    DestroyArray(group->pending);
    DestroyArray(group->secondary);
    DestroyArray(group->primary);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_dtor

// @f4 0x140a084b0
namespace ns_BSTGlobalEvent_EventSource_PlayerActiveEffectIconsEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;

struct EventSource140a084b0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_PlayerActiveEffectIconsEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_PlayerActiveEffectIconsEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a084b0::BSTGlobalEvent_EventSource_PlayerActiveEffectIconsEvent_dtor()
{
    BSTEventSource_PlayerActiveEffectIconsEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerActiveEffectIconsEvent_dtor

// @f4 0x140a084e0
namespace ns_BSTGlobalEvent_EventSource_dtor_PlayerActiveEffectIconsEvent {
struct RegisteredObject140a084e0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent;

void BSTGlobalEvent_EventSource_dtor_PlayerActiveEffectIconsEvent(RegisteredObject140a084e0* self)
{
    BSTEventSource_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_PlayerActiveEffectIconsEvent

// @f4 0x140a08520
namespace ns_BSGFxDisplayObject_DisplayObjectInit_dtor {
struct DisplayObjectInit;

void Scaleform_ConstructorCPP_Scaleform_GFx_MemberValue_DestructArray(void* owner, void* pending);
void BSFixedStringCS_dtor(void* object);

struct MemoryHeap
{
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* object);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct DisplayObjectInit
{
    uint8_t unk00[0xe0];
    uint8_t unkE0[0x08];
    uint8_t unkE8[0x10];
    void* initArgs_Data_Data;
    void* initArgs_Data_Size;
};

void BSGFxDisplayObject_DisplayObjectInit_dtor(DisplayObjectInit* node)
{
    Scaleform_ConstructorCPP_Scaleform_GFx_MemberValue_DestructArray(node->initArgs_Data_Data, node->initArgs_Data_Size);

    if (node->initArgs_Data_Data)
        Scaleform_Memory_pGlobalHeap->Free(node->initArgs_Data_Data);

    BSFixedStringCS_dtor(node->unkE8);
    BSFixedStringCS_dtor(node->unkE0);
}
}   // namespace ns_BSGFxDisplayObject_DisplayObjectInit_dtor

// @f4 0x140a08610
namespace ns_Scaleform_GFx_MemberValue_dtor {
class MemoryHeap
{
public:
    virtual void v0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void v9();
    virtual void v10();
    virtual void Realloc();
    virtual void Free(void* apMemory);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{

struct StringNode
{
    void* pData;
    volatile long RefCount;
};

// src: Scaleform GFx 4 SDK (layout)
class String
{
public:
    ~String() throw()
    {
        StringNode* node = (StringNode*)(pData & ~(uintptr_t)3);
        if (_InterlockedDecrement(&node->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(node);
    }

    uintptr_t pData;
};

namespace GFx
{

class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VTC_ManagedBit = 0x40
    };

    class ObjectInterface
    {
    public:
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data) throw();   // ObjectRelease
    };

    Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value() throw()
    {
        if (IsManagedValue())
        {
            pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, mValue);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return ((uint32_t)Type >> 6) & 1; }

    ObjectInterface* pObjectInterface;  // 0x00
    ValueType Type;                     // 0x08
    void* mValue;                       // 0x10
};

struct MemberValue
{
    String Key;
    Value mValue;

    ~MemberValue() throw();
};

}
}

// src: PC_PDB_2019 0x140a08610
Scaleform::GFx::MemberValue::~MemberValue() throw()
{
}
}   // namespace ns_Scaleform_GFx_MemberValue_dtor

// @f4 0x140a08670
namespace ns_Scaleform_GFx_MemberValueSet_dtor {
// src: reasoned name (Scaleform::MemoryHeap, seen through the global heap pointer). Free is vtable slot 12; the
// slots before it are not modelled.
class MemoryHeap {
public:
    virtual void Unknown00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Realloc();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap (reasoned name)

// src: reasoned name (Scaleform::ArrayDataBase): the block of items and how many there are.
struct MemberValueSet {
    void* Data_Data;     // 00
    uint64_t Data_Size;  // 08
};

void Scaleform_ConstructorCPP_Scaleform_GFx_MemberValue_DestructArray(void* items, uint64_t count);  // destroys count items

// src: reasoned name (Scaleform::ArrayDataBase<T>::~ArrayDataBase, one instance of the template, written out as a
// free function). Destroys the items, then frees the block to the global heap when there is one.
void Scaleform_GFx_MemberValueSet_dtor(MemberValueSet* array)
{
    Scaleform_ConstructorCPP_Scaleform_GFx_MemberValue_DestructArray(array->Data_Data, array->Data_Size);
    if (array->Data_Data) {
        Scaleform_Memory_pGlobalHeap->Free(array->Data_Data);
    }
}
}   // namespace ns_Scaleform_GFx_MemberValueSet_dtor

// @f4 0x140a087d0
namespace ns_BSTEventSink_PlayerActiveEffectIconsEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct PlayerActiveEffectIconsEvent;

// src: RTTI (BSTEventSink<PlayerActiveEffectIconsEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_PlayerActiveEffectIconsEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<PlayerActiveEffectIconsEvent>::BSTEventSink_PlayerActiveEffectIconsEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_PlayerActiveEffectIconsEvent_scalar_deleting_dtor

// @f4 0x140a08820
namespace ns_BSTValueEventSink_PlayerActiveEffectIconsEvent_scalar_deleting_dtor {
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

// src: RTTI (PlayerActiveEffectIconsEvent): the event, seen only as its 0x20 bytes.
struct PlayerActiveEffectIconsEvent {
public:
    char unk[0x20];
};

struct LazyResult;
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;  // the event's value source (declared as elsewhere in this unit)

void BSTEventSource_PlayerActiveEffectIconsEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<PlayerActiveEffectIconsEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent) {
        BSTEventSource_PlayerActiveEffectIconsEvent_UnregisterSink(reinterpret_cast<BSTValueEventSourceSingleton<PlayerActiveEffectIconsEvent>*>(BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent)->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<PlayerActiveEffectIconsEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<PlayerActiveEffectIconsEvent>* BSTValueEventSink_PlayerActiveEffectIconsEvent_scalar_deleting_dtor(BSTValueEventSink<PlayerActiveEffectIconsEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<PlayerActiveEffectIconsEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_PlayerActiveEffectIconsEvent_scalar_deleting_dtor

// @f4 0x140a088b0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_PlayerActiveEffectIconsEvent {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_PlayerActiveEffectIconsEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfPlayerActiveEffectIconsEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfPlayerActiveEffectIconsEvent(void* object, uint32_t flags) {
    BSTEventSource_PlayerActiveEffectIconsEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_PlayerActiveEffectIconsEvent

// @f4 0x140a08920
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_PlayerActiveEffectIconsEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent;

struct EventSource140a08920 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a08920* BSTGlobalEvent_EventSource_scalar_deleting_dtor_PlayerActiveEffectIconsEvent(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a08920* EventSource140a08920::BSTGlobalEvent_EventSource_scalar_deleting_dtor_PlayerActiveEffectIconsEvent(uint32_t flags)
{
    BSTEventSource_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent = NULL;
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
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_PlayerActiveEffectIconsEvent

// @f4 0x140a08990
namespace ns_std_unique_ptr_scalar_deleting_dtor_BSGFxShaderFXTarget {
// src: reasoned name. An object owned outright and deleted through its virtual destructor.
class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();
};

// src: reasoned name (a unique-pointer holder: one owned object).
struct OwnedObjectHolder {
    BSGFxShaderFXTarget* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one owned object, written out).
// Deletes the object, and returns the holder's memory to the engine heap when bit 0 of flags is set.
OwnedObjectHolder* std_unique_ptr_scalar_deleting_dtor_BSGFxShaderFXTarget(OwnedObjectHolder* holder, uint32_t flags)
{
    if (holder->object) {
        delete holder->object;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_std_unique_ptr_scalar_deleting_dtor_BSGFxShaderFXTarget

// @f4 0x140a08a00
namespace ns_HUDActiveEffectsDisplay_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDActiveEffectsDisplay_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDActiveEffectsDisplay_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDActiveEffectsDisplay_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDActiveEffectsDisplay_scalar_deleting_dtor

// @f4 0x140a08a60
namespace ns_Scaleform_GFx_MemberValue_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140a08a60
// Scaleform::GFx::MemberValue::`scalar deleting destructor'

namespace Scaleform {

class String;

namespace GFx {

class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    ObjectInterface* pObj;    // +0x00
    unsigned int     flags;   // +0x08
    unsigned int     pad0;    // +0x0c
    void*            handle;  // +0x10
};

// The string node whose low pointer bits tag the value.
struct StringNode
{
    unsigned __int64 pad00;    // +0x00
    long             RefCount; // +0x08
};

class MemberValue
{
public:
    Scaleform::String* Key;       // +0x00
    Scaleform::GFx::Value mValue; // +0x08
};

} // namespace GFx
} // namespace Scaleform

extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void MemoryManager_Deallocate(char* mgr, void* p, bool aligned);
extern "C" void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern unsigned int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];

// src: PC_PDB_2019 0x140a08a60
void* Scaleform_GFx_MemberValue_scalar_deleting_dtor(void* pthis, unsigned int flags)
{
    char* self = (char*)pthis;
    Scaleform::GFx::Value* val = (Scaleform::GFx::Value*)(self + 8);

    unsigned int tf = val->flags;
    if (((tf >> 6) & 1) ? true : false)
    {
        val->pObj->ObjectRelease(val, val->handle);
        val->pObj = 0;
    }
    val->flags = 0;

    Scaleform::GFx::StringNode* node =
        (Scaleform::GFx::StringNode*)(*(unsigned __int64*)self & ~3ULL);
    if (!_InterlockedDecrement(&node->RefCount))
    {
        // The global allocator's release sits at vtable slot 0x60.
        void** vt = *(void***)Scaleform_Memory_pGlobalHeap;
        ((void (*)(void*, void*))vt[12])(Scaleform_Memory_pGlobalHeap, node);
    }

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pthis, false);
    }
    return pthis;
}
}   // namespace ns_Scaleform_GFx_MemberValue_scalar_deleting_dtor

// @f4 0x140a08b00  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTEventSink_PlayerActiveEffectIconsEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_PlayerActiveEffectIconsEvent(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_BSTEventSink_PlayerActiveEffectIconsEvent

// @f4 0x140a08b60  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTValueRequestEvent_PlayerActiveEffectIconsEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTValueRequestEvent_PlayerActiveEffectIconsEvent(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_BSTValueRequestEvent_PlayerActiveEffectIconsEvent

// @f4 0x140a08bc0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_PlayerActiveEffectIconsEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTEventSink_PlayerActiveEffectIconsEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_PlayerActiveEffectIconsEvent

// @f4 0x140a08c00  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_PlayerActiveEffectIconsEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTValueRequestEvent_PlayerActiveEffectIconsEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_PlayerActiveEffectIconsEvent

// @f4 0x140a08c40  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_unique_ptr_BSGFxShaderFXTarget {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_unique_ptr_BSGFxShaderFXTarget(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_unique_ptr_BSGFxShaderFXTarget

// @f4 0x140a08c80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_PlayerActiveEffectIconsEvent {
struct BSTEventSinkPlayerActiveEffectIconsEvent;  // BSTEventSink<PlayerActiveEffectIconsEvent>

// BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActiveEffectIconsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerActiveEffectIconsEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_PlayerActiveEffectIconsEvent

// @f4 0x140a08cb0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_PlayerActiveEffectIconsEvent {
struct BSTEventSinkBSTValueRequestEventPlayerActiveEffectIconsEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerActiveEffectIconsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventPlayerActiveEffectIconsEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_PlayerActiveEffectIconsEvent

// @f4 0x140a08ce0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ActiveEffectIcon_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_ActiveEffectIcon_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_ActiveEffectIcon_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_ActiveEffectIcon_BSScrapArrayAllocator_Clear

// @f4 0x140a08d10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_unique_ptr_BSGFxShaderFXTarget {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (the clear of a BSTArray that owns its items, one instance of the template). Deletes every
// item, frees the block when asked to, and empties the array.
void BSTArray_Clear_BSGFxShaderFXTarget(OwnedItemArray* array, bool abFreeMemory)
{
    BSGFxShaderFXTarget** items = static_cast<BSGFxShaderFXTarget**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        if (abFreeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_unique_ptr_BSGFxShaderFXTarget

// @f4 0x140a08e60  bscore/BSTOptional.h:348
namespace ns_BSTOptional_PlayerActiveEffectIcons_Create {
// An object that carries its prepared state in a flag at 0x20.
struct PreparedObject
{
    char unk00[0x20];
    bool prepared;
};

// Fills in the object's tracked state.
void PlayerActiveEffectIcons_ctor(PreparedObject* object);

// Prepares the object when it is there and marks it prepared.
void BSTOptional_PlayerActiveEffectIcons_Create(PreparedObject* object)
{
    if (object != NULL)
        PlayerActiveEffectIcons_ctor(object);
    object->prepared = true;
}
}   // namespace ns_BSTOptional_PlayerActiveEffectIcons_Create

// @f4 0x140a08eb0  Scaleform/src/kernel/sf_allocator.h:438
namespace ns_Scaleform_ConstructorCPP_Scaleform_GFx_MemberValue_DestructArray {
// addr: 0x140a08eb0
// src: reasoned; PC_PDB_2019 0x140a08eb0 (Scaleform::ConstructorCPP<Scaleform::GFx::MemberValue>::DestructArray, params p, count)
class MemoryHeap {
public:
    virtual void v00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void v09();
    virtual void v0a();
    virtual void Realloc();
    virtual void Free(void* p) throw();
};
class Value;
struct ObjectInterface_140a08eb0;
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface_140a08eb0* self, Value* val, void* pobj) throw();
class Value {
public:
    ObjectInterface_140a08eb0* pObjectInterface;
    unsigned int Type;
    void* mValue;
    void* DataAux;
    ~Value() {
        bool managed = (Type & 0x40) != 0;
        if (managed) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue);
            pObjectInterface = 0;
        }
        Type = 0;
    }
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
struct StringData_140a08eb0 {
    unsigned long long Size;
    long RefCount;
};
struct String {
    unsigned long long HeapTypeBits;
    ~String() {
        StringData_140a08eb0* d = (StringData_140a08eb0*)(HeapTypeBits & ~(unsigned long long)3);
        if (_InterlockedDecrement(&d->RefCount) == 0) Scaleform_Memory_pGlobalHeap->Free(d);
    }
};
struct MemberValue {
    String Key;
    Value mValue;
};
void Scaleform_ConstructorCPP_Scaleform_GFx_MemberValue_DestructArray(MemberValue* p, unsigned long long count) {
    p += count - 1;
    for (unsigned long long i = 0; i < count; ++i, --p) p->~MemberValue();
}
}   // namespace ns_Scaleform_ConstructorCPP_Scaleform_GFx_MemberValue_DestructArray

// @f4 0x140a08f70  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_unique_ptr_BSGFxShaderFXTarget {
struct BSGFxShaderFXTarget
{
    virtual void unknown000(int value) = 0;
};

struct PointerArray
{
    BSGFxShaderFXTarget** elements;
};

void BSTArray_DestructItems_unique_ptr_BSGFxShaderFXTarget(PointerArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    BSGFxShaderFXTarget** current = array->elements + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BSGFxShaderFXTarget* object = *current;
        if (object)
            object->unknown000(1);
        ++current;
    }
}
}   // namespace ns_BSTArray_DestructItems_unique_ptr_BSGFxShaderFXTarget

// @f4 0x140a09050  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_PlayerActiveEffectIconsEvent {
// BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent();
};

extern BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent_global->~BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_PlayerActiveEffectIconsEvent

// @f4 0x140a09080  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_PlayerActiveEffectIconsEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_PlayerActiveEffectIconsEvent

// @f4 0x140a090b0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_PlayerActiveEffectIconsEvent {
// BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent();
};

extern BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent_global->~BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_PlayerActiveEffectIconsEvent

// @f4 0x140a090e0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_PlayerActiveEffectIconsEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_PlayerActiveEffectIconsEvent

// @f4 0x140a09110  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_PlayerActiveEffectIconsEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_BSTEventSink_PlayerActiveEffectIconsEvent(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_PlayerActiveEffectIconsEvent

// @f4 0x140a09140  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_PlayerActiveEffectIconsEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_BSTValueRequestEvent_PlayerActiveEffectIconsEvent(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_PlayerActiveEffectIconsEvent

// @f4 0x140a09170  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_Notify

// @f4 0x140a09530  bscore/BSTValueEvent.h:210
void BSTValueEventSink_PlayerActiveEffectIconsEvent_OnEventReceived();

int BSTValueEventSink_PlayerActiveEffectIconsEvent_ProcessEvent()
{
    BSTValueEventSink_PlayerActiveEffectIconsEvent_OnEventReceived();
    return 0;
}

// @f4 0x140a09540  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_PlayerActiveEffectIconsEvent_ProcessEvent {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_PlayerActiveEffectIconsEvent_ProcessEvent(void* source, void*, void* apEventSource) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(apEventSource, source);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerActiveEffectIconsEvent_ProcessEvent

// @f4 0x140a09580  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_PlayerActiveEffectIconsEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};



struct PlayerActiveEffectIconsEvent;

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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_global;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_global->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_global = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_PlayerActiveEffectIconsEvent

// @f4 0x140a095c0  game/interface/hud/HUDComponentBase.h:44
namespace ns_HUDComponentBase_ProcessHUDMessage {
class HUDActiveEffectsDisplay;

bool HUDComponentBase_ProcessHUDMessage(const HUDActiveEffectsDisplay*)
{
    return false;
}
}   // namespace ns_HUDComponentBase_ProcessHUDMessage

// @f4 0x140a095d0  bscore/BSTOptional.h:378
// Returns the object itself: an accessor that hands back its own address.
// src: reasoned name from what the bytes do
void* BSTOptional_PlayerActiveEffectIcons_QBuffer_HUDActiveEffectsDisplay(void* object)
{
    return object;
}

// @f4 0x140a095e0  bscore/BSTOptional.h:387
// Returns the object itself: an accessor that hands back its own address.
// src: reasoned name from what the bytes do
void* BSTOptional_PlayerActiveEffectIcons_QBuffer_HUDActiveEffectsDisplay_2(void* object)
{
    return object;
}

// @f4 0x140a095f0  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_QBuffer_BSTGlobalEvent_EventSource {
struct StaticObject;

extern StaticObject BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerActiveEffectIconsEvent;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* BSTSingletonSDMOpStaticBuffer_QBuffer_BSTGlobalEvent_EventSource()
{
    return &BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerActiveEffectIconsEvent;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_QBuffer_BSTGlobalEvent_EventSource

// @f4 0x140a09600  bscore/bstsingleton.h:212
struct StaticObject;

extern StaticObject BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerActiveEffectIconsEvent;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* BSTSingletonSDMOpStaticBuffer_QBuffer_BSTValueRequestEvent()
{
    return &BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerActiveEffectIconsEvent;
}

// @f4 0x140a09610  bscore/BSTValueEvent.h:179
// src: reasoned name. An object with a uint8_t field at +0x28.
struct FieldHolder_u8_28 {
    char unk00[0x28];
    uint8_t field;  // 28
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t BSTValueEventSink_BSTEventValueData_QEventReceived(const FieldHolder_u8_28* holder)
{
    return holder->field;
}

// @f4 0x140a09620  bscore/BSTValueEvent.h:136
// Returns the object itself: an accessor that hands back its own address.
// src: reasoned name from what the bytes do
void* BSTValueEvent_PlayerActiveEffectIcons_QEventValue(void* object)
{
    return object;
}

// @f4 0x140a09630  bscore/BSTOptional.h:337
namespace ns_BSTOptional_PlayerActiveEffectIcons_QHasValue {
// src: reasoned name. An object with a uint8_t field at +0x20.
struct FieldHolder_u8_20 {
    char unk00[0x20];
    uint8_t field;  // 20
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t BSTOptional_PlayerActiveEffectIcons_QHasValue(const FieldHolder_u8_20* holder)
{
    return holder->field;
}
}   // namespace ns_BSTOptional_PlayerActiveEffectIcons_QHasValue

// @f4 0x140a09640  bscore/BSTValueEvent.h:174
namespace ns_BSTValueEventSink_BSTEventValueData_QHasValue {
// src: reasoned name. An object with a uint8_t field at +0x20.
struct FieldHolder_u8_20 {
    char unk00[0x20];
    uint8_t field;  // 20
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t BSTValueEventSink_BSTEventValueData_QHasValue(const FieldHolder_u8_20* holder)
{
    return holder->field;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_QHasValue

// @f4 0x140a09650  bscore/bstsingleton.h:98
namespace ns_BSTSingletonSDMBase_QInitialized_BSTGlobalEvent_EventSource {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;

bool BSTSingletonSDMBase_QInitialized_BSTGlobalEvent_EventSource()
{
    return BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent != 0;
}
}   // namespace ns_BSTSingletonSDMBase_QInitialized_BSTGlobalEvent_EventSource

// @f4 0x140a09660  bscore/bstsingleton.h:98
namespace ns_BSTSingletonSDMBase_QInitialized_BSTValueRequestEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent;

bool BSTSingletonSDMBase_QInitialized_BSTValueRequestEvent()
{
    return BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent != 0;
}
}   // namespace ns_BSTSingletonSDMBase_QInitialized_BSTValueRequestEvent

// @f4 0x140a09670  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_QInstance_BSTGlobalEvent_EventSource {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;

void* BSTSingletonSDM_QInstance_BSTGlobalEvent_EventSource()
{
    return BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;
}
}   // namespace ns_BSTSingletonSDM_QInstance_BSTGlobalEvent_EventSource

// @f4 0x140a09680  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_QInstance_BSTValueRequestEvent {
// A global singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent;

// Returns the singleton stored at BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent.
void* BSTSingletonSDM_QInstance_BSTValueRequestEvent()
{
    return BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent;
}
}   // namespace ns_BSTSingletonSDM_QInstance_BSTValueRequestEvent

// @f4 0x140a09690  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_BSTGlobalEvent_EventSource {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;

void* BSTSingletonSDMBase_QInstance_BSTGlobalEvent_EventSource()
{
    return BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_BSTGlobalEvent_EventSource

// @f4 0x140a096a0  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_BSTValueRequestEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent;

void* BSTSingletonSDMBase_QInstance_BSTValueRequestEvent()
{
    return BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_BSTValueRequestEvent

// @f4 0x140a096b0  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_BSTGlobalEvent_EventSource {
struct StaticObject;

extern StaticObject BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* BSTSingletonSDMBase_QInstancePtr_BSTGlobalEvent_EventSource()
{
    return &BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_BSTGlobalEvent_EventSource

// @f4 0x140a096c0  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_BSTValueRequestEvent {
struct StaticObject;

extern StaticObject BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* BSTSingletonSDMBase_QInstancePtr_BSTValueRequestEvent()
{
    return &BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_BSTValueRequestEvent

// @f4 0x140a096d0  bscore/BSTOptional.h:327
// Returns the object it was handed unchanged.
void* BSTOptional_PlayerActiveEffectIcons_QValue_HUDActiveEffectsDisplay(void* object)
{
    return object;
}

// @f4 0x140a096e0  bscore/BSTOptional.h:316
// Returns the object it was called on unchanged.
void* BSTOptional_PlayerActiveEffectIcons_QValue_HUDActiveEffectsDisplay_2(void* self)
{
    return self;
}

// @f4 0x140a096f0  bscore/BSTValueEvent.h:167
// Returns the object pointer it is given.
void* BSTValueEventSink_BSTEventValueData_QValue(void* object)
{
    return object;
}

// @f4 0x140a09700  bscore/bstevent.h:131
namespace ns_BSTEventSource_PlayerActiveEffectIconsEvent_RegisterSink {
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
void BSTEventSource_PlayerActiveEffectIconsEvent_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_PlayerActiveEffectIconsEvent_RegisterSink

// @f4 0x140a098d0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_PlayerActiveEffectIconsEvent {
void BSTArray_RemoveFast_BSTEventSink_PlayerActiveEffectIconsEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_PlayerActiveEffectIconsEvent

// @f4 0x140a09930  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_PlayerActiveEffectIconsEvent(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140a099b0  bscore/BSTOptional.h:242
namespace ns_BSTOptional_PlayerActiveEffectIcons_SetValue {
// src: reasoned name. An optional value with its flag at +0x20.
struct OptionalAssignedF20 {
    char value[0x20];  // 00
    bool present;       // 20
};

void PlayerActiveEffectIcons_operator_assign(OptionalAssignedF20* optional, const void* value);  // assigns over the held value
void PlayerActiveEffectIcons_ctor(OptionalAssignedF20* optional, const void* value);  // constructs the value in place

// src: reasoned name (one instance of an optional assignment template). Assigns over the held value, or
// constructs it and marks it held when the optional is empty.
void BSTOptional_PlayerActiveEffectIcons_SetValue(OptionalAssignedF20* optional, const void* arValue)
{
    if (optional->present) {
        PlayerActiveEffectIcons_operator_assign(optional, arValue);
    } else {
        PlayerActiveEffectIcons_ctor(optional, arValue);
        optional->present = true;
    }
}
}   // namespace ns_BSTOptional_PlayerActiveEffectIcons_SetValue

// @f4 0x140a09a10  bscore/bstevent.h:166
namespace ns_BSTEventSource_PlayerActiveEffectIconsEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_PlayerActiveEffectIconsEvent(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_BSTEventSink_PlayerActiveEffectIconsEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_PlayerActiveEffectIconsEvent_UnregisterSink

// @f4 0x142a77e70  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDActiveEffectsDisplay {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDActiveEffectsDisplay();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDActiveEffectsDisplay() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDActiveEffectsDisplay);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDActiveEffectsDisplay

// @f4 0x142a77ea0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDActiveEffectsDisplay()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a77eb0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a77f00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActiveEffectsDisplay {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActiveEffectsDisplay;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActiveEffectsDisplay()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActiveEffectsDisplay);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActiveEffectsDisplay

// @f4 0x142a77f10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDActiveEffectsDisplay {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDActiveEffectsDisplay;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDActiveEffectsDisplay()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDActiveEffectsDisplay);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDActiveEffectsDisplay

// @f4 0x142a77f20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDActiveEffectsDisplay {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDActiveEffectsDisplay;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDActiveEffectsDisplay()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDActiveEffectsDisplay);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDActiveEffectsDisplay

// @f4 0x142a77f30  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HUDActiveEffectsDisplay {
extern float DEG_1_HUDActiveEffectsDisplay;
extern float real_41700000;
extern float DEG_15_HUDActiveEffectsDisplay;

void init_DEG_15_HUDActiveEffectsDisplay()
{
	DEG_15_HUDActiveEffectsDisplay = real_41700000 * DEG_1_HUDActiveEffectsDisplay;
}
}   // namespace ns_init_DEG_15_HUDActiveEffectsDisplay

// @f4 0x142a77f50  bscore/bscoremath.h:44
namespace ns_init_DEG_1_HUDActiveEffectsDisplay {
extern float DEG_TO_RAD_HUDActiveEffectsDisplay;
extern float DEG_1_HUDActiveEffectsDisplay;

void init_DEG_1_HUDActiveEffectsDisplay()
{
    DEG_1_HUDActiveEffectsDisplay = DEG_TO_RAD_HUDActiveEffectsDisplay;
}
}   // namespace ns_init_DEG_1_HUDActiveEffectsDisplay

// @f4 0x142a77f70  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDActiveEffectsDisplay[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDActiveEffectsDisplay()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDActiveEffectsDisplay, 0);
}

// @f4 0x142a77f80  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDActiveEffectsDisplay {
extern float fHk2BSScaleSC_HUDActiveEffectsDisplay;
extern float fBS2HkScaleSC_HUDActiveEffectsDisplay;

float init_bhkConvert_fBS2HkScaleSC_HUDActiveEffectsDisplay()
{
    fBS2HkScaleSC_HUDActiveEffectsDisplay = 1.0f / fHk2BSScaleSC_HUDActiveEffectsDisplay;
    return 1.0f / fHk2BSScaleSC_HUDActiveEffectsDisplay;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDActiveEffectsDisplay

// @f4 0x142a77fa0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDActiveEffectsDisplay {
extern float DEG_15_HUDActiveEffectsDisplay;
extern float fMaxAngleToConsiderForwardC_HUDActiveEffectsDisplay;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDActiveEffectsDisplay()
{
    fMaxAngleToConsiderForwardC_HUDActiveEffectsDisplay = DEG_15_HUDActiveEffectsDisplay;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDActiveEffectsDisplay

// @f4 0x142a77fc0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_HUDActiveEffectsDisplay {
extern float DEG_1_HUDActiveEffectsDisplay;
extern float fSmallAngleS_HUDActiveEffectsDisplay;

void init_Movement_Constants_fSmallAngleS_HUDActiveEffectsDisplay()
{
    fSmallAngleS_HUDActiveEffectsDisplay = DEG_1_HUDActiveEffectsDisplay;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HUDActiveEffectsDisplay

// @f4 0x142a77fe0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDActiveEffectsDisplay {
extern float DEG_1_HUDActiveEffectsDisplay;
extern float fSmallAngleSpeedS_HUDActiveEffectsDisplay;

void init_Movement_Constants_fSmallAngleSpeedS_HUDActiveEffectsDisplay()
{
    fSmallAngleSpeedS_HUDActiveEffectsDisplay = DEG_1_HUDActiveEffectsDisplay;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDActiveEffectsDisplay

// @f4 0x142a78000  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDActiveEffectsDisplay {
extern float fBS2HkScaleSC_HUDActiveEffectsDisplay;
extern float vBS2HkScaleSC_HUDActiveEffectsDisplay;
extern float vBS2HkScaleSC_m128_f32_1_HUDActiveEffectsDisplay;
extern float vBS2HkScaleSC_m128_f32_2_HUDActiveEffectsDisplay;

void init_bhkConvert_vBS2HkScaleSC_HUDActiveEffectsDisplay()
{
	vBS2HkScaleSC_HUDActiveEffectsDisplay = fBS2HkScaleSC_HUDActiveEffectsDisplay;
	vBS2HkScaleSC_m128_f32_1_HUDActiveEffectsDisplay = fBS2HkScaleSC_HUDActiveEffectsDisplay;
	vBS2HkScaleSC_m128_f32_2_HUDActiveEffectsDisplay = fBS2HkScaleSC_HUDActiveEffectsDisplay;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDActiveEffectsDisplay

// @f4 0x142a78030  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDActiveEffectsDisplay {
extern float fHk2BSScaleSC_HUDActiveEffectsDisplay;
extern float vHk2BSScaleSC_HUDActiveEffectsDisplay;
extern float vHk2BSScaleSC_m128_f32_1_HUDActiveEffectsDisplay;
extern float vHk2BSScaleSC_m128_f32_2_HUDActiveEffectsDisplay;

void init_bhkConvert_vHk2BSScaleSC_HUDActiveEffectsDisplay()
{
	vHk2BSScaleSC_HUDActiveEffectsDisplay = fHk2BSScaleSC_HUDActiveEffectsDisplay;
	vHk2BSScaleSC_m128_f32_1_HUDActiveEffectsDisplay = fHk2BSScaleSC_HUDActiveEffectsDisplay;
	vHk2BSScaleSC_m128_f32_2_HUDActiveEffectsDisplay = fHk2BSScaleSC_HUDActiveEffectsDisplay;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDActiveEffectsDisplay

// @f4 0x142bc7e40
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

// @f4 0x142bc7ea0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActiveEffectsDisplay {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActiveEffectsDisplay()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActiveEffectsDisplay

// @f4 0x142bc7eb0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDActiveEffectsDisplay()
{
}

// @f4 0x142bc7ec0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDActiveEffectsDisplay {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDActiveEffectsDisplay()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDActiveEffectsDisplay
