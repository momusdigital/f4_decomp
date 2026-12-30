#include "MemoryManager.h"
#include "TESForm.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/BGSChangeFlags.h"
#include "types/ScrapHeap.h"
#include "types/BGSSaveLoadFile.h"
#include "types/BGSNumericIDIndex.h"



// src: PC_PDB_2019
enum SIZE_TYPE {
    SIZE_TYPE_8 = 0,
    SIZE_TYPE_16 = 1,
    SIZE_TYPE_32 = 2
};


// src: PC_PDB_2019
class BGSSaveLoadManager {
public:
    bool GetSimulatedMode() const { return bSimulatedMode; }

protected:
    char unk00[0x3C];
    bool bSimulatedMode;
};

extern BGSSaveLoadManager* pSaveLoadManager;

// src: PC_PDB_2019 0x140cd9e20, 0x140cd9e40, 0x140cd9e60
SIZE_TYPE GetSizeTypeForSize(uint32_t auiSize);
uint32_t GetSizeTypeSize(SIZE_TYPE aeSizeType);
void SaveGameSizeToFile(BGSSaveLoadFile* apFile, uint32_t aiSize, SIZE_TYPE aeSizeType);

namespace BGSSaveLoadUtilities {
    // src: PC_PDB_2019 0x140cff640
    uint32_t CompressBuffer(void* apInputBuffer, uint32_t auiInputBufferSize, void* apOutputBuffer, uint32_t auiOutputBufferSize);

    // src: PC_PDB_2019 0x140ce20c0, 0x140ce2690
    template <uint32_t TSize>
    class ScrapBuffer {
    public:
        ScrapBuffer(uint32_t auiSize)
        {
            if (auiSize > TSize) {
                pBuffer = static_cast<char*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(auiSize, 8));
            } else {
                pBuffer = InternalBuffer;
            }
        }

        ~ScrapBuffer()
        {
            if (pBuffer != InternalBuffer) {
                MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pBuffer);
            }
        }

        operator char*() { return pBuffer; }

    protected:
        char InternalBuffer[TSize];
        char* pBuffer;
    };
}


// src: PC_PDB_2019
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    uint32_t GetDataSize() const { return iBufferPosition; }
    const BGSSaveLoadBuffer& GetBuffer() const { return Buffer; }

protected:
    BGSSaveLoadBuffer Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

#pragma pack(push, 1)


// src: PC_PDB_2019 0x140d098a0
struct BGSSaveLoadFormInfo {
    void SetSizeType(SIZE_TYPE aeSizeType)
    {
        cData = (cData & 0x3F) | static_cast<unsigned char>(aeSizeType << 6);
    }

    unsigned char cData;
};

// src: PC_PDB_2019
struct BGSSaveLoadFormHeader {
    BGSNumericIDIndex FormIDIndex;
    BGSChangeFlags iChangeFlags;
    BGSSaveLoadFormInfo FormInfo;
    unsigned char cVersion;
};
#pragma pack(pop)

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    void Save(BGSSaveLoadFile* apFile, bool aCompress);

protected:
    BGSSaveLoadFormHeader Header;
    TESForm* pForm;
};

// src: PC_PDB_2019 0x140d09340
// src: fnv ext/fnv_decomp/src/fallout/misc/saveload/bgssaveformbuffer.cpp:110
void BGSSaveFormBuffer::Save(BGSSaveLoadFile* apFile, bool aCompress)
{
    uint32_t uiSize = GetDataSize();
    SIZE_TYPE eSizeType = GetSizeTypeForSize(uiSize);
    Header.FormInfo.SetSizeType(eSizeType);
    apFile->Write(&Header, sizeof(BGSSaveLoadFormHeader));

    if (pSaveLoadManager->GetSimulatedMode()) {
        apFile->Write(nullptr, uiSize + 2 * GetSizeTypeSize(eSizeType));
    } else if (aCompress) {
        BGSSaveLoadBuffer kBuffer = GetBuffer();
        BGSSaveLoadUtilities::ScrapBuffer<4096> compressedBuffer(uiSize);
        uint32_t uiCompressedSize = BGSSaveLoadUtilities::CompressBuffer(kBuffer.pBuffer, uiSize, compressedBuffer, uiSize);
        uint32_t uiWriteSize = uiCompressedSize ? uiCompressedSize : uiSize;
        SaveGameSizeToFile(apFile, uiWriteSize, eSizeType);
        SaveGameSizeToFile(apFile, uiCompressedSize ? uiSize : 0, eSizeType);
        if (uiSize) {
            apFile->Write(uiCompressedSize ? compressedBuffer : kBuffer.pBuffer, uiWriteSize);
        }
    } else {
        SaveGameSizeToFile(apFile, uiSize, eSizeType);
        SaveGameSizeToFile(apFile, 0, eSizeType);
        if (uiSize) {
            apFile->Write(Buffer.pBuffer, uiSize);
        }
    }
}
