#pragma once
// The members of hknpWorld by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpWorld
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_bodyManager_m_world;   // 0x10
    void *m_bodyManager_m_motionManager;   // 0x18
    void *m_bodyManager_m_bodies_m_data;   // 0x20
    int m_bodyManager_m_bodies_m_size;   // 0x28
    int m_bodyManager_m_bodies_m_capacityAndFlags;   // 0x2c
    char m_bodyManager_m_bodyBufferIsUserOwned_m_bool;   // 0x30
    char pad31[0x3];
    unsigned int m_bodyManager_m_firstFreeBodyId_m_value;   // 0x34
    void *m_bodyManager_m_previousAabbs_m_data;   // 0x38
    int m_bodyManager_m_previousAabbs_m_size;   // 0x40
    int m_bodyManager_m_previousAabbs_m_capacityAndFlags;   // 0x44
    void *m_bodyManager_m_bodyNames_m_data;   // 0x48
    int m_bodyManager_m_bodyNames_m_size;   // 0x50
    int m_bodyManager_m_bodyNames_m_capacityAndFlags;   // 0x54
    void *m_bodyManager_m_propertyMap_m_elem;   // 0x58
    int m_bodyManager_m_propertyMap_m_numElems;   // 0x60
    int m_bodyManager_m_propertyMap_m_hashMod;   // 0x64
    unsigned int m_bodyManager_m_numAllocatedBodies;   // 0x68
    unsigned int m_bodyManager_m_numMarkedBodies;   // 0x6c
    unsigned int m_bodyManager_m_peakBodyIndex;   // 0x70
    char pad74[0x4];
    void *m_bodyManager_m_activeBodyIds_m_data;   // 0x78
    int m_bodyManager_m_activeBodyIds_m_size;   // 0x80
    int m_bodyManager_m_activeBodyIds_m_capacityAndFlags;   // 0x84
    void *m_bodyManager_m_bodyIdToCellIndexMap_m_data;   // 0x88
    int m_bodyManager_m_bodyIdToCellIndexMap_m_size;   // 0x90
    int m_bodyManager_m_bodyIdToCellIndexMap_m_capacityAndFlags;   // 0x94
    void *m_bodyManager_m_scheduledBodyChanges_m_data;   // 0x98
    int m_bodyManager_m_scheduledBodyChanges_m_size;   // 0xa0
    int m_bodyManager_m_scheduledBodyChanges_m_capacityAndFlags;   // 0xa4
    void *m_bodyManager_m_scheduledBodyChangeIndices_m_data;   // 0xa8
    int m_bodyManager_m_scheduledBodyChangeIndices_m_size;   // 0xb0
    int m_bodyManager_m_scheduledBodyChangeIndices_m_capacityAndFlags;   // 0xb4
    void *m_bodyManager_m_bodiesToAddAsActive_m_data;   // 0xb8
    int m_bodyManager_m_bodiesToAddAsActive_m_size;   // 0xc0
    int m_bodyManager_m_bodiesToAddAsActive_m_capacityAndFlags;   // 0xc4
    void *m_bodyManager_m_bodiesToAddAsInactive_m_data;   // 0xc8
    int m_bodyManager_m_bodiesToAddAsInactive_m_size;   // 0xd0
    int m_bodyManager_m_bodiesToAddAsInactive_m_capacityAndFlags;   // 0xd4
    void *m_motionManager_m_bodyManager;   // 0xd8
    void *m_motionManager_m_motions_m_data;   // 0xe0
    int m_motionManager_m_motions_m_size;   // 0xe8
    int m_motionManager_m_motions_m_capacityAndFlags;   // 0xec
    char m_motionManager_m_motionBufferIsUserOwned_m_bool;   // 0xf0
    char padf1[0x3];
    unsigned int m_motionManager_m_firstFreeMotionId_m_value;   // 0xf4
    unsigned int m_motionManager_m_firstMarkedMotionId_m_value;   // 0xf8
    unsigned int m_motionManager_m_numAllocatedMotions;   // 0xfc
    unsigned int m_motionManager_m_numMarkedMotions;   // 0x100
    unsigned int m_motionManager_m_peakMotionIndex;   // 0x104
    void *m_motionManager_m_activeMotionGrid_m_data;   // 0x108
    int m_motionManager_m_activeMotionGrid_m_size;   // 0x110
    int m_motionManager_m_activeMotionGrid_m_capacityAndFlags;   // 0x114
    char m_motionManager_m_isLocked_m_bool;   // 0x118
    char pad119[0x7];
    void *m_constraintManager_m_world;   // 0x120
    void *m_constraintManager_m_constraintBuffer;   // 0x128
    unsigned int m_constraintManager_m_capacity;   // 0x130
    char m_constraintManager_m_constraintBufferIsUserOwned_m_bool;   // 0x134
    char pad135[0x3];
    unsigned int m_constraintManager_m_firstDestroyedConstraintId_m_value;   // 0x138
    unsigned int m_constraintManager_m_firstFreeConstraintId_m_value;   // 0x13c
    unsigned int m_constraintManager_m_numAllocatedConstraints;   // 0x140
    unsigned int m_constraintManager_m_numDestroyedConstraints;   // 0x144
    unsigned int m_constraintManager_m_peakConstraintId_m_value;   // 0x148
    char pad14c[0x4];
    void *m_modifierManager;   // 0x150
    void *m_persistentStreamAllocator_m_pntr;   // 0x158
    void *m_stepLocalStreamAllocator;   // 0x160
    void *m_simulation;   // 0x168
    void *m_spaceSplitter;   // 0x170
    void *m_broadPhase;   // 0x178
    char pad180[0x70];
    void *m_collisionCacheManager;   // 0x1f0
    void *m_collisionDispatcher;   // 0x1f8
    void *m_collisionQueryDispatcher;   // 0x200
    char m_contactCachingEnabled_m_bool;   // 0x208
    char pad209[0x7];
    void *m_lastFrameContactData_m_allocator;   // 0x210
    int m_lastFrameContactData_m_numTotalElements;   // 0x218
    char pad21c[0x4];
    void *m_lastFrameContactData_m_blockStreamPpu;   // 0x220
    char m_lastFrameContactData_m_partiallyFreed_m_bool;   // 0x228
    char m_lastFrameContactData_m_zeroNewBlocks_m_bool;   // 0x229
    char m_lastFrameContactData_m_isLocked_m_bool;   // 0x22a
    char m_lastFrameContactData_m_spuWronglySentConsumedBlockStreamBack_m_bool;   // 0x22b
    char pad22c[0x4];
    void *m_lastFrameContactData_m_blocks_m_data;   // 0x230
    int m_lastFrameContactData_m_blocks_m_size;   // 0x238
    int m_lastFrameContactData_m_blocks_m_capacityAndFlags;   // 0x23c
    int m_lastFrameContactData_m_blocks_m_padding;   // 0x240
    char pad244[0xcc];
    int m_contactSolverType;   // 0x310
    char pad314[0x4];
    void *m_contactSolver;   // 0x318
    void *m_constraintAtomSolver;   // 0x320
    char pad328[0x8];
    float m_solverInfo_m_tau;   // 0x330
    float m_solverInfo_m_frictionTau;   // 0x334
    char pad338[0xa8];
    float m_solverInfo_m_maxApproachSpeedForHighQualitySolver;   // 0x3e0
    int m_solverInfo_m_numSteps;   // 0x3e4
    float m_solverInfo_m_invNumSteps;   // 0x3e8
    int m_solverInfo_m_numMicroSteps;   // 0x3ec
    float m_solverInfo_m_invNumMicroSteps;   // 0x3f0
    float m_solverInfo_m_nominalGravityLength;   // 0x3f4
    float m_solverInfo_m_expectedDeltaTime;   // 0x3f8
    unsigned int m_solverInfo_m_stepSolveCount;   // 0x3fc
    char pad400[0x60];
    float m_solverInfo_m_dampDivTau;   // 0x460
    float m_solverInfo_m_tauDivDamp;   // 0x464
    float m_solverInfo_m_dampDivFrictionTau;   // 0x468
    float m_solverInfo_m_frictionTauDivDamp;   // 0x46c
    char m_enableSolverDynamicScheduling_m_bool;   // 0x470
    char pad471[0x7];
    void *m_solverVelocities_m_data;   // 0x478
    int m_solverVelocities_m_size;   // 0x480
    int m_solverVelocities_m_capacityAndFlags;   // 0x484
    void *m_solverSumVelocities_m_data;   // 0x488
    int m_solverSumVelocities_m_size;   // 0x490
    int m_solverSumVelocities_m_capacityAndFlags;   // 0x494
    char m_deactivationEnabled_m_bool;   // 0x498
    char pad499[0x7];
    void *m_deactivationManager;   // 0x4a0
    char m_deleteCachesOnDeactivation_m_bool;   // 0x4a8
    char pad4a9[0x7];
    unsigned __int64 m_signals_m_worldDestroyed_m_slots_m_ptrAndInt;   // 0x4b0
    unsigned __int64 m_signals_m_worldShifted_m_slots_m_ptrAndInt;   // 0x4b8
    unsigned __int64 m_signals_m_bodyBufferFull_m_slots_m_ptrAndInt;   // 0x4c0
    unsigned __int64 m_signals_m_bodyBufferChanged_m_slots_m_ptrAndInt;   // 0x4c8
    unsigned __int64 m_signals_m_bodyCreated_m_slots_m_ptrAndInt;   // 0x4d0
    unsigned __int64 m_signals_m_bodyAdded_m_slots_m_ptrAndInt;   // 0x4d8
    unsigned __int64 m_signals_m_bodyRemoved_m_slots_m_ptrAndInt;   // 0x4e0
    unsigned __int64 m_signals_m_bodyDestroyed_m_slots_m_ptrAndInt;   // 0x4e8
    unsigned __int64 m_signals_m_motionBufferFull_m_slots_m_ptrAndInt;   // 0x4f0
    unsigned __int64 m_signals_m_motionBufferChanged_m_slots_m_ptrAndInt;   // 0x4f8
    unsigned __int64 m_signals_m_motionCreated_m_slots_m_ptrAndInt;   // 0x500
    unsigned __int64 m_signals_m_motionDestroyed_m_slots_m_ptrAndInt;   // 0x508
    unsigned __int64 m_signals_m_staticBodyMoved_m_slots_m_ptrAndInt;   // 0x510
    unsigned __int64 m_signals_m_bodySwitchStaticDynamic_m_slots_m_ptrAndInt;   // 0x518
    unsigned __int64 m_signals_m_bodyAttached_m_slots_m_ptrAndInt;   // 0x520
    unsigned __int64 m_signals_m_bodyDetached_m_slots_m_ptrAndInt;   // 0x528
    unsigned __int64 m_signals_m_bodyShapeChanged_m_slots_m_ptrAndInt;   // 0x530
    unsigned __int64 m_signals_m_bodyChanged_m_slots_m_ptrAndInt;   // 0x538
    unsigned __int64 m_signals_m_constraintBufferFull_m_slots_m_ptrAndInt;   // 0x540
    unsigned __int64 m_signals_m_constraintBufferChanged_m_slots_m_ptrAndInt;   // 0x548
    unsigned __int64 m_signals_m_constraintCreated_m_slots_m_ptrAndInt;   // 0x550
    unsigned __int64 m_signals_m_constraintDestroyed_m_slots_m_ptrAndInt;   // 0x558
    unsigned __int64 m_signals_m_constraintEnabled_m_slots_m_ptrAndInt;   // 0x560
    unsigned __int64 m_signals_m_constraintDisabled_m_slots_m_ptrAndInt;   // 0x568
    unsigned __int64 m_signals_m_immediateConstraintAdded_m_slots_m_ptrAndInt;   // 0x570
    unsigned __int64 m_signals_m_preCollide_m_slots_m_ptrAndInt;   // 0x578
    unsigned __int64 m_signals_m_postCollide_m_slots_m_ptrAndInt;   // 0x580
    unsigned __int64 m_signals_m_preSolve_m_slots_m_ptrAndInt;   // 0x588
    unsigned __int64 m_signals_m_postSolve_m_slots_m_ptrAndInt;   // 0x590
    void *m_commandDispatcher;   // 0x598
    void *m_traceDispatcher_m_pntr;   // 0x5a0
    unsigned __int64 m_userData;   // 0x5a8
    char pad5b0[0x10];
    void *m_defaultModifierSet_m_pntr;   // 0x5c0
    void *m_materialLibrary_m_pntr;   // 0x5c8
    void *m_motionPropertiesLibrary_m_pntr;   // 0x5d0
    void *m_qualityLibrary_m_pntr;   // 0x5d8
    void *m_dirtyMaterials_m_storage_m_words_m_data;   // 0x5e0
    int m_dirtyMaterials_m_storage_m_words_m_size;   // 0x5e8
    int m_dirtyMaterials_m_storage_m_words_m_capacityAndFlags;   // 0x5ec
    int m_dirtyMaterials_m_storage_m_numBits;   // 0x5f0
    char pad5f4[0x4];
    void *m_dirtyQualities_m_storage_m_words_m_data;   // 0x5f8
    int m_dirtyQualities_m_storage_m_words_m_size;   // 0x600
    int m_dirtyQualities_m_storage_m_words_m_capacityAndFlags;   // 0x604
    int m_dirtyQualities_m_storage_m_numBits;   // 0x608
    char pad60c[0x4];
    void *m_shapeManager_m_mutableShapeInfos_m_data;   // 0x610
    int m_shapeManager_m_mutableShapeInfos_m_size;   // 0x618
    int m_shapeManager_m_mutableShapeInfos_m_capacityAndFlags;   // 0x61c
    void *m_shapeManager_m_freeMutableShapeInfos_m_data;   // 0x620
    int m_shapeManager_m_freeMutableShapeInfos_m_size;   // 0x628
    int m_shapeManager_m_freeMutableShapeInfos_m_capacityAndFlags;   // 0x62c
    char m_shapeManager_m_isAnyShapeMutated_m_bool;   // 0x630
    char pad631[0x7];
    void *m_shapeTagCodec_m_pntr;   // 0x638
    void *m_nullShapeTagCodec;   // 0x640
    void *m_eventDispatcher_m_pntr;   // 0x648
    void *m_internalPhysicsCommandDispatcher_m_pntr;   // 0x650
    char m_consistencyChecksEnabled_m_bool;   // 0x658
    char pad659[0x7];
    void *m_postCollideTask;   // 0x660
    void *m_postSolveTask;   // 0x668
    unsigned int m_simulationStage_m_storage;   // 0x670
    char pad674[0x4];
    void *m_simulationContext;   // 0x678
    void *m_actionManager;   // 0x680
    unsigned char m_simulationType_m_storage;   // 0x688
    char m_mergeEventsBeforeDispatch_m_bool;   // 0x689
    unsigned char m_leavingBroadPhaseBehavior_m_storage;   // 0x68a
    char pad68b[0xd];
    void *m_threadSafetyCheck_m_criticalSection_m_section_DebugInfo;   // 0x698
    long m_threadSafetyCheck_m_criticalSection_m_section_LockCount;   // 0x6a0
    long m_threadSafetyCheck_m_criticalSection_m_section_RecursionCount;   // 0x6a4
    void *m_threadSafetyCheck_m_criticalSection_m_section_OwningThread;   // 0x6a8
    void *m_threadSafetyCheck_m_criticalSection_m_section_LockSemaphore;   // 0x6b0
    unsigned __int64 m_threadSafetyCheck_m_criticalSection_m_section_SpinCount;   // 0x6b8
    char m_threadSafetyCheck_m_enabled_m_bool;   // 0x6c0
    char pad6c1[0xf];
};
}
