// Functions of game/interface/hud/HUDActiveEffectsDisplay in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <memory>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "shared/ScaleformHeap.h"
#include "BSTEventSink.h"
#include "shared/BSTValueEvent.h"
#include "types/HUDModeInitParams.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/ApplyColorUpdateEvent.h"
#include "types/PlayerActiveEffectIconsEvent.h"

// @f4 0x140a06c00  game/interface/hud/HUDActiveEffectsDisplay.cpp:42
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_HUDActiveEffectsDisplay_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

namespace Scaleform {
namespace GFx {
class Value {
public:
  class ObjectInterface {
  public:
    void ObjectRelease(Value *, void *);
  };
  ObjectInterface *pObjectInterface;
  unsigned Type;
  void *mValue;
  unsigned __int64 DataAux;
  bool IsManaged() const { return ((Type >> 6) & 1) != 0; }
  ~Value() {
    if (IsManaged()) {
      pObjectInterface->ObjectRelease(this, mValue);
      pObjectInterface = 0;
    }
    Type = 0;
  }
};
} // namespace GFx
} // namespace Scaleform
typedef Scaleform::GFx::Value FlashValue;

extern FlashValue *BSGFxObject_GetMember(FlashValue *apParent, const FlashValue &arResult, const char *apName);

class BSFixedStringCS {
public:
  void *pData;
  BSFixedStringCS(const char *);
  BSFixedStringCS &operator=(const BSFixedStringCS &);
  ~BSFixedStringCS();
};

class BSGFxObject {
public:
  FlashValue value;
  char functionHandler[24];
  const char *GetMemberString(const char *) const;
  unsigned int GetMemberUInt(const char *) const;
  float GetMemberFloat(const char *) const;
};

struct ValueTemp : FlashValue {
  ValueTemp() {}
};

extern ScaleformHeap *Scaleform_Memory_pGlobalHeap;
static inline void HeapFree(void *p) throw() { Scaleform_Memory_pGlobalHeap->Free(p); }

struct StringNodeRef {
  unsigned __int64 node;
  ~StringNodeRef() throw() {
    void *object = reinterpret_cast<void *>(node & ~3ull);
    if (_InterlockedDecrement(reinterpret_cast<long *>(static_cast<char *>(object) + 8)) == 0)
      HeapFree(object);
  }
};
struct DisplayObjectMember {
  StringNodeRef name;
  FlashValue value;
};

struct __declspec(align(16)) DisplayInfo {
  double X, Y, Rotation, XScale, YScale, Alpha;
  char otherState[0xd4 - 0x30];
  unsigned short VarsSet;
  bool Visible;
  void SetX(double aX) { X = aX; VarsSet |= 1; }
  void SetY(double aY) { Y = aY; VarsSet |= 2; }
  void SetAlpha(double aAlpha) { Alpha = aAlpha; VarsSet |= 0x20; }
  void SetVisible(bool abVisible) { Visible = abVisible; VarsSet |= 0x40; }
};

class BSGFxDisplayObject : public BSGFxObject {
public:
  BSGFxDisplayObject *pParentDisplayObject;
  unsigned __int64 InitialState;
  struct DisplayObjectInit {
    DisplayInfo InitDisplayInfo;
    BSFixedStringCS symbolName, instanceName;
    int depth;
    DisplayObjectMember *data;
    size_t size, capacity;
    DisplayObjectInit();
    __forceinline ~DisplayObjectInit() throw() {
      DisplayObjectMember *member = data + size - 1;
      for (size_t i = size; i; --i, --member)
        member->~DisplayObjectMember();
      if (data)
        HeapFree(data);
    }
  };
  virtual ~BSGFxDisplayObject();
};

class BSGFxDisplayObjectScopedUpdate {
public:
  __declspec(align(16)) char displayInfo[464];
  BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject &);
  ~BSGFxDisplayObjectScopedUpdate();
  void ScaleToHeight(float);
};


extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
struct HeapFunctor {
  const void *const *vtable;
  BSTArrayHeapAllocator *allocator;
};

struct HeapArrayBase : BSTArrayHeapAllocator, BSTArrayBase {};

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
  char ShaderFX[56];
  struct Targets : HeapArrayBase {
    void AddTarget(BSGFxShaderFXTarget *target) {
      HeapFunctor allocator = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
      unsigned index = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(allocator), capacity, sizeof(target));
      allocator.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
      new (static_cast<BSGFxShaderFXTarget **>(data) + index) BSGFxShaderFXTarget *(target);
    }
  } targets;
  unsigned colors[2];
  BSGFxShaderFXTarget(const FlashValue &);
  BSGFxShaderFXTarget(BSGFxDisplayObject &, const DisplayObjectInit &);
  static void *operator new(size_t aSize) throw() {
    return MemoryManager::Instance().Allocate(aSize, 0, false);
  }
};

