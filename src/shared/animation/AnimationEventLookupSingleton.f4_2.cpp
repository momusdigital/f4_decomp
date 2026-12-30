// Functions of shared/animation/AnimationEventLookupSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "BSTEventSink.h"

// @f4 0x14002d460  bscore/BSTGlobalEvent.h:112
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct AnimationDataCleanupEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<AnimationDataCleanupEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<AnimationDataCleanupEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent = static_cast<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}

// @f4 0x14002e8e0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_ImportantEventData_BSTArrayHeapAllocator_DestructItems {
class BSFixedString;
extern void BSFixedString_dtor(BSFixedString*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
class BSTSmallArrayHeapAllocatorCore;
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore* self);

class BSFixedString {
    const char* data;
public:
    ~BSFixedString() { BSFixedString_dtor(this); }
};
class BSTSmallArrayHeapAllocatorCore {
protected:
    unsigned capacity;
};
template<class T, unsigned Count>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore {
    union {
        T* heap;
        unsigned char local[sizeof(T) * Count];
    };
    BSTArrayBase elements;
    T* GetData() { return capacity >> 31 ? reinterpret_cast<T*>(local) : heap; }
public:
    ~BSTSmallArray() {
        if (GetData()) {
            unsigned size = elements.size;
            T* item = GetData();
            if (size) {
                size_t remaining = size;
                do {
                    item->~T();
                    ++item;
                } while (--remaining);
            }
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            elements.size = 0;
        }
        BSTArrayBase_dtor(&elements);
    }
};
struct ImportantEventData {
    BSFixedString EventName;
    BSTSmallArray<BSFixedString, 1> ClipGeneratorNameA;
    bool bMotionDriven;
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x14002e8e0
void BSTArray<ImportantEventData, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    ImportantEventData* item = static_cast<ImportantEventData*>(data) + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            item->~ImportantEventData();
            ++item;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_ImportantEventData_BSTArrayHeapAllocator_DestructItems
