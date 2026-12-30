// Functions of gamebryo/corelibs/nicollision/NiCollisionData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "NiObject.h"
#include "NiPoint3.h"
#include "types/NiCloningProcess.h"
#include "types/NiCollisionObject.h"

// @f4 0x141bdfec0  gamebryo/corelibs/nicollision/NiCollisionData.cpp:711
namespace ns_NiCollisionData_CreateClone {
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
// src: PC_PDB_2019 0x141bdfec0
class NiBoundingVolume{public:virtual void LoadBinary();virtual void SaveBinary();virtual void slot2();virtual void Type();virtual void WhichObjectIntersect();virtual void UpdateWorldData();virtual void Create();virtual NiBoundingVolume*Clone();};class NiCollisionData:public NiCollisionObject{public:NiPoint3 m_kLocalVelocity,m_kWorldVelocity;int m_ePropagationMode,m_eCollisionMode;NiBoundingVolume*m_pkModelABV;NiBoundingVolume*m_pkWorldABV;void*m_pkOBBRoot;void*m_pfnCollideCallback;void*m_pvCollideCallbackData;NiPoint3*m_pkWorldVertex,*m_pkWorldNormal;bool m_bWorldVerticesNeedUpdate,m_bWorldNormalsNeedUpdate;unsigned short m_usNumVertices,m_usNumTriangles;bool m_bAuxCallbacks;void SetModelSpaceABV(NiBoundingVolume*);virtual NiObject*CreateClone(NiCloningProcess&);protected:NiCollisionData();};
NiObject* NiCollisionData::CreateClone(NiCloningProcess&kCloning){Tag tag(0x3b);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void*memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NiCollisionData),0,false);NiCollisionData*result=memory?new(memory)NiCollisionData:0;CopyMembers(result,kCloning);result->m_ePropagationMode=m_ePropagationMode;result->m_eCollisionMode=m_eCollisionMode;if(m_pkModelABV)result->SetModelSpaceABV(m_pkModelABV->Clone());return result;}
}   // namespace ns_NiCollisionData_CreateClone

// @f4 0x141be0280  gamebryo/corelibs/nicollision/NiCollisionData.cpp:747
namespace ns_NiCollisionData_CreateObject {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects.  src: RTTI
// src: RTTI
class NiCollisionData : public NiObject {
public:
    // NiCollisionData::NiCollisionData  // src: modding community (Buffout 4 PDB)
    NiCollisionData* NiCollisionData_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiCollisionData::CreateObject()
{
    MemoryContextScope context(59);
    void* memory = GetMemoryManager().Allocate(0x78, 0, false);  // sizeof(NiCollisionData)
    if (memory) {
        return static_cast<NiCollisionData*>(memory)->NiCollisionData_ctor();
    }
    return 0;
}
}   // namespace ns_NiCollisionData_CreateObject
