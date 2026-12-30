// Functions of Havok/common/base/classes/reflections/hkMonitorStreamhkMonitorStreamAnalyzerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa93e0
struct StringElem16 {
    hkStringPtr m_str;
    void* m_val;
};

class __declspec(novtable) DerivedWithStringArray : public hkReferencedObject {
public:
    hkArray<StringElem16> m_arr;
    ~DerivedWithStringArray();
};

DerivedWithStringArray::~DerivedWithStringArray() {
}
