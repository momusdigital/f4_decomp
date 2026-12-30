// Functions of Havok/behavior/behavior/sequence/hkbSequencedData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"
#include "hkbContext.h"
#include "shared/hkbVariableValue.h"
#include "types/hkbSequencedData.h"
#include "types/hkbEventPayload.h"
#include "types/hkbSymbolIdMap.h"
#include "types/hkbEventQueue.h"

// @f4 0x141a789e0  Havok/behavior/behavior/sequence/hkbSequencedData.cpp:18
namespace ns_hkbEventSequencedData_ctor_hkbSequencedData {



template <class T, class Allocator>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkbEventSequencedData : public hkbSequencedData
{
public:
    struct SequencedEvent;

    hkbEventSequencedData();
    virtual ~hkbEventSequencedData();

    hkArray<SequencedEvent, hkContainerHeapAllocator> m_events;
};

// src: PC_PDB_2019 0x141a789e0
hkbEventSequencedData::hkbEventSequencedData()
{
}
}   // namespace ns_hkbEventSequencedData_ctor_hkbSequencedData

// @f4 0x141a78c30  Havok/behavior/behavior/sequence/hkbSequencedData.cpp:28
namespace ns_hkbEventSequencedData_update {
class hkbNode : public hkReferencedObject {};
class hkbSequence : public hkbNode {};

class hkbEventBase {
public:
    explicit hkbEventBase(int id, hkbEventPayload* payload = 0) : m_id(id), m_payload(payload) {}
    int getId() const { return m_id; }
    void setId(int id) { m_id = id; }

private:
    int m_id;
    hkbEventPayload* m_payload;
};

class hkbEvent : public hkbEventBase {
public:
    hkbEvent(int id, hkbEventPayload* payload, hkbNode* sender) : hkbEventBase(id, payload), m_sender(sender) {}

private:
    hkbNode* m_sender;
};

template <class T> class hkQueue {
public:
    void enqueue(const T& value)
    {
        if (m_size >= m_capacity) {
            if (m_capacity == 0)
                setCapacity(8);
            else
                setCapacity(m_capacity * 2);
        }
        if (m_tail == m_capacity)
            m_tail = 0;
        m_data[m_tail] = value;
        ++m_tail;
        ++m_size;
    }

    void setCapacity(int capacity);
private:

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_size;
};

class hkbEventQueue : public hkQueue<hkbEvent> {};


class hkbEventSequencedData : public hkReferencedObject {
public:
    // nextEvent is a nonnegative cursor into the time-ordered sequence.
    virtual void update(hkbSequence* sequence, const hkbContext& context, float time,
                        hkbEventQueue& eventQueue, hkbSymbolIdMap* variableIdMap,
                        hkbSymbolIdMap* eventIdMap, int& nextEvent);

private:
    struct SequencedEvent {
        hkbEvent m_event;
        float m_time;
    };

    hkArray<SequencedEvent> m_events;
};

// src: PC_PDB_2019 0x141a78c30
void hkbEventSequencedData::update(hkbSequence* sequence, const hkbContext&, float time,
                                   hkbEventQueue& eventQueue, hkbSymbolIdMap*,
                                   hkbSymbolIdMap* eventIdMap, int& nextSampleInOut)
{
    const int eventCount = m_events.getSize();
    if (!eventCount)
        return;

    while (nextSampleInOut < eventCount && time >= m_events[nextSampleInOut].m_time) {
        hkbEvent event(m_events[nextSampleInOut].m_event.getId(), 0, sequence);
        if (eventIdMap)
            event.setId(eventIdMap->getExternal(event.getId()));
        eventQueue.enqueue(event);
        ++nextSampleInOut;
    }
}
}   // namespace ns_hkbEventSequencedData_update

// @f4 0x141a78e80  Havok/behavior/behavior/sequence/hkbSequencedData.cpp:65
namespace ns_hkbRealVariableSequencedData_update {
class hkbSequence;
class hkbEventQueue;

class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int internalId) const;
    virtual int getInternal(int externalId) const;

    static int remap(int index, const hkbSymbolIdMap* source, const hkbSymbolIdMap* destination)
    {
        if (source == destination) {
            return index;
        }
        const int externalIndex = source ? source->getExternal(index) : index;
        return destination ? destination->getInternal(externalIndex) : externalIndex;
    }
};

struct hkbVariableValue
{
    int m_value;

    void setReal(float value)
    {
        memcpy(&m_value, &value, sizeof(value));
    }
};

class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<hkbVariableValue, hkContainerHeapAllocator> m_wordVariableValues;
};

