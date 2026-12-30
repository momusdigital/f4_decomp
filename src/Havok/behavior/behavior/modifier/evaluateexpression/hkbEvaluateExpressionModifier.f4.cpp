// Functions of Havok/behavior/behavior/modifier/evaluateexpression/hkbEvaluateExpressionModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "havok_base.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "hkbContext.h"
#include "types/hkbCompiledExpressionSet.h"

// @f4 0x141ed07f0  Havok/behavior/behavior/modifier/evaluateexpression/hkbEvaluateExpressionModifier.cpp:28
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbExpressionDataArray_ctor {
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
class hkbNode : public hkbBindable {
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
// One expression and where its result goes.  src: PC_PDB_2019 (struct name)
struct hkbExpressionData {
    enum ExpressionEventMode {
        EVENT_MODE_SEND_ONCE = 0,
        EVENT_MODE_SEND_ON_TRUE = 1,
        EVENT_MODE_SEND_ON_FALSE_TO_TRUE = 2,
        EVENT_MODE_SEND_EVERY_FRAME_ONCE_TRUE = 3
    };
    HK_FORCE_INLINE hkbExpressionData(const hkbExpressionData& data) :
        m_expression(data.m_expression), m_assignmentVariableIndex(data.m_assignmentVariableIndex),
        m_assignmentEventIndex(data.m_assignmentEventIndex), m_eventMode(data.m_eventMode),
        m_raisedEvent(data.m_raisedEvent), m_wasTrueInPreviousFrame(data.m_wasTrueInPreviousFrame)
    {
    }
    HK_FORCE_INLINE hkbExpressionData& operator=(const hkbExpressionData& data)
    {
        m_expression = data.m_expression;
        m_assignmentVariableIndex = data.m_assignmentVariableIndex;
        m_assignmentEventIndex = data.m_assignmentEventIndex;
        m_eventMode = data.m_eventMode;
        m_raisedEvent = data.m_raisedEvent;
        m_wasTrueInPreviousFrame = data.m_wasTrueInPreviousFrame;
        return *this;
    }
    hkStringPtr m_expression;                                 // +00
    int m_assignmentVariableIndex;                            // +08
    int m_assignmentEventIndex;                               // +0C
    hkEnum<ExpressionEventMode, signed char> m_eventMode;     // +10
    hkBool m_raisedEvent;                                     // +11
    hkBool m_wasTrueInPreviousFrame;                          // +12
};

// The expressions of an expression modifier.  src: PC_PDB_2019 (class name)
class hkbExpressionDataArray : public hkReferencedObject {
public:
    // src: PC_PDB_2019 0x141ed07f0
    hkbExpressionDataArray(const hkbExpressionDataArray& that);

    hkArray<hkbExpressionData, hkContainerHeapAllocator> m_expressionsData;  // +10
};

// src: PC_PDB_2019 0x141ed07f0
hkbExpressionDataArray::hkbExpressionDataArray(const hkbExpressionDataArray& that) : hkReferencedObject(that)
{
    m_expressionsData = that.m_expressionsData;
}
}   // namespace ns_hkbExpressionDataArray_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ed0a90  Havok/behavior/behavior/modifier/evaluateexpression/hkbEvaluateExpressionModifier.cpp:44
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbEvaluateExpressionModifier_ctor_2 {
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
class hkbNode : public hkbBindable {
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
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    hkbGeneratorSyncInfo* m_syncInfo;                           // +78
    uint64_t pad80;
};
// The expressions of an expression modifier.  src: PC_PDB_2019 (class name)
class hkbExpressionDataArray : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    hkbExpressionDataArray(const hkbExpressionDataArray& that);
    uint8_t pad10[0x10];
};

// Evaluates expressions and writes the results to variables or events.  src: PC_PDB_2019 (class name, field names and types of 0x141ed0a90)
class hkbEvaluateExpressionModifier : public hkbModifier {
public:
    // The state of one expression.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct InternalExpressionData {
        uint8_t pad00[2];
    };

    // src: PC_PDB_2019 0x141ed0a90
    hkbEvaluateExpressionModifier(const hkbEvaluateExpressionModifier& evaluateExpressionMod);

    hkRefPtr<hkbExpressionDataArray> m_expressions;                                  // +58
    hkRefPtr<hkbCompiledExpressionSet> m_compiledExpressionSet;                      // +60
    hkArray<InternalExpressionData, hkContainerHeapAllocator> m_internalExpressionsData;  // +68
};

// Copies the evaluateExpressionModifier with its own copy of the expressions.  src: PC_PDB_2019 0x141ed0a90
hkbEvaluateExpressionModifier::hkbEvaluateExpressionModifier(const hkbEvaluateExpressionModifier& evaluateExpressionMod) :
    hkbModifier(evaluateExpressionMod), m_compiledExpressionSet(evaluateExpressionMod.m_compiledExpressionSet)
{
    // The game sets the second bit of the node's user data here.  src: reasoned
    m_userData |= 2;
    m_expressions.setAndDontIncrementRefCount(new hkbExpressionDataArray(*evaluateExpressionMod.m_expressions));
}
}   // namespace ns_hkbEvaluateExpressionModifier_ctor_2
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ed12d0  Havok/behavior/behavior/modifier/evaluateexpression/hkbEvaluateExpressionModifier.cpp:300
namespace ns_hkbEvaluateExpressionModifier_isValid {
// Havok Behavior: checks that every expression of an evaluate-expression modifier compiles.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;







// src: Havok (namespace name)
namespace hkString {
    // src: PC_PDB_2019 0x141654810
    int sprintf(char* buf, const char* fmt, ...);
}



template <class V, class Allocator>
class hkStringMap;

class hkbCharacter;

// src: Havok (class name)
class hkbCompiledExpressionSet : public hkReferencedObject {
public:
    // src: Havok (class name)
    struct Token {
        float m_data;      // src: Havok
        int8_t m_type;     // src: Havok
        int8_t m_operator; // src: Havok
        uint16_t unk06;
    };

