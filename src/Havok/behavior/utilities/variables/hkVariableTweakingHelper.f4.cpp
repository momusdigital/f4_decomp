// Functions of Havok/behavior/utilities/variables/hkVariableTweakingHelper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f553f0  Havok/behavior/utilities/variables/hkVariableTweakingHelper.cpp:127
namespace ns_hkVariableTweakingHelper_dtor {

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

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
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

struct hkTweakEntry16 {
    hkStringPtr m_name;
    uint64_t unk08;
};

struct hkTweakEntry32 {
    hkStringPtr m_name;
    uint8_t unk08[0x18];
};

class hkVariableTweakingHelper {
public:
    ~hkVariableTweakingHelper();

    hkObjArray<hkTweakEntry16> m_boolVars;
    hkObjArray<hkTweakEntry16> m_intVars;
    hkObjArray<hkTweakEntry16> m_realVars;
    hkObjArray<hkTweakEntry32> m_vecVars;
    hkReferencedObject* m_tweaker;
    hkPodArray<uint32_t> m_boolActions;
    hkPodArray<uint32_t> m_intActions;
    hkPodArray<uint32_t> m_realActions;
    hkPodArray<uint32_t> m_vecActions;
};

// src: PC_PDB_2019 0x141f553f0
hkVariableTweakingHelper::~hkVariableTweakingHelper() {
    m_tweaker->removeReference();
}
}   // namespace ns_hkVariableTweakingHelper_dtor

// @f4 0x141f55bf0  Havok/common/base/container/array/hkArrayUtil.inl:33
namespace ns_hkArrayUtil_constructWithCopy_hkVariableTweakingHelper_BoolVariableInfo {


class hkVariableTweakingHelper
{
public:
    struct IntVariableInfo
    {
        hkStringPtr m_name;
        int m_value;
        hkBool m_tweakOn;
    };

    struct RealVariableInfo
    {
        hkStringPtr m_name;
        float m_value;
        hkBool m_tweakOn;
    };

    struct BoolVariableInfo
    {
        hkStringPtr m_name;
        hkBool m_value;
        hkBool m_tweakOn;
    };

    struct Vector4VariableInfo
    {
        hkStringPtr m_name;
        float m_x;
        float m_y;
        float m_z;
        float m_w;
        hkBool m_tweakOn;
    };
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Type>
    static void destruct(Type* elements, int count, hkTrait::TraitBool<0>);

    template <class Type>
    static void constructWithCopy(Type* elements, int count, const Type& value, hkTrait::TraitBool<0>);
};


// src: PC_PDB_2019 0x141f55bf0
template <>
void hkArrayUtil::constructWithCopy<hkVariableTweakingHelper::BoolVariableInfo>(
    hkVariableTweakingHelper::BoolVariableInfo* elements, int count, const hkVariableTweakingHelper::BoolVariableInfo& value, hkTrait::TraitBool<0>)
{
    for (int index = 0; index < count; ++index)
        new (elements + index) hkVariableTweakingHelper::BoolVariableInfo(value);
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkVariableTweakingHelper_BoolVariableInfo

// @f4 0x141f55c50  Havok/common/base/container/array/hkArrayUtil.inl:33
namespace ns_hkArrayUtil_constructWithCopy_hkVariableTweakingHelper_IntVariableInfo {


class hkVariableTweakingHelper
{
public:
    struct IntVariableInfo
    {
        hkStringPtr m_name;
        int m_value;
        hkBool m_tweakOn;
    };

    struct RealVariableInfo
    {
        hkStringPtr m_name;
        float m_value;
        hkBool m_tweakOn;
    };
};
namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Type>
    static void destruct(Type* elements, int count, hkTrait::TraitBool<0>);

    template <class Type>
    static void constructWithCopy(Type* elements, int count, const Type& value, hkTrait::TraitBool<0>);
};


// src: PC_PDB_2019 0x141f55c50
template <>
void hkArrayUtil::constructWithCopy<hkVariableTweakingHelper::IntVariableInfo>(
    hkVariableTweakingHelper::IntVariableInfo* elements, int count, const hkVariableTweakingHelper::IntVariableInfo& value, hkTrait::TraitBool<0>)
{
    for (int index = 0; index < count; ++index)
        new (elements + index) hkVariableTweakingHelper::IntVariableInfo(value);
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkVariableTweakingHelper_IntVariableInfo

// @f4 0x141f55cb0  Havok/common/base/container/array/hkArrayUtil.inl:33
namespace ns_hkArrayUtil_constructWithCopy_hkVariableTweakingHelper_RealVariableInfo {


class hkVariableTweakingHelper
{
public:
    struct IntVariableInfo
    {
        hkStringPtr m_name;
        int m_value;
        hkBool m_tweakOn;
    };

    struct RealVariableInfo
    {
        hkStringPtr m_name;
        float m_value;
        hkBool m_tweakOn;
    };
};
namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Type>
    static void destruct(Type* elements, int count, hkTrait::TraitBool<0>);

    template <class Type>
    static void constructWithCopy(Type* elements, int count, const Type& value, hkTrait::TraitBool<0>);
};


// src: PC_PDB_2019 0x141f55cb0
template <>
void hkArrayUtil::constructWithCopy<hkVariableTweakingHelper::RealVariableInfo>(
    hkVariableTweakingHelper::RealVariableInfo* elements, int count, const hkVariableTweakingHelper::RealVariableInfo& value, hkTrait::TraitBool<0>)
{
    for (int index = 0; index < count; ++index)
        new (elements + index) hkVariableTweakingHelper::RealVariableInfo(value);
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkVariableTweakingHelper_RealVariableInfo

// @f4 0x141f55d10  Havok/common/base/container/array/hkArrayUtil.inl:33
namespace ns_hkArrayUtil_constructWithCopy_hkVariableTweakingHelper {


class hkVariableTweakingHelper
{
public:
    struct IntVariableInfo
    {
        hkStringPtr m_name;
        int m_value;
        hkBool m_tweakOn;
    };

    struct RealVariableInfo
    {
        hkStringPtr m_name;
        float m_value;
        hkBool m_tweakOn;
    };

    struct BoolVariableInfo
    {
        hkStringPtr m_name;
        hkBool m_value;
        hkBool m_tweakOn;
    };

    struct Vector4VariableInfo
    {
        hkStringPtr m_name;
        float m_x;
        float m_y;
        float m_z;
        float m_w;
        hkBool m_tweakOn;
    };
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Type>
    static void destruct(Type* elements, int count, hkTrait::TraitBool<0>);

    template <class Type>
    static void constructWithCopy(Type* elements, int count, const Type& value, hkTrait::TraitBool<0>);
};


// src: PC_PDB_2019 0x141f55d10
template <>
void hkArrayUtil::constructWithCopy<hkVariableTweakingHelper::Vector4VariableInfo>(
    hkVariableTweakingHelper::Vector4VariableInfo* elements, int count, const hkVariableTweakingHelper::Vector4VariableInfo& value, hkTrait::TraitBool<0>)
{
    for (int index = 0; index < count; ++index)
        new (elements + index) hkVariableTweakingHelper::Vector4VariableInfo(value);
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkVariableTweakingHelper
