// Functions of gamebryo/corelibs/nimain/NiTriStripsData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141bd6910  gamebryo/corelibs/nimain/NiTriStripsData.cpp:250
namespace ns_NiTriStripsData_CreateObject {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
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
class NiTriBasedGeomData : public NiObject {
protected:
    // NiTriBasedGeomData::NiTriBasedGeomData  // src: PC_PDB_2019 0x141bdb180
    NiTriBasedGeomData();
    uint8_t pad010[0x70];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiTriStripsData : public NiTriBasedGeomData {
public:
    NiTriStripsData() : m_usStrips(0), m_pusStripLengths(0), m_pusStripLists(0) {}
    static NiObject* CreateObject();

    uint16_t m_usStrips;  // src: reasoned (+0x80)
    uint8_t unk082;  // src: reasoned (not set by the constructor)
    uint8_t unk083;  // src: reasoned (not set by the constructor)
    uint32_t unk084;  // src: reasoned (not set by the constructor)
    void* m_pusStripLengths;  // src: reasoned (+0x88)
    void* m_pusStripLists;  // src: reasoned (+0x90)
    uint64_t unk098;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bd6910
NiObject* NiTriStripsData::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().Allocate(sizeof(NiTriStripsData), 0, false);
    if (memory) {
        return new (memory) NiTriStripsData;
    }
    return 0;
}
}   // namespace ns_NiTriStripsData_CreateObject

// @f4 0x141bd6ea0  gamebryo/corelibs/nimain/NiTriStripsData.cpp:149
namespace ns_NiTriStripsData_dtor {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void NiFree(void* p);

struct SharedBlock
{
    char pad00[0x18];
    int refCount;                   // 0x18
};

class NiTriStripsData;
SharedBlock* NiObject_GetGroup(NiTriStripsData* data) throw();
void NiObjectGroup_dtor(SharedBlock* block) throw();

class NiGeometryData_NiTriBasedGeomData_dtor
{
public:
    virtual ~NiGeometryData_NiTriBasedGeomData_dtor();

    char pad08[0x88 - 8];
    void* field88;                  // 0x88
    void* field90;                  // 0x90
};

// src: RTTI (class name)
class NiTriStripsData : public NiGeometryData_NiTriBasedGeomData_dtor
{
public:
    virtual ~NiTriStripsData();
};

static inline void ReleaseBlock(SharedBlock* block)
{
    if (--block->refCount == 0)
    {
        NiObjectGroup_dtor(block);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(block, false);
    }
}

NiTriStripsData::~NiTriStripsData()
{
    if (NiObject_GetGroup(this))
    {
        ReleaseBlock(NiObject_GetGroup(this));
        ReleaseBlock(NiObject_GetGroup(this));
    }
    else
    {
        NiFree(field88);
        NiFree(field90);
    }
}
}   // namespace ns_NiTriStripsData_dtor
