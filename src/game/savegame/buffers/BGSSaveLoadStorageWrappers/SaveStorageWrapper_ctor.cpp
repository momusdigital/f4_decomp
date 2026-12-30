#include "f4_common.h"
#include <memory>
#include "types/BGSSaveLoadFile.h"

// src: PC_PDB_2019 0x140d0a370


namespace BSStorageDefs { class StreamBuffer; }

namespace MemoryManager
{
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(unsigned long long auiSize, unsigned long long auiAlign);
        ~AutoScrapBuffer();
        void* pBuffer;
    };
}

namespace BSStorageDefs
{
    class StreamBuffer
    {
    public:
        StreamBuffer(unsigned long long auiSize, unsigned long long auiAlign)
            : uiSize(auiSize), buffer(auiSize, auiAlign), pBuffer(buffer.pBuffer) {}
        unsigned long long uiSize;
        MemoryManager::AutoScrapBuffer buffer;
        void* pBuffer;
    };
}

extern "C"
{
    void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);
    void* MemoryManager_Allocate(char* apBuffer, unsigned long long auiSize, unsigned int auiAlign, bool abUnknown);
    void MemoryManager_Deallocate(char* apBuffer, void* apMemory, bool abAligned);
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
}

inline void* operator new(size_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, auiSize, 0, false);
}

inline void operator delete(void* apMemory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apMemory, false);
}


class BSStorageFlags
{
public:
    BSStorageFlags() : m_uiUnk08(0) {}

    unsigned int m_uiUnk08;  // 0x08
    unsigned int m_uiUnk0c;  // 0x0c
};

class BSStorage
{
public:
    BSStorage() { m_bHasBuffer = false; }
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();

    BSStorageFlags m_flags;                                  // 0x08
    std::unique_ptr<BSStorageDefs::StreamBuffer> m_upBuffer; // 0x10
    bool m_bHasBuffer;                                       // 0x18
};

class SaveStorageWrapper : public BSStorage
{
public:
    SaveStorageWrapper(BGSSaveLoadFile& arFile) throw();
    virtual ~SaveStorageWrapper();
    virtual long Cancel();
    virtual int Write(unsigned long long auiSize, const unsigned char* apData);

    BGSSaveLoadFile& rFile;              // 0x20
    unsigned int uiStartingFilePosition; // 0x28
};

SaveStorageWrapper::SaveStorageWrapper(BGSSaveLoadFile& arFile) throw()
    : rFile(arFile)
    , uiStartingFilePosition(arFile.GetFilePosition())
{
    std::unique_ptr<BSStorageDefs::StreamBuffer> upbuffer(new BSStorageDefs::StreamBuffer(0x500000, 8));
    m_upBuffer = std::move(upbuffer);
    m_bHasBuffer = (m_upBuffer != nullptr);
}
