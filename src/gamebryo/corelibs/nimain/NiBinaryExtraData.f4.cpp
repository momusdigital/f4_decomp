// Functions of gamebryo/corelibs/nimain/NiBinaryExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stddef.h>
#include "NiObject.h"

// @f4 0x141bcfd80  gamebryo/corelibs/nimain/NiBinaryExtraData.cpp:25
namespace ns_NiBinaryExtraData_CreateClone {
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
extern void* NiBinaryExtraData_vftable[];
struct Base_NiExtraData_ctor {void** vtable;char fields[0x10];Base_NiExtraData_ctor();};
extern void* NiMalloc_uint64(size_t);extern int (*imp_memcpy_s)(void*,size_t,const void*,size_t);
struct NiBinaryExtraData:Base_NiExtraData_ctor {void* data;unsigned count;NiBinaryExtraData(){count=0;vtable=NiBinaryExtraData_vftable;data=0;}static void* operator new(size_t n){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(n,0,false);}void NiExtraData_CopyMembers(NiBinaryExtraData*,void*);NiBinaryExtraData* NiBinaryExtraData_CreateClone(void*);};
NiBinaryExtraData* NiBinaryExtraData::NiBinaryExtraData_CreateClone(void* kCloning){Context context(0x3c);NiBinaryExtraData* result=new NiBinaryExtraData;NiExtraData_CopyMembers(result,kCloning);if(count){result->data=NiMalloc_uint64(count);imp_memcpy_s(result->data,count,data,count);result->count=count;}else{result->count=0;result->data=0;}return result;}
}   // namespace ns_NiBinaryExtraData_CreateClone

// @f4 0x141bd0080  gamebryo/corelibs/nimain/NiBinaryExtraData.cpp:50
namespace ns_NiBinaryExtraData_CreateObject {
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
class NiBinaryExtraData : public NiExtraData {
public:
    NiBinaryExtraData() : m_uiSize(0) { m_pcBinaryData = 0; }
    static NiObject* CreateObject();

    void* m_pcBinaryData;  // src: reasoned (+0x18)
    uint32_t m_uiSize;  // src: reasoned (+0x20)
    uint32_t unk024;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bd0080
NiObject* NiBinaryExtraData::CreateObject()
{
    MemoryContextScope context(0x3C);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(NiBinaryExtraData), 0, false);
    if (memory) {
        return new (memory) NiBinaryExtraData;
    }
    return 0;
}
}   // namespace ns_NiBinaryExtraData_CreateObject
