// Functions of Havok/physics/physics/extensions/vehicle/velocitydamper/default/hknpVehicleDefaultVelocityDamper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "types/hknpVehicleVelocityDamper.h"

// @f4 0x141f96f20  Havok/physics/physics/extensions/vehicle/velocitydamper/default/hknpVehicleDefaultVelocityDamper.cpp:14
// src: PC_PDB_2019 0x141f96f20 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hknpVehicleDefaultVelocityDamper : public hknpVehicleVelocityDamper
{
public:
    hknpVehicleDefaultVelocityDamper();

    float m_normalSpinDamping;   // 10
    float m_collisionSpinDamping;   // 14
    float m_collisionThreshold;   // 18
};

hknpVehicleDefaultVelocityDamper::hknpVehicleDefaultVelocityDamper()
    : m_normalSpinDamping(0.0f), m_collisionSpinDamping(0.0f), m_collisionThreshold(1.0f)
{
}

// @f4 0x141f96f50  Havok/physics/physics/extensions/vehicle/velocitydamper/default/hknpVehicleDefaultVelocityDamper.cpp:22
// Empty stub: returns immediately without touching any state.
void hknpVehicleDefaultVelocityDamper_applyVelocityDamping() {
}

// @f4 0x141f96f60  Havok/physics/physics/extensions/vehicle/velocitydamper/hknpVehicleVelocityDamper.h:32
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hknpVehicleVelocityDamper_vftable[];

Object* hknpVehicleVelocityDamper_ctor_hknpVehicleDefaultVelocityDamper(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hknpVehicleVelocityDamper_vftable;
    return apArg1;
}
