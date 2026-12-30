#include "f4_common.h"
#include "types/ScrapHeap.h"

// Storage of the memory manager singleton and its initialisation state (2 = ready).
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();

    static MemoryManager& GetInstance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

namespace BGSSaveLoadUtilities
{
    template <unsigned int SIZE>
    class ScrapBuffer
    {
    public:
        ScrapBuffer(unsigned int auiSize);

        char InternalBuffer[SIZE];
        char* pBuffer;
    };

    // src: PC_PDB_2019 0x140ce20c0
    template <>
    ScrapBuffer<4096>::ScrapBuffer(unsigned int auiSize)
    {
        if (auiSize > 4096)
            pBuffer = static_cast<char*>(MemoryManager::GetInstance().GetThreadScrapHeap()->Allocate(auiSize, 8));
        else
            pBuffer = InternalBuffer;
    }
}
