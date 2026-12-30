// Functions of shared/nvflex/Simulation in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x14026c060  shared/nvflex/simulation.cpp:247
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

namespace NVFlex
{
    // src: PC_PDB_2019 (NVFlex::Simulation: explosions at 0x2f0)
    class Simulation
    {
    public:
        // src: PC_PDB_2019 (NVFlex::Simulation::Explosion, 0x24 bytes; field names follow addExplosion's parameters)
        struct Explosion
        {
            Explosion(const NiPoint3& position, float radius, float strengthMin, float strengthMax, float bias, float lifetime)
                : uiState(0), fLifetime(lifetime), kPosition(position.x, position.y, position.z), fRadius(radius), fStrengthMin(strengthMin),
                  fStrengthMax(strengthMax), fBias(bias)
            {
            }

            unsigned int uiState;     // 0x00
            float fLifetime;          // 0x04
            NiPoint3 kPosition;       // 0x08
            float fRadius;            // 0x14
            float fStrengthMin;       // 0x18
            float fStrengthMax;       // 0x1c
            float fBias;              // 0x20
        };

        void addExplosion(const NiPoint3& position, float radius, float strengthMin, float strengthMax, float bias, float lifetime);

        char cData000[0x2f0];
        BSTArray<Explosion> explosions;   // 0x2f0
    };

    // Queues an explosion for the simulation.
    // src: PC_PDB_2019 0x14026c060
    void Simulation::addExplosion(const NiPoint3& position, float radius, float strengthMin, float strengthMax, float bias, float lifetime)
    {
        const NiPoint3 kPosition(position.x, position.y, position.z);
        BSTArray<Explosion>& rExplosions = explosions;
        const uint32_t uiCapacity = rExplosions.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kAllocFunctor(&rExplosions);
        const uint32_t uiIndex = rExplosions.AddUninitialized(kAllocFunctor, uiCapacity, sizeof(Explosion));
        if (uiIndex != (uint32_t)-1)
            new (&static_cast<Explosion*>(rExplosions.data)[uiIndex]) Explosion(kPosition, radius, strengthMin, strengthMax, bias, lifetime);
    }
}
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
