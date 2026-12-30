#include "f4_common.h"

class MemoryManager;
void operator delete(void* apMemory);

// The engine's memory manager singleton lives in a static buffer that is set up on first use.
extern char MemoryManager_Instance_cbuffer[];           // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;     // MemoryManager uiinitFence

class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// The game replaces the global operator delete with the memory manager's.
inline void operator delete(void* apMemory)
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}

#include <string>

// FaceGen binary file reader (only what this function needs).
class FutBinaryFileC {
public:
    FutBinaryFileC(const std::string& aFileName);
    virtual ~FutBinaryFileC();

    bool isCorrectFileId(const std::string& aFileName);

    std::string m_fileName;
    std::string m_fileId;
};

// src: PC_PDB_2019 0x14292f1c0
bool fanIsFgFile(const std::string& fname)
{
    FutBinaryFileC bfile(std::string("FRFG0001"));
    return bfile.isCorrectFileId(fname);
}
