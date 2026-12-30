// Functions of game/savegame/buffers/BGSSaveGameBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "shared/BGSSaveLoadBuffer.h"

// @f4 0x140d0a110  game/savegame/buffers/BGSSaveGameBuffer.cpp:302
// The thread's current memory context (the TLS slot AutoMemContext switches).
extern __declspec(thread) int etMemContextS;

// MemoryManager's singleton storage and its init fence (data_names: cbuffer, uiinitFence).
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

// The save/load manager; only the flag read here is used.
struct SaveLoadState
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    int unk38;
    bool unk3C;
};
extern SaveLoadState* pSaveLoadManager;


class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void ExpandBuffer(unsigned int auiMinSize);

    BGSSaveLoadBuffer Buffer;      // 08
    unsigned int iBufferSize;      // 10
    unsigned int iBufferPosition;  // 14
};

enum MEM_CONTEXT
{
    MC_SAVELOAD = 0x58
};

// Switches the thread's memory context for the lifetime of the object.  src: PC_PDB_2019 (constructor 0x1400078e0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abPush, const char* apFile, int aiLine)
    {
        eOldContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

// src: PC_PDB_2019 0x140d0a110
void BGSSaveGameBuffer::ExpandBuffer(unsigned int auiMinSize)
{
    if (auiMinSize > iBufferSize)
    {
        AutoMemContext context(MC_SAVELOAD, true, 0, 0);

        unsigned int uiOldSize = iBufferSize;
        BGSSaveLoadBuffer kOldBuffer = Buffer;
        if (uiOldSize < auiMinSize)
        {
            unsigned int uiNewSize = uiOldSize;
            do
            {
                unsigned int uiGrowth;
                if (uiNewSize > 0x4000)
                    uiGrowth = 0x4000;
                else
                    uiGrowth = (uiNewSize < 0x400) ? 0x400 : uiNewSize;
                uiNewSize += uiGrowth;
            } while (uiNewSize < auiMinSize);
            iBufferSize = uiNewSize;
        }

        if (!pSaveLoadManager->unk3C)
        {
            Buffer.AllocateBuffer(iBufferSize);
            if (kOldBuffer.pBuffer)
                memcpy(Buffer.pBuffer, kOldBuffer.pBuffer, uiOldSize);
            GetMemoryManager().Deallocate(kOldBuffer.pBuffer, false);
        }
    }
}
