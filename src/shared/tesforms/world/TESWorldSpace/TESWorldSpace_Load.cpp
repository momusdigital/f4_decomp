#include "NiPoint2.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <new>
#include <string.h>
#include "types/TESObjectCELL.h"
#include "types/TESClimate.h"
#include "types/TESWaterForm.h"
#include "types/BGSLightingTemplate.h"
#include "types/BGSMusicType.h"
#include "types/BGSEncounterZone.h"
#include "types/BGSLocation.h"
#include "types/BGSTerrainManager.h"
#include "types/TESFullName.h"
#include "types/TESTexture.h"
#include "types/BGSLargeRefData.h"

class TESFile;
class TESWorldSpace;

extern __declspec(thread) unsigned int etMemContextS;
extern bool bDisableLargeRefs_uValue_str;

struct MemoryContext {
    unsigned int uiPrevious;
    MemoryContext(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContext() { etMemContextS = uiPrevious; }
};

class TESFile {
public:
    char fileState[0x2b4];
    int m_currentchunkID;                  // +0x2b4
    unsigned int m_actualChunkSize;        // +0x2b8
    unsigned int filePad2bc;
    unsigned int uiFileOffset;             // +0x2c0
};

namespace BGSMod {
namespace Template {
class Items;
}
}





extern int TESFile_GetTESForm(TESFile *self);
extern bool TESFile_GetMaster(TESFile const *self);
extern void TESForm_LoadForm(TESForm *self, TESFile *apFile);
extern void TESForm_SetInitialized(TESForm *self, bool abInit);
extern int TESFile_GetTESChunk(TESFile *self);
extern bool TESFile_GetChunkData_uint(TESFile *self, void *apData, unsigned int auiMaxSize);
extern void TESForm_LoadVMData(TESForm const *self, TESFile *apFile);
extern void TESFullName_LoadFullNameChunk(TESFullName *apFullName, TESFile *apFile);
extern void BGSLargeRefData_LoadChunk(BGSLargeRefData *self, TESFile *apFile);
extern void TESTexture_SetTextureName(TESTexture *self, char const *apTextureName);
extern void TESTexture_LoadTextureChunk(TESTexture *apTexture, TESFile *apFile);
extern void TESForm_LoadSoundTagComponent(TESForm *self, TESFile *apFile);
extern void BGSMod_Template_Items_Load(BGSMod::Template::Items *self, TESFile *apFile);
extern bool TESFile_NextChunk(TESFile *self);
extern bool TESForm_IsDefaultForm(TESForm const *self);
extern void BGSLargeRefData_ClearAllOverlapData(BGSLargeRefData *self);
extern void BSTScatterTableBase_dtor_int_TESObjectCELL(void *apTable);
extern void BSTScatterTableBase_ctor_TESObjectCELL(void *apTable, unsigned int auiSize);

struct WorldCellMap {
    unsigned long long mapPad;
    struct Table {
        unsigned int tablePad;
        unsigned int uiSize;               // map +0x0c
        unsigned int uiFree;               // map +0x10
        char tableRest[0x1c];
    } table;
    WorldCellMap(unsigned int auiSize) { BSTScatterTableBase_ctor_TESObjectCELL(&table, auiSize); }
    ~WorldCellMap() { BSTScatterTableBase_dtor_int_TESObjectCELL(&table); }
};

class TESWorldSpace : public TESForm, public TESFullName, public TESTexture {
public:
    struct OFFSET_DATA {
        unsigned int *pCellFileOffsets;    // +0x00
        unsigned int *pCellSizes;          // +0x08
        NiPoint2 MinimumCoords;            // +0x10
        NiPoint2 MaximumCoords;            // +0x18
        unsigned int uiFileOffset;         // +0x20
    };

    virtual bool Load(TESFile *apFile);

