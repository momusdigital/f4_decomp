// Functions of Havok/physics/physics/dynamics/modifier/restitution/hknpRestitutionModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstddef>
#include <type_traits>

class hknpRestitutionModifier;
// @f4 0x14177eec0  Havok/physics/physics/dynamics/modifier/restitution/hknpRestitutionModifier.cpp:28
extern __m128 g_vectorfConstants_2_m128_f32_0;

void* hknpManifoldCollisionCache_allocateProperty(void* allocator, uint32_t count, uint32_t size, uint32_t alignment);

void hknpRestitutionModifier_manifoldCreatedCallback(hknpRestitutionModifier* self, void* tl, void* sharedData, void* cdBodyA, void* cdBodyB, void** input)
{
    void** slot = input;
    void* alloc = *slot;
    uint32_t count = 1;
    void* buffer = hknpManifoldCollisionCache_allocateProperty(alloc, count, count + 0x1f, count + 0xf);
    __m128 value = g_vectorfConstants_2_m128_f32_0;
    __m128* values = static_cast<__m128*>(buffer);
    values[0] = value;
    values[1] = value;
}

// @f4 0x14177f3b0  Havok/physics/physics/dynamics/modifier/restitution/hknpRestitutionModifier.cpp:52
// Reorders values keyed by id: each output slot takes the value whose old id
// matches the new id at that slot, or the default when the id is not found.
// src: PC_PDB_2019 0x14177f3b0
void hkShuffleById_unsigned_int_float(int numIds, const unsigned int* oldIds, const float* oldValues,
                   const unsigned int* newIds, const float& defaultValue, float* newValuesOut)
{
    for (int i = 0; i < numIds; i++)
    {
        unsigned int id = newIds[i];
        if (oldIds[i] == id)
        {
            newValuesOut[i] = oldValues[i];
            continue;
        }
        newValuesOut[i] = defaultValue;
        for (int j = 0; j < numIds; j++)
        {
            if (oldIds[j] == id)
            {
                newValuesOut[i] = oldValues[j];
                break;
            }
        }
    }
}
