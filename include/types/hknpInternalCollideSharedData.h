// hknpInternalCollideSharedData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"

class hknpInternalCollideSharedData : public hknpModifierSharedData
{
public:
    __declspec(align(8)) uint8_t m_bodies[0x8];   // hkPadSpu<hknpBody *>, 0x30
    __declspec(align(8)) uint8_t m_motions[0x8];   // hkPadSpu<hknpMotion *>, 0x38
    __declspec(align(8)) uint8_t m_intSpaceUtil[0x8];   // hkPadSpu<hkIntSpaceUtil *>, 0x40
    __declspec(align(8)) uint8_t m_cacheStreamInPpu[0x8];   // hkPadSpu<hknpCollisionCacheStream *>, 0x48
    __declspec(align(8)) uint8_t m_cacheStreamIn2Ppu[0x8];   // hkPadSpu<hknpCollisionCacheStream *>, 0x50
    __declspec(align(8)) uint8_t m_childCacheStreamInPpu[0x8];   // hkPadSpu<hknpCollisionCacheStream *>, 0x58
    __declspec(align(8)) uint8_t m_childCacheStreamIn2Ppu[0x8];   // hkPadSpu<hknpCollisionCacheStream *>, 0x60
    __declspec(align(4)) uint8_t m_enableRebuildCollisionCaches1[0x4];   // hkPadSpu<unsigned int>, 0x68
    __declspec(align(4)) uint8_t m_enableRebuildCollisionCaches2[0x4];   // hkPadSpu<unsigned int>, 0x6c
};   // 0x70
