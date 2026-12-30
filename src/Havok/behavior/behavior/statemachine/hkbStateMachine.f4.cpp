// Functions of Havok/behavior/behavior/statemachine/hkbStateMachine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "havok_base.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEvent.h"
#include "hkbGeneratorOutput.h"
#include "types/hkbEventPayload.h"

// @f4 0x141897f80  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:89
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbStateMachine_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;



class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
// The kinds of behavior nodes.  src: modding community (Havok headers)
enum hkbNodeType {
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_FIRST_GENERATOR = 1,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR,
    // src: reasoned (the value the constructor passes)
    HKB_NODE_TYPE_STATE_MACHINE = 8
};
class hkbNode : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbNode(hkbNodeType nodeType);
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE void reserve(int n)
    {
        if (getCapacity() < n)
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n, sizeof(T));
    }
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), &m_data, sizeof(T));
        m_data[m_size++] = t;
    }
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int numAssigned = n > m_size ? m_size : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
    HK_FORCE_INLINE hkbGenerator(hkbNodeType nodeType) : hkbNode(nodeType), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    hkbGeneratorSyncInfo* m_syncInfo;                           // +78
    uint64_t pad80;
};
class hkbEventPayload : public hkReferencedObject {
};
class hkbEventSender;
// An event.  src: modding community (Buffout 4 PDB)
class hkbEventBase {
public:
    enum SystemEventIds { EVENT_ID_NULL = -1 };
    HK_FORCE_INLINE hkbEventBase(int id) : m_id(id) {}
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};
// An event with the object that sent it.  src: modding community (Buffout 4 PDB)
class hkbEvent : public hkbEventBase {
public:
    HK_FORCE_INLINE hkbEvent() : hkbEventBase(EVENT_ID_NULL), m_sender(0) {}
    hkbEventSender* m_sender;
};
class hkbCustomIdSelector : public hkReferencedObject {
};

// A generator that moves between states on events.  src: PC_PDB_2019 (class name, field names and types of 0x141897f80)
class hkbStateMachine : public hkbGenerator {
public:
    // src: reasoned
    enum StartStateMode { START_STATE_MODE_DEFAULT = 0, START_STATE_MODE_SYNC = 1, START_STATE_MODE_RANDOM = 2, START_STATE_MODE_CHOOSER = 3 };
    // src: reasoned
    enum StateMachineSelfTransitionMode {
        SELF_TRANSITION_MODE_NO_TRANSITION = 0,
        SELF_TRANSITION_MODE_TRANSITION_TO_START_STATE = 1,
        SELF_TRANSITION_MODE_FORCE_TRANSITION_TO_START_STATE = 2
    };
    struct StateInfo;
    struct TransitionInfoArray;
    struct ActiveTransitionInfo;
    struct DelayedTransitionInfo;

    hkbStateMachine();

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;                                   // +88
    hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;                                // +A0
    int m_startStateId;                                                                   // +A8
    int m_returnToPreviousStateEventId;                                                   // +AC
    int m_randomTransitionEventId;                                                        // +B0
    int m_transitionToNextHigherStateEventId;                                             // +B4
    int m_transitionToNextLowerStateEventId;                                              // +B8
    int m_syncVariableIndex;                                                              // +BC
    int m_currentStateId;                                                                 // +C0
    hkBool m_wrapAroundStateId;                                                           // +C4
    char m_maxSimultaneousTransitions;                                                    // +C5
    hkEnum<StartStateMode, signed char> m_startStateMode;                                 // +C6
    hkEnum<StateMachineSelfTransitionMode, signed char> m_selfTransitionMode;             // +C7
    hkBool m_isActive;                                                                    // +C8
    hkArray<StateInfo*, hkContainerHeapAllocator> m_states;                               // +D0
    TransitionInfoArray* m_wildcardTransitions;                                           // +E0
    hkPointerMap<int, int, hkContainerHeapAllocator>* m_stateIdToIndexMap;                // +E8
    hkArray<ActiveTransitionInfo, hkContainerHeapAllocator> m_activeTransitions;          // +F0
    hkArray<unsigned char, hkContainerHeapAllocator> m_transitionFlags;                   // +100
    hkArray<unsigned char, hkContainerHeapAllocator> m_wildcardTransitionFlags;           // +110
    hkArray<DelayedTransitionInfo, hkContainerHeapAllocator> m_delayedTransitions;        // +120
    float m_timeInState;                                                                  // +130
    float m_lastLocalTime;                                                                // +134
    int m_previousStateId;                                                                // +138
    int m_nextStartStateIndexOverride;                                                    // +13C
    hkBool m_stateOrTransitionChanged;                                                    // +140
    hkBool m_echoNextUpdate;                                                              // +141
    hkBool m_hasEventlessWildcardTransitions;                                             // +142
    unsigned short m_sCurrentStateIndexAndEntered;                                        // +144
};

// Makes an empty state machine.
// src: PC_PDB_2019 0x141897f80
hkbStateMachine::hkbStateMachine() :
    hkbGenerator(HKB_NODE_TYPE_STATE_MACHINE), m_startStateId(0), m_returnToPreviousStateEventId(hkbEventBase::EVENT_ID_NULL),
    m_randomTransitionEventId(hkbEventBase::EVENT_ID_NULL), m_transitionToNextHigherStateEventId(hkbEventBase::EVENT_ID_NULL),
    m_transitionToNextLowerStateEventId(hkbEventBase::EVENT_ID_NULL), m_syncVariableIndex(-1), m_currentStateId(0),
    m_wrapAroundStateId(true), m_maxSimultaneousTransitions(32), m_startStateMode(START_STATE_MODE_DEFAULT),
    m_selfTransitionMode(SELF_TRANSITION_MODE_FORCE_TRANSITION_TO_START_STATE), m_isActive(false),
    m_wildcardTransitions(0), m_stateIdToIndexMap(0), m_timeInState(0.0f), m_lastLocalTime(0.0f), m_previousStateId(0),
    m_nextStartStateIndexOverride(-1), m_stateOrTransitionChanged(false), m_echoNextUpdate(false),
    m_hasEventlessWildcardTransitions(false), m_sCurrentStateIndexAndEntered(0)
{
    m_stateIdToIndexMap = new hkPointerMap<int, int, hkContainerHeapAllocator>();
}
}   // namespace ns_hkbStateMachine_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141898120  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:109
namespace ns_hkbStateMachine_ctor_hkbBehaviorGraph {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int) = 0;
    virtual void blockFree(void*, int) = 0;
    virtual void* bufAlloc(int&) = 0;
    virtual void bufFree(void*, int) = 0;
};
struct hkContainerHeapAllocator
{
    struct Allocator;
    static __forceinline hkMemoryAllocator& get(const void*);
};
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return *reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
}


enum hkResultEnum { HK_SUCCESS, HK_FAILURE };

struct hkResult
{
    __forceinline hkResult() {}
    __forceinline hkResult(hkResultEnum result) : m_enum(result) {}
    int m_enum;
};

namespace hkTrait
{
    template<bool Value> struct TraitBool {};
}

template<class T> struct hkIsPodType
{
    typedef hkTrait::TraitBool<false> type;
};
template<> struct hkIsPodType<short>
{
    typedef hkTrait::TraitBool<true> type;
};
template<> struct hkIsPodType<hkMatrix4f>
{
    typedef hkTrait::TraitBool<true> type;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator&, void*, int, int);
    static void _reserveMore(hkMemoryAllocator&, void*, int);
    template<class T> static __forceinline void destruct(T*, int, hkTrait::TraitBool<true>) {}
    template<class T> static __forceinline void construct(T*, int, hkTrait::TraitBool<true>) {}
    template<class T> static __forceinline void destruct(T* data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = count - 1; index >= 0; --index)
            data[index].~T();
    }
    template<class T> static __forceinline void construct(T* data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (data + index) T;
    }
    template<class T> static __forceinline void constructWithArray(T* destination, int count, const T* source, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (destination + index) T(source[index]);
    }
};

class hkBaseObject
{
public:
    __forceinline virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__();
};
class hkClass;

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    __forceinline virtual ~hkReferencedObject() {}
    virtual const hkClass* getClassType() const;
protected:
    virtual void deleteThisReferencedObject() const;
public:
    union
    {
        mutable long m_memSizeAndRefCount;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };

    __forceinline hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    __forceinline void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                unsigned int updated = (previous & 0xffff0000u) | ((previous + 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) == static_cast<long>(previous))
                    break;
            }
        }
    }

    __forceinline void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            unsigned int updated;
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                updated = (previous & 0xffff0000u) | ((previous - 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) == static_cast<long>(previous))
                    break;
            }
            if ((updated & 0xffffu) == 0)
                deleteThisReferencedObject();
        }
    }

};


template<class T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArrayBase(T* data, int size, int capacity) : m_data(data), m_size(size), m_capacityAndFlags(capacity) {}

    __forceinline hkResult _reserve(hkMemoryAllocator& allocator, int capacity)
    {
        int currentCapacity = m_capacityAndFlags & 0x3fffffff;
        if (currentCapacity < capacity)
        {
            int newCapacity = capacity < currentCapacity * 2 ? currentCapacity * 2 : capacity;
            return hkArrayUtil::_reserve(allocator, this, newCapacity, sizeof(T));
        }
        return HK_SUCCESS;
    }

    __forceinline hkResult _reserveExactly(hkMemoryAllocator& allocator, int capacity)
    {
        if ((m_capacityAndFlags & 0x3fffffff) < capacity)
            return hkArrayUtil::_reserve(allocator, this, capacity, sizeof(T));
        return HK_SUCCESS;
    }

    __forceinline void setSizeUnchecked(int size)
    {
        typedef typename hkIsPodType<T>::type Trait;
        hkArrayUtil::destruct(m_data + size, m_size - size, Trait());
        hkArrayUtil::construct(m_data + m_size, size - m_size, Trait());
        m_size = size;
    }

    __forceinline void _setSize(hkMemoryAllocator& allocator, int size)
    {
        _reserve(allocator, size);
        setSizeUnchecked(size);
    }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size, typename hkIsPodType<T>::type());
        m_size = 0;
    }

    void _append(hkMemoryAllocator&, const T*, int);

    __forceinline T* begin() { return m_data; }
    __forceinline const T* begin() const { return m_data; }
    __forceinline int getSize() const { return m_size; }
    __forceinline T& operator[](int index) { return m_data[index]; }
    __forceinline const T& operator[](int index) const { return m_data[index]; }

    static __forceinline void copy(T* destination, const T* source, int count)
    {
        for (int index = 0; index < count; ++index)
            destination[index] = source[index];
    }

protected:
    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& allocator,
        const hkArrayBase& other, hkTrait::TraitBool<true>)
    {
        clear();
        _append(allocator, other.m_data, other.m_size);
        return *this;
    }

    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& allocator, const hkArrayBase& other, hkTrait::TraitBool<false> trait)
    {
        int newSize = other.m_size;
        int oldSize = m_size;
        int commonSize = newSize;
        if (commonSize > oldSize) commonSize = oldSize;
        if ((m_capacityAndFlags & 0x3fffffff) < newSize)
            _reserve(allocator, newSize);
        hkArrayUtil::destruct(m_data + newSize, oldSize - newSize, trait);
        copy(m_data, other.m_data, commonSize);
        hkArrayUtil::constructWithArray(m_data + commonSize, newSize - commonSize, other.m_data + commonSize, trait);
        m_size = newSize;
        return *this;
    }
};


