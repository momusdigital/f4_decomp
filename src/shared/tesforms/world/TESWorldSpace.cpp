// Functions of shared/tesforms/world/TESWorldSpace in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <string.h>
#include "BaseFormComponent.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include "BSSimpleList.h"
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <limits.h>
#include <math.h>
#include "Setting.h"
#include <stddef.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <windows.h>
#include <xmmintrin.h>
#include "shared/ArrayCount.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/DispatchSink.h"
#include "shared/DispatchView.h"
#include "shared/Dispatcher.h"
#include "shared/HashMap.h"
#include "shared/HashMapEntry.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTableCounts.h"
#include "shared/Visitor.h"
#include "shared/Form.h"
#include "shared/ScatterEntry.h"
#include "BSTArray_inst.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/NiColor.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "shared/FixedString.h"
#include "shared/Point3.h"
#include "BSHandleRefObject.h"
#include "TESFileContainer.h"
#include "shared/BGSLocalizedString.h"
#include "types/TESObjectCELL.h"
#include "types/FORM.h"
#include "types/TESFullName.h"
#include "types/TESTexture.h"
#include "types/BGSTerrainManager.h"
#include "types/TESClimate.h"
#include "types/TESRegionDataList.h"
#include "types/TESRegionPointList.h"
#include "types/TESWeather.h"
#include "types/WORLD_MAP_DATA.h"
#include "types/BGSLocation.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "Actor.h"
#include "enums/BSContainer.h"

// @f4 0x140490160  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESWorldSpace_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESWorldSpace_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESWorldSpace_lambda_3917b636_operator_call

// @f4 0x1404901b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWorldSpace_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESWorldSpace_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESWorldSpace_lambda_4b841932_operator_call

// @f4 0x140490220  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int TESWorldSpace_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x140490280  bsmain/Setting.h:728
namespace ns_TESWorldSpace_lambda_8070c6ed_operator_call {
// TESWorldSpace_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool ReadSetting(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t TESWorldSpace_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::TESWorldSpace_lambda_8070c6ed_operator_call(void* a_key, Item* apSetting)
{
    if (apSetting) {
        *result &= checker->ReadSetting(apSetting);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESWorldSpace_lambda_8070c6ed_operator_call

// @f4 0x140490800  shared/tesforms/world/TESWorldSpace.cpp:243
namespace ns_TESWorldSpace_InitializeData {
// addr: 0x140490800

// src: PC_PDB_2019 0x140490800 (stand-in layouts; offsets from PDB)
struct NiRefObject { virtual void Slot0(); virtual void DeleteThis(); long refCount; void DecRefCount() { uint32_t n = _InterlockedDecrement(&refCount); if (n == 0) DeleteThis(); } }; // src: reasoned
class FormBase { public: virtual void Slot0(); char pad[0x18]; };
class TESTexture { public: virtual void Slot0(); virtual void GetFormComponentType(); virtual void Clear(); char pad[8]; }; // src: reasoned

struct PortalPtr {
    static void Reset(NiRefObject*& p) {
        NiRefObject* g = p;
        if (g) {
            p = 0;
            g->DecRefCount();
        }
    }
};
#pragma pack(push,4)
class TESClimate;
class BGSLightingTemplate;
class TESWaterForm;
class BGSMusicType;
class BGSEncounterZone;
class BGSLocation;
class TESWorldSpace : public TESForm {
public:
    char pad20[0x60];            // 0x20..0x80
    TESClimate* pClimate;              // 0x80
    unsigned char cFlags;        // 0x88
    unsigned short sParentUseFlags; // 0x8a
    unsigned char cWorldFlags;   // 0x8c
    char pad8d[0x160 - 0x8d];
    NiRefObject* spPortalGraph; // 0x160
    void* pMultiboundRefMap;     // 0x168
    void* pRefMultiboundMap;     // 0x170
    char pad178[0x188 - 0x178];
    TESWorldSpace* pParentWorld;          // 0x188
    BGSLightingTemplate* pLightingTemplate;     // 0x190
    TESWaterForm* pWorldWater;           // 0x198
    TESWaterForm* pLODWater;             // 0x1a0
    float fLODWaterHeight;       // 0x1a8
    char pad1ac[0x1bc - 0x1ac];
    unsigned long long WorldMapOffset; // 0x1bc
    unsigned long long WorldMapOffset2; // 0x1c4
    char pad1cc[4];
    BGSMusicType* pMusicType;            // 0x1d0
    char pad1d8[0x218 - 0x1d8];
    float fDefaultLandHeight;    // 0x218
    float fDefaultWaterHeight;   // 0x21c
    float fDistantLODMult;       // 0x220
    char pad224[4];
    BGSEncounterZone* pEncounterZone;        // 0x228
    BGSLocation* pLocation;             // 0x230
    TESTexture CanopyShadowTexture; // 0x238
    TESTexture WaterEnvMap;  // 0x248
    char pad258[0x2b8 - 0x258];
    unsigned long long fNorthRotation; // 0x2b8 (float + level data bytes)
    void* pLvlDataCellA;         // 0x2c0

    void ClearSharableData();
    void InitializeData();

};
#pragma pack(pop)

void TESWorldSpace::InitializeData()
{
    pParentWorld = 0;
    pEncounterZone = 0;
    pLocation = 0;
    cFlags = 0;
    sParentUseFlags = 0;
    cWorldFlags = 0;
    if (!IsDefaultForm())
        cFlags |= 1;
    pClimate = 0;
    pWorldWater = 0;
    pLODWater = 0;
    fLODWaterHeight = 0;
    WorldMapOffset = 0x3f800000;
    WorldMapOffset2 = 0;
    ClearSharableData();
    pMusicType = 0;
    pLightingTemplate = 0;
    fDefaultLandHeight = -2048.0f;
    fDefaultWaterHeight = 0;
    PortalPtr::Reset(spPortalGraph);
    pMultiboundRefMap = 0;
    pRefMultiboundMap = 0;
    CanopyShadowTexture.Clear();
    WaterEnvMap.Clear();
    fNorthRotation = 0;
    fDistantLODMult = 1.0f;
    pLvlDataCellA = 0;
}
}   // namespace ns_TESWorldSpace_InitializeData

// @f4 0x140490910  shared/tesforms/world/TESWorldSpace.cpp:318
namespace ns_TESWorldSpace_ClearData {
// src: PC_PDB_2019 0x140490910

extern "C" {
void TESWorldSpace_ClearPortalGraph(void*);
void BSTScatterTableBase_dtor_BSPointerHandle_BSMultiBoundNode(void*);
void BSTScatterTableBase_dtor_BSMultiBoundNode_BSPointerHandle(void*);
void MemoryManager_UpdateInitState(void*, uint32_t*);
void MemoryManager_Deallocate(void*, void*, bool);
void BSTArrayHeapAllocator_Deallocate(void*);

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct BSPortalGraph {
    virtual void Dtor() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct ScatterHolder1 {
    uint64_t pad0;
    uint64_t table;
    ~ScatterHolder1() {
        BSTScatterTableBase_dtor_BSPointerHandle_BSMultiBoundNode(&table);
    }
    void operator delete(void* p) {
        MemoryManager_Deallocate(GetMemMgr(), p, false);
    }
};

struct ScatterHolder2 {
    uint64_t pad0;
    uint64_t table;
    ~ScatterHolder2() {
        BSTScatterTableBase_dtor_BSMultiBoundNode_BSPointerHandle(&table);
    }
    void operator delete(void* p) {
        MemoryManager_Deallocate(GetMemMgr(), p, false);
    }
};

struct TESWorldSpace {
    uint8_t pad0[0x148];
    struct Arr {
        void* data;
        uint32_t cap;
        uint32_t pad;
        uint32_t size;
        void Release() {
            if (data) {
                BSTArrayHeapAllocator_Deallocate(&data);
                size = 0;
            }
        }
    } arr;
    BSPortalGraph* spPortalGraph;
    ScatterHolder1* pMultiboundRefMap;
    ScatterHolder2* pRefMultiboundMap;
    uint8_t pad178[0x148];
    void* pLvlDataCellA;
    void* pMaxHeightData;
};

extern "C" void TESWorldSpace_ClearData(TESWorldSpace* self) {
    TESWorldSpace_ClearPortalGraph(self);

    BSPortalGraph* p = self->spPortalGraph;
    if (p) {
        self->spPortalGraph = 0;
        uint32_t newRefCount = _InterlockedDecrement(&p->refCount);
        if (newRefCount == 0) {
            p->DeleteThis();
        }
    }

    if (self->pMultiboundRefMap) {
        delete self->pMultiboundRefMap;
        self->pMultiboundRefMap = 0;
    }

    if (self->pRefMultiboundMap) {
        delete self->pRefMultiboundMap;
        self->pRefMultiboundMap = 0;
    }

    void* b1 = self->pLvlDataCellA;
    MemoryManager_Deallocate(GetMemMgr(), b1, false);
    self->pLvlDataCellA = 0;

    void* b2 = self->pMaxHeightData;
    MemoryManager_Deallocate(GetMemMgr(), b2, false);
    self->pMaxHeightData = 0;

    self->arr.Release();
}
}   // namespace ns_TESWorldSpace_ClearData

// @f4 0x140490a90  shared/tesforms/world/TESWorldSpace.cpp:772
namespace ns_TESWorldSpace_GetFormEditorID {
extern "C" {
    extern uint64_t str_empty;
}

struct TESWorldSpace {
    uint8_t unk00[0x208];
    uint64_t cEditorID_pString;
};

uint64_t TESWorldSpace_GetFormEditorID(const TESWorldSpace* self) {
    uint64_t rdx = self->cEditorID_pString;
    uint64_t rax = (uint64_t)&str_empty;

    if (rdx >= 1) {
        rax = rdx;
    }

    return rax;
}
}   // namespace ns_TESWorldSpace_GetFormEditorID

// @f4 0x140490ab0  shared/tesforms/world/TESWorldSpace.cpp:779
namespace ns_TESWorldSpace_SetFormEditorID {
struct BSString
{
    char* data;
    uint16_t length;
    uint16_t capacity;
};

struct TESWorldSpace
{
    unsigned char worldSpaceFields[0x208];
    BSString editorID;

    bool SetFormEditorID(const char* name);
};

extern __declspec(thread) int32_t etMemContextS;
bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BSString* string, const char* text, size_t limit);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

bool TESWorldSpace::SetFormEditorID(const char* apEditorID)
{
    AllocationContextScope context;
    context.Enter(0x62);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&editorID, apEditorID, 0);
    context.Leave();
    return true;
}
}   // namespace ns_TESWorldSpace_SetFormEditorID

// @f4 0x140491ef0  shared/tesforms/world/TESWorldSpace.cpp:1648
namespace ns_TESWorldSpace_FindCellInFile {
extern "C" {
extern uint32_t formEnumString_2_iFormString;
extern uint32_t formEnumString_63_iFormString;
extern uint32_t formEnumString_77_iFormString;
}

unsigned int PackCellBlockCoordinates(int aiX, int aiY);
unsigned int PackCellSubBlockCoordinates(int aiX, int aiY);

struct FileBlock64 {
    uint64_t Q0;
    uint64_t Q1;
    uint64_t Q2;
    uint64_t Q3;
    uint64_t Q4;
    uint64_t Q5;
    uint64_t Q6;
    uint64_t Q7;
};


struct FORM_GROUP {
    uint32_t form;
    uint32_t iGroupSize;
    uint32_t iLabel;
    uint32_t iGroupType;
    uint32_t iVersionControlID1;
    uint32_t iVersionControlID2;
};

struct EXTERIOR_DATA {
    union {
        struct {
            int32_t iCellX;
            int32_t iCellY;
        };
        uint64_t uiCoordKey;
    };
    uint32_t uiLandHideFlags;
};

class TESFile {
public:
    bool FindForm(TESForm* apForm);
    bool NextGroup();
    void TESRewindChunk();
    bool NextForm(bool abSkipGroup);
    bool SetOffset(unsigned int auiOffset);
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, unsigned int auiMaxSize);
    bool GetMaster() const;

    FileBlock64 Chunk0;
    FileBlock64 Chunk1;
    FileBlock64 Chunk2;
    FileBlock64 Chunk3;
    FileBlock64 Chunk4;
    FileBlock64 Chunk5;
    FileBlock64 Chunk6;
    FileBlock64 Chunk7;
    FileBlock64 Chunk8;
    FileBlock64 Chunk9;
    uint64_t Field280;
    uint64_t Field288;
    uint64_t m_pCurrCell;
    uint32_t m_currRefOffset;
    FORM m_currentform;
};

class TESWorldSpace : public TESForm {
public:
    struct OFFSET_DATA {
        uint32_t* pCellFileOffsets;
        uint64_t Field08;
        uint64_t Field10;
        uint64_t Field18;
        uint32_t uiFileOffset;
    };

    bool FindCellInFile(TESFile* apFile, int aiX, int aiY);
    int GetIndexForCellCoord(TESFile* apFile, int aiX, int aiY);

protected:
    OFFSET_DATA* GetOffsetData(TESFile* apFile);
};

// src: PC_PDB_2019 0x140491ef0
bool TESWorldSpace::FindCellInFile(TESFile* apFile, int aiX, int aiY) {
    if (apFile != NULL && apFile->GetMaster()) {
        OFFSET_DATA* pOffsetData = GetOffsetData(apFile);
        if (pOffsetData != NULL && pOffsetData->pCellFileOffsets != NULL) {
            int iIndex = GetIndexForCellCoord(apFile, aiX, aiY);
            if (iIndex != -1) {
                uint32_t uiOffset = pOffsetData->pCellFileOffsets[iIndex];
                if (uiOffset != 0) {
                    apFile->SetOffset(uiOffset + pOffsetData->uiFileOffset);
                    return true;
                }
            }
            return false;
        }
    }

    bool bFound = false;
    uint32_t uiBlock = PackCellBlockCoordinates(aiX, aiY);
    uint32_t uiSubBlock = PackCellSubBlockCoordinates(aiX, aiY);

    if (apFile != NULL && apFile->FindForm(this)) {
        apFile->NextForm(true);
        FORM* pForm = &apFile->m_currentform;
        bool bDone = false;
        while (pForm != NULL && !bDone) {
            if (pForm->form == formEnumString_2_iFormString) {
                FORM_GROUP* pGroup = reinterpret_cast<FORM_GROUP*>(pForm);
                bool bSkip = true;
                bDone = true;
                switch (pGroup->iGroupType) {
                case 1:
                    bSkip = false;
                case 4:
                    if (uiBlock == pGroup->iLabel) {
                        bSkip = false;
                    }
                case 5:
                    if (uiSubBlock == pGroup->iLabel) {
                        bSkip = false;
                    }
                case 6:
                case 8:
                case 9:
                    bDone = false;
                    if (bSkip) {
                        apFile->NextGroup();
                    } else {
                        apFile->NextForm(true);
                    }
                    break;
                }
            } else if (pForm->form == formEnumString_63_iFormString) {
                EXTERIOR_DATA coorddata;
                memset(&coorddata, 0, 12);
                if ((pForm->flags & 0x400) != 0) {
                    coorddata.iCellX = 0x7FFFFFFF;
                } else {
                    bool bGotCoord = false;
                    CHUNK_ID eChunk = apFile->GetTESChunk();
                    while (eChunk != NO_CHUNK && !bGotCoord) {
                        if (eChunk == XCLC_ID) {
                            apFile->GetChunkData(&coorddata, 12);
                            bGotCoord = true;
                        }
                        if (!apFile->NextChunk()) {
                            break;
                        }
                        eChunk = apFile->GetTESChunk();
                    }
                }
                if (coorddata.iCellX == aiX && coorddata.iCellY == aiY) {
                    bFound = true;
                    bDone = true;
                    apFile->TESRewindChunk();
                } else {
                    apFile->NextForm(true);
                }
            } else if (pForm->form == formEnumString_77_iFormString) {
                apFile->NextForm(true);
            } else {
                bDone = true;
            }
        }
    }
    return bFound;
}
}   // namespace ns_TESWorldSpace_FindCellInFile

// @f4 0x140492160  shared/tesforms/world/TESWorldSpace.cpp:5112
namespace ns_TESWorldSpace_PrefetchCellData {
// src: PC_PDB_2019 0x140492160

extern "C" const uint32_t iPrefetchCellBufferSize_uValue_str;
extern uint32_t MaskDwordAt334By1(const uint32_t* p);

class BSFile {
public:
    bool Prefetch(uint64_t offset, uint64_t size, uint32_t priority);
};

class TESFile {
public:
    uint8_t unk00[0x50];
    BSFile* pFile; // +0x50

    TESFile* GetThreadSafeFile(uint32_t flags);
};

struct TESFileArray {
    uint64_t pElements;
    uint32_t uiNumElements; // +0x08
};

class TESForm {
public:
    uint8_t unk00[0x08];
    TESFileArray* pSourceFiles; // +0x08

    TESFile* GetFile(int index);
};

class TESWorldSpace : public TESForm {
public:
    struct OFFSET_DATA {
        uint32_t* pCellFileOffsets; // +0x00
        uint32_t* pCellFileSizes;   // +0x08
        uint64_t OffsetMinCoords;   // +0x10
        uint64_t OffsetMaxCoords;   // +0x18
        uint32_t iFileOffset;       // +0x20
    };

protected:
    OFFSET_DATA* GetOffsetData(TESFile* file);
public:
    int GetIndexForCellCoord(TESFile* file, int aiX, int aiY);
    void PrefetchCellData(int aiX, int aiY, uint32_t aPriority);
};

void TESWorldSpace::PrefetchCellData(int aiX, int aiY, uint32_t aPriority)
{
    uint32_t count = pSourceFiles ? pSourceFiles->uiNumElements : 0;
    for (uint32_t i = 0; i < count; ++i) {
        TESFile* tsFile = GetFile(static_cast<int>(i))->GetThreadSafeFile(0x4000);
        if (!tsFile) {
            continue;
        }
        if (!static_cast<uint8_t>(MaskDwordAt334By1(reinterpret_cast<const uint32_t*>(tsFile)))) {
            continue;
        }
        OFFSET_DATA* od = GetOffsetData(tsFile);
        if (!od || !od->pCellFileOffsets) {
            continue;
        }
        int idx = GetIndexForCellCoord(tsFile, aiX, aiY);
        if (idx == -1) {
            continue;
        }
        uint32_t off = od->pCellFileOffsets[idx];
        if (!off) {
            continue;
        }
        uint32_t sz = od->pCellFileSizes ? od->pCellFileSizes[idx] : iPrefetchCellBufferSize_uValue_str;
        tsFile->pFile->Prefetch(off + od->iFileOffset, sz, aPriority);
    }
}
}   // namespace ns_TESWorldSpace_PrefetchCellData

// @f4 0x140492270  shared/tesforms/world/TESWorldSpace.cpp:1271
#pragma push_macro("LocalOFFSET_DATA")
#pragma push_macro("LocalTESWorldSpace")
namespace ns_TESWorldSpace_GetIndexForCellCoord {
// addr: 0x140492270
// src: reasoned from PC_PDB_2019 0x140492270

#define LocalTESWorldSpace TESWorldSpace
#define LocalOFFSET_DATA OFFSET_DATA

class TESFile;

class TESWorldSpace
{
public:
    // Bounds of the offset data, in world units.
    struct LocalOFFSET_DATA
    {
        unsigned long long unk00;
        unsigned long long unk08;
        float fMinX;
        float fMinY;
        float fMaxX;
        float fMaxY;
    };

    int GetIndexForCellCoord(TESFile* apFile, int aiX, int aiY);

protected:
    LocalOFFSET_DATA* GetOffsetData(TESFile* apFile);
};

// Rounds toward negative infinity.
inline float FloorF(float afValue)
{
    float fTrunc = (float)(int)afValue;
    return afValue - fTrunc >= 0.0f ? fTrunc : fTrunc - 1.0f;
}

// Returns the linear index of cell (aiX, aiY) within the file's offset grid, or -1.
int TESWorldSpace::GetIndexForCellCoord(TESFile* apFile, int aiX, int aiY)
{
    LocalOFFSET_DATA* pData = GetOffsetData(apFile);
    if (!pData)
        return -1;

    int iMinX = (int)FloorF(pData->fMinX) >> 12;
    int iMinY = (int)FloorF(pData->fMinY) >> 12;
    int iMaxX = (int)FloorF(pData->fMaxX) >> 12;
    int iMaxY = (int)FloorF(pData->fMaxY) >> 12;
    if (aiX <= iMaxX && aiX >= iMinX && aiY <= iMaxY && aiY >= iMinY)
        return (iMaxX - iMinX + 1) * (aiY - iMinY) - iMinX + aiX;
    return -1;
}
}   // namespace ns_TESWorldSpace_GetIndexForCellCoord
#pragma pop_macro("LocalOFFSET_DATA")
#pragma pop_macro("LocalTESWorldSpace")

// @f4 0x140492370  shared/tesforms/world/TESWorldSpace.cpp:1809
namespace ns_TESWorldSpace_AdjustCellOffsets {
// src: PC_PDB_2019 0x140492370
class TESFile;extern const float real_3f800000;
struct GridOffsets{unsigned*offsets;void*field8;float minX,minY,maxX,maxY;unsigned base;};
inline int Coordinate(float value){float integer=(float)(int)value;return(int)(value-integer>=0.f?integer:integer-1.f)>>12;}
class TESWorldSpace{public:GridOffsets*TESWorldSpace_GetOffsetData(TESFile*);int GetIndexForCellCoord(TESFile*,int,int);void AdjustCellOffsets(TESFile*,int);};
void TESWorldSpace::AdjustCellOffsets(TESFile*apFile,int aiDelta){GridOffsets*grid=TESWorldSpace_GetOffsetData(apFile);if(grid&&grid->offsets&&aiDelta){int startX=Coordinate(grid->minX),startY=Coordinate(grid->minY),endX=Coordinate(grid->maxX),endY=Coordinate(grid->maxY);for(int x=startX;x<=endX;++x){for(int y=startY;y<=endY;++y){int index=GetIndexForCellCoord(apFile,x,y);if(index<0)continue;unsigned offset=grid->offsets[index];if(offset)grid->offsets[index]=offset+aiDelta;}}}}
}   // namespace ns_TESWorldSpace_AdjustCellOffsets

// @f4 0x1404924d0  shared/tesforms/world/TESWorldSpace.cpp:1841
namespace ns_TESWorldSpace_FindInFileFast {
struct FormRecord
{
    unsigned char formState[0x20];
    uint32_t formId;
};

struct TESFile
{
    unsigned char loadState[0x2a8];
    uint32_t expectedId;
};

struct TESWorldSpace
{
    unsigned char conditionState[0x14];
    uint32_t expectedId;

    bool TESWorldSpace_FindInFileFast(TESFile* object);
};

extern uint8_t formEnumString_74_cFormID;

FormRecord* TESWorldSpace_GetOffsetData(TESWorldSpace* condition, TESFile* object);
bool TESFile_GetMaster(TESFile* object);
bool TESFile_SetOffset(TESFile* object, uint32_t formId);
uint32_t TESFile_GetTESForm(TESFile* object);

bool TESWorldSpace::TESWorldSpace_FindInFileFast(TESFile* apFile)
{
    const FormRecord* form = TESWorldSpace_GetOffsetData(this, apFile);
    if (apFile && TESFile_GetMaster(apFile) && form && form->formId &&
        TESFile_SetOffset(apFile, form->formId) && TESFile_GetTESForm(apFile) == formEnumString_74_cFormID &&
        apFile->expectedId == expectedId)
    {
        return true;
    }
    return false;
}
}   // namespace ns_TESWorldSpace_FindInFileFast

// @f4 0x140492cc0  shared/tesforms/world/TESWorldSpace.cpp:2109
namespace ns_TESWorldSpace_FreeLoadedWorldData {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* TESWorldSpace_GetSkyCell(void* self);
extern "C" bool TES_IsCellLoaded(void* self, void* ptr, uint32_t flags);
extern "C" void TESDataHandler_UnloadCell_TESObjectCELL(void* self, void* cell);

extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" void* tes_2;
extern "C" void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct TESWorldSpace {
    uint8_t unk00[0x2c8];
    void* pMaxHeightData;
};

extern "C" void TESWorldSpace_FreeLoadedWorldData(TESWorldSpace* self)
{
    void* rdi = self->pMaxHeightData;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
    self->pMaxHeightData = nullptr;
    void* rbx = TESWorldSpace_GetSkyCell(self);
    if (rbx != nullptr) {
        if (TES_IsCellLoaded(tes_2, rbx, 0)) {
            TESDataHandler_UnloadCell_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_TESDataHandler, rbx);
        }
    }
}
}   // namespace ns_TESWorldSpace_FreeLoadedWorldData

// @f4 0x140492d60  shared/tesforms/world/TESWorldSpace.cpp:2128
namespace ns_TESWorldSpace_FindLandDataInFile {
// src: PC_PDB_2019 0x140492d60 (function name)
// src: PDB 1.10.155 (class, enumeration, member, method and parameter names, bases, layouts and sizes of the
// stand-in types; untouched ranges are gaps named by their offset)

class TESFile;

// src: PDB 1.10.155 (the class template, the used members and their offsets, the size)
template <class TStaticArrayElem>
class BSStaticArray
{
public:
    unsigned int QNumElements() const { return uiNumElements; }

    TStaticArrayElem* pElements;
    unsigned int uiNumElements;
};

// src: PDB 1.10.155 (the class and its base)
class TESFileArray : public BSStaticArray<TESFile*>
{
};

// src: PDB 1.10.155 (the class, the member, GetFileCount with its parameter; the kit's TESFileContainer header
// lacks the method, so this private stand-in carries it)
class TESFileContainer
{
public:
    unsigned int GetFileCount() const { return pArray ? pArray->QNumElements() : 0; }

    const TESFileArray* pArray;
};

// src: PDB 1.10.155 (base, the constructor, the members used at their offsets, the size, 0x20; the kit's TESForm
// header is flag-only and lacks GetFile and GetFileCount, so this private stand-in carries them)
class TESForm : public BaseFormComponent
{
public:
    TESForm();

    TESFile* GetFile(int aiIndex) const;
    unsigned int GetFileCount() { return SourceFiles.GetFileCount(); }

    TESFileContainer SourceFiles;
    unsigned char unknown010[0x10];
};




// src: PDB 1.10.155 (the members used at their offsets, the constructor, methods GetOffset and
// GetThreadSafeFile with their parameters, the size, 0x3c0)
class TESFile
{
public:
    unsigned int GetOffset() { return m_fileoffset; }
    TESFile* GetThreadSafeFile(unsigned int auiBufferSize);

    unsigned char unknown000[0x2c0];
    unsigned int m_fileoffset;
    unsigned char unknown2c4[0xfc];
};

// src: PDB 1.10.155 (bases, the constructor, the size, 0xf0, gaps named by their offset)
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    TESObjectCELL();

    static bool FindLandDataInFile(TESFile* apFile);

    unsigned char unknown030[0xc0];
};

// src: PDB 1.10.155 (the class, its bases, the members used at their offsets and the size)
class TESWorldSpace : public TESForm, public TESFullName, public TESTexture
{
public:
    // src: PDB 1.10.155 (enumeration, the enumerators)
    enum PARENT_USE_FLAG
    {
        PU_LAND = 0,
        PU_LOD = 1,
        PU_MAP = 2,
        PU_WATER = 3,
        PU_CLIMATE = 4,
        PU_UNUSED = 5,
        PU_SKYCELL = 6,
        PU_COUNT = 7
    };

    TESWorldSpace();

    bool FindCellInFile(TESFile* apFile, int aiX, int aiY);
    bool FindLandDataInFile(int aiX, int aiY, TESFile*& apOutFile, unsigned int& aiOutOffset);
    bool GetParentUseFlag(PARENT_USE_FLAG aeFlag) const;
    TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags) const
    {
        if (pParentWorld && (unsigned int)aeFlags <= PU_SKYCELL &&
            (sParentUseFlags & static_cast<unsigned char>(1 << aeFlags)) == 0)
            return 0;
        return pParentWorld;
    }

    unsigned char unknown040[0x4a];
    unsigned short sParentUseFlags;
    unsigned char unknown08c[0xfc];
    TESWorldSpace* pParentWorld;
    unsigned char unknown190[0x140];
};

bool TESWorldSpace::FindLandDataInFile(int aiX, int aiY, TESFile*& apOutFile, unsigned int& aiOutOffset)
{
    apOutFile = 0;
    aiOutOffset = 0;

    bool bFound = false; // Q14: carried result flag, kept for the bytes (the PDB lists no such local); 295 B with it, 249 B with direct returns (does not match)
    if (!GetParentWorld(PU_LAND))
    {
        unsigned int uiFileCount = GetFileCount();
        if (uiFileCount != 0)
        {
            for (int iIndex = static_cast<int>(uiFileCount) - 1; iIndex >= 0; --iIndex)
            {
                TESFile* pThreadSafeFile = GetFile(iIndex)->GetThreadSafeFile(0x4000);
                if (pThreadSafeFile && FindCellInFile(pThreadSafeFile, aiX, aiY) &&
                    TESObjectCELL::FindLandDataInFile(pThreadSafeFile))
                {
                    apOutFile = pThreadSafeFile;
                    aiOutOffset = pThreadSafeFile->GetOffset();
                    bFound = true;
                    break;
                }
            }
        }
    }
    else
    {
        bFound = GetParentWorld(PU_LAND)->FindLandDataInFile(aiX, aiY, apOutFile, aiOutOffset);
    }
    return bFound;
}
}   // namespace ns_TESWorldSpace_FindLandDataInFile

// @f4 0x140492f70  shared/tesforms/world/TESWorldSpace.cpp:2169
namespace ns_TESWorldSpace_IsCoordValidForFixedWorld {
extern const float real_3f800000;   // the floor's step of one (a shared float constant)
extern int32_t uGridsToLoad_uValue_str;       // the fixed world's size in cells (its name is not known)

// src: PC_PDB_2019 (layout)
class TESObjectCELL;
class BGSTerrainManager;
class TESClimate;
class TESWorldSpace : public TESForm {
public:
    struct ShortPoint {
        short x;
        short y;
    };

    bool IsCoordValidForFixedWorld(const NiPoint3& arCoord) const;

    void* pFullNameVtable;          // 0x20 TESFullName
    const char* pFullName;          // 0x28
    void* pTextureVtable;           // 0x30 TESTexture
    const char* pTextureName;       // 0x38
    void* CellMap[6];               // 0x40 BSTHashMap<int, TESObjectCELL*>
    TESObjectCELL* pPersistentCell;          // 0x70
    BGSTerrainManager* pTerrainManager;          // 0x78
    TESClimate* pClimate;                 // 0x80
    unsigned char cFlags;           // 0x88
    unsigned short sParentUseFlags; // 0x8a
    unsigned char cWorldFlags;      // 0x8c
    ShortPoint FixedCenter;         // 0x8e
};

// Rounds down to a whole number.
inline float FloorFloat(float afValue)
{
    float fResult = (float)(int)afValue;
    if (afValue - fResult >= 0.0f)
        return fResult;
    return fResult - real_3f800000;
}

// src: PC_PDB_2019 0x140492f70
bool TESWorldSpace::IsCoordValidForFixedWorld(const NiPoint3& arCoord) const
{
    bool bValid = true;
    if (cFlags & 0x40) {
        const int iCellX = (int)FloorFloat(arCoord.x) >> 12;
        const int iCellY = (int)FloorFloat(arCoord.y) >> 12;
        const int iHalfGrid = uGridsToLoad_uValue_str >> 1;
        bValid = abs(iCellX - FixedCenter.x) <= iHalfGrid && abs(iCellY - FixedCenter.y) <= iHalfGrid;
    }
    return bValid;
}
}   // namespace ns_TESWorldSpace_IsCoordValidForFixedWorld

