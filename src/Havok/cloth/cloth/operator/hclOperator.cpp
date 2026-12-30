// Functions of Havok/cloth/cloth/operator/hclOperator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141f7e8b0  Havok/cloth/cloth/operator/hclOperator.cpp:13
// A one-byte result returned through memory.
struct Result
{
    Result(uint8_t value) : value(value) {}

    uint8_t value;
};

struct hclOperator
{
    Result hclOperator_spuSupported();
};

// Always returns 0.
Result hclOperator::hclOperator_spuSupported()
{
    return Result(0);
}

// @f4 0x141f7e8c0  Havok/cloth/cloth/operator/hclOperator.cpp:19
class hclOperator;

int hclOperator_spuElfsSupported(const hclOperator*)
{
    return 0;
}

// @f4 0x141f7e8d0  Havok/cloth/cloth/operator/hclOperator.cpp:25
class hclOperator;

// src: RTTI (slot 6 of hclOperator's vtable, shared with 33 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void hclOperator_notifyPreExecution(hclOperator* object)
{
}

// @f4 0x141f7e8e0  Havok/cloth/cloth/operator/hclOperator.cpp:31
class hclOperator;

int hclOperator_getStepTempMemorySize(const hclOperator*)
{
    return 0;
}

// @f4 0x141f7e8f0  Havok/cloth/cloth/operator/hclOperator.cpp:36
class hclOperator;

int hclOperator_prepareStepTempMemory(const hclOperator*)
{
    return 0;
}

// @f4 0x141f7e900  Havok/cloth/cloth/operator/hclOperator.cpp:41
class hclOperator;

int hclOperator_getOperatorTempMemorySize(const hclOperator*)
{
    return 0;
}

// @f4 0x141f7e910  Havok/cloth/cloth/operator/hclOperator.cpp:46
class hclOperator;

int hclOperator_prepareOperatorTempMemory(const hclOperator*)
{
    return 0;
}
