#include "f4_common.h"
#include "NiPoint3.h"
#include "types/RagDollBone.h"
#include "types/FORM.h"

// The engine heap.  src: f4decomp_symbols.json (MemoryManager members)
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

    friend void* operator new[](size_t auiSize, MemoryManager& arManager);
};

// The engine heap and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline void* operator new[](size_t auiSize, MemoryManager& arManager)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&arManager), &MemoryManager_Instance_uiinitFence);
    }
    return arManager.Allocate(auiSize, 0, false);
}

// A plugin chunk type.  src: PC_PDB_2019 (CHUNK_ID)
enum CHUNK_ID {
    CHUNK_XRGD = 0x44475258,
    CHUNK_XRGB = 0x42475258
};


// The thread-safe file map of a plugin file: a BSTHashMap<unsigned int, TESFile*>.  src: PC_PDB_2019 (48 bytes)
struct Unknown_FileMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;
};

// The plugin file being read.  src: PC_PDB_2019 TESFile, f4decomp_symbols.json (TESFile methods)
class BSFile;
class TESObjectCELL;
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);

    uint32_t m_lastError;
    TESFile* pThreadSafeParent;
    Unknown_FileMap ThreadSafeFileMap;
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    uint32_t m_currRefOffset;
    FORM m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};



// A stored ragdoll pose.  src: PC_PDB_2019 RagDollData
class RagDollData {
public:
    bool Load(TESFile* apFile);

    uint8_t iBoneCount;
    RagDollBone* pBoneArray;
    NiPoint3 Bip01Rot;
};

// Reads the bones of the pose and the root rotation.  src: PC_PDB_2019 0x1401e31b0
bool RagDollData::Load(TESFile* apFile)
{
    bool bResult = false;
    if (apFile->GetTESChunk() == CHUNK_XRGD) {
        uint32_t uiSize = apFile->m_actualChunkSize;
        iBoneCount = static_cast<uint8_t>(uiSize / sizeof(RagDollBone));
        if (uiSize % iBoneCount == 0) {
            pBoneArray = new (MemoryManager_Instance_cbuffer) RagDollBone[iBoneCount];
            apFile->GetChunkData(pBoneArray, uiSize);
            bResult = true;
        } else {
            iBoneCount = 0;
        }
    }
    if (apFile->GetTESChunk() == CHUNK_XRGB) {
        apFile->GetChunkData(&Bip01Rot, sizeof(NiPoint3));
        return true;
    }
    return bResult;
}
