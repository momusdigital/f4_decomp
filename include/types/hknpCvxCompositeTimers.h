// hknpCvxCompositeTimers: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpCheckContactCacheTimers.h"
#include "types/hknpCvxCompositeKeysTimers.h"
#include "types/hknpQueryAabbTimers.h"
#include "types/hknpReuseContactCacheTimers.h"

class hkMonitorStream;

struct hknpCvxCompositeTimers
{
public:
    void exportTimers(hkMonitorStream *);

    __declspec(align(8)) uint8_t m_CvxVsComposite[0x18];   // hkMonitorStream::MultiTimerCommand, 0x0
    hknpQueryAabbTimers m_queryAabbTimers;   // 0x18
    hknpReuseContactCacheTimers m_reuseContactCacheTimers;   // 0x50
    hknpCheckContactCacheTimers m_checkCacheTimers;   // 0x70
    hknpCvxCompositeKeysTimers m_cvxCompositeKeysTimers;   // 0x90
};   // 0x190
