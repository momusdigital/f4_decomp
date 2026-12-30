// Functions of game/interface/hud/HUDQuestNotifications in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include "BSTArray.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <memory>
#include <type_traits>
#include "Setting.h"
#include <intrin.h>
#include "shared/BSGFxDisplayObject.h"
#include "shared/BSTOptional.h"
#include "shared/BSTValueEventSink.h"
#include "shared/ShowingExperienceEvent.h"
#include "shared/BSTValueRequestEvent.h"
#include "shared/CanDisplayNextHUDObjective.h"
#include "BSTEventSource.h"
#include "shared/NiColorA.h"
#include "shared/HUDModes.h"
#include "shared/BSTValueEvent.h"
#include "BSTSingletonSDM.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/HUDModeInitParams.h"
#include "types/ApplyColorUpdateEvent.h"
#include "types/HUDNotificationDisplayEvent.h"

// @f4 0x140a83bc0  game/interface/hud/HUDQuestNotifications.cpp:39
namespace ns_HUDQuestVaultBoy_dtor {
class BSFixedString {void* pData;public: ~BSFixedString();};
class HUDQuestVaultBoySwfName;
template<class T> class BSTEventSink {public: virtual ~BSTEventSink() {}};
template<class T> class BSTEventSource {public: void UnregisterSink(BSTEventSink<T>*);};
struct HUDQuestEventSource {unsigned char owner[16];BSTEventSource<HUDQuestVaultBoySwfName> source;};
extern HUDQuestEventSource* BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName;
template<class T> class BSTOptional
{
    unsigned __int64 storage;
    bool initialized;
public:
    ~BSTOptional() {if(initialized) {reinterpret_cast<T*>(&storage)->~T();initialized=false;}}
};
template<class T> class BSTValueEventSink : public BSTEventSink<T>
{
    struct BSTEventValueData {BSTOptional<BSFixedString> OptionalValue;bool EventReceived;} EventDataStruct;
    BSSpinLock DataLock;
public:
    virtual ~BSTValueEventSink() {if(BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName) BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName->source.UnregisterSink(this);}
};
class HUDComponentBase : public BSGFxShaderFXTarget {unsigned char componentLayout[72];public: virtual ~HUDComponentBase();};
class HUDQuestVaultBoy : public HUDComponentBase
{
    BSTValueEventSink<HUDQuestVaultBoySwfName> QuestVaultBoySwfName;
    bool QueueUnloadSwfAfterFadeOut;
public:
    virtual ~HUDQuestVaultBoy();
};
// src: PC_PDB_2019 0x140a83bc0
HUDQuestVaultBoy::~HUDQuestVaultBoy() {}
}   // namespace ns_HUDQuestVaultBoy_dtor

// @f4 0x140a83c50  game/interface/hud/HUDQuestNotifications.cpp:44
namespace ns_HUDQuestVaultBoy_UpdateDisplayObject {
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
  const char *mValue;
  unsigned __int64 DataAux;
  explicit Value(unsigned aType) throw() : pObjectInterface(0), Type(aType) {}
  bool IsManaged(unsigned bit) const { return (Type >> bit) & 1; }
  ~Value() {
    if (IsManaged(6)) {
      pObjectInterface->ObjectRelease(this, (void *)mValue);
      pObjectInterface = 0;
    }
    Type = 0;
  }
};
} // namespace GFx
} // namespace Scaleform

class BSFixedString {
public:
  BSFixedString(const BSFixedString &arOther) throw();
  ~BSFixedString() throw();
  const char *QString() const throw();
  const char *pString;
};

template <class T> struct BSTOptional {
  BSTOptional(const BSTOptional &o) throw() : engaged(false) {
    if (o.engaged) {
      new (storage) T(*reinterpret_cast<const T *>(o.storage));
      engaged = true;
    }
  }
  ~BSTOptional() throw() {
    if (engaged)
      reinterpret_cast<T *>(storage)->~T();
  }
  T *operator->() throw() { return reinterpret_cast<T *>(storage); }
  __declspec(align(8)) char storage[sizeof(T)];
  bool engaged;
};

template <class T> struct BSTValueEventSinkData {
  BSTOptional<T> value;
  bool changed;
};

struct HUDQuestVaultBoySwfName;
template <class E> class BSTValueEventSink : public BSTEventSink<E> {
public:
  __forceinline BSTValueEventSinkData<BSFixedString> ConsumeData() throw() {
    BSAutoLock<BSSpinLock> locker(lock);
    BSTValueEventSinkData<BSFixedString> copy(data);
    data.changed = false;
    return copy;
  }
  BSTValueEventSinkData<BSFixedString> data;
  BSSpinLock lock;
};

class BSGFxObject {
public:
  char value[0x30];
  bool Invoke(const char *name, Scaleform::GFx::Value *presult) throw();
  bool Invoke(const char *name, Scaleform::GFx::Value *presult, const Scaleform::GFx::Value *pargs, unsigned nargs) throw();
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
  bool IsWidgetDisplayEnabled() const throw();
  char componentState[0xec - 0xb0];
  unsigned int uiDisplayState;
  char componentTail[0xf8 - 0xf0];
};

class HUDQuestVaultBoy : public HUDComponentBase {
public:
  BSTValueEventSink<HUDQuestVaultBoySwfName> QuestVaultBoySwfName;
  bool QueueUnloadSwfAfterFadeOut;

protected:
  virtual void UpdateDisplayObject() throw();
};

