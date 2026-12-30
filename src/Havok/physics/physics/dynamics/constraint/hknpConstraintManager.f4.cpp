// Functions of Havok/physics/physics/dynamics/constraint/hknpConstraintManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <type_traits>
#include "havok_base.h"
#include <windows.h>
#include <new>
#include <intrin.h>
#include "shared/hknpConstraintIdDiscriminant.h"

// @f4 0x141761b30  Havok/physics/physics/dynamics/constraint/hknpConstraintManager.cpp:212
class hknpWorld;
typedef hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hknpConstraintId; // src: reasoned name

// src: reasoned layout for the free slots in the constraint buffer
class hknpConstraint
{
public:
    struct FreeSlot
    {
        unsigned int m_id;
        unsigned int m_nextFreeConstraintId;
    };

    union
    {
        FreeSlot m_free;
        std::aligned_storage<56, 8>::type m_constraintStorage;
    };
};

// src: PC_PDB_2019 0x141761b30
class hknpConstraintManager
{
public:
    hknpConstraintId allocateConstraint();

private:
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    hkBool m_constraintBufferIsUserOwned;
    hknpConstraintId m_firstDestroyedConstraintId;
    hknpConstraintId m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    hknpConstraintId m_peakConstraintId;
};

extern const char str_Constraint_buffer_is_full[];
extern const char str_Dynamics_Constraint_hknpConstraintManage[];

void hkString_memSet(void* destination, int value, int size);

// src: PC_PDB_2019 0x141761b30
hknpConstraintId hknpConstraintManager::allocateConstraint()
{
    const hknpConstraintId id = m_firstFreeConstraintId;
    if (id.isValid())
    {
        ++m_numAllocatedConstraints;
        hknpConstraint& constraint = m_constraintBuffer[id.value()];
        m_firstFreeConstraintId.m_value = constraint.m_free.m_nextFreeConstraintId;
        m_peakConstraintId = m_peakConstraintId.isValid() ? hkMath::max2(m_peakConstraintId, id) : id;
        hkString_memSet(&constraint, 0, sizeof(constraint));
        return id;
    }

    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << str_Constraint_buffer_is_full;
        if (hkError::messageError(0x606609a5, assertBuf, str_Dynamics_Constraint_hknpConstraintManage, 230))
        {
            __debugbreak();
        }
    }
    return hknpConstraintId::invalid();
}
