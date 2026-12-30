// Functions of shared/ai/BGSProcedureUseIdleMarker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x14070b5e0  bssystem/bstcreatefactory.h:110
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ParameterArray
{
    ParameterArray() { bPointerMode = false; }

    UnkArray ParametersA;
    bool bPointerMode;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray unk08;
    uint32_t uiFlags;
    uint64_t pFlagOverrides;
};

class BGSProcedureUseIdleMarker : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureUseIdleMarker();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureUseIdleMarker_IProcedure_Create()
{
    return new BGSProcedureUseIdleMarker();
}