class hkbBehaviorGraph
{
public:
    unsigned char unknownGraphData[0x100];
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
    unsigned char unknownPropertyIdMap[8];
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;
};

class hkbCharacter
{
public:
    unsigned char unknownCharacterData[0x80];
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

class hkbContext
{
public:
    hkbBehaviorGraph* getBehaviorGraph() const
    {
        return m_behaviorGraph ? m_behaviorGraph : m_character->m_behaviorGraph.val();
    }

    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbRealVariableSequencedData : public hkReferencedObject
{
public:
    struct Sample
    {
        float m_time;
        float m_value;
    };

    virtual void update(hkbSequence* sequence, const hkbContext& context, float time, hkbEventQueue& eventQueue,
        hkbSymbolIdMap* variableIdMap, hkbSymbolIdMap* eventIdMap, int& nextSample);

private:
    hkArray<Sample, hkContainerHeapAllocator> m_samples;
    int m_variableIndex;
};

// src: PC_PDB_2019 0x141a78e80
void hkbRealVariableSequencedData::update(hkbSequence*, const hkbContext& context, float time, hkbEventQueue&,
    hkbSymbolIdMap* variableIdMap, hkbSymbolIdMap*, int& nextSampleInOut)
{
    const int sampleCount = m_samples.getSize();
    if (sampleCount == 0) {
        return;
    }

    while (nextSampleInOut < sampleCount && time >= m_samples[nextSampleInOut].m_time) {
        ++nextSampleInOut;
    }

    float value;
    if (nextSampleInOut == 0) {
        value = m_samples[0].m_value;
    } else if (nextSampleInOut == sampleCount) {
        value = m_samples[sampleCount - 1].m_value;
    } else {
        const Sample& before = m_samples[nextSampleInOut - 1];
        const Sample& after = m_samples[nextSampleInOut];
        const float fraction = (time - before.m_time) / (after.m_time - before.m_time);
        value = (1.0f - fraction) * before.m_value + fraction * after.m_value;
    }

    const hkbSymbolIdMap* graphIdMap = context.getBehaviorGraph()->m_variableIdMap.val();
    const int variableIndex = hkbSymbolIdMap::remap(m_variableIndex, variableIdMap, graphIdMap);
    if (variableIndex != -1) {
        context.getBehaviorGraph()->m_variableValueSet->m_wordVariableValues[variableIndex].setReal(value);
    }
}
}   // namespace ns_hkbRealVariableSequencedData_update

// @f4 0x141a79110  Havok/behavior/behavior/sequence/hkbSequencedData.cpp:136
namespace ns_hkbBoolVariableSequencedData_update {
class hkbSequence;

// src: PC_PDB_2019 0x141a79110 (layout)
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int internalId) const; // src: PC_PDB_2019
    virtual int getInternal(int externalId) const; // src: PC_PDB_2019

    // src: reasoned name for translating between two internal ID spaces
    static int remap(int id, const hkbSymbolIdMap* source, const hkbSymbolIdMap* destination)
    {
        if (source == destination) {
            return id;
        }

        const int externalId = source ? source->getExternal(id) : id;
        return destination ? destination->getInternal(externalId) : externalId;
    }

private:
    hkArray<int> m_internalToExternalMap;
    hkPointerMap<int, int> m_externalToInternalMap;
};


// src: RTTI
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<hkbVariableValue> m_wordVariableValues; // src: reasoned from the indexed word store
};

// src: RTTI
class hkbBehaviorGraph : public hkReferencedObject
{
    // The preceding graph state is outside this partial layout.
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64;

public:
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap; // src: reasoned from the variable ID conversion
private:
    uint64_t : 64;

public:
    hkRefPtr<hkbVariableValueSet> m_variableValueSet; // src: reasoned from the word variable store
};

// src: RTTI
class hkbCharacter : public hkReferencedObject
{
    // The preceding character state is outside this partial layout.
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64;

public:
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph; // src: reasoned from the root behavior fallback
};

// src: PC_PDB_2019 0x141a79110 (layout)
class hkbContext
{
public:
    hkbBehaviorGraph* getRootBehavior() const // src: reasoned from the root behavior fallback
    {
        return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph.val();
    }

private:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
};