// src: PC_PDB_2019 0x140a83c50
void HUDQuestVaultBoy::UpdateDisplayObject() {
  BSTValueEventSinkData<BSFixedString> swfName(QuestVaultBoySwfName.ConsumeData());
  if (swfName.changed) {
    bool bHasName = swfName.value.engaged;
    if (bHasName) {
      Scaleform::GFx::Value arg(6);
      arg.mValue = swfName.value->QString();
      Invoke("SWFLoad", 0, &arg, 1);
    }
    QueueUnloadSwfAfterFadeOut = !bHasName;
    SetWidgetDisplayEnabled(bHasName);
  }
  if (QueueUnloadSwfAfterFadeOut && uiDisplayState == 1 && !IsWidgetDisplayEnabled()) {
    QueueUnloadSwfAfterFadeOut = false;
    Invoke("SWFUnload", 0);
  }
  HUDComponentBase::UpdateDisplayObject();
}
}   // namespace ns_HUDQuestVaultBoy_UpdateDisplayObject

// @f4 0x140a83dd0  game/interface/hud/HUDQuestNotifications.cpp:78
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_HUDObjectiveUpdates_ctor {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace Scaleform {
    namespace GFx {
        class Value {
        public:
            class ObjectInterface {
            public:
                void ObjectRelease(Value* pval, void* pdata);
            };

            bool IsManagedValue() const {
                return (Type & 0x40) != 0;
            }
            ~Value() {
                if (IsManagedValue()) {
                    pObjectInterface->ObjectRelease(this, mValue);
                    pObjectInterface = 0;
                }
                Type = 0;
            }

            ObjectInterface* pObjectInterface;
            uint32_t Type;
            void* mValue;
            uint64_t DataAux;
        };
    }
}


extern const HUDModeInitParams& nsHUDModes_QQuestUpdateModesA();
extern float fQuestFadePerSecond_uValue_str;

class BSGFxObject {
public:
    BSGFxObject(const Scaleform::GFx::Value& aVal);
    Scaleform::GFx::Value GetMember(const char* apName) const;
    Scaleform::GFx::Value GetElement(uint32_t auiIndex) const;
    uint32_t GetArraySize() const;

    uint8_t pad00[0x38];
};

class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
    uint8_t pad40[0x10];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void push_back(const T& val) {
        uint32_t idx;
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            idx = AddUninitialized(functor, Allocator::QAllocSize(), sizeof(T));
        }
        T* pSlot = static_cast<T*>(Allocator::QBuffer()) + idx;
        if (pSlot) {
            new (pSlot) T(val);
        }
    }
};

template <int N>
class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator() : capacity(0x80000000) {}
    void* QBuffer() { return (capacity & 0x80000000) ? buffer.localBuf : buffer.pHeap; }
    uint32_t QAllocSize() const { return capacity & 0x7fffffff; }

    uint32_t capacity;
    union {
        void* pHeap;
        uint8_t localBuf[N];
    } buffer;
};

template <class T>
class BSTSmallArray8 : public BSTSmallArrayHeapAllocator<0x40>, public BSTArrayBase {
public:
    void push_back(const T& val) {
        uint32_t idx;
        {
            BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(this);
            idx = AddUninitialized(functor, QAllocSize(), sizeof(T));
        }
        if (idx != 0xffffffff) {
            T* pSlot = static_cast<T*>(QBuffer()) + idx;
            if (pSlot) {
                new (pSlot) T(val);
            }
        }
    }

    T& back() {
        return static_cast<T*>(QBuffer())[size - 1];
    }
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& aVal);
    void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }

    uint8_t pad58[0x90 - 0x58];
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjects;
    uint8_t padA8[0xb0 - 0xa8];
};

class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    HUDComponentBase(const Scaleform::GFx::Value& aParent, const char* apPath, const HUDModeInitParams& arParams);

    uint8_t padB0[0xe8 - 0xb0];
    float fDuration;
    uint8_t padEC[0xf8 - 0xec];
};

class CanDisplayNextHUDObjective {
public:
    bool bValue;
    CanDisplayNextHUDObjective(bool v = false) : bValue(v) {}
};

class ObjectivesInWayOfXP {
public:
    bool bValue;
    ObjectivesInWayOfXP(bool v = false) : bValue(v) {}
};

class HUDObjectiveDisplayEvent;


template <class T>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<T>* apSink);
    uint8_t pad[0x58];
};

class BSTGlobalEvent {
public:
    class KillSDMEventSource {};

    template <class T>
    class EventSource {
    public:
        EventSource(KillSDMEventSource* apKill);
        uint8_t pad00[0x10];
        BSTEventSource<T> source;
    };

    uint8_t pad00[0x10];
    KillSDMEventSource killSource;
};

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDObjective[0x70];
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ObjectivesInWayOfXP[0x70];

template <class T>
BSTGlobalEvent::EventSource<BSTValueRequestEvent<T> >* GetValueEventSingleton();

template <>
inline BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >* GetValueEventSingleton<CanDisplayNextHUDObjective>() {
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDObjective) BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->killSource);
    }
    return BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective;
}

template <>
inline BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP> >* GetValueEventSingleton<ObjectivesInWayOfXP>() {
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ObjectivesInWayOfXP) BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP> >(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->killSource);
    }
    return BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP;
}

static inline void FlushSpinLock(BSSpinLock) {}
template <class T>
struct BSTOptional {
    BSTOptional(const T& aVal) : bHasValue(false) {
        value = aVal;
        bHasValue = true;
    }
    T value;
    bool bHasValue;
};