// @f4 0x140493020  shared/tesforms/world/TESWorldSpace.cpp:2187
namespace ns_TESWorldSpace_GetClimate {
// src: PC_PDB_2019 0x140493020
// Returns this world's climate, or walks parent worldspaces that inherit climate.

class TESClimate;

// Q5: private type the shared headers lack; field offsets from the PDB.
class TESWorldSpace {
public:
	enum PARENT_USE_FLAG {
		PU_LAND = 0,
		PU_LOD = 1,
		PU_MAP = 2,
		PU_WATER = 3,
		PU_CLIMATE = 4,
		PU_IMAGESPACE = 5
	};

	TESClimate* GetClimate() const;

	TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags) const;

private:
	uint8_t _pad0[0x80];
	TESClimate* pClimate;
	unsigned char cFlags;
	uint8_t _pad1;
	unsigned short sParentUseFlags;
	uint8_t _pad2[0x188 - 0x8c];
	TESWorldSpace* pParentWorld;
};

inline TESWorldSpace* TESWorldSpace::GetParentWorld(PARENT_USE_FLAG aeFlags) const
{
	if (pParentWorld && !(sParentUseFlags & static_cast<unsigned short>(1 << aeFlags))) {
		return nullptr;
	}
	return pParentWorld;
}

TESClimate* TESWorldSpace::GetClimate() const
{
	if (GetParentWorld(PU_CLIMATE)) {
		return GetParentWorld(PU_CLIMATE)->GetClimate();
	}
	return pClimate;
}
}   // namespace ns_TESWorldSpace_GetClimate

// @f4 0x140493060  shared/tesforms/world/TESWorldSpace.cpp:2198
namespace ns_TESWorldSpace_SetClimate {
class TESClimate;
struct TESWorldSpace {
    char m_pad_0x0[0x80];
    void* pClimate;
    void SetClimate(TESClimate* v);
};

void TESWorldSpace::SetClimate(TESClimate* apClimate) { pClimate = apClimate; }
}   // namespace ns_TESWorldSpace_SetClimate

// @f4 0x140493160  shared/tesforms/world/TESWorldSpace.cpp:2389
namespace ns_TESWorldSpace_CantTravelFrom {
struct TESWorldSpace
{
	char pad00[0x88];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
    bool CantTravelFrom() const;
};

bool TESWorldSpace::CantTravelFrom() const
{
	return ucField;
}
}   // namespace ns_TESWorldSpace_CantTravelFrom

// @f4 0x140493180  shared/tesforms/world/TESWorldSpace.cpp:2399
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt88Mask2(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[136] |= 0x2;
    } else {
        fields[136] &= ~0x2;
    }
}

// @f4 0x1404931a0  shared/tesforms/world/TESWorldSpace.cpp:2431
namespace ns_TESWorldSpace_GetCantWaitHere {
// src: RTTI
class TESWorldSpace {
public:
    bool GetCantWaitHere();

    uint8_t pad00[0x10];
    uint32_t flags;
};

// Bit 19 of the flags at +0x10.  src: modding community (Buffout 4 PDB)
bool TESWorldSpace::GetCantWaitHere()
{
    return ((flags >> 19) & 1) ? true : false;
}
}   // namespace ns_TESWorldSpace_GetCantWaitHere

// @f4 0x1404931b0  shared/tesforms/world/TESWorldSpace.cpp:2442
extern "C" void TESWorldSpace_SetCantWaitHere(void* rcx, uint8_t r8)
{
    uint32_t* target = (uint32_t*)((uint8_t*)rcx + 0x10);

    if (r8 != 0)
    {
        *target |= 0x80000;
    }
    else
    {
        *target &= 0xfff7ffff;
    }
}

// @f4 0x1404931d0  shared/tesforms/world/TESWorldSpace.cpp:2410
namespace ns_TESWorldSpace_PlayerFollowersCantWarpHere {
struct TESWorldSpace
{
    bool TESWorldSpace_PlayerFollowersCantWarpHere() const;

    uint8_t unk00[0x8C];
    bool flag : 1; // 0x8C, bit 0
};

// Whether flag bit 0 is set.
bool TESWorldSpace::TESWorldSpace_PlayerFollowersCantWarpHere() const
{
    return flag;
}
}   // namespace ns_TESWorldSpace_PlayerFollowersCantWarpHere

// @f4 0x1404931e0  shared/tesforms/world/TESWorldSpace.cpp:2420
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt8CMask1(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[140] |= 0x1;
    } else {
        fields[140] &= ~0x1;
    }
}

// @f4 0x140493200  shared/tesforms/world/TESWorldSpace.cpp:2449
namespace ns_TESWorldSpace_GetHasBorderRegion {
struct TESWorldSpace
{
	char pad00[0x88];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
    bool GetHasBorderRegion() const;
};

bool TESWorldSpace::GetHasBorderRegion() const
{
	return ucField;
}
}   // namespace ns_TESWorldSpace_GetHasBorderRegion

// @f4 0x140493220  shared/tesforms/world/TESWorldSpace.cpp:2459
void TESWorldSpace_SetHasBorderRegion(void* worldSpace, bool enabled)
{
    char* record = static_cast<char*>(worldSpace);
    uint8_t& flags = *reinterpret_cast<uint8_t*>(record + 0x88);
    if (enabled)
        flags |= 4;
    else
        flags &= ~4;
}

// @f4 0x140493240  shared/tesforms/world/TESWorldSpace.cpp:2471
namespace ns_TESWorldSpace_GetBorderRegion {
// src: PC_PDB_2019 0x140493240

// Types this unit uses that the shared headers do not declare yet (standards Q5 debt).




// The form-state bits of TESForm::flags, read one at a time.
struct TESFormFlagBits {
    unsigned int bit0 : 5;
    unsigned int bit5 : 1;
    unsigned int bit6 : 1;
    unsigned int bit7 : 25;
};

// TESForm: the base of every plugin form.
class TESFileArray;
class TESForm {
public:
    void* vtbl;
    TESFileArray* pStatic;
    union {
        unsigned int flags;
        TESFormFlagBits flagBits;
    };
    unsigned char formFlags;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned int formID;
    unsigned int referenceID;
};

class TESWorldSpace;

// TESRegion: one climate/land region of a world space.  src: PC_PDB_2019 0x140493240
class TESRegion : public TESForm {
public:
    TESRegionDataList* pDataList;
    BSSimpleList<TESRegionPointList*>* pPointLists;
    TESWorldSpace* pWorldSpace;
    TESWeather* pCurrentWeather;
    NiColor EmittanceColor;
    float LODDistanceModifier;
    float OcclusionAccuracy;
};

// A node of the registry's border-region list. The list links through pData, so a node's pNext
// points at the pData member of the following node.
struct TESRegionList {
    void* unk00;
    TESRegion* m_item;
    TESRegionList* m_pkNext;
};

// TESDataHandler: the plugin form registry singleton. Only the head of the border-region list is
// modelled here; it sits at offset 0xF50 in the original layout.
struct BSSpinLock {
    char data[0xF50];
};

class TESDataHandler {
public:
    BSSpinLock unk000;
    TESRegionList* pBorderRegionList;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// TESWorldSpace: a world, its cells and its climate.  src: PC_PDB_2019 0x140493240
class TESWorldSpace : public TESForm {
public:
    TESFullName fullName;
    TESTexture texture;
    // CellMap (BSTHashMap<int, TESObjectCELL*, BSTDefaultScatterTable>, 48 bytes): internals not modelled.
    void* CellMap_a;
    void* CellMap_b;
    void* CellMap_c;
    void* CellMap_d;
    void* CellMap_e;
    void* CellMap_f;
    TESObjectCELL* pPersistentCell;
    BGSTerrainManager* pTerrainManager;
    TESClimate* pClimate;
    unsigned char cFlags;

    TESRegion* GetBorderRegion(bool abForceCheck) const;
};

TESRegion* TESWorldSpace::GetBorderRegion(bool abForceCheck) const {
    TESRegion* pRegion = NULL;
    if (((cFlags & 4) != 0) || abForceCheck) {
        TESRegionList* pNode = BSTSingletonSDMBase_pinstanceS_TESDataHandler->pBorderRegionList;
        while (pNode != NULL) {
            TESRegion* pCandidate = pNode->m_item;
            if (pCandidate == NULL) {
                break;
            }
            pNode = (pNode->m_pkNext != NULL) ? reinterpret_cast<TESRegionList*>(reinterpret_cast<char*>(pNode->m_pkNext) - offsetof(TESRegionList, m_item)) : NULL;
            const unsigned int& uiFlags = pCandidate->flags;
            pRegion = (static_cast<unsigned char>((uiFlags >> 6) & 1) != 0 && static_cast<unsigned char>((uiFlags >> 5) & 1) == 0 && pCandidate->pWorldSpace == this) ? pCandidate : pRegion;
            if (pRegion == NULL) {
                continue;
            }
            break;
        }
    }
    return pRegion;
}
}   // namespace ns_TESWorldSpace_GetBorderRegion

// @f4 0x1404932b0  shared/tesforms/world/TESWorldSpace.cpp:2492
namespace ns_TESWorldSpace_GetNoLODWater {
struct TESWorldSpace
{
	char pad00[0x88];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
    bool GetNoLODWater() const;
};

bool TESWorldSpace::GetNoLODWater() const
{
	return ucField;
}
}   // namespace ns_TESWorldSpace_GetNoLODWater

// @f4 0x1404932d0  shared/tesforms/world/TESWorldSpace.cpp:2502
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt88Mask8(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[136] |= 0x8;
    } else {
        fields[136] &= ~0x8;
    }
}

// @f4 0x1404932f0  shared/tesforms/world/TESWorldSpace.cpp:2512
namespace ns_TESWorldSpace_GetNoLand {
// An object with packed flags at +0x88.  src: reasoned name
struct TESWorldSpace {
    char unknown000[0x88];
    uint8_t cFlags;

    uint32_t TESWorldSpace_GetNoLand() const;
};

// The 1-bit field at bit 4.
uint32_t TESWorldSpace::TESWorldSpace_GetNoLand() const
{
    return (cFlags >> 4) & 1;
}
}   // namespace ns_TESWorldSpace_GetNoLand

// @f4 0x140493310  shared/tesforms/world/TESWorldSpace.cpp:2519
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt88Mask10(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[136] |= 0x10;
    } else {
        fields[136] &= ~0x10;
    }
}

// @f4 0x140493330  shared/tesforms/world/TESWorldSpace.cpp:2529
namespace ns_TESWorldSpace_GetNoSky {
// An object with packed flags at +0x88.  src: reasoned name
struct TESWorldSpace {
    char unknown000[0x88];
    uint8_t cFlags;

    uint32_t TESWorldSpace_GetNoSky() const;
};

// The 1-bit field at bit 5.
uint32_t TESWorldSpace::TESWorldSpace_GetNoSky() const
{
    return (cFlags >> 5) & 1;
}
}   // namespace ns_TESWorldSpace_GetNoSky

// @f4 0x140493350  shared/tesforms/world/TESWorldSpace.cpp:2536
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt88Mask20(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[136] |= 0x20;
    } else {
        fields[136] &= ~0x20;
    }
}

// @f4 0x140493370  shared/tesforms/world/TESWorldSpace.cpp:2546
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t ShiftRightByteAt88By7(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[136]) >> 0x7;
}

// @f4 0x140493390  shared/tesforms/world/TESWorldSpace.cpp:2553
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt88Mask80(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[136] |= 0x80;
    } else {
        fields[136] &= ~0x80;
    }
}

// @f4 0x1404933b0  shared/tesforms/world/TESWorldSpace.cpp:2286
namespace ns_TESWorldSpace_GetDefaultLandHeight {
// src: PC_PDB_2019 0x1404933b0

class TESWorldSpace
{
    enum PARENT_USE_FLAG
    {
        PU_LAND,
        PU_LOD,
        PU_MAP,
        PU_WATER,
        PU_CLIMATE,
        PU_UNUSED,
        PU_SKYCELL,
        PU_COUNT
    };

    char pad0[0x8a];
    unsigned short sParentUseFlags;
    char pad8c[0x188 - 0x8c];
    TESWorldSpace* pParentWorld;
    char pad190[0x218 - 0x190];
    float fDefaultLandHeight;
    float fDefaultWaterHeight;

    bool GetParentUseFlag(PARENT_USE_FLAG aeFlag) const
    {
        if (static_cast<unsigned int>(aeFlag) < PU_COUNT)
            return (sParentUseFlags & (1 << aeFlag)) != 0;
        return true;
    }

    TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags) const
    {
        if (pParentWorld)
        {
            if (!GetParentUseFlag(aeFlags))
                return nullptr;
        }
        return pParentWorld;
    }

public:
    float GetDefaultLandHeight();
};

float TESWorldSpace::GetDefaultLandHeight()
{
    if (GetParentWorld(PU_LAND))
        return GetParentWorld(PU_LAND)->GetDefaultLandHeight();
    return fDefaultLandHeight;
}
}   // namespace ns_TESWorldSpace_GetDefaultLandHeight

// @f4 0x1404933f0  shared/tesforms/world/TESWorldSpace.cpp:2297
void TESWorldSpace_SetDefaultLandHeight(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x218) = value;
}

// @f4 0x140493400  shared/tesforms/world/TESWorldSpace.cpp:2304
namespace ns_TESWorldSpace_GetDefaultWaterHeight {
// src: PC_PDB_2019 0x140493400

class TESWorldSpace
{
    enum PARENT_USE_FLAG
    {
        PU_LAND,
        PU_LOD,
        PU_MAP,
        PU_WATER,
        PU_CLIMATE,
        PU_UNUSED,
        PU_SKYCELL,
        PU_COUNT
    };

    char pad0[0x8a];
    unsigned short sParentUseFlags;
    char pad8c[0x188 - 0x8c];
    TESWorldSpace* pParentWorld;
    char pad190[0x218 - 0x190];
    float fDefaultLandHeight;
    float fDefaultWaterHeight;

    bool GetParentUseFlag(PARENT_USE_FLAG aeFlag) const
    {
        if (static_cast<unsigned int>(aeFlag) < PU_COUNT)
            return (sParentUseFlags & (1 << aeFlag)) != 0;
        return true;
    }

    TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags) const
    {
        if (pParentWorld)
        {
            if (!GetParentUseFlag(aeFlags))
                return nullptr;
        }
        return pParentWorld;
    }

public:
    float GetDefaultWaterHeight();
};

float TESWorldSpace::GetDefaultWaterHeight()
{
    if (GetParentWorld(PU_LAND))
        return GetParentWorld(PU_LAND)->GetDefaultWaterHeight();
    return fDefaultWaterHeight;
}
}   // namespace ns_TESWorldSpace_GetDefaultWaterHeight

// @f4 0x140493440  shared/tesforms/world/TESWorldSpace.cpp:2315
void TESWorldSpace_SetDefaultWaterHeight(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x21c) = value;
}

// @f4 0x140493450  shared/tesforms/world/TESWorldSpace.cpp:2322
namespace ns_TESWorldSpace_GetEncounterZone {
extern void *TESWorldSpace_GetLocation(void *object);
extern void *BGSLocation_GetEncounterZone(void *source, bool create);
// src: reasoned — uses cached data or requests a creatable fallback from the
// object.
void *ResolveCachedOrCreatedData(void *object) {
  void *cached =
      *reinterpret_cast<void **>(static_cast<uint8_t *>(object) + 0x228);
  if (!cached) {
    void *source = TESWorldSpace_GetLocation(object);
    if (source)
      return BGSLocation_GetEncounterZone(source, true);
  }
  return cached;
}
}   // namespace ns_TESWorldSpace_GetEncounterZone

// @f4 0x140493490  shared/tesforms/world/TESWorldSpace.cpp:2270
namespace ns_TESWorldSpace_GetWaterHeight {
class TESWorldSpace;
extern "C" void BSSpinLock_Lock(BSSpinLock* self, uint32_t a);
extern "C" void* TESWorldSpace_GetCellFromWorldCoord(void* self, void* a);
extern "C" bool TESObjectCELL_GetWaterHeight(void* self, void* a, void* b, uint32_t c);
extern "C" BSSpinLock CellMapLock;
extern "C" volatile long CellMapLock_uiLockCount;

extern "C" bool TESWorldSpace_GetWaterHeight(TESWorldSpace* self, void* arPos, void* afHeight)
{
    BSSpinLock_Lock(&CellMapLock, 0);
    bool result = false;
    void* found = TESWorldSpace_GetCellFromWorldCoord(self, arPos);
    if (found != nullptr) {
        result = TESObjectCELL_GetWaterHeight(found, arPos, afHeight, 0);
    }
    long val = CellMapLock_uiLockCount;
    long next = val - 1;
    if (next == 0) {
        CellMapLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&CellMapLock_uiLockCount, 0, val);
    } else {
        _InterlockedDecrement(&CellMapLock_uiLockCount);
    }
    return result;
}
}   // namespace ns_TESWorldSpace_GetWaterHeight

// @f4 0x1404935a0  shared/tesforms/world/TESWorldSpace.cpp:2599
namespace ns_TESWorldSpace_GetParentWorld {
struct TESWorldSpace
{
    uint8_t unknown000[0x8a];
    uint8_t unknown08a;
    uint8_t unknown08b[0xfd];
    TESWorldSpace* pParentWorld;
    void* GetParentWorld(uint32_t index);
};

void* TESWorldSpace::GetParentWorld(uint32_t aeFlags)
{
    void* result = pParentWorld;
    if (result != nullptr && aeFlags <= 6) {
        uint8_t mask = 1 << aeFlags;
        if ((unknown08a & mask) == 0)
            return nullptr;
    }
    return result;
}
}   // namespace ns_TESWorldSpace_GetParentWorld

// @f4 0x1404935e0  shared/tesforms/world/TESWorldSpace.cpp:2612
namespace ns_TESWorldSpace_GetParentWorldSimple {
struct TESWorldSpace {
    char m_pad_0x0[0x188];
    TESWorldSpace* pParentWorld;
    TESWorldSpace* GetParentWorldSimple();
};

TESWorldSpace* TESWorldSpace::GetParentWorldSimple() { return pParentWorld; }
}   // namespace ns_TESWorldSpace_GetParentWorldSimple

// @f4 0x1404935f0  shared/tesforms/world/TESWorldSpace.cpp:2619
namespace ns_TESWorldSpace_SetParentWorld {
struct TESWorldSpace
{
    uint8_t unk00[0x8a];
    uint16_t sParentUseFlags;
    uint8_t unk8c[0x188 - 0x8c];
    void* pParentWorld;
};

extern "C" void TESWorldSpace_SetParentWorld(TESWorldSpace* self, TESWorldSpace* apWorld)
{
    self->pParentWorld = apWorld;

    if (apWorld == nullptr)
    {
        self->sParentUseFlags = 0;
    }
}
}   // namespace ns_TESWorldSpace_SetParentWorld

// @f4 0x140493610  shared/tesforms/world/TESWorldSpace.cpp:2629
namespace ns_TESWorldSpace_GetWorldMapData {
// src: PC_PDB_2019 0x140493610
// Returns this world's map data, or walks parent worldspaces that inherit map data.


// Q5: private type the shared headers lack; field offsets from the PDB.
class TESWorldSpace {
public:
	enum PARENT_USE_FLAG {
		PU_LAND = 0,
		PU_LOD = 1,
		PU_MAP = 2,
		PU_WATER = 3,
		PU_CLIMATE = 4,
		PU_IMAGESPACE = 5
	};

	WORLD_MAP_DATA* GetWorldMapData();

	TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags);

private:
	uint8_t _pad0[0x8a];
	unsigned short sParentUseFlags;
	uint8_t _pad1[0x188 - 0x8c];
	TESWorldSpace* pParentWorld;
	uint8_t _pad2[0x1ac - 0x190];
	WORLD_MAP_DATA WorldMapData;
};

inline TESWorldSpace* TESWorldSpace::GetParentWorld(PARENT_USE_FLAG aeFlags)
{
	if (pParentWorld && !(sParentUseFlags & static_cast<unsigned short>(1 << aeFlags))) {
		return nullptr;
	}
	return pParentWorld;
}

WORLD_MAP_DATA* TESWorldSpace::GetWorldMapData()
{
	if (GetParentWorld(PU_MAP)) {
		return GetParentWorld(PU_MAP)->GetWorldMapData();
	}
	return &WorldMapData;
}
}   // namespace ns_TESWorldSpace_GetWorldMapData

// @f4 0x140493690  shared/tesforms/world/TESWorldSpace.cpp:2646
namespace ns_TESWorldSpace_GetWorldMapTextureName {
// src: PC_PDB_2019 0x140493690
// Returns the world-map texture name, using the parent when map data is inherited.

// Q5: private types the shared headers lack.
class TESWorldSpace {
public:
	enum PARENT_USE_FLAG {
		PU_LAND = 0,
		PU_LOD = 1,
		PU_MAP = 2,
		PU_WATER = 3,
		PU_CLIMATE = 4,
		PU_IMAGESPACE = 5
	};

	const char* GetWorldMapTextureName();

	TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags);

private:
	uint8_t _pad0[0x38];
	BSFixedString mapTextureName;
	uint8_t _pad1[0x8a - 0x40];
	unsigned short sParentUseFlags;
	uint8_t _pad2[0x188 - 0x8c];
	TESWorldSpace* pParentWorld;
};

inline TESWorldSpace* TESWorldSpace::GetParentWorld(PARENT_USE_FLAG aeFlags)
{
	if (pParentWorld && !(sParentUseFlags & static_cast<unsigned short>(1 << aeFlags))) {
		return nullptr;
	}
	return pParentWorld;
}

const char* TESWorldSpace::GetWorldMapTextureName()
{
	if (GetParentWorld(PU_MAP)) {
		return GetParentWorld(PU_MAP)->mapTextureName.QString();
	}
	return mapTextureName.QString();
}
}   // namespace ns_TESWorldSpace_GetWorldMapTextureName

// @f4 0x140493890  shared/tesforms/world/TESWorldSpace.cpp:2204
namespace ns_TESWorldSpace_GetLocation {
class TESFile;

class TESForm {
public:
    uint8_t pad00[0x10];
    uint32_t uiFormFlags;
    uint8_t pad14[0x0C];

    bool GetInitialized() const {
        return (uiFormFlags & 8) != 0;
    }

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class BGSEncounterZone : public TESForm {
public:
    uint8_t pad20[0x08];
    BGSLocation* pLocation;
};

extern BGSEncounterZone* BGSEncounterZone_pNoZone;

class TESWorldSpace : public TESForm {
public:
    uint8_t pad20[0x208];
    BGSEncounterZone* pEncounterZone;
    BGSLocation* pLocation;

    BGSLocation* GetLocation() const;
};

// src: PC_PDB_2019 0x140493890
BGSLocation* TESWorldSpace::GetLocation() const {
    BGSLocation* pLoc = pLocation;
    if (!pLoc && pEncounterZone) {
        BGSEncounterZone* pZone = pEncounterZone;
        if (!GetInitialized()) {
            unsigned int uitempint = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pZone));
            TESForm::AddCompileIndex(uitempint, const_cast<TESWorldSpace*>(this)->GetFile(-1));
            pZone = static_cast<BGSEncounterZone*>(TESForm::GetFormByNumericID(uitempint));
        }
        if (pZone && pZone != BGSEncounterZone_pNoZone) {
            return pZone->pLocation;
        }
    }
    return pLoc;
}
}   // namespace ns_TESWorldSpace_GetLocation

// @f4 0x140493910  shared/tesforms/world/TESWorldSpace.cpp:2226
namespace ns_TESWorldSpace_GetWaterType {
// src: PC_PDB_2019 0x140493910
// Returns this world's water type, walking parents that inherit water, else a default.

class TESWaterForm;

extern TESWaterForm* pDefaultWater;

// Q5: private type the shared headers lack; field offsets from the PDB.
class TESWorldSpace {
public:
	enum PARENT_USE_FLAG {
		PU_LAND = 0,
		PU_LOD = 1,
		PU_MAP = 2,
		PU_WATER = 3,
		PU_CLIMATE = 4,
		PU_IMAGESPACE = 5
	};

	TESWaterForm* GetWaterType() const;

	TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags) const;

private:
	uint8_t _pad0[0x8a];
	unsigned short sParentUseFlags;
	uint8_t _pad1[0x188 - 0x8c];
	TESWorldSpace* pParentWorld;
	uint8_t _pad2[0x198 - 0x190];
	TESWaterForm* pWorldWater;
};

inline TESWorldSpace* TESWorldSpace::GetParentWorld(PARENT_USE_FLAG aeFlags) const
{
	if (pParentWorld && !(sParentUseFlags & static_cast<unsigned short>(1 << aeFlags))) {
		return nullptr;
	}
	return pParentWorld;
}

TESWaterForm* TESWorldSpace::GetWaterType() const
{
	if (GetParentWorld(PU_WATER)) {
		return GetParentWorld(PU_WATER)->GetWaterType();
	}
	if (pWorldWater) {
		return pWorldWater;
	}
	return pDefaultWater;
}
}   // namespace ns_TESWorldSpace_GetWaterType

// @f4 0x140493960  shared/tesforms/world/TESWorldSpace.cpp:2240
namespace ns_TESWorldSpace_SetWaterType {
class TESWaterForm;
struct TESWorldSpace {
    char m_pad_0x0[0x198];
    void* pWorldWater;
    void SetWaterType(TESWaterForm* v);
};

void TESWorldSpace::SetWaterType(TESWaterForm* apWater) { pWorldWater = apWater; }
}   // namespace ns_TESWorldSpace_SetWaterType

// @f4 0x140493970  shared/tesforms/world/TESWorldSpace.cpp:2247
namespace ns_TESWorldSpace_GetLODWaterType {
// src: PC_PDB_2019 0x140493970
// Returns this world's LOD water type, walking parents that inherit LOD water, else a default.

class TESWaterForm;

extern TESWaterForm* pDefaultWater;

// Q5: private type the shared headers lack; field offsets from the PDB.
class TESWorldSpace {
public:
	enum PARENT_USE_FLAG {
		PU_LAND = 0,
		PU_LOD = 1,
		PU_MAP = 2,
		PU_WATER = 3,
		PU_CLIMATE = 4,
		PU_IMAGESPACE = 5
	};

	TESWaterForm* GetLODWaterType() const;

	TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags) const;

private:
	uint8_t _pad0[0x8a];
	unsigned short sParentUseFlags;
	uint8_t _pad1[0x188 - 0x8c];
	TESWorldSpace* pParentWorld;
	uint8_t _pad2[0x1a0 - 0x190];
	TESWaterForm* pLODWater;
};

inline TESWorldSpace* TESWorldSpace::GetParentWorld(PARENT_USE_FLAG aeFlags) const
{
	if (pParentWorld && !(sParentUseFlags & static_cast<unsigned short>(1 << aeFlags))) {
		return nullptr;
	}
	return pParentWorld;
}

TESWaterForm* TESWorldSpace::GetLODWaterType() const
{
	if (GetParentWorld(PU_LOD)) {
		return GetParentWorld(PU_LOD)->GetLODWaterType();
	}
	if (pLODWater) {
		return pLODWater;
	}
	return pDefaultWater;
}
}   // namespace ns_TESWorldSpace_GetLODWaterType

// @f4 0x1404939c0  shared/tesforms/world/TESWorldSpace.cpp:2261
namespace ns_TESWorldSpace_SetLODWaterType {
class TESWaterForm;
struct TESWorldSpace {
    char m_pad_0x0[0x1a0];
    void* pLODWater;
    void SetLODWaterType(TESWaterForm* v);
};

void TESWorldSpace::SetLODWaterType(TESWaterForm* apWater) { pLODWater = apWater; }
}   // namespace ns_TESWorldSpace_SetLODWaterType

// @f4 0x1404939d0  shared/tesforms/world/TESWorldSpace.cpp:2337
namespace ns_TESWorldSpace_GetMusicType {
class BGSMusicType;
struct TESWorldSpace {
    char m_pad_0x0[0x1d0];
    BGSMusicType* pMusicType;
    BGSMusicType* GetMusicType();
};

BGSMusicType* TESWorldSpace::GetMusicType() { return pMusicType; }
}   // namespace ns_TESWorldSpace_GetMusicType

// @f4 0x1404939e0  shared/tesforms/world/TESWorldSpace.cpp:2344
namespace ns_TESWorldSpace_SetMusicType {
class BGSMusicType;
struct TESWorldSpace {
    char m_pad_0x0[0x1d0];
    void* pMusicType;
    void SetMusicType(BGSMusicType* v);
};

void TESWorldSpace::SetMusicType(BGSMusicType* apType) { pMusicType = apType; }
}   // namespace ns_TESWorldSpace_SetMusicType

// @f4 0x140493d80  shared/tesforms/world/TESWorldSpace.cpp:2993

inline float Floor(float value)
{
    float result = static_cast<float>(static_cast<int>(value));
    return value - result >= 0.0f ? result : result - 1.0f;
}

// Packs the 4096-unit cell coordinates of a point into one key: x in the high half, y in the low half.
uint32_t TESWorldSpace_GetKeyForWorldCoord(const NiPoint3& point)
{
    int cellX = static_cast<int>(Floor(point.x)) >> 12;
    int cellY = static_cast<int>(Floor(point.y)) >> 12;
    return (cellX << 16) | static_cast<uint16_t>(cellY);
}

// @f4 0x140493df0  shared/tesforms/world/TESWorldSpace.cpp:3003
namespace ns_TESWorldSpace_GetCellFromWorldCoord {
#ifdef __clang__
extern "C" void* TESWorldSpace_GetCellFromKey(void* a1, int a2);
#else
extern "C" int TESWorldSpace_GetCellFromKey(void* a1, int a2);
#endif

// TESWorldSpace_GetCellFromWorldCoord: packs a world X/Z position into a signed 16.16 grid cell key
// and hands it to the cell lookup; positions outside the key range are rejected.
#ifdef __clang__
void* TESWorldSpace_GetCellFromWorldCoord(void* self, const float* pos)
    __asm__("?TESWorldSpace_GetCellFromWorldCoord@ns_TESWorldSpace_GetCellFromWorldCoord@@YAHPEAXPEBM@Z");
void* TESWorldSpace_GetCellFromWorldCoord(void* self, const float* aCoord)
#else
int TESWorldSpace_GetCellFromWorldCoord(void* self, const float* aCoord)
#endif
{
    float x = aCoord[0];
    float tx = (float)(int)x;
    float fracX = x - tx;
    if (!(fracX >= 0.0f))
        tx -= 1.0f;
    int cellX = (int)tx >> 12;

    float z = aCoord[1];
    float tz = (float)(int)z;
    float fracZ = z - tz;
    if (!(fracZ >= 0.0f))
        tz -= 1.0f;
    int cellZ = (int)tz >> 12;

    if (cellX > 32767 || cellZ > 32767 || cellX < -32768 || cellZ < -32768)
        return 0;

    int packed = ((short)cellX << 16) | (unsigned short)cellZ;
    return TESWorldSpace_GetCellFromKey(self, packed);
}
}   // namespace ns_TESWorldSpace_GetCellFromWorldCoord

// @f4 0x140493e80  shared/tesforms/world/TESWorldSpace.cpp:3935
namespace ns_TESWorldSpace_GetCellByIndex {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


class TESWorldSpace : public TESForm, public TESFullName, public TESTexture
{
public:
    TESObjectCELL* GetCellByIndex(unsigned int aiIndex) const;

    BSTHashMap<int, TESObjectCELL*, BSTDefaultScatterTable> CellMap;
};

// src: PC_PDB_2019 0x140493e80
TESObjectCELL* TESWorldSpace::GetCellByIndex(unsigned int aiIndex) const
{
    TESObjectCELL* pCell = 0;
    for (BSTHashMap<int, TESObjectCELL*, BSTDefaultScatterTable>::const_iterator it = CellMap.begin(), itEnd = CellMap.end(); it != itEnd && !pCell; ++it)
    {
        const BSTScatterTableEntry<int, TESObjectCELL*, BSTScatterTableDefaultKVStorage>* pEntry = it.operator->();
        if (pEntry && pEntry->kValue)
        {
            if (aiIndex == 0)
                pCell = pEntry->kValue;
            else
                --aiIndex;
        }
    }
    return pCell;
}
}   // namespace ns_TESWorldSpace_GetCellByIndex