    // src: PC_PDB_2019 0x141a62df0
    hkbCompiledExpressionSet();

    // src: PC_PDB_2019 0x141a62e30
    bool addExpression(const char* expression, hkStringMap<int, hkContainerHeapAllocator>* variableIndices,
                       hkStringMap<int, hkContainerHeapAllocator>* eventIndices, hkStringBuf& errorString);

    hkArray<Token> m_rpn;                  // src: Havok
    hkArray<int> m_expressionToRpnIndex;   // src: Havok
    int8_t m_numExpressions;               // src: Havok
};

// src: Havok (class name)
struct hkbExpressionData {
    hkStringPtr m_expression;         // src: Havok
    int m_assignmentVariableIndex;    // src: Havok
    int m_assignmentEventIndex;       // src: Havok
    uint64_t unk10;
};

// src: Havok (class name)
class hkbExpressionDataArray : public hkReferencedObject {
public:
    hkArray<hkbExpressionData> m_expressionsData;  // src: Havok
};

// src: Havok (class name)
class hkbEvaluateExpressionModifier {
public:
    // src: PC_PDB_2019 0x141ed12d0
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

private:
    // src: PC_PDB_2019 0x141ed17c0
    static bool parseLHS(hkStringBuf& expression, hkStringBuf& errorString, int& eventIndex, int& variableIndex,
                         const hkbContext* context, const hkStringMap<int, hkContainerHeapAllocator>* variableIndices);

    uint64_t unk08;
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    hkbExpressionDataArray* m_expressions;  // src: Havok
};

extern const char str_Evaluating_Expression_at_index_d[];

// src: PC_PDB_2019 0x141ed12d0
bool hkbEvaluateExpressionModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    if (m_expressions && m_expressions->m_expressionsData.getSize() != 0) {
        hkStringBuf errorStringForAllExpressions;
        bool valid = true;
        hkbCompiledExpressionSet compiledExpressionSet;
        for (int i = 0; i < m_expressions->m_expressionsData.getSize(); i++) {
            char temp[100];
            hkString::sprintf(temp, str_Evaluating_Expression_at_index_d, i);
            hkStringBuf errorStringForEachExpression;
            errorStringForEachExpression += temp;
            hkStringBuf expression(m_expressions->m_expressionsData[i].m_expression);
            hkbExpressionData& data = m_expressions->m_expressionsData[i];
            bool ok = parseLHS(expression, errorStringForEachExpression, data.m_assignmentEventIndex, data.m_assignmentVariableIndex, 0, 0);
            ok &= compiledExpressionSet.addExpression(expression.cString(), 0, 0, errorStringForEachExpression);
            if (!ok) {
                errorStringForAllExpressions += errorStringForEachExpression.cString();
                valid = false;
            }
        }
        if (!valid) {
            errorString = errorStringForAllExpressions.cString();
        }
        return valid;
    }
    return true;
}

}   // namespace ns_hkbEvaluateExpressionModifier_isValid

// @f4 0x141ed1e20  Havok/common/base/container/array/hkArrayUtil.inl:52
namespace ns_hkArrayUtil_constructWithArray_hkbExpressionData {
typedef signed char hkBool;


struct hkbExpressionData
{
    hkStringPtr m_expression;
    int m_assignmentVariableIndex;
    int m_assignmentEventIndex;
    signed char m_eventMode;
    hkBool m_raisedEvent;
    hkBool m_wasTrueInPreviousFrame;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141ed1e20
template <>
void hkArrayUtil::constructWithArray<hkbExpressionData>(
    hkbExpressionData* t, int n, const hkbExpressionData* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkbExpressionData(tcopy[i]);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkbExpressionData

// @f4 0x141ed23a0  Havok/common/base/container/array/hkarray.inl:583
#pragma push_macro("s_alloc")
namespace ns_hkArray_hkbExpressionData_hkContainerHeapAllocator_operator_assign {
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc

struct hkbExpressionData
{
	hkStringPtr m_expression;
	int m_i0;
	int m_i1;
	char m_eventMode_m_storage;
	char m_raisedEvent_m_bool;
	char m_wasTrueInPreviousFrame_m_bool;
};

// src: PC_PDB_2019 0x141ed23a0
hkArray<hkbExpressionData,hkContainerHeapAllocator>& hkArray_hkbExpressionData_hkContainerHeapAllocator_operator_assign(hkArray<hkbExpressionData,hkContainerHeapAllocator>* self, hkArray<hkbExpressionData,hkContainerHeapAllocator> const* a)
{
	*self = *a;
	return *self;
}
}   // namespace ns_hkArray_hkbExpressionData_hkContainerHeapAllocator_operator_assign
#pragma pop_macro("s_alloc")

// @f4 0x141ed27c0  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkbExpressionData_copyFromArray {

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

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

struct hkbExpressionData {
    hkStringPtr m_expression;
    int32_t m_assignmentVariableIndex;
    int32_t m_assignmentEventIndex;
    uint8_t m_eventMode;
    uint8_t m_raisedEvent;
    uint8_t m_wasTrueInPreviousFrame;
};

// src: PC_PDB_2019 0x141ed27c0
template <>
hkArrayBase<hkbExpressionData>&
hkArrayBase<hkbExpressionData>::copyFromArray(
    hkMemoryAllocator& alloc,
    const hkArrayBase<hkbExpressionData>& a,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = a.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(alloc, this, nextCap, sizeof(hkbExpressionData));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, a.m_data, common);
    construct(m_data + common, a.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkbExpressionData_copyFromArray
