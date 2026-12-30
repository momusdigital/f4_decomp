// Functions of gamebryo/corelibs/nicollision/NiCollision in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <algorithm>
#include <array>
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141bf32b0  gamebryo/corelibs/nicollision/nicollision.cpp:46
namespace ns_NiCollisionConvert_ConvertToSphereBV_Fast {

extern float NiCollisionConvert_ms_kSphereABV_m_kSphere_m_fRadius;
extern float NiCollisionConvert_ms_kSphereABV_m_kSphere_m_kCenter_x;
extern float NiCollisionConvert_ms_kSphereABV_m_kSphere_m_kCenter_y;
extern float NiCollisionConvert_ms_kSphereABV_m_kSphere_m_kCenter_z;
extern uint8_t NiCollisionConvert_ms_kSphereABV;

void* NiCollisionConvert_ConvertToSphereBV_Fast(float fRadius, const NiPoint3& kCenter)
{
    NiCollisionConvert_ms_kSphereABV_m_kSphere_m_fRadius = fRadius;
    NiCollisionConvert_ms_kSphereABV_m_kSphere_m_kCenter_x = kCenter.x;
    NiCollisionConvert_ms_kSphereABV_m_kSphere_m_kCenter_y = kCenter.y;
    NiCollisionConvert_ms_kSphereABV_m_kSphere_m_kCenter_z = kCenter.z;
    return &NiCollisionConvert_ms_kSphereABV;
}
}   // namespace ns_NiCollisionConvert_ConvertToSphereBV_Fast

// @f4 0x141bf32f0  gamebryo/corelibs/nicollision/nicollision.cpp:55
namespace ns_NiCollisionConvert_ConvertToSphereBV_Safe {
struct Point{float x,y,z;};
struct Record {void* table;int x,y,z;float value;Record* NiSphereBV_ctor(float scale,const Point* point);};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*,int*);
extern const Point NiPoint3_ZERO;
Record* NiCollisionConvert_ConvertToSphereBV_Safe(float fRadius,const int* kCenter)
{
    if(MemoryManager_Instance_uiinitFence!=2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
    void* memory=MemoryManager_Instance_cbuffer.Allocate(24,0,false);
    Record* record;
    if(memory)
        record=static_cast<Record*>(memory)->NiSphereBV_ctor(1.0f,&NiPoint3_ZERO);
    else record=0;
    record->value=fRadius;
    record->x=kCenter[0];record->y=kCenter[1];record->z=kCenter[2];
    return record;
}
}   // namespace ns_NiCollisionConvert_ConvertToSphereBV_Safe

// @f4 0x142af0740  gamebryo/corelibs/nicollision/nicollision.cpp:41
namespace ns_init_NiCollisionConvert_ms_kSphereABV {
extern unsigned char NiPoint3_ZERO[];
extern unsigned char NiCollisionConvert_ms_kSphereABV[];
void NiSphereBV_ctor(void*, float, void*);
void atexit_atonexit(void (*)());
void atexit_NiCollisionConvert_ms_kSphereABV();

void init_NiCollisionConvert_ms_kSphereABV()
{
    NiSphereBV_ctor(NiCollisionConvert_ms_kSphereABV, 1.0f, NiPoint3_ZERO);
    atexit_atonexit(atexit_NiCollisionConvert_ms_kSphereABV);
}
}   // namespace ns_init_NiCollisionConvert_ms_kSphereABV

// @f4 0x142bfe1b0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char NiBoundingVolume_vftable;
extern void* NiCollisionConvert_ms_kSphereABV;

void atexit_NiCollisionConvert_ms_kSphereABV()
{
    NiCollisionConvert_ms_kSphereABV = &NiBoundingVolume_vftable;
}
