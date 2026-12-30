#include "f4_common.h"
#include "types/BGSPerkEntry.h"
#include "types/TESConditionItem.h"
#include "types/EntryPointPerkEntryData.h"

// The engine heap.  src: f4decomp_symbols.json (MemoryManager members)
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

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

inline void operator delete[](void* apMemory, MemoryManager& arManager)
{
    arManager.Deallocate(apMemory, false);
}

// A plugin chunk type.  src: PC_PDB_2019 (CHUNK_ID)
enum CHUNK_ID {
    CHUNK_DATA = 0x41544144,
    CHUNK_PRKC = 0x434b5250,
    CHUNK_CTDA = 0x41445443,
    CHUNK_EPFT = 0x54465045,
    CHUNK_EPFD = 0x44465045,
    CHUNK_EPF2 = 0x32465045,
    CHUNK_EPF3 = 0x33465045,
    CHUNK_EPFB = 0x42465045,
    CHUNK_SCDA = 0x41444353,
    CHUNK_SCTX = 0x58544353,
    CHUNK_QNAM = 0x4d414e51,
    CHUNK_SCHR = 0x52484353,
    CHUNK_SCRO = 0x4f524353,
    CHUNK_SCRV = 0x56524353,
    CHUNK_SLSD = 0x44534c53,
    CHUNK_SCVR = 0x52564353,
    CHUNK_PRKF = 0x464b5250
};

// The plugin file being read.  src: f4decomp_symbols.json (TESFile), PC_PDB_2019 (m_actualChunkSize)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);

    uint64_t unk000;
    uint64_t pThreadSafeParent;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t ThreadSafeFileMap_pTerminator;
    uint64_t unk030;
    uint64_t ThreadSafeFileMap_pTable;
    uint64_t spPageCache_pPtr;
    uint64_t m_pLockedFile;
    uint64_t m_pFile;
    uint64_t pFormUserDataBitArray;
    uint64_t pFormVersionBitArray;
    uint64_t pFormIDBitArray;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t m_pBuffer;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t m_pCurrCell;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint32_t unk2b0;
    CHUNK_ID m_currentchunkID;
    uint32_t m_actualChunkSize;
};

class BGSPerk;

// A list of conditions.  src: PC_PDB_2019 TESCondition, f4decomp_symbols.json (members)
class TESCondition {
public:
    TESCondition();
    ~TESCondition();

    void Load(TESFile* apFile);

    TESConditionItem* pHead;
};

// The kind of data an entry point function takes.  src: PC_PDB_2019 (BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA)
// The values are not used here.
class BGSEntryPointFunctionData {
public:
    enum ENTRY_POINT_FUNCTION_DATA {
        Unknown_FunctionDataInvalid = 0
    };

    static BGSEntryPointFunctionData* CreateFunctionDataOfType(ENTRY_POINT_FUNCTION_DATA aeType, BGSPerk* apPerk, uint16_t ausIndex);
    bool Load(TESFile* apFile);
};



// A perk entry that runs a function at an entry point.  src: PC_PDB_2019 BGSEntryPointPerkEntry
class BGSEntryPointPerkEntry : public BGSPerkEntry {
public:
    bool Load(TESFile* apFile);

    EntryPointPerkEntryData Data;
    BGSEntryPointFunctionData* pFunctionData;
    TESCondition* pConditionsArray;
    BGSPerk* pParent;
};

// Reads the entry: its entry point data, its condition lists, and its function and the function's data.
// src: PC_PDB_2019 0x14056ffc0
bool BGSEntryPointPerkEntry::Load(TESFile* apFile)
{
    uint8_t ccurrentConditionsIndex = 0;
    bool bResult = true;
    do {
        if (!bResult) {
            break;
        }
        CHUNK_ID eChunk = apFile->GetTESChunk();
        if (!eChunk) {
            break;
        }
        switch (eChunk) {
        case CHUNK_DATA:
            bResult = apFile->m_actualChunkSize == 3;
            if (bResult) {
                apFile->GetChunkData(&Data, apFile->m_actualChunkSize);
                pConditionsArray = new (MemoryManager_Instance_cbuffer) TESCondition[Data.cNumConditions];
            }
            break;
        case CHUNK_PRKC:
            apFile->GetChunkData(&ccurrentConditionsIndex, 1);
            break;
        case CHUNK_CTDA:
            bResult = pConditionsArray != nullptr;
            if (bResult) {
                pConditionsArray[ccurrentConditionsIndex].Load(apFile);
            }
            break;
        case CHUNK_EPFT: {
            uint8_t cfunctionDataType = 0;
            bResult = apFile->m_actualChunkSize == 1;
            if (bResult) {
                apFile->GetChunkData(&cfunctionDataType, 1);
                pFunctionData = BGSEntryPointFunctionData::CreateFunctionDataOfType(static_cast<BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA>(cfunctionDataType), pParent, 0xffff);
                bResult = pFunctionData != nullptr;
            }
            break;
        }
        case CHUNK_EPFD:
        case CHUNK_EPF2:
        case CHUNK_EPF3:
        case CHUNK_EPFB:
        case CHUNK_SCDA:
        case CHUNK_SCTX:
        case CHUNK_QNAM:
        case CHUNK_SCHR:
        case CHUNK_SCRO:
        case CHUNK_SCRV:
        case CHUNK_SLSD:
        case CHUNK_SCVR:
            bResult = pFunctionData != nullptr;
            if (bResult) {
                bResult = pFunctionData->Load(apFile);
            }
            break;
        case CHUNK_PRKF:
            return bResult;
        }
    } while (apFile->NextChunk());
    return bResult;
}
