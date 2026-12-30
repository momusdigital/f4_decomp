// src: PC_PDB_2019 0x140d077f0
#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "types/ScrapHeap.h"
#include "types/BGSLoadFormData.h"

class BGSSaveFormBuffer;

// Memory context tag used while save/load buffers are allocated.
enum MEM_CONTEXT
{
    MC_GAME_SAVELOAD = 0x58
};

// Sets the calling thread's allocation context for the lifetime of the object.
class AutoMemContext
{
public:
    void Enter(uint32_t aContext)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = aContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    uint32_t iOldMemContext;
};


// Releases a block that came from the general heap.
inline void BSFree(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

// Plain heap buffer owned by a save or load object.
class BGSSaveLoadBuffer
{
public:
    void Free()
    {
        BSFree(pBuffer);
        pBuffer = 0;
    }

    char* pBuffer;
};

// Buffer taken from the calling thread's scrap heap.
class BGSSaveLoadScrapBuffer
{
public:
    BGSSaveLoadScrapBuffer() : pBuffer(0), pScrapHeap(0), uiSize(0) {}

    void AllocateBuffer(unsigned int auiSize)
    {
        if (auiSize)
        {
            AutoMemContext memContext;
            memContext.Enter(MC_GAME_SAVELOAD);
            uiSize = auiSize;
            pScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
            pBuffer = static_cast<char*>(pScrapHeap->Allocate(auiSize, 8));
            memContext.Leave();
        }
    }

    // Allocates room for auiSize bytes and fills it from apSource.
    void CopyFrom(const char* apSource, unsigned int auiSize)
    {
        AllocateBuffer(auiSize);
        memcpy_s(pBuffer, auiSize, apSource, auiSize);
    }

    char* pBuffer;
    ScrapHeap* pScrapHeap;
    unsigned int uiSize;
};

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    virtual unsigned char GetVersion();
    void SetBuffer(const BGSSaveLoadScrapBuffer& arBuffer, unsigned int aiSize, unsigned int aiPosition);

    BGSSaveLoadScrapBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};


class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// Pointer to a sub-buffer's payload bytes; converts to the plain pointer
// for the buffer routines that read the payload.
struct DataPtr
{
    char* p;
    operator char*() const { return p; }
    char& operator[](unsigned int aiIndex) const { return p[aiIndex]; }
};

class BGSLoadGameSubBuffer
{
public:
    void CreateLoadFormData(BGSLoadFormBuffer& arBuffer, TESForm* apForm);

    BGSSaveLoadBuffer Buffer;
};

unsigned int LoadVariableSizedValueFromBuffer(char* apBuffer, unsigned int& ariVariableValue);

void BGSLoadGameSubBuffer::CreateLoadFormData(BGSLoadFormBuffer& arBuffer, TESForm* apForm)
{
    AutoMemContext memContext;
    memContext.Enter(MC_GAME_SAVELOAD);

    DataPtr pData = { Buffer.pBuffer };
    arBuffer.pForm = apForm;
    arBuffer.cVersion = static_cast<unsigned char>(pData[0]);

    unsigned int isize = 0;
    const unsigned int uiDataOffset = LoadVariableSizedValueFromBuffer(pData + 1, isize) + 1;

    BGSSaveLoadScrapBuffer newBuffer;
    newBuffer.CopyFrom(pData + uiDataOffset, isize);
    arBuffer.SetBuffer(newBuffer, isize, 0);

    Buffer.Free();
    memContext.Leave();
}
