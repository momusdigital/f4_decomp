// Functions of Havok/behavior/behavior/statemachine/hkbStateMachineInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEvent.h"

// @f4 0x1419a34c0  Havok/behavior/behavior/statemachine/hkbStateMachineInternalState.cpp:16
namespace ns_hkbStateMachine_createInternalState {
// src: PC_PDB_2019 0x1419a34c0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;






class hkbStateMachineInternalState : public hkReferencedObject
{
public:
    hkArray<unsigned char> m_transitionFlags;
    hkArray<unsigned char> m_wildcardTransitionFlags;
    hkArray<unsigned char> m_delayedTransitions;
    hkArray<unsigned char> m_activeTransitions;
    unsigned char m_pad[0x68 - 0x50];

    hkbStateMachineInternalState() {}
    virtual ~hkbStateMachineInternalState();
};

class hkbNode : public hkReferencedObject
{
};

class hkbGenerator : public hkbNode
{
};

class hkbStateMachine : public hkbGenerator
{
public:
    virtual hkReferencedObject* createInternalState();
};

hkReferencedObject* hkbStateMachine::createInternalState()
{
    return new hkbStateMachineInternalState();
}
}   // namespace ns_hkbStateMachine_createInternalState

// @f4 0x1419a3550  Havok/behavior/behavior/statemachine/hkbStateMachineInternalState.cpp:21
namespace ns_hkbStateMachine_getInternalState {
class hkbEventPayload;
class hkbNode;
class hkbNodeInternalStateInfo;
class hkbStateChooser;
class hkbTransitionEffect;



class hkbGenerator : public hkReferencedObject
{
    // Inherited node and generator data is not used by state capture.
    hkUint8 m_generatorData[0x78];
};

class hkbStateMachine : public hkbGenerator
{
public:
    struct TransitionInfoReference
    {
        hkInt16 m_fromStateIndex;
        hkInt16 m_transitionIndex;
        hkInt16 m_stateMachineId;
    };

    struct ActiveTransitionInfo
    {
        ~ActiveTransitionInfo();

        hkbTransitionEffect* m_transitionEffect;
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_fromStateId;
        int m_toStateId;
        hkBool m_isReturnToPreviousState;
    };

    struct ProspectiveTransitionInfo
    {
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_toStateId;
    };

    struct DelayedTransitionInfo
    {
        ProspectiveTransitionInfo m_delayedTransition;
        hkReal m_timeDelayed;
        hkBool m_isDelayedTransitionReturnToPreviousState;
        hkBool m_wasInAbutRangeLastFrame;
    };

    virtual ~hkbStateMachine();
    virtual void getInternalState(hkReferencedObject& stateOut) const;

private:
    class StateInfo;
    class TransitionInfoArray;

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
    hkPointerMap<int, int>* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    hkReal m_timeInState;
    hkReal m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
    hkUint16 m_sCurrentStateIndexAndEntered;
};

class hkbStateMachineInternalState : public hkReferencedObject
{
public:
    virtual ~hkbStateMachineInternalState();

    hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<hkbStateMachine::DelayedTransitionInfo> m_delayedTransitions;
    hkReal m_timeInState;
    hkReal m_lastLocalTime;
    int m_currentStateId;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
};

static_assert(sizeof(hkbStateMachine::ActiveTransitionInfo) == 0x28, "Active transition layout");
static_assert(sizeof(hkbStateMachine::DelayedTransitionInfo) == 0x18, "Delayed transition layout");
static_assert(sizeof(hkbStateMachine) == 0x148, "State machine layout");
static_assert(sizeof(hkbStateMachineInternalState) == 0x68, "Internal state layout");

// src: shared Havok behavior symbol
void hkbStateMachine::getInternalState(hkReferencedObject& internalStateOut) const
{
    hkbStateMachineInternalState& state = static_cast<hkbStateMachineInternalState&>(internalStateOut);
    state.m_activeTransitions = m_activeTransitions;
    state.m_transitionFlags = m_transitionFlags;
    state.m_wildcardTransitionFlags = m_wildcardTransitionFlags;
    state.m_delayedTransitions = m_delayedTransitions;
    state.m_timeInState = m_timeInState;
    state.m_lastLocalTime = m_lastLocalTime;
    state.m_currentStateId = m_currentStateId;
    state.m_previousStateId = m_previousStateId;
    state.m_nextStartStateIndexOverride = m_nextStartStateIndexOverride;
    state.m_stateOrTransitionChanged = m_stateOrTransitionChanged;
    state.m_echoNextUpdate = m_echoNextUpdate;
    state.m_hasEventlessWildcardTransitions = m_hasEventlessWildcardTransitions;
}
}   // namespace ns_hkbStateMachine_getInternalState

// @f4 0x1419a3920  Havok/behavior/behavior/statemachine/hkbStateMachineInternalState.cpp:41
namespace ns_hkbStateMachine_setInternalState {
class hkbNodeInternalStateInfo;
class hkbTransitionEffect;

class hkbStateMachine : public hkReferencedObject
{
public:
    struct TransitionInfoReference
    {
        hkInt16 m_fromStateIndex;
        hkInt16 m_transitionIndex;
        hkInt16 m_stateMachineId;
    };

    struct ActiveTransitionInfo
    {
        ~ActiveTransitionInfo();

        hkbTransitionEffect* m_transitionEffect;
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_fromStateId;
        int m_toStateId;
        hkBool m_isReturnToPreviousState;
    };

    struct ProspectiveTransitionInfo
    {
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_toStateId;
    };

    struct DelayedTransitionInfo
    {
        ProspectiveTransitionInfo m_delayedTransition;
        hkReal m_timeDelayed;
        hkBool m_isDelayedTransitionReturnToPreviousState;
        hkBool m_wasInAbutRangeLastFrame;
    };

    virtual void setInternalState(const hkReferencedObject& internalState);

private:
    void setCurrentStateID(int stateId);

    // The generator and state-machine configuration precede the runtime state.
    hkUint8 m_generatorAndConfiguration[0xe0];
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    hkReal m_timeInState;
    hkReal m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
};

class hkbStateMachineInternalState : public hkReferencedObject
{
public:
    hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<hkbStateMachine::DelayedTransitionInfo> m_delayedTransitions;
    hkReal m_timeInState;
    hkReal m_lastLocalTime;
    int m_currentStateId;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
};

static_assert(sizeof(hkbStateMachine::ActiveTransitionInfo) == 0x28, "Active transition layout");
static_assert(sizeof(hkbStateMachine::DelayedTransitionInfo) == 0x18, "Delayed transition layout");

// src: PC_PDB_2019 0x1419a3920
void hkbStateMachine::setInternalState(const hkReferencedObject& internalStateIn)
{
    const hkbStateMachineInternalState& state = static_cast<const hkbStateMachineInternalState&>(internalStateIn);
    m_activeTransitions = state.m_activeTransitions;
    m_transitionFlags = state.m_transitionFlags;
    m_wildcardTransitionFlags = state.m_wildcardTransitionFlags;
    m_delayedTransitions = state.m_delayedTransitions;
    m_timeInState = state.m_timeInState;
    m_lastLocalTime = state.m_lastLocalTime;
    setCurrentStateID(state.m_currentStateId);
    m_previousStateId = state.m_previousStateId;
    m_nextStartStateIndexOverride = state.m_nextStartStateIndexOverride;
    m_stateOrTransitionChanged = state.m_stateOrTransitionChanged;
    m_echoNextUpdate = state.m_echoNextUpdate;
    m_hasEventlessWildcardTransitions = state.m_hasEventlessWildcardTransitions;
}
}   // namespace ns_hkbStateMachine_setInternalState

// @f4 0x1419a3f30  Havok/behavior/behavior/statemachine/hkbStateMachineInternalState.h:24
namespace ns_hkbStateMachineInternalState_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbStateMachineInternalState_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbStateMachineInternalState_operator_new

