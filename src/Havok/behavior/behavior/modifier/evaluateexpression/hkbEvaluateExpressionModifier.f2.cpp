// Functions of Havok/behavior/behavior/modifier/evaluateexpression/hkbEvaluateExpressionModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "types/hkbRoleAttribute.h"

// @f4 0x141ed1ac0  Havok/behavior/behavior/modifier/evaluateexpression/hkbEvaluateExpressionModifier.cpp:392
// src: PC_PDB_2019 0x141ed1ac0

namespace hkMath
{
    template <typename T1, typename T2, typename T3>
    __forceinline static T1 clamp(T1 x, T2 mi, T3 ma)
    {
        if (x < (T1)mi) return (T1)mi;
        if (x > (T1)ma) return (T1)ma;
        return x;
    }

    template <>
    __forceinline float clamp<float, float, float>(float x, float mi, float ma)
    {
        const __m128 lo = _mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&mi));
        const __m128 hi = _mm_min_ss(lo, _mm_load_ss(&ma));
        return _mm_cvtss_f32(hi);
    }
}

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    bool isEmpty() const { return m_size == 0; }
};


class hkbVariableInfo
{
public:
    enum VariableType
    {
        VARIABLE_TYPE_INVALID = -1,
        VARIABLE_TYPE_BOOL,
        VARIABLE_TYPE_INT8,
        VARIABLE_TYPE_INT16,
        VARIABLE_TYPE_INT32,
        VARIABLE_TYPE_REAL,
        VARIABLE_TYPE_POINTER,
        VARIABLE_TYPE_VECTOR3,
        VARIABLE_TYPE_VECTOR4,
        VARIABLE_TYPE_QUATERNION,
    };

    hkbRoleAttribute m_role;
    signed char m_type;
    char m_padding;
};

class hkbVariableValue
{
public:
    int m_value;

    template <typename T>
    __forceinline T get() const
    {
        return (T)m_value;
    }

    template <typename T>
    __forceinline void set(T value)
    {
        m_value = (int)value;
    }
};

template <>
__forceinline float hkbVariableValue::get<float>() const
{
    union
    {
        float r;
        int i;
    } u;
    u.i = m_value;
    return u.r;
}

template <>
__forceinline void hkbVariableValue::set<float>(float value)
{
    union
    {
        float r;
        int i;
    } u;
    u.r = value;
    m_value = u.i;
}

struct hkbVariableBounds
{
    hkbVariableValue m_min;
    hkbVariableValue m_max;
};

class hkbVariableValueSet
{
public:
    void* m_vtable;
    uint32_t m_memSizeAndRefCount;
    uint32_t m_pad;
    hkArray<hkbVariableValue> m_wordVariableValues;
};

class hkbBehaviorGraphData
{
public:
    void* m_vtable;
    uint32_t m_memSizeAndRefCount;
    uint32_t m_pad;
    hkArray<float> m_attributeDefaults;
    hkArray<hkbVariableInfo> m_variableInfos;
    hkArray<hkbVariableInfo> m_characterPropertyInfos;
    hkArray<void*> m_eventInfos;
    hkArray<hkbVariableBounds> m_variableBounds;
};

class hkbBehaviorGraph;

class hkbCharacter
{
public:
    char m_pad[0x80];
    hkbBehaviorGraph* m_behaviorGraph;

    __forceinline hkbBehaviorGraph* getBehavior() const
    {
        return m_behaviorGraph;
    }
};

class hkbBehaviorGraph
{
public:
    char m_pad0[0xc8];
    hkbBehaviorGraphData* m_data;
    char m_pad1[0x40];
    hkbVariableValueSet* m_variableValueSet;
    char m_pad2[0x60];
    hkArray<int> m_internalToRootVariableIdMap;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;

    __forceinline hkbBehaviorGraph* getRootBehavior() const
    {
        return m_rootBehavior != 0 ? m_rootBehavior : m_character->getBehavior();
    }
};

class hkbEvaluateExpressionModifier
{
private:
    template <typename VariableType>
    __forceinline static void copyResultToVariable(float variableValue, int rootVariableIndex, hkbBehaviorGraph& rootBehavior)
    {
        VariableType val = static_cast<VariableType>(variableValue);
        if (!rootBehavior.m_data->m_variableBounds.isEmpty())
        {
            const hkbVariableBounds& bounds = rootBehavior.m_data->m_variableBounds.m_data[rootVariableIndex];
            val = hkMath::clamp(val, bounds.m_min.get<VariableType>(), bounds.m_max.get<VariableType>());
        }
        rootBehavior.m_variableValueSet->m_wordVariableValues.m_data[rootVariableIndex].set<VariableType>(val);
    }

    static void setVariableValue(int variableIndex, const hkbContext& context, float variableValue);
};

template <>
__forceinline void hkbEvaluateExpressionModifier::copyResultToVariable<bool>(float variableValue, int rootVariableIndex, hkbBehaviorGraph& rootBehavior)
{
    bool val = (variableValue != 0.0f);
    rootBehavior.m_variableValueSet->m_wordVariableValues.m_data[rootVariableIndex].set<bool>(val);
}

void hkbEvaluateExpressionModifier::setVariableValue(int variableIndex, const hkbContext& context, float variableValue)
{
    hkbBehaviorGraph* rootBehavior = context.m_rootBehavior;
    hkbBehaviorGraph* behavior = context.m_behavior;

    if (!rootBehavior)
    {
        rootBehavior = context.m_character->getBehavior();
    }

    int rootVariableIndex = behavior->m_internalToRootVariableIdMap.m_data[variableIndex];
    hkbVariableInfo::VariableType variableType = (hkbVariableInfo::VariableType)behavior->m_data->m_variableInfos.m_data[variableIndex].m_type;

    switch (variableType)
    {
    case hkbVariableInfo::VARIABLE_TYPE_BOOL:
        copyResultToVariable<bool>(variableValue, rootVariableIndex, *rootBehavior);
        break;
    case hkbVariableInfo::VARIABLE_TYPE_INT8:
        copyResultToVariable<signed char>(variableValue, rootVariableIndex, *rootBehavior);
        break;
    case hkbVariableInfo::VARIABLE_TYPE_INT16:
        copyResultToVariable<short>(variableValue, rootVariableIndex, *rootBehavior);
        break;
    case hkbVariableInfo::VARIABLE_TYPE_INT32:
        copyResultToVariable<int>(variableValue, rootVariableIndex, *rootBehavior);
        break;
    case hkbVariableInfo::VARIABLE_TYPE_REAL:
        copyResultToVariable<float>(variableValue, rootVariableIndex, *rootBehavior);
        break;
    default:
        break;
    }
}