template<class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T>
{
public:
    __forceinline hkArray() : hkArrayBase<T>(0, 0, 0x80000000) {}
    __forceinline void pushBack(const T& value)
    {
        if (this->m_size == (this->m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(Allocator::get(this), this, sizeof(T));
        this->m_data[this->m_size++] = value;
    }
    __forceinline hkResult reserve(int size)
    {
        return hkArrayBase<T>::_reserve(Allocator::get(this), size);
    }
    __forceinline hkResult reserveExactly(int size)
    {
        return hkArrayBase<T>::_reserveExactly(Allocator::get(this), size);
    }
    __forceinline void setSize(int size)
    {
        hkArrayBase<T>::_setSize(Allocator::get(this), size);
    }
    __forceinline hkArray& operator=(const hkArray& other)
    {
        this->copyFromArray(Allocator::get(this), other, typename hkIsPodType<T>::type());
        return *this;
    }
    __forceinline ~hkArray()
    {
        this->clear();
        if (this->m_capacityAndFlags >= 0)
            Allocator::get(this).bufFree(this->m_data,
                (this->m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = 0x80000000;
    }

};


extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

static_assert(sizeof(hkLifoAllocator) == 80, "stack allocator size");
class hkMemoryRouter
{
public:
    hkLifoAllocator m_stack;
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
    hkMemoryAllocator* m_debug;
    hkMemoryAllocator* m_solver;
    void* m_userData;
    unsigned int m_refObjLocalStore;
    static __forceinline hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }
    __forceinline hkMemoryAllocator& heap() { return *m_heap; }
    static void easyFree(hkMemoryAllocator&, void*);
};
static_assert(sizeof(hkMemoryRouter) == 128, "memory router size");

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
    ~hkStringPtr();
};

extern void* hkString_memCpy(void*, const void*, int);

template<class T> __forceinline void hkDeallocateStack(T* memory, int count)
{
    int bytes = (count * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().m_stack;
    stack.fastBlockFree(memory, bytes);
}

template<class T> class hkLocalArray : public hkArray<T>
{
public:
    T* m_localMemory;
    int m_initialCapacity;
    __forceinline hkLocalArray(int capacity)
    {
        m_initialCapacity = capacity;
        if (capacity != 0)
        {
            hkLifoAllocator& stack = hkMemoryRouter::getInstance().m_stack;
            this->m_data = static_cast<T*>(stack.fastBlockAlloc(
                (capacity * static_cast<int>(sizeof(T)) + 127) & ~127));
        }
        else
            this->m_data = 0;
        this->m_capacityAndFlags = capacity | 0x80000000;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }
};
static_assert(sizeof(hkLocalArray<void*>) == 32, "local array size");
class hkbVariableBindingSet : public hkReferencedObject {};
class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
    virtual ~hkbBindable();
};
static_assert(sizeof(hkbBindable) == 48, "bindable size");
class hkbNodeInfo;
enum hkbNodeType { NODE_TYPE_INVALID };
class hkbNode : public hkbBindable
{
public:
    enum CloneState { CLONE_STATE_DEFAULT };
    unsigned __int64 m_userData;
    hkStringPtr m_name;
    unsigned short m_id;
    hkEnum<CloneState, signed char> m_cloneState;
    hkEnum<hkbNodeType, unsigned char> m_type;
    hkbNodeInfo* m_nodeInfo;
    virtual ~hkbNode();
protected:
    hkbNode(const hkbNode&);
};
static_assert(sizeof(hkbNode) == 80, "node size");
class hkbGeneratorPartitionInfo
{
public:
    unsigned int m_boneMask[8];
    unsigned int m_partitionMask;
    int m_numBones;
    hkbGeneratorPartitionInfo();
};
static_assert(sizeof(hkbGeneratorPartitionInfo) == 40, "partition info size");
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[4];
    virtual ~hkbGenerator();
protected:
    __forceinline hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
};
static_assert(sizeof(hkbGenerator) == 136, "generator size");
class hkbEventPayload;
class hkbEvent
{
public:
    int m_id;
    hkbEventPayload* m_payload;
    hkbNode* m_sender;
    __forceinline hkbEvent() : m_id(-1), m_payload(0), m_sender(0) {}
};
static_assert(sizeof(hkbEvent) == 24, "event size");
class hkbCustomIdSelector : public hkReferencedObject {};
class hkbStateListener : public hkReferencedObject {};
class hkbBehaviorGraph
{
public:
    hkbStateListener* getOrCreateStateListenerClone(hkbStateListener*);
};
class hkbStateMachine : public hkbGenerator
{
public:
    class TransitionInfoArray : public hkReferencedObject {};
    class EventPropertyArray;
    struct ActiveTransitionInfo;
    struct DelayedTransitionInfo;
    class StateInfo : public hkbBindable
    {
    public:
        hkArray<hkbStateListener*> m_listeners;
        TransitionInfoArray* m_transitions;
        EventPropertyArray* m_enterNotifyEvents;
        EventPropertyArray* m_exitNotifyEvents;
        hkbGenerator* m_generator;
        hkStringPtr m_name;
        int m_stateId;
        float m_probability;
        hkBool m_enable;
        hkBool m_hasEventlessTransitions;
        static __forceinline void* operator new(size_t size)
        {
            return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
        }
        friend class hkbStateMachine;
    private:
        StateInfo(const StateInfo&, const hkLocalArray<hkbStateListener*>&);
    };
    enum StartStateMode { START_STATE_MODE_DEFAULT };
    enum StateMachineSelfTransitionMode { SELF_TRANSITION_MODE_DEFAULT };
    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    hkBool m_wrapAroundStateId;
    char m_maxSimultaneousTransitions;
    hkEnum<StartStateMode, signed char> m_startStateMode;
    hkEnum<StateMachineSelfTransitionMode, signed char> m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    hkPointerMap<int, int>* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<unsigned char> m_transitionFlags;
    hkArray<unsigned char> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    float m_timeInState;
    float m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
    unsigned short m_sCurrentStateIndexAndEntered;
    virtual ~hkbStateMachine();
protected:
    hkbStateMachine(const hkbStateMachine& sm, hkbBehaviorGraph& rootBehavior);
private:
    void finish();
};
static_assert(sizeof(hkbStateMachine::StateInfo) == 120, "state info size");
static_assert(sizeof(hkbStateMachine) == 328, "state machine size");

template<> hkArray<hkbStateMachine::ActiveTransitionInfo>::~hkArray();
template<> hkArray<hkbStateMachine::DelayedTransitionInfo>::~hkArray();

// src: PC_PDB_2019 0x141898120
hkbStateMachine::hkbStateMachine(const hkbStateMachine& sm, hkbBehaviorGraph& rootBehavior)
    : hkbGenerator(sm), m_currentStateId(0), m_isActive(false),
      m_wildcardTransitions(0), m_stateIdToIndexMap(0),
      m_timeInState(0), m_lastLocalTime(0), m_previousStateId(0),
      m_nextStartStateIndexOverride(-1), m_stateOrTransitionChanged(false),
      m_echoNextUpdate(false)
{
    m_hasEventlessWildcardTransitions = sm.m_hasEventlessWildcardTransitions;
    m_sCurrentStateIndexAndEntered = 0;
    m_eventToSendWhenStateOrTransitionChanges = sm.m_eventToSendWhenStateOrTransitionChanges;
    m_startStateIdSelector = sm.m_startStateIdSelector;
    hkString_memCpy(&m_startStateId, &sm.m_startStateId, 32);
    m_states.reserveExactly(sm.m_states.getSize());
    for (int index = 0; index < sm.m_states.getSize(); ++index)
    {
        StateInfo* stateInfo = sm.m_states[index];
        int listenerCount = stateInfo->m_listeners.getSize();
        hkLocalArray<hkbStateListener*> clonedListeners(listenerCount);
        clonedListeners.setSize(listenerCount);
        bool hasClonedListeners = false;
        for (int listener = 0; listener < listenerCount; ++listener)
        {
            hkbStateListener* clone = rootBehavior.getOrCreateStateListenerClone(stateInfo->m_listeners[listener]);
            clonedListeners[listener] = clone;
            hasClonedListeners |= clone != 0;
        }
        if (stateInfo->m_variableBindingSet.val() == 0 && !hasClonedListeners)
        {
            stateInfo->addReference();
            m_states.pushBack(stateInfo);
        }
        else
        {
            for (int listener = 0; listener < listenerCount; ++listener)
            {
                if (clonedListeners[listener] == 0)
                {
                    clonedListeners[listener] = stateInfo->m_listeners[listener];
                    clonedListeners[listener]->addReference();
                }
            }
            m_states.pushBack(new StateInfo(*stateInfo, clonedListeners));
        }
    }
    m_wildcardTransitions = sm.m_wildcardTransitions;
    if (m_wildcardTransitions)
        m_wildcardTransitions->addReference();
    finish();
}
}   // namespace ns_hkbStateMachine_ctor_hkbBehaviorGraph

// @f4 0x1418986f0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:177
namespace ns_hkbStateMachine_dtor {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    extern char hkContainerHeapAllocator_s_alloc[];
}


class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;

    static __forceinline hkMemoryRouter& getInstance() {
        return *reinterpret_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }
};

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};



