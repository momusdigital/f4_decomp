#include "f4_common.h"

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

enum PTYPE { PTYPE_DUMMY };

class TESPackage
{
public:
    char pad00[0x24];
    char type;
};

class ActorPackageData
{
public:
    virtual ~ActorPackageData();
    static ActorPackageData* CreateActorPackageData(TESPackage* apPack);
    static ActorPackageData* CreateActorPackageDataFromType(PTYPE type) throw();
};

class CustomActorPackageData : public ActorPackageData
{
public:
    CustomActorPackageData(TESPackage* apPack) throw();
    char pad[0x20];
};

inline void* operator new(size_t, void* p, int) throw() { return p; }

// src: PC_PDB_2019 0x140e228f0
ActorPackageData* ActorPackageData::CreateActorPackageData(TESPackage* apPack)
{
    ScopedMemoryContext scope(0x65);
    if (apPack->type != 0x12)
        return CreateActorPackageDataFromType((PTYPE)apPack->type);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x28, 0, false);
    return memory ? new (memory, 0) CustomActorPackageData(apPack) : 0;
}
