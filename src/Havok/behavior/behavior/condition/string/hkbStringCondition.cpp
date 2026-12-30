// Functions of Havok/behavior/behavior/condition/string/hkbStringCondition in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141ef5f90  Havok/behavior/behavior/condition/string/hkbStringCondition.cpp:18
extern void* hkbStringCondition_m_evaluationFunction;
extern uint8_t hkbStringCondition_m_defaultReturnValue;

struct hkbStringCondition {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_conditionString;
};

uint8_t hkbStringCondition_isTrue(hkbStringCondition* object)
{
    void* fn = hkbStringCondition_m_evaluationFunction;
    if (fn == 0)
        return hkbStringCondition_m_defaultReturnValue;
    uint64_t arg = object->m_conditionString & ~(uint64_t)1;
    return ((uint8_t (*)(uint64_t))fn)(arg);
}
