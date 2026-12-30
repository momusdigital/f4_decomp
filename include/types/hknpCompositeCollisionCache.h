// hknpCompositeCollisionCache: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"

struct hknpCompositeCollisionCache : public hknpCollisionCache
{
public:
    unsigned int m_numHits;   // 0x10
    unsigned char m_nmpTimeToLive;   // 0x14
    unsigned char m_contactCacheAngularTim;   // 0x15
    unsigned short m_contactCacheLinearTim;   // 0x16
    unsigned char m_levelOfDetail;   // 0x18
    unsigned char m_padding6[7];   // 0x19
    __declspec(align(8)) uint8_t m_childCacheRange[0x10];   // hknpCollisionCacheRange, 0x20
    __declspec(align(8)) uint8_t m_nmpBuffer[0x20];   // hknpCompositeCollisionCache::NmpBuffer, 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void resetCollisionCacheImpl();
    void resetNmpState();
};   // 0x50