template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjectArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjectArray() {
        T* p = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            p[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};


template <class KEY, class VAL, class OPS>
class hkMapBase {
public:
    ~hkMapBase();
    void clearAndDeallocate(hkMemoryAllocator& alloc);
    uint8_t m_storage[0x10];
};

template <class KEY, class VAL, class OPS, class ALLOC>
class hkMap : public hkMapBase<KEY, VAL, OPS> {
public:
    __forceinline ~hkMap() {
        this->clearAndDeallocate(ALLOC::get());
    }

    static __forceinline void operator delete(void* p) {
        hkMemoryRouter::getInstance().m_heap->blockFree(p, static_cast<int>(sizeof(hkMap)));
    }
};

class hkbGenerator : public hkReferencedObject {
public:
    virtual ~hkbGenerator();
    uint8_t m_genData[0x78];
};

class hkbCustomIdSelector : public hkReferencedObject {};

// src: PC_PDB_2019 0x1418986f0
class hkbStateMachine : public hkbGenerator {
public:
    class StateInfo : public hkReferencedObject {};
    class TransitionInfoArray : public hkReferencedObject {};

    struct ActiveTransitionInfo {
        hkReferencedObject* m_transitionEffect;
        uint8_t m_infoData[0x20];
        ~ActiveTransitionInfo();
    };

    struct DelayedTransitionInfo {
        uint8_t m_data[0x18];
    };

    virtual ~hkbStateMachine();

    uint8_t m_eventToSendWhenStateOrTransitionChanges[0x18];
    hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;
    int32_t m_startStateId;
    int32_t m_returnToPreviousStateEventId;
    int32_t m_randomTransitionEventId;
    int32_t m_transitionToNextHigherStateEventId;
    int32_t m_transitionToNextLowerStateEventId;
    int32_t m_syncVariableIndex;
    int32_t m_currentStateId;
    uint8_t m_wrapAroundStateId;
    char m_maxSimultaneousTransitions;
    int8_t m_startStateMode;
    int8_t m_selfTransitionMode;
    uint8_t m_isActive;
    hkPodArray<StateInfo*> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    hkMap<uint64_t, uint64_t, hkMapOperations<uint64_t>, hkContainerHeapAllocator>* m_stateIdToIndexMap;
    hkObjectArray<ActiveTransitionInfo> m_activeTransitions;
    hkPodArray<uint8_t> m_transitionFlags;
    hkPodArray<uint8_t> m_wildcardTransitionFlags;
    hkPodArray<DelayedTransitionInfo> m_delayedTransitions;
    float m_timeInState;
    float m_lastLocalTime;
    int32_t m_previousStateId;
    int32_t m_nextStartStateIndexOverride;
    uint8_t m_stateOrTransitionChanged;
    uint8_t m_echoNextUpdate;
    uint8_t m_hasEventlessWildcardTransitions;
    uint16_t m_sCurrentStateIndexAndEntered;
};

// src: PC_PDB_2019 0x1418986f0
hkbStateMachine::~hkbStateMachine() {
    for (int i = 0; i < m_activeTransitions.m_size; ++i) {
        m_activeTransitions.m_data[i].m_transitionEffect->removeReference();
    }
    if (m_states.m_size != 0 && m_states.m_data[0] != 0) {
        m_states.m_data[0]->removeReference();
    }
    for (int i = 1; i < m_states.m_size; ++i) {
        m_states.m_data[i]->removeReference();
    }
    if (m_wildcardTransitions) {
        m_wildcardTransitions->removeReference();
    }
    delete m_stateIdToIndexMap;
}
}   // namespace ns_hkbStateMachine_dtor

// @f4 0x141898d60  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:1403
namespace ns_hkbStateMachine_update {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_lt[];
class hkMonitorStream {
  struct TimerCommand {
    const char *m_command;
    unsigned m_time0, m_time1;
  };
  char *m_start, *m_end, *m_capacity, *m_capacityMinus16;

public:
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
  void beginList(const char *label, const char *first) {
    struct ListCommand : TimerCommand {
      const char *m_first;
    };
    if (m_end < m_capacityMinus16) {
      ListCommand *command = reinterpret_cast<ListCommand *>(m_end);
      command->m_command = label;
      command->m_first = first;
      command->m_time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
  void timer(const char *label) {
    if (m_end < m_capacityMinus16) {
      TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end);
      command->m_command = label;
      command->m_time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
};

class hkbNode {
public:
  virtual ~hkbNode();
  char m_nodeState[0x48];
};
class hkbSymbolIdMap : public hkReferencedObject {
public:
  virtual int getExternalId(int) const;
};
class hkbBehaviorGraph {
public:
  char m_graphData[240];
  hkbSymbolIdMap *m_eventIdMap;
  char m_runtimeData[183];
  hkBool m_stateOrTransitionChanged;
  hkbNode *getNodeTemplate(const hkbNode *) const;
};
class hkbEventPayload : public hkReferencedObject {};
class hkbEvent {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
};
class hkbEventProperty {
public:
  int m_id;
  hkbEventPayload *m_payload;
  void setPayload(hkbEventPayload *p) {
    if (p)
      p->addReference();
    if (m_payload)
      m_payload->removeReference();
    m_payload = p;
  }
  hkbEventProperty(const hkbEvent &prop) : m_id(prop.m_id), m_payload(0) {
    setPayload(prop.m_payload);
  }
  ~hkbEventProperty() { setPayload(0); }
};
class hkbEventQueue {
public:
  void enqueue(const hkbEvent &);
};
extern void hkQueue_hkbEvent_enqueue(void *, const hkbEvent &);
class hkbCharacter {
public:
  char m_characterData[128];
  hkbBehaviorGraph *m_behaviorGraph;
  char m_runtimeData[48];
  hkbEventQueue *m_eventQueue;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior, *m_behavior;
  void *m_nodeToIndexMap;
  hkbEventQueue *m_eventQueue;
  hkbBehaviorGraph *root() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
  hkbEventQueue *events() const {
    return m_eventQueue ? m_eventQueue : m_character->m_eventQueue;
  }
};
class hkbStateMachine : public hkbNode {
public:
  class StateInfo {
  public:
    void onUpdate(const hkbContext &, float, hkbStateMachine &);
  };
  char m_generatorData[56];
  hkbEvent m_eventToSendWhenStateOrTransitionChanges;
  char m_startStateSettings[40];
  hkBool m_isActive;
  hkArray<StateInfo *> m_states;
  char m_transitionData[80];
  float m_timeInState, m_lastLocalTime;
  int m_previousStateId, m_nextStartStateIndexOverride;
  hkBool m_stateOrTransitionChanged, m_echoNextUpdate,
      m_hasEventlessWildcardTransitions;
  unsigned short m_sCurrentStateIndexAndEntered;

private:
  void updateTransitionIntervalsForTime(float);
  void updateActiveTransitions(const hkbContext &);
  bool allowDelayedAbuttedTransition(const hkbBehaviorGraph &, float);
  void updateTransitions(const hkbContext &, int, bool);

public:
  virtual void update(const hkbContext &, float);
};
// src: PC_PDB_2019 0x141898d60
void hkbStateMachine::update(const hkbContext &context, float timestep) {
  hkMonitorStream::getInstance().beginList("LthkbStateMachine::update",
                                           "StstateInfo.onUpdate");
  if (!m_isActive) {
    hkMonitorStream::getInstance().timer(str_lt);
    return;
  }
  {
    hkbBehaviorGraph &root = *context.root();
    m_states[m_sCurrentStateIndexAndEntered >> 1]->onUpdate(context, timestep,
                                                            *this);
    hkMonitorStream::getInstance().timer("StupdateTransitionIntervalsForTime");
    updateTransitionIntervalsForTime(timestep);
    m_timeInState += timestep;
    hkMonitorStream::getInstance().timer("StupdateActiveTransitions");
    updateActiveTransitions(context);
    hkMonitorStream::getInstance().timer("StallowDelayedAbuttedTransition");
    bool allow = allowDelayedAbuttedTransition(root, timestep);
    hkMonitorStream::getInstance().timer("StupdateTransitions");
    updateTransitions(context, -1, allow);
    hkbEventQueue *queue = context.events();
    if (m_stateOrTransitionChanged) {
      if (m_eventToSendWhenStateOrTransitionChanges.m_id != -1) {
        hkbEventProperty property = m_eventToSendWhenStateOrTransitionChanges;
        hkbSymbolIdMap *map = context.m_behavior->m_eventIdMap;
        hkbNode *sender = context.root()->getNodeTemplate(this);
        hkbEvent event = {property.m_id, property.m_payload, sender};
        if (map)
          event.m_id = map->getExternalId(property.m_id);
        hkQueue_hkbEvent_enqueue(queue, event);
      }
      root.m_stateOrTransitionChanged = true;
      m_stateOrTransitionChanged = false;
    }
  }
  hkMonitorStream::getInstance().timer(str_lt);
}
}   // namespace ns_hkbStateMachine_update

// @f4 0x1418996b0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:349
namespace ns_hkbStateMachine_isValid {
class hkbCharacter;
class hkbCondition;
class hkbEventPayload;
class hkbEventPropertyArray;
class hkbGeneratorSyncInfo;
class hkbNodeInfo;
class hkbStateListener;
class hkbStateMachineStateIdSelector;
class hkbTransitionEffect;

class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};


class hkbGenerator : public hkbNode
{
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};



class hkbStateMachine : public hkbGenerator
{
    struct TimeInterval
    {
        int m_enterEventId;
        int m_exitEventId;
        float m_enterTime;
        float m_exitTime;
    };

    class TransitionInfo
    {
    public:
        TimeInterval m_triggerInterval;
        TimeInterval m_initiateInterval;
        hkRefPtr<hkbTransitionEffect> m_transition;
        hkRefPtr<hkbCondition> m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        hkInt16 m_priority;
        hkUint16 m_flags;
    };

    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        hkArray<TransitionInfo> m_transitions;
        bool m_hasEventlessTransitions;
        bool m_hasTimeBoundedTransitions;
    };

    class StateInfo : public hkbBindable
    {
    public:
        hkArray<hkRefPtr<hkbStateListener>> m_listeners;
        hkRefPtr<hkbEventPropertyArray> m_enterNotifyEvents;
        hkRefPtr<hkbEventPropertyArray> m_exitNotifyEvents;
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
        hkStringPtr m_name;
        int m_stateId;
        float m_probability;
        hkBool m_enable;
    };

    enum StartStateMode
    {
        START_STATE_MODE_DEFAULT = 0,
        START_STATE_MODE_CHOOSER = 3
    };
    enum StateMachineSelfTransitionMode : int;

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkRefPtr<hkbStateMachineStateIdSelector> m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    hkBool m_wrapAroundStateId;
    hkInt8 m_maxSimultaneousTransitions;
    hkEnum<StartStateMode, hkInt8> m_startStateMode;
    hkEnum<StateMachineSelfTransitionMode, hkInt8> m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*> m_states;
    hkRefPtr<TransitionInfoArray> m_wildcardTransitions;

    static_assert(sizeof(TransitionInfo) == 0x48, "TransitionInfo layout");

public:
    int getStateIndex(int stateId) const;
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
};

static_assert(sizeof(hkbBindable) == 0x30, "hkbBindable layout");
static_assert(sizeof(hkbGenerator) == 0x88, "hkbGenerator layout");

// src: PC_PDB_2019 0x1418996b0
bool hkbStateMachine::isValid(const hkbCharacter*, hkStringPtr& errorString) const
{
    if (m_states.getSize() == 0) {
        errorString = "There must be at least one state.";
        return false;
    }
    if (m_startStateMode.val() == START_STATE_MODE_DEFAULT && getStateIndex(m_startStateId) == -1) {
        errorString = "The start state ID is invalid.";
        return false;
    }
    if (m_startStateMode.val() == START_STATE_MODE_CHOOSER && !m_startStateIdSelector.val()) {
        errorString = "You must provide a start state chooser.";
        return false;
    }
    if (m_states.getSize() > 32768) {
        errorString = "You have too many states in this graph for a state machine optimization.";
        return false;
    }

    hkStringBuf error;
    for (int stateIndex = 0; stateIndex < m_states.getSize(); ++stateIndex) {
        const StateInfo* state = m_states[stateIndex];
        const TransitionInfoArray* transitions = state->m_transitions;
        if (transitions) {
            for (int transitionIndex = 0; transitionIndex < transitions->m_transitions.getSize(); ++transitionIndex) {
                const TransitionInfo& transition = transitions->m_transitions[transitionIndex];
                if (transition.m_eventId == -1 && !transition.m_condition.val()) {
                    hkStringBuf tempError("Transition from state ");
                    tempError += state->m_name.cString();
                    tempError += " to state ";
                    tempError += m_states[getStateIndex(transition.m_toStateId)]->m_name.cString();
                    tempError += " should have either have a valid event or a condition.\n";
                    error += tempError.cString();
                }
            }
        }
    }

    const TransitionInfoArray* wildcardTransitions = m_wildcardTransitions;
    if (wildcardTransitions) {
        for (int transitionIndex = 0; transitionIndex < wildcardTransitions->m_transitions.getSize(); ++transitionIndex) {
            const TransitionInfo& transition = wildcardTransitions->m_transitions[transitionIndex];
            if (transition.m_eventId == -1 && !transition.m_condition.val()) {
                hkStringBuf tempError("Wildcard transition to state ");
                tempError += m_states[getStateIndex(transition.m_toStateId)]->m_name.cString();
                tempError += " should have either have a valid event or a condition.\n";
                error += tempError.cString();
            }
        }
    }

    if (error.getLength() == 0) {
        return true;
    }
    errorString = error.cString();
    return false;
}
}   // namespace ns_hkbStateMachine_isValid

// @f4 0x141899a70  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:437
namespace ns_hkbStateMachine_cloneNode {

struct hkMemoryRouter
{
	uint64_t unk00;
	uint64_t m_stack_m_impl;
	uint64_t unk10;
	uint64_t m_stack_m_cur;
	uint64_t m_stack_m_end;
	uint64_t m_stack_m_firstNonLifoEnd;
	uint64_t m_stack_m_cachedEmptySlab;
	uint64_t m_stack_m_slabAllocator;
	uint64_t m_stack_m_largeAllocator;
	uint64_t m_stack_m_internalAllocator;
	uint64_t m_temp;
	hkMemoryAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkbBehaviorGraph;
class hkbNode;

class hkbStateMachine
{
public:
	static void* operator new(size_t a_size)
	{
		hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
		return router->heap->blockAlloc(static_cast<int32_t>(a_size));
	}
	static void operator delete(void*, size_t) {}

	virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const;

	uint8_t m_stack_m_impl[0x140];

protected:
	hkbStateMachine(const hkbStateMachine& sm, hkbBehaviorGraph& rootBehavior);
};

// src: PC_PDB_2019 0x141899a70
hkbNode* hkbStateMachine::cloneNode(hkbBehaviorGraph& rootBehavior) const
{
	return reinterpret_cast<hkbNode*>(new hkbStateMachine(*this, rootBehavior));
}
}   // namespace ns_hkbStateMachine_cloneNode

// @f4 0x141899ad0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:443
namespace ns_hkbStateMachine_getInternalStateUser {
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbCharacter;
class hkbContext;
class hkbEvent;
class hkbGeneratorSyncInfo;
class hkbNode;
class hkbNodeInternalStateInfo;
struct hkbSyncVariableSetup;

class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph, bool reverse);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph);

private:
    unsigned char m_bindingData[0x28];
};

struct hkbNodeInfo
{
    hkbNode* m_nodeTemplate;
    hkbNode* m_nodeClone;
    unsigned char m_childData[0x2c];
    char m_flags;

    enum FlagBit
    {
        ACTIVE = 4,
        SAVED_STATE_FLAG = 6
    };

    bool getFlag(FlagBit bit) const { return (static_cast<unsigned int>(m_flags) >> bit) & 1; }
};

class hkbNode : public hkbBindable
{
public:
    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, float timestep);
    virtual void handleEvent(const hkbContext& context, hkbEvent event);
    virtual void deactivate(const hkbContext& context);
    virtual int getMaxNumChildren();
    virtual void getInternalStateUser(const hkbBehaviorGraph& graph, hkReferencedObject& state) const;
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& error) const;
    virtual void setInternalStateUser(const hkbContext& context, const hkReferencedObject& state,
        hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>& stateInfo);
    virtual hkbNode* cloneNode(hkbBehaviorGraph& graph) const;
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject& state) const;

    hkStringPtr m_name;
    short m_id;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGenerator : public hkbNode
{
public:
    unsigned char m_generatorData[0x28];
    hkbGeneratorSyncInfo* m_syncInfo;
    unsigned char m_partitionData[0x18];
};

class hkbTransitionEffect : public hkbGenerator
{};

class hkbBehaviorGraph
{
public:
    hkbNode* getNodeClone(hkbNode* node) const;

    bool isActive(const hkbNode* node) const
    {
        const hkbNode* clone = getNodeClone(const_cast<hkbNode*>(node));
        return clone && clone->m_nodeInfo && clone->m_nodeInfo->getFlag(hkbNodeInfo::ACTIVE);
    }
};

class hkbGeneratorSyncInfo
{
    unsigned char m_syncState[0xa8];
};

class hkbReferencedGeneratorSyncInfo : public hkReferencedObject
{
public:
    explicit hkbReferencedGeneratorSyncInfo(const hkbGeneratorSyncInfo& syncInfo);

private:
    hkbGeneratorSyncInfo m_syncInfo;
};

class hkbNodeInternalStateInfo : public hkReferencedObject
{
public:
    hkbNodeInternalStateInfo() {}
    virtual ~hkbNodeInternalStateInfo();

    hkRefPtr<hkbReferencedGeneratorSyncInfo> m_syncInfo;
    hkStringPtr m_name;
    hkRefPtr<hkReferencedObject> m_internalState;
    short m_nodeId;
    bool m_isActive;
    bool m_savedStateFlag;
};

class hkbStateMachine : public hkbGenerator
{
public:
    struct ActiveTransitionInfo
    {
        ~ActiveTransitionInfo();

        hkbTransitionEffect* m_transitionEffect;
        hkbNodeInternalStateInfo* m_transitionEffectInternalState;
        unsigned char m_transitionData[0x18];
    };

    virtual void getInternalStateUser(const hkbBehaviorGraph& graph, hkReferencedObject& state) const;

private:
    unsigned char m_stateMachineData[0x58];
    hkArray<ActiveTransitionInfo> m_activeTransitions;
};

class hkbStateMachineInternalState : public hkReferencedObject
{
public:
    hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;

private:
    unsigned char m_stateData[0x48];
};

static_assert(sizeof(hkbNodeInfo) == 0x40, "node info layout");
static_assert(sizeof(hkbNodeInternalStateInfo) == 0x30, "node snapshot layout");
static_assert(sizeof(hkbReferencedGeneratorSyncInfo) == 0xb8, "sync snapshot layout");
static_assert(sizeof(hkbStateMachine::ActiveTransitionInfo) == 0x28, "active transition layout");
static_assert(sizeof(hkbStateMachineInternalState) == 0x68, "state machine snapshot layout");

// src: shared symbol map (hkbStateMachine::getInternalStateUser)
void hkbStateMachine::getInternalStateUser(const hkbBehaviorGraph& rootBehavior, hkReferencedObject& _internalState) const
{
    hkbStateMachineInternalState& stateMachineState = static_cast<hkbStateMachineInternalState&>(_internalState);
    for (int index = m_activeTransitions.getSize() - 1; index >= 0; --index) {
        hkbTransitionEffect* effect = m_activeTransitions[index].m_transitionEffect;
        if (rootBehavior.isActive(effect)) {
            hkReferencedObject* effectState = effect->createInternalState();
            if (effectState) {
                effect->getInternalState(*effectState);
                hkbNodeInternalStateInfo* stateInfo = new hkbNodeInternalStateInfo;
                stateInfo->m_internalState.setAndDontIncrementRefCount(effectState);
                const hkbNodeInfo& nodeInfo = *effect->m_nodeInfo;
                stateInfo->m_syncInfo.setAndDontIncrementRefCount(new hkbReferencedGeneratorSyncInfo(*effect->m_syncInfo));
                stateInfo->m_isActive = nodeInfo.getFlag(hkbNodeInfo::ACTIVE);
                stateInfo->m_savedStateFlag = nodeInfo.getFlag(hkbNodeInfo::SAVED_STATE_FLAG);
                stateInfo->m_name = effect->m_name;
                stateInfo->m_nodeId = effect->m_id;
                stateMachineState.m_activeTransitions[index].m_transitionEffectInternalState = stateInfo;
            }
        } else {
            stateMachineState.m_activeTransitions.removeAtAndCopy(index);
        }
    }
}
}   // namespace ns_hkbStateMachine_getInternalStateUser

// @f4 0x14189a170  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:1372
namespace ns_hkbStateMachine_updateSync {
struct hkbGeneratorSyncInfo {
    char pad00[0x8e];
    unsigned char m_unk8e;
    char pad8f[0xa8 - 0x8f];

    hkbGeneratorSyncInfo();

    static void* operator new(size_t size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
};

void hkString_memCpy(void* dst, const void* src, int size);

class hkbNode {
public:
    virtual ~hkbNode();
    char pad08[0x3b];
    unsigned char m_type;
    char pad44[0x34];
    hkbGeneratorSyncInfo* m_syncInfo;
};

class hkbGenerator : public hkbNode {
};

class hkbBehaviorGraph : public hkbGenerator {
public:
    hkbNode* getNodeClone(hkbNode* node) const;
};

class hkbCharacter {
public:
    char pad00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
};

class hkbStateMachine : public hkbGenerator {
private:
    const hkbGenerator* getCurrentActiveChild() const;
public:
    virtual void updateSync(hkbContext const& context);
};

// src: PC_PDB_2019 0x14189a170
void hkbStateMachine::updateSync(hkbContext const& context)
{
    hkbNode* activeChild = const_cast<hkbGenerator*>(getCurrentActiveChild());
    hkbGeneratorSyncInfo* childSyncInfo = (static_cast<unsigned char>(activeChild->m_type - 0x30) <= 0x0f)
        ? activeChild->m_syncInfo
        : (context.m_rootBehavior ? context.m_rootBehavior : context.m_character->m_behaviorGraph)->getNodeClone(activeChild)->m_syncInfo;

    if (!m_syncInfo) {
        m_syncInfo = new hkbGeneratorSyncInfo();
    }
    hkbGeneratorSyncInfo* syncInfo = m_syncInfo;
    hkString_memCpy(syncInfo, childSyncInfo, sizeof(hkbGeneratorSyncInfo));
    syncInfo->m_unk8e = 0;
}
}   // namespace ns_hkbStateMachine_updateSync

// @f4 0x14189a300  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2133
namespace ns_hkbStateMachine_TransitionInfoArray_dtor {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hkbStateMachine {
public:
    struct TransitionInfo {
        char intervals[0x20];
        hkReferencedObject* transition;
        hkReferencedObject* condition;
        char stateData[0x18];
    };
    class TransitionInfoArray : public hkReferencedObject {
    public:
        virtual ~TransitionInfoArray();
    private:
        TransitionInfo* m_data;
        int m_size;
        int m_capacityAndFlags;
    };
};

// src: PC_PDB_2019 0x14189a300
hkbStateMachine::TransitionInfoArray::~TransitionInfoArray()
{
    ptrdiff_t remaining = m_size;
    if (remaining > 0) {
        size_t i = 0;
        do {
            TransitionInfo& info = m_data[i];
            if (info.transition)
                info.transition->removeReference();
            if (info.condition)
                info.condition->removeReference();
            ++i;
        } while (--remaining);
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(TransitionInfo));
    }
    m_data = 0;
    m_capacityAndFlags = static_cast<int>(0x80000000u);
}
}   // namespace ns_hkbStateMachine_TransitionInfoArray_dtor

