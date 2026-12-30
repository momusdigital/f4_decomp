#include "MemoryManager.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "types/ScrapHeap.h"
#include "types/BGSSaveGameBuffer.h"
#include "types/BGSSaveFormBuffer.h"


// Game unit BGSSaveLoadStructs.obj builds without /EHsc (pdb.json unit_flags); throw() suppresses pack /EHsc unwind frame.
template <unsigned SIZE> class ScrapBuffer {
public:
    ScrapBuffer(unsigned int auiSize) throw() {
        if (auiSize > SIZE)
            pBuffer = static_cast<char *>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(auiSize, 8));
        else
            pBuffer = acBuffer;
    }
    ~ScrapBuffer() throw() {
        if (pBuffer != acBuffer)
            MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pBuffer);
    }
    char *GetBuffer() const throw() { return pBuffer; }

    char acBuffer[SIZE];
    char *pBuffer;
};

namespace BGSSaveLoadUtilities {
unsigned int CompressBuffer(void *apInputBuffer, unsigned int auiInputBufferSize, void *apOutputBuffer,
                            unsigned int auiOutputBufferSize) throw();
}




class BGSSaveLoadStatsMap {
public:
    unsigned int GetCompressedSize(const BGSSaveFormBuffer &arSaveFormBuffer);
};

// src: PC_PDB_2019 0x140d01e00
unsigned int BGSSaveLoadStatsMap::GetCompressedSize(const BGSSaveFormBuffer &arSaveFormBuffer) {
    BGSSaveLoadBuffer buffer = arSaveFormBuffer.Buffer;
    unsigned int uiBufferSize = arSaveFormBuffer.iBufferPosition;
    ScrapBuffer<0x1000> compressedBuffer(uiBufferSize);
    unsigned int uiCompressedSize =
        BGSSaveLoadUtilities::CompressBuffer(buffer.pBuffer, uiBufferSize, compressedBuffer.GetBuffer(), uiBufferSize);
    if (!uiCompressedSize)
        uiCompressedSize = arSaveFormBuffer.iBufferPosition;
    return uiCompressedSize;
}