// @f4 0x140493f10  shared/tesforms/world/TESWorldSpace.cpp:3925
namespace ns_TESWorldSpace_GetCellCount {
struct TESWorldSpace {
    char m_pad_0x0[0x4c];
    int CellMap_uiSize;
    int CellMap_uiFree;
    int GetCellCount();
};
int TESWorldSpace::GetCellCount() { return CellMap_uiSize - CellMap_uiFree; }
}   // namespace ns_TESWorldSpace_GetCellCount

// @f4 0x1404940f0  shared/tesforms/world/TESWorldSpace.cpp:3089
namespace ns_TESWorldSpace_ReleaseCell {
class TESWorldSpace;

class TESObjectCELL {
public:
    bool IsInterior() const { return (cellFlags & 1) != 0; }
    void GetDataXandY(int& x, int& y) const;
    void SetWorldSpace(TESWorldSpace* world);

    uint8_t unknown00[0x40];
    uint16_t cellFlags;
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t input, uint32_t initial);
}

extern __declspec(thread) uint32_t etMemContextS;
extern BSSpinLock CellMapLock;

class MemoryContextChange {
public:
    explicit MemoryContextChange(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    void Restore() const { etMemContextS = previous; }

private:
    uint32_t previous;
};

class TESWorldSpace {
public:
    void ReleaseCell(TESObjectCELL* cell);

private:
    struct CellTable {
        struct Entry {
            uint32_t key;
            TESObjectCELL* cell;
            Entry* next;
        };

        uint32_t unknown00;
        uint32_t capacity;
        uint32_t freeCount;
        uint32_t lastFree;
        Entry* sentinel;
        uint8_t unknown18[8];
        Entry* entries;
    };

    uint8_t unknown00[0x48];
    CellTable exteriorCells;
};

// src: PC_PDB_2019 0x1404940f0
void TESWorldSpace::ReleaseCell(TESObjectCELL* cell) {
    const MemoryContextChange context(0x68);
    if (cell && !cell->IsInterior()) {
        int x;
        int icelly;
        cell->GetDataXandY(x, icelly);
        const uint32_t key = (static_cast<uint32_t>(static_cast<int16_t>(x)) << 16) | static_cast<uint16_t>(icelly);
        CellMapLock.Lock();
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        if (exteriorCells.entries) {
            CellTable::Entry* entry = &exteriorCells.entries[hash & (exteriorCells.capacity - 1)];
            if (entry->next) {
                CellTable::Entry* previous = nullptr;
                bool matches = false;
                do {
                    if (entry->key == key) {
                        matches = entry->cell == cell;
                        if (matches) {
                            break;
                        }
                        entry = exteriorCells.sentinel;
                    } else {
                        previous = entry;
                        entry = entry->next;
                    }
                } while (entry != exteriorCells.sentinel);

                if (matches) {
                    CellTable::Entry* next = entry->next;
                    if (next == exteriorCells.sentinel) {
                        if (previous) {
                            previous->next = exteriorCells.sentinel;
                        }
                        entry->next = nullptr;
                    } else {
                        entry->next = nullptr;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                        next->next = nullptr;
                    }
                    ++exteriorCells.freeCount;
                    cell->SetWorldSpace(nullptr);
                }
            }
        }
        CellMapLock.Unlock();
    }
    context.Restore();
}
}   // namespace ns_TESWorldSpace_ReleaseCell

// @f4 0x140494320  shared/tesforms/world/TESWorldSpace.cpp:759
namespace ns_TESWorldSpace_UpdateLargeRefData {
uint64_t BGSLargeRefData_ClearAllOverlapData(uint64_t);
uint64_t TESWorldSpace_ForEachCell_ForEachReferenceFunc_LargeRefDataUpdateFunc(uint64_t, uint64_t, uint32_t);

uint64_t TESWorldSpace_UpdateLargeRefData(uint64_t self)
{
    uint64_t outputValue1;
    uint64_t outputValue2;
    BGSLargeRefData_ClearAllOverlapData(self + 0x258);
    outputValue2 = reinterpret_cast<uintptr_t>(&outputValue1);
    outputValue1 = self + 0x258;
    const uint64_t callResult2 = TESWorldSpace_ForEachCell_ForEachReferenceFunc_LargeRefDataUpdateFunc(self, reinterpret_cast<uintptr_t>(&outputValue2), 0);
    return callResult2;
}
}   // namespace ns_TESWorldSpace_UpdateLargeRefData

// @f4 0x140494370  shared/tesforms/world/TESWorldSpace.cpp:3131
namespace ns_TESWorldSpace_GetOverlappedMultiBoundRefs {


namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);
}

// Only what the lookup reads (names are guesses except those from the symbols).
class TESWorldSpace {
public:
    struct Entry {
        unsigned int uiKey;                  // 00
        BSSimpleList<TESObjectREFR*>* pValue;  // 08
        Entry* pNext;                        // 10
    };

    struct OverlapTable {
        uint64_t uiHashPolicy;  // 00 (placeholder: the empty hash policy base)
        uint32_t uiPad08;       // 08 (placeholder)
        uint32_t uiCapacity;    // 0C
        uint32_t uiFree;        // 10
        uint32_t uiLastFree;    // 14
        Entry* pTerminator;     // 18
        uint64_t uiAllocator;   // 20 (placeholder: the allocator's state)
        Entry* pTable;          // 28

        // The number of live entries (the capacity minus the free slots).
        unsigned int size() const { return uiCapacity - uiFree; }

        Entry* Find(unsigned int auiHash, unsigned int auiKey) const
        {
            Entry* pFound = 0;
            if (pTable) {
                Entry* pEntry = &pTable[auiHash & (uiCapacity - 1)];
                if (pEntry && pEntry->pNext) {
                    do {
                        if (pEntry->uiKey == auiKey) {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != pTerminator);
                }
            }
            return pFound;
        }
    };

    BSSimpleList<TESObjectREFR*>* GetOverlappedMultiBoundRefs(TESObjectCELL* apCell);

    uint64_t uiUnknown00;  // meaning unknown (TESForm, TESFullName, TESTexture bases, CellMap and other fields)
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    uint64_t uiUnknown98;  // meaning unknown
    uint64_t uiUnknownA0;  // meaning unknown
    uint64_t uiUnknownA8;  // meaning unknown
    uint64_t uiUnknownB0;  // meaning unknown
    uint64_t uiUnknownB8;  // meaning unknown
    uint64_t uiUnknownC0;  // meaning unknown
    uint64_t uiUnknownC8;  // meaning unknown
    uint64_t uiUnknownD0;  // meaning unknown
    uint64_t uiUnknownD8;  // meaning unknown
    OverlapTable OverlappedMultiboundMap;  // E0
};

// src: PC_PDB_2019 0x140494370
BSSimpleList<TESObjectREFR*>* TESWorldSpace::GetOverlappedMultiBoundRefs(TESObjectCELL* apCell)
{
    BSSimpleList<TESObjectREFR*>* pResult = 0;
    if (OverlappedMultiboundMap.size() != 0) {
        int icellx;
        int icelly;
        apCell->GetDataXandY(icellx, icelly);
        unsigned int uiKey = ((short)icellx << 16) | (unsigned short)icelly;
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, uiKey, 0);
        Entry* pEntry = OverlappedMultiboundMap.Find(uiHash, uiKey);
        if (pEntry)
            pResult = pEntry->pValue;
    }
    return pResult;
}
}   // namespace ns_TESWorldSpace_GetOverlappedMultiBoundRefs

// @f4 0x1404948c0  shared/tesforms/world/TESWorldSpace.cpp:3201
#pragma push_macro("LocalMemoryManager")
namespace ns_TESWorldSpace_ClearMultiBoundRefs {
// addr: 0x1404948c0
// src: reasoned from PC_PDB_2019 0x1404948c0

#define LocalMemoryManager MemoryManager

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class LocalMemoryManager {
public:
    static LocalMemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<LocalMemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* apMemory, bool abAligned) throw();

    static void Free(void* apMemory) { GetSingleton().Deallocate(apMemory, false); }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};


template <class T>
class LocalBSSimpleList;


template <class T, class Allocator>
class LocalBSTArray : public Allocator, public BSTArrayBase {};

// BSTHashMap with the default scatter table: an open hash table with chained overflow entries.
template <class Key, class Value>
class LocalBSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* pNext;
    };

    uint64_t uiUnknown00;
    uint32_t uiUnknown08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pTable;
};

// The clearRefList lambda of TESWorldSpace::ClearMultiBoundRefs.
void TESWorldSpace_lambda_93906626_operator_call(const void* apLambda, unsigned int auiKey, LocalBSSimpleList<TESObjectREFR*>* apList) throw();

struct ClearRefList {
    void operator()(unsigned int auiKey, LocalBSSimpleList<TESObjectREFR*>* apList) const {
        TESWorldSpace_lambda_93906626_operator_call(this, auiKey, apList);
    }
};




class TESWorldSpace : public TESForm, public TESFullName, public TESTexture {
public:
    struct ShortPoint {
        short x;
        short y;
    };

    void TESWorldSpace_ClearMultiBoundRefs();

    LocalBSTHashMap<int, TESObjectCELL*> CellMap;
    TESObjectCELL* pPersistentCell;
    BGSTerrainManager* pTerrainManager;
    TESClimate* pClimate;
    unsigned char cFlags;
    unsigned short sParentUseFlags;
    unsigned char cWorldFlags;
    ShortPoint FixedCenter;
    LocalBSTHashMap<unsigned int, LocalBSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>*> FixedPersistentRefMap;
    LocalBSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> MobilePersistentRefs;
    LocalBSTHashMap<unsigned int, LocalBSSimpleList<TESObjectREFR*>*> OverlappedMultiboundMap;
};

void TESWorldSpace::TESWorldSpace_ClearMultiBoundRefs() {
    ScopedMemoryContext memoryContext(0x68);
    ClearRefList clearRefList;
    if (OverlappedMultiboundMap.pTable) {
        LocalBSTHashMap<unsigned int, LocalBSSimpleList<TESObjectREFR*>*>::Entry* pEntry = OverlappedMultiboundMap.pTable;
        uint32_t uiCount = OverlappedMultiboundMap.uiCapacity;
        while (uiCount) {
            --uiCount;
            if (pEntry->pNext) {
                clearRefList(pEntry->key, pEntry->value);
                pEntry->pNext = nullptr;
            }
            ++pEntry;
        }
        LocalMemoryManager::Free(OverlappedMultiboundMap.pTable);
        OverlappedMultiboundMap.pTable = nullptr;
        OverlappedMultiboundMap.uiCapacity = 0;
    } else {
        OverlappedMultiboundMap.uiCapacity = 0;
    }
    OverlappedMultiboundMap.uiFree = 0;
    OverlappedMultiboundMap.uiLastFree = 0;
}
}   // namespace ns_TESWorldSpace_ClearMultiBoundRefs
#pragma pop_macro("LocalMemoryManager")

// @f4 0x1404949c0  shared/tesforms/world/TESWorldSpace.cpp:350
namespace ns_TESWorldSpace_GetPortalGraph {
class BSPortalGraph;
struct TESWorldSpace {
    char m_pad_0x0[0x160];
    BSPortalGraph* spPortalGraph;
    BSPortalGraph* GetPortalGraph();
};

BSPortalGraph* TESWorldSpace::GetPortalGraph() { return spPortalGraph; }
}   // namespace ns_TESWorldSpace_GetPortalGraph

// @f4 0x1404949d0  shared/tesforms/world/TESWorldSpace.cpp:356
namespace ns_TESWorldSpace_CreatePortalGraph {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
inline void *allocate(size_t size, unsigned alignment = 0) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, alignment, alignment != 0);
}

struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
};
template <class T> struct NiPointer {
  T *value;
  void reset(T *p) {
    T *old = value;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->references);
      value = p;
      if (old && !AtomicDecrement(&old->references))
        old->DeleteThis();
    }
  }
};
struct NiNode : NiRefObject {};
struct BSPortalGraph : NiRefObject {
  char graphData[0x60];
  NiPointer<NiNode> sharedNode;
  char portalData[0x48];
  unsigned worldID;
};
extern BSPortalGraph *BSPortalGraph_ctor(void *);
extern NiNode *NiNode_ctor(void *, unsigned);
extern FixedString *BSFixedString_ctor_char(FixedString *, const char *);
extern void BSFixedString_dtor(FixedString *);
extern void NiObjectNET_SetName_2(NiNode *, const FixedString *);
struct ShaderScene;
struct ShaderSceneMethods {
  void *slots[65];
  void (*setNode)(ShaderScene *, unsigned, NiNode *);
};
struct ShaderScene {
  const ShaderSceneMethods *methods;
};
extern ShaderScene *BSShaderManager_St;
extern const unsigned BSTScatterTableKernel_deadbeef_BSPointerHandle_BSMultiBoundNode, BSTScatterTableKernel_deadbeef_BSMultiBoundNode_BSPointerHandle;
struct BoundMap {
  char policies[12];
  unsigned capacity, freeCount, lastFree;
  const unsigned *sentinel;
  void *allocator;
  void *entries;
  explicit BoundMap(const unsigned *end)
      : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
};
struct TESWorldSpace {
  char formHeader[0x14];
  unsigned formID;
  char worldData[0x148];
  NiPointer<BSPortalGraph> portalGraph;
  BoundMap *multiboundRefMap, *refMultiboundMap;
  NiPointer<NiNode> multiboundNode, portalSharedNode;
    BSPortalGraph * CreatePortalGraph();
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() const { etMemContextS = previous; }
};
BSPortalGraph *TESWorldSpace::CreatePortalGraph() {
  MemoryContext category(24);
  if (!portalGraph.value) {
    void *block = allocate(0xc8);
    portalGraph.reset(block ? BSPortalGraph_ctor(block) : 0);
    portalGraph.value->worldID = formID;
    if (!multiboundRefMap)
      multiboundRefMap =
          new (allocate(sizeof(BoundMap))) BoundMap(&BSTScatterTableKernel_deadbeef_BSPointerHandle_BSMultiBoundNode);
    if (!refMultiboundMap)
      refMultiboundMap =
          new (allocate(sizeof(BoundMap))) BoundMap(&BSTScatterTableKernel_deadbeef_BSMultiBoundNode_BSPointerHandle);
    block = allocate(0x140, 16);
    multiboundNode.reset(block ? NiNode_ctor(block, 0) : 0);
    NiNode *multi = multiboundNode.value;
    FixedString multiName;
    NiObjectNET_SetName_2(multi, BSFixedString_ctor_char(&multiName, "MultiBoundNode Node"));
    BSFixedString_dtor(&multiName);
    BSShaderManager_St->methods->setNode(BSShaderManager_St, 8,
                                    multiboundNode.value);
    block = allocate(0x140, 16);
    portalSharedNode.reset(block ? NiNode_ctor(block, 0) : 0);
    NiNode *shared = portalSharedNode.value;
    FixedString sharedName;
    NiObjectNET_SetName_2(shared, BSFixedString_ctor_char(&sharedName, "Portal-shared Node"));
    BSFixedString_dtor(&sharedName);
    BSShaderManager_St->methods->setNode(BSShaderManager_St, 9,
                                    portalSharedNode.value);
    portalGraph.value->sharedNode.reset(portalSharedNode.value);
  }
  BSPortalGraph *graph = portalGraph.value;
  category.restore();
  return graph;
}
}   // namespace ns_TESWorldSpace_CreatePortalGraph

// @f4 0x140494f90  shared/tesforms/world/TESWorldSpace.cpp:433
namespace ns_TESWorldSpace_AttachPortalGraph {
// Release the two optional references held by the object through the global
// manager's dispatch table. The manager pointer and the table slot are fixed
// by the engine's layout.
struct DispatchTable;

struct Manager {
    DispatchTable* table;
};

struct DispatchTable {
    char pad[0x208];
    void (*dispatch)(Manager* manager, int code, void* item);
};

extern "C" Manager* BSShaderManager_St;

class NiNode;
struct TESWorldSpace {
    char pad[0x178];
    NiNode* spMultiboundNode;
    NiNode* spPortalSharedNode;
    void AttachPortalGraph();
};

void TESWorldSpace::AttachPortalGraph()
{
    void* a = spMultiboundNode;
    if (a) {
        Manager* manager = BSShaderManager_St;
        manager->table->dispatch(manager, 8, a);
    }
    void* b = spPortalSharedNode;
    if (b) {
        Manager* manager = BSShaderManager_St;
        manager->table->dispatch(manager, 9, b);
    }
}
}   // namespace ns_TESWorldSpace_AttachPortalGraph

// @f4 0x140494ff0  shared/tesforms/world/TESWorldSpace.cpp:442
namespace ns_TESWorldSpace_DetachPortalGraph {
extern "C" void* BSShaderManager_St;

class NiNode;
struct TESWorldSpace {
    uint8_t unk00[0x178];
    NiNode* spMultiboundNode;
    NiNode* spPortalSharedNode;
};

extern "C" void TESWorldSpace_DetachPortalGraph(TESWorldSpace* self)
{
    if (self->spMultiboundNode != nullptr) {
        void* obj = BSShaderManager_St;
        void** vtable = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0x1e8 / 8])(obj, self->spMultiboundNode);
    }
    if (self->spPortalSharedNode != nullptr) {
        void* obj = BSShaderManager_St;
        void** vtable = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0x1e8 / 8])(obj, self->spPortalSharedNode);
    }
}
}   // namespace ns_TESWorldSpace_DetachPortalGraph

// @f4 0x140495160  shared/tesforms/world/TESWorldSpace.cpp:3222
namespace ns_TESWorldSpace_IsFixedRef {
class TESFileArray;
struct TESBoundObject
{
    void* vtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

struct TESObjectREFR
{
    uint64_t referenceState[28];
    const TESBoundObject* data_pObjectReference;
};

bool TESWorldSpace_IsFixedRef(TESObjectREFR* apRef)
{
    bool accepted = false;
    if (apRef && apRef->data_pObjectReference)
    {
        switch (apRef->data_pObjectReference->cFormType)
        {
        case 0x12:
        case 0x1b:
        case 0x1f:
        case 0x20:
        case 0x24:
        case 0x25:
        case 0x28:
        case 0x29:
        case 0x2a:
        case 0x2e:
        case 0x37:
            accepted = true;
            break;
        }
    }
    return accepted;
}
}   // namespace ns_TESWorldSpace_IsFixedRef

// @f4 0x1404957f0  shared/tesforms/world/TESWorldSpace.cpp:3455
namespace ns_TESWorldSpace_FindClosestLandingZone {

struct Reference;
struct ReferenceSearch;

struct SearchResults {
    Point3 origin;
    float closestDistance;
    Reference* closest;
    float alternateDistance;
    Reference* alternate;
};

void TESWorldSpace_ForEachDragonLandZone_FindClosestLandingZoneFunctor(ReferenceSearch*, SearchResults*);

Reference* TESWorldSpace_FindClosestLandingZone(ReferenceSearch* search, const Point3& arLocation,
                        bool abLand, bool abCrash)
{
    const float initialDistance = 3.402823466e+38f;
    SearchResults functor = {
        { arLocation.x, arLocation.y, arLocation.z }, initialDistance, nullptr, initialDistance, nullptr
    };
    TESWorldSpace_ForEachDragonLandZone_FindClosestLandingZoneFunctor(search, &functor);

    if (abLand && abCrash) {
        return functor.alternateDistance > functor.closestDistance ? functor.closest : functor.alternate;
    }
    if (!abLand && abCrash) {
        return functor.alternate;
    }
    return functor.closest;
}
}   // namespace ns_TESWorldSpace_FindClosestLandingZone

// @f4 0x1404958a0  shared/tesforms/world/TESWorldSpace.cpp:3477
namespace ns_TESWorldSpace_FindClosestLandingZones {
struct Arg1;
struct Localm38;
struct Arg2;
struct Arg3;

struct Arg1
{
	float f0;
	float f4;
	float f8;
};

struct Localm38
{
	float f0;
	float f4;
	float f8;
	unsigned int uc;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
	char pad28[0x8];
};

struct Arg2
{
	unsigned __int64 u0;
};

struct Arg3
{
	unsigned __int64 u0;
};

void TESWorldSpace_ForEachDragonLandZone_FindClosestLandingZoneFunctor(float, void*);

void TESWorldSpace_FindClosestLandingZones(void*, Arg1* arLocation, Arg2* arpClosestLandMarker, Arg3* arpClosestCrashMarker)
{
	Localm38 functor;
	float v0 = arLocation->f0;
	float v1 = arLocation->f4;
	functor.uc = 0x7f7fffff;
	functor.u10 = 0;
	functor.u18 = 0x7f7fffff;
	functor.u20 = 0;
	functor.f0 = v0;
	float v2 = arLocation->f8;
	functor.f4 = v1;
	functor.f8 = v2;
	TESWorldSpace_ForEachDragonLandZone_FindClosestLandingZoneFunctor(v2, &functor);
	arpClosestLandMarker->u0 = functor.u10;
	unsigned __int64 u202 = functor.u20;
	arpClosestCrashMarker->u0 = u202;
}
}   // namespace ns_TESWorldSpace_FindClosestLandingZones

// @f4 0x140495920  shared/tesforms/world/TESWorldSpace.cpp:3560
extern const float real_7f7fffff;
struct __declspec(align(16)) QueryPoint4 {
  float x;
  float y;
  float z;
  float scale;
};
struct PositionQuery {
  QueryPoint4 point;
  void *result;
};
extern void TESWorldSpace_ForEachPerch_FindClosestPerchFunctor(void *owner, PositionQuery *query);
// src: reasoned — resolves a result from a position and the shared query scale.
void *QueryResultAtPosition(void *owner, const float *position) {
  PositionQuery query = {{position[0], position[1], position[2], real_7f7fffff},
                         0};
  TESWorldSpace_ForEachPerch_FindClosestPerchFunctor(owner, &query);
  return query.result;
}

// @f4 0x140495980  shared/tesforms/world/TESWorldSpace.cpp:3573
namespace ns_TESWorldSpace_AddPersistentRef {
extern void *TESWorldSpace_CreatePersistentCell(void *context);
extern void *ExtraDataList_GetPersistentCell(void *extraData);
extern void TESObjectCELL_AddReference_TESObjectCELL_Reference(void *owner, void *reference, bool keepCurrent);
inline bool IsReferenceOwnerLocked(uint32_t flags) { return (flags >> 14) & 1; }
// src: reasoned — updates reference ownership unless its ownership flag is
// locked.
void UpdateUnlockedReferenceOwner(void *context, void *apRef) {
  if (apRef) {
    uint8_t *data = static_cast<uint8_t *>(apRef);
    if (!IsReferenceOwnerLocked(
            *reinterpret_cast<const uint32_t *>(data + 0x10))) {
      void *owner = TESWorldSpace_CreatePersistentCell(context);
      void *current = ExtraDataList_GetPersistentCell(*reinterpret_cast<void **>(data + 0x100));
      if (current != owner)
        TESObjectCELL_AddReference_TESObjectCELL_Reference(owner, apRef, false);
    }
  }
}
}   // namespace ns_TESWorldSpace_AddPersistentRef

// @f4 0x1404959e0  shared/tesforms/world/TESWorldSpace.cpp:3594
namespace ns_TESWorldSpace_RemovePersistentRef {
class TESObjectREFR;
struct TESWorldSpace_RemovePersistentRef_Target;
void TESObjectCELL_RemoveReference(TESWorldSpace_RemovePersistentRef_Target* target, void* value);

// Reasoned: hands the value to the target at 0x70 when both exist.
struct TESWorldSpace
{
    void TESWorldSpace_RemovePersistentRef(TESObjectREFR* value);

    uint8_t               unk00[0x70];
    TESWorldSpace_RemovePersistentRef_Target* pPersistentCell; // 0x70
};

void TESWorldSpace::TESWorldSpace_RemovePersistentRef(TESObjectREFR* apRef)
{
    if (apRef && pPersistentCell)
        TESObjectCELL_RemoveReference(pPersistentCell, apRef);
}
}   // namespace ns_TESWorldSpace_RemovePersistentRef

// @f4 0x140495a00  shared/tesforms/world/TESWorldSpace.cpp:3620
namespace ns_TESWorldSpace_GetPersistentCell {
class TESObjectCELL;
struct TESWorldSpace {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName;
    uint64_t unk30;
    uint64_t TextureName;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t CellMap_pTerminator;
    uint64_t unk60;
    uint64_t CellMap_pTable;
    TESObjectCELL* pPersistentCell;
    TESObjectCELL* GetPersistentCell();
};

TESObjectCELL* TESWorldSpace::GetPersistentCell() {
    return pPersistentCell;
}
}   // namespace ns_TESWorldSpace_GetPersistentCell

// @f4 0x140495a10  shared/tesforms/world/TESWorldSpace.cpp:3628
namespace ns_TESWorldSpace_CreatePersistentCell {
// Returns the object at +0x70, creating it first when missing (a 0xF0-byte object, initialized, set up and attached
// through TESWorldSpace_AddCell), with the TLS allocation context set to 103 for the duration.

extern __declspec(thread) int32_t etMemContextS;

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = saved; }

	int32_t saved;
};

struct MemoryManager
{
	void UpdateInitState(int32_t* a_state);
	void* Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct TESObjectCELL
{
	TESObjectCELL* TESObjectCELL_ctor();
	void TESObjectCELL_SetPersistentCell(bool a_flag);
	void TESObjectCELL_CreateCellData();
};

struct TESWorldSpace
{
	TESObjectCELL* TESWorldSpace_CreatePersistentCell();
	void TESWorldSpace_AddCell(TESObjectCELL* a_object);

	uint64_t unk00;  // 00
	uint64_t SourceFiles;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t strFullName;  // 28
	uint64_t unk30;  // 30
	uint64_t TextureName;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t CellMap_pTerminator;  // 58
	uint64_t unk60;  // 60
	uint64_t CellMap_pTable;  // 68
	TESObjectCELL* pPersistentCell;  // 70
};

TESObjectCELL* TESWorldSpace::TESWorldSpace_CreatePersistentCell()
{
	AllocContext context(103);
	if (!pPersistentCell) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);
		void* memory = MemoryManager_Instance_cbuffer.Allocate(0xF0, 0, false);
		TESObjectCELL* object = memory ? static_cast<TESObjectCELL*>(memory)->TESObjectCELL_ctor() : 0;
		object->TESObjectCELL_SetPersistentCell(true);
		object->TESObjectCELL_CreateCellData();
		TESWorldSpace_AddCell(object);
	}
	TESObjectCELL* result = pPersistentCell;
	context.Restore();
	return result;
}
}   // namespace ns_TESWorldSpace_CreatePersistentCell

// @f4 0x140495f50  shared/tesforms/world/TESWorldSpace.cpp:3767
namespace ns_TESWorldSpace_BuildTeleportDoorList {
extern void *BSTObjectArenaScrapAlloc_Allocate(const BSTObjectArenaScrapAlloc *self,
                           unsigned auiSize);

template <class T, class Allocator, unsigned PageSize>
class BSTObjectArena : public Allocator {
public:
  struct Page {
    T items[PageSize];
    Page *next;
  };
  Page *pHead;
  Page **ppTail;
  Page *pCurr, *pAvail;
  T *pCurrAddPos, *pCurrHeadPos;
  unsigned Size;

  Page *NewPage() {
    Page *page = pAvail;
    if (page)
      pAvail = page->next;
    else
      page = static_cast<Page *>(BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Page)));
    if (page) {
      page->next = 0;
      *ppTail = page;
      ppTail = &page->next;
    } else
      return 0;
    return page;
  }

  T *AddSlot() {
    if (!pCurr || pCurrAddPos == pCurr->items + PageSize) {
      pCurr = NewPage();
      pCurrAddPos = reinterpret_cast<T *>(pCurr);
      if (!pCurrHeadPos)
        pCurrHeadPos = pCurrAddPos;
    }
    T *slot = pCurrAddPos++;
    ++Size;
    return slot;
  }
};

template <class T> struct DoorArray : BSTArrayHeapAllocator, BSTArrayBase {
  struct iterator {
    T *ptr;
    iterator(T *p) : ptr(p) {}

    T operator*() const { return *ptr; }
    iterator &operator++() {
      ++ptr;
      return *this;
    }
    bool operator!=(const iterator &rhs) const { return ptr != rhs.ptr; }
  };
  bool empty() const { return size == 0; }
  iterator begin() const {
    return iterator(empty() ? 0 : static_cast<T *>(data));
  }
  iterator end() const {
    return iterator(empty() ? 0 : static_cast<T *>(data) + size);
  }
};

class TESWorldSpace {
  char worldState[0x148];
  DoorArray<TESObjectREFR *> TeleportDoorCache;

public:
  void BuildTeleportDoorList(
      BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> &arOutArray)
      const;
};

// src: PC_PDB_2019 0x140495f50
void TESWorldSpace::BuildTeleportDoorList(
    BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> &arOutArray)
    const {
  for (auto door : TeleportDoorCache) {
    TESObjectREFR **slot = arOutArray.AddSlot();
    if (slot)
      new (slot) TESObjectREFR *(door);
  }
}
}   // namespace ns_TESWorldSpace_BuildTeleportDoorList

// @f4 0x140496060  shared/tesforms/world/TESWorldSpace.cpp:3788
namespace ns_TESWorldSpace_FindTeleportDoorsForLocation {

struct Results
{
    char pad00[0x38];
    uint32_t count;             // 0x38
};

float TESObjectREFR_GetDistanceSqFromPoint(TESObjectREFR* object, const void* position);
TESObjectREFR** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(Results* results);

struct TESWorldSpace
{
    char pad00[0x148];
    TESObjectREFR** TeleportDoorCache_pBuffer;    // 0x148
    uint32_t TeleportDoorCache_iAllocSize;          // 0x150
    uint32_t pad154;
    uint32_t TeleportDoorCache_iSize;              // 0x158

    TESObjectREFR** begin() { return TeleportDoorCache_iSize == 0 ? 0 : TeleportDoorCache_pBuffer; }
    TESObjectREFR** end() { return TeleportDoorCache_iSize == 0 ? 0 : TeleportDoorCache_pBuffer + TeleportDoorCache_iSize; }

    int TESWorldSpace_FindTeleportDoorsForLocation(const void* position, float radius, Results* results);
};

int TESWorldSpace::TESWorldSpace_FindTeleportDoorsForLocation(const void* arLocation, float aRadius, Results* arRetDoors)
{
    float radiusSquared = aRadius * aRadius;
    TESObjectREFR** it = begin();
    TESObjectREFR** last = end();
    for (; it != last; ++it)
    {
        TESObjectREFR* object = *it;
        if ((uint8_t)(object->iFormFlags >> 11) & 1)
            continue;
        if (TESObjectREFR_GetDistanceSqFromPoint(object, arLocation) > radiusSquared)
            continue;
        TESObjectREFR** slot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(arRetDoors);
        if (slot)
            *slot = object;
    }
    return arRetDoors->count;
}
}   // namespace ns_TESWorldSpace_FindTeleportDoorsForLocation

// @f4 0x140496120  shared/tesforms/world/TESWorldSpace.cpp:3861
namespace ns_TESWorldSpace_BuildMapMarkerList_BSTArray {
class TESObjectREFR;
template<int, int> class BSUntypedPointerHandle;
template<class, class> class BSPointerHandle;
template<class, class> class BSTArray;
typedef BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> >, BSTArrayHeapAllocator> MarkerArray;
class TESObjectCELL { public: void AddMapMarkersToList(MarkerArray&); };
class TESWorldSpace {
    char worldHeader[0x70];
    TESObjectCELL* cell;
    char cellData[0x12];
    unsigned char parentFlags;
    char worldData[0xfd];
    TESWorldSpace* parent;
    TESWorldSpace* mapParent() const {
        if (parent && !(parentFlags & 4)) return 0;
        return parent;
    }
public:
    void BuildMapMarkerList(MarkerArray&, bool);
};
struct WorldIterator {
    TESWorldSpace** current;
    explicit WorldIterator(TESWorldSpace** ptr) : current(ptr) {}
    TESWorldSpace* operator*() const { return *current; }
    void operator++() { ++current; }
    bool operator!=(WorldIterator other) const { return current != other.current; }
};
struct WorldArray {
    TESWorldSpace** data;
    unsigned capacity, flags, size;
    WorldIterator begin() const { if (!size) return WorldIterator(0); return WorldIterator(data); }
    WorldIterator end() const { return WorldIterator(!size ? 0 : data + size); }
};
struct DataHandler { char otherForms[0x758]; WorldArray worlds; };
extern DataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
// src: PC_PDB_2019 0x140496120
void TESWorldSpace::BuildMapMarkerList(MarkerArray& arOutArray, bool abLocalOnly) {
    if (mapParent() && !abLocalOnly) {
        mapParent()->BuildMapMarkerList(arOutArray, false);
        return;
    }
    if (cell) cell->AddMapMarkersToList(arOutArray);
    if (!abLocalOnly) {
        const WorldArray& worlds = BSTSingletonSDMBase_pinstanceS_TESDataHandler->worlds;
        for (WorldIterator it = worlds.begin(), end = worlds.end(); it != end; ++it) {
            TESWorldSpace* world = *it;
            if (world && world->mapParent() == this && world->cell)
                world->cell->AddMapMarkersToList(arOutArray);
        }
    }
}
}   // namespace ns_TESWorldSpace_BuildMapMarkerList_BSTArray

