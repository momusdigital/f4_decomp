// Functions of gamebryo/corelibs/niparticle/NiParticleSDM in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c61a50  gamebryo/corelibs/niparticle/NiParticleSDM.cpp:20
namespace ns_NiParticleSDM_ctor {
extern int siCounter_NiParticleSDM;

void NiParticleSDM_Init();
void NiParticleSDM_Shutdown();
void NiStaticDataManager_AddLibrary(void (*initialize)(), void (*shutdown)());

// One of the objects that share a reference count over a subsystem's start-up and shut-down routines.
struct NiParticleSDM
{
    NiParticleSDM* NiParticleSDM_ctor();
};

// Registers the subsystem's routines for the first user only.
NiParticleSDM* NiParticleSDM::NiParticleSDM_ctor()
{
    if (siCounter_NiParticleSDM++ == 0)
        NiStaticDataManager_AddLibrary(NiParticleSDM_Init, NiParticleSDM_Shutdown);
    return this;
}
}   // namespace ns_NiParticleSDM_ctor

// @f4 0x141c61a90  gamebryo/corelibs/niparticle/NiParticleSDM.cpp:89
namespace ns_NiParticleSDM_Init {
// Runs once: registers the creation function of every streamable particle system class by its class name.

class NiObject;

typedef NiObject* (*CreateFunction)();

extern bool NiParticleSDM_ms_bInitialized;

void NiStream_RegisterLoader(const char* className, CreateFunction create);
NiObject* CreateNS_NiMeshParticleSystem_Create_address();
NiObject* CreateNS_NiMeshPSysData_Create();
NiObject* CreateNS_NiParticleSystem_Create();
NiObject* CreateNS_NiPSysAirFieldAirFrictionCtlr_Create();
NiObject* CreateNS_NiPSysAirFieldInheritVelocityCtlr_Create();
NiObject* CreateNS_NiPSysAirFieldModifier_Create();
NiObject* CreateNS_NiPSysAirFieldSpreadCtlr_Create();
NiObject* CreateNS_NiPSysAgeDeathModifier_Create();
NiObject* CreateNS_NiPSysBombModifier_Create();
NiObject* CreateNS_NiPSysBoundUpdateModifier_Create();
NiObject* CreateNS_NiPSysBoxEmitter_Create();
NiObject* CreateNS_NiPSysColliderManager_Create();
NiObject* CreateNS_NiPSysColorModifier_Create();
NiObject* CreateNS_NiPSysCylinderEmitter_Create();
NiObject* CreateNS_NiPSysData_Create();
NiObject* CreateNS_NiPSysDragFieldModifier_Create();
NiObject* CreateNS_NiPSysDragModifier_Create();
NiObject* CreateNS_NiPSysEmitterCtlr_Create();
NiObject* CreateNS_NiPSysEmitterCtlrData_Create();
NiObject* CreateNS_NiPSysEmitterDeclinationCtlr_Create();
NiObject* CreateNS_NiPSysEmitterDeclinationVarCtlr_Create();
NiObject* CreateNS_NiPSysEmitterInitialRadiusCtlr_Create();
NiObject* CreateNS_NiPSysEmitterLifeSpanCtlr_Create();
NiObject* CreateNS_NiPSysEmitterPlanarAngleCtlr_Create();
NiObject* CreateNS_NiPSysEmitterPlanarAngleVarCtlr_Create();
NiObject* CreateNS_NiPSysEmitterSpeedCtlr_Create();
NiObject* CreateNS_NiPSysFieldAttenuationCtlr_Create();
NiObject* CreateNS_NiPSysFieldMagnitudeCtlr_Create();
NiObject* CreateNS_NiPSysFieldMaxDistanceCtlr_Create();
NiObject* CreateNS_NiPSysGravityModifier_Create();
NiObject* CreateNS_NiPSysGravityFieldModifier_Create();
NiObject* CreateNS_NiPSysGravityStrengthCtlr_Create();
NiObject* CreateNS_NiPSysGrowFadeModifier_Create();
NiObject* CreateNS_NiPSysInitialRotAngleCtlr_Create();
NiObject* CreateNS_NiPSysInitialRotAngleVarCtlr_Create();
NiObject* CreateNS_NiPSysInitialRotSpeedCtlr_Create();
NiObject* CreateNS_NiPSysInitialRotSpeedVarCtlr_Create();
NiObject* CreateNS_NiPSysMeshEmitter_Create();
NiObject* CreateNS_NiPSysMeshUpdateModifier_Create();
NiObject* CreateNS_NiPSysModifierActiveCtlr_Create();
NiObject* CreateNS_NiPSysPlanarCollider_Create();
NiObject* CreateNS_NiPSysPositionModifier_Create();
NiObject* CreateNS_NiPSysRadialFieldModifier_Create();
NiObject* CreateNS_NiPSysResetOnLoopCtlr_Create();
NiObject* CreateNS_NiPSysRotationModifier_Create();
NiObject* CreateNS_NiPSysSpawnModifier_Create();
NiObject* CreateNS_NiPSysSphereEmitter_Create();
NiObject* CreateNS_NiPSysSphericalCollider_Create();
NiObject* CreateNS_NiPSysTurbulenceFieldModifier_Create();
NiObject* CreateNS_NiPSysUpdateCtlr_Create();
NiObject* CreateNS_NiPSysVortexFieldModifier_Create();
NiObject* CreateNS_BSStripParticleSystem_Create();
NiObject* CreateNS_BSStripPSysData_Create();
NiObject* CreateNS_BSPSysHavokUpdateModifier_Create();
NiObject* CreateNS_BSPSysRecycleBoundModifier_Create();
NiObject* CreateNS_BSPSysInheritVelocityModifier_Create();

void NiParticleSDM_Init()
{
    if (NiParticleSDM_ms_bInitialized)
        return;
    NiParticleSDM_ms_bInitialized = true;
    NiStream_RegisterLoader("NiMeshParticleSystem", CreateNS_NiMeshParticleSystem_Create_address);
    NiStream_RegisterLoader("NiMeshPSysData", CreateNS_NiMeshPSysData_Create);
    NiStream_RegisterLoader("NiParticleSystem", CreateNS_NiParticleSystem_Create);
    NiStream_RegisterLoader("NiPSysAirFieldAirFrictionCtlr", CreateNS_NiPSysAirFieldAirFrictionCtlr_Create);
    NiStream_RegisterLoader("NiPSysAirFieldInheritVelocityCtlr", CreateNS_NiPSysAirFieldInheritVelocityCtlr_Create);
    NiStream_RegisterLoader("NiPSysAirFieldModifier", CreateNS_NiPSysAirFieldModifier_Create);
    NiStream_RegisterLoader("NiPSysAirFieldSpreadCtlr", CreateNS_NiPSysAirFieldSpreadCtlr_Create);
    NiStream_RegisterLoader("NiPSysAgeDeathModifier", CreateNS_NiPSysAgeDeathModifier_Create);
    NiStream_RegisterLoader("NiPSysBombModifier", CreateNS_NiPSysBombModifier_Create);
    NiStream_RegisterLoader("NiPSysBoundUpdateModifier", CreateNS_NiPSysBoundUpdateModifier_Create);
    NiStream_RegisterLoader("NiPSysBoxEmitter", CreateNS_NiPSysBoxEmitter_Create);
    NiStream_RegisterLoader("NiPSysColliderManager", CreateNS_NiPSysColliderManager_Create);
    NiStream_RegisterLoader("NiPSysColorModifier", CreateNS_NiPSysColorModifier_Create);
    NiStream_RegisterLoader("NiPSysCylinderEmitter", CreateNS_NiPSysCylinderEmitter_Create);
    NiStream_RegisterLoader("NiPSysData", CreateNS_NiPSysData_Create);
    NiStream_RegisterLoader("NiPSysDragFieldModifier", CreateNS_NiPSysDragFieldModifier_Create);
    NiStream_RegisterLoader("NiPSysDragModifier", CreateNS_NiPSysDragModifier_Create);
    NiStream_RegisterLoader("NiPSysEmitterCtlr", CreateNS_NiPSysEmitterCtlr_Create);
    NiStream_RegisterLoader("NiPSysEmitterCtlrData", CreateNS_NiPSysEmitterCtlrData_Create);
    NiStream_RegisterLoader("NiPSysEmitterDeclinationCtlr", CreateNS_NiPSysEmitterDeclinationCtlr_Create);
    NiStream_RegisterLoader("NiPSysEmitterDeclinationVarCtlr", CreateNS_NiPSysEmitterDeclinationVarCtlr_Create);
    NiStream_RegisterLoader("NiPSysEmitterInitialRadiusCtlr", CreateNS_NiPSysEmitterInitialRadiusCtlr_Create);
    NiStream_RegisterLoader("NiPSysEmitterLifeSpanCtlr", CreateNS_NiPSysEmitterLifeSpanCtlr_Create);
    NiStream_RegisterLoader("NiPSysEmitterPlanarAngleCtlr", CreateNS_NiPSysEmitterPlanarAngleCtlr_Create);
    NiStream_RegisterLoader("NiPSysEmitterPlanarAngleVarCtlr", CreateNS_NiPSysEmitterPlanarAngleVarCtlr_Create);
    NiStream_RegisterLoader("NiPSysEmitterSpeedCtlr", CreateNS_NiPSysEmitterSpeedCtlr_Create);
    NiStream_RegisterLoader("NiPSysFieldAttenuationCtlr", CreateNS_NiPSysFieldAttenuationCtlr_Create);
    NiStream_RegisterLoader("NiPSysFieldMagnitudeCtlr", CreateNS_NiPSysFieldMagnitudeCtlr_Create);
    NiStream_RegisterLoader("NiPSysFieldMaxDistanceCtlr", CreateNS_NiPSysFieldMaxDistanceCtlr_Create);
    NiStream_RegisterLoader("NiPSysGravityModifier", CreateNS_NiPSysGravityModifier_Create);
    NiStream_RegisterLoader("NiPSysGravityFieldModifier", CreateNS_NiPSysGravityFieldModifier_Create);
    NiStream_RegisterLoader("NiPSysGravityStrengthCtlr", CreateNS_NiPSysGravityStrengthCtlr_Create);
    NiStream_RegisterLoader("NiPSysGrowFadeModifier", CreateNS_NiPSysGrowFadeModifier_Create);
    NiStream_RegisterLoader("NiPSysInitialRotAngleCtlr", CreateNS_NiPSysInitialRotAngleCtlr_Create);
    NiStream_RegisterLoader("NiPSysInitialRotAngleVarCtlr", CreateNS_NiPSysInitialRotAngleVarCtlr_Create);
    NiStream_RegisterLoader("NiPSysInitialRotSpeedCtlr", CreateNS_NiPSysInitialRotSpeedCtlr_Create);
    NiStream_RegisterLoader("NiPSysInitialRotSpeedVarCtlr", CreateNS_NiPSysInitialRotSpeedVarCtlr_Create);
    NiStream_RegisterLoader("NiPSysMeshEmitter", CreateNS_NiPSysMeshEmitter_Create);
    NiStream_RegisterLoader("NiPSysMeshUpdateModifier", CreateNS_NiPSysMeshUpdateModifier_Create);
    NiStream_RegisterLoader("NiPSysModifierActiveCtlr", CreateNS_NiPSysModifierActiveCtlr_Create);
    NiStream_RegisterLoader("NiPSysPlanarCollider", CreateNS_NiPSysPlanarCollider_Create);
    NiStream_RegisterLoader("NiPSysPositionModifier", CreateNS_NiPSysPositionModifier_Create);
    NiStream_RegisterLoader("NiPSysRadialFieldModifier", CreateNS_NiPSysRadialFieldModifier_Create);
    NiStream_RegisterLoader("NiPSysResetOnLoopCtlr", CreateNS_NiPSysResetOnLoopCtlr_Create);
    NiStream_RegisterLoader("NiPSysRotationModifier", CreateNS_NiPSysRotationModifier_Create);
    NiStream_RegisterLoader("NiPSysSpawnModifier", CreateNS_NiPSysSpawnModifier_Create);
    NiStream_RegisterLoader("NiPSysSphereEmitter", CreateNS_NiPSysSphereEmitter_Create);
    NiStream_RegisterLoader("NiPSysSphericalCollider", CreateNS_NiPSysSphericalCollider_Create);
    NiStream_RegisterLoader("NiPSysTurbulenceFieldModifier", CreateNS_NiPSysTurbulenceFieldModifier_Create);
    NiStream_RegisterLoader("NiPSysUpdateCtlr", CreateNS_NiPSysUpdateCtlr_Create);
    NiStream_RegisterLoader("NiPSysVortexFieldModifier", CreateNS_NiPSysVortexFieldModifier_Create);
    NiStream_RegisterLoader("BSStripParticleSystem", CreateNS_BSStripParticleSystem_Create);
    NiStream_RegisterLoader("BSStripPSysData", CreateNS_BSStripPSysData_Create);
    NiStream_RegisterLoader("BSPSysHavokUpdateModifier", CreateNS_BSPSysHavokUpdateModifier_Create);
    NiStream_RegisterLoader("BSPSysRecycleBoundModifier", CreateNS_BSPSysRecycleBoundModifier_Create);
    NiStream_RegisterLoader("BSPSysInheritVelocityModifier", CreateNS_BSPSysInheritVelocityModifier_Create);
}
}   // namespace ns_NiParticleSDM_Init

