// Functions of Havok/physics/physics/dynamics/world/events/dispatchers/hknpEventMergeAndDispatcher in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include "BSTArray.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "types/hkCommand.h"
#include "types/hknpEvent.h"
#include "hknpCollisionTypes.h"

// @f4 0x1417745b0  Havok/physics/physics/dynamics/world/events/dispatchers/hknpEventMergeAndDispatcher.cpp:16
void hknpEventDispatcher_ctor(void* object);

extern const char hknpEventMergeAndDispatcher_vftable;

struct EventDispatcher {
    const void* vtable;
    uint8_t unk08[0x50];
    uint64_t* slot58;
    uint32_t words[2];
    uint32_t unk68;
};

EventDispatcher* hknpEventMergeAndDispatcher_ctor(EventDispatcher* object)
{
    hknpEventDispatcher_ctor(object);
    object->vtable = (const void*)&hknpEventMergeAndDispatcher_vftable;
    object->words[1] = 0x80000000u;
    object->slot58 = 0;
    object->words[0] = 0;
    return object;
}

// @f4 0x1417745f0  Havok/physics/physics/dynamics/world/events/dispatchers/hknpEventMergeAndDispatcher.cpp:20
namespace ns_hknpEventMergeAndDispatcher_exec {
struct hknpBinaryBodyEvent : hknpEvent {
  int m_bodyIds[2];
};
struct hknpUnaryBodyEvent : hknpEvent {
  int m_bodyId;
};
struct hknpTriggerEvent : hknpBinaryBodyEvent {
  unsigned char m_source, m_status;
  unsigned m_shapeKeys[2];
};
class hknpWorld;
class hknpSolverData;
struct hknpEventHandlerInput {
  hknpWorld* m_world;
  hknpSolverData* m_solverData;
  void *m_commandWriter;
  hknpSimulationThreadContext* m_simulationThreadContext;
  int m_bodiesAreReversed;
};
extern void hkSignal2_hknpEventHandlerInput_hknpEvent_fire_hknpEventDispatcher_2(void *, const hknpEventHandlerInput &,
                          const hknpEvent &);

class hknpEventDispatcher : public hkReferencedObject {
protected:
  struct Entry {
    unsigned short m_nextEntry, m_eventType;
    void *m_signal;
  };
  hknpWorld* m_world;
  hknpSolverData* m_solverData;
  void *m_commandWriter;
  hknpSimulationThreadContext* m_simulationThreadContext;
  int m_firstFreeElement;
  hkArray<Entry> m_entryPool;
  hkArray<unsigned short> m_bodyToEntryMap;
  void fire(unsigned short first, const hknpEventHandlerInput &input,
            const hknpEvent &event) {
    for (unsigned short idx = first; idx != 0xffff;
         idx = m_entryPool[idx].m_nextEntry) {
      Entry &entry = m_entryPool[idx];
      if (event.m_secondaryType == entry.m_eventType)
        hkSignal2_hknpEventHandlerInput_hknpEvent_fire_hknpEventDispatcher_2(&entry.m_signal, input, event);
    }
  }
  void dispatchBody(int body, int reversed, hknpEventHandlerInput &input,
                    const hknpEvent &event) {
    if (static_cast<unsigned>(body) <
        static_cast<unsigned>(m_bodyToEntryMap.getSize())) {
      input.m_bodiesAreReversed = reversed;
      fire(m_bodyToEntryMap[body], input, event);
    }
  }

public:
  virtual void exec(const hkCommand &);
};
class hknpEventMergeAndDispatcher : public hknpEventDispatcher {
  struct TriggerEventWithCount {
    hknpTriggerEvent m_event;
    int m_count;
  };
  hkArray<TriggerEventWithCount> m_triggerEvents;

public:
  virtual void exec(const hkCommand &);
};

// src: PC_PDB_2019 0x1417745f0
void hknpEventMergeAndDispatcher::exec(const hkCommand &command) {
  const hknpEvent &event = static_cast<const hknpEvent &>(command);
  if (event.m_secondaryType != 0) {
    hknpEventHandlerInput input = {m_world, m_solverData, m_commandWriter,
                                   m_simulationThreadContext, 0};
    fire(m_bodyToEntryMap[0], input, event);
    if (event.m_secondaryType < 10) {
      const hknpBinaryBodyEvent &pair =
          static_cast<const hknpBinaryBodyEvent &>(event);
      for (int i = 0; i < 2; ++i)
        dispatchBody(pair.m_bodyIds[i], i, input, event);
    } else if (event.m_secondaryType >= 11 && event.m_secondaryType <= 19) {
      dispatchBody(static_cast<const hknpUnaryBodyEvent &>(event).m_bodyId, 0,
                   input, event);
    }
  } else {
    const hknpTriggerEvent &trigger =
        static_cast<const hknpTriggerEvent &>(event);
    int delta = trigger.m_status == 0 ? 1 : -1;
    for (int i = 0; i < m_triggerEvents.getSize(); ++i) {
      const hknpTriggerEvent &previous = m_triggerEvents[i].m_event;
      if (previous.m_bodyIds[0] == trigger.m_bodyIds[0] &&
          previous.m_bodyIds[1] == trigger.m_bodyIds[1] &&
          previous.m_shapeKeys[0] == trigger.m_shapeKeys[0] &&
          previous.m_shapeKeys[1] == trigger.m_shapeKeys[1]) {
        m_triggerEvents[i].m_count += delta;
        return;
      }
    }
    TriggerEventWithCount newEvent = {trigger, delta};
    m_triggerEvents.pushBack(newEvent);
  }
}
}   // namespace ns_hknpEventMergeAndDispatcher_exec