// @f4 0x140496220  shared/tesforms/world/TESWorldSpace.cpp:3884
namespace ns_TESWorldSpace_BuildMapMarkerList_BSScrapArray {
class TESObjectREFR;
template<int, int> class BSUntypedPointerHandle;
template<class, class> class BSPointerHandle;
template<class> class BSScrapArray;
typedef BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > > MarkerArray;
class TESObjectCELL { public: void AddMapMarkersToList(MarkerArray&); };
class TESWorldSpace {
    char worldHeader[0x70];
    TESObjectCELL* cell;
    char cellData[0x12];
    unsigned char parentFlags;
    char worldData[0xfd];
    TESWorldSpace* parent;
    TESWorldSpace* mapParent() const {
        if (parent && !(parentFlags & 4)) return 0;
        return parent;
    }
public:
    void BuildMapMarkerList(MarkerArray&, bool);
};
struct WorldIterator {
    TESWorldSpace** current;
    explicit WorldIterator(TESWorldSpace** ptr) : current(ptr) {}
    TESWorldSpace* operator*() const { return *current; }
    void operator++() { ++current; }
    bool operator!=(WorldIterator other) const { return current != other.current; }
};
struct WorldArray {
    TESWorldSpace** data;
    unsigned capacity, flags, size;
    WorldIterator begin() const { if (!size) return WorldIterator(0); return WorldIterator(data); }
    WorldIterator end() const { return WorldIterator(!size ? 0 : data + size); }
};
struct DataHandler { char otherForms[0x758]; WorldArray worlds; };
extern DataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
// src: PC_PDB_2019 0x140496220
void TESWorldSpace::BuildMapMarkerList(MarkerArray& arOutArray, bool abLocalOnly) {
    if (mapParent() && !abLocalOnly) {
        mapParent()->BuildMapMarkerList(arOutArray, false);
        return;
    }
    if (cell) cell->AddMapMarkersToList(arOutArray);
    if (!abLocalOnly) {
        const WorldArray& worlds = BSTSingletonSDMBase_pinstanceS_TESDataHandler->worlds;
        for (WorldIterator it = worlds.begin(), end = worlds.end(); it != end; ++it) {
            TESWorldSpace* world = *it;
            if (world && world->mapParent() == this && world->cell)
                world->cell->AddMapMarkersToList(arOutArray);
        }
    }
}
}   // namespace ns_TESWorldSpace_BuildMapMarkerList_BSScrapArray

// @f4 0x140496360  shared/tesforms/world/TESWorldSpace.cpp:4292
namespace ns_TESWorldSpace_GetLocationForWorldCoord {
// Looks up the entry for a world position's 4096-unit cell in a hash map keyed by packed cell coordinates,
// falling back to TESWorldSpace_GetLocation when the cell has no entry.

extern const float real_3f800000;  // 1.0f

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct CellMapEntry
{
	uint32_t key;          // 00
	void* value;           // 08
	CellMapEntry* next;    // 10
};

struct TESWorldSpace
{
	void* TESWorldSpace_GetLocation();
	void* TESWorldSpace_GetLocationForWorldCoord(const float* a_pos);

	uint64_t unk000;  // 000
	uint64_t SourceFiles;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t strFullName;  // 028
	uint64_t unk030;  // 030
	uint64_t TextureName;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t CellMap_pTerminator;  // 058
	uint64_t unk060;  // 060
	uint64_t CellMap_pTable;  // 068
	uint64_t pPersistentCell;  // 070
	uint64_t pTerrainManager;  // 078
	uint64_t pClimate;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t FixedPersistentRefMap_pTerminator;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t FixedPersistentRefMap_pTable;  // 0C0
	uint64_t MobilePersistentRefs_pBuffer;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t OverlappedMultiboundMap_pTerminator;  // 0F8
	uint64_t unk100;  // 100
	uint64_t OverlappedMultiboundMap_pTable;  // 108
	uint64_t pSkyCell;  // 110
	uint32_t unk118;         // 118
	uint32_t unk11C;         // 11C
	uint32_t unk120;         // 120
	uint32_t LocationMap_uiSize;       // 124
	uint32_t LocationMap_uiFree;      // 128
	uint32_t LocationMap_uiLastFree;     // 12C
	CellMapEntry* LocationMap_pTerminator;    // 130
	uint64_t unk138;         // 138
	CellMapEntry* LocationMap_pTable;   // 140
};

static inline int FloorToInt(float a_value)
{
	float truncated = (float)(int)a_value;
	if (!(a_value - truncated >= 0.0f))
		truncated -= real_3f800000;
	return (int)truncated;
}

void* TESWorldSpace::TESWorldSpace_GetLocationForWorldCoord(const float* aCoord)
{
	int cellX = FloorToInt(aCoord[0]) >> 12;
	int cellY = FloorToInt(aCoord[1]) >> 12;
	uint32_t key = (uint32_t)(cellX << 16) | (uint16_t)cellY;

	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, key, 0);

	CellMapEntry* result = 0;
	if (LocationMap_pTable) {
		CellMapEntry* entry = &LocationMap_pTable[hash & (LocationMap_uiSize - 1)];
		if (entry && entry->next) {
			do {
				if (entry->key == key) {
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != LocationMap_pTerminator);
		}
	}

	void* value;
	bool found = result != 0;
	if (found)
		value = result->value;
	if (found && value)
		return value;
	return TESWorldSpace_GetLocation();
}
}   // namespace ns_TESWorldSpace_GetLocationForWorldCoord

// @f4 0x140496450  shared/tesforms/world/TESWorldSpace.cpp:4311
namespace ns_TESWorldSpace_SetLocationForCellKey {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == this->m_sentinel) {
                            if (prev)
                                prev->next = this->m_sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != this->m_sentinel);
            }
        }
    }
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};


typedef BSTScatterTableTraits<uint32_t, BGSLocation*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BGSLocation*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    LocationMapTraits;

// src: PC_PDB_2019 (BSTHashMap<uint32_t, BGSLocation*, BSTDefaultScatterTable>; layout from the code)
struct LocationHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<LocationMapTraits> m_table;     // 08
};

// src: PC_PDB_2019
class TESWorldSpace
{
public:
    void SetLocationForCellKey(uint32_t auiKey, BGSLocation* apLoc);

    uint8_t pad000[0x118];
    LocationHashMap LocationMap;                    // 118
};

// src: PC_PDB_2019 0x140496450
void TESWorldSpace::SetLocationForCellKey(uint32_t auiKey, BGSLocation* apLoc)
{
    FormTypeScope scope(0x68);
    if (apLoc)
        LocationMap.m_table.SetAt(auiKey, apLoc);
    else
        LocationMap.m_table.Remove(auiKey);
    scope.Restore();
}
}   // namespace ns_TESWorldSpace_SetLocationForCellKey

// @f4 0x1404965f0  shared/tesforms/world/TESWorldSpace.cpp:478
namespace ns_TESWorldSpace_AddToSky {
class BGSLocation;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;

class ExtraDataList {
public:
    TESForm* GetStartingWorldOrCell() throw();
    void SetStartingWorldOrCellForRef(TESObjectREFR* apRef) throw();
};

class TESObjectCELL {
public:
    char form[64];
    unsigned short cCellFlags;
    char pad42[2];
    unsigned char cCellState;
    char pad45[131];
    TESWorldSpace* pWorldSpace;
    bool IsInterior() const { return (cCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }
    void RemoveReference(TESObjectREFR* apRef) throw();
    void AddReference(TESObjectREFR* apRef, bool abOnTop) throw();
};


struct ReferenceMethods {
    void* formOperations[13];
    bool (*AddChange)(TESObjectREFR*, unsigned);
    void* refOperations[176];
    TESObjectCELL* (*GetSaveParentCell)(TESObjectREFR*);
};

class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR {
public:
    ReferenceMethods* methods;
    char pad08[18];
    unsigned char formType;
    char pad1b[5];
    BSHandleRefObject handleRef;
    char pad30[136];
    TESObjectCELL* parentCell;
    char data[48];
    LOADED_REF_DATA* loadedData;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;

    void IncRefCount() { handleRef.IncRefCount(); }
    void DecRefCount() { handleRef.DecRefCount(); }
    BGSLocation* GetCurrentLocation() const throw();
    void EnsureStartingPosition() throw();
    TESWorldSpace* GetWorldspace() throw();
    void RegisterWithPrecomputedVisibility() const throw();
};

extern bool TESObjectREFR_GetRefPersists(const TESObjectREFR* self) throw();

class BGSLargeRefData {
public:
    static bool IsLargeRef(TESObjectREFR* apRef) throw();
};


namespace TESObjectREFR_Events {
void SendActorLocationChange(const NiPointer<TESObjectREFR>& ahRef, BGSLocation* apOldLoc, BGSLocation* apNewLoc) throw();
}

class TESWorldSpace {
public:
    char form[112];
    TESObjectCELL* pPersistentCell;
    TESObjectCELL* GetSkyCell() throw();
    void AddPersistentRef(TESObjectREFR* apRef) throw();
    void AddToSky(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x1404965f0
void TESWorldSpace::AddToSky(TESObjectREFR* apRef) {
    if (!apRef) return;
    TESObjectCELL* pSkyCell = GetSkyCell();
    if (!pSkyCell) return;

    TESObjectREFR* pActor = apRef->formType == 0x41 ? apRef : 0;
    BGSLocation* pOldLoc = pActor ? pActor->GetCurrentLocation() : 0;

    apRef->EnsureStartingPosition();
    if (!apRef->extraList->GetStartingWorldOrCell())
        apRef->extraList->SetStartingWorldOrCellForRef(apRef);

    bool bPersistent = TESObjectREFR_GetRefPersists(apRef);
    TESWorldSpace* pOldWorld = 0;
    if (bPersistent) {
        TESObjectCELL* pCell = apRef->methods->GetSaveParentCell(apRef);
        if (pCell) pOldWorld = pCell->GetWorldSpace();
    }
    if (!pOldWorld) pOldWorld = apRef->GetWorldspace();

    if (bPersistent && pOldWorld && pOldWorld != this && pOldWorld->pPersistentCell)
        pOldWorld->pPersistentCell->RemoveReference(apRef);

    TESObjectCELL* pParentCell = apRef->parentCell;
    pSkyCell->AddReference(apRef, false);
    if (!pParentCell || pParentCell->cCellState != 8)
        apRef->RegisterWithPrecomputedVisibility();

    if (!BGSLargeRefData::IsLargeRef(apRef))
        apRef->methods->AddChange(apRef, 8);

    if (bPersistent && pOldWorld != this && pOldWorld)
        AddPersistentRef(apRef);

    if (pActor) {
        BGSLocation* pNewLoc = pActor->GetCurrentLocation();
        if (pNewLoc != pOldLoc) {
            NiPointer<TESObjectREFR> spref(apRef);
            TESObjectREFR_Events::SendActorLocationChange(spref, pOldLoc, pNewLoc);
        }
    }
}
}   // namespace ns_TESWorldSpace_AddToSky

// @f4 0x1404967c0  shared/tesforms/world/TESWorldSpace.cpp:550
namespace ns_TESWorldSpace_RemoveFromSky {
class NiRefObject
{
public:
    virtual void v00();
    virtual void Destroy() throw();
    volatile long refCount;     // 0x08 (0x28 in the form)
};

struct TESObjectREFR
{
    char pad00[0x1a];
    uint8_t cFormType;               // 0x1a
    char pad1b[5];
    NiRefObject counted;  // 0x20 (refCount lands at 0x28)
};

struct Obj;
struct Self;

Obj* TESWorldSpace_GetSkyCell(Self* self) throw();
void TESObjectCELL_RemoveReference(Obj* obj, TESObjectREFR* form) throw();
void TESObjectREFR_MoveRefToNewSpace(TESObjectREFR* form, int flags, Self* self) throw();
void* TESObjectREFR_GetCurrentLocation(TESObjectREFR* form) throw();
void Actor_RemoveFarSkinObject(TESObjectREFR* form) throw();

struct FormPtr
{
    explicit FormPtr(TESObjectREFR* f) throw() : form(f)
    {
        if (form)
            _InterlockedIncrement(&form->counted.refCount);
    }
    ~FormPtr() throw()
    {
        TESObjectREFR* f = form;
        if (f)
        {
            NiRefObject* c = &f->counted;
            if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
                c->Destroy();
        }
    }

    TESObjectREFR* form;
};

void TESObjectREFR_Events_SendActorLocationChange(FormPtr* ptr, void* from, void* to) throw();

void TESWorldSpace_RemoveFromSky(Self* self, TESObjectREFR* form)
{
    if (!form)
        return;
    Obj* obj = TESWorldSpace_GetSkyCell(self);
    if (!obj)
        return;
    TESObjectREFR* typed = 0;
    if (form->cFormType == 0x41)
        typed = form;
    void* before = 0;
    if (typed)
        before = TESObjectREFR_GetCurrentLocation(typed);
    TESObjectCELL_RemoveReference(obj, form);
    TESObjectREFR_MoveRefToNewSpace(form, 0, self);
    if (typed)
    {
        Actor_RemoveFarSkinObject(typed);
        void* after = TESObjectREFR_GetCurrentLocation(typed);
        if (after != before)
        {
            FormPtr ptr(form);
            TESObjectREFR_Events_SendActorLocationChange(&ptr, before, after);
        }
    }
}
}   // namespace ns_TESWorldSpace_RemoveFromSky

// @f4 0x1404969b0  shared/tesforms/world/TESWorldSpace.cpp:644
namespace ns_TESWorldSpace_PutAllFullLODRefsInSky {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};


// A worldspace.  src: RTTI
class TESWorldSpace {
public:
    // TESWorldSpace::GetSkyCell  // src: modding community (Buffout 4 PDB)
    TESObjectCELL* TESWorldSpace_GetSkyCell();
    // TESWorldSpace::PutAllFullLODRefsInSky  // src: modding community (Buffout 4 PDB)
    static void PutAllFullLODRefsInSky();

    uint8_t pad000[0x1a];
    uint8_t formType;  // src: modding community (TESForm, +0x1a)
    uint8_t pad01b[0x55];
    TESObjectCELL* persistentCell;  // src: reasoned (+0x70)
};

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TESDataHandler {
    uint8_t pad000[0x758];  // src: reasoned (the worldspaces start at +0x758)
    PointerArray<TESWorldSpace> worldSpaces;
};

// The data handler.  src: reasoned
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// Moves the persistent references of every worldspace into its sky cell.
void TESWorldSpace::PutAllFullLODRefsInSky()
{
    for (TESWorldSpace* worldSpace : BSTSingletonSDMBase_pinstanceS_TESDataHandler->worldSpaces) {
        if (worldSpace && worldSpace->formType == 0x4a) {
            TESObjectCELL* cell = worldSpace->persistentCell;
            if (cell) {
                cell->AssignPersistentRefsToCell(worldSpace->TESWorldSpace_GetSkyCell());
            }
        }
    }
}
}   // namespace ns_TESWorldSpace_PutAllFullLODRefsInSky

// @f4 0x140496df0  shared/tesforms/world/TESWorldSpace.cpp:4340
namespace ns_TESWorldSpace_CalcCurrentVisitableDims {
struct TESWorldSpace;
struct TESRegion {
  char formHeader[0x10];
  unsigned flags;
  char regionState[0x30 - 0x14];
  TESWorldSpace *worldSpace;
  bool flag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
  float GetRegionMinX() const;
  float GetRegionMinY() const;
  float GetRegionMaxX() const;
  float GetRegionMaxY() const;
};
struct RegionLink {
  TESRegion *region;
  RegionLink *next;
};
struct TESRegionList : RegionLink {
  virtual ~TESRegionList();
};
struct TESDataHandler {
  char loadedForms[0xf50];
  TESRegionList *regions;
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
static int cellCoordinate(float world) {
  float whole = float(int(world));
  if (!(world - whole >= 0))
    whole -= 1.0f;
  return int(whole) >> 12;
}
struct TESWorldSpace {
  char worldData[0x1d8];
  NiPoint2 minimumCoords, maximumCoords;
  void CalcCurrentVisitableDims(short &, short &, short &, short &, bool, int) const;
};
void TESWorldSpace::CalcCurrentVisitableDims(short &auiOutMinX, short &auiOutMinY, short &auiOutMaxX,
                                  short &auiOutMaxY, bool abReachableOnly,
                                  int aiCellsBeyondBorder) const {
  auiOutMinX = short(cellCoordinate(minimumCoords.x));
  auiOutMinY = short(cellCoordinate(minimumCoords.y));
  auiOutMaxX = short(cellCoordinate(maximumCoords.x));
  auiOutMaxY = short(cellCoordinate(maximumCoords.y));
  if (abReachableOnly) {
    int margin = 10;
    if (aiCellsBeyondBorder != INT_MAX)
      margin = aiCellsBeyondBorder;
    bool first = true;
    TESRegionList *entry = BSTSingletonSDMBase_pinstanceS_TESDataHandler->regions;
    while (entry) {
      TESRegion *region = entry->region;
      RegionLink *const &link = entry->next;
      if (!region)
        break;
      TESRegionList *next;
      if (link)
        next = static_cast<TESRegionList *>(link);
      else
        next = 0;
      entry = next;
      if (region->flag(6) && !region->flag(5) && region->worldSpace == this) {
        if (first) {
          auiOutMinX = short(cellCoordinate(region->GetRegionMinX()) - margin);
          auiOutMinY = short(cellCoordinate(region->GetRegionMinY()) - margin);
          auiOutMaxX = short(cellCoordinate(region->GetRegionMaxX()) + margin);
          auiOutMaxY = short(cellCoordinate(region->GetRegionMaxY()) + margin);
          first = false;
        } else {
          int x0 = cellCoordinate(region->GetRegionMinX()) - margin;
          auiOutMinX = short(auiOutMinX < x0 ? auiOutMinX : x0);
          int y0 = cellCoordinate(region->GetRegionMinY()) - margin;
          auiOutMinY = short(auiOutMinY < y0 ? auiOutMinY : y0);
          int x1 = cellCoordinate(region->GetRegionMaxX()) + margin;
          auiOutMaxX = short(auiOutMaxX > x1 ? auiOutMaxX : x1);
          int y1 = cellCoordinate(region->GetRegionMaxY()) + margin;
          auiOutMaxY = short(auiOutMaxY > y1 ? auiOutMaxY : y1);
        }
      }
    }
  }
}
}   // namespace ns_TESWorldSpace_CalcCurrentVisitableDims

// @f4 0x1404972a0  shared/tesforms/world/TESWorldSpace.cpp:4681
namespace ns_TESWorldSpace_ReleaseLowResMaxHeightData {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct TESWorldSpace {
    uint8_t unk00[0x2c8];
    void* pMaxHeightData;
};

extern "C" void TESWorldSpace_ReleaseLowResMaxHeightData(TESWorldSpace* self)
{
    void* p = self->pMaxHeightData;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
    self->pMaxHeightData = nullptr;
}
}   // namespace ns_TESWorldSpace_ReleaseLowResMaxHeightData

// @f4 0x140497300  shared/tesforms/world/TESWorldSpace.cpp:4723
namespace ns_TESWorldSpace_QHasMaxHeightData {
struct TESWorldSpace {
    char m_pad_0x0[0x2c8];
    void* pMaxHeightData;
    bool QHasMaxHeightData();
};

bool TESWorldSpace::QHasMaxHeightData() { return pMaxHeightData != 0; }
}   // namespace ns_TESWorldSpace_QHasMaxHeightData

// @f4 0x1404974f0  shared/tesforms/world/TESWorldSpace.cpp:4794
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESWorldSpace_GetFlightMaxHeightAtPoint {
#define NIPOINT3_SPECIAL_MEMBERS

template <class T, class HandleType>
class BSPointerHandle {
public:
    uint32_t handle;
};

template <int N, int M>
class BSUntypedPointerHandle {};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        if (!size)
            return 0;
        return static_cast<T*>(Allocator::data);
    }
    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(Allocator::data) + size;
    }

    template <class F>
    void ForEach(F& functor)
    {
        for (T* it = begin(), *itEnd = end(); it != itEnd; ++it) {
            if (functor(*it) != BSContainer::kContinue)
                return;
        }
    }
};

struct LOADED_CELL_DATA;

class TESObjectCELL : public TESForm {
public:
    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spExtraList_pPtr;
    uint64_t pCellDataInterior;
    uint64_t pCellLand;
    uint64_t unk60;
    uint64_t pNavMeshes;
    uint64_t ReferencesA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t spAutoWater_pPtr;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t WaterSet_pTerminator;
    uint64_t unkB0;
    uint64_t WaterSet_pTable;
    uint64_t unkC0;
    uint64_t unkC8;
    LOADED_CELL_DATA* pCellLoaded;
};

class TESWorldSpace : public TESForm {
public:
    bool GetMaxHeightAtPoint(const NiPoint3& aPoint, float& afOutMaxHeight) const;
    bool GetFlightMaxHeightAtPoint(const NiPoint3& aPoint, float afRadius, float& afOutMaxHeight) const;

    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t TextureName_pData;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t CellMap_pTerminator;
    uint64_t unk60;
    uint64_t CellMap_pTable;
    uint64_t pPersistentCell;
    uint64_t pTerrainManager;
    uint64_t pClimate;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t FixedPersistentRefMap_pTerminator;
    uint64_t unkB8;
    uint64_t FixedPersistentRefMap_pTable;
    uint64_t MobilePersistentRefs_pBuffer;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t OverlappedMultiboundMap_pTerminator;
    uint64_t unk100;
    uint64_t OverlappedMultiboundMap_pTable;
    TESObjectCELL* pSkyCell;
};

struct FlightAvoidAreaCheckFunctor {
    FlightAvoidAreaCheckFunctor(const NiPoint3& aPos, float afRadius, float& afMaxHeight)
        : pos(aPos), fRadius(afRadius), fMaxHeight(afMaxHeight)
    {
    }

    BSContainer::ForEachResult FlightAvoidAreaCheckFunctor_operator_call(const ObjectRefHandle& aHandle) const;
    BSContainer::ForEachResult operator()(const ObjectRefHandle& aHandle) const { return FlightAvoidAreaCheckFunctor_operator_call(aHandle); }

    const NiPoint3& pos;
    float fRadius;
    float& fMaxHeight;
};

struct LOADED_CELL_DATA {
    uint64_t unk00[45];
    BSTArray<ObjectRefHandle> FlightAvoidAreas;
};

// src: PC_PDB_2019 0x1404974f0
bool TESWorldSpace::GetFlightMaxHeightAtPoint(const NiPoint3& aPoint, float afRadius, float& afOutMaxHeight) const
{
    bool bResult = true;
    int iRadius = ((unsigned int)afRadius + 127) & ~127;
    int iX = (int)aPoint.x;
    int iMinX = iX - iRadius;
    int iMaxX = iX + iRadius;
    int iY = (int)aPoint.y;
    int iMinY = iY - iRadius;
    int iMaxY = iY + iRadius;
    NiPoint3 pos((float)iMinX, (float)iMinY, aPoint.z);
    while (!(pos.y > (float)iMaxY)) {
        while (!(pos.x > (float)iMaxX)) {
            float fheight;
            if (GetMaxHeightAtPoint(pos, fheight)) {
                if (fheight > afOutMaxHeight)
                    afOutMaxHeight = fheight;
            } else {
                bResult = false;
            }
            if (pSkyCell) {
                LOADED_CELL_DATA* pLoaded = pSkyCell->pCellLoaded;
                FlightAvoidAreaCheckFunctor flightAvoidAreaCheckFunctor(pos, afRadius, afOutMaxHeight);
                if (pLoaded)
                    pLoaded->FlightAvoidAreas.ForEach(flightAvoidAreaCheckFunctor);
            }
            pos.x += 128.0f;
        }
        pos.x = (float)iMinX;
        pos.y += 128.0f;
    }
    return bResult;
}
}   // namespace ns_TESWorldSpace_GetFlightMaxHeightAtPoint
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140497a70  shared/tesforms/world/TESWorldSpace.cpp:3964
namespace ns_TESWorldSpace_RemoveDuplicateReferences {
struct ReferenceCollection;
uint32_t TESObjectCELL_RemoveDuplicateReferences(const ReferenceCollection* collection);

struct RegistryEntry
{
    uint64_t key;
    ReferenceCollection* collection;
    RegistryEntry* next;
};

struct RegistryIterator
{
    RegistryEntry* current;
    RegistryEntry* end;

    void SkipEmpty()
    {
        bool found = false;
        while (!found && current < end)
        {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }

    void Advance()
    {
        do
        {
            ++current;
        } while (current < end && !current->next);
    }
};

struct RegistryTable
{
    uint32_t hashSeed;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t freeHint;
    RegistryEntry* chainEnd;
    void* allocator;
    RegistryEntry* entries;

    RegistryIterator Begin() const
    {
        RegistryIterator iterator = {0, 0};
        if (entries)
        {
            iterator.current = entries;
            iterator.end = entries + capacity;
            iterator.SkipEmpty();
        }
        return iterator;
    }

    RegistryEntry* End() const
    {
        return entries ? entries + capacity : 0;
    }
};

struct TESWorldSpace
{
    unsigned char registryPrefix[0x48];
    RegistryTable table;

    uint32_t TESWorldSpace_RemoveDuplicateReferences() const;
};

uint32_t TESWorldSpace::TESWorldSpace_RemoveDuplicateReferences() const
{
    uint32_t total = 0;
    RegistryIterator iterator = table.Begin();
    RegistryEntry* end = table.End();
    for (; iterator.current != end; iterator.Advance())
    {
        if (iterator.current && iterator.current->collection)
            total += TESObjectCELL_RemoveDuplicateReferences(iterator.current->collection);
    }
    return total;
}
}   // namespace ns_TESWorldSpace_RemoveDuplicateReferences

// @f4 0x140497f90  shared/tesforms/world/TESWorldSpace.cpp:4118
namespace ns_TESWorldSpace_IsParentForm {
class TESWorldSpace;

bool TESWorldSpace_IsParentForm(const TESWorldSpace*)
{
    return true;
}
}   // namespace ns_TESWorldSpace_IsParentForm

// @f4 0x140497fa0  shared/tesforms/world/TESWorldSpace.cpp:4127
namespace ns_TESWorldSpace_IsFormTypeChild {
class TESWorldSpace;
bool TESObjectCELL_IsFormTypeCellChild(unsigned char character);

// Characters that need no translation are accepted directly; anything else goes to the mapping table.
bool TESWorldSpace_IsFormTypeChild(TESWorldSpace* unused, unsigned char aeType)
{
    (void)unused;
    if (aeType == '?')
        return true;
    if (aeType == 'M')
        return true;
    return TESObjectCELL_IsFormTypeCellChild(aeType);
}
}   // namespace ns_TESWorldSpace_IsFormTypeChild

// @f4 0x140497fc0  shared/tesforms/world/TESWorldSpace.cpp:4136
bool IsCellChildFormType(unsigned char a_formType);

// True for form types 0x3F and 0x4D, else whatever IsCellChildFormType says.
bool TESWorldSpace_IsFormTypeWorldChild(unsigned char a_formType)
{
	if (a_formType == 0x3F)
		return true;
	if (a_formType == 0x4D)
		return true;
	return IsCellChildFormType(a_formType);
}

// @f4 0x140497fe0  shared/tesforms/world/TESWorldSpace.cpp:4218
namespace ns_TESWorldSpace_IsPointInBorderRegion {
class TESRegionPoint
{
public:
    TESRegionPoint(float afX, float afY);

    float fX;
    float fY;
};

class TESRegionPointList
{
public:
    bool IsInsideRegion(const TESRegionPoint* apPoint) const;
};

class TESWorldSpace;

class TESRegion
{
public:
    bool IsBorderRegion() const { return ((iFormFlags >> 6) & 1) != 0; }
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    char pad00[0x10];
    uint32_t iFormFlags;
    char pad14[0x14];
    BSSimpleList<TESRegionPointList*>* pPointLists;
    TESWorldSpace* pWorldSpace;
};

class TESRegionList : public BSSimpleList<TESRegion*>
{
public:
    virtual ~TESRegionList();
};

class TESDataHandler
{
public:
    char pad000[0xf50];
    TESRegionList* pRegionList;
};

// TESDataHandler::pinstanceS
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class TESWorldSpace
{
public:
    bool IsPointInBorderRegion(const NiPoint3& arPoint);

    char pad000[0x88];
    uint8_t cFlags;
};

// src: PC_PDB_2019 0x140497fe0
bool TESWorldSpace::IsPointInBorderRegion(const NiPoint3& arPoint)
{
    if ((cFlags & 4) == 0)
        return true;

    TESRegionPoint regionPoint(arPoint.x, arPoint.y);
    bool bInside = false;
    for (TESRegionList* pIter = BSTSingletonSDMBase_pinstanceS_TESDataHandler->pRegionList; pIter;
         pIter = static_cast<TESRegionList*>(pIter->m_pkNext))
    {
        TESRegion* pRegion = pIter->m_item;
        if (!pRegion)
            break;
        if (pRegion->IsBorderRegion() && !pRegion->IsDeleted() && pRegion->pWorldSpace == this)
        {
            for (BSSimpleList<TESRegionPointList*>* pNode = pRegion->pPointLists; pNode; pNode = pNode->m_pkNext)
            {
                TESRegionPointList* pList = pNode->m_item;
                if (!pList)
                    break;
                if (pList->IsInsideRegion(&regionPoint))
                    bInside = true;
            }
        }
    }
    return bInside;
}
}   // namespace ns_TESWorldSpace_IsPointInBorderRegion

// @f4 0x1404980d0  shared/tesforms/world/TESWorldSpace.cpp:5072
namespace ns_TESWorldSpace_GetDefaultLevelForCell {
// src: PC_PDB_2019 0x1404980d0


struct ZoneData {
    Setting* pMinimumLevel;
    Setting* pMaximumLevel;
};

struct TESWorldSpace {
    char pad00[0x2BC];
    char LvlDataCellStartX;
    char LvlDataCellStartY;
    unsigned char LvlDataCellWidthX;
    unsigned char LvlDataCellWidthY;
    unsigned char* pLvlDataCellA;

