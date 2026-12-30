// Functions of Havok/behavior/behavior/generator/blender/hkbBlenderGeneratorUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418d1390  Havok/common/base/container/array/hkarray.inl:20
namespace ns_hkArrayBase_hkbBlenderGenerator_ChildInternalState_operator_index {
// src: PC_PDB_2019 0x1418d1390


class hkbBlenderGenerator
{
public:
    struct ChildInternalState
    {
        hkBool m_isActive;
        hkBool m_syncNextFrame;
    };
};

template <typename T>
class hkArrayBase
{
public:
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template class hkArrayBase<hkbBlenderGenerator::ChildInternalState>;
}   // namespace ns_hkArrayBase_hkbBlenderGenerator_ChildInternalState_operator_index