    WorldCellMap CellMap;                  // +0x040
    TESObjectCELL *pPersistentCell;        // +0x070
    BGSTerrainManager *pTerrainManager;    // +0x078
    TESClimate *pClimate;                  // +0x080
    unsigned char cFlags;                  // +0x088
    unsigned short sParentUseFlags;        // +0x08a
    unsigned char cWorldFlags;             // +0x08c
    short FixedCenter[2];                  // +0x08e
    char worldData098[0xf0];
    TESWorldSpace *pParentWorld;           // +0x188
    BGSLightingTemplate *pLightingTemplate;// +0x190
    TESWaterForm *pWorldWater;             // +0x198
    TESWaterForm *pLODWater;               // +0x1a0
    float fLODWaterHeight;                 // +0x1a8
    char WorldMapData[0x10];               // +0x1ac
    char WorldMapOffsetData[0x10];         // +0x1bc
    BGSMusicType *pMusicType;              // +0x1d0
    NiPoint2 MinimumCoords;                // +0x1d8
    NiPoint2 MaximumCoords;                // +0x1e0
    char worldData1e8[0x30];
    float fDefaultLandHeight;              // +0x218
    float fDefaultWaterHeight;             // +0x21c
    float fDistantLODMult;                 // +0x220
    BGSEncounterZone *pEncounterZone;      // +0x228
    BGSLocation *pLocation;                // +0x230
    TESTexture CanopyShadowTexture;        // +0x238
    TESTexture WaterEnvMap;                // +0x248
    BGSLargeRefData LargeRefData;          // +0x258
    float fNorthRotation;                  // +0x2b8
    char LvlDataCellStartX;                // +0x2bc
    char LvlDataCellStartY;                // +0x2bd
    unsigned char LvlDataCellWidthX;       // +0x2be
    unsigned char LvlDataCellWidthY;       // +0x2bf
    unsigned char *pLvlDataCellA;          // +0x2c0
    unsigned char *pMaxHeightData;         // +0x2c8

protected:
    OFFSET_DATA *CreateOffsetData(TESFile *apFile);
};

// src: PC_PDB_2019 0x140490d50
bool TESWorldSpace::Load(TESFile *apFile)
{
    MemoryContext kContext(0x68);
    if (static_cast<unsigned char>(TESFile_GetTESForm(apFile)) != 0x4a)
        return false;
    if (TESFile_GetMaster(apFile))
        CreateOffsetData(apFile)->uiFileOffset = apFile->uiFileOffset;
    TESForm_LoadForm(this, apFile);
    TESForm_SetInitialized(this, false);
    int iChunk = TESFile_GetTESChunk(apFile);
    while (iChunk) {
        switch (iChunk) {
        case 0x334d414e: {
            unsigned int uitempint = 0;
            TESFile_GetChunkData_uint(apFile, &uitempint, 4);
            pLODWater = reinterpret_cast<TESWaterForm *>(static_cast<uintptr_t>(uitempint));
            break;
        }
        case 0x324d414e: {
            unsigned int uitempint = 0;
            TESFile_GetChunkData_uint(apFile, &uitempint, 4);
            pWorldWater = reinterpret_cast<TESWaterForm *>(static_cast<uintptr_t>(uitempint));
            break;
        }
        case 0x304d414e: {
            NiPoint2 tmpCoords;
            TESFile_GetChunkData_uint(apFile, &tmpCoords, 8);
            MinimumCoords.x = MinimumCoords.x < tmpCoords.x ? MinimumCoords.x : tmpCoords.x;
            MinimumCoords.y = MinimumCoords.y < tmpCoords.y ? MinimumCoords.y : tmpCoords.y;
            if (TESFile_GetMaster(apFile))
                CreateOffsetData(apFile)->MinimumCoords = tmpCoords;
            break;
        }
        case 0x344d414e: {
            float tempfloat = 0.0f;
            TESFile_GetChunkData_uint(apFile, &tempfloat, 4);
            fLODWaterHeight = tempfloat;
            break;
        }
        case 0x41544144:
            if (apFile->m_actualChunkSize == 4) {
                unsigned int uitempint = 0;
                TESFile_GetChunkData_uint(apFile, &uitempint, 4);
                cFlags = static_cast<unsigned char>(uitempint);
            } else {
                TESFile_GetChunkData_uint(apFile, &cFlags, 1);
            }
            break;
        case 0x414d414e:
            TESFile_GetChunkData_uint(apFile, &fDistantLODMult, 4);
            break;
        case 0x394d414e: {
            NiPoint2 tmpCoords;
            TESFile_GetChunkData_uint(apFile, &tmpCoords, 8);
            MaximumCoords.x = MaximumCoords.x > tmpCoords.x ? MaximumCoords.x : tmpCoords.x;
            MaximumCoords.y = MaximumCoords.y > tmpCoords.y ? MaximumCoords.y : tmpCoords.y;
            if (TESFile_GetMaster(apFile))
                CreateOffsetData(apFile)->MaximumCoords = tmpCoords;
            break;
        }
        case 0x44414d56:
            TESForm_LoadVMData(this, apFile);
            break;
        case 0x444e424f:
            LoadObjectBound(apFile);
            break;
        case 0x44494445: {
            MemoryContext kEditorContext(0x62);
            MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize, 8);
            char *pEditorID = static_cast<char *>(buffer.pPtr);
            TESFile_GetChunkData_uint(apFile, pEditorID, apFile->m_actualChunkSize);
            SetFormEditorID(pEditorID);
            break;
        }
        case 0x4c4c5546:
            TESFullName_LoadFullNameChunk(this, apFile);
            break;
        case 0x4d414e44: {
            float defdata[2];
            TESFile_GetChunkData_uint(apFile, defdata, 8);
            fDefaultLandHeight = defdata[0];
            fDefaultWaterHeight = defdata[1];
            break;
        }
        case 0x4d414e43: {
            unsigned int uitempint = 0;
            TESFile_GetChunkData_uint(apFile, &uitempint, 4);
            pClimate = reinterpret_cast<TESClimate *>(static_cast<uintptr_t>(uitempint));
            break;
        }
        case 0x4d414e4d:
            TESFile_GetChunkData_uint(apFile, WorldMapData, 0x10);
            break;
        case 0x4d414e52:
            BGSLargeRefData_LoadChunk(&LargeRefData, apFile);
            break;
        case 0x4d414e57: {
            unsigned int uitempint = 0;
            TESFile_GetChunkData_uint(apFile, &uitempint, 4);
            pParentWorld = reinterpret_cast<TESWorldSpace *>(static_cast<uintptr_t>(uitempint));
            if (!pParentWorld)
                sParentUseFlags = 0;
            sParentUseFlags = 0xffff;
            break;
        }
        case 0x4d414e50:
            TESFile_GetChunkData_uint(apFile, &sParentUseFlags, 2);
            break;
        case 0x4d414e4f:
            TESFile_GetChunkData_uint(apFile, WorldMapOffsetData, 0x10);
            break;
        case 0x4d414e5a: {
            unsigned int uitempint = 0;
            TESFile_GetChunkData_uint(apFile, &uitempint, 4);
            pMusicType = reinterpret_cast<BGSMusicType *>(static_cast<uintptr_t>(uitempint));
            break;
        }
        case 0x4d414e4e: {
            unsigned int uiSize = apFile->m_actualChunkSize;
            if (uiSize) {
                MemoryManager::AutoScrapBuffer buffer(uiSize, 8);
                char *pName = static_cast<char *>(buffer.pPtr);
                TESFile_GetChunkData_uint(apFile, pName, uiSize);
                TESTexture_SetTextureName(&CanopyShadowTexture, pName);
            }
            break;
        }
        case 0x4d445441:
            if (apFile->m_actualChunkSize == 4) {
                unsigned int uitempint = 0;
                TESFile_GetChunkData_uint(apFile, &uitempint, 4);
                cWorldFlags = static_cast<unsigned char>(uitempint);
            } else {
                TESFile_GetChunkData_uint(apFile, &cWorldFlags, 1);
            }
            break;
        case 0x4e4f4349:
            TESTexture_LoadTextureChunk(this, apFile);
            break;
        case 0x4e434c58: {
            unsigned int uitempint = 0;
            TESFile_GetChunkData_uint(apFile, &uitempint, 4);
            pLocation = reinterpret_cast<BGSLocation *>(static_cast<uintptr_t>(uitempint));
            break;
        }
        case 0x4d455758: {
            unsigned int uiSize = apFile->m_actualChunkSize;
            if (uiSize) {
                MemoryManager::AutoScrapBuffer buffer(uiSize, 8);
                char *pName = static_cast<char *>(buffer.pPtr);
                TESFile_GetChunkData_uint(apFile, pName, uiSize);
                TESTexture_SetTextureName(&WaterEnvMap, pName);
            }
            break;
        }
        case 0x4e525450:
            LoadPreviewTransform(apFile);
            break;
        case 0x50435453:
            TESForm_LoadSoundTagComponent(this, apFile);
            break;
        case 0x4e5a4558: {
            unsigned int uitempint = 0;
            TESFile_GetChunkData_uint(apFile, &uitempint, 4);
            pEncounterZone = reinterpret_cast<BGSEncounterZone *>(static_cast<uintptr_t>(uitempint));
            break;
        }
        case 0x504d544c: {
            unsigned int uitempint = 0;
            TESFile_GetChunkData_uint(apFile, &uitempint, 4);
            pLightingTemplate = reinterpret_cast<BGSLightingTemplate *>(static_cast<uintptr_t>(uitempint));
            break;
        }
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f: {
            BGSMod::Template::Items *pTemplate = GetObjectTemplate();
            if (pTemplate)
                BGSMod_Template_Items_Load(pTemplate, apFile);
            break;
        }
        case 0x5444484d: {
            unsigned int uiSize = apFile->m_actualChunkSize;
            pMaxHeightData = new unsigned char[uiSize];
            TESFile_GetChunkData_uint(apFile, pMaxHeightData, uiSize);
            break;
        }
        case 0x52544357:
            TESFile_GetChunkData_uint(apFile, FixedCenter, 4);
            break;
        case 0x5453464f: {
            unsigned int uiSize = apFile->m_actualChunkSize;
            if (uiSize) {
                unsigned int uiCount = uiSize / 4;
                OFFSET_DATA *pData = CreateOffsetData(apFile);
                if (pData->pCellFileOffsets)
                    delete[] pData->pCellFileOffsets;
                pData->pCellFileOffsets = new unsigned int[uiCount];
                TESFile_GetChunkData_uint(apFile, pData->pCellFileOffsets, uiCount * 4);
            }
            break;
        }
        case 0x5a534c43: {
            unsigned int uiSize = apFile->m_actualChunkSize;
            if (uiSize) {
                unsigned int uiCount = uiSize / 4;
                OFFSET_DATA *pData = CreateOffsetData(apFile);
                if (pData->pCellSizes)
                    delete[] pData->pCellSizes;
                pData->pCellSizes = new unsigned int[uiCount];
                TESFile_GetChunkData_uint(apFile, pData->pCellSizes, uiCount * 4);
            }
            break;
        }
        case 0x56454c57: {
            unsigned char ptemp[4];
            TESFile_GetChunkData_uint(apFile, ptemp, 4);
            LvlDataCellStartX = ptemp[0];
            LvlDataCellStartY = ptemp[1];
            LvlDataCellWidthX = ptemp[2];
            LvlDataCellWidthY = ptemp[3];
            unsigned int uiSize = LvlDataCellWidthY * LvlDataCellWidthX;
            pLvlDataCellA = static_cast<unsigned char *>(MemoryManager::Instance().Allocate(uiSize, 0, false));
            if (TESFile_NextChunk(apFile) && TESFile_GetTESChunk(apFile) == 0x56454c57) {
                if (apFile->m_actualChunkSize != uiSize)
                    memset(pLvlDataCellA, 0, uiSize);
                TESFile_GetChunkData_uint(apFile, pLvlDataCellA, uiSize);
            } else {
                memset(pLvlDataCellA, 0, uiSize);
            }
            break;
        }
        }
        if (!TESFile_NextChunk(apFile))
            break;
        iChunk = TESFile_GetTESChunk(apFile);
    }
    if (CellMap.table.uiSize - CellMap.table.uiFree == 0 && !(cFlags & 1)) {
        CellMap.~WorldCellMap();
        new (&CellMap) WorldCellMap(TESForm_IsDefaultForm(this) ? 0x2000 : 0x400);
    }
    if (bDisableLargeRefs_uValue_str)
        BGSLargeRefData_ClearAllOverlapData(&LargeRefData);
    return true;
}