namespace nsHUDModes {
const HUDModeInitParams &QActiveEffectsWidgetModesA();
}

class HUDComponentBase : public BSGFxShaderFXTarget {
public:
  char timerAndModes[56];
  float fFadePerSecond;
  char fadeState[12];
  HUDComponentBase(const FlashValue &, const char *, const HUDModeInitParams &);
};

class BSTValueEventSink_PlayerActiveEffectIconsEvent {
public:
  char state[0x40];
  BSTValueEventSink_PlayerActiveEffectIconsEvent();
};

struct ClipArray : HeapArrayBase {
  BSGFxShaderFXTarget **ptrs() { return static_cast<BSGFxShaderFXTarget **>(data); }
  void push_back(BSGFxShaderFXTarget *apClip) {
    HeapFunctor allocator = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    unsigned index = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(allocator), capacity, sizeof(apClip));
    allocator.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF)
      new (ptrs() + index) BSGFxShaderFXTarget *(apClip);
  }
  BSGFxShaderFXTarget *back() { return ptrs()[size - 1]; }
};

class HUDActiveEffectsDisplay : public HUDComponentBase {
public:
  BSTValueEventSink_PlayerActiveEffectIconsEvent CurrentActiveEffectIcons;
  BSGFxShaderFXTarget ClipHolderInternal_mc;
  ClipArray ActiveEffectClipsA;
  const BSFixedStringCS ClipFlashClass;
  const unsigned int MaxNumClips;
  const float ClipHeight;
  const float ClipSpacer;
  bool bInPowerArmorMode;
  HUDActiveEffectsDisplay(const FlashValue &, const char *);
  virtual ~HUDActiveEffectsDisplay();
};

// src: PC_PDB_2019 0x140a06c00
HUDActiveEffectsDisplay::HUDActiveEffectsDisplay(const FlashValue &arFlashObject, const char *apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QActiveEffectsWidgetModesA()),
      ClipHolderInternal_mc(*BSGFxObject_GetMember(&value, ValueTemp(), "ClipHolderInternal")),
      ClipFlashClass(GetMemberString("CLIP_FLASH_CLASS")),
      MaxNumClips(GetMemberUInt("MAX_NUM_CLIPS")),
      ClipHeight(GetMemberFloat("CLIP_HEIGHT")),
      ClipSpacer(GetMemberFloat("CLIP_SPACER")),
      bInPowerArmorMode(false) {
  BSGFxDisplayObject::DisplayObjectInit SubObjectsInit;
  SubObjectsInit.symbolName = ClipFlashClass;
  SubObjectsInit.InitDisplayInfo.SetAlpha(100.0);
  SubObjectsInit.InitDisplayInfo.SetVisible(false);
  SubObjectsInit.InitDisplayInfo.SetX(0.0);
  SubObjectsInit.InitDisplayInfo.SetY(0.0);
  float y = 0.0f;
  for (unsigned int i = 0; i < MaxNumClips; ++i) {
    y -= ClipHeight;
    SubObjectsInit.InitDisplayInfo.SetX(y);
    ActiveEffectClipsA.push_back(new BSGFxShaderFXTarget(ClipHolderInternal_mc, SubObjectsInit));
    BSGFxShaderFXTarget *pClip = ActiveEffectClipsA.back();
    BSGFxDisplayObjectScopedUpdate(*pClip).ScaleToHeight(ClipHeight);
    targets.AddTarget(pClip);
    y -= ClipSpacer;
  }
}
}   // namespace ns_HUDActiveEffectsDisplay_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140a074f0  bsmenu/components/BSGFxDisplayObject.h:72
namespace ns_BSGFxDisplayObject_AddChild_BSGFxShaderFXTarget {
// Creates a shader-effect child for a display object and appends it to the given array of children.

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// An array of T whose block comes from Allocator.
template <class T, class Allocator>
class BSTArray
{
public:
    template <class Arg>
    uint32_t Emplace(Arg&& arg)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(allocator.data) + index) T(std::forward<Arg>(arg));
        }
        return index;
    }

    T& back() { return static_cast<T*>(allocator.data)[base.size - 1]; }

    Allocator allocator;
    BSTArrayBase base;
};