    unsigned int GetDefaultLevelForCell(int aX, int aY) const;
};


extern "C" Actor* pPlayer_2;
extern "C" ZoneData pZoneDataA[8];
extern "C" Setting* pZoneDataA_8_pMin;
extern "C" float fLeveledActorMultEasy_uValue_str;

unsigned int TESWorldSpace::GetDefaultLevelForCell(int aX, int aY) const
{
    const unsigned int unlimitedLevel = 0xFFFFFFFFu;
    unsigned int result;
    if (pLvlDataCellA)
    {
        const int x = aX - LvlDataCellStartX;
        const int y = LvlDataCellStartY - aY;
        if (x < (int)LvlDataCellWidthX && y < (int)LvlDataCellWidthY)
        {
            const unsigned int zone = pLvlDataCellA[y * LvlDataCellWidthX + x];
            if (zone)
            {
                Actor* const pActor = pPlayer_2;
                unsigned int playerLevel;
                if (zone < 9)
                {
                    const ZoneData& data = pZoneDataA[zone - 1];
                    playerLevel = pActor->GetLevel();
                    const unsigned int maximumLevel = data.pMaximumLevel->uValue.u;
                    result = data.pMinimumLevel->uValue.u;
                    if (playerLevel > maximumLevel)
                        return maximumLevel;
                }
                else
                {
                    playerLevel = pActor->GetLevel();
                    result = pZoneDataA_8_pMin->uValue.u;
                    if (playerLevel > unlimitedLevel)
                        return unlimitedLevel;
                }
                if (playerLevel >= result)
                    return playerLevel;
                goto done;
            }
        }
    }
    {
        const float scale = fLeveledActorMultEasy_uValue_str;
        const unsigned short level = pPlayer_2->GetLevel();
        const float scaled = (float)level * scale;
        const unsigned int scaledLevel = (unsigned int)(__int64)scaled;
        result = scaledLevel > 1u ? scaledLevel : 1u;
    }
done:
    return result;
}
}   // namespace ns_TESWorldSpace_GetDefaultLevelForCell

// @f4 0x1404981f0  shared/tesforms/world/TESWorldSpace.cpp:4154
namespace ns_TESWorldSpace_GetOffsetData {
// src: PC_PDB_2019 0x1404981f0
// Looks up OFFSET_DATA for the root TESFile in this world's offset-data map.

class TESFile {
public:
	TESFile* GetThreadSafeParent();
};

// Q5: private types the shared headers lack; NiTMap shape from the inlined lookup.
template <typename T_Key, typename T_Data>
class NiTMap {
public:
	struct Item {
		Item* m_pkNext;
		T_Key m_key;
		T_Data m_data;
	};

	virtual ~NiTMap() {}
	virtual unsigned int KeyToHashIndex(T_Key key) const { return 0; }
	virtual bool IsKeysEqual(T_Key k0, T_Key k1) const { return k0 == k1; }

	bool GetAt(T_Key key, T_Data& data) {
		Item* item = m_ppkHashTable[KeyToHashIndex(key)];
		while (item) {
			if (IsKeysEqual(key, item->m_key)) {
				data = item->m_data;
				return true;
			}
			item = item->m_pkNext;
		}
		return false;
	}

private:
	unsigned int m_uiHashSize;
	Item** m_ppkHashTable;
};

class TESWorldSpace {
public:
	struct OFFSET_DATA {
		uint8_t _opaque[1];
	};

protected:
	OFFSET_DATA* GetOffsetData(TESFile* apFile);

private:
	uint8_t _pad0[0x1e8];
	NiTMap<TESFile*, OFFSET_DATA*> OffsetDataMap;
};

TESWorldSpace::OFFSET_DATA* TESWorldSpace::GetOffsetData(TESFile* apFile)
{
	TESFile* current = apFile;
	while (current && current->GetThreadSafeParent()) {
		current = current->GetThreadSafeParent();
	}
	OFFSET_DATA* result = nullptr;
	if (!OffsetDataMap.GetAt(current, result)) {
		result = nullptr;
	}
	return result;
}
}   // namespace ns_TESWorldSpace_GetOffsetData

// @f4 0x1404985d0  shared/tesforms/world/TESWorldSpace.cpp:3205
namespace ns_TESWorldSpace_lambda_93906626_operator_call {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void BSSimpleList_TESObjectREFR_dtor(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

uint64_t TESWorldSpace_lambda_93906626_operator_call(uint64_t self,uint64_t parameter0,uint64_t *apList)

{
  int64_t value1;
  int64_t value2;

  if (apList != (uint64_t *)0x0) {
    value1 = apList[1];
    while (value1 != 0) {
      value1 = *(int64_t *)(apList[1] + 8);
      *(uint64_t *)(apList[1] + 8) = 0;
      value2 = apList[1];
      if (value2 != 0) {
        BSSimpleList_TESObjectREFR_dtor((uint64_t)(value2));
        if (MemoryManager_Instance_uiinitFence != 2) {
          MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
        }
        MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value2),(uint64_t)(0));
      }
      apList[1] = value1;
    }
    *apList = 0;
    BSSimpleList_TESObjectREFR_dtor((uint64_t)(apList));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(apList),(uint64_t)(0));
  }
  return BSContainer::Continue;
}
}   // namespace ns_TESWorldSpace_lambda_93906626_operator_call

// @f4 0x1404986f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESWorldSpace_lambda_7eed95d9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESWorldSpace_lambda_7eed95d9_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESWorldSpace_lambda_7eed95d9_operator_call

// @f4 0x140498770  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESWorldSpace_lambda_c6f21d18_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESWorldSpace_lambda_c6f21d18_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESWorldSpace_lambda_c6f21d18_operator_call

// @f4 0x1404987f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESWorldSpace_lambda_fc512008_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESWorldSpace_lambda_fc512008_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESWorldSpace_lambda_fc512008_operator_call

// @f4 0x140498880  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWorldSpace_lambda_cd7a3f66_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESWorldSpace_lambda_cd7a3f66_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESWorldSpace_lambda_cd7a3f66_operator_call

// @f4 0x1404988a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWorldSpace_lambda_cd7a3f66_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESWorldSpace_lambda_cd7a3f66_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESWorldSpace_lambda_cd7a3f66_helper_func_cdecl

// @f4 0x140498930  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWorldSpace_lambda_5f31e5a4_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(DispatchSink* sink, Record* record);

bool TESWorldSpace_lambda_5f31e5a4_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_ModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESWorldSpace_lambda_5f31e5a4_operator_call

// @f4 0x140498980  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWorldSpace_lambda_5f31e5a4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESWorldSpace_lambda_5f31e5a4_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESWorldSpace_lambda_5f31e5a4_helper_func_cdecl

// @f4 0x140498a20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWorldSpace_lambda_d15f8b49_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESWorldSpace_lambda_d15f8b49_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESWorldSpace_lambda_d15f8b49_operator_call

// @f4 0x140498a70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWorldSpace_lambda_d15f8b49_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESWorldSpace_lambda_d15f8b49_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESWorldSpace_lambda_d15f8b49_helper_func_cdecl

// @f4 0x140498ba0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_NiPointer {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_NiPointer

// @f4 0x140498c70  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation_AlwaysMatchFunctor {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation_AlwaysMatchFunctor

// @f4 0x140498d40  bscore/bsthashmap.h:244
namespace ns_BSTHashMapBase_ConditionalRemoveAt_int {
struct Table
{
    char pad00[0x20];
    void* entries;              // 0x20
};

struct Owner
{
    char pad00[8];
    Table table;      // 0x08

    void BSTHashMapBase_ConditionalRemoveAt_int(const uint32_t* key, void** out);
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_TESObjectCELL(Table* table, void* entries, uint32_t hash, const uint32_t* key, void** out);

void Owner::BSTHashMapBase_ConditionalRemoveAt_int(const uint32_t* arKey, void** arFunctor)
{
    Table* t = &table;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *arKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESObjectCELL(t, t->entries, hash, arKey, arFunctor);
}
}   // namespace ns_BSTHashMapBase_ConditionalRemoveAt_int

// @f4 0x140498da0  bscore/BSTScatterTable.h:606
struct RmEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t val;
    RmEntry* next;
};

struct MatchFunctor {
    uint64_t target;
};

struct RmTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    RmEntry* sentinel;

    // Conditionally removes a 32-bit keyed entry from the scatter table if its value matches the functor target.
    // src: PC_PDB_2019 0x140498da0
    bool ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const uint32_t& key, MatchFunctor& matchFn);
};