// @f4 0x14189a4c0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2019
namespace ns_hkbStateMachine_StateInfo_ctor_hkLocalArray {
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbStateListener;
struct hkbSyncVariableSetup;

class hkbVariableBindingSet : public hkReferencedObject {};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit hkLocalArray(int capacity);
    ~hkLocalArray();

private:
    T* m_localMemory;
    int m_initialCapacity;
};

class hkbBindable : public hkReferencedObject
{
public:
    virtual ~hkbBindable();
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph, bool reverse);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph);

protected:
    hkbBindable(const hkbBindable& other)
        : hkReferencedObject(other), m_variableBindingSet(other.m_variableBindingSet), m_areBindablesCached(false),
          m_hasEnableChanged(false)
    {
    }

private:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable {};
class hkbGenerator : public hkbNode {};

class hkbStateMachine
{
public:
    class EventPropertyArray : public hkReferencedObject {};
    class TransitionInfoArray : public hkReferencedObject {};

    class StateInfo : public hkbBindable
    {
    public:
        virtual ~StateInfo();

    private:
        StateInfo(const StateInfo& other, const hkLocalArray<hkbStateListener*>& listeners);

        hkArray<hkbStateListener*> m_listeners;
        hkRefPtr<EventPropertyArray> m_enterNotifyEvents;
        hkRefPtr<EventPropertyArray> m_exitNotifyEvents;
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
        hkStringPtr m_name;
        int m_stateId;
        hkReal m_probability;
        hkBool m_enable;
    };
};

// src: shared symbol registry (decorated constructor name)
hkbStateMachine::StateInfo::StateInfo(const StateInfo& stateInfo, const hkLocalArray<hkbStateListener*>& clonedListeners)
    : hkbBindable(stateInfo), m_generator(stateInfo.m_generator), m_stateId(stateInfo.m_stateId),
      m_probability(stateInfo.m_probability), m_enable(stateInfo.m_enable)
{
    m_name.setPointerAligned(stateInfo.m_name.cString());
    m_transitions = stateInfo.m_transitions;
    m_enterNotifyEvents = stateInfo.m_enterNotifyEvents;
    m_exitNotifyEvents = stateInfo.m_exitNotifyEvents;
    m_listeners = clonedListeners;
}
}   // namespace ns_hkbStateMachine_StateInfo_ctor_hkLocalArray

// @f4 0x14189a7f0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2033
namespace ns_hkbStateMachine_StateInfo_dtor {
// src: PC_PDB_2019 0x14189a7f0


extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};




template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};


class hkbBindable : public hkReferencedObject {
public:
    virtual ~hkbBindable();
    uint8_t unk10[0x20];
};

namespace hkbStateMachine {
    class StateInfo : public hkbBindable {
    public:
        virtual ~StateInfo();
        hkPodArray<hkReferencedObject*> m_unk30; // +0x30
        hkRefPtr<hkReferencedObject> m_unk40;    // +0x40
        hkRefPtr<hkReferencedObject> m_unk48;    // +0x48
        hkRefPtr<hkReferencedObject> m_unk50;    // +0x50
        hkRefPtr<hkReferencedObject> m_unk58;    // +0x58
        hkStringPtr m_unk60;                     // +0x60
    };
}

hkbStateMachine::StateInfo::~StateInfo() {
    for (int32_t i = 0; i < m_unk30.m_size; ++i) {
        m_unk30.m_data[i]->removeReference();
    }
}
}   // namespace ns_hkbStateMachine_StateInfo_dtor

// @f4 0x14189aba0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2111
namespace ns_hkbStateMachine_StateInfo_addEnterNotifyEvent {
class hkbEventPayload : public hkReferencedObject {};
class hkbEventProperty {
public:
  int m_id;
  hkbEventPayload *m_payload;
  __forceinline hkbEventProperty() throw() : m_id(-1), m_payload(0) {}
  __forceinline hkbEventProperty(int id, hkbEventPayload *p) throw() : m_id(id), m_payload(0) { setPayload(p); }
  __forceinline hkbEventProperty(const hkbEventProperty &o) throw() : m_id(o.m_id), m_payload(0) { setPayload(o.m_payload); }
  __forceinline void setPayload(hkbEventPayload *p) throw() {
    if (p)
      p->addReference();
    if (m_payload)
      m_payload->removeReference();
    m_payload = p;
  }
  __forceinline ~hkbEventProperty() throw() { setPayload(0); }
};

class hkbStateMachine {
public:
  class EventPropertyArray : public hkReferencedObject {
  public:
    hkArray<hkbEventProperty> m_events;
  };
  class StateInfo {
  public:
    char m_pad0[0x40];
    hkRefPtr<EventPropertyArray> m_enterNotifyEvents;
    void addEnterNotifyEvent(int eventId, hkbEventPayload *eventPayload);
  };
};

// src: PC_PDB_2019 0x14189aba0
void hkbStateMachine::StateInfo::addEnterNotifyEvent(int eventId, hkbEventPayload *eventPayload)
{
  if (!m_enterNotifyEvents) {
    m_enterNotifyEvents.setAndDontIncrementRefCount(new EventPropertyArray());
  }
  hkbEventProperty property(eventId, eventPayload);
  m_enterNotifyEvents->m_events.pushBack(property);
}
}   // namespace ns_hkbStateMachine_StateInfo_addEnterNotifyEvent

// @f4 0x14189ad90  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2122
namespace ns_hkbStateMachine_StateInfo_addExitNotifyEvent {
class hkbEventProperty {
public:
  int m_id;
  hkbEventPayload *m_payload;
  __forceinline hkbEventProperty() throw() : m_id(-1), m_payload(0) {}
  __forceinline hkbEventProperty(int id, hkbEventPayload *p) throw() : m_id(id), m_payload(0) { setPayload(p); }
  __forceinline hkbEventProperty(const hkbEventProperty &o) throw() : m_id(o.m_id), m_payload(0) { setPayload(o.m_payload); }
  __forceinline void setPayload(hkbEventPayload *p) throw() {
    if (p)
      p->addReference();
    if (m_payload)
      m_payload->removeReference();
    m_payload = p;
  }
  __forceinline ~hkbEventProperty() throw() { setPayload(0); }
};

class hkbStateMachine {
public:
  class EventPropertyArray : public hkReferencedObject {
  public:
    hkArray<hkbEventProperty> m_events;
  };
  class StateInfo {
  public:
    char m_pad0[0x40];
    hkRefPtr<EventPropertyArray> m_enterNotifyEvents;
    hkRefPtr<EventPropertyArray> m_exitNotifyEvents;
    void addExitNotifyEvent(int eventId, hkbEventPayload *eventPayload);
  };
};

// src: PC_PDB_2019 0x14189ad90
void hkbStateMachine::StateInfo::addExitNotifyEvent(int eventId, hkbEventPayload *eventPayload)
{
  if (!m_exitNotifyEvents) {
    m_exitNotifyEvents.setAndDontIncrementRefCount(new EventPropertyArray());
  }
  hkbEventProperty property(eventId, eventPayload);
  m_exitNotifyEvents->m_events.pushBack(property);
}
}   // namespace ns_hkbStateMachine_StateInfo_addExitNotifyEvent

// @f4 0x14189b350  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:603
namespace ns_hkbStateMachine_addState {
class hkbStateListener;
class hkbEventPropertyArray;
class hkbEventPayload;
class hkbStateChooser;
class hkbNodeInfo;
class hkbGeneratorSyncInfo;

class hkbBindable : public hkReferencedObject
{
public:
    virtual ~hkbBindable();

protected:
    hkbBindable() : m_variableBindingSet(0), m_areBindablesCached(false), m_hasEnableChanged(false) {}

private:
    hkbVariableBindingSet* m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    virtual ~hkbNode();

private:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGenerator : public hkbNode
{
public:
    virtual ~hkbGenerator();

private:
    hkUint32 m_partitionInfo[10];
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[8];
};


class hkbStateMachine : public hkbGenerator
{
public:
    class TransitionInfoArray;

    class StateInfo : public hkbBindable
    {
    public:
        StateInfo(int stateId, hkbGenerator* generator, const char* name);
        virtual ~StateInfo();

        hkArray<hkbStateListener*> m_listeners;
        hkbEventPropertyArray* m_enterNotifyEvents;
        hkbEventPropertyArray* m_exitNotifyEvents;
        TransitionInfoArray* m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
        hkStringPtr m_name;
        int m_stateId;
        hkReal m_probability;
        hkBool m_enable;
        hkBool m_hasEventlessTransitions;
    };

    void addState(int stateId, hkbGenerator* generator, const char* name);

private:
    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkbStateChooser* m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    hkBool m_wrapAroundStateId;
    hkInt8 m_maxSimultaneousTransitions;
    hkInt8 m_startStateMode;
    hkInt8 m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    hkPointerMap<hkUlong, hkUlong>* m_stateIdToIndexMap;
    // Runtime transition state follows; it is not used by addState.
};

static_assert(sizeof(hkbBindable) == 0x30, "hkbBindable layout");
static_assert(sizeof(hkbGenerator) == 0x88, "hkbGenerator layout");
static_assert(sizeof(hkbStateMachine::StateInfo) == 0x78, "StateInfo layout");
static_assert(offsetof(hkbStateMachine::StateInfo, m_stateId) == 0x68, "StateInfo state ID offset");

__forceinline hkbStateMachine::StateInfo::StateInfo(int stateId, hkbGenerator* generator, const char* name)
    : m_enterNotifyEvents(0), m_exitNotifyEvents(0), m_transitions(0), m_generator(generator), m_name(name),
      m_stateId(stateId), m_probability(1.0f), m_enable(true), m_hasEventlessTransitions(false)
{
}

// src: PC_PDB_2019 0x14189b350
void hkbStateMachine::addState(int stateId, hkbGenerator* generator, const char* name)
{
    if (stateId == 0) {
        // Slot zero is reserved for state ID zero.
        const int index = m_states.getSize();
        if (index != 0) {
            StateInfo* firstState = m_states[0];
            m_states.pushBack(firstState);
            m_stateIdToIndexMap->insert(firstState->m_stateId, index);
        } else {
            m_states.pushBack(0);
        }
        m_states[0] = new StateInfo(stateId, generator, name);
    } else {
        const int index = m_states.getSize();
        m_states.pushBack(new StateInfo(stateId, generator, name));
        m_stateIdToIndexMap->insert(stateId, index);
    }
}
}   // namespace ns_hkbStateMachine_addState

// @f4 0x14189b740  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:678
namespace ns_hkbStateMachine_setState {
class hkbSymbolIdMap;
class hkbBehaviorGraph {
public:
  char m_graphData[240];
  hkbSymbolIdMap *m_eventIdMap;
  char m_runtimeData[191];
  void requestUpdateActiveNodes(const class hkbContext &context, class hkbNode *nodeClone, bool ifThisIsTrue);
};
class hkbCharacter {
public:
  char m_characterData[0x80];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  hkbBehaviorGraph *m_behavior;
  char m_pad[0x28];
  hkBool m_shouldUpdateActiveNodes;
  hkbBehaviorGraph *root() const { return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph; }
};
class hkbNode {
public:
  virtual ~hkbNode();
  char m_nodeState[0x48];
};
class hkbStateMachine : public hkbNode {
public:
  struct TransitionInfoReference {
    short m_fromStateIndex, m_transitionIndex, m_stateMachineId;
  };
  struct ProspectiveTransitionInfo {
    TransitionInfoReference m_transitionInfoReference, m_transitionInfoReferenceForTE;
    int m_toStateId;
  };
  char m_pad0[0xc0 - sizeof(hkbNode)];
  int m_currentStateId;
  char m_pad1[4];
  hkBool m_isActive;
  char m_pad2[0xf8 - 0xc9];
  int m_numActiveTransitions;
  char m_pad3[0x128 - 0xfc];
  int m_timeInState;
  char m_pad4[0x140 - 0x12c];
  hkBool m_stateOrTransitionChanged;