class BSGFxShaderFXTarget;

class BSGFxDisplayObject
{
public:
    struct DisplayObjectInit;

    template <class Container, class Init>
    BSGFxShaderFXTarget& AddChild(Container& children, const Init& init);
};

// A display object that drives a shader effect.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget
{
public:
    // src: PC_PDB_2019 0x1420f1ad0
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);

    uint64_t unk00;
    uint64_t pObjectInterface;
    uint64_t unk10;
    uint64_t mValue;
    uint64_t DataAux;
    uint64_t pFunctionsA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pParentDisplayObject;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t ShaderFXObjectsA_pBuffer;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
};

// src: PC_PDB_2019 0x140a074f0
template <class Container, class Init>
BSGFxShaderFXTarget& BSGFxDisplayObject::AddChild(Container& arArray, const Init& arInit)
{
    arArray.Emplace(new (MemoryManager::Instance().Allocate(sizeof(BSGFxShaderFXTarget), 0, false)) BSGFxShaderFXTarget(*this, arInit));
    return *arArray.back();
}

template BSGFxShaderFXTarget& BSGFxDisplayObject::AddChild(BSTArray<std::unique_ptr<BSGFxShaderFXTarget>, BSTArrayHeapAllocator>& children, const BSGFxDisplayObject::DisplayObjectInit& init);
}   // namespace ns_BSGFxDisplayObject_AddChild_BSGFxShaderFXTarget

// @f4 0x140a08460  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_PlayerActiveEffectIconsEvent_dtor {
// src: RTTI
struct PlayerActiveEffectIconsEvent
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, void* source) = 0;
};

// src: RTTI
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    virtual ~BSTValueEventSink();
    virtual int ProcessEvent(const Event& event, void* source);

    struct OptionalValue
    {
        ~OptionalValue()
        {
            if (hasValue)
                hasValue = false;
        }

        Event value;
        bool hasValue;
    };

    OptionalValue value;
};

struct ValueEventSourceStandIn
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t sinks;
};

extern ValueEventSourceStandIn* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;
void BSTEventSource_PlayerActiveEffectIconsEvent_UnregisterSink(void* sinks, void* sink);

// src: RTTI (vtable of BSTValueEventSink<PlayerActiveEffectIconsEvent>)
template <>
BSTValueEventSink<PlayerActiveEffectIconsEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent)
        BSTEventSource_PlayerActiveEffectIconsEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent->sinks, this);
}
}   // namespace ns_BSTValueEventSink_PlayerActiveEffectIconsEvent_dtor

// @f4 0x140a08580
namespace ns_HUDActiveEffectsDisplay_dtor {
class BSFixedStringCS {
public:
    ~BSFixedStringCS();

    const char* data;
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    ~BSTArray();

    Allocator allocator;
    BSTArrayBase base;
};

struct PlayerActiveEffectIconsEvent;

template <class EventT>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

template <class EventT>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<EventT>* apSink);
};

struct GlobalPlayerActiveEffectIconsEventSource {
    uint8_t pad00[0x10];
    BSTEventSource<PlayerActiveEffectIconsEvent> source;
};

extern GlobalPlayerActiveEffectIconsEventSource* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;

template <class EventT>
class BSTValueEventSink : public BSTEventSink<EventT> {
public:
    virtual ~BSTValueEventSink() {
        if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent) {
            BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent->source.UnregisterSink(this);
        }
        if (bValid) {
            bValid = false;
        }
    }

    uint8_t pad08[0x20];
    bool bValid;
    uint8_t pad29[0x17];
};

class HUDComponentBase {
public:
    virtual ~HUDComponentBase();

    uint8_t pad08[0xF0];
};

class __declspec(novtable) HUDActiveEffectsDisplay : public HUDComponentBase {
public:
    virtual ~HUDActiveEffectsDisplay();

    BSTValueEventSink<PlayerActiveEffectIconsEvent> CurrentActiveEffectIcons;
    BSGFxShaderFXTarget ClipHolderInternal_mc;
    BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> >, BSTArrayHeapAllocator> ActiveEffectClipsA;
    const BSFixedStringCS ClipFlashClass;
    const unsigned int MaxNumClips;
    const float ClipHeight;
    const float ClipSpacer;
    bool bInPowerArmorMode;
};

// src: PC_PDB_2019 0x140a08580
HUDActiveEffectsDisplay::~HUDActiveEffectsDisplay() {}
}   // namespace ns_HUDActiveEffectsDisplay_dtor