// @f4 0x141774880  Havok/physics/physics/dynamics/world/events/dispatchers/hknpEventMergeAndDispatcher.cpp:57
namespace ns_hknpEventMergeAndDispatcher_flushRemainingEvents {
// src: PC_PDB_2019 0x141774880
struct hknpEvent {
    unsigned short m_sizePaddedTo16;
    unsigned short m_filterBits;
    unsigned short m_type;
    unsigned short m_reserved6;
    unsigned int m_bodyIds[2];
};

struct hkCommand : public hknpEvent {};

struct TriggerEventWithCount : public hkCommand {
    unsigned char m_event_m_source;
    unsigned char m_event_m_status;
    unsigned char m_reserved12[10];
    int m_count;
};

class hknpWorld;
class hknpSolverData;
struct hknpEventHandlerInput {
    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    void* m_commandWriter;
    hknpSimulationThreadContext* m_simulationThreadContext;
    int m_bodyIndex;
};

template <typename A, typename B>
class hkSignal2 {
public:
    void fire(A a, B b);
    void* m_slots;
};

template <>
void hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>::fire(const hknpEventHandlerInput& a, const hknpEvent& b);

struct hknpEventMergeAndDispatcher {
    struct Entry {
        unsigned short m_next;
        unsigned short m_eventType;
        unsigned int m_reserved4;
        hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> m_signal;
    };

    virtual void flushRemainingEvents();

    void* m_memSizeAndFlags;
    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    void* m_commandWriter;
    hknpSimulationThreadContext* m_simulationThreadContext;
    void* m_reserved30;
    Entry* m_entries;
    unsigned int m_entriesSize;
    unsigned int m_entriesCap;
    unsigned short* m_bodyHeads;
    unsigned int m_bodyHeadsSize;
    TriggerEventWithCount* m_pendingEventsData;
    int m_pendingEventsSize;
    int m_pendingEventsCap;
};

void hknpEventMergeAndDispatcher::flushRemainingEvents() {
    for (int i = 0; i < m_pendingEventsSize; ++i) {
        TriggerEventWithCount& cmd = m_pendingEventsData[i];
        int c = cmd.m_count;
        cmd.m_event_m_status = (c < 0) ? 1 : ((c == 0) ? 2 : 0);

        hknpEventHandlerInput input;
        input.m_world = m_world;
        input.m_solverData = m_solverData;
        input.m_commandWriter = m_commandWriter;
        input.m_simulationThreadContext = m_simulationThreadContext;
        input.m_bodyIndex = 0;

        const hkCommand& command = m_pendingEventsData[i];
        unsigned short idx = m_bodyHeads[0];
        while (idx != 0xffff) {
            Entry& e = m_entries[idx];
            if (command.m_type == e.m_eventType) {
                e.m_signal.fire(input, command);
            }
            idx = m_entries[idx].m_next;
        }

        unsigned short type = command.m_type;
        if (type < 10) {
            for (int j = 0; j < 2; ++j) {
                int bodyId = static_cast<int>(command.m_bodyIds[j]);
                if (static_cast<unsigned int>(bodyId) < m_bodyHeadsSize) {
                    input.m_bodyIndex = j;
                    unsigned short bidx = m_bodyHeads[bodyId];
                    while (bidx != 0xffff) {
                        Entry& e = m_entries[bidx];
                        if (command.m_type == e.m_eventType) {
                            e.m_signal.fire(input, command);
                        }
                        bidx = m_entries[bidx].m_next;
                    }
                }
            }
        } else if ((unsigned short)(type - 11) <= 8) {
            int bodyId = static_cast<int>(command.m_bodyIds[0]);
            if (static_cast<unsigned int>(bodyId) < m_bodyHeadsSize) {
                input.m_bodyIndex = 0;
                unsigned short bidx = m_bodyHeads[bodyId];
                while (bidx != 0xffff) {
                    Entry& e = m_entries[bidx];
                    if (command.m_type == e.m_eventType) {
                        e.m_signal.fire(input, command);
                    }
                    bidx = m_entries[bidx].m_next;
                }
            }
        }
    }
    m_pendingEventsSize = 0;
}
}   // namespace ns_hknpEventMergeAndDispatcher_flushRemainingEvents