template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> > {
public:
    BSTValueEventSource(const T& aVal) : opt(aVal) {
        lock.owningThread = 0;
        lock.lockCount = 0;
        FlushSpinLock(lock);
        GetValueEventSingleton<T>()->source.RegisterSink(this);
        BroadcastEvent();
    }
    void BroadcastEvent();

    BSTOptional<T> opt;
    BSSpinLock lock;
};


template <>
class BSTValueEventSink<HUDObjectiveDisplayEvent> {
public:
    BSTValueEventSink();
    uint8_t pad[0x30];
};

template <>
class BSTValueEventSink<ShowingExperienceEvent> {
public:
    BSTValueEventSink();
    uint8_t pad[0x18];
};

class HUDObjectiveUpdates : public HUDComponentBase {
public:
    HUDObjectiveUpdates(const Scaleform::GFx::Value& aParent, const char* apPath);
    virtual ~HUDObjectiveUpdates();

    BSGFxObject ObjectiveDataV;
    BSGFxObject ShownObjectivesV;
    BSGFxObject ObjectiveItemPoolV;
    BSTValueEventSource<CanDisplayNextHUDObjective> CanDisplayNextSource;
    BSTValueEventSource<ObjectivesInWayOfXP> ObjectivesInWaySource;
    BSTValueEventSink<HUDObjectiveDisplayEvent> ObjectiveDisplaySink;
    BSTValueEventSink<ShowingExperienceEvent> ShowingExperienceSink;
    BSTSmallArray8<BSGFxShaderFXTarget*> PoolTargets;
    bool bUnknown268;
};

