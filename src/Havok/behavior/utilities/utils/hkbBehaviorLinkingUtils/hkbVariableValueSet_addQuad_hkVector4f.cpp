#include "hkPlanarPrelude.h"
#include "shared/hkbVariableValue.h"

namespace hkTrait { template<> struct IsPodType<hkbVariableValue> : public TypeIsPod {}; }

class hkbVariableValueSet : public hkReferencedObject {
public:
    hkArray<hkbVariableValue> m_wordVariableValues;
    hkArray<hkVector4f> m_quadVariableValues;
    hkArray<hkRefVariant> m_variantVariableValues;

    template <typename T> int addQuad(const T &value);
};

// src: PC_PDB_2019 0x1418b56a0
template <>
int hkbVariableValueSet::addQuad<hkVector4f>(const hkVector4f &value) {
    int quadIndex = m_quadVariableValues.getSize();
    hkbVariableValue v;
    v.m_value = quadIndex;
    int index = m_wordVariableValues.getSize();
    m_wordVariableValues.pushBack(v);
    m_quadVariableValues.setSize(quadIndex + 1);
    hkVector4f &q = m_quadVariableValues[quadIndex];
    q = value;
    return index;
}
