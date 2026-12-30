// Functions of gamebryo/corelibs/nimain/NiVectorExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "NiObject.h"

// @f4 0x141bd7db0  gamebryo/corelibs/nimain/NiVectorExtraData.cpp:57
// src: checked FO4 clone template; target RTTI identifies NiVectorExtraData. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Clone;struct Ctor_NiExtraData_ctor{virtual ~Ctor_NiExtraData_ctor();void* field8;void* field10;Ctor_NiExtraData_ctor();void NiExtraData_CopyMembers(Ctor_NiExtraData_ctor*,Clone*);};struct NiVectorExtraData:Ctor_NiExtraData_ctor{float x,y,z,w;NiVectorExtraData(){x=y=z=w=0.f;}virtual ~NiVectorExtraData();NiVectorExtraData* CreateClone(Clone&);};
NiVectorExtraData* NiVectorExtraData::CreateClone(Clone& clone){Tag tag(0x3c);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NiVectorExtraData),0,false);NiVectorExtraData* result=memory?new(memory)NiVectorExtraData:0;NiExtraData_CopyMembers(result,&clone);result->x=x;result->y=y;result->z=z;result->w=w;return result;}

// @f4 0x141bd80a0  gamebryo/corelibs/nimain/NiVectorExtraData.cpp:75
namespace ns_NiVectorExtraData_CreateObject {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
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

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
// src: RTTI
class NiExtraData : public NiObject {
public:
    // NiExtraData::NiExtraData  // src: PC_PDB_2019 0x141b965e0
    NiExtraData();
    uint8_t pad010[0x8];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiVectorExtraData : public NiExtraData {
public:
    NiVectorExtraData() { field020 = 0; field024 = 0.0f; field018 = 0; }
    static NiObject* CreateObject();

    void* field018;  // src: reasoned (+0x18)
    uint32_t field020;  // src: reasoned (+0x20)
    float field024;  // src: reasoned (+0x24)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bd80a0
NiObject* NiVectorExtraData::CreateObject()
{
    MemoryContextScope context(0x3C);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(NiVectorExtraData), 0, false);
    if (memory) {
        return new (memory) NiVectorExtraData;
    }
    return 0;
}
}   // namespace ns_NiVectorExtraData_CreateObject