HUDObjectiveUpdates::HUDObjectiveUpdates(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes_QQuestUpdateModesA())
    , ObjectiveDataV(GetMember("ObjectiveDataV"))
    , ShownObjectivesV(GetMember("ShownObjectivesV"))
    , ObjectiveItemPoolV(GetMember("ObjectiveItemPoolV"))
    , CanDisplayNextSource(CanDisplayNextHUDObjective(false))
    , ObjectivesInWaySource(ObjectivesInWayOfXP(false))
    , ObjectiveDisplaySink()
    , ShowingExperienceSink()
    , PoolTargets()
    , bUnknown268(false)
{
    fDuration = fQuestFadePerSecond_uValue_str;
    uint32_t uiCount = ObjectiveItemPoolV.GetArraySize();
    for (uint32_t i = 0; i < uiCount; ++i) {
        Scaleform::GFx::Value gfxClip = ObjectiveItemPoolV.GetElement(i);
        BSGFxShaderFXTarget* pTarget = new BSGFxShaderFXTarget(gfxClip);
        PoolTargets.push_back(pTarget);
        BSGFxShaderFXTarget* pObj = PoolTargets.back();
        ShaderFXObjects.push_back(pObj);
    }
}
}   // namespace ns_HUDObjectiveUpdates_ctor
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140a84330  game/interface/hud/HUDQuestNotifications.cpp:98
namespace ns_HUDObjectiveUpdates_UpdateDisplayObject {
class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS&);
    ~BSFixedStringCS();
    const char* QString() const;
    const char* data;
};
template<class T,class Allocator=BSTArrayHeapAllocator>
class BSTArray : public Allocator,public BSTArrayBase {
public: ~BSTArray();
};
class BSGFxFunctionBase;
class UsesBSGFXFunctionHandler {
public: BSTArray<std::unique_ptr<BSGFxFunctionBase> > pFunctionsA;
};
namespace Scaleform { namespace GFx {
class Movie;
class Value {
public:
    enum ValueType { VT_Undefined=0,VT_Boolean=2,VT_ManagedBit=64 };
    union ValueUnion { bool BValue; void* pData; double NValue; const char* pString; };
    class ObjectInterface {
    public: void ObjectRelease(Value*,void*);
    };
    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
    Value(bool value) : pObjectInterface(0),Type(VT_Boolean) { mValue.BValue=value; }
    bool IsManagedValue() const { return (Type & VT_ManagedBit)!=0; }
    ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this,mValue.pData);
            pObjectInterface=0;
        }
        Type=VT_Undefined;
    }
};
}}
class BSGFxObject : public Scaleform::GFx::Value,public UsesBSGFXFunctionHandler {
public:
    struct BSGFxObjectInit {
        BSFixedStringCS ActionScriptClass;
        Scaleform::GFx::Value* pConstructorParamsA;
        unsigned int ConstructorParamsCount;
        BSGFxObjectInit(const char*,Scaleform::GFx::Value*,unsigned int);
    };
    BSGFxObject(Scaleform::GFx::Movie&,const BSGFxObjectInit&);
    Scaleform::GFx::Value CreateManagedString(const char*);
    bool Invoke(const char*,Scaleform::GFx::Value*);
    void PushBack(const Scaleform::GFx::Value&);
    bool GetMemberBool(const char*) const;
    void SetMemberBool(const char*,bool);
    Scaleform::GFx::Movie& GetParentMovie();
};
template<class T> class BSTOptional {
public:
    typename std::aligned_storage<sizeof(T),__alignof(T)>::type AlignedBuffer;
    bool hasValue;
    T& value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& x) : hasValue(false) {
        if (x.hasValue) { ::new (&AlignedBuffer) T(x.value()); hasValue=true; }
    }
    ~BSTOptional() { Reset(); }
    void Reset() { if (hasValue) { value().~T(); hasValue=false; } }
    bool operator==(const T& x) const { return hasValue && value()==x; }
    bool operator!=(const T& x) const { return !(*this==x); }
    void operator=(const T& x) {
        if (hasValue) value()=x;
        else { ::new (&AlignedBuffer) T(x); hasValue=true; }
    }
};
namespace nsHUDTypes {
class ObjectiveData {
public:
    BSFixedStringCS strObjectiveName;
    bool bCompleted;
    bool OrWithPrevious;
};
}
class HUDObjectiveDisplayEvent;
class ShowingExperienceEvent;
class ObjectivesInWayOfXP;
template<class E> struct EventValueType;
template<> struct EventValueType<HUDObjectiveDisplayEvent> { typedef nsHUDTypes::ObjectiveData Type; };
template<> struct EventValueType<ShowingExperienceEvent> { typedef bool Type; };
template<> struct EventValueType<CanDisplayNextHUDObjective> { typedef bool Type; };
template<> struct EventValueType<ObjectivesInWayOfXP> { typedef bool Type; };
enum BSEventNotifyControl { BSEvent_Continue=0 };
enum CopyEventDataAction { CopyOnly=0,ClearReceived=1,ResetValue=2 };
template<class E> class BSTValueEventSink : public BSTEventSink<E> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<typename EventValueType<E>::Type> OptionalValue;
        bool EventReceived;
    };
    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;
    BSTEventValueData CopyEventData(CopyEventDataAction action) {
        BSAutoLock<BSSpinLock> guard(DataLock);
        BSTEventValueData result(EventDataStruct);
        if (action & ClearReceived) EventDataStruct.EventReceived=false;
        if (action & ResetValue) EventDataStruct.OptionalValue.Reset();
        return result;
    }
};
template<class E> class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<E> > {
public:
    BSTOptional<typename EventValueType<E>::Type> OptionalValue;
    BSSpinLock DataLock;
    void BroadcastEvent();
    void SetValue(const typename EventValueType<E>::Type& value) {
        BSAutoLock<BSSpinLock> guard(DataLock);
        const bool changed=!(OptionalValue==value);
        if (changed & changed) { OptionalValue=value; BroadcastEvent(); }
    }
};
class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
    BSGFxDisplayObject* pParentDisplayObject;
    enum InitialDisplayState { INITIAL_DEFAULT=0 } InitialState;
};
template<class T> class NiRect { public: T m_left,m_right,m_top,m_bottom; };
struct UIShaderColors {
    NiRect<float> BackgroundQuad;
    NiColorA BackgroundColor;
    NiColorA ColorMultipliers;
    float ColorBrightness;
    int EnabledStates;
};
struct UIShaderFXInfo;
template<int Alignment> class BSTAlignedHeapArrayAllocator { public: class Allocator; };
class BSGFxShaderFXTarget : public BSGFxDisplayObject,public BSTEventSink<ApplyColorUpdateEvent> {
public:
    virtual void AppendShaderFXInfos(BSTArray<UIShaderFXInfo,BSTAlignedHeapArrayAllocator<16>::Allocator>&,BSTArray<UIShaderFXInfo,BSTAlignedHeapArrayAllocator<16>::Allocator>&) const;
    UIShaderColors ShaderFX;
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;
    int eHUDColorType;
    int eBackgroundColorType;
    bool ShouldProvideQuads() const;
};
class CountdownTimer { public: unsigned __int64 StartTime,EndTime; bool IsActive; };
class HUDModeType;
class HUDDataBase;
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    virtual bool ProcessHUDMessage(const HUDDataBase&);
    virtual void Reinitialize();
    virtual void UpdateDisplayObject();
    virtual void UpdateHUDMode(const BSTArray<HUDModeType>&);
    virtual void SetColor();
    virtual bool CanBeVisible() const;
    CountdownTimer FadeOutTimer;
    HUDModes ValidHUDModes;
    float fFadePerSecond;
    enum FADE_STATE { FADED_OUT=1 } eFadeState;
    bool bFlashElementsRegistered;
    bool bWidgetDisplayEnabled;
    bool DisplayWarningColor;
    void SetWidgetDisplayEnabled(bool);
    bool IsWidgetDisplayEnabled() const;
};
template<class T,unsigned int N> class BSTSmallArray {
public:
    unsigned int capacity;
    union Storage { void* heap; typename std::aligned_storage<sizeof(T)*N,__alignof(T)>::type local; } data;
    unsigned int size;
};
class HUDObjectiveUpdates : public HUDComponentBase {
public:
    BSGFxObject ObjectiveDataV;
    BSGFxObject ShownObjectivesV;
    BSGFxObject ObjectiveItemPoolV;
    BSTValueEventSource<CanDisplayNextHUDObjective> CanShowNextObjective;
    BSTValueEventSource<ObjectivesInWayOfXP> BlockingXPArea;
    BSTValueEventSink<HUDObjectiveDisplayEvent> CurrentObjective;
    BSTValueEventSink<ShowingExperienceEvent> ShowingExperience;
    BSTSmallArray<std::unique_ptr<BSGFxShaderFXTarget>,8> ObjectiveItemFXTargetsA;
    bool QueueClearObjectivesAfterFadeOut;
private:
    virtual void UpdateDisplayObject();
};
class UI { public: static UI* GetSingleton(); bool GetMenuOpen(const BSFixedString&); };
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
inline UI* UI::GetSingleton() { return BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; }
namespace InterfaceStrings { const BSFixedString& QConsole(); }