// @f4 0x141c61ee0  gamebryo/corelibs/niparticle/NiParticleSDM.cpp:153
extern bool NiParticleSDM_ms_bInitialized;
void NiStream_UnregisterLoader(const char* typeName);

// src: reasoned from the particle class names and the cleared registration flag.
void UnregisterParticleTypes()
{
    if (!NiParticleSDM_ms_bInitialized)
        return;

    NiParticleSDM_ms_bInitialized = false;
    NiStream_UnregisterLoader("NiMeshParticleSystem");
    NiStream_UnregisterLoader("NiMeshPSysData");
    NiStream_UnregisterLoader("NiParticleSystem");
    NiStream_UnregisterLoader("NiPSysAirFieldAirFrictionCtlr");
    NiStream_UnregisterLoader("NiPSysAirFieldInheritVelocityCtlr");
    NiStream_UnregisterLoader("NiPSysAirFieldModifier");
    NiStream_UnregisterLoader("NiPSysAirFieldSpreadCtlr");
    NiStream_UnregisterLoader("NiPSysAgeDeathModifier");
    NiStream_UnregisterLoader("NiPSysBombModifier");
    NiStream_UnregisterLoader("NiPSysBoundUpdateModifier");
    NiStream_UnregisterLoader("NiPSysBoxEmitter");
    NiStream_UnregisterLoader("NiPSysColliderManager");
    NiStream_UnregisterLoader("NiPSysColorModifier");
    NiStream_UnregisterLoader("NiPSysCylinderEmitter");
    NiStream_UnregisterLoader("NiPSysData");
    NiStream_UnregisterLoader("NiPSysDragFieldModifier");
    NiStream_UnregisterLoader("NiPSysDragModifier");
    NiStream_UnregisterLoader("NiPSysEmitterCtlr");
    NiStream_UnregisterLoader("NiPSysEmitterCtlrData");
    NiStream_UnregisterLoader("NiPSysEmitterDeclinationCtlr");
    NiStream_UnregisterLoader("NiPSysEmitterDeclinationVarCtlr");
    NiStream_UnregisterLoader("NiPSysEmitterInitialRadiusCtlr");
    NiStream_UnregisterLoader("NiPSysEmitterLifeSpanCtlr");
    NiStream_UnregisterLoader("NiPSysEmitterPlanarAngleCtlr");
    NiStream_UnregisterLoader("NiPSysEmitterPlanarAngleVarCtlr");
    NiStream_UnregisterLoader("NiPSysEmitterSpeedCtlr");
    NiStream_UnregisterLoader("NiPSysFieldAttenuationCtlr");
    NiStream_UnregisterLoader("NiPSysFieldMagnitudeCtlr");
    NiStream_UnregisterLoader("NiPSysFieldMaxDistanceCtlr");
    NiStream_UnregisterLoader("NiPSysGravityModifier");
    NiStream_UnregisterLoader("NiPSysGravityFieldModifier");
    NiStream_UnregisterLoader("NiPSysGravityStrengthCtlr");
    NiStream_UnregisterLoader("NiPSysGrowFadeModifier");
    NiStream_UnregisterLoader("NiPSysInitialRotAngleCtlr");
    NiStream_UnregisterLoader("NiPSysInitialRotAngleVarCtlr");
    NiStream_UnregisterLoader("NiPSysInitialRotSpeedCtlr");
    NiStream_UnregisterLoader("NiPSysInitialRotSpeedVarCtlr");
    NiStream_UnregisterLoader("NiPSysMeshEmitter");
    NiStream_UnregisterLoader("NiPSysMeshUpdateModifier");
    NiStream_UnregisterLoader("NiPSysModifierActiveCtlr");
    NiStream_UnregisterLoader("NiPSysPlanarCollider");
    NiStream_UnregisterLoader("NiPSysPositionModifier");
    NiStream_UnregisterLoader("NiPSysRadialFieldModifier");
    NiStream_UnregisterLoader("NiPSysResetOnLoopCtlr");
    NiStream_UnregisterLoader("NiPSysRotationModifier");
    NiStream_UnregisterLoader("NiPSysSpawnModifier");
    NiStream_UnregisterLoader("NiPSysSphereEmitter");
    NiStream_UnregisterLoader("NiPSysSphericalCollider");
    NiStream_UnregisterLoader("NiPSysTurbulenceFieldModifier");
    NiStream_UnregisterLoader("NiPSysUpdateCtlr");
    NiStream_UnregisterLoader("NiPSysVortexFieldModifier");
    NiStream_UnregisterLoader("BSPSysHavokUpdateModifier");
    NiStream_UnregisterLoader("BSPSysRecycleBoundModifier");
    NiStream_UnregisterLoader("BSPSysInheritVelocityModifier");
}