  void setState(int stateId, const hkbContext &context, bool ignoreTransitions, bool forceTransition,
                bool clearStateHistory);

private:
  bool canTransition(const hkbBehaviorGraph &rootBehavior) const;
  void findBestTransitions(const hkbBehaviorGraph &behaviorGraph, int eventId, int fromStateId, int toStateId,
                           bool ignoreEvents, bool ignoreToState, hkbSymbolIdMap *eventIdMap,
                           const hkbContext &context, hkArray<ProspectiveTransitionInfo> &ptis);
  void requestTransitions(const hkbContext &context, hkArray<ProspectiveTransitionInfo> &ptis, int eventId,
                          bool setClearHistory, bool clearHistoryValue, bool isGlobal);
  void endTransition(int activeTransitionIndex, const hkbContext &context, bool callRequestUpdateActiveNodes);
  void setStateInternal(int stateId, bool isReturnToPreviousState, const hkbContext &context, bool isGlobal);
  void setSyncVariable(const hkbContext &context, int stateId);
};

// src: PC_PDB_2019 0x14189b740
void hkbStateMachine::setState(int stateId, const hkbContext &context, bool ignoreTransitions,
                               bool forceTransition, bool clearStateHistory) {
  hkbBehaviorGraph *rootBehavior = context.root();
  if (m_isActive && !ignoreTransitions) {
    if (canTransition(*rootBehavior)) {
      hkArray<ProspectiveTransitionInfo> ptis;
      findBestTransitions(*rootBehavior, -1, m_currentStateId, stateId, true, false, context.m_behavior->m_eventIdMap,
                          context, ptis);
      if (ptis.getSize() > 0) {
        requestTransitions(context, ptis, -1, true, clearStateHistory, false);
        return;
      }
    }
    if (!forceTransition) {
      return;
    }
  }
  endTransition(m_numActiveTransitions - 1, context, true);
  m_timeInState = 0;
  m_stateOrTransitionChanged = true;
  setStateInternal(stateId, clearStateHistory, context, false);
  setSyncVariable(context, stateId);
  rootBehavior->requestUpdateActiveNodes(context, this, true);
  const_cast<hkbContext &>(context).m_shouldUpdateActiveNodes = true;
}
}   // namespace ns_hkbStateMachine_setState

// @f4 0x14189c300  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:932
namespace ns_hkbStateMachine_findValidTransitions_short {
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbBindableCollector;
class hkbStateListener;
class hkbTransitionEffect;
class hkbStateChooser;
struct hkbSyncVariableSetup;

class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph, bool reverse);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph);

private:
    hkUint8 m_bindableData[0x20];
};

class hkbNode : public hkbBindable
{
public:
    struct ChildrenInfo;

    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, hkReal timestep);
    virtual void handleEvent(const hkbContext& context, hkbEvent event);
    virtual void deactivate(const hkbContext& context);
    virtual int getMaxNumChildren(int flags);
    virtual void getChildren(int flags, ChildrenInfo& children);
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

private:
    hkUint8 m_nodeData[0x20];
};

class hkbGenerator : public hkbNode
{
private:
    hkUint8 m_generatorData[0x38];
};

class hkbCharacter : public hkReferencedObject
{
public:
    __forceinline const hkbBehaviorGraph* getBehaviorGraph() const { return m_behaviorGraph; }

private:
    hkUint8 m_characterData[0x70];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    __forceinline bool shouldValidateGenerators() const { return m_validateGenerators; }

private:
    hkUint8 m_behaviorGraphData[0x126];
    bool m_validateGenerators;
};

class hkbContext
{
public:
    __forceinline hkbCharacter* getCharacter() const { return m_character; }
    __forceinline const hkbBehaviorGraph* getBehavior() const
    {
        return m_behavior ? m_behavior : m_character->getBehaviorGraph();
    }

private:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;
};

class hkbCondition : public hkReferencedObject
{
public:
    virtual bool isTrue(const hkbContext& context) const = 0;
};

class hkbStateMachine : public hkbGenerator
{
public:
    int getStateIndex(int stateId) const;

    struct TimeInterval
    {
        int m_enterEventId;
        int m_exitEventId;
        hkReal m_enterTime;
        hkReal m_exitTime;
    };

    class TransitionInfo
    {
    public:
        enum TransitionFlags
        {
            FLAG_USE_TRIGGER_INTERVAL = 0x1,
            FLAG_DISABLED = 0x20,
            FLAG_DISALLOW_RETURN_TO_PREVIOUS_STATE = 0x40,
            FLAG_DISALLOW_RANDOM_TRANSITION = 0x80,
            FLAG_DISABLE_CONDITION = 0x100,
            FLAG_ALLOW_SELF_TRANSITION_BY_TRANSITION_FROM_ANY_STATE = 0x200,
            FLAG_IS_LOCAL_WILDCARD = 0x800,
            FLAG_FROM_NESTED_STATE_ID_IS_VALID = 0x1000,
        };

        TimeInterval m_triggerInterval;
        TimeInterval m_initiateInterval;
        hkRefPtr<hkbTransitionEffect> m_transition;
        hkRefPtr<hkbCondition> m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        hkInt16 m_priority;
        hkFlags<TransitionFlags, hkInt16> m_flags;
    };

    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        hkArray<TransitionInfo> m_transitions;
    };

    class StateInfo : public hkbBindable
    {
    public:
        hkArray<hkRefPtr<hkbStateListener> > m_listeners;
        hkRefPtr<hkReferencedObject> m_enterNotifyEvents;
        hkRefPtr<hkReferencedObject> m_exitNotifyEvents;
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
        hkStringPtr m_name;
        int m_stateId;
        hkReal m_probability;
        hkBool m_enable;
    };

    struct TransitionInfoReference
    {
        TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}

        hkInt16 m_fromStateIndex;
        hkInt16 m_transitionIndex;
        hkInt16 m_stateMachineId;
    };

private:
    void findValidTransitions(const hkbStateMachine* nestedStateMachine, hkInt16 fromStateIndex, int eventId,
        int toStateId, bool ignoreEventId, bool ignoreToStateId, bool isLocalWildcard, const hkbContext& context,
        hkArray<TransitionInfoReference>& validTransitions);

    hkUint8 m_startStateData[0x24];
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    hkUint8 m_stateChangeEvents[0xc];
    int m_currentStateId;
    hkUint8 m_transitionSettings[0xc];
    hkArray<hkRefPtr<StateInfo> > m_states;
    hkRefPtr<TransitionInfoArray> m_wildcardTransitions;
    hkUint8 m_activeTransitionData[0x18];
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkUint8 m_delayedTransitionData[0x18];
    int m_previousStateId;
};

static_assert(sizeof(hkbGenerator) == 0x88, "hkbGenerator layout");
static_assert(sizeof(hkbStateMachine::TransitionInfo) == 0x48, "TransitionInfo layout");
static_assert(sizeof(hkbStateMachine::TransitionInfoReference) == 6, "TransitionInfoReference layout");

// src: reasoned from the assigned decorated symbol
void hkbStateMachine::findValidTransitions(const hkbStateMachine* currentNestedStateMachine, hkInt16 fromStateIndex, int eventId,
    int toStateId, bool ignoreEvents, bool ignoreToState, bool fromAnyState, const hkbContext& context,
    hkArray<TransitionInfoReference>& transitionsOut)
{
    const TransitionInfoArray* transitionArray =
        fromStateIndex == -1 ? m_wildcardTransitions.val() : m_states[fromStateIndex]->m_transitions.val();
    const hkArray<hkUint8>& transitionFlags = fromStateIndex == -1 ? m_wildcardTransitionFlags : m_transitionFlags;
    if (!transitionArray) {
        return;
    }

    for (int i = 0; i < transitionArray->m_transitions.getSize(); ++i) {
        const TransitionInfo& transition = transitionArray->m_transitions[i];
        const bool inTriggerInterval = (transitionFlags[i] & TransitionInfo::FLAG_USE_TRIGGER_INTERVAL) != 0;
        if (!ignoreEvents && transition.m_eventId != eventId) {
            if (eventId == -1) {
                continue;
            }
            if (!(eventId == m_returnToPreviousStateEventId && transition.m_toStateId == m_previousStateId &&
                    m_previousStateId != m_currentStateId &&
                    transition.m_flags.noneIsSet(TransitionInfo::FLAG_DISALLOW_RETURN_TO_PREVIOUS_STATE)) &&
                !(eventId == m_randomTransitionEventId &&
                    transition.m_flags.noneIsSet(TransitionInfo::FLAG_DISALLOW_RANDOM_TRANSITION))) {
                continue;
            }
        }
        if (!ignoreToState && transition.m_toStateId != toStateId) {
            continue;
        }
        if (fromAnyState &&
            (transition.m_flags.noneIsSet(TransitionInfo::FLAG_IS_LOCAL_WILDCARD) ||
                (m_currentStateId == transition.m_toStateId &&
                    transition.m_flags.noneIsSet(TransitionInfo::FLAG_ALLOW_SELF_TRANSITION_BY_TRANSITION_FROM_ANY_STATE)))) {
            continue;
        }
        if (transition.m_flags.anyIsSet(TransitionInfo::FLAG_USE_TRIGGER_INTERVAL) && !inTriggerInterval) {
            continue;
        }
        if (transition.m_flags.anyIsSet(TransitionInfo::FLAG_DISABLED)) {
            continue;
        }
        if (transition.m_flags.anyIsSet(TransitionInfo::FLAG_FROM_NESTED_STATE_ID_IS_VALID) &&
            (!currentNestedStateMachine || transition.m_fromNestedStateId != currentNestedStateMachine->m_currentStateId)) {
            continue;
        }

        bool isValid;
        {
            hkStringPtr errorString;
            const StateInfo& toState = *m_states[getStateIndex(transition.m_toStateId)].val();
            isValid = toState.m_enable &&
                (!context.getBehavior()->shouldValidateGenerators() ||
                    (toState.m_generator.val() && toState.m_generator->isValid(context.getCharacter(), errorString))) &&
                (!transition.m_condition.val() || transition.m_flags.anyIsSet(TransitionInfo::FLAG_DISABLE_CONDITION) ||
                    transition.m_condition->isTrue(context));
        }
        if (isValid) {
            TransitionInfoReference& reference = transitionsOut.expandOne();
            reference.m_transitionIndex = static_cast<hkInt16>(i);
            reference.m_fromStateIndex = fromStateIndex;
        }
    }
}
}   // namespace ns_hkbStateMachine_findValidTransitions_short