// @f4 0x1419a3f60  Havok/behavior/behavior/statemachine/hkbStateMachineInternalState.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbStateMachineInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1419a3fb0  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_operator_assign {
// src: placeholder name hkArray_unsigned_char_hkContainerHeapAllocator_operator_assign (the real member is an hkArray<char> assignment; shape from local disassembly)
struct hkMemoryAllocator {
    virtual void v0(); virtual void blockAlloc(); virtual void blockFree();
    virtual void *bufAlloc(int &numBytesInOut);
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocator { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
struct hkArrayStub {
    char *data; int size; int capacityAndFlags;
    hkArrayStub &hkArray_unsigned_char_hkContainerHeapAllocator_operator_assign(const hkArrayStub &other);
};
hkArrayStub &hkArrayStub::hkArray_unsigned_char_hkContainerHeapAllocator_operator_assign(const hkArrayStub &a)
{
    if ((capacityAndFlags & 0x3fffffff) < a.size) {
        if (capacityAndFlags >= 0)
            static_cast<hkMemoryAllocator &>(hkContainerHeapAllocator_s_alloc).bufFree(data, capacityAndFlags & 0x3fffffff);
        int bytes = a.size;
        data = (char *)static_cast<hkMemoryAllocator &>(hkContainerHeapAllocator_s_alloc).bufAlloc(bytes);
        capacityAndFlags = bytes;
    }
    int n = a.size;
    size = n;
    char *dst = data;
    const char *src = a.data;
    for (int i = 0; i < n; i++)
        dst[i] = src[i];
    return *this;
}
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_operator_assign

// @f4 0x1419a4050  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_operator_assign_ActiveTransitionInfo {
class hkbStateMachine {
public:
  struct ActiveTransitionInfo {
    ~ActiveTransitionInfo();
    void *m_transitionEffect;
    void *m_transitionEffectInternalStateInfo;
    void *m_transitionInfoReference;
    void *m_transitionInfoReferenceForTE;
    int m_fromStateId;
    int m_toStateId;
  };
};

// src: PC_PDB_2019 0x1419a4050
hkArray<hkbStateMachine::ActiveTransitionInfo> &
copyActiveTransitionInfos(hkArray<hkbStateMachine::ActiveTransitionInfo> &dst,
                          const hkArray<hkbStateMachine::ActiveTransitionInfo> &a) {
  dst = a;
  return dst;
}
}   // namespace ns_hkArray_operator_assign_ActiveTransitionInfo

// @f4 0x1419a41c0  Havok/common/base/container/array/hkarray.inl:583
#pragma push_macro("s_alloc")
namespace ns_hkArray_operator_assign_DelayedTransitionInfo {
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc

namespace hkbStateMachine { struct DelayedTransitionInfo { unsigned int m_data[6]; }; }

typedef hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator> Arr;

// src: PC_PDB_2019 0x1419a41c0
Arr& hkArray_operator_assign_hkbStateMachine(Arr* self, Arr const& a)
{
	*self = a;
	return *self;
}
}   // namespace ns_hkArray_operator_assign_DelayedTransitionInfo
#pragma pop_macro("s_alloc")

// @f4 0x1419a42e0
namespace ns_hkbStateMachineInternalState_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbStateMachineInternalState_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbStateMachineInternalState_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x68 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbStateMachineInternalState_scalar_deleting_dtor

// @f4 0x1419a4410  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_unsigned_char_copyFromArray {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}


struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x1419a4410
template <>
hkArrayBase<unsigned char>& hkArrayBase<unsigned char>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>)
{
    if (getCapacity() < a.m_size)
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<unsigned char>(m_data, getCapacity());
        int n = a.m_size;
        m_data = alloc._bufAlloc<unsigned char>(n);
        m_capacityAndFlags = n;
    }
    m_size = a.m_size;
    hkArrayUtil::copy<unsigned char>(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace ns_hkArrayBase_unsigned_char_copyFromArray

// @f4 0x1419a44b0  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_copyFromArray {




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

class hkbStateMachine {
public:
    struct ActiveTransitionInfo {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        ~ActiveTransitionInfo();
    };
};

// src: PC_PDB_2019 0x1419a44b0
template <>
hkArrayBase<hkbStateMachine::ActiveTransitionInfo>&
hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::copyFromArray(
    hkMemoryAllocator& alloc,
    const hkArrayBase<hkbStateMachine::ActiveTransitionInfo>& a,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = a.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(alloc, this, nextCap, sizeof(hkbStateMachine::ActiveTransitionInfo));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, a.m_data, common);
    construct(m_data + common, a.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_copyFromArray

// @f4 0x1419a4610  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkbStateMachine_DelayedTransitionInfo_copyFromArray {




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

class hkbStateMachine {
public:
    struct DelayedTransitionInfo {
        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        uint32_t unk0c;
        uint32_t unk10;
        uint32_t unk14;
    };
};

// src: PC_PDB_2019 0x1419a4610
template <>
hkArrayBase<hkbStateMachine::DelayedTransitionInfo>&
hkArrayBase<hkbStateMachine::DelayedTransitionInfo>::copyFromArray(
    hkMemoryAllocator& alloc,
    const hkArrayBase<hkbStateMachine::DelayedTransitionInfo>& a,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = a.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(alloc, this, nextCap, sizeof(hkbStateMachine::DelayedTransitionInfo));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, a.m_data, common);
    construct(m_data + common, a.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_DelayedTransitionInfo_copyFromArray