void HUDObjectiveUpdates::UpdateDisplayObject() {
    BSTValueEventSink<ShowingExperienceEvent>::BSTEventValueData showingXP=ShowingExperience.CopyEventData(ClearReceived);
    if (showingXP.EventReceived)
        SetMemberBool("isShowingXP",showingXP.OptionalValue.hasValue && showingXP.OptionalValue.value());
    BSTValueEventSink<HUDObjectiveDisplayEvent>::BSTEventValueData topObjective=CurrentObjective.CopyEventData(ClearReceived);
    const bool hasObjective=topObjective.OptionalValue.hasValue;
    if (topObjective.EventReceived) {
        SetWidgetDisplayEnabled(hasObjective);
        if (hasObjective) {
            QueueClearObjectivesAfterFadeOut=false;
            Scaleform::GFx::Value initParams[3]={CreateManagedString(topObjective.OptionalValue.value().strObjectiveName.QString()),topObjective.OptionalValue.value().bCompleted,topObjective.OptionalValue.value().OrWithPrevious};
            BSGFxObject::BSGFxObjectInit initObj("HUDObjectiveItemData",initParams,3);
            BSGFxObject newData(GetParentMovie(),initObj);
            ObjectiveDataV.PushBack(newData);
        } else QueueClearObjectivesAfterFadeOut=true;
    }
    if (QueueClearObjectivesAfterFadeOut && eFadeState==FADED_OUT && !IsWidgetDisplayEnabled()) {
        QueueClearObjectivesAfterFadeOut=false;
        Invoke("ClearObjectives",0);
    }
    if (CanBeVisible() && !UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QConsole())) Invoke("Update",0);
    BlockingXPArea.SetValue(ShouldProvideQuads() && !GetMemberBool("CanShowXP"));
    CanShowNextObjective.SetValue(!QueueClearObjectivesAfterFadeOut && GetMemberBool("CanAddMessage"));
    HUDComponentBase::UpdateDisplayObject();
}
static_assert(sizeof(Scaleform::GFx::Value)==32,"Value size");
static_assert(sizeof(BSGFxObject)==56,"UI object size");
static_assert(sizeof(BSGFxDisplayObject)==80,"Display object size");
static_assert(sizeof(BSGFxShaderFXTarget)==176,"Shader target size");
static_assert(sizeof(HUDComponentBase)==248,"HUD component size");
static_assert(sizeof(HUDObjectiveUpdates)==624,"Objectives size");
static_assert(offsetof(HUDObjectiveUpdates,CurrentObjective)==464,"Current objective offset");
static_assert(offsetof(HUDObjectiveUpdates,ShowingExperience)==512,"XP sink offset");
static_assert(offsetof(HUDObjectiveUpdates,QueueClearObjectivesAfterFadeOut)==616,"Clear flag offset");
}   // namespace ns_HUDObjectiveUpdates_UpdateDisplayObject

// @f4 0x140a84740  game/interface/hud/HUDQuestNotifications.cpp:150
namespace ns_HUDQuestUpdates_ctor {
namespace Scaleform {
namespace GFx {

// A movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateString  src: PC_PDB_2019 (bound name)
    void CreateString(class Value* value, const char* string);
};

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VTC_ManagedBit = 0x40,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;

protected:
    // Leaves the value unset, for the game's GFxValue, whose constructor does not initialise it.  src: reasoned
    // (the game's code stores nothing before passing a new GFxValue to GetChildElement)
    struct NoInit {};
    Value(NoInit) {}
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() : Scaleform::GFx::Value(NoInit()) {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds (0x38 bytes: the value and its display data).  src: PC_PDB_2019 (class name);
// size src: reasoned (BSTSmallArrayHeapAllocator<0x118> holds five)
class BSGFxObject : public GFxValue {
public:
    // BSGFxObject::BSGFxObject  // src: PC_PDB_2019 (bound name)
    BSGFxObject(const Scaleform::GFx::Value& value);
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
    // BSGFxObject::SetMemberString  src: PC_PDB_2019 (bound name)
    void SetMemberString(const char* name, const char* value);
    // BSGFxObject::GetMemberFloat  // src: PC_PDB_2019 0x1420f1020
    float GetMemberFloat(const char* name) const;
    // BSGFxObject::GetParentMovie  // src: PC_PDB_2019 (bound name)
    Scaleform::GFx::Movie& GetParentMovie();
    // BSGFxObject::Invoke  src: PC_PDB_2019 (bound name)
    bool Invoke(const char* name, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, uint32_t argCount);

    uint8_t displayData[0x18];
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    // How a display object is created inside its parent.  src: PC_PDB_2019 (struct name); size src: reasoned
    struct DisplayObjectInit {
        uint8_t pad00[0x110];
    };

    virtual ~BSGFxDisplayObject();
    // BSGFxDisplayObject::SetText  src: PC_PDB_2019 (bound name)
    bool SetText(const char* text);
    uint8_t pad40[0x10];
};

enum BSEventNotifyControl {
    kContinue = 0,
};


// The HUD colours.  src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kPlayerSetColor = 3,
    kPowerArmorColorOnly = 4,
    kWarningColor = 5,
    kAltWarningColor = 6,
    kCustomColor = 7,
};

enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&data[index]) T(item);
        }
        return index;
    }
    uint32_t Add(T&& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&data[index]) T(static_cast<T&&>(item));
        return index;
    }
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4: shaderFXObjects at +0x90)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    // BSGFxShaderFXTarget::BSGFxShaderFXTarget  // src: PC_PDB_2019 0x1420f1770
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    // src: PC_PDB_2019 (bound name)
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

// The HUD modes a HUD part shows in.  src: PC_PDB_2019 (struct name)

