// Functions of shared/tesforms/gameplay/BGSStandardSoundDef in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "CHUNK_ID.h"

// @f4 0x1404c1c10  shared/tesforms/gameplay/BGSStandardSoundDef.cpp:160
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apBuffer, uint32_t auiSize);
};

class TESConditionItem;
class TESCondition
{
public:
    void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    TESCondition();
    void Load(TESFile* apFile);

    TESConditionItem* pHead;
};

namespace BSResource
{
    struct ID
    {
        ID(const char* apPath);

        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
        ID& operator=(const ID& arOther) { uiFile = arOther.uiFile; uiExt = arOther.uiExt; uiDir = arOther.uiDir; return *this; }
    };

    const char* PrepareName(char* apOut, uint32_t auiOutSize, const char* apIn, const char* apPrefix);

    struct PreparedName
    {
        PreparedName(const char* apIn, const char* apPrefix)
        {
            pName = PrepareName(cBuffer, sizeof(cBuffer), apIn, apPrefix);
        }

        operator const char*() const { return pName; }

        char cBuffer[260];
        const char* pName;
    };
}

template <class T, class AllocatorT = BSTArrayHeapAllocator>
class BSTArray : public AllocatorT, public BSTArrayBase
{
public:
    void Add(const T& arItem)
    {
        uint32_t uiIndex;
        {
            BSTArrayAllocatorFunctor<AllocatorT> functor(this);
            uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        }
        T* pDest = static_cast<T*>(this->data) + uiIndex;
        if (pDest)
            *pDest = arItem;
    }
};

class BGSSoundOutput;

class BGSSoundDescriptor
{
public:
    virtual ~BGSSoundDescriptor();
    virtual void Load(TESFile* apFile);

    uint8_t aDescriptorData[0x10]; // +0x08..+0x17
};

class BGSStandardSoundDef : public BGSSoundDescriptor
{
public:
    struct SoundPlaybackCharacteristics
    {
        uint64_t uiReserved;   // +0x30
        uint8_t aData[6];      // +0x38
    };

    virtual void Load(TESFile* apFile);

    BSTArray<BSResource::ID, BSTArrayHeapAllocator> FileA; // +0x18
    SoundPlaybackCharacteristics Playback;                 // +0x30
    TESCondition* pConditions;                             // +0x40
    BGSSoundOutput* pOutputModel;                          // +0x48
    uint32_t uiFlags;                                      // +0x50
    uint32_t uiLastResolvedTo;                             // +0x54
};

// src: PC_PDB_2019 0x1404c1c10
void BGSStandardSoundDef::Load(TESFile* apFile)
{
    for (CHUNK_ID eChunk = apFile->GetTESChunk(); static_cast<int>(eChunk) != 0; eChunk = apFile->GetTESChunk())
    {
        switch (static_cast<int>(eChunk))
        {
        case 0x41445443: // CTDA
            if (!pConditions)
                pConditions = new TESCondition();
            pConditions->Load(apFile);
            break;

        case 0x4D414E41: // ANAM
        {
            char cFileName[260];
            if (apFile->GetChunkData(cFileName, sizeof(cFileName)))
            {
                BSResource::PreparedName pmessage(cFileName, "sound\\");
                FileA.Add(BSResource::ID(pmessage));
            }
            break;
        }

        case 0x4D414E47: // GNAM
        case 0x4D414E53: // SNAM
            BGSSoundDescriptor::Load(apFile);
            break;

        case 0x4D414E46: // FNAM
            apFile->GetChunkData(&uiFlags, sizeof(uiFlags));
            if (uiFlags & 0x10)
            {
                uiFlags ^= 0x10;
                uiFlags |= 0x800;
            }
            if (uiFlags & (1u << 25))
            {
                uiFlags ^= (1u << 25);
                uiFlags |= (1u << 12);
            }
            if (uiFlags & (1u << 26))
            {
                uiFlags ^= (1u << 26);
                uiFlags |= (1u << 13);
            }
            break;

        case 0x4D414E4C: // LNAM
            apFile->GetChunkData(&uiFlags, sizeof(uiFlags));
            break;

        case 0x4D414E42: // BNAM
            apFile->GetChunkData(Playback.aData, sizeof(Playback.aData));
            break;

        case 0x4D414E4F: // ONAM
        {
            uint32_t uioutputID = 0;
            apFile->GetChunkData(&uioutputID, sizeof(uioutputID));
            pOutputModel = reinterpret_cast<BGSSoundOutput*>(static_cast<uintptr_t>(uioutputID));
            break;
        }
        }

        if (!apFile->NextChunk())
            break;
    }
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
