// Functions of Havok/behavior/behavior/modifier/evaluateexpression/hkbEvaluateExpressionModifierInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbVariableBindingSet.h"
#include "types/hkbCompiledExpressionSet.h"

// @f4 0x141fcb530  Havok/behavior/behavior/modifier/evaluateexpression/hkbEvaluateExpressionModifierInternalState.cpp:16
namespace ns_hkbEvaluateExpressionModifier_createInternalState {
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
struct hkMemoryRouter {
    char stackAndTemp[0x58];
    hkMemoryAllocator* heap;
};
class hkbEvaluateExpressionModifierInternalState : public hkReferencedObject {
public:
    virtual ~hkbEvaluateExpressionModifierInternalState();
    static void* operator new(size_t size) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        return router->heap->blockAlloc(static_cast<int>(size));
    }
    struct ExpressionArray {
        void* data;
        int size;
        unsigned capacityAndFlags;
        ExpressionArray() : data(0), size(0), capacityAndFlags(0x80000000) {}
    } expressions;
};
class hkbEvaluateExpressionModifier {
public:
    virtual hkReferencedObject* createInternalState();
};
// src: PC_PDB_2019 0x141fcb530
hkReferencedObject* hkbEvaluateExpressionModifier::createInternalState() {
    return new hkbEvaluateExpressionModifierInternalState;
}
}   // namespace ns_hkbEvaluateExpressionModifier_createInternalState

// @f4 0x141fcb590  Havok/behavior/behavior/modifier/evaluateexpression/hkbEvaluateExpressionModifierInternalState.cpp:21
namespace ns_hkbEvaluateExpressionModifier_getInternalState {
struct Elem16 { unsigned short v; };
// stand-in: internal state with one array of 16-bit values
class hkbInternalStateU16 : public hkReferencedObject {
public:
    hkArray<Elem16> m_values;
};
// stand-in: modifier with one array of 16-bit values
class hkbEvaluateExpressionModifier : public hkReferencedObject {
public:
    char pad[0x68 - sizeof(hkReferencedObject)];
    hkArray<Elem16> m_values;
    virtual void getInternalState(hkReferencedObject& internalStateOut) const;
};

// src: PC_PDB_2019 0x141fcb590
void hkbEvaluateExpressionModifier::getInternalState(hkReferencedObject& internalStateOut) const
{
    hkbInternalStateU16& state = static_cast<hkbInternalStateU16&>(internalStateOut);
    state.m_values = m_values;
}
}   // namespace ns_hkbEvaluateExpressionModifier_getInternalState

// @f4 0x141fcb670  Havok/behavior/behavior/modifier/evaluateexpression/hkbEvaluateExpressionModifierInternalState.cpp:28
namespace ns_hkbEvaluateExpressionModifier_setInternalState {
class hkMemoryAllocator;



// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;





class hkbBindable;
class hkbNodeInfo;
class hkbExpressionDataArray;

// src: Havok (hkbBindable)
class hkbBindable : public hkReferencedObject
{
public:
    hkbVariableBindingSet* m_variableBindingSet;   // 10
    hkArray<hkbBindable*> m_cachedBindables;       // 18
    bool m_areBindablesCached;                     // 28
    bool m_hasEnableChanged;                       // 29
};

// src: Havok (hkbNode)
class hkbNode : public hkbBindable
{
public:
    unsigned __int64 m_userData;   // 30
    const char* m_name;            // 38
    short m_id;                    // 40
    char m_cloneState;             // 42
    char m_type;                   // 43
    hkbNodeInfo* m_nodeInfo;       // 48
};

// src: Havok (hkbModifier)
class hkbModifier : public hkbNode
{
public:
    bool m_enable;                 // 50
    bool m_padModifier[3];         // 51
};

// src: Havok (hkbEvaluateExpressionModifier)
class hkbEvaluateExpressionModifier : public hkbModifier
{
public:
    struct InternalExpressionData
    {
        char m_raisedEvent;
        char m_wasTrueInPreviousFrame;
    };

    virtual void setInternalState(const hkReferencedObject& internalStateIn);