// @f4 0x140a086d0  bscore/BSTOptional.h:200
namespace ns_BSTOptional_PlayerActiveEffectIcons_operator_assign {
// src: PC_PDB_2019 0x140a086d0

struct PlayerActiveEffectIcons {
    PlayerActiveEffectIcons(const PlayerActiveEffectIcons& arOther);
    PlayerActiveEffectIcons& operator=(const PlayerActiveEffectIcons& arOther);

    uint8_t unk00[0x20];
};

template <class T>
class BSTOptional {
public:
    BSTOptional& operator=(const BSTOptional& arRHS);

    union {
        uint8_t acStorage[sizeof(T)];
        uint64_t uiAlign;
    };
    bool bHasValue;

    T& Value() { return *reinterpret_cast<T*>(acStorage); }
    const T& Value() const { return *reinterpret_cast<const T*>(acStorage); }
};

// Copies the optional value: assigns over a present value, constructs into an empty one, or clears.
template <>
BSTOptional<PlayerActiveEffectIcons>& BSTOptional<PlayerActiveEffectIcons>::operator=(const BSTOptional& arRHS)
{
    if (&arRHS != this) {
        if (arRHS.bHasValue) {
            if (bHasValue) {
                Value() = arRHS.Value();
            } else {
                ::new (acStorage) PlayerActiveEffectIcons(arRHS.Value());
                bHasValue = true;
            }
        } else if (bHasValue) {
            bHasValue = false;
        }
    }
    return *this;
}
}   // namespace ns_BSTOptional_PlayerActiveEffectIcons_operator_assign

// @f4 0x140a08da0  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_PlayerActiveEffectIconsEvent_CopyEventData {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

struct PlayerActiveEffectIcons {
    PlayerActiveEffectIcons(const PlayerActiveEffectIcons& a_other);

    uint64_t pEffectIconA[4];
};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.Value());
            hasValue = true;
        }
    }
    ~BSTOptional() { Reset(); }
    const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }
    T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    void Reset()
    {
        if (hasValue) {
            Value().~T();
            hasValue = false;
        }
    }

    union {
        double alignment;
        char bytes[32];
    } AlignedBuffer;     // +0x00
    bool hasValue;       // +0x20
};




template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<PlayerActiveEffectIcons> OptionalValue;     // +0x00
        bool EventReceived;     // +0x28
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x38
};

// src: PC_PDB_2019 0x140a08da0
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<PlayerActiveEffectIconsEvent>::BSTEventValueData
BSTValueEventSink<PlayerActiveEffectIconsEvent>::CopyEventData(CopyEventDataAction eActionFlag)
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
}   // namespace ns_BSTValueEventSink_PlayerActiveEffectIconsEvent_CopyEventData

// @f4 0x140a09490  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_PlayerActiveEffectIconsEvent_OnEventReceived {
struct PlayerActiveEffectIcons {
    PlayerActiveEffectIcons(const PlayerActiveEffectIcons& rhs);
    PlayerActiveEffectIcons& operator=(const PlayerActiveEffectIcons& rhs);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};
template <class T>
class BSTOptional {
public:
    BSTOptional& operator=(const BSTOptional& rhs) {
        if (&rhs != this) {
            if (rhs.bHasValue) {
                if (bHasValue) {
                    value = rhs.value;
                } else {
                    ::new (&value) T(rhs.value);
                    bHasValue = true;
                }
            } else if (bHasValue) {
                bHasValue = false;
            }
        }
        return *this;
    }
    T value;          // 00
    bool bHasValue;   // 20
};
template <class Evt>
class BSTValueEventSink {
public:
    virtual ~BSTValueEventSink();
private:
    void OnEventReceived(const BSTOptional<PlayerActiveEffectIcons>& arRHS);
public:
    BSTOptional<PlayerActiveEffectIcons> optValue;   // 08
    bool bChanged;                                   // 30
    uint8_t unk31;
    uint16_t unk32;
    uint32_t unk34;
    BSSpinLock kLock;                                // 38
};

// src: PC_PDB_2019 0x140a09490
template <>
void BSTValueEventSink<PlayerActiveEffectIconsEvent>::OnEventReceived(const BSTOptional<PlayerActiveEffectIcons>& arRHS) {
    BSAutoLock<BSSpinLock> kLocker(kLock);
    optValue = arRHS;
    bChanged = true;
}
}   // namespace ns_BSTValueEventSink_PlayerActiveEffectIconsEvent_OnEventReceived
