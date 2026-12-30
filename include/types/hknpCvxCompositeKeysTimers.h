// hknpCvxCompositeKeysTimers: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"
#include "types/hknpCheckContactCacheTimers.h"

class hkMonitorStream;

struct hknpCvxCompositeKeysTimers : public hknpCheckContactCacheTimers
{
public:
    void exportTimers(hkMonitorStream *);

    __declspec(align(8)) uint8_t m_getData[0x18];   // hkMonitorStream::MultiTimerCommand, 0x20
    __declspec(align(8)) uint8_t m_getLeafShapes[0x18];   // hkMonitorStream::MultiTimerCommand, 0x38
    __declspec(align(8)) uint8_t m_createNewCache[0x18];   // hkMonitorStream::MultiTimerCommand, 0x50
    hknpCvxCvxCollideTimers m_cvxCvxTimers;   // 0x68
    __declspec(align(8)) uint8_t m_CvxVsPlane[0x18];   // hkMonitorStream::MultiTimerCommand, 0xa0
    __declspec(align(8)) uint8_t m_buildJac[0x18];   // hkMonitorStream::MultiTimerCommand, 0xb8
    __declspec(align(8)) uint8_t m_weldingModifier[0x18];   // hkMonitorStream::MultiTimerCommand, 0xd0
    __declspec(align(8)) uint8_t m_processModifiers[0x18];   // hkMonitorStream::MultiTimerCommand, 0xe8
};   // 0x100