bool RmTable::ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const uint32_t& key, MatchFunctor& matchFn) {
    bool removed = false;
    if (entries) {
        RmEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            RmEntry* prev = 0;
            do {
                if (cur->key == k) {
                    removed = (cur->val == matchFn.target);
                    if (removed) {
                        RmEntry* next = cur->next;
                        if (next == sentinel) {
                            if (prev) {
                                prev->next = sentinel;
                            }
                            cur->next = 0;
                        } else {
                            cur->next = 0;
                            memcpy_s(cur, sizeof(RmEntry), next, sizeof(RmEntry));
                            next->next = 0;
                        }
                        ++freeCount;
                    } else {
                        cur = sentinel;
                    }
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}

// @f4 0x140498e80  bscore/BSTScatterTable.h:1167
namespace ns_BSTScatterTableBase_ConditionalRemoveAtImpl_int {
struct LocatorEntry;
struct LocatorValue;
struct LocatorTable
{
    uint32_t capacity;
    uint32_t size;
    LocatorEntry* firstFree;
    LocatorEntry* end;
    void* allocator;
    LocatorEntry* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESObjectCELL(LocatorTable* table, LocatorEntry* entries, uint32_t hash,
                   const uint32_t* key, LocatorValue* value);

bool BSTScatterTableBase_ConditionalRemoveAtImpl_int(LocatorTable* table, const uint32_t* aKey, LocatorValue* arFunctor)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectCELL(table, table->entries, hash, aKey, arFunctor);
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveAtImpl_int

// @f4 0x140498f00  bscore/bstarrayalg.h:220
namespace ns_Find_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_TESObjectREFR {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_TESObjectREFR(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_TESObjectREFR

// @f4 0x140498f70  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_FlightAvoidAreaCheckFunctor {
class FlightAvoidAreaCheckFunctor
{
public:
    uint32_t FlightAvoidAreaCheckFunctor_operator_call(uint32_t* element);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_FlightAvoidAreaCheckFunctor(FlightAvoidAreaCheckFunctor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_FlightAvoidAreaCheckFunctor(FlightAvoidAreaCheckFunctor* functor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        result = functor->FlightAvoidAreaCheckFunctor_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_FlightAvoidAreaCheckFunctor

// @f4 0x140498fe0  shared/tesforms/world/TESWorldSpace.h:382
namespace ns_TESWorldSpace_ForEachCell_ForEachReferenceFunc_LargeRefDataUpdateFunc {
template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Value value_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type entry_type;
    entry_type* pTable;

    // Name inferred from the iterator's empty-slot test.
    static bool IsEmptySlot(const entry_type* current, const entry_type* last)
    {
        return current < last && !current->pNext;
    }

    struct ConstIterator
    {
        // Iterator field and accessor names are inferred.
        const entry_type* pCurrent;
        const entry_type* pEnd;

        typename Traits::value_type GetValue() const
        {
            typename Traits::value_type value = typename Traits::value_type();
            if (pCurrent)
                value = pCurrent->Value;
            return value;
        }

        void operator++()
        {
            do {
                ++pCurrent;
            } while (IsEmptySlot(pCurrent, pEnd));
        }

        bool operator!=(const ConstIterator& other) const { return pCurrent != other.pCurrent; }
    };
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::table_type::entry_type entry_type;
    typedef typename Traits::table_type::ConstIterator ConstIterator;

    ConstIterator begin() const
    {
        const entry_type* current = 0;
        const entry_type* last = 0;
        if (this->pTable) {
            last = this->pTable + this->uiSize;
            current = this->pTable;
            while (this->IsEmptySlot(current, last))
                ++current;
        }
        ConstIterator it = {current, last};
        return it;
    }

    ConstIterator end() const
    {
        const entry_type* last = this->pTable ? this->pTable + this->uiSize : 0;
        ConstIterator it = {last, last};
        return it;
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};



class TESFullName : public BaseFormComponent { BGSLocalizedString cFullName; };
class TESTexture : public BaseFormComponent { BSFixedString strTextureName; };

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESObjectCELL
{
public:
    template <class F> BSContainer::ForEachResult ForEachReference(const F&);
};

class LargeRefDataUpdateFunc;
template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (pCell)
            result = pCell->ForEachReference(rFunc);
        return result;
    }
};

class TESWorldSpace : public TESForm, public TESFullName, public TESTexture
{
    BSTHashMap<int, TESObjectCELL*> CellMap;
    TESObjectCELL* pPersistentCell;
public:
    template <class F> BSContainer::ForEachResult ForEachCell(F& aFunc, TESObjectCELL* apStartCell);
};

// src: PC_PDB_2019 0x140498fe0
template <class F>
BSContainer::ForEachResult TESWorldSpace::ForEachCell(F& aFunc, TESObjectCELL* apStartCell)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pPersistentCell)
        result = aFunc(pPersistentCell);
    const auto last = CellMap.end();
    auto it = CellMap.begin();
    if (apStartCell) {
        while (it != last && result == BSContainer::kContinue) {
            TESObjectCELL* pCell = it.GetValue();
            ++it;
            if (apStartCell == pCell) {
                result = aFunc(pCell);
                break;
            }
        }
    }
    while (it != last && result == BSContainer::kContinue) {
        TESObjectCELL* pCell = it.GetValue();
        ++it;
        result = aFunc(pCell);
    }
    return result;
}

template BSContainer::ForEachResult TESWorldSpace::ForEachCell(ForEachReferenceFunc<LargeRefDataUpdateFunc>&, TESObjectCELL*);
}   // namespace ns_TESWorldSpace_ForEachCell_ForEachReferenceFunc_LargeRefDataUpdateFunc

// @f4 0x140499130  shared/tesforms/world/TESWorldSpace.cpp:3371
namespace ns_TESWorldSpace_ForEachDragonLandZone_FindClosestLandingZoneFunctor {
extern "C" {
    struct SpinLock {
        uint32_t owner;
        long lockCount;
    };
    extern SpinLock TESWorldSpace_PersistentDataLock;
    void __fastcall BSSpinLock_Lock(SpinLock* lock, const char* name);
    int32_t __fastcall CallFunctorForEachDragonMarkerInRefPtrArray_operator_call(void** visPtr, uint32_t key, void* val);
}

struct AutoSpinLock {
    SpinLock* lock;
    __forceinline AutoSpinLock(SpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    __forceinline ~AutoSpinLock() {
        long c = lock->lockCount;
        if (c - 1 == 0) {
            lock->owner = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&lock->lockCount, 0, c);
        } else {
            _InterlockedDecrement(&lock->lockCount);
        }
    }
};

struct PerchEntry {
    uint32_t key;
    uint32_t pad04;
    void* val;
    PerchEntry* next;
};

struct PerchIter {
    PerchEntry* cur;
    PerchEntry* end;

    __forceinline PerchIter(PerchEntry* e, uint32_t cap) : cur(0), end(0) {
        if (e) {
            cur = e;
            end = e + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    __forceinline void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct PerchMap {
    uint8_t pad00[0xa4];
    uint32_t capacity;
    uint8_t padA8[0x18];
    PerchEntry* entries;

    // Locks the perch table spinlock and iterates occupied perch entries with the perch visitor functor.
    // src: PC_PDB_2019 0x140499130
    void ForEachPerch(void* functor);
};

void PerchMap::ForEachPerch(void* aFunc) {
    AutoSpinLock guard(&TESWorldSpace_PersistentDataLock);
    void* functor = aFunc;
    PerchIter it(entries, capacity);
    PerchEntry* endPtr = entries ? entries + capacity : 0;
    int32_t cont = 1;
    while (it.cur != endPtr && cont == 1) {
        cont = CallFunctorForEachDragonMarkerInRefPtrArray_operator_call(&functor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace ns_TESWorldSpace_ForEachDragonLandZone_FindClosestLandingZoneFunctor

// @f4 0x140499240  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_AddMapMarkersFunctor {
void TESObjectCELL_AddMapMarkersToList_BSTArray(void* a, void* b);

struct Ctx {
    void* key;
    void* arg;
};

struct RealForm {
    uint8_t pad0[0x70];
    void* unk70;
    uint8_t pad78[0x12];
    uint8_t flags;
    uint8_t pad8b[0xfd];
    void* unk188;
};

static inline void* GetOwner(RealForm* form)
{
    void* v = form->unk188;
    if (v) {
        if (!(form->flags & 4)) {
            return 0;
        }
    }
    return v;
}

class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
};

class TESDataHandler {
public:
    void Process(int32_t formType, Ctx* ctx);

    uint64_t unk00;
    uint64_t pSinksA_pBuffer;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t pObjectList;
    BSTFormArray formArrays[159];
};

void TESDataHandler::Process(int32_t aeType, Ctx* arFunc)
{
    RealForm** it;
    BSTFormArray& forms = formArrays[aeType];
    auto t1 = 0 == forms.size ? 0 : (RealForm**)forms.data;
    it = t1;
    RealForm** e;
    e = (forms.size == 0 ? 0 : (RealForm**)forms.data + forms.size);
    for (; it != e; ++it) {
        RealForm* form = *it;
        if (form) {
            if (GetOwner(form) == arFunc->key) {
                void* p = form->unk70;
                if (p) {
                    TESObjectCELL_AddMapMarkersToList_BSTArray(p, arFunc->arg);
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_AddMapMarkersFunctor

// @f4 0x1404992e0  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_AddMapMarkersScrapFunctor {
void TESObjectCELL_AddMapMarkersToList_BSScrapArray(void* a, void* b);

struct AddMapMarkersScrapFunctor {
    void* pParent;
    void* rBuiltList;
};

struct RealForm {
    uint8_t pad0[0x70];
    void* unk70;
    uint8_t pad78[0x12];
    uint8_t flags;
    uint8_t pad8b[0xfd];
    void* unk188;
};

static inline void* GetOwner(RealForm* form)
{
    void* v = form->unk188;
    if (v) {
        if (!(form->flags & 4)) {
            return 0;
        }
    }
    return v;
}

class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
};

class TESDataHandler {
public:
    void ForEachFormOfType(int32_t formType, AddMapMarkersScrapFunctor* ctx);

    uint64_t unk00;
    uint64_t pSinksA_pBuffer;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t pObjectList;
    BSTFormArray formArrays[159];
};

void TESDataHandler::ForEachFormOfType(int32_t aeType, AddMapMarkersScrapFunctor* arFunc)
{
    RealForm** it;
    BSTFormArray& forms = formArrays[aeType];
    auto t1 = 0 == forms.size ? 0 : (RealForm**)forms.data;
    it = t1;
    RealForm** e;
    e = (forms.size == 0 ? 0 : (RealForm**)forms.data + forms.size);
    for (; it != e; ++it) {
        RealForm* form = *it;
        if (form) {
            if (GetOwner(form) == arFunc->pParent) {
                void* p = form->unk70;
                if (p) {
                    TESObjectCELL_AddMapMarkersToList_BSScrapArray(p, arFunc->rBuiltList);
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_AddMapMarkersScrapFunctor

// @f4 0x140499380  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_AddSkyCellDataToArrayFunctor {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int AddSkyCellDataToArrayFunctor_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && AddSkyCellDataToArrayFunctor_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_AddSkyCellDataToArrayFunctor

// @f4 0x1404993f0  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_PutWorldFullLODRefsInSkyFunc {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI; layout src: modding community (TESForm, form type at +0x1a)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
    uint8_t pad1B[0x5];
};

// Form types.  src: modding community (CommonLibF4 ENUM_FORM_ID values)
enum ENUM_FORM_ID {
    kRACE = 0x11,
    kWRLD = 0x4a,
    kLCTN = 0x6b
};


// A worldspace.  src: RTTI; layout src: modding community (CommonLibF4 TESWorldSpace, persistent cell at +0x70)
class TESWorldSpace : public TESForm {
public:
    // TESWorldSpace::GetSkyCell  // src: modding community (Buffout 4 PDB)
    TESObjectCELL* GetSkyCell();

    uint8_t pad20[0x50];
    TESObjectCELL* persistentCell;
};

namespace {
// Moves the persistent references of each worldspace to its sky cell.  src: modding community (Buffout 4 PDB, name)
struct PutWorldFullLODRefsInSkyFunc {
    BSContainer::ForEachResult operator()(TESForm* form)
    {
        if (form->formType == kWRLD) {
            TESWorldSpace* world = static_cast<TESWorldSpace*>(form);
            TESObjectCELL* persistent = world->persistentCell;
            if (persistent) {
                persistent->AssignPersistentRefsToCell(world->GetSkyCell());
            }
        }
        return BSContainer::kContinue;
    }
};
}

// The game's form tables.  src: RTTI; layout src: reasoned (one array of forms per form type at +0x68)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfType<`anonymous_namespace'::PutWorldFullLODRefsInSkyFunc>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void TESDataHandler_ForEachFormOfType_PutWorldFullLODRefsInSkyFunc(ENUM_FORM_ID type, F& functor);

    uint8_t pad00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> formArrays[0x9f];
};

// Calls the functor on each form of one type until it says to stop.
template <>
void TESDataHandler::TESDataHandler_ForEachFormOfType_PutWorldFullLODRefsInSkyFunc<PutWorldFullLODRefsInSkyFunc>(ENUM_FORM_ID type, PutWorldFullLODRefsInSkyFunc& functor)
{
    for (TESForm*& form : formArrays[type]) {
        if (form && functor(form) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_PutWorldFullLODRefsInSkyFunc

// @f4 0x140499470  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_CallFunctorForEachDragonMarkerInRefPtrArray {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t pHeap;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    Entry* entries;
};

int CallFunctorForEachDragonMarkerInRefPtrArray_operator_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_CallFunctorForEachDragonMarkerInRefPtrArray(EntryTable* table, Visitor* aFunctor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = CallFunctorForEachDragonMarkerInRefPtrArray_operator_call(aFunctor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_CallFunctorForEachDragonMarkerInRefPtrArray

// @f4 0x140499510  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_CallFunctorForEachPerchInRefPtrArray {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t pHeap;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    Entry* entries;
};

int CallFunctorForEachPerchInRefPtrArray_operator_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_CallFunctorForEachPerchInRefPtrArray(EntryTable* table, Visitor* aFunctor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = CallFunctorForEachPerchInRefPtrArray_operator_call(aFunctor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_CallFunctorForEachPerchInRefPtrArray

// @f4 0x1404995b0  shared/tesforms/world/TESWorldSpace.cpp:3521
namespace ns_TESWorldSpace_ForEachPerch_FindClosestPerchFunctor {
extern "C" {
    struct SpinLock {
        uint32_t owner;
        long lockCount;
    };
    extern SpinLock TESWorldSpace_PersistentDataLock;
    void __fastcall BSSpinLock_Lock(SpinLock* lock, const char* name);
    int32_t __fastcall CallFunctorForEachPerchInRefPtrArray_operator_call(void** visPtr, uint32_t key, void* val);
}

struct AutoSpinLock {
    SpinLock* lock;
    __forceinline AutoSpinLock(SpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    __forceinline ~AutoSpinLock() {
        long c = lock->lockCount;
        if (c - 1 == 0) {
            lock->owner = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&lock->lockCount, 0, c);
        } else {
            _InterlockedDecrement(&lock->lockCount);
        }
    }
};

struct PerchEntry {
    uint32_t key;
    uint32_t pad04;
    void* val;
    PerchEntry* next;
};

struct PerchIter {
    PerchEntry* cur;
    PerchEntry* end;

    __forceinline PerchIter(PerchEntry* e, uint32_t cap) : cur(0), end(0) {
        if (e) {
            cur = e;
            end = e + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    __forceinline void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct TESWorldSpace {
    uint8_t pad00[0xa4];
    uint32_t FixedPersistentRefMap_uiSize;
    uint8_t padA8[0x18];
    PerchEntry* FixedPersistentRefMap_pTable;

    // Locks the perch table spinlock and iterates occupied perch entries with the closest-perch functor.
    // src: PC_PDB_2019 0x1404995b0
    void ForEachPerch(void* functor);
};

void TESWorldSpace::ForEachPerch(void* aFunc) {
    AutoSpinLock guard(&TESWorldSpace_PersistentDataLock);
    void* functor = aFunc;
    PerchIter it(FixedPersistentRefMap_pTable, FixedPersistentRefMap_uiSize);
    PerchEntry* endPtr = FixedPersistentRefMap_pTable ? FixedPersistentRefMap_pTable + FixedPersistentRefMap_uiSize : 0;
    int32_t cont = 1;
    while (it.cur != endPtr && cont == 1) {
        cont = CallFunctorForEachPerchInRefPtrArray_operator_call(&functor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace ns_TESWorldSpace_ForEachPerch_FindClosestPerchFunctor

// @f4 0x1404996a0  shared/tesforms/world/TESObjectCELL.h:780
namespace ns_TESObjectCELL_ForEachReference_LargeRefDataUpdateFunc {
class TESObjectREFR;

// Payload of the functor a cell's reference walk passes to every reference.
class BGSLargeRefData;
struct LargeRefDataUpdateFunc
{
    BGSLargeRefData* pData;
};

// The reference list of a cell, newest entry last.  src: PDB 1.10.155
class ReferenceList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    TESObjectREFR* Item(__int64 index) { return reinterpret_cast<TESObjectREFR**>(data)[index]; }
};

extern "C" void BSSpinLock_Lock(BSSpinLock* apLock, const char* apName);   // BSSpinLock::Lock  // src: PDB 1.10.155
extern "C" void BGSLargeRefData_AddOverlapDataForRef(void* apData, TESObjectREFR* apRef);       // BGSLargeRefData::AddOverlapDataForRef  // src: PDB 1.10.155

// Holds a spin lock for the duration of its scope.
struct CellLock
{
    CellLock(BSSpinLock* apLock) : pLock(apLock) { BSSpinLock_Lock(pLock, nullptr); }
    ~CellLock()
    {
        if (pLock != nullptr)
        {
            unsigned int uiLockCount = pLock->lockCount;
            unsigned int uiDecremented = uiLockCount - 1;
            if (uiDecremented == 0)
            {
                pLock->owningThread = uiDecremented;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&pLock->lockCount, uiDecremented, uiLockCount);
            }
            else
            {
                _InterlockedDecrement((long*)&pLock->lockCount);
            }
        }
    }

    BSSpinLock* pLock;
};

struct TESObjectCELL // src: PDB 1.10.155
{
    char pad00[0x70];
    ReferenceList ReferencesA; // 0x70
    char pad88[0xC0 - 0x88];
    BSSpinLock kSpinLock; // 0xC0
    int ForEachReference(const LargeRefDataUpdateFunc* apFunc);
};

// TESObjectCELL::ForEachReference<LargeRefDataUpdateFunc>  // src: PDB 1.10.155
// Walks the cell's references under its lock, newest first.
int TESObjectCELL::ForEachReference(const LargeRefDataUpdateFunc* aFunc)
{
    CellLock lock(&kSpinLock);

    for (__int64 i = (int)ReferencesA.size - 1; i >= 0; --i)
    {
        TESObjectREFR* pRef = ReferencesA.Item(i);
        if (pRef != nullptr)
            BGSLargeRefData_AddOverlapDataForRef(aFunc->pData, pRef);
    }

    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_ForEachReference_LargeRefDataUpdateFunc

// @f4 0x140499740  shared/tesforms/world/TESWorldSpace.h:425
extern "C" {
    void TESWorldSpace_ForEachCell_ForEachReferenceFunc_LargeRefDataUpdateFunc(void* param_rcx, void* param_rdx, uint32_t param_r8);
}

void TESWorldSpace_ForEachReference_LargeRefDataUpdateFunc(void* self, void* arFunc)
{
    void* param_rdx_ptr = arFunc;
    uint32_t param_r8_zero = 0;

    TESWorldSpace_ForEachCell_ForEachReferenceFunc_LargeRefDataUpdateFunc(self, &param_rdx_ptr, param_r8_zero);
}

// @f4 0x140499760  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSSimpleList_TESObjectREFR_TESWorldSpace {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSSimpleList_TESObjectREFR_TESWorldSpace(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSSimpleList_TESObjectREFR_TESWorldSpace

// @f4 0x1404997d0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_NiPointer_TESWorldSpace {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_NiPointer_TESWorldSpace(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_NiPointer_TESWorldSpace

// @f4 0x140499840  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESWorldSpace {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_TESWorldSpace(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESWorldSpace

// @f4 0x1404998c0  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_int_TESObjectCELL_BSTScatterTableHeapAllocator {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_int_TESObjectCELL(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                aFunctor(entry, entry + 8);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_int_TESObjectCELL_BSTScatterTableHeapAllocator
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140499980  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_BSSimpleList_TESObjectREFR {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_BSSimpleList_TESObjectREFR(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                aFunctor(entry, entry + 8);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSSimpleList_TESObjectREFR
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140499a40  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_uint_BSTArray_NiPointer_TESObjectREFR {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_uint_BSTArray_NiPointer_TESObjectREFR(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                aFunctor(entry, entry + 8);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BSTArray_NiPointer_TESObjectREFR
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140499b00  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_uint_BGSLocation {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_uint_BGSLocation(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                aFunctor(entry, entry + 8);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BGSLocation
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140499bc0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_lambda_93906626 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

struct TrackedSlot {
    uint32_t id;
    uint32_t unk04;
    void* data;
    void* owner;
};

class SlotListener;
void TESWorldSpace_lambda_93906626_operator_call(SlotListener* listener, uint32_t id, void* data);

struct SlotArray {
    uint32_t unk00;
    uint32_t count;
    uint32_t first;
    uint32_t second;
    uint8_t unk10[0x10];
    TrackedSlot* slots;

    void BSTScatterTableBase_KillTable_lambda_93906626(SlotListener* listener, bool release);
};

// Notifies the listener of every filled slot and empties it, optionally freeing the storage.
void SlotArray::BSTScatterTableBase_KillTable_lambda_93906626(SlotListener* aFunctor, bool abFreeMemory) {
    TrackedSlot* slot = slots;
    if (slot) {
        uint32_t remaining = count;
        if (remaining) {
            do {
                --remaining;
                if (slot->owner) {
                    TESWorldSpace_lambda_93906626_operator_call(aFunctor, slot->id, slot->data);
                    slot->owner = 0;
                }
                ++slot;
            } while (remaining);
        }
        if (abFreeMemory) {
            void* memory = slots;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(memory, false);
            count = 0;
            slots = 0;
        }
    } else {
        count = 0;
    }
    first = count;
    second = count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_93906626

// @f4 0x140499c80  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_int_TESObjectCELL_BSContainer {
// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}


// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
};

namespace BSContainer {
// Deletes the value of every entry.  src: PC_PDB_2019
template <class Key, class Value>
class HashMapDeleter {
public:
    void operator()(const Key&, const Value& value) const { delete value; }
};
}

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t ChunkSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

private:
    template <class Functor>
    void KillTable(Functor& functor, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    entry_type* sentinel;
    typename Traits::allocator_type allocator;
    entry_type* entries;
};

// Hands every used entry to the functor, destroys it and optionally frees the entry block.
// src: PC_PDB_2019 0x140499c80
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& aFunctor, bool abFreeMemory)
{
    if (entries) {
        entry_type* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                aFunctor(entry->key, entry->value);
                entry->next = 0;
                entry->~entry_type();
            }
            ++entry;
        }
        if (abFreeMemory) {
            allocator.Deallocate(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}

typedef BSTScatterTableEntry<int, TESObjectCELL*, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<int, TESObjectCELL*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<int>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

template void BSTScatterTableBase<TableTraits>::KillTable(
    BSContainer::HashMapDeleter<int, TESObjectCELL*>& functor, bool freeEntries);
}   // namespace ns_BSTScatterTableBase_KillTable_int_TESObjectCELL_BSContainer

// @f4 0x140499d50  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSTArray_NiPointer_TESObjectREFR_BSContainer {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_dtor(void* object);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_BSTArray_NiPointer_TESObjectREFR_BSContainer(Container* container, int aFunctor, bool abFreeMemory)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_dtor(data);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* storage = container->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTArray_NiPointer_TESObjectREFR_BSContainer

// @f4 0x140499e50  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSSimpleList_TESObjectREFR_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSSimpleList_TESObjectREFR(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSSimpleList_TESObjectREFR_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSSimpleList_TESObjectREFR(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSSimpleList_TESObjectREFR_NoOpPreviousValueFunctor

// @f4 0x140499fc0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTArray_NiPointer_TESObjectREFR_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSTArray_NiPointer(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSTArray_NiPointer_TESObjectREFR_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTArray_NiPointer(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTArray_NiPointer_TESObjectREFR_NoOpPreviousValueFunctor

// @f4 0x14049a130  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSLocation_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_uint_BGSLocation(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSLocation_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_BGSLocation(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSLocation_NoOpPreviousValueFunctor

// @f4 0x14049a420  bscore/BSTScatterTable.h:1098
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_int {
// The object the lookup runs on.  src: reasoned name
struct LookupOwner {
    uint8_t m_pad00[0x20];
    void* m_field20;  // +0x20
};

// Computes a value from a key.  src: reasoned name
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* value, int32_t key, int32_t flag);
// Attempts the lookup with the computed value.  src: reasoned name
extern "C" int32_t BSTScatterTableKernel_SetAtIfNotPresent_int(void* self, void* field20, uint32_t value,
                                 int32_t* key, void* a3, void* a4);
// Advances the owner's state between attempts.  src: reasoned name
extern "C" void BSTScatterTableBase_Rehash_int_TESObjectCELL(void* self);

// Retries the lookup until it succeeds and reports whether it matched exactly.
// src: reasoned name
bool LookupWithRetry(LookupOwner* self, int32_t* aKey, void* aValue, void* arPreviousValue)
{
    uint32_t computed;
    BSCRC32_GenerateCRC_2(&computed, *aKey, 0);
    uint32_t value = computed;

    int32_t result = BSTScatterTableKernel_SetAtIfNotPresent_int(self, self->m_field20, value, aKey, aValue, arPreviousValue);
    while (result == 0) {
        BSTScatterTableBase_Rehash_int_TESObjectCELL(self);
        result = BSTScatterTableKernel_SetAtIfNotPresent_int(self, self->m_field20, value, aKey, aValue, arPreviousValue);
    }

    return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_int

// @f4 0x14049a4c0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSSimpleList_TESObjectREFR_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSSimpleList_TESObjectREFR_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSSimpleList_TESObjectREFR(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BSSimpleList_TESObjectREFR_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSSimpleList_TESObjectREFR_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSSimpleList_TESObjectREFR(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSSimpleList_TESObjectREFR_BSTScatterTableKernel

// @f4 0x14049a550  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTArray_TESWorldSpace {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTArray_NiPointer_TESObjectREFR_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSTArray_NiPointer(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTArray_TESWorldSpace(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTArray_NiPointer_TESObjectREFR_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSTArray_NiPointer(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTArray_TESWorldSpace

// @f4 0x14049a5e0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSLocation_BSTScatterTableKernel {
struct ScriptEntry;
struct ScriptValue;
struct InsertOptions;

struct ScriptTable
{
    uint32_t capacityMask;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScriptEntry* chainEnd;
    void* allocator;
    ScriptEntry* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSLocation_NoOpPreviousValueFunctor(ScriptTable* table, ScriptEntry* entries, uint32_t hash,
                   const uint32_t* key, const InsertOptions* options, ScriptValue* const* value);
void BSTScatterTableBase_Rehash_uint_BGSLocation(ScriptTable* table);

inline uint32_t HashKey(uint32_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BGSLocation_BSTScatterTableKernel(ScriptTable* table, const uint32_t* aKey,
                   const InsertOptions* aValue, ScriptValue* const* arPreviousValue)
{
    const uint32_t hash = HashKey(*aKey);
    while (!BSTScatterTableKernel_SetAt_BGSLocation_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash_uint_BGSLocation(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSLocation_BSTScatterTableKernel

// @f4 0x14049a670  bscore/BSScrapArray.inl:48
namespace ns_BSScrapArray_WorldSkyCellSaveData_ctor_uint {
struct Obj {
    void* f0;
    void* f8;
    uint32_t f10;
    uint8_t unknown14[4];
    BSTArrayBase base;
};
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_InitialSetup(Obj* self, int a2, int a3);
// Zero-initializes the object, constructs its array base, and configures it.
Obj* BSScrapArray_WorldSkyCellSaveData_ctor_uint(Obj* self, int auiReserveSize, int auiInitialSize)
{
    self->f0 = 0;
    self->f8 = 0;
    self->f10 = 0;
    BSTArrayBase_ctor(&self->base);
    BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_InitialSetup(self, auiReserveSize, auiInitialSize);
    return self;
}
}   // namespace ns_BSScrapArray_WorldSkyCellSaveData_ctor_uint

// @f4 0x14049a6c0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_WorldSkyCellSaveData_ctor_TESWorldSpace {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_WorldSkyCellSaveData_ctor_TESWorldSpace();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_WorldSkyCellSaveData_ctor_TESWorldSpace()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_WorldSkyCellSaveData_ctor_TESWorldSpace

// @f4 0x14049a6f0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_NiPoint3_ctor_TESWorldSpace {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_NiPoint3_ctor_TESWorldSpace();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_NiPoint3_ctor_TESWorldSpace()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_NiPoint3_ctor_TESWorldSpace

// @f4 0x14049a720  bscore/BSTArray.inl:72
namespace ns_BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_ctor_uint {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_ctor_uint(Object* object, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_InitialSetup(object, aiReserveSize, aiInitialSize);
    return object;
}
}   // namespace ns_BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_ctor_uint

// @f4 0x14049a770  bscore/BSTArray.inl:43
namespace ns_BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_ctor_TESWorldSpace {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_ctor_TESWorldSpace();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_ctor_TESWorldSpace()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_ctor_TESWorldSpace

// @f4 0x14049a7a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_ctor_TESWorldSpace {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_NiPoint3_BSScrapArrayAllocator_ctor_TESWorldSpace();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_NiPoint3_BSScrapArrayAllocator_ctor_TESWorldSpace()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_ctor_TESWorldSpace

// @f4 0x14049a7d0  bscore/BSTScatterTable.h:1679
namespace ns_BSTDefaultScatterTable_int_TESObjectCELL_ctor {
void BSTScatterTableBase_ctor_TESObjectCELL(void* apThis);

void* BSTDefaultScatterTable_int_TESObjectCELL_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_TESObjectCELL(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_int_TESObjectCELL_ctor

// @f4 0x14049a850  bscore/bsthashmap.h:455
namespace ns_BSTHashMap_int_TESObjectCELL_BSTDefaultScatterTable_ctor {
void BSTScatterTableBase_ctor_TESObjectCELL(void*);

void* BSTHashMap_int_TESObjectCELL_BSTDefaultScatterTable_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_TESObjectCELL(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMap_int_TESObjectCELL_BSTDefaultScatterTable_ctor

// @f4 0x14049a8d0  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_TESObjectCELL {
void BSTScatterTableBase_ctor_TESObjectCELL(void*);

void* BSTHashMapBase_ctor_TESObjectCELL(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_TESObjectCELL(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_TESObjectCELL

// @f4 0x14049a950  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_TESObjectCELL {
void BSTScatterTableBase_ctor_TESObjectCELL(void* apThis);

void* BSTScatterTable_ctor_TESObjectCELL(void* apThis)
{
	BSTScatterTableBase_ctor_TESObjectCELL(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_TESObjectCELL

// @f4 0x14049a9d0  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_TESObjectCELL {
extern char BSTScatterTableKernel_deadbeef_int_TESObjectCELL;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor_TESObjectCELL(Table* table, uint32_t auiSize)
{
    uint32_t capacity;
    if (auiSize != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < auiSize) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &BSTScatterTableKernel_deadbeef_int_TESObjectCELL;
    Entry* entries;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (auiSize != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_TESObjectCELL

// @f4 0x14049acf0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESWorldSpace_74_ctor {
class TESWorldSpace;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESWorldSpace, 74>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(74, this);
}
}   // namespace ns_ConcreteFormFactory_TESWorldSpace_74_ctor

// @f4 0x14049ad30  gamebryo/corelibs/nimain/nitmap.h:66
namespace ns_NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_ctor {
class TESFile;
class TESWorldSpace
{
public:
    struct OFFSET_DATA;
};
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* NiMalloc_uint64(unsigned int size);
void* memset_2(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(NiMalloc_uint64(hashSize * 8));
        memset_2(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<K, V> >, K, V>
{
public:
    NiTMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTMap@PEAVTESFile@@PEAUOFFSET_DATA@TESWorldSpace@@@@6B@)
template <>
NiTMap<TESFile*, TESWorldSpace::OFFSET_DATA*>::NiTMap(unsigned int hashSize) : NiTMapBase<DFALL<NiTMapItem<TESFile*, TESWorldSpace::OFFSET_DATA*> >, TESFile*, TESWorldSpace::OFFSET_DATA*>(hashSize)
{
}
}   // namespace ns_NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_ctor

// @f4 0x14049ad90  gamebryo/corelibs/nimain/nitmapbase.inl:21
namespace ns_NiTMapBase_ctor_TESWorldSpace {
extern "C" void *NiMalloc_uint64(unsigned int bytes);
extern "C" char NiTMapBase_vftable_TESWorldSpace;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *NiTMapBase_ctor_TESWorldSpace(unsigned int buckets_);
};

MapStub *MapStub::NiTMapBase_ctor_TESWorldSpace(unsigned int uiHashSize)
{
    this->bucketCount = uiHashSize;
    this->vtable = &NiTMapBase_vftable_TESWorldSpace;
    this->size = 0;

    void *table = NiMalloc_uint64(uiHashSize * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace ns_NiTMapBase_ctor_TESWorldSpace

// @f4 0x14049af10
namespace ns_BSScrapArray_WorldSkyCellSaveData_dtor {
struct Anonymous_namespace_WorldSkyCellSaveData;  // `anonymous_namespace'::WorldSkyCellSaveData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<`anonymous_namespace'::WorldSkyCellSaveData, BSScrapArrayAllocator>
struct Anonymous_namespace_WorldSkyCellSaveDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_WorldSkyCellSaveData_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void Anonymous_namespace_WorldSkyCellSaveDataArrayScrap::BSScrapArray_WorldSkyCellSaveData_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_WorldSkyCellSaveData_dtor

// @f4 0x14049af40
namespace ns_BSScrapArray_NiPoint3_dtor {
struct NiPoint3;  // NiPoint3
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<NiPoint3, BSScrapArrayAllocator>
struct NiPoint3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_NiPoint3_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void NiPoint3ArrayScrap::BSScrapArray_NiPoint3_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_NiPoint3_dtor

// @f4 0x14049af70  bscore/BSTArray.inl:155
namespace ns_BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_dtor

// @f4 0x14049afa0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_NiPoint3_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_NiPoint3_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_dtor

// @f4 0x14049b0d0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_int_TESObjectCELL {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_int_TESObjectCELL(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_int_TESObjectCELL(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_int_TESObjectCELL(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_int_TESObjectCELL

// @f4 0x14049b190  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSSimpleList_TESObjectREFR {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSSimpleList_TESObjectREFR(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSSimpleList_TESObjectREFR(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BSSimpleList_TESObjectREFR(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSSimpleList_TESObjectREFR

// @f4 0x14049b250  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSTArray_NiPointer {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSTArray_NiPointer(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSTArray_NiPointer(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BSTArray_NiPointer(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSTArray_NiPointer

// @f4 0x14049b310  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint_BGSLocation {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_uint_BGSLocation(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_uint_BGSLocation(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_uint_BGSLocation(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_BGSLocation

// @f4 0x14049b4a0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESWorldSpace_74_dtor {
class TESWorldSpace;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESWorldSpace, 74>::~ConcreteFormFactory()
{
    UnregisterFormFactory(74);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESWorldSpace_74_dtor

// @f4 0x14049b4d0  gamebryo/corelibs/nimain/nitmap.inl:17
namespace ns_NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_dtor {
// NiTMap<TESFile*, TESWorldSpace::OFFSET_DATA*> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_TESFile_TESWorldSpaceOFFSET_DATA {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_vftable[];
extern const void* const NiTMapBase_vftable_TESWorldSpace[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll_TESWorldSpace(NiTMap_TESFile_TESWorldSpaceOFFSET_DATA* map);
// NiFree
void NiFree_NiMemoryDefines(void* memory);

// src: RTTI: destructor of NiTMap<TESFile*, TESWorldSpace::OFFSET_DATA*> (NiTMapBase destructor inlined)
void DestroyNiTMap_TESFile_TESWorldSpaceOFFSET_DATA(NiTMap_TESFile_TESWorldSpaceOFFSET_DATA* map)
{
    map->vtable = NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_vftable;
    NiTMapBase_RemoveAll_TESWorldSpace(map);
    map->vtable = NiTMapBase_vftable_TESWorldSpace;
    NiTMapBase_RemoveAll_TESWorldSpace(map);
    NiFree_NiMemoryDefines(map->m_ppkHashTable);
}
}   // namespace ns_NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_dtor

// @f4 0x14049b510  gamebryo/corelibs/nimain/nitmapbase.inl:34
namespace ns_NiTMapBase_dtor_TESWorldSpace {
uint64_t NiTMapBase_RemoveAll_TESWorldSpace();
uint64_t NiFree_NiMemoryDefines(uint64_t);

extern unsigned char NiTMapBase_vftable_TESWorldSpace[];

uint64_t NiTMapBase_dtor_TESWorldSpace(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiTMapBase_vftable_TESWorldSpace);
    NiTMapBase_RemoveAll_TESWorldSpace();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    return NiFree_NiMemoryDefines(value3);
}
}   // namespace ns_NiTMapBase_dtor_TESWorldSpace

// @f4 0x14049b570  shared/tesforms/world/TESWorldSpace.h:728
namespace ns_TESWorldSpace_OFFSET_DATA_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct OFFSET_DATA {
    void* pCellFileOffsets;
    void* pCellFileSizes;
};

extern "C" void TESWorldSpace_OFFSET_DATA_dtor(OFFSET_DATA* self)
{
    void* rdi = self->pCellFileOffsets;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
    void* rbx = self->pCellFileSizes;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
}
}   // namespace ns_TESWorldSpace_OFFSET_DATA_dtor

// @f4 0x14049b7e0  shared/tesforms/world/TESWorldSpace.cpp:3492
namespace ns_CallFunctorForEachPerchInRefPtrArray_operator_call {
// src: PC_PDB_2019 0x14049b7e0

typedef struct {
    void** vtable;
    volatile long refCount;
} NiRefObject;

class TESObjectREFR {
public:
    char pad0[0x10];
    unsigned int flags;
    char pad1[0xc];
    NiRefObject m_ref;

    bool IsPerch() const throw();
};

class FindClosestPerchFunctor {
public:
    bool operator()(TESObjectREFR* refr) throw();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* p) throw() : m_pObject(p) { _InterlockedIncrement(&p->m_ref.refCount); }
    ~NiPointer() throw() {
        NiRefObject& ref = m_pObject->m_ref;
        long now = _InterlockedDecrement(&ref.refCount);
        if ((now & 0x3ff) == 0)
            ((void (*)(NiRefObject*))ref.vtable[1])(&ref);
    }
};


namespace BSContainer {
    enum ForEachResult { kForEachResult_Stop = 0, kForEachResult_Continue = 1 };
}

template <class T>
class CallFunctorForEachPerchInRefPtrArray {
public:
    T& Functor;
    BSContainer::ForEachResult operator()(unsigned int, BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> const* array) throw();
};

template <class T>
BSContainer::ForEachResult CallFunctorForEachPerchInRefPtrArray<T>::operator()(unsigned int, BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> const* array) throw()
{
    BSContainer::ForEachResult result = BSContainer::kForEachResult_Continue;
    if (array) {
        unsigned int n = array->size;
        for (unsigned int i = 0; i < n; ++i) {
            TESObjectREFR* p = ((NiPointer<TESObjectREFR> const*)array->data)[i].m_pObject;
            if (p) {
                NiPointer<TESObjectREFR> sp(p);
                unsigned int f = p->flags;
                unsigned char a = (unsigned char)(f >> 11);
                unsigned char b = (unsigned char)(f >> 5);
                if ((a & 1) == 0 && (b & 1) == 0 && p->IsPerch()) {
                    if (!Functor(p)) { result = BSContainer::kForEachResult_Stop; break; }
                }
            }
        }
    }
    return result;
}

template class CallFunctorForEachPerchInRefPtrArray<FindClosestPerchFunctor>;
}   // namespace ns_CallFunctorForEachPerchInRefPtrArray_operator_call

// @f4 0x14049b900  bscore/bsthashmaputils.h:36
class BSContainer_HashMapDeleter_int_TESObjectCELL_operator_call_Object
{
public:
    virtual ~BSContainer_HashMapDeleter_int_TESObjectCELL_operator_call_Object();
};

// Reasoned: functor; deletes the object if any, continues.
int32_t BSContainer_HashMapDeleter_int_TESObjectCELL_operator_call(void* unused1, void* unused2, BSContainer_HashMapDeleter_int_TESObjectCELL_operator_call_Object* object)
{
    if (object)
        delete object;
    return 1;
}

// @f4 0x14049b930  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_NiPointer {
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_dtor(void* entry);

// Releases the entry back to the cache after tearing it down.
int BSContainer_HashMapDeleter_operator_call_NiPointer(void* a, void* b, void* apItem)
{
    if (apItem) {
        BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_dtor(apItem);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apItem, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_NiPointer

// @f4 0x14049b980  shared/tesforms/world/TESWorldSpace.cpp:3813
namespace ns_AddMapMarkersFunctor_operator_call {
// Visitor: for each reference whose linked owner (valid only while flag 4 at +8A is set) is the wanted one, passes
// the argument to the reference's 3D data.  Always continues.

struct Ref3D
{
	void TESObjectCELL_AddMapMarkersToList_BSTArray(void* a_argument);
};

struct LinkedRef
{
	void* LinkedOwner() const
	{
		void* owner = linkedOwner;
		if (owner) {
			if (!(flags8A & 4))
				return 0;
		}
		return owner;
	}

	uint64_t pKeyword;  // 000
	uint64_t pREFR;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	Ref3D* loaded3D;       // 070
	uint64_t unk078;       // 078
	uint64_t unk080;       // 080
	uint16_t unk088;       // 088
	uint8_t flags8A;       // 08A
	uint8_t unk08B;        // 08B
	uint32_t unk08C;       // 08C
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	void* linkedOwner;     // 188
};

struct LinkedRefVisitor
{
	uint32_t AddMapMarkersFunctor_operator_call(LinkedRef* a_ref);  // 1: continue

	void* owner;      // 00
	void* argument;   // 08
};

uint32_t LinkedRefVisitor::AddMapMarkersFunctor_operator_call(LinkedRef* apForm)
{
	if (apForm && apForm->LinkedOwner() == owner && apForm->loaded3D)
		apForm->loaded3D->TESObjectCELL_AddMapMarkersToList_BSTArray(argument);
	return BSContainer::Continue;
}
}   // namespace ns_AddMapMarkersFunctor_operator_call

// @f4 0x14049b9d0  shared/tesforms/world/TESWorldSpace.cpp:3837
namespace ns_AddMapMarkersScrapFunctor_operator_call {
// Visitor: for each reference whose linked owner (valid only while flag 4 at +8A is set) is the wanted one, passes
// the argument to the reference's 3D data.  Always continues.

struct Ref3D
{
	void TESObjectCELL_AddMapMarkersToList_BSScrapArray(void* a_argument);
};

struct LinkedRef
{
	void* LinkedOwner() const
	{
		void* owner = linkedOwner;
		if (owner) {
			if (!(flags8A & 4))
				return 0;
		}
		return owner;
	}

	uint64_t pKeyword;  // 000
	uint64_t pREFR;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	Ref3D* loaded3D;       // 070
	uint64_t unk078;       // 078
	uint64_t unk080;       // 080
	uint16_t unk088;       // 088
	uint8_t flags8A;       // 08A
	uint8_t unk08B;        // 08B
	uint32_t unk08C;       // 08C
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	void* linkedOwner;     // 188
};

struct LinkedRefVisitor
{
	uint32_t AddMapMarkersScrapFunctor_operator_call(LinkedRef* a_ref);  // 1: continue

	void* owner;      // 00
	void* argument;   // 08
};

uint32_t LinkedRefVisitor::AddMapMarkersScrapFunctor_operator_call(LinkedRef* apForm)
{
	if (apForm && apForm->LinkedOwner() == owner && apForm->loaded3D)
		apForm->loaded3D->TESObjectCELL_AddMapMarkersToList_BSScrapArray(argument);
	return BSContainer::Continue;
}
}   // namespace ns_AddMapMarkersScrapFunctor_operator_call

// @f4 0x14049ba20  shared/tesforms/world/TESWorldSpace.cpp:657
namespace ns_AddSkyCellDataToArrayFunctor_operator_call {
namespace BSContainer {
    enum ForEachResult {
        FER_STOP = 0,
        FER_CONTINUE = 1,
    };
}

class TESFileArray;
class TESForm {
public:
    void* __vftable;
    TESFileArray* SourceFiles;          // 0x08
    unsigned int iFormFlags;    // 0x10
    unsigned int iFormID;       // 0x14
};


class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetSkyCell();

    char pad18[0x72];
    unsigned char cFlags;       // 0x8a
};


template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }

    void Add(const T& arItem) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        const uint32_t uiIndex = this->AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != uint32_t(-1)) {
            T* pItem = GetData() + uiIndex;
            if (pItem)
                new (pItem) T(arItem);
        }
    }
};

namespace {
    struct SkyCellData {
        TESWorldSpace* pWorldSpace;
        unsigned int uiSkyCellID;
    };

    class AddSkyCellDataToArrayFunctor {
    public:
        BSContainer::ForEachResult operator()(TESForm* apForm);

        BSScrapArray<SkyCellData>& rArray;
    };
}

// src: PC_PDB_2019 0x14049ba20
BSContainer::ForEachResult AddSkyCellDataToArrayFunctor::operator()(TESForm* apForm)
{
    TESWorldSpace* pWorldSpace = static_cast<TESWorldSpace*>(apForm);
    TESObjectCELL* pSkyCell = pWorldSpace->GetSkyCell();
    if (pSkyCell && !(pWorldSpace->cFlags & 0x40)) {
        SkyCellData data;
        data.pWorldSpace = pWorldSpace;
        data.uiSkyCellID = pSkyCell->iFormID;
        rArray.Add(data);
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_AddSkyCellDataToArrayFunctor_operator_call

// @f4 0x14049bad0  shared/tesforms/world/TESWorldSpace.cpp:3388
namespace ns_FindClosestLandingZoneFunctor_operator_call {
class TESObjectREFR
{
public:
    char pad00[0x18];
    unsigned short formFlagsByte;    // 0x18
    char pad19[0xd0 - 0x1a];
    __m128 location;                // 0xd0
    bool IsDragonCrashMarker();
    bool TestBit4() const { return (formFlagsByte >> 4) & 1; }
    bool TestBit4b() const { return ((formFlagsByte >> 4) & 1) == 1; }
};

bool TESObjectREFR_IsDragonCrashMarker(TESObjectREFR* apRef);

class FindClosestLandingZoneFunctor
{
public:
    bool operator()(TESObjectREFR* apLandingMarker);
    bool IsLandingAreaClear(TESObjectREFR* apLandingMarker);

    NiPoint3 StartLocation;
    float fClosestLandMarkerDistanceSquared;
    TESObjectREFR* pClosestLandMarker;
    float fClosestCrashMarkerDistanceSquared;
    TESObjectREFR* pClosestCrashMarker;
};

// src: PC_PDB_2019 0x14049bad0
bool FindClosestLandingZoneFunctor::operator()(TESObjectREFR* apLandingMarker)
{
    __m128 start;
    start.m128_f32[0] = StartLocation.x;
    start.m128_f32[1] = StartLocation.y;
    start.m128_f32[2] = StartLocation.z;
    __m128 d = _mm_sub_ps(apLandingMarker->location, start);
    float dx = d.m128_f32[0];
    float dy = d.m128_f32[1];
    float dz = d.m128_f32[2];
    float distSqr = dx * dx + dy * dy + dz * dz;
    bool isCrash = TESObjectREFR_IsDragonCrashMarker(apLandingMarker);
    float limit = isCrash ? fClosestCrashMarkerDistanceSquared : fClosestLandMarkerDistanceSquared;
    if (!(distSqr >= limit) && IsLandingAreaClear(apLandingMarker))
    {
        if (!isCrash)
        {
            fClosestLandMarkerDistanceSquared = distSqr;
            pClosestLandMarker = apLandingMarker;
        }
        else if (!apLandingMarker->TestBit4())
        {
            fClosestCrashMarkerDistanceSquared = distSqr;
            pClosestCrashMarker = apLandingMarker;
        }
    }
    return true;
}
}   // namespace ns_FindClosestLandingZoneFunctor_operator_call

// @f4 0x14049bd50  shared/tesforms/world/TESWorldSpace.cpp:735
extern "C" {
    void BGSLargeRefData_AddOverlapDataForRef(void* param_rcx);
}

int32_t LargeRefDataUpdateFunc_operator_call(void* param_rcx, void* param_rdx)
{
    if (param_rdx != nullptr)
    {
        void* val = *(void**)param_rcx;
        BGSLargeRefData_AddOverlapDataForRef(val);
    }

    return 1;
}

// @f4 0x14049bd70  shared/tesforms/world/TESWorldSpace.cpp:628
namespace ns_PutWorldFullLODRefsInSkyFunc_operator_call {
struct CheckTarget {
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint16_t reserved18;
    uint8_t  kindCode;
    uint8_t  reserved1b;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint64_t reserved40;
    uint64_t reserved48;
    uint64_t reserved50;
    uint64_t reserved58;
    uint64_t reserved60;
    uint64_t reserved68;
    void*    boundObject;
};

void* TESWorldSpace_GetSkyCell(CheckTarget* target);
void  TESObjectCELL_AssignPersistentRefsToCell(void* object, void* context);

int PutWorldFullLODRefsInSkyFunc_operator_call(void*, CheckTarget* apForm)
{
    if (!apForm || apForm->kindCode != 0x4a) return BSContainer::Continue;
    void* object = apForm->boundObject;
    if (!object) return BSContainer::Continue;
    void* context = TESWorldSpace_GetSkyCell(apForm);
    TESObjectCELL_AssignPersistentRefsToCell(object, context);
    return BSContainer::Continue;
}
}   // namespace ns_PutWorldFullLODRefsInSkyFunc_operator_call

// @f4 0x14049bde0
namespace ns_BSTArray_scalar_deleting_dtor_NiPointer_TESObjectREFR {
struct EntryArray;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_dtor(EntryArray* array);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

EntryArray* BSTArray_scalar_deleting_dtor_NiPointer_TESObjectREFR(EntryArray* array, uint32_t flags)
{
    BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_dtor(array);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, array, false);
    }
    return array;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_NiPointer_TESObjectREFR

// @f4 0x14049be40
namespace ns_BSTHashMap_int_TESObjectCELL_BSTDefaultScatterTable_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_int_TESObjectCELL(void*, int);

void* BSTHashMap_int_TESObjectCELL_BSTDefaultScatterTable_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_int_TESObjectCELL((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTHashMap_int_TESObjectCELL_BSTDefaultScatterTable_scalar_deleting_dtor

// @f4 0x14049bea0
namespace ns_BSTHashMap_scalar_deleting_dtor_BSMultiBoundNode_TESObjectREFR {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_BSMultiBoundNode_BSPointerHandle(void*, int);

void* BSTHashMap_scalar_deleting_dtor_BSMultiBoundNode_TESObjectREFR(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_BSMultiBoundNode_BSPointerHandle((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTHashMap_scalar_deleting_dtor_BSMultiBoundNode_TESObjectREFR

// @f4 0x14049bf00
namespace ns_BSTHashMap_scalar_deleting_dtor_TESObjectREFR_NiPointer {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_BSPointerHandle_BSMultiBoundNode(void*, int);

void* BSTHashMap_scalar_deleting_dtor_TESObjectREFR_NiPointer(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_BSPointerHandle_BSMultiBoundNode((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTHashMap_scalar_deleting_dtor_TESObjectREFR_NiPointer

// @f4 0x14049bf60
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_int_TESObjectCELL {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<int, TESObjectCELL*>: one slot of the hash table.
struct IntTESObjectCELLEntry {
    uint32_t key;
    void* value;
    IntTESObjectCELLEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    IntTESObjectCELLEntry* BSTScatterTableEntry_scalar_deleting_dtor_int_TESObjectCELL(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
IntTESObjectCELLEntry* IntTESObjectCELLEntry::BSTScatterTableEntry_scalar_deleting_dtor_int_TESObjectCELL(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_int_TESObjectCELL

// @f4 0x14049bfb0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSSimpleList_TESObjectREFR {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, BSSimpleList<TESObjectREFR*>*>: one slot of the hash table.
struct UintBSSimpleListTESObjectREFREntry {
    uint32_t key;
    void* value;
    UintBSSimpleListTESObjectREFREntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBSSimpleListTESObjectREFREntry* BSTScatterTableEntry_scalar_deleting_dtor_BSSimpleList_TESObjectREFR(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBSSimpleListTESObjectREFREntry* UintBSSimpleListTESObjectREFREntry::BSTScatterTableEntry_scalar_deleting_dtor_BSSimpleList_TESObjectREFR(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSSimpleList_TESObjectREFR

// @f4 0x14049c000
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_NiPointer {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_NiPointer(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry::BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_NiPointer(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_NiPointer

// @f4 0x14049c050
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSLocation_BSTScatterTableDefaultKVStorage {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, BGSLocation*>: one slot of the hash table.
struct UintBGSLocationEntry {
    uint32_t key;
    void* value;
    UintBGSLocationEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSLocationEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSLocation_BSTScatterTableDefaultKVStorage(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSLocationEntry* UintBGSLocationEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSLocation_BSTScatterTableDefaultKVStorage(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSLocation_BSTScatterTableDefaultKVStorage

// @f4 0x14049c0a0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESWorldSpace_74_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESWorldSpace;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESWorldSpace, 74>* ConcreteFormFactory_TESWorldSpace_74_scalar_deleting_dtor(ConcreteFormFactory<TESWorldSpace, 74>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESWorldSpace, 74>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESWorldSpace_74_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14049c110
namespace ns_NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_scalar_deleting_dtor {
void NiTMapBase_RemoveAll_TESWorldSpace(void* map);
void NiFree_NiMemoryDefines(void* storage);
extern const void* const NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_vftable[];
extern const void* const NiTMapBase_vftable_TESWorldSpace[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapTESFileTESWorldSpaceOFFSET_DATA; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapTESFileTESWorldSpaceOFFSET_DATA(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_vftable;
    NiTMapBase_RemoveAll_TESWorldSpace(object);
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_TESWorldSpace;
    NiTMapBase_RemoveAll_TESWorldSpace(object);
    NiFree_NiMemoryDefines(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_scalar_deleting_dtor

// @f4 0x14049c190
namespace ns_NiTMapBase_scalar_deleting_dtor_TESWorldSpace {
void NiTMapBase_RemoveAll_TESWorldSpace(void* map);
void NiFree_NiMemoryDefines(void* storage);
extern const void* const NiTMapBase_vftable_TESWorldSpace[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBaseDFALLNiTMapItemTESFileTESWorldSpaceOFFSET_DATATESFileTESWorldSpaceOFFSET_DATA; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBaseDFALLNiTMapItemTESFileTESWorldSpaceOFFSET_DATATESFileTESWorldSpaceOFFSET_DATA(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_TESWorldSpace;
    NiTMapBase_RemoveAll_TESWorldSpace(object);
    NiFree_NiMemoryDefines(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMapBase_scalar_deleting_dtor_TESWorldSpace

// @f4 0x14049c200
namespace ns_BGSTerrainManager_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSTerrainManager_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTerrainManager_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSTerrainManager_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSTerrainManager_scalar_deleting_dtor

// @f4 0x14049c260
namespace ns_TESWorldSpace_OFFSET_DATA_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESWorldSpace_OFFSET_DATA_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESWorldSpace_OFFSET_DATA_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESWorldSpace_OFFSET_DATA_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESWorldSpace_OFFSET_DATA_scalar_deleting_dtor

// @f4 0x14049c2c0
namespace ns_TESWorldSpace_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESWorldSpace_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESWorldSpace_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESWorldSpace_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESWorldSpace_scalar_deleting_dtor

// @f4 0x14049c320  bscore/BSTArray.inl:584
namespace ns_BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_Add {
// The allocator a scrap array hands to BSTArrayBase.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    uint32_t m_uiUnused00;  // +0x00
    uint32_t m_uiUnused04;  // +0x04
};

// One stored pair of pointers.  src: reasoned name
struct WorldSkyCellSaveData
{
    void* pWorld;   // +0x00
    void* second;  // +0x08
};

// A record array allocated from the scrap heap.  src: reasoned name
class ScrapPairArray : public BSScrapArrayAllocator
{
public:
    WorldSkyCellSaveData* m_pItems;    // +0x08
    uint32_t m_uiCapacity;  // +0x10
    uint32_t m_uiUnused14;  // +0x14
    BSTArrayBase m_base;    // +0x18
};

// Appends a copy of one pair and returns its index, or -1 when the array cannot grow.
// src: reasoned name
uint32_t ScrapPairArray_Add(ScrapPairArray* self, const WorldSkyCellSaveData* aValue)
{
    uint32_t capacity = self->m_uiCapacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(self);
    uint32_t slot = self->m_base.AddUninitialized(allocator, capacity, sizeof(WorldSkyCellSaveData));
    if (slot != 0xFFFFFFFF)
    {
        WorldSkyCellSaveData* element = &self->m_pItems[slot];
        if (element)
            *element = *aValue;
    }
    return slot;
}
}   // namespace ns_BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_Add

// @f4 0x14049c390  bscore/BSTArray.inl:731
namespace ns_BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_AddUninitialized {
struct Anonymous_namespace_WorldSkyCellSaveData;  // `anonymous_namespace'::WorldSkyCellSaveData
class ScrapHeap;

// BSTArray<`anonymous_namespace'::WorldSkyCellSaveData, BSScrapArrayAllocator>
struct Anonymous_namespace_WorldSkyCellSaveDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_WorldSkyCellSaveDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(`anonymous_namespace'::WorldSkyCellSaveData) */);
}
}   // namespace ns_BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14049c3d0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_int_TESObjectCELL {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<int, TESObjectCELL*>: one slot of the hash table.
struct IntTESObjectCELLEntry {
    uint32_t key;
    void* value;
    IntTESObjectCELLEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<int, TESObjectCELL*>>
struct IntTESObjectCELLEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_int_TESObjectCELL(uint32_t count);
};

// Allocates the entry block for count entries.
void* IntTESObjectCELLEntryAllocator::BSTScatterTableHeapAllocator_Allocate_int_TESObjectCELL(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(IntTESObjectCELLEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_int_TESObjectCELL

// @f4 0x14049c420  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSSimpleList_TESObjectREFR {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, BSSimpleList<TESObjectREFR*>*>: one slot of the hash table.
struct UintBSSimpleListTESObjectREFREntry {
    uint32_t key;
    void* value;
    UintBSSimpleListTESObjectREFREntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BSSimpleList<TESObjectREFR*>*>>
struct UintBSSimpleListTESObjectREFREntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BSSimpleList_TESObjectREFR(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBSSimpleListTESObjectREFREntryAllocator::BSTScatterTableHeapAllocator_Allocate_BSSimpleList_TESObjectREFR(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(UintBSSimpleListTESObjectREFREntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSSimpleList_TESObjectREFR

// @f4 0x14049c470  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTArray_NiPointer {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>*>>
struct UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BSTArray_NiPointer(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BSTArray_NiPointer(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTArray_NiPointer

// @f4 0x14049c4c0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSLocation_BSTScatterTableDefaultKVStorage {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, BGSLocation*>: one slot of the hash table.
struct UintBGSLocationEntry {
    uint32_t key;
    void* value;
    UintBGSLocationEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSLocation*>>
struct UintBGSLocationEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSLocation_BSTScatterTableDefaultKVStorage(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSLocationEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSLocation_BSTScatterTableDefaultKVStorage(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(UintBGSLocationEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSLocation_BSTScatterTableDefaultKVStorage

// @f4 0x14049c510  gamebryo/corelibs/nimain/nitdefaultallocator.h:30
namespace ns_DFALL_NiTMapItem_TESFile_TESWorldSpace_OFFSET_DATA_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DFALL_NiTMapItem_TESFile_TESWorldSpace_OFFSET_DATA_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_DFALL_NiTMapItem_TESFile_TESWorldSpace_OFFSET_DATA_Allocate

// @f4 0x14049c690  bscore/BSTArray.inl:1188
namespace ns_BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_Clear

// @f4 0x14049c6c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_Clear {
// Array whose storage lives behind an allocator header.
struct ScrapArray
{
    void* allocator;    // 0x00
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
    uint32_t pad14;
    uint32_t size;      // 0x18

    void BSTArray_NiPoint3_BSScrapArrayAllocator_Clear(bool freeMemory);
};

void BSScrapArrayAllocator_Deallocate(ScrapArray* array);

// Empties the array, releasing its block first when asked to.
void ScrapArray::BSTArray_NiPoint3_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (data)
    {
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_Clear

// @f4 0x14049c720  gamebryo/corelibs/nimain/nitmapbase.inl:197
class WorldSpaceOffsetMap
{
public:
    void NiTMapBase_ClearValue_TESWorldSpace();
};

void WorldSpaceOffsetMap::NiTMapBase_ClearValue_TESWorldSpace()
{
}

// @f4 0x14049c730  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_WorldSkyCellSaveData {
struct Arr { void* p0; void* data; };
struct Rec { void* f0; uint32_t f8; uint8_t unknownc[4]; };
// Zeroes count 16-byte records starting at data[index].
void BSTArray_ConstructDefaultItems_WorldSkyCellSaveData(Arr* arr, uint32_t aiStartIndex, uint32_t aiCount)
{
    Rec* p = (Rec*)((char*)arr->data + (size_t)aiStartIndex * 16);
    for (uint32_t i = 0; i < aiCount; ++i) {
        if (p) {
            p->f0 = 0;
            p->f8 = 0;
        }
        p = (Rec*)((char*)p + 0x10);
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_WorldSkyCellSaveData

// @f4 0x14049c760  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_TESObjectCELL(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}

// @f4 0x14049c780  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_BSSimpleList(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}

// @f4 0x14049c7a0  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_BSTArray_NiPointer(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}

// @f4 0x14049c7c0  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_uint_BGSLocation(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}

// @f4 0x14049c7e0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESWorldSpace_74_Create {
class MemoryManager;
class TESWorldSpace;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESWorldSpace* TESWorldSpace_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESWorldSpace, static_cast<ENUM_FORM_ID>(74)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESWorldSpace* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESWorldSpace* ConcreteFormFactory<TESWorldSpace, static_cast<ENUM_FORM_ID>(74)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x2d0;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESWorldSpace_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESWorldSpace_74_Create

// @f4 0x14049c830  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_int_TESObjectCELL {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_int_TESObjectCELL(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_int_TESObjectCELL

// @f4 0x14049c870  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSSimpleList_TESObjectREFR {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSSimpleList_TESObjectREFR(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSSimpleList_TESObjectREFR

// @f4 0x14049c8b0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTArray_NiPointer {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSTArray_NiPointer(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTArray_NiPointer

// @f4 0x14049c8f0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_BGSLocation {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint_BGSLocation(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_BGSLocation

// @f4 0x14049c930  gamebryo/corelibs/nimain/nitdefaultallocator.h:34
namespace ns_DFALL_NiTMapItem_TESFile_TESWorldSpace_OFFSET_DATA_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DFALL_NiTMapItem_TESFile_TESWorldSpace_OFFSET_DATA_Deallocate(void*, void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
}
}   // namespace ns_DFALL_NiTMapItem_TESFile_TESWorldSpace_OFFSET_DATA_Deallocate

// @f4 0x14049c970  gamebryo/corelibs/nimain/nitmap.inl:33
namespace ns_NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_DeleteItem {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_DeleteItem_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_DeleteItem(void* self, NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_DeleteItem_Struct* pkItem)
{
    pkItem->unk10 = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkItem, false);
}
}   // namespace ns_NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_DeleteItem

// @f4 0x14049cb60  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSSimpleList_TESObjectREFR_TESWorldSpace_2 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSSimpleList_TESObjectREFR_TESWorldSpace_2(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSSimpleList_TESObjectREFR_TESWorldSpace_2(Entry* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    Entry* result = NULL;
    if (apTable != NULL)
    {
        Entry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSSimpleList_TESObjectREFR_TESWorldSpace_2

// @f4 0x14049cbc0  bscore/BSTScatterTable.h:301

struct FormEntry
{
    uint32_t formId;
    Form* form;
    FormEntry* next;
};

struct FormTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    FormEntry* chainEnd;
};

FormEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_NiPointer_TESWorldSpace_2(const FormTable* table, FormEntry* entries, uint32_t hash, const uint32_t& formId)
{
    FormEntry* result = 0;
    if (entries)
    {
        const size_t index = static_cast<size_t>(table->capacity - 1) & hash;
        FormEntry* entry = entries + index;
        if (entry && entry->next)
        {
            const uint32_t requested = formId;
            do
            {
                if (entry->formId == requested)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    return result;
}

// @f4 0x14049cc20  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESWorldSpace_2 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_TESWorldSpace_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_TESWorldSpace_2(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESWorldSpace_2

// @f4 0x14049cc80  gamebryo/corelibs/nimain/nitmapbase.inl:148
namespace ns_NiTMapBase_GetAt_TESWorldSpace {
struct HashNode
{
    HashNode* next;
    void* key;
    void* value;
};

class HashMap
{
public:
    virtual ~HashMap();
    virtual uint32_t Hash(void* key);
    virtual bool KeysEqual(void* key, void* nodeKey);

    uint64_t unk08;
    HashNode** buckets;

    bool NiTMapBase_GetAt_TESFile(void* key, void** outValue);
};

bool HashMap::NiTMapBase_GetAt_TESFile(void* key, void** val)
{
    uint32_t index = Hash(key);
    for (HashNode* node = buckets[index]; node; node = node->next) {
        if (KeysEqual(key, node->key)) {
            *val = node->value;
            return true;
        }
    }
    return false;
}
}   // namespace ns_NiTMapBase_GetAt_TESWorldSpace

// @f4 0x14049cd00  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSSimpleList_TESObjectREFR {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t m_next;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_BSSimpleList_TESObjectREFR(HashTable* table, const uint32_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *aKey)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *aValue = found->value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSSimpleList_TESObjectREFR

// @f4 0x14049cd90  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSTArray_NiPointer {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BSTArray_NiPointer(const HashMap* a_map, const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSTArray_NiPointer

// @f4 0x14049ce20  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint_BGSLocation {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_uint_BGSLocation(const HashMap* a_map, const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_BGSLocation

// @f4 0x14049cf00  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESWorldSpace_74_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESWorldSpace factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESWorldSpaceFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x4a);
}
}   // namespace ns_ConcreteFormFactory_TESWorldSpace_74_GetFormID

// @f4 0x14049cf10  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESWorldSpace_74_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESWorldSpace_74_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESWorldSpace_74_GetFormName

// @f4 0x14049cf20  shared/tesforms/world/TESWorldSpace.h:800
namespace ns_TESWorldSpace_GetMaxHeightCellDims {
struct TESWorldSpace {
    char m_pad_0x0[0x2c8];
    void* pMaxHeightData;
    void* GetMaxHeightCellDims();
};

void* TESWorldSpace::GetMaxHeightCellDims() { return pMaxHeightData; }
}   // namespace ns_TESWorldSpace_GetMaxHeightCellDims

// @f4 0x14049cf30  shared/tesforms/world/TESWorldSpace.h:801
namespace ns_TESWorldSpace_GetMaxHeightData {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x8.  src: reasoned name
struct Part {
    char unknown000[0x8];
    Member member;
};

// An object with an optional part at +0x2c8.  src: reasoned name
struct TESWorldSpace {
    char unknown000[0x2c8];
    Part* part;

    Member* TESWorldSpace_GetMaxHeightData() const;
};

// The part's member, or the default when there is no part.
Member* TESWorldSpace::TESWorldSpace_GetMaxHeightData() const
{
    return part ? &part->member : 0;
}
}   // namespace ns_TESWorldSpace_GetMaxHeightData

// @f4 0x14049cf50  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_int_TESObjectCELL {
// BSTScatterTableEntry<int, TESObjectCELL*>: one slot of the hash table.
struct IntTESObjectCELLEntry {
    uint32_t key;
    void* value;
    IntTESObjectCELLEntry* next;
};

// BSTScatterTableKernel for keys int and values TESObjectCELL*: the counts of a hash table.
struct IntTESObjectCELLEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    IntTESObjectCELLEntry* BSTScatterTableKernel_GetNewEntry_int_TESObjectCELL(IntTESObjectCELLEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
IntTESObjectCELLEntry* IntTESObjectCELLEntryKernel::BSTScatterTableKernel_GetNewEntry_int_TESObjectCELL(IntTESObjectCELLEntry* apTable)
{
    IntTESObjectCELLEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_int_TESObjectCELL

// @f4 0x14049cfb0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSSimpleList_TESObjectREFR {
// BSTScatterTableEntry<uint, BSSimpleList<TESObjectREFR*>*>: one slot of the hash table.
struct UintBSSimpleListTESObjectREFREntry {
    uint32_t key;
    void* value;
    UintBSSimpleListTESObjectREFREntry* next;
};

// BSTScatterTableKernel for keys uint and values BSSimpleList<TESObjectREFR*>*: the counts of a hash table.
struct UintBSSimpleListTESObjectREFREntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSSimpleListTESObjectREFREntry* BSTScatterTableKernel_GetNewEntry_BSSimpleList_TESObjectREFR(UintBSSimpleListTESObjectREFREntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSSimpleListTESObjectREFREntry* UintBSSimpleListTESObjectREFREntryKernel::BSTScatterTableKernel_GetNewEntry_BSSimpleList_TESObjectREFR(UintBSSimpleListTESObjectREFREntry* apTable)
{
    UintBSSimpleListTESObjectREFREntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSSimpleList_TESObjectREFR

// @f4 0x14049d010  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTArray_NiPointer {
// BSTScatterTableEntry<uint, BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>*: the counts of a hash table.
struct UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* BSTScatterTableKernel_GetNewEntry_BSTArray_NiPointer(UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntryKernel::BSTScatterTableKernel_GetNewEntry_BSTArray_NiPointer(UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* apTable)
{
    UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTArray_NiPointer

// @f4 0x14049d070  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BGSLocation {
// BSTScatterTableEntry<uint, BGSLocation*>: one slot of the hash table.
struct UintBGSLocationEntry {
    uint32_t key;
    void* value;
    UintBGSLocationEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSLocation*: the counts of a hash table.
struct UintBGSLocationEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSLocationEntry* BSTScatterTableKernel_GetNewEntry_uint_BGSLocation(UintBGSLocationEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSLocationEntry* UintBGSLocationEntryKernel::BSTScatterTableKernel_GetNewEntry_uint_BGSLocation(UintBGSLocationEntry* apTable)
{
    UintBGSLocationEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BGSLocation

// @f4 0x14049d0d0  gamebryo/corelibs/nimain/nitmapbase.inl:214
namespace ns_NiTMapBase_GetNext_TESWorldSpace {
// A hash map with chained buckets.  src: modding community (NiTMapBase shape; key and value are 8 bytes here)
class NiTMapBase {
public:
    // One key and value in a bucket's chain.
    struct Item {
        Item* next;
        void* key;
        void* value;
    };

    virtual void Unknown0();
    virtual uint32_t KeyToHashIndex(void* key) const;

    void GetNext(Item*& position, void*& key, void*& value) const;

    uint32_t hashSize;
    Item** hashTable;
};

// Returns the key and value at the position and moves the position on to the next item: the next in the same
// bucket, else the first of the next bucket that has any, else null.
void NiTMapBase::GetNext(Item*& pos, void*& key, void*& val) const
{
    Item* item = pos;
    key = item->key;
    val = item->value;
    if (item->next) {
        pos = item->next;
        return;
    }

    uint32_t index = KeyToHashIndex(item->key);
    for (++index; index < hashSize; ++index) {
        item = hashTable[index];
        if (item) {
            pos = item;
            return;
        }
    }
    pos = 0;
}
}   // namespace ns_NiTMapBase_GetNext_TESWorldSpace

// @f4 0x14049d340  bscore/BSTArray.inl:1486
namespace ns_BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_InitialReserve {
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_InitialReserve(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, aiReserveSize, 0x10);
}
}   // namespace ns_BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_InitialReserve

// @f4 0x14049d380  bscore/BSTArray.inl:1495
namespace ns_BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_InitialSetup {
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
bool BSTArrayBase_InitialReserve(void*, void*, int, int);


struct WorldSkyCellSaveData {
    void* pWorld;
    int uiSkyCellID;
};

class BSTArray {
public:
    BSScrapArrayAllocator allocator;
    uint32_t size;
};

struct Functor {
    void* vtbl;
    void* allocator;
};

bool BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_InitialSetup(BSTArray* self, unsigned int aiReserveSize, unsigned int aiInitialSize)
{
    unsigned int maxSize = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    self->size = 0;
    Functor functor;
    functor.vtbl = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = self;
    bool result = BSTArrayBase_InitialReserve(&self->size, &functor, maxSize, 16);
    if (result && aiInitialSize != 0)
    {
        WorldSkyCellSaveData* p = (WorldSkyCellSaveData*)self->allocator.data;
        uint64_t count = aiInitialSize;
        do
        {
            if (p != nullptr)
            {
                p->pWorld = nullptr;
                p->uiSkyCellID = 0;
            }
            p = (WorldSkyCellSaveData*)((uint8_t*)p + 16);
        } while (--count != 0);
        self->size = aiInitialSize;
    }
    return result;
}
}   // namespace ns_BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_InitialSetup

// @f4 0x14049d490  gamebryo/corelibs/nimain/nitmapbase.inl:181
bool NiTMapBase_IsKeysEqual_TESWorldSpace(const void* context, const void* left, const void* right)
{
    return left == right;
}

// @f4 0x14049d5e0  gamebryo/corelibs/nimain/nitmapbase.inl:171
unsigned int NiTMapBase_KeyToHashIndex_TESWorldSpace(char* apThis, unsigned __int64 auiKey)
{
	return static_cast<unsigned int>(auiKey % *reinterpret_cast<unsigned int*>(apThis + 8));
}

// @f4 0x14049d5f0  gamebryo/corelibs/nimain/nitmap.inl:26
namespace ns_NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_NewItem {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_NewItem()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_NewItem

// @f4 0x14049d630  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_int_TESObjectCELL {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_int_TESObjectCELL()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_int_TESObjectCELL

// @f4 0x14049d640  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSSimpleList_TESObjectREFR {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSSimpleList_TESObjectREFR()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSSimpleList_TESObjectREFR

// @f4 0x14049d650  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTArray_NiPointer {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTArray_NiPointer()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTArray_NiPointer

// @f4 0x14049d660  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BGSLocation {
void BSTScatterTableKernel_NoOpFunctor_uint_BGSLocation()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BGSLocation

// @f4 0x14049d670  shared/tesforms/world/TESWorldSpace.cpp:3437
namespace ns_FindClosestLandingZoneFunctor_QClosestCrashMarker {
struct FindClosestLandingZoneFunctor {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pClosestLandMarker;
    uint64_t unk18;
    TESObjectREFR* pClosestCrashMarker;
    TESObjectREFR* QClosestCrashMarker();
};

TESObjectREFR* FindClosestLandingZoneFunctor::QClosestCrashMarker() {
    return pClosestCrashMarker;
}
}   // namespace ns_FindClosestLandingZoneFunctor_QClosestCrashMarker

// @f4 0x14049d680  shared/tesforms/world/TESWorldSpace.cpp:3440
// src: reasoned name - the owner of the float this accessor returns.
class FieldHolder
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float unk18;
};

float FindClosestLandingZoneFunctor_QClosestCrashMarkerDistanceSquared(FieldHolder* object)
{
    return object->unk18;
}

// @f4 0x14049d690  shared/tesforms/world/TESWorldSpace.cpp:3436
struct FindClosestLandingZoneFunctor {
    uint64_t unk00;
    uint64_t unk08;
    TESObjectREFR* pClosestLandMarker;
    TESObjectREFR* QClosestLandMarker();
};

TESObjectREFR* FindClosestLandingZoneFunctor::QClosestLandMarker() {
    return pClosestLandMarker;
}

// @f4 0x14049d6a0  shared/tesforms/world/TESWorldSpace.cpp:3439
namespace ns_FindClosestLandingZoneFunctor_QClosestLandMarkerDistanceSquared {
// src: reasoned name - the owner of the float this accessor returns.
class FindClosestLandingZoneFunctor
{
public:
    uint64_t unk00;
    float StartLocation_z;
    float fClosestLandMarkerDistanceSquared;
public:
    float QClosestLandMarkerDistanceSquared();
};

float FindClosestLandingZoneFunctor::QClosestLandMarkerDistanceSquared()
{
    return fClosestLandMarkerDistanceSquared;
}
}   // namespace ns_FindClosestLandingZoneFunctor_QClosestLandMarkerDistanceSquared

// @f4 0x14049d6b0  shared/tesforms/world/TESWorldSpace.cpp:3548
namespace ns_FindClosestPerchFunctor_QClosestPerch {
class TESObjectREFR;
struct FindClosestPerchFunctor {
    uint64_t unk00;
    uint64_t unk08;
    TESObjectREFR* pClosestPerch;
    TESObjectREFR* QClosestPerch();
};

TESObjectREFR* FindClosestPerchFunctor::QClosestPerch() {
    return pClosestPerch;
}
}   // namespace ns_FindClosestPerchFunctor_QClosestPerch

// @f4 0x14049d6c0  shared/tesforms/world/TESObjectREFR.h:2104
namespace ns_TESObjectREFR_QDragonCrashMarkerUsed {
struct TESObjectREFR
{
	char pad00[0x18];
	unsigned char ucLow : 4;
	unsigned char ucField : 1;
    bool QDragonCrashMarkerUsed() const;
};

bool TESObjectREFR::QDragonCrashMarkerUsed() const
{
	return ucField;
}
}   // namespace ns_TESObjectREFR_QDragonCrashMarkerUsed

// @f4 0x14049d6d0  bscore/BSTScatterTable.h:1615
// Returns the pointer it is given, unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_BSSimpleList_TESObjectREFR(void* object)
{
    return object;
}

// @f4 0x14049d6e0  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_NiPointer_TESObjectREFR(void* self) { return self; }

// @f4 0x14049d6f0  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_unsigned_int_BGSLocation_QKey(void* self) { return self; }

// @f4 0x14049d700  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BSSimpleList_TESObjectREFR(void* self) { return self; }

// @f4 0x14049d710  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_NiPointer_TESObjectREFR(void* self) { return self; }

// @f4 0x14049d720  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_uint_BGSLocation(void* self) { return self; }

// @f4 0x14049d730  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_TESObjectCELL(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x14049d740  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_BSSimpleList_TESObjectREFR(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x14049d750  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_TESObjectCELL {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_TESObjectCELL(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_TESObjectCELL

// @f4 0x14049d760  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_BSSimpleList_TESObjectREFR {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BSSimpleList_TESObjectREFR(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BSSimpleList_TESObjectREFR

// @f4 0x14049d770  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_int_TESObjectCELL {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_int_TESObjectCELL[];

void* BSTScatterTableKernel_QTerminatorAddr_int_TESObjectCELL()
{
    return BSTScatterTableKernel_deadbeef_int_TESObjectCELL;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_int_TESObjectCELL

// @f4 0x14049d780  bscore/BSTScatterTable.h:163
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BSSimpleList_TESObjectREFR[];

void* BSTScatterTableKernel_QTerminatorAddr_BSSimpleList_TESObjectREFR()
{
    return BSTScatterTableKernel_deadbeef_BSSimpleList_TESObjectREFR;
}

// @f4 0x14049d790  bscore/BSTScatterTable.h:163
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BSTArray_NiPointer[];

void* BSTScatterTableKernel_QTerminatorAddr_NiPointer_TESObjectREFR()
{
    return BSTScatterTableKernel_deadbeef_BSTArray_NiPointer;
}

// @f4 0x14049d7a0  bscore/BSTScatterTable.h:163
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_uint_BGSLocation[];

void* BSTScatterTableKernel_QTerminatorAddr_uint_BGSLocation()
{
    return BSTScatterTableKernel_deadbeef_uint_BGSLocation;
}

// @f4 0x14049d7b0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSSimpleList_TESObjectREFR {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BSSimpleList_TESObjectREFR(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSSimpleList_TESObjectREFR

// @f4 0x14049d7c0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_NiPointer_TESObjectREFR {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_NiPointer_TESObjectREFR(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_NiPointer_TESObjectREFR

// @f4 0x14049d7d0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSLocation_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int_BGSLocation_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSLocation_QValue

// @f4 0x14049d7e0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSSimpleList_TESObjectREFR {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSSimpleList_TESObjectREFR(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSSimpleList_TESObjectREFR

// @f4 0x14049d7f0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_NiPointer_TESObjectREFR {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_NiPointer_TESObjectREFR(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_NiPointer_TESObjectREFR

// @f4 0x14049d800  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSLocation {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSLocation(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSLocation

// @f4 0x14049d810  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_int_TESObjectCELL {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_int_TESObjectCELL(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_int_TESObjectCELL(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_int_TESObjectCELL(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_int_TESObjectCELL
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14049d920  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BSSimpleList_TESObjectREFR {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSSimpleList_TESObjectREFR_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BSSimpleList_TESObjectREFR(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSSimpleList_TESObjectREFR_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSSimpleList_TESObjectREFR
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14049da30  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BSTArray_NiPointer {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSTArray_NiPointer_TESObjectREFR_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BSTArray_NiPointer(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSTArray_NiPointer_TESObjectREFR_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTArray_NiPointer
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14049db40  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_uint_BGSLocation {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSLocation_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_uint_BGSLocation(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BGSLocation_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_BGSLocation
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14049dc50  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BSTArray_NiPointer {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_NiPointer(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_BSTArray_NiPointer(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_NiPointer(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSTArray_NiPointer

// @f4 0x14049dca0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSLocation {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation_AlwaysMatchFunctor(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_BGSLocation(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation_AlwaysMatchFunctor(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSLocation

// @f4 0x14049dcf0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSTArray_NiPointer {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_NiPointer(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSTArray_NiPointer(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_NiPointer(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSTArray_NiPointer

// @f4 0x14049dd10  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSLocation {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation_AlwaysMatchFunctor(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSLocation(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation_AlwaysMatchFunctor(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSLocation

// @f4 0x14049dd30  gamebryo/corelibs/nimain/nitmapbase.inl:130
namespace ns_NiTMapBase_RemoveAll_TESWorldSpace {
struct MapItem
{
    MapItem* next; // 0x00
};

// src: modding community (NiTMapBase)
struct LocalNiTMapBase
{
    virtual void unk00();
    virtual void KeyToHashIndex();
    virtual void IsKeysEqual();
    virtual void SetValue();
    virtual void ClearValue(MapItem* item); // slot 4
    virtual void NewItem();
    virtual void FreeItem(MapItem* item);   // slot 6

    void NiTMapBase_RemoveAll_TESWorldSpace();

    uint32_t            hashSize; // 0x08
    MapItem** buckets;  // 0x10
    uint32_t            count;    // 0x18
};

// Removes and frees every item.
void LocalNiTMapBase::NiTMapBase_RemoveAll_TESWorldSpace()
{
    for (uint32_t i = 0; i < hashSize; ++i)
    {
        while (buckets[i])
        {
            MapItem* item = buckets[i];
            buckets[i] = item->next;
            ClearValue(item);
            FreeItem(item);
        }
    }
    count = 0;
}
}   // namespace ns_NiTMapBase_RemoveAll_TESWorldSpace

// @f4 0x14049dde0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BSTArray_NiPointer {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_NiPointer(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_BSTArray_NiPointer(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_NiPointer(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSTArray_NiPointer

// @f4 0x14049de30  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSLocation {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation_AlwaysMatchFunctor(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_BGSLocation(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation_AlwaysMatchFunctor(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSLocation

// @f4 0x14049dee0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_int_TESObjectCELL {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_int_TESObjectCELL(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_int_TESObjectCELL(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_int_TESObjectCELL(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_int_TESObjectCELL

// @f4 0x14049e030  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSSimpleList_TESObjectREFR_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSSimpleList_TESObjectREFR(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSSimpleList_TESObjectREFR_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSSimpleList_TESObjectREFR(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSSimpleList_TESObjectREFR_BSTScatterTableHeapAllocator

// @f4 0x14049e180  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTArray_NiPointer_TESObjectREFR_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSTArray_NiPointer(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTArray_NiPointer_TESObjectREFR_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTArray_NiPointer(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTArray_NiPointer_TESObjectREFR_BSTScatterTableHeapAllocator

// @f4 0x14049e2d0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSLocation_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_BGSLocation(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSLocation_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_BGSLocation(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSLocation_BSTScatterTableHeapAllocator

// @f4 0x14049e420  gamebryo/corelibs/nimain/nitmapbase.inl:53
namespace ns_NiTMapBase_SetAt_TESWorldSpace {
struct Entry{Entry* next;void* key;void* value;};
struct Map{virtual void slot0();virtual unsigned Hash(void*);virtual bool Equal(void*,void*);virtual void Set(Entry*,void*,void*);virtual void ClearValue();virtual Entry* Allocate();unsigned capacity;Entry** buckets;unsigned count;void NiTMapBase_SetAt_TESWorldSpace(void*,void*);};
void Map::NiTMapBase_SetAt_TESWorldSpace(void* key,void* val){unsigned index=Hash(key);Entry* item=buckets[index];while(item){if(Equal(key,item->key)){item->value=val;return;}item=item->next;}item=Allocate();Set(item,key,val);item->next=buckets[index];buckets[index]=item;++count;}
}   // namespace ns_NiTMapBase_SetAt_TESWorldSpace

// @f4 0x14049e500  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSSimpleList_TESObjectREFR_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSSimpleList_TESObjectREFR_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSSimpleList_TESObjectREFR(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BSSimpleList_TESObjectREFR_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSSimpleList_TESObjectREFR_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BSSimpleList_TESObjectREFR(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSSimpleList_TESObjectREFR_BSTScatterTableHeapAllocator

// @f4 0x14049e590  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTArray_TESWorldSpace_2 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTArray_NiPointer_TESObjectREFR_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSTArray_NiPointer(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTArray_TESWorldSpace_2(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTArray_NiPointer_TESObjectREFR_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BSTArray_NiPointer(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTArray_TESWorldSpace_2

// @f4 0x14049e620  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSLocation_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSLocation_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_BGSLocation(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BGSLocation_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSLocation_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_uint_BGSLocation(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSLocation_BSTScatterTableHeapAllocator

// @f4 0x14049e6d0  bscore/BSTArray.inl:380
namespace ns_BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_SetSize {
struct Element
{
	Element() : ptr(0), value(0) {}

	void* ptr;              // 0x00
	uint32_t value;         // 0x08
	uint32_t pad0c;
};

class ElementArray
{
public:
	bool BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_SetSize(uint32_t newSize);

	void ConstructItems(uint32_t index, uint32_t count)
	{
		Element* item = data + index;
		if (count)
		{
			uint64_t i = count;
			do
			{
				new (item) Element();
				++item;
			} while (--i);
		}
	}

	void* pad00;
	Element* data;    // 0x08
	uint32_t capacity;          // 0x10
	uint32_t pad14;
	uint32_t size;              // 0x18
};

bool BSScrapArrayAllocator_Allocate(void* allocator, uint32_t count, uint32_t itemSize) throw();
bool BSScrapArrayAllocator_Reallocate(void* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) throw();

bool ElementArray::BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_SetSize(uint32_t aiNewSize)
{
	bool ok = true;
	if (aiNewSize == 0)
	{
		if (data)
			size = aiNewSize;
	}
	else
	{
		uint32_t cur = size;
		if (aiNewSize == cur)
		{
			ok = true;
		}
		else if (aiNewSize > capacity)
		{
			if (capacity == 0)
				ok = BSScrapArrayAllocator_Allocate(this, aiNewSize, sizeof(Element));
			else
				ok = BSScrapArrayAllocator_Reallocate(this, aiNewSize, cur, 0, 0, sizeof(Element));
			if (ok)
				ConstructItems(size, aiNewSize - size);
		}
		else if (aiNewSize >= cur)
		{
			ConstructItems(cur, aiNewSize - cur);
		}
	}
	if (ok)
		size = aiNewSize;
	return ok;
}
}   // namespace ns_BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_SetSize

// @f4 0x14049e880  gamebryo/corelibs/nimain/nitmapbase.inl:189
namespace ns_NiTMapBase_SetValue_TESWorldSpace {
class TESFile;
class TESWorldSpace
{
public:
    struct OFFSET_DATA;
};

struct WorldOffsetMapItem
{
    WorldOffsetMapItem* next;
    TESFile* key;
    TESWorldSpace::OFFSET_DATA* value;
};

class WorldOffsetMap
{
public:
    void NiTMapBase_SetValue_TESWorldSpace(WorldOffsetMapItem* item, TESFile* file, TESWorldSpace::OFFSET_DATA* offsets);
};

void WorldOffsetMap::NiTMapBase_SetValue_TESWorldSpace(WorldOffsetMapItem* pkItem, TESFile* file, TESWorldSpace::OFFSET_DATA* val)
{
    pkItem->key = file;
    pkItem->value = val;
}
}   // namespace ns_NiTMapBase_SetValue_TESWorldSpace

// @f4 0x14049e890  bscore/bsthashmap.h:349
namespace ns_BSTHashMapBase_begin_TESWorldSpace {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    struct ConstIterator
    {
        ConstIterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        ConstIterator(entry_type* apEntry, entry_type* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        // The end position.
        explicit ConstIterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        __forceinline bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        ConstIterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const ConstIterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    __forceinline ConstIterator begin() const
    {
        ConstIterator kIter(pEntries, uiCapacity);
        return ConstIterator(kIter.pEntry, kIter.pEnd);
    }
    ConstIterator end() const { return ConstIterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        ConstIterator it = begin();
        ConstIterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                                                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef Table table_type;
};

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Traits>
class BSTHashMapBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTScatterTableDefaultKVStorage,
                       public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;
    typename table_type::ConstIterator begin() const;
};

class TESObjectCELL;

typedef BSTHashMapBase<BSTHashMapTraits<int, TESObjectCELL*, BSTDefaultScatterTable<int, TESObjectCELL*> > > CellMap;

// src: PC_PDB_2019 0x14049e890
template <>
CellMap::table_type::ConstIterator CellMap::begin() const
{
    return table_type::begin();
}
}   // namespace ns_BSTHashMapBase_begin_TESWorldSpace

// @f4 0x14049e8d0  bscore/bsthashmap.h:354
namespace ns_BSTHashMapBase_begin_TESWorldSpace_2 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    struct ConstIterator
    {
        ConstIterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        ConstIterator(entry_type* apEntry, entry_type* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        // The end position.
        explicit ConstIterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        __forceinline bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        ConstIterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const ConstIterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    __forceinline ConstIterator begin() const
    {
        ConstIterator kIter(pEntries, uiCapacity);
        return ConstIterator(kIter.pEntry, kIter.pEnd);
    }
    ConstIterator end() const { return ConstIterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        ConstIterator it = begin();
        ConstIterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                                                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef Table table_type;
};

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Traits>
class BSTHashMapBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTScatterTableDefaultKVStorage,
                       public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;
    typename table_type::ConstIterator begin() const;
};

class TESObjectCELL;

typedef BSTHashMapBase<BSTHashMapTraits<int, TESObjectCELL*, BSTDefaultScatterTable<int, TESObjectCELL*> > > CellMap;

// src: PC_PDB_2019 0x14049e8d0 (signature; the named copy is bound separately)
template <>
CellMap::table_type::ConstIterator CellMap::begin() const
{
    return table_type::begin();
}
}   // namespace ns_BSTHashMapBase_begin_TESWorldSpace_2

// @f4 0x14049e910  bscore/bsthashmap.h:362
void** BSTHashMapBase_end_TESWorldSpace(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}

// @f4 0x14049e940  bscore/bsthashmap.h:370
void** BSTHashMapBase_end_TESWorldSpace_2(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}

// @f4 0x1429cead0  shared/tesforms/world/TESWorldSpace.cpp:115
extern int TESWorldSpace_PersistentDataLock_uiLockCount;

void init_TESWorldSpace_PersistentDataLock()
{
    TESWorldSpace_PersistentDataLock_uiLockCount = 0;
}

// @f4 0x1429ceae0  shared/tesforms/world/TESWorldSpace.cpp:101
namespace ns_init_CellMapLock {
extern int CellMapLock_uiLockCount;

void init_CellMapLock()
{
    CellMapLock_uiLockCount = 0;
}
}   // namespace ns_init_CellMapLock

// @f4 0x1429ceaf0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESWorldSpace {
extern float DEG_1_TESWorldSpace;
extern float real_41700000;
extern float DEG_15_TESWorldSpace;

void init_DEG_15_TESWorldSpace()
{
	DEG_15_TESWorldSpace = real_41700000 * DEG_1_TESWorldSpace;
}
}   // namespace ns_init_DEG_15_TESWorldSpace

// @f4 0x1429ceb10  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESWorldSpace {
extern float DEG_TO_RAD_TESWorldSpace;
extern float DEG_1_TESWorldSpace;

void init_DEG_1_TESWorldSpace()
{
    DEG_1_TESWorldSpace = DEG_TO_RAD_TESWorldSpace;
}
}   // namespace ns_init_DEG_1_TESWorldSpace

// @f4 0x1429ceb30  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESWorldSpace[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESWorldSpace()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESWorldSpace, 0);
}

// @f4 0x1429ceb40  shared/tesforms/world/TESWorldSpace.cpp:96
namespace ns_init_WorldSpaceDLC03_DO {
extern unsigned char WorldSpaceDLC03_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorldSpaceDLC03_DO();

void init_WorldSpaceDLC03_DO()
{
    BGSDefaultObject_ctor(WorldSpaceDLC03_DO, "WorldSpaceDLC03_DO", 0x4a, "World space for Far Harbor");
    atexit_atonexit(atexit_WorldSpaceDLC03_DO);
}
}   // namespace ns_init_WorldSpaceDLC03_DO

// @f4 0x1429ceb80  shared/tesforms/world/TESWorldSpace.cpp:116
namespace ns_init_bCheckCellOffsetsOnInit {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bCheckCellOffsetsOnInit;   // INISetting "bCheckCellOffsetsOnInit:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bCheckCellOffsetsOnInit();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bCheckCellOffsetsOnInit:General": registers it with the INISettingCollection.
// src: STRING "bCheckCellOffsetsOnInit:General" (the key of the setting at bCheckCellOffsetsOnInit)
void InitINISetting_bCheckCellOffsetsOnInit_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bCheckCellOffsetsOnInit);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bCheckCellOffsetsOnInit);
}
}   // namespace ns_init_bCheckCellOffsetsOnInit

// @f4 0x1429cebe0  shared/tesforms/world/TESWorldSpace.cpp:106
namespace ns_init_bDisableLargeRefs {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bDisableLargeRefs;   // INISetting "bDisableLargeRefs:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDisableLargeRefs();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDisableLargeRefs:General": registers it with the INISettingCollection.
// src: STRING "bDisableLargeRefs:General" (the key of the setting at bDisableLargeRefs)
void InitINISetting_bDisableLargeRefs_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDisableLargeRefs);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bDisableLargeRefs);
}
}   // namespace ns_init_bDisableLargeRefs

// @f4 0x1429cec40  shared/tesforms/world/TESWorldSpace.cpp:111
namespace ns_init_bExternalLODDataFiles {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bExternalLODDataFiles;   // INISetting "bExternalLODDataFiles:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bExternalLODDataFiles();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bExternalLODDataFiles:General": registers it with the INISettingCollection.
// src: STRING "bExternalLODDataFiles:General" (the key of the setting at bExternalLODDataFiles)
void InitINISetting_bExternalLODDataFiles_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bExternalLODDataFiles);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bExternalLODDataFiles);
}
}   // namespace ns_init_bExternalLODDataFiles

// @f4 0x1429ceca0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESWorldSpace {
extern float fHk2BSScaleSC_TESWorldSpace;
extern float fBS2HkScaleSC_TESWorldSpace;

float init_bhkConvert_fBS2HkScaleSC_TESWorldSpace()
{
    fBS2HkScaleSC_TESWorldSpace = 1.0f / fHk2BSScaleSC_TESWorldSpace;
    return 1.0f / fHk2BSScaleSC_TESWorldSpace;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESWorldSpace

// @f4 0x1429ced30  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESWorldSpace {
extern float DEG_15_TESWorldSpace;
extern float fMaxAngleToConsiderForwardC_TESWorldSpace;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESWorldSpace()
{
    fMaxAngleToConsiderForwardC_TESWorldSpace = DEG_15_TESWorldSpace;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESWorldSpace

// @f4 0x1429ced50  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESWorldSpace {
extern float DEG_1_TESWorldSpace;
extern float fSmallAngleS_TESWorldSpace;

void init_Movement_Constants_fSmallAngleS_TESWorldSpace()
{
    fSmallAngleS_TESWorldSpace = DEG_1_TESWorldSpace;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESWorldSpace

// @f4 0x1429ced70  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESWorldSpace {
extern float DEG_1_TESWorldSpace;
extern float fSmallAngleSpeedS_TESWorldSpace;

void init_Movement_Constants_fSmallAngleSpeedS_TESWorldSpace()
{
    fSmallAngleSpeedS_TESWorldSpace = DEG_1_TESWorldSpace;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESWorldSpace

// @f4 0x1429cedf0  shared/tesforms/world/TESWorldSpace.cpp:4328
namespace ns_init_pLowDrawName {
class BSFixedString;

extern BSFixedString pLowDrawName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_pLowDrawName();
extern int atexit_atonexit(void (*cleanup)());

void init_pLowDrawName()
{
    BSFixedString_ctor_char(&pLowDrawName, "LowMaxHeightNode");
    atexit_atonexit(atexit_pLowDrawName);
}
}   // namespace ns_init_pLowDrawName

// @f4 0x1429cee20  shared/tesforms/world/TESWorldSpace.cpp:4327
namespace ns_init_pLowMaxHeightPath {
extern unsigned char pLowMaxHeightPath[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_pLowMaxHeightPath();

void init_pLowMaxHeightPath()
{
    BSFixedString_ctor_char(pLowMaxHeightPath, "Data\\MaxHeights");
    atexit_atonexit(atexit_pLowMaxHeightPath);
}
}   // namespace ns_init_pLowMaxHeightPath

// @f4 0x1429cee50  shared/tesforms/world/TESWorldSpace.cpp:100
namespace ns_init_sWorldSpaceFactory {
extern unsigned char sWorldSpaceFactory[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sWorldSpaceFactory();

void init_sWorldSpaceFactory()
{
    IFormFactory_RegisterFormFactory(0x4a, sWorldSpaceFactory);
    atexit_atonexit(atexit_sWorldSpaceFactory);
}
}   // namespace ns_init_sWorldSpaceFactory

// @f4 0x1429cee80  shared/tesforms/world/TESWorldSpace.cpp:5027
namespace ns_init_uDefaultLevelZone01max {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char uDefaultLevelZone01max[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_uDefaultLevelZone01max();
int atexit_atonexit(void (*callback)());

// src: string uDefaultLevelZone01max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone01max() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(uDefaultLevelZone01max);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_uDefaultLevelZone01max);
}
}   // namespace ns_init_uDefaultLevelZone01max

// @f4 0x1429ceee0  shared/tesforms/world/TESWorldSpace.cpp:5026
namespace ns_init_uDefaultLevelZone01min {
extern __declspec(thread) uint32_t etMemContextS;

class StaticRegistry {
public:
    virtual void Unknown0();
    virtual void Register(void* entry);
};

extern StaticRegistry* SettingT_GameSettingCollection_pCollection;
extern char uDefaultLevelZone01min[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_uDefaultLevelZone01min();
int atexit_atonexit(void (*func)());

// src: reasoned name (static initializer: registers an entry under a scoped thread context, then queues its cleanup)
int RegisterStaticEntry()
{
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(uDefaultLevelZone01min);
    etMemContextS = savedContext;
    return atexit_atonexit(atexit_uDefaultLevelZone01min);
}
}   // namespace ns_init_uDefaultLevelZone01min

// @f4 0x1429cef40  shared/tesforms/world/TESWorldSpace.cpp:5029
namespace ns_init_uDefaultLevelZone02max {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char uDefaultLevelZone02max[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_uDefaultLevelZone02max();
int atexit_atonexit(void (*callback)());

// src: string uDefaultLevelZone02max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone02max() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(uDefaultLevelZone02max);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_uDefaultLevelZone02max);
}
}   // namespace ns_init_uDefaultLevelZone02max

// @f4 0x1429cefa0  shared/tesforms/world/TESWorldSpace.cpp:5028
namespace ns_init_uDefaultLevelZone02min {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char uDefaultLevelZone02min[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_uDefaultLevelZone02min();
int atexit_atonexit(void (*callback)());

// src: string uDefaultLevelZone02min; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone02min() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(uDefaultLevelZone02min);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_uDefaultLevelZone02min);
}
}   // namespace ns_init_uDefaultLevelZone02min

// @f4 0x1429cf000  shared/tesforms/world/TESWorldSpace.cpp:5031
namespace ns_init_uDefaultLevelZone03max {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char uDefaultLevelZone03max[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_uDefaultLevelZone03max();
int atexit_atonexit(void (*callback)());

// src: string uDefaultLevelZone03max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone03max() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(uDefaultLevelZone03max);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_uDefaultLevelZone03max);
}
}   // namespace ns_init_uDefaultLevelZone03max

// @f4 0x1429cf060  shared/tesforms/world/TESWorldSpace.cpp:5030
namespace ns_init_uDefaultLevelZone03min {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char uDefaultLevelZone03min[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_uDefaultLevelZone03min();
int atexit_atonexit(void (*callback)());

// src: string uDefaultLevelZone03min; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone03min() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(uDefaultLevelZone03min);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_uDefaultLevelZone03min);
}
}   // namespace ns_init_uDefaultLevelZone03min

// @f4 0x1429cf0c0  shared/tesforms/world/TESWorldSpace.cpp:5033
namespace ns_init_uDefaultLevelZone04max {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char uDefaultLevelZone04max[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_uDefaultLevelZone04max();
int atexit_atonexit(void (*callback)());

// src: string uDefaultLevelZone04max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone04max() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(uDefaultLevelZone04max);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_uDefaultLevelZone04max);
}
}   // namespace ns_init_uDefaultLevelZone04max

// @f4 0x1429cf120  shared/tesforms/world/TESWorldSpace.cpp:5032
namespace ns_init_uDefaultLevelZone04min {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char uDefaultLevelZone04min[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_uDefaultLevelZone04min();
int atexit_atonexit(void (*callback)());

// src: string uDefaultLevelZone04min; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone04min() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(uDefaultLevelZone04min);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_uDefaultLevelZone04min);
}
}   // namespace ns_init_uDefaultLevelZone04min

// @f4 0x1429cf180  shared/tesforms/world/TESWorldSpace.cpp:5035
namespace ns_init_uDefaultLevelZone05max {
struct Registration;

struct RegistrationSink
{
    virtual void Remove(Registration* registration);
    virtual void Add(Registration* registration);
};

extern __declspec(thread) int32_t etMemContextS;
extern RegistrationSink* SettingT_GameSettingCollection_pCollection;
extern Registration uDefaultLevelZone05max;

void SettingT_GameSettingCollection_InitCollection();
void atexit_uDefaultLevelZone05max();
void atexit_atonexit(void (*cleanup)());

struct AllocationContextScope
{
    int32_t* contextSlot;
    int32_t previousContext;

    void Enter(int32_t context)
    {
        contextSlot = &etMemContextS;
        previousContext = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        *contextSlot = previousContext;
    }
};

void init_uDefaultLevelZone05max()
{
    AllocationContextScope scope;
    scope.Enter(0x63);
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(&uDefaultLevelZone05max);
    scope.Leave();
    return atexit_atonexit(atexit_uDefaultLevelZone05max);
}
}   // namespace ns_init_uDefaultLevelZone05max

// @f4 0x1429cf1e0  shared/tesforms/world/TESWorldSpace.cpp:5034
namespace ns_init_uDefaultLevelZone05min {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char uDefaultLevelZone05min[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_uDefaultLevelZone05min();
int atexit_atonexit(void (*callback)());

// src: string uDefaultLevelZone05min; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone05min() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(uDefaultLevelZone05min);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_uDefaultLevelZone05min);
}
}   // namespace ns_init_uDefaultLevelZone05min

// @f4 0x1429cf240  shared/tesforms/world/TESWorldSpace.cpp:5037
namespace ns_init_uDefaultLevelZone06max {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char uDefaultLevelZone06max[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_uDefaultLevelZone06max();
int atexit_atonexit(void (*callback)());

// src: string uDefaultLevelZone06max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone06max() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(uDefaultLevelZone06max);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_uDefaultLevelZone06max);
}
}   // namespace ns_init_uDefaultLevelZone06max

// @f4 0x1429cf2a0  shared/tesforms/world/TESWorldSpace.cpp:5036
namespace ns_init_uDefaultLevelZone06min {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char uDefaultLevelZone06min[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_uDefaultLevelZone06min();
int atexit_atonexit(void (*callback)());

// src: string uDefaultLevelZone06min; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone06min() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(uDefaultLevelZone06min);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_uDefaultLevelZone06min);
}
}   // namespace ns_init_uDefaultLevelZone06min

// @f4 0x1429cf300  shared/tesforms/world/TESWorldSpace.cpp:5039
namespace ns_init_uDefaultLevelZone07max {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char uDefaultLevelZone07max[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_uDefaultLevelZone07max();
int atexit_atonexit(void (*callback)());

// src: string uDefaultLevelZone07max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone07max() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(uDefaultLevelZone07max);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_uDefaultLevelZone07max);
}
}   // namespace ns_init_uDefaultLevelZone07max

// @f4 0x1429cf360  shared/tesforms/world/TESWorldSpace.cpp:5038
namespace ns_init_uDefaultLevelZone07min {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char uDefaultLevelZone07min[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_uDefaultLevelZone07min();
int atexit_atonexit(void (*callback)());

// src: string uDefaultLevelZone07min; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone07min() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(uDefaultLevelZone07min);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_uDefaultLevelZone07min);
}
}   // namespace ns_init_uDefaultLevelZone07min

// @f4 0x1429cf3c0  shared/tesforms/world/TESWorldSpace.cpp:5041
namespace ns_init_uDefaultLevelZone08max {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char uDefaultLevelZone08max[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_uDefaultLevelZone08max();
int atexit_atonexit(void (*callback)());

// src: string uDefaultLevelZone08max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone08max() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(uDefaultLevelZone08max);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_uDefaultLevelZone08max);
}
}   // namespace ns_init_uDefaultLevelZone08max

// @f4 0x1429cf420  shared/tesforms/world/TESWorldSpace.cpp:5040
namespace ns_init_uDefaultLevelZone08min {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char uDefaultLevelZone08min[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_uDefaultLevelZone08min();
int atexit_atonexit(void (*callback)());

// src: string uDefaultLevelZone08min; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone08min() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(uDefaultLevelZone08min);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_uDefaultLevelZone08min);
}
}   // namespace ns_init_uDefaultLevelZone08min

// @f4 0x1429cf480  shared/tesforms/world/TESWorldSpace.cpp:5043
namespace ns_init_uDefaultLevelZone09max {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char uDefaultLevelZone09max[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_uDefaultLevelZone09max();
int atexit_atonexit(void (*callback)());

// src: string uDefaultLevelZone09max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone09max() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(uDefaultLevelZone09max);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_uDefaultLevelZone09max);
}
}   // namespace ns_init_uDefaultLevelZone09max

// @f4 0x1429cf4e0  shared/tesforms/world/TESWorldSpace.cpp:5042
namespace ns_init_uDefaultLevelZone09min {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;   // the GameSettingCollection singleton
extern Setting uDefaultLevelZone09min;   // GameSetting "uDefaultLevelZone09min"
void SettingT_GameSettingCollection_InitCollection();   // creates the GameSettingCollection singleton on first use
void atexit_uDefaultLevelZone09min();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "uDefaultLevelZone09min": registers it with the GameSettingCollection.
// src: STRING "uDefaultLevelZone09min" (the key of the setting at uDefaultLevelZone09min)
void InitGameSetting_uDefaultLevelZone09min()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(&uDefaultLevelZone09min);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_uDefaultLevelZone09min);
}
}   // namespace ns_init_uDefaultLevelZone09min

// @f4 0x1429cf540  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESWorldSpace {
extern "C" float fBS2HkScaleSC_TESWorldSpace;
extern "C" float vBS2HkScaleSC_TESWorldSpace;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESWorldSpace;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESWorldSpace;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESWorldSpace()
{
    float v = fBS2HkScaleSC_TESWorldSpace;
    vBS2HkScaleSC_TESWorldSpace = v;
    vBS2HkScaleSC_m128_f32_1_TESWorldSpace = v;
    vBS2HkScaleSC_m128_f32_2_TESWorldSpace = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESWorldSpace

// @f4 0x1429cf570  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESWorldSpace {
extern "C" float fHk2BSScaleSC_TESWorldSpace;
extern "C" float vHk2BSScaleSC_TESWorldSpace;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESWorldSpace;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESWorldSpace;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESWorldSpace()
{
    float v = fHk2BSScaleSC_TESWorldSpace;
    vHk2BSScaleSC_TESWorldSpace = v;
    vHk2BSScaleSC_m128_f32_1_TESWorldSpace = v;
    vHk2BSScaleSC_m128_f32_2_TESWorldSpace = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESWorldSpace

// @f4 0x142b6adb0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142b6ae80
namespace ns_atexit_WorldSpaceDLC03_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorldSpaceDLC03_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_WorldSpaceDLC03_DO() { BGSDefaultObject_dtor(&WorldSpaceDLC03_DO); }
}   // namespace ns_atexit_WorldSpaceDLC03_DO

// @f4 0x142b6ae90
namespace ns_atexit_bCheckCellOffsetsOnInit {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bCheckCellOffsetsOnInit:General".
extern SettingT<INISettingCollection> bCheckCellOffsetsOnInit;

// Exit-time destructor of the INI setting "bCheckCellOffsetsOnInit:General".  src: STRING "bCheckCellOffsetsOnInit:General" (the setting's key)
void DestroyINISetting_bCheckCellOffsetsOnInit_General()
{
    bCheckCellOffsetsOnInit.~SettingT();
}
}   // namespace ns_atexit_bCheckCellOffsetsOnInit

// @f4 0x142b6aed0
namespace ns_atexit_bDisableLargeRefs {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDisableLargeRefs:General".
extern SettingT<INISettingCollection> bDisableLargeRefs;

// Exit-time destructor of the INI setting "bDisableLargeRefs:General".  src: STRING "bDisableLargeRefs:General" (the setting's key)
void DestroyINISetting_bDisableLargeRefs_General()
{
    bDisableLargeRefs.~SettingT();
}
}   // namespace ns_atexit_bDisableLargeRefs

// @f4 0x142b6af10
namespace ns_atexit_bExternalLODDataFiles {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bExternalLODDataFiles:General".
extern SettingT<INISettingCollection> bExternalLODDataFiles;

// Exit-time destructor of the INI setting "bExternalLODDataFiles:General".  src: STRING "bExternalLODDataFiles:General" (the setting's key)
void DestroyINISetting_bExternalLODDataFiles_General()
{
    bExternalLODDataFiles.~SettingT();
}
}   // namespace ns_atexit_bExternalLODDataFiles

// @f4 0x142b6afd0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char lastMapName;
void BSFixedStringCS_dtor(void *object);

void atexit_TESWorldSpace_GetMapNameForLocation_lastMapName() { BSFixedStringCS_dtor(&lastMapName); }

// @f4 0x142b6afe0
namespace ns_atexit_pLowDrawName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char pLowDrawName;
void BSFixedString_dtor(void *object);

void atexit_pLowDrawName() { BSFixedString_dtor(&pLowDrawName); }
}   // namespace ns_atexit_pLowDrawName

// @f4 0x142b6aff0
namespace ns_atexit_pLowMaxHeightPath {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char pLowMaxHeightPath;
void BSFixedString_dtor(void *object);

void atexit_pLowMaxHeightPath() { BSFixedString_dtor(&pLowMaxHeightPath); }
}   // namespace ns_atexit_pLowMaxHeightPath

// @f4 0x142b6b030
namespace ns_atexit_uDefaultLevelZone01max {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "uDefaultLevelZone01max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uDefaultLevelZone01max;

void SettingDestructor_uDefaultLevelZone01max()
{
    uDefaultLevelZone01max = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&uDefaultLevelZone01max);

    Setting_dtor(&uDefaultLevelZone01max);
}
}   // namespace ns_atexit_uDefaultLevelZone01max

// @f4 0x142b6b070
namespace ns_atexit_uDefaultLevelZone01min {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting uDefaultLevelZone01min;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_uDefaultLevelZone01min()
{
    uDefaultLevelZone01min.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&uDefaultLevelZone01min);
    Setting_dtor(&uDefaultLevelZone01min);
}
}   // namespace ns_atexit_uDefaultLevelZone01min

// @f4 0x142b6b0b0
namespace ns_atexit_uDefaultLevelZone02max {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "uDefaultLevelZone02max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uDefaultLevelZone02max;

void SettingDestructor_uDefaultLevelZone02max()
{
    uDefaultLevelZone02max = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&uDefaultLevelZone02max);

    Setting_dtor(&uDefaultLevelZone02max);
}
}   // namespace ns_atexit_uDefaultLevelZone02max

// @f4 0x142b6b0f0
namespace ns_atexit_uDefaultLevelZone02min {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "uDefaultLevelZone02min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uDefaultLevelZone02min;

void SettingDestructor_uDefaultLevelZone02min()
{
    uDefaultLevelZone02min = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&uDefaultLevelZone02min);

    Setting_dtor(&uDefaultLevelZone02min);
}
}   // namespace ns_atexit_uDefaultLevelZone02min

// @f4 0x142b6b130
namespace ns_atexit_uDefaultLevelZone03max {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "uDefaultLevelZone03max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uDefaultLevelZone03max;

void SettingDestructor_uDefaultLevelZone03max()
{
    uDefaultLevelZone03max = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&uDefaultLevelZone03max);

    Setting_dtor(&uDefaultLevelZone03max);
}
}   // namespace ns_atexit_uDefaultLevelZone03max

// @f4 0x142b6b170
namespace ns_atexit_uDefaultLevelZone03min {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "uDefaultLevelZone03min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uDefaultLevelZone03min;

void SettingDestructor_uDefaultLevelZone03min()
{
    uDefaultLevelZone03min = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&uDefaultLevelZone03min);

    Setting_dtor(&uDefaultLevelZone03min);
}
}   // namespace ns_atexit_uDefaultLevelZone03min

// @f4 0x142b6b1b0
namespace ns_atexit_uDefaultLevelZone04max {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "uDefaultLevelZone04max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uDefaultLevelZone04max;

void SettingDestructor_uDefaultLevelZone04max()
{
    uDefaultLevelZone04max = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&uDefaultLevelZone04max);

    Setting_dtor(&uDefaultLevelZone04max);
}
}   // namespace ns_atexit_uDefaultLevelZone04max

// @f4 0x142b6b1f0
namespace ns_atexit_uDefaultLevelZone04min {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "uDefaultLevelZone04min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uDefaultLevelZone04min;

void SettingDestructor_uDefaultLevelZone04min()
{
    uDefaultLevelZone04min = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&uDefaultLevelZone04min);

    Setting_dtor(&uDefaultLevelZone04min);
}
}   // namespace ns_atexit_uDefaultLevelZone04min

// @f4 0x142b6b230
namespace ns_atexit_uDefaultLevelZone05max {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "uDefaultLevelZone05max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uDefaultLevelZone05max;

void SettingDestructor_uDefaultLevelZone05max()
{
    uDefaultLevelZone05max = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&uDefaultLevelZone05max);

    Setting_dtor(&uDefaultLevelZone05max);
}
}   // namespace ns_atexit_uDefaultLevelZone05max

// @f4 0x142b6b270
namespace ns_atexit_uDefaultLevelZone05min {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "uDefaultLevelZone05min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uDefaultLevelZone05min;

void SettingDestructor_uDefaultLevelZone05min()
{
    uDefaultLevelZone05min = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&uDefaultLevelZone05min);

    Setting_dtor(&uDefaultLevelZone05min);
}
}   // namespace ns_atexit_uDefaultLevelZone05min

// @f4 0x142b6b2b0
namespace ns_atexit_uDefaultLevelZone06max {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "uDefaultLevelZone06max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uDefaultLevelZone06max;

void SettingDestructor_uDefaultLevelZone06max()
{
    uDefaultLevelZone06max = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&uDefaultLevelZone06max);

    Setting_dtor(&uDefaultLevelZone06max);
}
}   // namespace ns_atexit_uDefaultLevelZone06max

// @f4 0x142b6b2f0
namespace ns_atexit_uDefaultLevelZone06min {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "uDefaultLevelZone06min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uDefaultLevelZone06min;

void SettingDestructor_uDefaultLevelZone06min()
{
    uDefaultLevelZone06min = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&uDefaultLevelZone06min);

    Setting_dtor(&uDefaultLevelZone06min);
}
}   // namespace ns_atexit_uDefaultLevelZone06min

// @f4 0x142b6b330
namespace ns_atexit_uDefaultLevelZone07max {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "uDefaultLevelZone07max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uDefaultLevelZone07max;

void SettingDestructor_uDefaultLevelZone07max()
{
    uDefaultLevelZone07max = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&uDefaultLevelZone07max);

    Setting_dtor(&uDefaultLevelZone07max);
}
}   // namespace ns_atexit_uDefaultLevelZone07max

// @f4 0x142b6b370
namespace ns_atexit_uDefaultLevelZone07min {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "uDefaultLevelZone07min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uDefaultLevelZone07min;

void SettingDestructor_uDefaultLevelZone07min()
{
    uDefaultLevelZone07min = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&uDefaultLevelZone07min);

    Setting_dtor(&uDefaultLevelZone07min);
}
}   // namespace ns_atexit_uDefaultLevelZone07min

// @f4 0x142b6b3b0
namespace ns_atexit_uDefaultLevelZone08max {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "uDefaultLevelZone08max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uDefaultLevelZone08max;

void SettingDestructor_uDefaultLevelZone08max()
{
    uDefaultLevelZone08max = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&uDefaultLevelZone08max);

    Setting_dtor(&uDefaultLevelZone08max);
}
}   // namespace ns_atexit_uDefaultLevelZone08max

// @f4 0x142b6b3f0
namespace ns_atexit_uDefaultLevelZone08min {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "uDefaultLevelZone08min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uDefaultLevelZone08min;

void SettingDestructor_uDefaultLevelZone08min()
{
    uDefaultLevelZone08min = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&uDefaultLevelZone08min);

    Setting_dtor(&uDefaultLevelZone08min);
}
}   // namespace ns_atexit_uDefaultLevelZone08min

// @f4 0x142b6b430
namespace ns_atexit_uDefaultLevelZone09max {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "uDefaultLevelZone09max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uDefaultLevelZone09max;

void SettingDestructor_uDefaultLevelZone09max()
{
    uDefaultLevelZone09max = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&uDefaultLevelZone09max);

    Setting_dtor(&uDefaultLevelZone09max);
}
}   // namespace ns_atexit_uDefaultLevelZone09max

// @f4 0x142b6b470
namespace ns_atexit_uDefaultLevelZone09min {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "uDefaultLevelZone09min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uDefaultLevelZone09min;

void SettingDestructor_uDefaultLevelZone09min()
{
    uDefaultLevelZone09min = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&uDefaultLevelZone09min);

    Setting_dtor(&uDefaultLevelZone09min);
}
}   // namespace ns_atexit_uDefaultLevelZone09min