// src: PC_PDB_2019 0x141a79110 (layout)
class hkbBoolVariableSequencedData : public hkbSequencedData
{
public:
    virtual void update(hkbSequence* sequence, const hkbContext& context, float time, hkbEventQueue& eventQueue,
                        hkbSymbolIdMap* variableIdMap, hkbSymbolIdMap* eventIdMap, int& nextSampleInOut);

private:
    // src: PC_PDB_2019 0x141a79110 (sample type)
    struct Sample
    {
        float m_time; // src: reasoned from the sample time comparison
        hkBool m_value; // src: reasoned from the boolean variable assignment
    };

    hkArray<Sample> m_samples;
    int m_variableIndex;
};

// src: PC_PDB_2019 0x141a79110
void hkbBoolVariableSequencedData::update(hkbSequence*, const hkbContext& context, float time, hkbEventQueue&,
                                         hkbSymbolIdMap* variableIdMap, hkbSymbolIdMap*, int& nextSampleInOut)
{
    const int numSamples = m_samples.getSize();
    if (numSamples == 0) {
        return;
    }

    while (nextSampleInOut < numSamples && time >= m_samples[nextSampleInOut].m_time) {
        ++nextSampleInOut;
    }

    hkBool value;
    if (nextSampleInOut == 0) {
        value = m_samples[0].m_value;
    } else if (nextSampleInOut == numSamples) {
        value = m_samples[numSamples - 1].m_value;
    } else {
        const Sample& previous = m_samples[nextSampleInOut - 1];
        const Sample& next = m_samples[nextSampleInOut];
        const float fraction = (time - previous.m_time) / (next.m_time - previous.m_time);
        if (!(fraction >= 0.5f)) {
            value = previous.m_value;
        } else {
            value = next.m_value;
        }
    }

    const int variableIndex =
        hkbSymbolIdMap::remap(m_variableIndex, variableIdMap, context.getRootBehavior()->m_variableIdMap.val());

    if (variableIndex != -1) {
        context.getRootBehavior()->m_variableValueSet->m_wordVariableValues[variableIndex].m_value =
            static_cast<bool>(value);
    }
}
}   // namespace ns_hkbBoolVariableSequencedData_update

// @f4 0x141a79800  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_operator_assign_hkbBoolVariableSequencedData {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return hkContainerHeapAllocator_s_alloc;
    }
};


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElems, int elemSize);
};

namespace hkbBoolVariableSequencedData
{
struct Sample
{
    float m_time;
    int m_value;
};
}


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141a79800
template <>
hkArray<hkbBoolVariableSequencedData::Sample, hkContainerHeapAllocator>&
hkArray<hkbBoolVariableSequencedData::Sample, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int otherSize = a.m_size;
    const int minSize = otherSize > m_size ? m_size : otherSize;
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < otherSize)
    {
        int newCapacity = otherSize;
        if (newCapacity < capacity * 2)
            newCapacity = capacity * 2;
        hkResult result = hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, newCapacity, static_cast<int>(sizeof(hkbBoolVariableSequencedData::Sample)));
    }

    const hkbBoolVariableSequencedData::Sample* source = a.m_data;
    hkbBoolVariableSequencedData::Sample* dest = m_data;
    for (int i = 0; i < minSize; ++i)
        dest[i] = source[i];

    const int count = otherSize - minSize;
    const hkbBoolVariableSequencedData::Sample* source2 = a.m_data + minSize;
    hkbBoolVariableSequencedData::Sample* dest2 = m_data + minSize;
    for (int i = 0; i < count; ++i)
    {
        hkbBoolVariableSequencedData::Sample* p = dest2 + i;
        if (p)
            *p = source2[i];
    }
    m_size = otherSize;
    return *this;
}
}   // namespace ns_hkArray_operator_assign_hkbBoolVariableSequencedData

// @f4 0x141a798e0  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_operator_assign_hkbIntVariableSequencedData {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return hkContainerHeapAllocator_s_alloc;
    }
};


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElems, int elemSize);
};

namespace hkbIntVariableSequencedData
{
struct Sample
{
    float m_time;
    int m_value;
};
}


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141a798e0
template <>
hkArray<hkbIntVariableSequencedData::Sample, hkContainerHeapAllocator>&
hkArray<hkbIntVariableSequencedData::Sample, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int otherSize = a.m_size;
    const int minSize = otherSize > m_size ? m_size : otherSize;
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < otherSize)
    {
        int newCapacity = otherSize;
        if (newCapacity < capacity * 2)
            newCapacity = capacity * 2;
        hkResult result = hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, newCapacity, static_cast<int>(sizeof(hkbIntVariableSequencedData::Sample)));
    }

    const hkbIntVariableSequencedData::Sample* source = a.m_data;
    hkbIntVariableSequencedData::Sample* dest = m_data;
    for (int i = 0; i < minSize; ++i)
        dest[i] = source[i];

    const int count = otherSize - minSize;
    const hkbIntVariableSequencedData::Sample* source2 = a.m_data + minSize;
    hkbIntVariableSequencedData::Sample* dest2 = m_data + minSize;
    for (int i = 0; i < count; ++i)
    {
        hkbIntVariableSequencedData::Sample* p = dest2 + i;
        if (p)
            *p = source2[i];
    }
    m_size = otherSize;
    return *this;
}
}   // namespace ns_hkArray_operator_assign_hkbIntVariableSequencedData

