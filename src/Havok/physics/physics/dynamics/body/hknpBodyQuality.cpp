// Functions of Havok/physics/physics/dynamics/body/hknpBodyQuality in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include "hknpCollisionTypes.h"

// @f4 0x1418eed00  Havok/physics/physics/dynamics/body/hknpBodyQuality.cpp:14
// src: PC_PDB_2019 0x1418eed00  hknpBodyQuality::hknpBodyQuality()
struct hknpBodyQuality_ctor
{
    hknpBodyQuality_ctor();
};

hknpBodyQuality_ctor::hknpBodyQuality_ctor()
{
}

// @f4 0x1418eed10  Havok/physics/physics/dynamics/body/hknpBodyQuality.cpp:19
extern "C" void hkString_memSet(void* self, int flags, int size);


void hknpBodyQuality::initialize(float unitScale)
{
    hkString_memSet(this, 0, 0x10);
    m_supportedFlags = 0xffffffff;
    m_contactCachingRelativeMovementThreshold = 0.1f;
}