// @f4 0x141774b60  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpEventMergeAndDispatcher {
// src: PC_PDB_2019 0x140060630 (twin 0x141774b60)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hknpEventMergeAndDispatcher

// @f4 0x141774bd0
namespace ns_hknpEventMergeAndDispatcher_dtor {
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

struct hknpEventMergeAndDispatcher {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_world;
    uint64_t m_solverData;
    uint64_t m_commandWriter;
    uint64_t m_simulationThreadContext;
    uint64_t unk30;
    uint64_t m_entryPool_m_data;
    uint64_t unk40;
    uint64_t m_bodyToEntryMap_m_data;
    uint64_t unk50;
    void* m_triggerEvents_m_data;
    uint32_t m_triggerEvents_m_size;
    int32_t m_triggerEvents_m_capacityAndFlags;
};

void hknpEventDispatcher_dtor(hknpEventMergeAndDispatcher* buffer);

void hknpEventMergeAndDispatcher_dtor(hknpEventMergeAndDispatcher* buffer)
{
    int32_t count = buffer->m_triggerEvents_m_capacityAndFlags;
    buffer->m_triggerEvents_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 32;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->Deallocate(buffer->m_triggerEvents_m_data, bytes);
    }
    buffer->m_triggerEvents_m_data = 0;
    buffer->m_triggerEvents_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    hknpEventDispatcher_dtor(buffer);
}
}   // namespace ns_hknpEventMergeAndDispatcher_dtor

// @f4 0x141774c30  Havok/physics/physics/dynamics/world/events/dispatchers/hknpEventMergeAndDispatcher.h:23
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpEventMergeAndDispatcher_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141774d40  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hknpEventMergeAndDispatcher {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141774d40)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpEventMergeAndDispatcher

// @f4 0x141774da0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpEventMergeAndDispatcher_TriggerEventWithCount_pushBack {
struct IntArray;

struct TriggerEventWithCount
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t m_count;
};

struct EntryArray
{
    TriggerEventWithCount* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,IntArray*,uint32_t);

void hkArrayBase_hknpEventMergeAndDispatcher_TriggerEventWithCount_pushBack(EntryArray* array, void* alloc, const TriggerEventWithCount* t)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (IntArray*)array, 0x20);

    TriggerEventWithCount* slot = array->data + array->size;
    if (slot != 0)
        *slot = *t;

    array->size++;
}
}   // namespace ns_hkArrayBase_hknpEventMergeAndDispatcher_TriggerEventWithCount_pushBack

// @f4 0x141774e30  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpEventMergeAndDispatcher {
// src: PC_PDB_2019 0x140060630 (twin 0x141774e30)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpEventMergeAndDispatcher

// @f4 0x141774eb0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hknpEventMergeAndDispatcher {
struct IntArray;

struct TriggerEventWithCount
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t m_count;
};

struct EntryArray
{
    TriggerEventWithCount* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray*,uint32_t);

void hkArray_pushBack_hknpEventMergeAndDispatcher(EntryArray* array, const TriggerEventWithCount* e)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray*)array, 0x20);

    TriggerEventWithCount* slot = array->data + array->size;
    if (slot != 0)
        *slot = *e;

    array->size++;
}
}   // namespace ns_hkArray_pushBack_hknpEventMergeAndDispatcher
