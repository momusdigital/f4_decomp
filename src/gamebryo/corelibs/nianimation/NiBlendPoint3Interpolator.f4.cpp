// Functions of gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "NiObject.h"
#include "types/NiCloningProcess.h"
#include "types/MemoryManager.h"
#include "types/NiBlendPoint3Interpolator.h"

// @f4 0x141c322f0  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.cpp:142
namespace ns_NiBlendPoint3Interpolator_CreateClone {
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
// src: PC_PDB_2019 0x141c322f0
class NiBlendInterpolator:public NiObject{public:void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void CopyMembers(NiBlendInterpolator*,NiCloningProcess&);protected:NiBlendInterpolator();};class NiPoint3{public:float x,y,z;NiPoint3(const NiPoint3&o):x(o.x),y(o.y),z(o.z){}};extern NiPoint3 NiInterpolator_INVALID_POINT3;class NiBlendPoint3Interpolator:public NiBlendInterpolator{public:NiPoint3 m_kPoint3Value;bool m_bValidValue;NiBlendPoint3Interpolator():m_kPoint3Value(NiInterpolator_INVALID_POINT3),m_bValidValue(false){}virtual ~NiBlendPoint3Interpolator();virtual NiObject*CreateClone(NiCloningProcess&);};
NiObject* NiBlendPoint3Interpolator::CreateClone(NiCloningProcess&kCloning){Tag tag(0x74);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void*memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NiBlendPoint3Interpolator),0,false);NiBlendPoint3Interpolator*result=memory?new(memory)NiBlendPoint3Interpolator:0;CopyMembers(result,kCloning);result->m_kPoint3Value=m_kPoint3Value;result->m_bValidValue=m_bValidValue;return result;}
}   // namespace ns_NiBlendPoint3Interpolator_CreateClone

// @f4 0x141c32570  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.cpp:157

extern uint8_t NiBlendPoint3Interpolator_vftable;
extern float NiInterpolator_INVALID_POINT3;
extern float NiInterpolator_INVALID_POINT3_y;
extern float NiInterpolator_INVALID_POINT3_z;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;

uint8_t NiBlendInterpolator_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141c32570
NiObject * NiBlendPoint3Interpolator::CreateObject()
{
    uint8_t *self;
    bool v3;

    v3 = MemoryManager_Instance_uiinitFence != 2;
    MemoryContextScope ctx0(0x74);
    if (v3) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    self = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x58, 0, false)));
    if (self != (uint8_t *)0x0) {
        NiBlendInterpolator_ctor(self);
        *(uint8_t ***)self = (uint8_t **)(&NiBlendPoint3Interpolator_vftable);
        *(float *)(self + 0x48) = NiInterpolator_INVALID_POINT3;
        *(float *)(self + 0x4c) = NiInterpolator_INVALID_POINT3_y;
        *(float *)(self + 0x50) = NiInterpolator_INVALID_POINT3_z;
        self[0x54] = (uint8_t)0x0;
    }
    return (NiObject *)(self);
}
