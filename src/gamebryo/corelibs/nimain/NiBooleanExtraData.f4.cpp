// Functions of gamebryo/corelibs/nimain/NiBooleanExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "NiObject.h"

// @f4 0x141bd0250  gamebryo/corelibs/nimain/NiBooleanExtraData.cpp:26
namespace ns_NiBooleanExtraData_CreateClone {
// src: checked FO4 clone template; target RTTI identifies NiBooleanExtraData. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Clone;struct Ctor_NiExtraData_ctor{virtual ~Ctor_NiExtraData_ctor();void* f8;void* f10;Ctor_NiExtraData_ctor();void NiExtraData_CopyMembers(Ctor_NiExtraData_ctor*,Clone*);};struct NiBooleanExtraData:Ctor_NiExtraData_ctor{unsigned char value;NiBooleanExtraData():value(0){}virtual ~NiBooleanExtraData();NiBooleanExtraData* CreateClone(Clone&);};
NiBooleanExtraData* NiBooleanExtraData::CreateClone(Clone& kCloning){Tag tag(0x3c);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NiBooleanExtraData),0,false);NiBooleanExtraData* result=memory?new(memory)NiBooleanExtraData:0;NiExtraData_CopyMembers(result,&kCloning);result->value=value;return result;}
}   // namespace ns_NiBooleanExtraData_CreateClone

// @f4 0x141bd0440  gamebryo/corelibs/nimain/NiBooleanExtraData.cpp:40
namespace ns_NiBooleanExtraData_CreateObject {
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


// src: RTTI
class NiExtraData : public NiObject {
public:
    // NiExtraData::NiExtraData  // src: PC_PDB_2019 0x141b965e0
    NiExtraData();
    uint8_t pad010[0x8];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiBooleanExtraData : public NiExtraData {
public:
    NiBooleanExtraData() : m_bValue(0) {}
    static NiObject* CreateObject();

    uint8_t m_bValue;  // src: reasoned (+0x18)
    uint8_t unk019;  // src: reasoned (not set by the constructor)
    uint8_t unk01a;  // src: reasoned (not set by the constructor)
    uint8_t unk01b;  // src: reasoned (not set by the constructor)
    uint32_t unk01c;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bd0440
NiObject* NiBooleanExtraData::CreateObject()
{
    MemoryContextScope context(0x3C);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(NiBooleanExtraData), 0, false);
    if (memory) {
        return new (memory) NiBooleanExtraData;
    }
    return 0;
}
}   // namespace ns_NiBooleanExtraData_CreateObject
