// hknpWorldSignals: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hknpWorldSignals
{
public:
    __declspec(align(8)) uint8_t m_worldDestroyed[0x8];   // hknpWorldSignals::WorldDestroyedSignal, 0x0
    __declspec(align(8)) uint8_t m_worldShifted[0x8];   // hknpWorldSignals::WorldShiftedSignal, 0x8
    __declspec(align(8)) uint8_t m_bodyBufferFull[0x8];   // hknpWorldSignals::BodyBufferFullSignal, 0x10
    __declspec(align(8)) uint8_t m_bodyBufferChanged[0x8];   // hknpWorldSignals::BodyBufferChangedSignal, 0x18
    __declspec(align(8)) uint8_t m_bodyCreated[0x8];   // hknpWorldSignals::BodyCreatedSignal, 0x20
    __declspec(align(8)) uint8_t m_bodyAdded[0x8];   // hknpWorldSignals::BodyAddedSignal, 0x28
    __declspec(align(8)) uint8_t m_bodyRemoved[0x8];   // hknpWorldSignals::BodyRemovedSignal, 0x30
    __declspec(align(8)) uint8_t m_bodyDestroyed[0x8];   // hknpWorldSignals::BodyDestroyedSignal, 0x38
    __declspec(align(8)) uint8_t m_motionBufferFull[0x8];   // hknpWorldSignals::MotionBufferFullSignal, 0x40
    __declspec(align(8)) uint8_t m_motionBufferChanged[0x8];   // hknpWorldSignals::MotionBufferChangedSignal, 0x48
    __declspec(align(8)) uint8_t m_motionCreated[0x8];   // hknpWorldSignals::MotionCreatedSignal, 0x50
    __declspec(align(8)) uint8_t m_motionDestroyed[0x8];   // hknpWorldSignals::MotionDestroyedSignal, 0x58
    __declspec(align(8)) uint8_t m_staticBodyMoved[0x8];   // hknpWorldSignals::StaticBodyMovedSignal, 0x60
    __declspec(align(8)) uint8_t m_bodySwitchStaticDynamic[0x8];   // hknpWorldSignals::BodySwitchStaticDynamicSignal, 0x68
    __declspec(align(8)) uint8_t m_bodyAttached[0x8];   // hknpWorldSignals::BodyAttachToCompoundSignal, 0x70
    __declspec(align(8)) uint8_t m_bodyDetached[0x8];   // hknpWorldSignals::BodyDetachToCompoundSignal, 0x78
    __declspec(align(8)) uint8_t m_bodyShapeChanged[0x8];   // hknpWorldSignals::BodyShapeSetSignal, 0x80
    __declspec(align(8)) uint8_t m_bodyChanged[0x8];   // hknpWorldSignals::BodyChangedSignal, 0x88
    __declspec(align(8)) uint8_t m_constraintBufferFull[0x8];   // hknpWorldSignals::ConstraintBufferFullSignal, 0x90
    __declspec(align(8)) uint8_t m_constraintBufferChanged[0x8];   // hknpWorldSignals::ConstraintBufferChangedSignal, 0x98
    __declspec(align(8)) uint8_t m_constraintCreated[0x8];   // hknpWorldSignals::ConstraintCreatedSignal, 0xa0
    __declspec(align(8)) uint8_t m_constraintDestroyed[0x8];   // hknpWorldSignals::ConstraintDestroyedSignal, 0xa8
    __declspec(align(8)) uint8_t m_constraintEnabled[0x8];   // hknpWorldSignals::ConstraintEnabledSignal, 0xb0
    __declspec(align(8)) uint8_t m_constraintDisabled[0x8];   // hknpWorldSignals::ConstraintDisabledSignal, 0xb8
    __declspec(align(8)) uint8_t m_immediateConstraintAdded[0x8];   // hknpWorldSignals::ImmediateConstraintAddedSignal, 0xc0
    __declspec(align(8)) uint8_t m_preCollide[0x8];   // hknpWorldSignals::PreCollideSignal, 0xc8
    __declspec(align(8)) uint8_t m_postCollide[0x8];   // hknpWorldSignals::PostCollideSignal, 0xd0
    __declspec(align(8)) uint8_t m_preSolve[0x8];   // hknpWorldSignals::PreSolveSignal, 0xd8
    __declspec(align(8)) uint8_t m_postSolve[0x8];   // hknpWorldSignals::PostSolveSignal, 0xe0
};   // 0xe8
