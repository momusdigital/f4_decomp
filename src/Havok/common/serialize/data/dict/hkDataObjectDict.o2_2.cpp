// Functions of Havok/common/serialize/data/dict/hkDataObjectDict in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <new>

// @f4 0x1417d1ea0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1459
namespace ns_VariableIntArrayImplementation_asInt64 {
struct VariableIntArrayImplementation {
    char unk00[0x18];
    int m_arrayType;           // 18
    int unk1c;          // 1c
    int* m_int32Array_m_data;         // 20
    void* unk28;        // 28
    long long* m_int64Array_m_data;   // 30
};

// src: reasoned; element i of the 32-bit table (kind 0, widened) or the 64-bit table (kind 1), else 0. Name unknown.
long long VariableIntArrayImplementation_asInt64(const VariableIntArrayImplementation* view, int index)
{
    switch (view->m_arrayType) {
    case 0:
        return view->m_int32Array_m_data[index];
    case 1:
        return view->m_int64Array_m_data[index];
    }
    return 0;
}
}   // namespace ns_VariableIntArrayImplementation_asInt64

// @f4 0x1417d1f50  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1443
namespace ns_VariableIntArrayImplementation_asInt {
struct VariableIntArrayImplementation {
    char unk00[0x18];
    int m_arrayType;           // 18
    int unk1c;          // 1c
    int* m_int32Array_m_data;         // 20
    void* unk28;        // 28
    long long* m_int64Array_m_data;   // 30
};

// src: reasoned; element i as 32 bits from the 32-bit table (kind 0) or the 64-bit table (kind 1), else 0. Name unknown.
int VariableIntArrayImplementation_asInt(const VariableIntArrayImplementation* view, int index)
{
    switch (view->m_arrayType) {
    case 0:
        return view->m_int32Array_m_data[index];
    case 1:
        return (int)view->m_int64Array_m_data[index];
    }
    return 0;
}
}   // namespace ns_VariableIntArrayImplementation_asInt