// One part of the HUD.  src: PC_PDB_2019 (class name); size src: reasoned (the first member of each part at +0xF8)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    // HUDComponentBase::HUDComponentBase  // src: PC_PDB_2019 0x140a22a70
    HUDComponentBase(const Scaleform::GFx::Value& value, const char* name, const HUDModeInitParams& params);

protected:
    // HUDComponentBase::SetDisplayWarningColor  src: PC_PDB_2019 (bound name)
    void SetDisplayWarningColor(bool warning);

public:

    uint8_t padB0[0x38];
    float fadePerSecond;   // +E8
    uint8_t padEC[0xc];
};

// The HUD modes of each HUD part.  src: PC_PDB_2019 (namespace name)
namespace nsHUDModes {
    // src: PC_PDB_2019 (bound names)
    const HUDModeInitParams& QActionPointsMeterModesA();
}
// nsHUDModes::QExperienceMeterModesA  src: PC_PDB_2019 0x140a4f7e0
const HUDModeInitParams& nsHUDModes_QExperienceMeterModesA();
// nsHUDModes::QQuestUpdateModesA  src: PC_PDB_2019 0x140a4fa40
const HUDModeInitParams& nsHUDModes_QQuestUpdateModesA();

// How fast quest updates fade.  src: PC_PDB_2019 (bound name)
extern SettingT<INISettingCollection> fQuestFadePerSecond;

// src: PC_PDB_2019 (class name); size src: reasoned (the next member at +0x128)
class BSTValueEventSink_HUDNotificationDisplayEvent {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSink_HUDNotificationDisplayEvent();
    uint8_t pad00[0x30];
};

// The HUD's quest update notices.  src: PC_PDB_2019 (class name); layout src: PC_PDB_2019
class HUDQuestUpdates : public HUDComponentBase {
public:
    HUDQuestUpdates(const Scaleform::GFx::Value& value, const char* name);
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    BSTValueEventSink_HUDNotificationDisplayEvent QuestUpdateDisplayData;  // +0F8
    BSGFxShaderFXTarget UpdateType_tf;      // +128
    BSGFxShaderFXTarget QuestName_tf;       // +1D8
};

// Builds the notice's texts, sizes them from the left and clears them.  src: PC_PDB_2019 0x140a84740
HUDQuestUpdates::HUDQuestUpdates(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes_QQuestUpdateModesA()),
      UpdateType_tf(*GetChildElement(this, GFxValue(), "UpdateType_tf")),
      QuestName_tf(*GetChildElement(this, GFxValue(), "QuestName_tf"))
{
    fadePerSecond = fQuestFadePerSecond.uValue.f;
    UpdateType_tf.SetMemberString("autoSize", "left");
    QuestName_tf.SetMemberString("autoSize", "left");
    UpdateType_tf.SetText(0);
    QuestName_tf.SetText(0);
}
}   // namespace ns_HUDQuestUpdates_ctor

// @f4 0x140a848a0  game/interface/hud/HUDQuestNotifications.cpp:161
namespace ns_HUDQuestUpdates_dtor {
class BSFixedStringCS {const char* data;public:~BSFixedStringCS();};
struct HUDNotificationDisplayData {BSFixedStringCS PrefixText,MessageText;};
class HUDNotificationDisplayEvent:public BSTValueEvent<HUDNotificationDisplayData> {};
template<class T> class BSTEventSink {public:virtual ~BSTEventSink(){};};
template<class T> class BSTEventSource {public:void UnregisterSink(BSTEventSink<T>*);};
namespace BSTGlobalEvent {template<class T> class EventSource {unsigned char base[16];public:BSTEventSource<T> source;};}
extern BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent;
template<class T> class BSTValueEventSink:public BSTEventSink<T> {
public:
 struct BSTEventValueData {BSTOptional<HUDNotificationDisplayData> OptionalValue;bool EventReceived;} EventDataStruct;
 BSSpinLock DataLock;
 virtual ~BSTValueEventSink() {if(BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent)BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent->source.UnregisterSink(this);}
};
class HUDComponentBase:public BSGFxShaderFXTarget {unsigned char storage[72];public:virtual ~HUDComponentBase();};
class HUDQuestUpdates:public HUDComponentBase {
 BSTValueEventSink<HUDNotificationDisplayEvent> QuestUpdateDisplayData;
 BSGFxShaderFXTarget UpdateType_tf,QuestName_tf;
public:virtual ~HUDQuestUpdates();
};
// src: PC_PDB_2019 0x140a848a0
HUDQuestUpdates::~HUDQuestUpdates() {}
}   // namespace ns_HUDQuestUpdates_dtor

// @f4 0x140a84960  game/interface/hud/HUDQuestNotifications.cpp:166
namespace ns_HUDQuestUpdates_UpdateDisplayObject {
class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS&);
    ~BSFixedStringCS();
    const char* QString() const;

private:
    const char* data;
};

namespace Scaleform {
namespace GFx {
class Value;
}
}

namespace UIUtils {
void SetText(Scaleform::GFx::Value& object, const char* text, bool html, bool translate);
}

class BSGFxDisplayObject {
public:
    bool SetText(const char* text);

private:
    unsigned char displayState[0xB8];
};

class HUDComponentBase {
public:
    virtual void UpdateDisplayObject();
    void SetWidgetDisplayEnabled(bool enabled);

private:
    unsigned char componentState[0xF0];
};

struct HUDNotificationData {
    BSFixedStringCS title;
    BSFixedStringCS description;
};

