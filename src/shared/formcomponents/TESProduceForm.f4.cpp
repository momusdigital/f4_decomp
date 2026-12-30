// Functions of shared/formcomponents/TESProduceForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "BSTEventSink.h"
#include "NiPointer.h"
#include "NiAVObject.h"

// @f4 0x1401636d0  bscore/BSTGlobalEvent.h:112
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct PickRefStateChangedEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<PickRefStateChangedEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;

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
    class EventSource<PickRefStateChangedEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<PickRefStateChangedEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent = static_cast<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<PickRefStateChangedEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}

// @f4 0x140163e80  gamebryo/corelibs/nimain/NiSwitchNode.inl:18

// src: Gamebryo (NiTArray: base pointer at 0x8, its size at 0x12)
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};


// src: Gamebryo (NiNode: its children at 0x120)
class NiNode : public NiAVObject
{
public:
    NiTArray<NiPointer<NiAVObject> > m_kChildren;
    char cNodeData[0x8];
};

// src: PC_PDB_2019 (NiSwitchNode, 368 bytes: m_iIndex at 0x144)
class NiSwitchNode : public NiNode
{
public:
    NiAVObject* GetActiveChild() const;

    unsigned short m_uFlags;
    int m_iIndex;
};

// The child the switch shows, or null when the index is out of range.
// src: PC_PDB_2019 0x140163e80
NiAVObject* NiSwitchNode::GetActiveChild() const
{
    return m_iIndex >= 0 && m_iIndex < m_kChildren.GetSize() ? m_kChildren.GetAt(m_iIndex) : NiPointer<NiAVObject>();
}
