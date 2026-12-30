#include "f4_common.h"
#include "types/FanFgFileDataS.h"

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

// FaceGen units route the global heap to the game's memory manager.
inline void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
inline void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

#include <string>

// src: PC_PDB_2019 (class and member names)
class FutBinaryFileC {
public:
    explicit FutBinaryFileC(const std::string& fileType);
    virtual ~FutBinaryFileC();
    virtual bool openForRead(const std::string& fname);

    uint8_t pad08[0x50 - 0x08];
};

// src: PC_PDB_2019 (struct name)

bool fanReadFgFile(FutBinaryFileC& ff, FanFgFileDataS& fgData);

// src: PC_PDB_2019 0x14292f990
bool fanReadFgFile(const std::string& fname, FanFgFileDataS& fgData)
{
    FutBinaryFileC file(std::string("FRFG0001"));
    const bool bOpened = file.openForRead(fname);
    if (bOpened)
        fanReadFgFile(file, fgData);
    return bOpened;
}