template <class T>
class BSTOptional {
public:
    BSTOptional(const BSTOptional& other) : hasValue(false) {
        if (other.hasValue) {
            new (&storage) T(other.Get());
            hasValue = true;
        }
    }

    ~BSTOptional() {
        if (hasValue) {
            reinterpret_cast<T*>(&storage)->~T();
        }
    }

    bool HasValue() const { return hasValue; }
    const T& Get() const { return *reinterpret_cast<const T*>(&storage); }

private:
    typename std::aligned_storage<sizeof(T), __alignof(T)>::type storage;
    bool hasValue;
};

class HUDNotificationDisplayEvent {
public:
    typedef HUDNotificationData ValueType;
};

template <class Event>
class BSTValueEventSink {
public:
    class BSTEventValueData {
    public:
        BSTOptional<typename Event::ValueType> value;
        bool eventReceived;
    };

    BSTEventValueData CopyEventData() {
        BSAutoLock<BSSpinLock> guard(lock);
        BSTEventValueData snapshot = eventData;
        eventData.eventReceived = false;
        return snapshot;
    }

private:
    void* vtable;
    BSTEventValueData eventData;
    BSSpinLock lock;
};

namespace Scaleform {
namespace GFx {
class Value {
    void* state[4];
};
}
}

class HUDQuestUpdates : public HUDComponentBase {
    void UpdateDisplayObject() override;

    BSTValueEventSink<HUDNotificationDisplayEvent> notification;
    BSGFxDisplayObject titleText;
    Scaleform::GFx::Value descriptionText;
};

// src: PC_PDB_2019 0x140a84960
void HUDQuestUpdates::UpdateDisplayObject() {
    const auto eventCopy = notification.CopyEventData();
    if (eventCopy.eventReceived) {
        const bool hasNotification = eventCopy.value.HasValue();
        SetWidgetDisplayEnabled(hasNotification);
        if (hasNotification) {
            titleText.SetText(eventCopy.value.Get().title.QString());
            UIUtils::SetText(descriptionText, eventCopy.value.Get().description.QString(), false, true);
        }
    }
    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace ns_HUDQuestUpdates_UpdateDisplayObject

// @f4 0x140a862a0  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_HUDNotificationDisplayEvent_dtor {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);



// src: modding community (Buffout 4 PDB)

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor_2(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor_2(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// What a HUD notification shows: two strings.  src: reasoned (destroyed as two BSFixedStringCS)
struct HUDNotificationDisplayData {
    BSFixedStringCS first;
    BSFixedStringCS second;
};
template <>
struct BSTValueEventValue<HUDNotificationDisplayEvent> {
    typedef HUDNotificationDisplayData Type;
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Sends events of one type to its sinks.  src: RTTI
template <class Event>
class BSTEventSource {
public:
    // BSTEventSource<HUDNotificationDisplayEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<Event>* sink);
};

namespace BSTGlobalEvent {
// A global event source: an event source that goes away with the data model.  src: modding community (Buffout 4 PDB)
template <class Event>
class EventSource {
public:
    uint8_t pad00[0x10];
    BSTEventSource<Event> source;  // src: reasoned (+0x10)
};
}

// The global source of HUDNotificationDisplayEvent, when it exists.  src: reasoned
extern BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent;

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTOptional<typename BSTValueEventValue<Event>::Type> optionalValue;
        bool eventReceived;
    };

    ~BSTValueEventSink();

    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// Stops listening to the global source; the held value goes with the object.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSink<HUDNotificationDisplayEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent->source.UnregisterSink(this);
    }
}
}   // namespace ns_BSTValueEventSink_HUDNotificationDisplayEvent_dtor

// @f4 0x140a86960
namespace ns_BSTValueEventSink_HUDNotificationDisplayEvent_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140a86960
// Game/Interface/HUD/HUDQuestNotifications.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    const char* pString;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// Layout from BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>'s constructor (0x140a6bd20).  src: modding community (names)
template <class Event>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* pSink);

    struct SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    };

    BSSpinLock kLock;
    SinkArray SinksA;
    SinkArray PendingRegisterA;
    SinkArray PendingUnregisterA;
    bool bNotifying;
};



template <class Traits>
struct BSTSingletonSDMBase : public Traits
{
};

template <class T, class Policy>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Policy> >, public Policy
{
};

namespace BSTGlobalEvent
{
    struct KillSDMEvent;

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent>,
                        public BSTSingletonSDM<EventSource<Event>, BSTSingletonSDMOpStaticBuffer<EventSource<Event> > >
    {
    public:
        static EventSource* GetInstance();

        BSTEventSource<Event> kSource;
    };

    template <class Event>
    inline void UnregisterSink(BSTEventSink<Event>* pSink)
    {
        if (EventSource<Event>* pSource = EventSource<Event>::GetInstance())
            pSource->kSource.UnregisterSink(pSink);
    }
}

// From BSTValueEventSource<HUDNotificationDisplayEvent>::SetValue(const HUDNotificationDisplayData&) (0x140a74e90):
// two strings.  Member names are reasoned.
struct HUDNotificationDisplayData
{
    BSFixedStringCS strTitle;
    BSFixedStringCS strText;
};

class HUDNotificationDisplayEvent
{
public:
    typedef HUDNotificationDisplayData ValueType;
};

// BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>'s singleton pointer
extern BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent;

template <>
inline BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>* BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>::GetInstance()
{
    return BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent;
}

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    struct BSTEventValueData
    {
        BSTOptional<typename Event::ValueType> optValue;
        bool bEventReceived;
    };

    virtual ~BSTValueEventSink() { BSTGlobalEvent::UnregisterSink<Event>(this); }

    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;
};