// @f4 0x14189fa20  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2294
namespace ns_hkbStateMachine_updateActiveTransitions {
class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbCharacter;
class hkbContext;
class hkbCustomIdSelector;
class hkbEventPayload;
class hkbEventQueue;
class hkbGenerator;
class hkbGeneratorOutputListener;
class hkbGeneratorSyncInfo;
class hkbNode;
class hkbNodeInternalStateInfo;
class hkbPhysicsInterface;
class hkbSharedEventQueue;
class hkbSyncVariableSetup;

// src: reasoned layout of child traversal records
struct hkbNodeChildInfo
{
    hkbNode* m_node;
    hkbBehaviorGraph* m_behavior;
    int m_flags;
    int m_childIndex;
};

// src: reasoned layout of the node's runtime traversal state
struct hkbNodeInfo
{
    bool isActive() const { return ((static_cast<unsigned int>(m_flags) >> 4) & 1) != 0; }

    hkArray<hkbNodeChildInfo> m_children;
    hkArray<hkbNode*> m_parents;
    hkbBehaviorGraph* m_behavior;
    hkbNode* m_node;
    hkbGeneratorSyncInfo* m_syncInfo;
    int m_depth;
    signed char m_flags;
};

// src: modding community layouts and virtual names
class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& behavior);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& behavior);

protected:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
};


// src: modding community layouts and virtual names
class hkbNode : public hkbBindable
{
public:
    enum GetChildrenFlag
    {
        ACTIVE_ONLY = 1
    };

    struct ChildrenInfo
    {
        hkArray<hkbNodeChildInfo>& m_childInfos;
    };

    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, float timestep);
    virtual void deactivate(const hkbContext& context);
    virtual void handleEvent(const hkbContext& context, hkbEvent event);
    virtual int getMaxNumChildren(int flags);
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& error) const;
    virtual hkbNode* cloneNode(hkbBehaviorGraph& behavior) const;
    virtual void precompute(const hkbContext& context);
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject& state) const;
    virtual void setInternalState(const hkReferencedObject& state);
    virtual void getInternalStateUser(const hkbBehaviorGraph& graph, hkReferencedObject& state) const;
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool>& variables) const;

    bool isActive() const { return m_nodeInfo && m_nodeInfo->isActive(); }

protected:
    hkUlong m_userData;
    hkStringPtr m_name;
    short m_id;
    signed char m_cloneState;
    signed char m_nodeType;
    hkbNodeInfo* m_nodeInfo;
};


// src: modding community layouts and virtual names
class hkbGenerator : public hkbNode
{
public:
    virtual void generate(const hkbContext& context, hkbGeneratorOutput& output);
    virtual void updateSync(const hkbContext& context);
    virtual void preUpdate(const hkbContext& context, float timestep);
    virtual bool canRecycleOutput() const;
    virtual void setLocalTime(const hkbContext& context, float time);
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo>& children, const hkbContext& context);

protected:
    hkbGeneratorSyncInfo* m_syncInfo;
    hkbGeneratorPartitionInfo m_partitionInfo;
    int m_cachedOutputIndex;
};

class hkbStateMachine;

// src: modding community virtual names
class hkbTransitionEffect : public hkbGenerator
{
public:
    virtual void setParentStateMachine(const hkbContext& context, const hkbStateMachine& stateMachine);
    virtual void computePatchedBindings(const hkbContext& context, const hkbBehaviorGraph& behavior);
    virtual void setFromGenerator(hkbGenerator* generator);
    virtual bool isDone();
};

// src: PC_PDB_2019 0x14173d880
class hkbBehaviorGraph
{
public:
    hkbNode* getNodeClone(hkbNode* node) const;
};

// src: reasoned layout of character setup and drivers
class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    short m_currentLod;
    short m_numTracksInLod;
    hkStringPtr m_name;
    class hkbCharacterSetup* m_setup;
    class hkbProjectAssetManager* m_assetManager;
    class hkbRagdollDriver* m_ragdollDriver;
    class hkbCharacterControllerDriver* m_characterControllerDriver;
    class hkbFootIkDriver* m_footIkDriver;
    class hkbHandIkDriver* m_handIkDriver;
    class hkbDockingDriver* m_dockingDriver;
    class hkbAnimationBindingSet* m_animationBindingSet;
    class hkbWorld* m_world;
    hkbGeneratorOutput* m_output;
    hkbBehaviorGraph* m_behaviorGraph;
};

// src: PC_PDB_2019 0x14189fa20
class hkbContext
{
public:
    const hkbBehaviorGraph* getRootBehavior() const
    {
        const hkbBehaviorGraph* rootBehavior = m_rootBehavior;
        if (!rootBehavior) {
            rootBehavior = m_character->m_behaviorGraph;
        }
        return rootBehavior;
    }

private:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    const hkPointerMap<const hkbNode*, int>* m_nodeToIndexMap;
    hkbEventQueue* m_eventQueue;
    hkbSharedEventQueue* m_sharedEventQueue;
    hkbGeneratorOutputListener* m_generatorOutputListener;
    hkbSyncVariableSetup* m_syncVariableSetup;
    hkBool m_eventTriggeredTransition;
    hkPointerMap<short, const hkbNodeInternalStateInfo*>* m_nodeIdToInternalState;
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
    hkbAttachmentManager* m_attachmentManager;
};

// src: PC_PDB_2019 0x1416a5aa0
template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_initialData = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_initialData == this->m_data) {
            this->clear();
        }
        hkDeallocateStack(m_initialData, m_initialCapacity);
    }

private:
    T* m_initialData;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x14189fa20
class hkbStateMachine : public hkbGenerator
{
    struct StateInfo;
    struct TransitionInfoArray;
    struct DelayedTransitionInfo;
    enum StartStateMode { START_STATE_MODE_DEFAULT };
    enum StateMachineSelfTransitionMode { SELF_TRANSITION_MODE_DEFAULT };

    // src: reasoned layout of an active transition record
    struct ActiveTransitionInfo
    {
        hkRefPtr<hkbTransitionEffect> m_transitionEffect;
        hkbGenerator* m_fromGenerator;
        hkbGenerator* m_toGenerator;
        int m_fromStateId;
        int m_toStateId;
        int m_transitionIndex;
        float m_timeInTransition;
    };

    void updateActiveTransitions(const hkbContext& context);
    void endTransition(int transitionIndex, const hkbContext& context, bool deactivateEffect); // src: PC_PDB_2019 0x14189e970

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    hkBool m_wrapAroundStateId;
    char m_maxSimultaneousTransitions;
    hkEnum<StartStateMode, signed char> m_startStateMode;
    hkEnum<StateMachineSelfTransitionMode, signed char> m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    hkPointerMap<int, int>* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<unsigned char> m_transitionFlags;
    hkArray<unsigned char> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    float m_timeInState;
    float m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
    unsigned short m_sCurrentStateIndexAndEntered;
};

static_assert(sizeof(hkbGenerator) == 136, "Generator layout");
static_assert(sizeof(hkbStateMachine) == 328, "State machine layout");
static_assert(sizeof(hkbNodeChildInfo) == 24, "Child record layout");

// src: PC_PDB_2019 0x14189fa20
void hkbStateMachine::updateActiveTransitions(const hkbContext& context)
{
    const int numActiveTransitions = m_activeTransitions.getSize();
    const hkbBehaviorGraph* rootBehavior = context.getRootBehavior();
    for (int i = numActiveTransitions - 1; i >= 0; --i) {
        hkbTransitionEffect* effect = m_activeTransitions[i].m_transitionEffect;
        bool interrupted = false;
        hkbNode* clone = rootBehavior->getNodeClone(effect);
        if (!clone || !clone->isActive() || effect->isDone()) {
            interrupted = true;
        } else if (i < numActiveTransitions - 1) {
            hkbTransitionEffect* nextEffect = m_activeTransitions[i + 1].m_transitionEffect;
            hkLocalArray<hkbNodeChildInfo> childInfos(nextEffect->getMaxNumChildren(hkbNode::ACTIVE_ONLY));
            hkbNode::ChildrenInfo childrenInfo = {childInfos};
            nextEffect->getChildren(hkbNode::ACTIVE_ONLY, childrenInfo);

            const int numChildren = childInfos.getSize();
            for (int childIndex = 0; childIndex < numChildren; ++childIndex) {
                if (childInfos[childIndex].m_node == effect) {
                    goto foundTransitionChild;
                }
            }
            interrupted = true;
        foundTransitionChild:;
        }
        if (interrupted) {
            endTransition(i, context, true);
            break;
        }
    }
}
}   // namespace ns_hkbStateMachine_updateActiveTransitions

