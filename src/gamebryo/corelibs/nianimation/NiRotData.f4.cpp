// Functions of gamebryo/corelibs/nianimation/NiRotData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "types/NiRotKey.h"

// @f4 0x141c44840  gamebryo/corelibs/nianimation/NiRotData.cpp:108
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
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

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
class NiObject {
public:
    virtual ~NiObject();
protected:
    // NiObject::NiObject  // src: PC_PDB_2019 0x141b94ee0
    NiObject();
    uint32_t refCount;
};

// src: RTTI
class NiRotData : public NiObject {
public:
    NiRotData() : m_uiNumKeys(0), m_pkKeys(0), m_eType(0), m_ucKeySize(0) {}
    static NiObject* CreateObject();

    uint32_t m_uiNumKeys;  // src: reasoned (+0x10)
    uint32_t unk014;  // src: reasoned (not set by the constructor)
    NiRotKey* m_pkKeys;  // src: reasoned (+0x18)
    uint32_t m_eType;  // src: reasoned (+0x20)
    uint8_t m_ucKeySize;  // src: reasoned (+0x24)
    uint8_t unk025;  // src: reasoned (not set by the constructor)
    uint8_t unk026;  // src: reasoned (not set by the constructor)
    uint8_t unk027;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c44840
NiObject* NiRotData::CreateObject()
{
    MemoryContextScope context(0x74);
    void* memory = GetMemoryManager().Allocate(sizeof(NiRotData), 0, false);
    if (memory) {
        return new (memory) NiRotData;
    }
    return 0;
}