// BSTValueEventSink<HUDNotificationDisplayEvent>::`scalar deleting destructor'
void* BSTValueEventSink_HUDNotificationDisplayEvent_scalar_deleting_dtor(BSTValueEventSink<HUDNotificationDisplayEvent>* p, unsigned int uiFlags)
{
    p->BSTValueEventSink<HUDNotificationDisplayEvent>::~BSTValueEventSink();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_BSTValueEventSink_HUDNotificationDisplayEvent_scalar_deleting_dtor

// @f4 0x140a86a10
namespace ns_BSTValueEventSink_HUDObjectiveDisplayEvent_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140a86a10
// Game/Interface/HUD/HUDQuestNotifications.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    const char* pString;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// Layout from BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>'s constructor (0x140a6bd20).  src: modding community (names)
template <class Event>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* pSink);

    struct SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    };

    BSSpinLock kLock;
    SinkArray SinksA;
    SinkArray PendingRegisterA;
    SinkArray PendingUnregisterA;
    bool bNotifying;
};



template <class Traits>
struct BSTSingletonSDMBase : public Traits
{
};

template <class T, class Policy>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Policy> >, public Policy
{
};

namespace BSTGlobalEvent
{
    struct KillSDMEvent;

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent>,
                        public BSTSingletonSDM<EventSource<Event>, BSTSingletonSDMOpStaticBuffer<EventSource<Event> > >
    {
    public:
        static EventSource* GetInstance();

        BSTEventSource<Event> kSource;
    };

    template <class Event>
    inline void UnregisterSink(BSTEventSink<Event>* pSink)
    {
        if (EventSource<Event>* pSource = EventSource<Event>::GetInstance())
            pSource->kSource.UnregisterSink(pSink);
    }
}

namespace nsHUDTypes
{
    // Reasoned from BSTValueEventSource<HUDObjectiveDisplayEvent>::SetValue (0x140a74f30): a string and two bytes.
    struct ObjectiveData
    {
        BSFixedStringCS strText;
        unsigned char cState;
        unsigned char cFlags;
    };
}

class HUDObjectiveDisplayEvent
{
public:
    typedef nsHUDTypes::ObjectiveData ValueType;
};

// BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>'s singleton pointer
extern BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent;

template <>
inline BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>* BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>::GetInstance()
{
    return BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent;
}

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    struct BSTEventValueData
    {
        BSTOptional<typename Event::ValueType> optValue;
        bool bEventReceived;
    };

    virtual ~BSTValueEventSink() { BSTGlobalEvent::UnregisterSink<Event>(this); }

    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;
};

// BSTValueEventSink<HUDObjectiveDisplayEvent>::`scalar deleting destructor'
void* BSTValueEventSink_HUDObjectiveDisplayEvent_scalar_deleting_dtor(BSTValueEventSink<HUDObjectiveDisplayEvent>* p, unsigned int uiFlags)
{
    p->BSTValueEventSink<HUDObjectiveDisplayEvent>::~BSTValueEventSink();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_BSTValueEventSink_HUDObjectiveDisplayEvent_scalar_deleting_dtor

// @f4 0x140a89470  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_CanDisplayNextHUDObjective_SetValueIfDifferent {
struct LockedValue
{
    char field_0[8];
    uint8_t value;
    uint8_t hasValue;
    char field_a[2];
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
void BSTValueEventSource_CanDisplayNextHUDObjective_BroadcastEvent(LockedValue* object);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

inline bool Matches(const LockedValue* object, uint8_t hasValue, uint8_t newValue)
{
    return hasValue != 0 && object->value == newValue ? 1 : 0;
}

// Sets a cached byte under its lock; returns whether the value changed.
bool BSTValueEventSource_CanDisplayNextHUDObjective_SetValueIfDifferent(LockedValue* object, const uint8_t* arValue)
{
    SpinLockGuard guard(&object->lock);
    uint8_t hadValue = object->hasValue;
    bool changed = !Matches(object, hadValue, *arValue);
    if (changed) {
        object->value = *arValue;
        if (!hadValue)
            object->hasValue = 1;
        BSTValueEventSource_CanDisplayNextHUDObjective_BroadcastEvent(object);
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_CanDisplayNextHUDObjective_SetValueIfDifferent

// @f4 0x140a89520  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_ObjectivesInWayOfXP_SetValueIfDifferent {
struct LockedValue
{
    char field_0[8];
    uint8_t value;
    uint8_t hasValue;
    char field_a[2];
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
void BSTValueEventSource_ObjectivesInWayOfXP_BroadcastEvent(LockedValue* object);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

inline bool Matches(const LockedValue* object, uint8_t hasValue, uint8_t newValue)
{
    return hasValue != 0 && object->value == newValue ? 1 : 0;
}

// Sets a cached byte under its lock; returns whether the value changed.
bool BSTValueEventSource_ObjectivesInWayOfXP_SetValueIfDifferent(LockedValue* object, const uint8_t* arValue)
{
    SpinLockGuard guard(&object->lock);
    uint8_t hadValue = object->hasValue;
    bool changed = !Matches(object, hadValue, *arValue);
    if (changed) {
        object->value = *arValue;
        if (!hadValue)
            object->hasValue = 1;
        BSTValueEventSource_ObjectivesInWayOfXP_BroadcastEvent(object);
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_ObjectivesInWayOfXP_SetValueIfDifferent
