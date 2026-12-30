// Functions of Havok/behavior/behavior/classes/reflections/hkbEvaluateExpressionModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141de1d80  Havok/behavior/behavior/classes/reflections/hkbEvaluateExpressionModifierReflection.cpp:140
namespace ns_finishLoadedObjecthkbEvaluateExpressionModifier {
// The flag the loader passes when it finishes an object that was constructed in place.
class hkFinishLoadedObjectFlag {
public:
    hkFinishLoadedObjectFlag(int flags) : m_flags(flags) {}

    int m_flags;
};

class hkbEvaluateExpressionModifier {
public:
    hkbEvaluateExpressionModifier(hkFinishLoadedObjectFlag flag);
};

// src: PC_PDB_2019 0x141de1d80
void finishLoadedObjecthkbEvaluateExpressionModifier(hkbEvaluateExpressionModifier* p, int finishing)
{
    if (p)
        new (p) hkbEvaluateExpressionModifier(hkFinishLoadedObjectFlag(finishing));
}
}   // namespace ns_finishLoadedObjecthkbEvaluateExpressionModifier

// @f4 0x141de1de0  Havok/behavior/behavior/classes/reflections/hkbEvaluateExpressionModifierReflection.cpp:283
namespace ns_finishLoadedObjecthkbExpressionData {
// src: PC_PDB_2019 0x141de1de0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);
};

void finishLoadedObjecthkbExpressionData(void* p, bool finishing)
{
    if (p)
        new (p) hkStringPtr(hkFinishLoadedObjectFlag(finishing));
}
}   // namespace ns_finishLoadedObjecthkbExpressionData