// @f4 0x141a799c0  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_operator_assign_hkbRealVariableSequencedData {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return hkContainerHeapAllocator_s_alloc;
    }
};


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElems, int elemSize);
};

namespace hkbRealVariableSequencedData
{
struct Sample
{
    float m_time;
    float m_value;
};
}


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141a799c0
template <>
hkArray<hkbRealVariableSequencedData::Sample, hkContainerHeapAllocator>&
hkArray<hkbRealVariableSequencedData::Sample, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int otherSize = a.m_size;
    const int minSize = otherSize > m_size ? m_size : otherSize;
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < otherSize)
    {
        int newCapacity = otherSize;
        if (newCapacity < capacity * 2)
            newCapacity = capacity * 2;
        hkResult result = hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, newCapacity, static_cast<int>(sizeof(hkbRealVariableSequencedData::Sample)));
    }

    const hkbRealVariableSequencedData::Sample* source = a.m_data;
    hkbRealVariableSequencedData::Sample* dest = m_data;
    for (int i = 0; i < minSize; ++i)
        dest[i] = source[i];

    const int count = otherSize - minSize;
    const hkbRealVariableSequencedData::Sample* source2 = a.m_data + minSize;
    hkbRealVariableSequencedData::Sample* dest2 = m_data + minSize;
    for (int i = 0; i < count; ++i)
    {
        hkbRealVariableSequencedData::Sample* p = dest2 + i;
        if (p)
            *p = source2[i];
    }
    m_size = otherSize;
    return *this;
}
}   // namespace ns_hkArray_operator_assign_hkbRealVariableSequencedData

// @f4 0x141a79aa0  Havok/common/base/container/array/hkarray.inl:583
#pragma push_macro("s_alloc")
namespace ns_hkArray_operator_assign_hkbEventSequencedData {
#define s_alloc hkContainerHeapAllocator_s_alloc

class hkbNode;

struct hkbEvent
{
    int m_id;
    hkbEventPayload* m_payload;
    hkbNode* m_sender;
    __forceinline hkbEvent(const hkbEvent& e) : m_id(e.m_id), m_payload(e.m_payload), m_sender(e.m_sender) {}
};

struct hkbEventSequencedData
{
    struct SequencedEvent
    {
        hkbEvent m_event;
        float m_time;
        __forceinline SequencedEvent(const SequencedEvent& e) : m_event(e.m_event), m_time(e.m_time) {}
    };
};

typedef hkbEventSequencedData::SequencedEvent SequencedEvent;

// src: PC_PDB_2019 0x141a79aa0
hkArray<SequencedEvent, hkContainerHeapAllocator>& hkArray_operator_assign_hkbEventSequencedData(hkArray<SequencedEvent, hkContainerHeapAllocator>& self, const hkArray<SequencedEvent, hkContainerHeapAllocator>& a)
{
    self = a;
    return self;
}
}   // namespace ns_hkArray_operator_assign_hkbEventSequencedData
#pragma pop_macro("s_alloc")

// @f4 0x141a79ce0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbBoolVariableSequencedData_Sample_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkbBoolVariableSequencedData_Sample_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbBoolVariableSequencedData_Sample_reserve

// @f4 0x141a79d30  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbIntVariableSequencedData_Sample_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkbIntVariableSequencedData_Sample_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbIntVariableSequencedData_Sample_reserve

// @f4 0x141a79d80  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbRealVariableSequencedData_Sample_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkbRealVariableSequencedData_Sample_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbRealVariableSequencedData_Sample_reserve

// @f4 0x141a79dd0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbEventSequencedData_SequencedEvent_reserve {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkbEventSequencedData { public: struct SequencedEvent { uint64_t a, b, c, d; }; };

