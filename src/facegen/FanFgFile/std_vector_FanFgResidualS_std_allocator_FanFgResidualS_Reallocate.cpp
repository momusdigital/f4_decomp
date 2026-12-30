#include "f4_common.h"
#define _HAS_EXCEPTIONS 0
#include <vector>

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// The engine routes global new/delete to its MemoryManager in this unit.
inline void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
inline void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

// src: PC_PDB_2019 (class name)
template <class T>
class FR2MatrixVTC {
public:
    ~FR2MatrixVTC();

    T* pData;
    uint64_t uiRows;
    uint64_t uiCols;
    uint64_t uiCapacity;
};

// src: PC_PDB_2019 (class name).  Reasoned fields: a header word, then four residual matrices.
struct FanFgResidualS {
    uint64_t uiHeader;
    FR2MatrixVTC<float> kResiduals[4];
};

// src: PC_PDB_2019 0x142933570
template void std::vector<FanFgResidualS>::_Reallocate(size_t);
