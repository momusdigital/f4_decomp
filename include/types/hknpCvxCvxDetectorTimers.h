// hknpCvxCvxDetectorTimers: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"
#include "types/hknpCheckContactCacheTimers.h"
#include "types/hknpReuseContactCacheTimers.h"

class hkMonitorStream;

struct hknpCvxCvxDetectorTimers
{
public:
    void exportTimers(hkMonitorStream *);

    __declspec(align(8)) uint8_t m_CvxCvx[0x18];   // hkMonitorStream::MultiTimerCommand, 0x0
    hknpCheckContactCacheTimers m_checkCacheTimers;   // 0x18
    hknpReuseContactCacheTimers m_reuseContactCache;   // 0x38
    hknpCvxCvxCollideTimers m_cvxCvxTimers;   // 0x58
    __declspec(align(8)) uint8_t m_buildJac[0x18];   // hkMonitorStream::MultiTimerCommand, 0x90
};   // 0xa8