// src: PC_PDB_2019 0x141a79dd0
template <>
hkResult hkArrayBase<hkbEventSequencedData::SequencedEvent>::_reserve(hkMemoryAllocator& alloc, int n) {
    const int cap = getCapacity();
    if (cap < n) {
        int cc = (n < 2 * cap) ? 2 * cap : n;
        return hkArrayUtil::_reserve(alloc, this, cc, sizeof(hkbEventSequencedData::SequencedEvent));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkbEventSequencedData_SequencedEvent_reserve

// @f4 0x141a79ef0  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkbBoolVariableSequencedData_Sample_copyFromArray {
// hkArrayBase<hkbBoolVariableSequencedData::Sample>::copyFromArray
// src: PDB 1.10.155



struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElements, int elementSize);

    template <typename T>
    static void _copy(T* dst, const T* src, int numElements)
    {
        for (int i = 0; i < numElements; ++i)
        {
            dst[i] = src[i];
        }
    }

    template <typename T>
    static void _constructCopy(T* dst, const T* src, int numElements)
    {
        for (int i = 0; i < numElements; ++i)
        {
            T* slot = dst + i;
            if (slot)
            {
                *slot = src[i];
            }
        }
    }
};

struct Sample
{
    float m_time;
    unsigned int m_value;
};

template <typename T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

typedef hkArrayBase<Sample> SampleArray;

SampleArray& hkArrayBase_hkbBoolVariableSequencedData_Sample_copyFromArray(SampleArray* self, hkMemoryAllocator& alloc, const SampleArray& a)
{
    const int otherSize = a.m_size;
    int numToCopy = otherSize;
    if (numToCopy > self->m_size)
    {
        numToCopy = self->m_size;
    }

    const int capacity = self->m_capacityAndFlags & 0x3fffffff;
    if (capacity < otherSize)
    {
        int newCapacity = otherSize;
        if (newCapacity < capacity * 2)
        {
            newCapacity = capacity * 2;
        }
        hkArrayUtil::_reserve(alloc, self, newCapacity, sizeof(Sample));
    }

    hkArrayUtil::_copy(self->m_data, a.m_data, numToCopy);
    hkArrayUtil::_constructCopy(self->m_data + numToCopy, a.m_data + numToCopy, otherSize - numToCopy);

    self->m_size = otherSize;
    return *self;
}
}   // namespace ns_hkArrayBase_hkbBoolVariableSequencedData_Sample_copyFromArray

// @f4 0x141a7a0b0  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkbRealVariableSequencedData_Sample_copyFromArray {




class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkbRealVariableSequencedData
{
public:
    struct Sample
    {
        float m_time;
        float m_value;
    };
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    static __forceinline void constructWithArray(T* t, int n, const T* tcopy)
    {
        for (int i = 0; i < n; ++i)
            new ((t + i)) T(tcopy[i]);
    }

protected:
    // Assigns a's elements: reserve, destroy the surplus, assign the overlap, copy-construct the rest.
    // src: PC_PDB_2019 0x141a7a0b0
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<false>)
    {
        const int oldSize = m_size;
        const int newSize = a.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;
        _reserve(alloc, newSize);
        destruct(m_data + newSize, oldSize - newSize);
        copy(m_data, a.m_data, copiedSize);
        constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
        m_size = newSize;
        return *this;
    }

public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template hkArrayBase<hkbRealVariableSequencedData::Sample>& hkArrayBase<hkbRealVariableSequencedData::Sample>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkbRealVariableSequencedData::Sample>& a, hkTrait::TraitBool<false>);
}   // namespace ns_hkArrayBase_hkbRealVariableSequencedData_Sample_copyFromArray

// @f4 0x141a7a190  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkbEventSequencedData_SequencedEvent_copyFromArray {




namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

class hkbEventSequencedData {
public:
    struct SequencedEvent {
        int32_t m_id;
        void* m_payload;
        void* m_sender;
        float m_time;
        __forceinline SequencedEvent(const SequencedEvent& other)
            : m_id(other.m_id)
            , m_payload(other.m_payload)
            , m_sender(other.m_sender)
            , m_time(other.m_time)
        {}
    };
};

// src: PC_PDB_2019 0x141a7a190
template <>
hkArrayBase<hkbEventSequencedData::SequencedEvent>&
hkArrayBase<hkbEventSequencedData::SequencedEvent>::copyFromArray(
    hkMemoryAllocator& alloc,
    const hkArrayBase<hkbEventSequencedData::SequencedEvent>& a,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = a.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(alloc, this, nextCap, sizeof(hkbEventSequencedData::SequencedEvent));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, a.m_data, common);
    construct(m_data + common, a.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkbEventSequencedData_SequencedEvent_copyFromArray
