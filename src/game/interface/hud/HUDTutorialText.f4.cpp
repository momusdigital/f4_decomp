// Functions of game/interface/hud/HUDTutorialText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include <type_traits>
#include "BSTArray.h"
#include "shared/BSTOptional.h"
#include "BSTSingletonSDM.h"
#include "shared/BSTValueEvent.h"
#include "BSTEventSink.h"
#include "types/HUDTutorialTextEvent.h"

// @f4 0x140ae0100  game/interface/hud/HUDTutorialText.cpp:29
namespace ns_HUDTutorialText_UpdateDisplayObject {
class BSFixedString {
public:
    BSFixedString(const BSFixedString&);
    ~BSFixedString();
    const char* QString() const;

private:
    const char* data;
};

namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    explicit Value(const char* text) : objectInterface(nullptr), type(VT_String) { data.string = text; }

    ~Value() {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
        type = VT_Undefined;
    }

private:
    enum ValueType : unsigned int { VT_Undefined = 0, VT_String = 6 };
    bool IsManagedValue() const { return (static_cast<unsigned char>(type >> 6) & 1) != 0; }
    ObjectInterface* objectInterface;
    ValueType type;
    union {
        const char* string;
        void* object;
    } data;
    size_t auxiliary;
};
}
}

class BSGFxObject {
public:
    bool Invoke(const char* method, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* arguments,
                unsigned int argumentCount);

private:
    unsigned char objectState[0x38];
};

class HUDComponentBase {
public:
    virtual void UpdateDisplayObject();

protected:
    BSGFxObject widget;

private:
    unsigned char componentState[0xB8];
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

class HUDTutorialTextEvent {
public:
    typedef BSFixedString ValueType;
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

void HUDComponentBase_EnableWidgetDisplay(HUDComponentBase* component);
void HUDComponentBase_DisableWidgetDisplay(HUDComponentBase* component);

class HUDTutorialText : public HUDComponentBase {
    void UpdateDisplayObject() override;

    BSTValueEventSink<HUDTutorialTextEvent> tutorialText;
};

// src: PC_PDB_2019 0x140ae0100
void HUDTutorialText::UpdateDisplayObject() {
    const auto copyEvent = tutorialText.CopyEventData();
    if (copyEvent.eventReceived) {
        if (copyEvent.value.HasValue()) {
            Scaleform::GFx::Value ctext(copyEvent.value.Get().QString());
            widget.Invoke("SetText", nullptr, &ctext, 1);
            HUDComponentBase_EnableWidgetDisplay(this);
        } else {
            HUDComponentBase_DisableWidgetDisplay(this);
        }
    }
    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace ns_HUDTutorialText_UpdateDisplayObject

// @f4 0x140ae0820
namespace ns_BSTValueEventSink_HUDTutorialTextEvent_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140ae0820
// Game/Interface/HUD/HUDTutorialText.cpp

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

class BSFixedString
{
public:
    ~BSFixedString();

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

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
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

// The value type is reasoned: one BSFixedString (8 bytes, destroyed by ~BSFixedString), as for HUDQuestVaultBoySwfName.
class HUDTutorialTextEvent
{
public:
    typedef BSFixedString ValueType;
};

// BSTGlobalEvent::EventSource<HUDTutorialTextEvent>'s singleton pointer
extern BSTGlobalEvent::EventSource<HUDTutorialTextEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent;

template <>
inline BSTGlobalEvent::EventSource<HUDTutorialTextEvent>* BSTGlobalEvent::EventSource<HUDTutorialTextEvent>::GetInstance()
{
    return BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent;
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

// BSTValueEventSink<HUDTutorialTextEvent>::`scalar deleting destructor'
void* BSTValueEventSink_HUDTutorialTextEvent_scalar_deleting_dtor(BSTValueEventSink<HUDTutorialTextEvent>* p, unsigned int uiFlags)
{
    p->BSTValueEventSink<HUDTutorialTextEvent>::~BSTValueEventSink();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_BSTValueEventSink_HUDTutorialTextEvent_scalar_deleting_dtor

// @f4 0x140ae0920  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_HUDTutorialTextEvent_CopyEventData {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();

    void* data;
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
        char bytes[8];
    } AlignedBuffer;     // +0x00
    bool hasValue;       // +0x08
};




template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<BSFixedString> OptionalValue;     // +0x00
        bool EventReceived;     // +0x10
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x20
};

// src: PC_PDB_2019 0x140ae0920
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<HUDTutorialTextEvent>::BSTEventValueData
BSTValueEventSink<HUDTutorialTextEvent>::CopyEventData(CopyEventDataAction eActionFlag)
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
}   // namespace ns_BSTValueEventSink_HUDTutorialTextEvent_CopyEventData
