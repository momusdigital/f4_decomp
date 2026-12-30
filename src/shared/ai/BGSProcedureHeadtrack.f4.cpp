// Functions of shared/ai/BGSProcedureHeadtrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "types/BGSPackageFlagOverrides.h"

// @f4 0x140010cf0  shared/ai/BGSProcedure.h:140
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(char* buffer, uint32_t* initFence);
void MemoryManager_Deallocate(char* buffer, void* ptr, bool aligned);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

inline void FreeMemory(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, false);
}


class IProcedure
{
public:
    virtual ~IProcedure() {}
};

class BGSProcedureBase : public IProcedure
{
public:
    struct ParameterArray
    {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
        uint64_t extra;

        ~ParameterArray()
        {
            if (allocator.data != 0)
            {
                allocator.Deallocate();
                base.size = 0;
            }
            BSTArrayBase_dtor(&base);
            BSTArrayHeapAllocator_dtor(&allocator);
        }
    };

    ParameterArray Parameters;
    uint32_t uiFlags;
    BGSPackageFlagOverrides* pFlagOverrides;

    virtual ~BGSProcedureBase();
};

// src: PC_PDB_2019 0x140010cf0
BGSProcedureBase::~BGSProcedureBase()
{
    FreeMemory(pFlagOverrides);
}