    hkbExpressionDataArray* m_expressions;                      // 58
    hkbCompiledExpressionSet* m_compiledExpressionSet;          // 60
    hkArray<InternalExpressionData> m_internalExpressionsData;  // 68
};

// src: Havok (hkbEvaluateExpressionModifierInternalState)
class hkbEvaluateExpressionModifierInternalState : public hkReferencedObject
{
public:
    hkArray<hkbEvaluateExpressionModifier::InternalExpressionData> m_internalExpressionsData;   // 10
};

// src: PC_PDB_2019 0x141fcb670
void hkbEvaluateExpressionModifier::setInternalState(const hkReferencedObject& internalStateIn)
{
    const hkbEvaluateExpressionModifierInternalState& internalState =
        static_cast<const hkbEvaluateExpressionModifierInternalState&>(internalStateIn);

    m_internalExpressionsData = internalState.m_internalExpressionsData;
}
}   // namespace ns_hkbEvaluateExpressionModifier_setInternalState

// @f4 0x141fcb7a0  Havok/behavior/behavior/modifier/evaluateexpression/hkbEvaluateExpressionModifierInternalState.h:24
namespace ns_hkbEvaluateExpressionModifierInternalState_operator_new {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkbEvaluateExpressionModifierInternalState : public hkReferencedObject {
public:
    static void* operator new(size_t nbytes);
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141fcb7a0 (HK_DECLARE_CLASS_ALLOCATOR new)
void* hkbEvaluateExpressionModifierInternalState::operator new(size_t nbytes) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbEvaluateExpressionModifierInternalState_operator_new

// @f4 0x141fcb7d0  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_operator_assign_hkbEvaluateExpressionModifier {
struct hkResult
{
    hkResult() throw() {}
    int m_enum;
};

class hkMemoryAllocator;

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

struct hkbEvaluateExpressionModifier
{
    struct InternalExpressionData
    {
        uint8_t m_raisedEvent;
        uint8_t m_wasTrueInPreviousFrame;
    };
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};


template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141fcb7d0
template <>
hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator>&
hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    typedef hkbEvaluateExpressionModifier::InternalExpressionData T;
    const int n = a.m_size;
    const int common = n > this->m_size ? this->m_size : n;
    this->_reserve(hkContainerHeapAllocator_s_alloc, n);
    const T* src = a.m_data;
    T* dst = this->m_data;
    for (int i = 0; i < common; ++i)
        dst[i] = src[i];
    const T* srcTail = a.m_data + common;
    T* tail = this->m_data + common;
    const int rest = n - common;
    for (int i = 0; i < rest; ++i) {
        T* p = &tail[i];
        if (p)
            *p = srcTail[i];
    }
    this->m_size = n;
    return *this;
}
}   // namespace ns_hkArray_operator_assign_hkbEvaluateExpressionModifier

// @f4 0x141fcb8e0  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_copyFromArray {
// src: PDB 1.10.155

struct hkResult {
    int m_enum;
    hkResult(int e) : m_enum(e) {}
};

struct hkTrait {
    template <bool B> struct TraitBool {};
};


struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

struct hkbEvaluateExpressionModifier {
    struct InternalExpressionData {
        uint16_t v;
    };
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline void _reserve(hkMemoryAllocator& alloc, int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int req = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, req, sizeof(T));
        }
    }
    hkArrayBase<T>& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<false>);
};

template <>
hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>& hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::copyFromArray(
    hkMemoryAllocator& alloc,
    const hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>& a,
    hkTrait::TraitBool<false>)
{
    int newSize = a.m_size;
    int minSize = (newSize > m_size) ? m_size : newSize;
    _reserve(alloc, newSize);
    const hkbEvaluateExpressionModifier::InternalExpressionData* src = a.m_data;
    hkbEvaluateExpressionModifier::InternalExpressionData* dst = m_data;
    for (int i = 0; i < minSize; ++i) {
        dst[i] = src[i];
    }
    const hkbEvaluateExpressionModifier::InternalExpressionData* src2 = a.m_data + minSize;
    hkbEvaluateExpressionModifier::InternalExpressionData* dst2 = m_data + minSize;
    int rem = newSize - minSize;
    for (int i = 0; i < rem; ++i) {
        ::new (dst2 + i) hkbEvaluateExpressionModifier::InternalExpressionData(src2[i]);
    }
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_copyFromArray