// @f4 0x1418a0160  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2663
#pragma push_macro("s_alloc")
namespace ns_hkbStateMachine_getStartStateId {
#define s_alloc hkContainerTempAllocator_s_alloc
extern hkError *hkSingleton_hkError_s_instance;
extern const char str_empty[], str_s_s_Start_state_selection_failed_Choosin[];
struct hkbVariableValueSet {
  char base[16];
  int *m_wordVariableValues;
};
class hkbBehaviorGraph {
public:
  char m_node[56];
  hkStringPtr m_name;
  char m_graph[208];
  hkbVariableValueSet *m_variableValueSet;
  char m_runtime[96];
  int *m_variableIdMap;
};
struct hkbCharacter {
  char m_setup[128];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior, *m_behavior;
  hkbBehaviorGraph *getRootBehavior() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
};
template <class T> class hkFixedArray {
protected:
  hkPadSpu<T *> m_data;
  hkPadSpu<int> m_size;
  hkFixedArray(T *ptr, int size) : m_data(ptr), m_size(size) {}

public:
  T *begin() { return m_data; }
  T &operator[](int i) { return m_data[i]; }
  int getSize() const { return m_size; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
public:
  hkLocalBuffer(int n) : hkFixedArray<T>(hkAllocateStack<T>(n), n) {}
  ~hkLocalBuffer() throw() { hkDeallocateStack(begin(), getSize()); }
};

class hkbStateMachine;
struct hkbCustomIdSelector {
  virtual ~hkbCustomIdSelector();
  virtual void firstVirtual();
  virtual const hkClass *getClassType() const;
  virtual void deleteThisReferencedObject() const;
  virtual void activate(const hkbContext &);
  virtual int select(const hkbContext &, hkbStateMachine *, int);
};
class hkbStateMachine {
public:
  struct StateInfo {
    char m_node[104];
    int m_stateId;
    float m_probability;
    hkBool m_enable;
  };
  char m_node[56];
  hkStringPtr m_name;
  char m_events[96];
  hkbCustomIdSelector *m_startStateIdSelector;
  int m_startStateId, m_returnToPreviousStateEventId, m_randomTransitionEventId,
      m_transitionToNextHigherStateEventId, m_transitionToNextLowerStateEventId;
  int m_syncVariableIndex;
  int m_currentStateId;
  hkBool m_wrapAroundStateId;
  char m_maxSimultaneousTransitions, m_startStateMode, m_selfTransitionMode;
  hkBool m_isActive;
  hkArray<StateInfo *> m_states;
  char m_stateHistory[92];
  int m_nextStartStateIndexOverride;
  int getStateIndex(int) const;

private:
  int getRandomState(const int *const, int, const hkbBehaviorGraph &);
  int getStartStateId(const hkbContext &);
};
// src: PC_PDB_2019 0x1418a0160
int hkbStateMachine::getStartStateId(const hkbContext &context) {
  int id;
  if (m_nextStartStateIndexOverride >= 0) {
    id = m_states[m_nextStartStateIndexOverride]->m_stateId;
    m_nextStartStateIndexOverride = -1;
  } else if (m_startStateMode == 3) {
    id = m_startStateIdSelector->select(context, this, -1);
    if (id == -1)
      id = m_startStateId;
  } else if (m_startStateMode == 2) {
    hkLocalBuffer<int> stateIndices(m_states.getSize());
    int count = 0;
    for (int i = 0; i < m_states.getSize(); ++i)
      if (m_states[i]->m_enable)
        stateIndices[count++] = i;
    id =
        count
            ? m_states[stateIndices[getRandomState(stateIndices.begin(), count,
                                                   *context.getRootBehavior())]]
                  ->m_stateId
            : m_states[0]->m_stateId;

  } else if (m_startStateMode && m_syncVariableIndex != -1) {
    int index = context.m_behavior->m_variableIdMap[m_syncVariableIndex];
    id = context.getRootBehavior()
             ->m_variableValueSet->m_wordVariableValues[index];
    if (getStateIndex(id) == -1)
      id = m_startStateId;
  } else
    id = m_startStateId;

  if (getStateIndex(id) == -1 || !m_states[getStateIndex(id)]->m_enable) {
    hkStringBuf errStr;
    errStr.printf(str_s_s_Start_state_selection_failed_Choosin,
                  context.getRootBehavior()
                      ? context.getRootBehavior()->m_name.cString()
                      : str_empty,
                  m_name.cString());
    hkSingleton_hkError_s_instance->message(hkError::MESSAGE_WARNING, 0xa781b89f,
                           errStr.cString(),
                           "StateMachine\\hkbStateMachine.cpp", 2748);
    id = m_states[0]->m_stateId;
    const int count = m_states.getSize();
    for (int index = 0; index < count; ++index)
      if (m_states.begin()[index]->m_enable) {
        id = m_states[index]->m_stateId;
        break;
      }
  }
  return id;
}
}   // namespace ns_hkbStateMachine_getStartStateId
#pragma pop_macro("s_alloc")

// @f4 0x1418a0a30  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2844
namespace ns_hkbStateMachine_ctor_hkFinishLoadedObjectFlag {


class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_43[0x43 - 0x08];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo();
    unsigned char m_storage[0x38];
};

class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag);

    hkbGeneratorPartitionInfo m_partitionInfo;
};

inline hkbGenerator::hkbGenerator(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}

class hkbStateMachine : public hkbGenerator
{
public:
    hkbStateMachine(hkFinishLoadedObjectFlag f);

    unsigned char m_padding88_D0[0xd0 - 0x88];
    unsigned char m_paddingD0_F0[0xf0 - 0xd0];
    hkArray<unsigned char> m_activeTransitions;
    hkArray<unsigned char> m_transitionFlags;
    hkArray<unsigned char> m_wildcardTransitionFlags;
    hkArray<unsigned char> m_delayedTransitions;
    unsigned char m_padding130_13C[0x13c - 0x130];
    int m_nextStartStateIndexOverride;
    unsigned char m_padding140_148[0x148 - 0x140];

private:
    void finish();
};

// src: PC_PDB_2019 0x1418a0a30
hkbStateMachine::hkbStateMachine(hkFinishLoadedObjectFlag f)
    : hkbGenerator(f)
{
    if (f.m_finishing)
    {
        m_flagsByte = 8;
        m_nextStartStateIndexOverride = -1;
        finish();
    }
}
}   // namespace ns_hkbStateMachine_ctor_hkFinishLoadedObjectFlag

// @f4 0x1418a4450  Havok/behavior/behavior/statemachine/hkbStateMachine.inl:294
namespace ns_hkbStateMachine_shouldTransition {





class hkbCharacter;
class hkbContext;

// A behavior graph; only the node-validity switch is used here.
class hkbBehaviorGraph {
public:
    char unk000[0x1ae];
    hkBool m_checkNodeValidity;
};

// A character driven by behavior graphs; only its behavior graph is used here.
class hkbCharacter {
public:
    char unk000[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

// A node of a behavior graph that produces a pose.
class hkbGenerator : public hkReferencedObject {
public:
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate();
    virtual void getMaxNumChildren();
    virtual void getChildren();
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    char unk010[0x78];
};

// A condition that gates a transition.
class hkbCondition : public hkReferencedObject {
public:
    virtual bool isTrue(const hkbContext& context) const;
};

class hkbTransitionEffect;
class hkbEventQueue;
class hkbSharedEventQueue;
class hkbGeneratorOutputListener;
class hkbSyncVariableSetup;

// The objects a behavior update works on.
class hkbPhysicsInterface;
class hkbContext {
public:
    // The root behavior of the update, or the character's behavior graph when none is set.
    hkbBehaviorGraph* getRootBehavior() const
    {
        return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
    }

    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    const void* m_nodeToIndexMap;
    hkbEventQueue* m_eventQueue;
    hkbSharedEventQueue* m_sharedEventQueue;
    hkbGeneratorOutputListener* m_generatorOutputListener;
    hkbSyncVariableSetup* m_syncVariableSetup;
    hkBool m_eventTriggeredTransition;
    void* m_nodeIdToInternalState;
    hkbPhysicsInterface* m_physicsInterface;
    char unk058[0x8];
};

// A generator that switches between child states on events and conditions.
class hkbCustomIdSelector;
class hkbStateMachine : public hkbGenerator {
public:
    // A time span in which a transition may be triggered or initiated.
    struct TimeInterval {
        int m_enterEventId;
        int m_exitEventId;
        float m_enterTime;
        float m_exitTime;
    };

    // A transition from one state to another.
    class TransitionInfo {
    public:
        enum TransitionFlags {
            FLAG_USE_TRIGGER_INTERVAL = 0x1,
            FLAG_USE_INITIATE_INTERVAL = 0x2,
            FLAG_UNINTERRUPTIBLE_WHILE_PLAYING = 0x4,
            FLAG_UNINTERRUPTIBLE_WHILE_DELAYED = 0x8,
            FLAG_DELAY_STATE_CHANGE = 0x10,
            FLAG_DISABLED = 0x20,
            FLAG_DISALLOW_RETURN_TO_PREVIOUS_STATE = 0x40,
            FLAG_DISALLOW_RANDOM_TRANSITION = 0x80,
            FLAG_DISABLE_CONDITION = 0x100,
            FLAG_ALLOW_SELF_TRANSITION_BY_TRANSITION_FROM_ANY_STATE = 0x200,
            FLAG_IS_GLOBAL_WILDCARD = 0x400,
            FLAG_IS_LOCAL_WILDCARD = 0x800,
            FLAG_FROM_NESTED_STATE_ID_IS_VALID = 0x1000,
            FLAG_TO_NESTED_STATE_ID_IS_VALID = 0x2000,
            FLAG_ABUT_AT_END_OF_FROM_GENERATOR = 0x4000,
        };

        TimeInterval m_triggerInterval;
        TimeInterval m_initiateInterval;
        hkbTransitionEffect* m_transition;
        hkbCondition* m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        short m_priority;
        hkFlags<TransitionFlags, short> m_flags;
    };

    // One state of the machine; only the members used here are named.
    class StateInfo {
    public:
        char unk000[0x58];
        hkbGenerator* m_generator;
        char unk060[0x10];
        hkBool m_enable;
    };

    int getStateIndex(int stateId) const;

private:
    bool shouldTransition(const hkbStateMachine* currentNestedStateMachine, TransitionInfo& t, int eventId, int toStateId,
                          bool ignoreEvents, bool ignoreToState, bool fromAnyState, bool isInTriggerInterval,
                          const hkbContext& context);

    char m_eventToSendWhenStateOrTransitionChanges[0x18];
    hkbCustomIdSelector* m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    hkBool m_wrapAroundStateId;
    char m_maxSimultaneousTransitions;
    signed char m_startStateMode;
    signed char m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*> m_states;
    void* m_wildcardTransitions;
    void* m_stateIdToIndexMap;
    char m_activeTransitions[0x10];
    hkArray<unsigned char> m_transitionFlags;
    hkArray<unsigned char> m_wildcardTransitionFlags;
    char m_delayedTransitions[0x10];
    float m_timeInState;
    float m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
    unsigned short m_sCurrentStateIndexAndEntered;
};

// Whether transition t may be taken now for eventId (and toStateId), checking its flags, the target state's generator
// and the transition's condition.
// src: PC_PDB_2019 0x1418a4450
bool hkbStateMachine::shouldTransition(const hkbStateMachine* currentNestedStateMachine, TransitionInfo& t, int eventId,
                                       int toStateId, bool ignoreEvents, bool ignoreToState, bool fromAnyState,
                                       bool isInTriggerInterval, const hkbContext& context)
{
    if ((ignoreEvents || t.m_eventId == eventId ||
         (eventId != -1 &&
          ((eventId == m_returnToPreviousStateEventId && t.m_toStateId == m_previousStateId &&
            m_previousStateId != m_currentStateId && !t.m_flags.get(TransitionInfo::FLAG_DISALLOW_RETURN_TO_PREVIOUS_STATE)) ||
           (eventId == m_randomTransitionEventId && !t.m_flags.get(TransitionInfo::FLAG_DISALLOW_RANDOM_TRANSITION))))) &&
        (ignoreToState || t.m_toStateId == toStateId) &&
        (!fromAnyState ||
         (t.m_flags.get(TransitionInfo::FLAG_IS_LOCAL_WILDCARD) &&
          (m_currentStateId != t.m_toStateId ||
           t.m_flags.get(TransitionInfo::FLAG_ALLOW_SELF_TRANSITION_BY_TRANSITION_FROM_ANY_STATE)))) &&
        (!t.m_flags.get(TransitionInfo::FLAG_USE_TRIGGER_INTERVAL) || isInTriggerInterval) &&
        !t.m_flags.get(TransitionInfo::FLAG_DISABLED) &&
        (!t.m_flags.get(TransitionInfo::FLAG_FROM_NESTED_STATE_ID_IS_VALID) ||
         (currentNestedStateMachine != 0 && t.m_fromNestedStateId == currentNestedStateMachine->m_currentStateId))) {
        hkStringPtr errorStr;

        StateInfo* toState = m_states[getStateIndex(t.m_toStateId)];
        if (!toState->m_enable)
            return false;

        if (context.getRootBehavior()->m_checkNodeValidity) {
            if (toState->m_generator == 0 || !toState->m_generator->isValid(context.m_character, errorStr))
                return false;
        }

        if (t.m_condition != 0 && !t.m_flags.get(TransitionInfo::FLAG_DISABLE_CONDITION)) {
            if (!t.m_condition->isTrue(context))
                return false;
        }

        return true;
    }

    return false;
}
}   // namespace ns_hkbStateMachine_shouldTransition
