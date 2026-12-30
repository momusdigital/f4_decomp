// Functions of Havok/behavior/behavior/classes/reflections/hkbExtrapolatingTransitionEffectReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141de3660
// src: PC_PDB_2019 0x141de3660
struct Allocator
{
    struct VTable
    {
        void* slots[4];
        void (*bufFree)(Allocator* self, void* p, int numBytes) throw(); // +0x20
    };
    VTable* vtbl;
};
extern Allocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc




class hkbGenerator
{
public:
    virtual ~hkbGenerator();
    char pad08[0x88];
};

class __declspec(novtable) hkbTransitionEffect : public hkbGenerator
{
public:
    hkRefPtr<hkReferencedObject> m_ref; // +0x90
    char pad98[0x10];
};

struct Pose { char data[0x30]; };

class __declspec(novtable) hkbBlendingTransitionEffect : public hkbTransitionEffect
{
public:
    virtual ~hkbBlendingTransitionEffect();
    char padA8[0x120 - 0xa8];
    hkArray<Pose> m_characterPoseAtBeginningOfTransition; // +0x120
    char pad130[0x10];
};

hkbBlendingTransitionEffect::~hkbBlendingTransitionEffect()
{
}
