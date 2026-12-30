// Functions of shared/regions/TESRegion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSSimpleList.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/IFormFactory.h"
#include "shared/InstancePool.h"
#include "shared/ListNode.h"
#include "shared/ManagedObject.h"
#include "shared/PoolState.h"
#include "shared/TESRegionData.h"
#include "shared/TargetStruct.h"
#include "types/TESRegionPointList.h"
#include "types/TESWeather.h"
#include "types/TESRegion.h"
#include "enums/REGION_DATA_ID.h"

// @f4 0x14028ad10  shared/regions/TESRegion.cpp:37
namespace ns_TESRegion_ctor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class TESForm_ctor_
{
public:
    TESForm_ctor_() throw();
    virtual ~TESForm_ctor_();

    char pad08[0x1A - 0x8];
    uint8_t formType;           // 0x1A
    char pad1B[0x20 - 0x1B];
};

class TESRegionDataList
{
public:
    TESRegionDataList(bool flag) throw();
    char data[0x18];
};

class TESWorldSpace;

struct NiColor
{
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
    float r;
    float g;
    float b;
};

// src: RTTI (class name)
class TESRegion : public TESForm_ctor_
{
public:
    TESRegion();
    virtual ~TESRegion();

    static BSSimpleList<TESRegionPointList*>* InitList(BSSimpleList<TESRegionPointList*>* node)
    {
        node->m_item = 0;
        node->m_pkNext = 0;
        return node;
    }

    TESRegionDataList* pDataList;                   // 0x20
    BSSimpleList<TESRegionPointList*>* pPointLists; // 0x28
    TESWorldSpace* pWorldSpace;                     // 0x30
    TESWeather* pCurrentWeather;                    // 0x38
    NiColor EmittanceColor;                         // 0x40
    float LODDistanceModifier;                      // 0x4c
    float OcclusionAccuracy;                        // 0x50
};

// src: PC_PDB_2019 0x14028ad10
TESRegion::TESRegion()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* dataList = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x18, 0, false);
    pDataList = dataList ? new (dataList) TESRegionDataList(true) : 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSSimpleList<TESRegionPointList*>* list = (BSSimpleList<TESRegionPointList*>*)((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x10, 0, false);
    pPointLists = list ? InitList(list) : 0;
    formType = 0x3d;
    pWorldSpace = 0;
    pCurrentWeather = 0;
    LODDistanceModifier = 0.0f;
    OcclusionAccuracy = 0.0f;
}
}   // namespace ns_TESRegion_ctor

// @f4 0x14028adf0  shared/regions/TESRegion.cpp:56
namespace ns_TESRegion_dtor {
// Forward declarations from DECLS.txt
extern const unsigned char TESRegion_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// Forward declarations for callees
void TESForm_dtor(void* pObj);
void BSSimpleList_TESRegionPointList_dtor(void* pObj);
void TESRegionDataList_dtor(void* pObj);
void TESRegionPointList_dtor(void* pObj);
void MemoryManager_Deallocate(void* cbuffer, void* ptr, int isStack);
void MemoryManager_UpdateInitState(void* cbuffer, void* pFence);

// BSSimpleList node (offsets from disassembly)
struct BSSimpleList_Node {
    void* m_item;
    void* m_pkNext;
};

// TESRegion layout (from PDB 1.10.155)
class TESRegionDataList;
struct TESRegion {
    void* vtable;
    char pad8[0x18];
    TESRegionDataList* pDataList;
    BSSimpleList_Node* pPointLists;
};

// TESRegion::~TESRegion  // src: PDB 1.10.155
void TESRegion_dtor(TESRegion* pThis) {
    void* pDataList = pThis->pDataList;
    pThis->vtable = (void*)TESRegion_vftable;

    if (pDataList != nullptr) {
        TESRegionDataList_dtor(pDataList);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pDataList, 0);
    }

    BSSimpleList_Node* pPointLists = pThis->pPointLists;
    if (pPointLists != nullptr) {
        void* i = pPointLists->m_item;
        if (i != nullptr) {
            do {
                void* m_pkNext = pPointLists->m_pkNext;
                if (m_pkNext != nullptr) {
                    pPointLists->m_pkNext = ((BSSimpleList_Node*)m_pkNext)->m_pkNext;
                    pPointLists->m_item = ((BSSimpleList_Node*)m_pkNext)->m_item;
                    ((BSSimpleList_Node*)m_pkNext)->m_pkNext = nullptr;
                    BSSimpleList_TESRegionPointList_dtor(m_pkNext);
                    if (MemoryManager_Instance_uiinitFence != 2) {
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, m_pkNext, 0);
                } else {
                    pPointLists->m_item = nullptr;
                }

                if (i != nullptr) {
                    TESRegionPointList_dtor(i);
                    if (MemoryManager_Instance_uiinitFence != 2) {
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, i, 0);
                }

                pPointLists = pThis->pPointLists;
                i = pPointLists->m_item;
            } while (i != nullptr);
        }

        pPointLists = pThis->pPointLists;
        if (pPointLists != nullptr) {
            BSSimpleList_TESRegionPointList_dtor(pPointLists);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pPointLists, 0);
        }
    }

    TESForm_dtor(pThis);
}
}   // namespace ns_TESRegion_dtor

// @f4 0x14028af80  shared/regions/TESRegion.cpp:123
namespace ns_TESRegion_Load {
// src: RTTI (TESRegion). Loads a region record from the plugin file: reads
// every chunk, then drops region data entries that are no longer valid.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t m_currentform_sVCVersion;
    uint32_t m_currentchunkID;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct AutoScrapBuffer
{
    char* pPtr;
};


struct RegionDataNode
{
    TESRegionData*  item;
    RegionDataNode* next;
};

class TESRegionDataManager
{
public:
    virtual void V00(); virtual void GetLastLoadedRegion(); virtual void ConstructRegionData(); virtual void IsRegionDataObjects(); virtual void IsRegionDataWeather();
    virtual void IsRegionDataMap(); virtual void IsRegionDataLandscape(); virtual void IsRegionDataGrass(); virtual void IsRegionDataSound();
    virtual void LoadChunk(TESFile* file, void* region);
};

struct DataHandler
{
    uint8_t unk0000[0x1010];
    uint8_t loading;                    // +0x1010
    uint8_t unk1011[7];
    TESRegionDataManager* regionManager;   // +0x1018
};

class TESRegion
{
public:
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void V05(); virtual void V06(); virtual void InitializeData(); virtual void ClearData(); virtual void V09();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadBounds(TESFile* file); virtual void SavePreviewTransform();
    virtual void LoadPattern(TESFile* file); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void V50(); virtual void V51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void* GetObjectTemplate();

    bool Load(TESFile* file);

    uint64_t SourceFiles_pArray;
    uint32_t flags;              // +0x10
    uint32_t iFormID;
    uint64_t unk18[2];
    RegionDataNode* dataList;    // +0x28
    uint64_t worldSpace;         // +0x30
    uint64_t unk38[2];
    uint32_t EmittanceColor_b;
    uint32_t mapColor;           // +0x4c
    uint32_t distance;           // +0x50
};

uint8_t TESFile_GetTESForm(TESFile* file);
void    TESForm_LoadForm(TESRegion* form, TESFile* file);
void    TESForm_SetInitialized(TESRegion* form, uint32_t value);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void    TESForm_LoadVMData(TESRegion* form, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor_uint64(AutoScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* buffer);
void    BGSMod_Template_Items_Load(void* objectTemplate, TESFile* file);
void    TESForm_LoadSoundTagComponent(TESRegion* form, TESFile* file);
void    TESRegionPointList_LoadPoints(TESRegionData* data, TESFile* file);
TESRegionData* TESRegionPointList_ctor(void* memory, bool flag);
void    TESRegionPointList_SetDistanceInsideAtMax(TESRegionData* data, uint32_t type);
bool    TESRegionPointList_Validate(TESRegionData* data, bool flag);
void    TESRegionPointList_dtor(TESRegionData* data);
void    BSSimpleList_TESRegionPointList_dtor(RegionDataNode* node);
void    TESWorldSpace_SetHasBorderRegion(uint64_t worldSpace, bool flag);
void    MemoryManager_UpdateInitState(void* heap, uint32_t* state);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern DataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

inline RegionDataNode* InitNode(RegionDataNode* node, TESRegionData* item)
{
    node->item = item;
    node->next = 0;
    return node;
}

bool TESRegion::Load(TESFile* apFile)
{
    TESRegionData* current = 0;
    if (TESFile_GetTESForm(apFile) != 0x3d)
        return false;
    TESForm_LoadForm(this, apFile);
    TESForm_SetInitialized(this, 0);
    int32_t chunk = TESFile_GetTESChunk(apFile);
    while (chunk) {
        switch (chunk) {
        case 0x44534452: case 0x41534452: case 0x424f4452: case 0x4a4f4452: case 0x4e4c4452: case 0x4e4f4349:
        case 0x504d4452: case 0x4f4d4452: case 0x53474452: case 0x54414452: case 0x544f4452: case 0x54574452:
            BSTSingletonSDMBase_pinstanceS_TESDataHandler->regionManager->LoadChunk(apFile, this);
            break;
        case 0x44414d56:
            TESForm_LoadVMData(this, apFile);
            break;
        case 0x44494445:
            {
                ContextSave context(0x62);
                AutoScrapBuffer buffer;
                MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, apFile->chunkSize, 8);
                char* text = buffer.pPtr;
                TESFile_GetChunkData_uint(apFile, text, apFile->chunkSize);
                SetFormEditorID(text);
                MemoryManager_AutoScrapBuffer_dtor(&buffer);
                context.Restore();
            }
            break;
        case 0x444c5052:
            if (current)
                TESRegionPointList_LoadPoints(current, apFile);
            break;
        case 0x444e424f:
            LoadBounds(apFile);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f:
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    BGSMod_Template_Items_Load(objectTemplate, apFile);
            }
            break;
        case 0x4d414e41:
            TESFile_GetChunkData_uint(apFile, &distance, 4);
            break;
        case 0x494c5052:
            {
                uint32_t itemp = 0;
                TESFile_GetChunkData_uint(apFile, &itemp, 4);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                void* mem = MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false);
                current = mem ? TESRegionPointList_ctor(mem, true) : 0;
                TESRegionPointList_SetDistanceInsideAtMax(current, itemp);
                if (current) {
                    RegionDataNode* node = dataList;
                    while (node->next)
                        node = node->next;
                    if (node->item) {
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        RegionDataNode* added = (RegionDataNode*)MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
                        node->next = added ? InitNode(added, current) : 0;
                    } else {
                        node->item = current;
                    }
                }
            }
            break;
        case 0x4d414e57:
            {
                uint32_t itempint = 0;
                TESFile_GetChunkData_uint(apFile, &itempint, 4);
                worldSpace = itempint;
                if (worldSpace && (bool)((flags >> 6) & 1) && !BSTSingletonSDMBase_pinstanceS_TESDataHandler->loading)
                    TESWorldSpace_SetHasBorderRegion(worldSpace, true);
            }
            break;
        case 0x4d444c52:
            TESFile_GetChunkData_uint(apFile, &mapColor, 4);
            break;
        case 0x4e525450:
            LoadPattern(apFile);
            break;
        case 0x50435453:
            TESForm_LoadSoundTagComponent(this, apFile);
            break;
        }
        if (!TESFile_NextChunk(apFile))
            break;
        chunk = TESFile_GetTESChunk(apFile);
    }

    RegionDataNode* node = dataList;
    while (node && node->item) {
        if (!TESRegionPointList_Validate(node->item, true)) {
        TESRegionData* data = node->item;
        RegionDataNode* list = dataList;
        if (data) {
            RegionDataNode* second = list->next;
            if (second || list->item) {
                RegionDataNode* cur = list;
                RegionDataNode* prev = cur;
                for (; cur; prev = cur, cur = cur->next) {
                    if (cur->item == data)
                        break;
                }
                if (cur) {
                    if (cur == list) {
                        if (second) {
                            list->next = second->next;
                            list->item = second->item;
                            second->next = 0;
                            BSSimpleList_TESRegionPointList_dtor(second);
                            if (MemoryManager_Instance_uiinitFence != 2)
                                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                            MemoryManager_Instance_cbuffer.Deallocate(second, false);
                        } else {
                            list->item = 0;
                        }
                    } else {
                        prev->next = cur->next;
                        cur->next = 0;
                        BSSimpleList_TESRegionPointList_dtor(cur);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Instance_cbuffer.Deallocate(cur, false);
                    }
                }
            }
            TESRegionPointList_dtor(data);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(data, false);
        }
        node = dataList;
        } else {
            node = node->next;
        }
    }
    return true;
}
}   // namespace ns_TESRegion_Load

// @f4 0x14028b520  shared/regions/TESRegion.cpp:226
namespace ns_TESRegion_ClearData {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

inline void MemFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

class TESRegionPointList
{
public:
    ~TESRegionPointList() throw();
    static void operator delete(void* memory) { MemFree(memory); }
    char data[0x20];
};

class TESRegionDataList
{
public:
    void Clear();
};

typedef BSSimpleList<TESRegionPointList*> PointListNode;

void BSSimpleList_TESRegionPointList_dtor(PointListNode* node) throw();     // ~BSSimpleList

class TESRegion
{
public:
    virtual void v0(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void v5(); virtual void v6(); virtual void InitializeData();
    virtual void ClearData();

    char pad08[0x18];
    TESRegionDataList* pDataList;       // 0x20
    PointListNode* pPointLists;         // 0x28
};

// src: PC_PDB_2019 0x14028b520
void TESRegion::ClearData()
{
    if (pDataList)
        pDataList->Clear();
    if (pPointLists)
    {
        TESRegionPointList* item = pPointLists->m_item;
        while (item)
        {
            PointListNode* list = pPointLists;
            PointListNode* next = list->m_pkNext;
            if (next)
            {
                list->m_pkNext = next->m_pkNext;
                list->m_item = next->m_item;
                next->m_pkNext = 0;
                BSSimpleList_TESRegionPointList_dtor(next);
                MemFree(next);
            }
            else
            {
                list->m_item = 0;
            }
            if (item)
                delete item;
            item = pPointLists->m_item;
        }
    }
}
}   // namespace ns_TESRegion_ClearData

// @f4 0x14028b620  shared/regions/TESRegion.cpp:243
namespace ns_TESRegion_InitItemImpl {
// Resolves the stored world space form ID at +0x30 into the TESWorldSpace pointer (loading it when this form is
// flagged for it and the game is not shutting down), notifies every listener in the list at +0x20, then marks the
// form. Deleted forms are skipped.

class TESForm  // src: RTTI
{
public:
	virtual void Unk00();

	uint64_t SourceFiles_pArray;     // 08
	uint32_t flags;     // 10
	uint32_t formID;    // 14
	uint64_t unk18;     // 18
};

class TESWorldSpace : public TESForm  // src: RTTI
{
public:
	void SetHasBorderRegion(bool a_arg);
};

class TESRegionData
{
public:
	virtual void Unk00();
	virtual void LoadRegionData();
	virtual void OnFormInit(TESForm* a_form);  // 10
};

struct TESRegionDataList
{
	TESRegionData* m_item;   // 00
	TESRegionDataList* m_pkNext;   // 08
};

struct GameState
{
	uint64_t unk0000;  // 0000
	uint64_t unk0008;  // 0008
	uint64_t unk0010;  // 0010
	uint64_t unk0018;  // 0018
	uint64_t unk0020;  // 0020
	uint64_t unk0028;  // 0028
	uint64_t unk0030;  // 0030
	uint64_t unk0038;  // 0038
	uint64_t unk0040;  // 0040
	uint64_t unk0048;  // 0048
	uint64_t unk0050;  // 0050
	uint64_t unk0058;  // 0058
	uint64_t unk0060;  // 0060
	uint64_t unk0068;  // 0068
	uint64_t unk0070;  // 0070
	uint64_t unk0078;  // 0078
	uint64_t unk0080;  // 0080
	uint64_t unk0088;  // 0088
	uint64_t unk0090;  // 0090
	uint64_t unk0098;  // 0098
	uint64_t unk00A0;  // 00A0
	uint64_t unk00A8;  // 00A8
	uint64_t unk00B0;  // 00B0
	uint64_t unk00B8;  // 00B8
	uint64_t unk00C0;  // 00C0
	uint64_t unk00C8;  // 00C8
	uint64_t unk00D0;  // 00D0
	uint64_t unk00D8;  // 00D8
	uint64_t unk00E0;  // 00E0
	uint64_t unk00E8;  // 00E8
	uint64_t unk00F0;  // 00F0
	uint64_t unk00F8;  // 00F8
	uint64_t unk0100;  // 0100
	uint64_t unk0108;  // 0108
	uint64_t unk0110;  // 0110
	uint64_t unk0118;  // 0118
	uint64_t unk0120;  // 0120
	uint64_t unk0128;  // 0128
	uint64_t unk0130;  // 0130
	uint64_t unk0138;  // 0138
	uint64_t unk0140;  // 0140
	uint64_t unk0148;  // 0148
	uint64_t unk0150;  // 0150
	uint64_t unk0158;  // 0158
	uint64_t unk0160;  // 0160
	uint64_t unk0168;  // 0168
	uint64_t unk0170;  // 0170
	uint64_t unk0178;  // 0178
	uint64_t unk0180;  // 0180
	uint64_t unk0188;  // 0188
	uint64_t unk0190;  // 0190
	uint64_t unk0198;  // 0198
	uint64_t unk01A0;  // 01A0
	uint64_t unk01A8;  // 01A8
	uint64_t unk01B0;  // 01B0
	uint64_t unk01B8;  // 01B8
	uint64_t unk01C0;  // 01C0
	uint64_t unk01C8;  // 01C8
	uint64_t unk01D0;  // 01D0
	uint64_t unk01D8;  // 01D8
	uint64_t unk01E0;  // 01E0
	uint64_t unk01E8;  // 01E8
	uint64_t unk01F0;  // 01F0
	uint64_t unk01F8;  // 01F8
	uint64_t unk0200;  // 0200
	uint64_t unk0208;  // 0208
	uint64_t unk0210;  // 0210
	uint64_t unk0218;  // 0218
	uint64_t unk0220;  // 0220
	uint64_t unk0228;  // 0228
	uint64_t unk0230;  // 0230
	uint64_t unk0238;  // 0238
	uint64_t unk0240;  // 0240
	uint64_t unk0248;  // 0248
	uint64_t unk0250;  // 0250
	uint64_t unk0258;  // 0258
	uint64_t unk0260;  // 0260
	uint64_t unk0268;  // 0268
	uint64_t unk0270;  // 0270
	uint64_t unk0278;  // 0278
	uint64_t unk0280;  // 0280
	uint64_t unk0288;  // 0288
	uint64_t unk0290;  // 0290
	uint64_t unk0298;  // 0298
	uint64_t unk02A0;  // 02A0
	uint64_t unk02A8;  // 02A8
	uint64_t unk02B0;  // 02B0
	uint64_t unk02B8;  // 02B8
	uint64_t unk02C0;  // 02C0
	uint64_t unk02C8;  // 02C8
	uint64_t unk02D0;  // 02D0
	uint64_t unk02D8;  // 02D8
	uint64_t unk02E0;  // 02E0
	uint64_t unk02E8;  // 02E8
	uint64_t unk02F0;  // 02F0
	uint64_t unk02F8;  // 02F8
	uint64_t unk0300;  // 0300
	uint64_t unk0308;  // 0308
	uint64_t unk0310;  // 0310
	uint64_t unk0318;  // 0318
	uint64_t unk0320;  // 0320
	uint64_t unk0328;  // 0328
	uint64_t unk0330;  // 0330
	uint64_t unk0338;  // 0338
	uint64_t unk0340;  // 0340
	uint64_t unk0348;  // 0348
	uint64_t unk0350;  // 0350
	uint64_t unk0358;  // 0358
	uint64_t unk0360;  // 0360
	uint64_t unk0368;  // 0368
	uint64_t unk0370;  // 0370
	uint64_t unk0378;  // 0378
	uint64_t unk0380;  // 0380
	uint64_t unk0388;  // 0388
	uint64_t unk0390;  // 0390
	uint64_t unk0398;  // 0398
	uint64_t unk03A0;  // 03A0
	uint64_t unk03A8;  // 03A8
	uint64_t unk03B0;  // 03B0
	uint64_t unk03B8;  // 03B8
	uint64_t unk03C0;  // 03C0
	uint64_t unk03C8;  // 03C8
	uint64_t unk03D0;  // 03D0
	uint64_t unk03D8;  // 03D8
	uint64_t unk03E0;  // 03E0
	uint64_t unk03E8;  // 03E8
	uint64_t unk03F0;  // 03F0
	uint64_t unk03F8;  // 03F8
	uint64_t unk0400;  // 0400
	uint64_t unk0408;  // 0408
	uint64_t unk0410;  // 0410
	uint64_t unk0418;  // 0418
	uint64_t unk0420;  // 0420
	uint64_t unk0428;  // 0428
	uint64_t unk0430;  // 0430
	uint64_t unk0438;  // 0438
	uint64_t unk0440;  // 0440
	uint64_t unk0448;  // 0448
	uint64_t unk0450;  // 0450
	uint64_t unk0458;  // 0458
	uint64_t unk0460;  // 0460
	uint64_t unk0468;  // 0468
	uint64_t unk0470;  // 0470
	uint64_t unk0478;  // 0478
	uint64_t unk0480;  // 0480
	uint64_t unk0488;  // 0488
	uint64_t unk0490;  // 0490
	uint64_t unk0498;  // 0498
	uint64_t unk04A0;  // 04A0
	uint64_t unk04A8;  // 04A8
	uint64_t unk04B0;  // 04B0
	uint64_t unk04B8;  // 04B8
	uint64_t unk04C0;  // 04C0
	uint64_t unk04C8;  // 04C8
	uint64_t unk04D0;  // 04D0
	uint64_t unk04D8;  // 04D8
	uint64_t unk04E0;  // 04E0
	uint64_t unk04E8;  // 04E8
	uint64_t unk04F0;  // 04F0
	uint64_t unk04F8;  // 04F8
	uint64_t unk0500;  // 0500
	uint64_t unk0508;  // 0508
	uint64_t unk0510;  // 0510
	uint64_t unk0518;  // 0518
	uint64_t unk0520;  // 0520
	uint64_t unk0528;  // 0528
	uint64_t unk0530;  // 0530
	uint64_t unk0538;  // 0538
	uint64_t unk0540;  // 0540
	uint64_t unk0548;  // 0548
	uint64_t unk0550;  // 0550
	uint64_t unk0558;  // 0558
	uint64_t unk0560;  // 0560
	uint64_t unk0568;  // 0568
	uint64_t unk0570;  // 0570
	uint64_t unk0578;  // 0578
	uint64_t unk0580;  // 0580
	uint64_t unk0588;  // 0588
	uint64_t unk0590;  // 0590
	uint64_t unk0598;  // 0598
	uint64_t unk05A0;  // 05A0
	uint64_t unk05A8;  // 05A8
	uint64_t unk05B0;  // 05B0
	uint64_t unk05B8;  // 05B8
	uint64_t unk05C0;  // 05C0
	uint64_t unk05C8;  // 05C8
	uint64_t unk05D0;  // 05D0
	uint64_t unk05D8;  // 05D8
	uint64_t unk05E0;  // 05E0
	uint64_t unk05E8;  // 05E8
	uint64_t unk05F0;  // 05F0
	uint64_t unk05F8;  // 05F8
	uint64_t unk0600;  // 0600
	uint64_t unk0608;  // 0608
	uint64_t unk0610;  // 0610
	uint64_t unk0618;  // 0618
	uint64_t unk0620;  // 0620
	uint64_t unk0628;  // 0628
	uint64_t unk0630;  // 0630
	uint64_t unk0638;  // 0638
	uint64_t unk0640;  // 0640
	uint64_t unk0648;  // 0648
	uint64_t unk0650;  // 0650
	uint64_t unk0658;  // 0658
	uint64_t unk0660;  // 0660
	uint64_t unk0668;  // 0668
	uint64_t unk0670;  // 0670
	uint64_t unk0678;  // 0678
	uint64_t unk0680;  // 0680
	uint64_t unk0688;  // 0688
	uint64_t unk0690;  // 0690
	uint64_t unk0698;  // 0698
	uint64_t unk06A0;  // 06A0
	uint64_t unk06A8;  // 06A8
	uint64_t unk06B0;  // 06B0
	uint64_t unk06B8;  // 06B8
	uint64_t unk06C0;  // 06C0
	uint64_t unk06C8;  // 06C8
	uint64_t unk06D0;  // 06D0
	uint64_t unk06D8;  // 06D8
	uint64_t unk06E0;  // 06E0
	uint64_t unk06E8;  // 06E8
	uint64_t unk06F0;  // 06F0
	uint64_t unk06F8;  // 06F8
	uint64_t unk0700;  // 0700
	uint64_t unk0708;  // 0708
	uint64_t unk0710;  // 0710
	uint64_t unk0718;  // 0718
	uint64_t unk0720;  // 0720
	uint64_t unk0728;  // 0728
	uint64_t unk0730;  // 0730
	uint64_t unk0738;  // 0738
	uint64_t unk0740;  // 0740
	uint64_t unk0748;  // 0748
	uint64_t unk0750;  // 0750
	uint64_t unk0758;  // 0758
	uint64_t unk0760;  // 0760
	uint64_t unk0768;  // 0768
	uint64_t unk0770;  // 0770
	uint64_t unk0778;  // 0778
	uint64_t unk0780;  // 0780
	uint64_t unk0788;  // 0788
	uint64_t unk0790;  // 0790
	uint64_t unk0798;  // 0798
	uint64_t unk07A0;  // 07A0
	uint64_t unk07A8;  // 07A8
	uint64_t unk07B0;  // 07B0
	uint64_t unk07B8;  // 07B8
	uint64_t unk07C0;  // 07C0
	uint64_t unk07C8;  // 07C8
	uint64_t unk07D0;  // 07D0
	uint64_t unk07D8;  // 07D8
	uint64_t unk07E0;  // 07E0
	uint64_t unk07E8;  // 07E8
	uint64_t unk07F0;  // 07F0
	uint64_t unk07F8;  // 07F8
	uint64_t unk0800;  // 0800
	uint64_t unk0808;  // 0808
	uint64_t unk0810;  // 0810
	uint64_t unk0818;  // 0818
	uint64_t unk0820;  // 0820
	uint64_t unk0828;  // 0828
	uint64_t unk0830;  // 0830
	uint64_t unk0838;  // 0838
	uint64_t unk0840;  // 0840
	uint64_t unk0848;  // 0848
	uint64_t unk0850;  // 0850
	uint64_t unk0858;  // 0858
	uint64_t unk0860;  // 0860
	uint64_t unk0868;  // 0868
	uint64_t unk0870;  // 0870
	uint64_t unk0878;  // 0878
	uint64_t unk0880;  // 0880
	uint64_t unk0888;  // 0888
	uint64_t unk0890;  // 0890
	uint64_t unk0898;  // 0898
	uint64_t unk08A0;  // 08A0
	uint64_t unk08A8;  // 08A8
	uint64_t unk08B0;  // 08B0
	uint64_t unk08B8;  // 08B8
	uint64_t unk08C0;  // 08C0
	uint64_t unk08C8;  // 08C8
	uint64_t unk08D0;  // 08D0
	uint64_t unk08D8;  // 08D8
	uint64_t unk08E0;  // 08E0
	uint64_t unk08E8;  // 08E8
	uint64_t unk08F0;  // 08F0
	uint64_t unk08F8;  // 08F8
	uint64_t unk0900;  // 0900
	uint64_t unk0908;  // 0908
	uint64_t unk0910;  // 0910
	uint64_t unk0918;  // 0918
	uint64_t unk0920;  // 0920
	uint64_t unk0928;  // 0928
	uint64_t unk0930;  // 0930
	uint64_t unk0938;  // 0938
	uint64_t unk0940;  // 0940
	uint64_t unk0948;  // 0948
	uint64_t unk0950;  // 0950
	uint64_t unk0958;  // 0958
	uint64_t unk0960;  // 0960
	uint64_t unk0968;  // 0968
	uint64_t unk0970;  // 0970
	uint64_t unk0978;  // 0978
	uint64_t unk0980;  // 0980
	uint64_t unk0988;  // 0988
	uint64_t unk0990;  // 0990
	uint64_t unk0998;  // 0998
	uint64_t unk09A0;  // 09A0
	uint64_t unk09A8;  // 09A8
	uint64_t unk09B0;  // 09B0
	uint64_t unk09B8;  // 09B8
	uint64_t unk09C0;  // 09C0
	uint64_t unk09C8;  // 09C8
	uint64_t unk09D0;  // 09D0
	uint64_t unk09D8;  // 09D8
	uint64_t unk09E0;  // 09E0
	uint64_t unk09E8;  // 09E8
	uint64_t unk09F0;  // 09F0
	uint64_t unk09F8;  // 09F8
	uint64_t unk0A00;  // 0A00
	uint64_t unk0A08;  // 0A08
	uint64_t unk0A10;  // 0A10
	uint64_t unk0A18;  // 0A18
	uint64_t unk0A20;  // 0A20
	uint64_t unk0A28;  // 0A28
	uint64_t unk0A30;  // 0A30
	uint64_t unk0A38;  // 0A38
	uint64_t unk0A40;  // 0A40
	uint64_t unk0A48;  // 0A48
	uint64_t unk0A50;  // 0A50
	uint64_t unk0A58;  // 0A58
	uint64_t unk0A60;  // 0A60
	uint64_t unk0A68;  // 0A68
	uint64_t unk0A70;  // 0A70
	uint64_t unk0A78;  // 0A78
	uint64_t unk0A80;  // 0A80
	uint64_t unk0A88;  // 0A88
	uint64_t unk0A90;  // 0A90
	uint64_t unk0A98;  // 0A98
	uint64_t unk0AA0;  // 0AA0
	uint64_t unk0AA8;  // 0AA8
	uint64_t unk0AB0;  // 0AB0
	uint64_t unk0AB8;  // 0AB8
	uint64_t unk0AC0;  // 0AC0
	uint64_t unk0AC8;  // 0AC8
	uint64_t unk0AD0;  // 0AD0
	uint64_t unk0AD8;  // 0AD8
	uint64_t unk0AE0;  // 0AE0
	uint64_t unk0AE8;  // 0AE8
	uint64_t unk0AF0;  // 0AF0
	uint64_t unk0AF8;  // 0AF8
	uint64_t unk0B00;  // 0B00
	uint64_t unk0B08;  // 0B08
	uint64_t unk0B10;  // 0B10
	uint64_t unk0B18;  // 0B18
	uint64_t unk0B20;  // 0B20
	uint64_t unk0B28;  // 0B28
	uint64_t unk0B30;  // 0B30
	uint64_t unk0B38;  // 0B38
	uint64_t unk0B40;  // 0B40
	uint64_t unk0B48;  // 0B48
	uint64_t unk0B50;  // 0B50
	uint64_t unk0B58;  // 0B58
	uint64_t unk0B60;  // 0B60
	uint64_t unk0B68;  // 0B68
	uint64_t unk0B70;  // 0B70
	uint64_t unk0B78;  // 0B78
	uint64_t unk0B80;  // 0B80
	uint64_t unk0B88;  // 0B88
	uint64_t unk0B90;  // 0B90
	uint64_t unk0B98;  // 0B98
	uint64_t unk0BA0;  // 0BA0
	uint64_t unk0BA8;  // 0BA8
	uint64_t unk0BB0;  // 0BB0
	uint64_t unk0BB8;  // 0BB8
	uint64_t unk0BC0;  // 0BC0
	uint64_t unk0BC8;  // 0BC8
	uint64_t unk0BD0;  // 0BD0
	uint64_t unk0BD8;  // 0BD8
	uint64_t unk0BE0;  // 0BE0
	uint64_t unk0BE8;  // 0BE8
	uint64_t unk0BF0;  // 0BF0
	uint64_t unk0BF8;  // 0BF8
	uint64_t unk0C00;  // 0C00
	uint64_t unk0C08;  // 0C08
	uint64_t unk0C10;  // 0C10
	uint64_t unk0C18;  // 0C18
	uint64_t unk0C20;  // 0C20
	uint64_t unk0C28;  // 0C28
	uint64_t unk0C30;  // 0C30
	uint64_t unk0C38;  // 0C38
	uint64_t unk0C40;  // 0C40
	uint64_t unk0C48;  // 0C48
	uint64_t unk0C50;  // 0C50
	uint64_t unk0C58;  // 0C58
	uint64_t unk0C60;  // 0C60
	uint64_t unk0C68;  // 0C68
	uint64_t unk0C70;  // 0C70
	uint64_t unk0C78;  // 0C78
	uint64_t unk0C80;  // 0C80
	uint64_t unk0C88;  // 0C88
	uint64_t unk0C90;  // 0C90
	uint64_t unk0C98;  // 0C98
	uint64_t unk0CA0;  // 0CA0
	uint64_t unk0CA8;  // 0CA8
	uint64_t unk0CB0;  // 0CB0
	uint64_t unk0CB8;  // 0CB8
	uint64_t unk0CC0;  // 0CC0
	uint64_t unk0CC8;  // 0CC8
	uint64_t unk0CD0;  // 0CD0
	uint64_t unk0CD8;  // 0CD8
	uint64_t unk0CE0;  // 0CE0
	uint64_t unk0CE8;  // 0CE8
	uint64_t unk0CF0;  // 0CF0
	uint64_t unk0CF8;  // 0CF8
	uint64_t unk0D00;  // 0D00
	uint64_t unk0D08;  // 0D08
	uint64_t unk0D10;  // 0D10
	uint64_t unk0D18;  // 0D18
	uint64_t unk0D20;  // 0D20
	uint64_t unk0D28;  // 0D28
	uint64_t unk0D30;  // 0D30
	uint64_t unk0D38;  // 0D38
	uint64_t unk0D40;  // 0D40
	uint64_t unk0D48;  // 0D48
	uint64_t unk0D50;  // 0D50
	uint64_t unk0D58;  // 0D58
	uint64_t unk0D60;  // 0D60
	uint64_t unk0D68;  // 0D68
	uint64_t unk0D70;  // 0D70
	uint64_t unk0D78;  // 0D78
	uint64_t unk0D80;  // 0D80
	uint64_t unk0D88;  // 0D88
	uint64_t unk0D90;  // 0D90
	uint64_t unk0D98;  // 0D98
	uint64_t unk0DA0;  // 0DA0
	uint64_t unk0DA8;  // 0DA8
	uint64_t unk0DB0;  // 0DB0
	uint64_t unk0DB8;  // 0DB8
	uint64_t unk0DC0;  // 0DC0
	uint64_t unk0DC8;  // 0DC8
	uint64_t unk0DD0;  // 0DD0
	uint64_t unk0DD8;  // 0DD8
	uint64_t unk0DE0;  // 0DE0
	uint64_t unk0DE8;  // 0DE8
	uint64_t unk0DF0;  // 0DF0
	uint64_t unk0DF8;  // 0DF8
	uint64_t unk0E00;  // 0E00
	uint64_t unk0E08;  // 0E08
	uint64_t unk0E10;  // 0E10
	uint64_t unk0E18;  // 0E18
	uint64_t unk0E20;  // 0E20
	uint64_t unk0E28;  // 0E28
	uint64_t unk0E30;  // 0E30
	uint64_t unk0E38;  // 0E38
	uint64_t unk0E40;  // 0E40
	uint64_t unk0E48;  // 0E48
	uint64_t unk0E50;  // 0E50
	uint64_t unk0E58;  // 0E58
	uint64_t unk0E60;  // 0E60
	uint64_t unk0E68;  // 0E68
	uint64_t unk0E70;  // 0E70
	uint64_t unk0E78;  // 0E78
	uint64_t unk0E80;  // 0E80
	uint64_t unk0E88;  // 0E88
	uint64_t unk0E90;  // 0E90
	uint64_t unk0E98;  // 0E98
	uint64_t unk0EA0;  // 0EA0
	uint64_t unk0EA8;  // 0EA8
	uint64_t unk0EB0;  // 0EB0
	uint64_t unk0EB8;  // 0EB8
	uint64_t unk0EC0;  // 0EC0
	uint64_t unk0EC8;  // 0EC8
	uint64_t unk0ED0;  // 0ED0
	uint64_t unk0ED8;  // 0ED8
	uint64_t unk0EE0;  // 0EE0
	uint64_t unk0EE8;  // 0EE8
	uint64_t unk0EF0;  // 0EF0
	uint64_t unk0EF8;  // 0EF8
	uint64_t unk0F00;  // 0F00
	uint64_t unk0F08;  // 0F08
	uint64_t unk0F10;  // 0F10
	uint64_t unk0F18;  // 0F18
	uint64_t unk0F20;  // 0F20
	uint64_t unk0F28;  // 0F28
	uint64_t unk0F30;  // 0F30
	uint64_t unk0F38;  // 0F38
	uint64_t unk0F40;  // 0F40
	uint64_t unk0F48;  // 0F48
	uint64_t unk0F50;  // 0F50
	uint64_t unk0F58;  // 0F58
	uint64_t unk0F60;  // 0F60
	uint64_t unk0F68;  // 0F68
	uint64_t unk0F70;  // 0F70
	uint64_t unk0F78;  // 0F78
	uint64_t unk0F80;  // 0F80
	uint64_t unk0F88;  // 0F88
	uint64_t unk0F90;  // 0F90
	uint64_t unk0F98;  // 0F98
	uint64_t unk0FA0;  // 0FA0
	uint64_t unk0FA8;  // 0FA8
	uint64_t unk0FB0;  // 0FB0
	uint64_t unk0FB8;  // 0FB8
	uint64_t unk0FC0;  // 0FC0
	uint64_t unk0FC8;  // 0FC8
	uint64_t unk0FD0;  // 0FD0
	uint64_t unk0FD8;  // 0FD8
	uint64_t unk0FE0;  // 0FE0
	uint64_t unk0FE8;  // 0FE8
	uint64_t unk0FF0;  // 0FF0
	uint64_t unk0FF8;  // 0FF8
	uint64_t unk1000;  // 1000
	uint64_t unk1008;  // 1008
	bool shuttingDown;  // 1010
};

extern GameState* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

void* TESForm_AddCompileIndex(uint32_t* a_formID, void* a_file);
TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);

class TESRegion : public TESForm
{
public:
	void TESRegion_InitItemImpl();
	void* TESForm_GetFile(int32_t a_index);
	void TESForm_SetInitialized(bool a_arg);

	bool IsDeleted() const { return ((flags >> 3) & 1) != 0; }
	bool IsFlag6() const { return ((flags >> 6) & 1) != 0; }

	TESRegionDataList* pDataList;  // 20
	uint64_t pPointLists;           // 28
	union {
		uint32_t worldSpaceID;
		TESWorldSpace* pWorldSpace;
	};                        // 30
};

void TESRegion::TESRegion_InitItemImpl()
{
	if (IsDeleted())
		return;
	uint32_t itempint = worldSpaceID;
	TESForm_AddCompileIndex(&itempint, TESForm_GetFile(-1));
	TESWorldSpace* resolved = dynamic_cast<TESWorldSpace*>(TESForm_GetFormByNumericID(itempint));
	if (resolved) {
		pWorldSpace = resolved;
		if (IsFlag6() && !BSTSingletonSDMBase_pinstanceS_TESDataHandler->shuttingDown)
			resolved->SetHasBorderRegion(true);
	}
	for (TESRegionDataList* node = pDataList; node && node->m_item; node = node->m_pkNext)
		node->m_item->OnFormInit(this);
	TESForm_SetInitialized(true);
}
}   // namespace ns_TESRegion_InitItemImpl

// @f4 0x14028b730  shared/regions/TESRegion.cpp:296
namespace ns_TESRegion_GetWeatherOfType {
extern "C" void* TESRegionDataWeather_RTTI_Type_Descriptor;
extern "C" void* TESRegionData_RTTI_Type_Descriptor;
extern "C" void* TESRegionDataList_Find(void* self, int type);
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flag);
extern "C" void* TESWeatherList_GetWeatherOfType(void* self, int value);

class TESRegionDataList;

extern "C" void* TESRegion_GetWeatherOfType(const TESRegion* self, unsigned int auiFlagNum)
{
    void* p = self->pDataList;
    if (p != nullptr) {
        void* obj = TESRegionDataList_Find(p, REGION_DATA_WEATHER_ID);
        void* result = RTDynamicCast(obj, nullptr, &TESRegionData_RTTI_Type_Descriptor, &TESRegionDataWeather_RTTI_Type_Descriptor, 0);
        if (result != nullptr) {
            return TESWeatherList_GetWeatherOfType(reinterpret_cast<uint8_t*>(result) + 0x10, auiFlagNum);
        }
    }
    return nullptr;
}
}   // namespace ns_TESRegion_GetWeatherOfType

// @f4 0x14028b790  shared/regions/TESRegion.cpp:310
namespace ns_TESRegion_SetCurrentWeather {
struct ListEntry {
    uint8_t unk00[0x10];
    uint8_t data[8];
};

struct EntryList;
ListEntry* TESRegionDataList_Find(EntryList* list, uint32_t type);
bool TESWeatherList_UsesWeather(void* data, void* candidate);
void* TESWeatherList_GetRandomWeather(void* data);

class TESWeather;
struct TESRegion {
    void TESRegion_SetCurrentWeather(TESWeather* candidate);

    uint8_t unk00[0x20];
    EntryList* pDataList;
    uint8_t unk28[0x10];
    void* pCurrentWeather;
};

// Selects the candidate when the type-3 entry accepts it, else that entry's default.
void TESRegion::TESRegion_SetCurrentWeather(TESWeather* apWeather) {
    if (pDataList) {
        ListEntry* entry = TESRegionDataList_Find(pDataList, REGION_DATA_WEATHER_ID);
        if (entry && TESWeatherList_UsesWeather(entry->data, apWeather)) {
            pCurrentWeather = apWeather;
            return;
        }
    }
    void* result = 0;
    if (pDataList) {
        ListEntry* entry = TESRegionDataList_Find(pDataList, REGION_DATA_WEATHER_ID);
        if (entry) {
            result = TESWeatherList_GetRandomWeather(entry->data);
        }
    }
    pCurrentWeather = result;
}
}   // namespace ns_TESRegion_SetCurrentWeather

// @f4 0x14028b810  shared/regions/TESRegion.cpp:267
namespace ns_TESRegion_SelectWeather {
struct Inner
{
    char pad00[0x10];
    char sub[1];            // 0x10
};

class TESRegionDataList;
struct TESRegion
{
    char pad00[0x20];
    TESRegionDataList* pDataList;            // 0x20

    void* TESRegion_SelectWeather();
};

Inner* TESRegionDataList_Find(void* child, uint32_t type);
void* TESWeatherList_GetRandomWeather(void* sub);

void* TESRegion::TESRegion_SelectWeather()
{
    if (pDataList)
    {
        Inner* inner = TESRegionDataList_Find(pDataList, REGION_DATA_WEATHER_ID);
        if (inner)
            return TESWeatherList_GetRandomWeather(inner->sub);
    }
    return 0;
}
}   // namespace ns_TESRegion_SelectWeather

// @f4 0x14028b850  shared/regions/TESRegion.cpp:281
namespace ns_TESRegion_UsesWeather {
class TESWeather;
extern "C" void* TESRegionDataList_Find(void* self, uint32_t type);
extern "C" bool TESWeatherList_UsesWeather(void* self, void* arg);

extern "C" bool TESRegion_UsesWeather(const TESRegion* self, void* apWeather)
{
    void* obj = self->pDataList;
    if (obj != nullptr) {
        void* result = TESRegionDataList_Find(obj, REGION_DATA_WEATHER_ID);
        if (result != nullptr) {
            return TESWeatherList_UsesWeather(reinterpret_cast<uint8_t*>(result) + 0x10, apWeather);
        }
    }
    return false;
}
}   // namespace ns_TESRegion_UsesWeather

// @f4 0x14028b8f0  shared/regions/TESRegion.cpp:337
namespace ns_TESRegion_GetRegionMaxX {
extern float real_ff7fffff;

float TESRegionPointList_GetMaxX(void* object);

struct Node
{
    void* unknown000;
    Node* unknown008;
};

struct TESRegion
{
    uint8_t unknown000[0x28];
    Node* pPointLists;
    float GetRegionMaxX();
};

float TESRegion::GetRegionMaxX()
{
    float best = real_ff7fffff;
    for (Node* node = pPointLists; node; node = node->unknown008) {
        void* entry = node->unknown000;
        if (!entry)
            break;
        float value = TESRegionPointList_GetMaxX(entry);
        if (value > best)
            best = value;
    }
    return best;
}
}   // namespace ns_TESRegion_GetRegionMaxX

// @f4 0x14028b9b0  shared/regions/TESRegion.cpp:377
namespace ns_TESRegion_GetRegionMaxY {
extern "C" float TESRegionPointList_GetMaxY(void* self);
extern "C" float real_ff7fffff;

struct Node {
    void* unk00;
    Node* next;
};

struct TESRegion {
    uint8_t unk00[0x28];
    Node* pPointLists;
};

extern "C" float TESRegion_GetRegionMaxY(TESRegion* self)
{
    Node* node = self->pPointLists;
    float best = real_ff7fffff;
    if (node != nullptr) {
        do {
            void* item = node->unk00;
            if (item == nullptr) {
                break;
            }
            float v = TESRegionPointList_GetMaxY(item);
            if (v > best) {
                best = v;
            }
            node = node->next;
        } while (node != nullptr);
    }
    return best;
}
}   // namespace ns_TESRegion_GetRegionMaxY

// @f4 0x14028ba10  shared/regions/TESRegion.cpp:430
namespace ns_TESRegion_Validate {
// Checks a region: false when it has no point lists or no data list, when its data list fails its check, or when a
// point list before the first empty entry fails its check.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESRegionDataList
{
public:
    bool Validate();
};

class TESRegionPointList
{
public:
    bool Validate(bool flag);
};

// Bethesda's singly linked list (layout after CommonLibF4 BSTList.h).
template <class T>
class BSSimpleList
{
public:
    struct node_type
    {
        T value;
        node_type* next;
    };

    node_type _listHead;
};

// src: RTTI (TESRegion); fields after CommonLibF4 TESForms.h.
class TESRegion
{
public:
    bool Validate();

    unsigned char unknown000[0x20];
    TESRegionDataList* dataList;
    BSSimpleList<TESRegionPointList*>* pointLists;
};

bool TESRegion::Validate()
{
    BSSimpleList<TESRegionPointList*>* lists = pointLists;
    if (!lists || !dataList || !dataList->Validate())
        return false;
    BSSimpleList<TESRegionPointList*>::node_type* node = &lists->_listHead;
    do
    {
        if (!node->value)
            break;
        if (!node->value->Validate(true))
            return false;
        node = node->next;
    } while (node);
    return true;
}
}   // namespace ns_TESRegion_Validate

// @f4 0x14028ba80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESRegion_lambda_ac933e09_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESRegion_lambda_ac933e09_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESRegion_lambda_ac933e09_operator_call

// @f4 0x14028bb00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESRegion_lambda_6395b959_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESRegion_lambda_6395b959_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESRegion_lambda_6395b959_operator_call

// @f4 0x14028bb90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRegion_lambda_13ffb26a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESRegion_lambda_13ffb26a_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESRegion_lambda_13ffb26a_operator_call

// @f4 0x14028bbb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRegion_lambda_13ffb26a_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESRegion_lambda_13ffb26a_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESRegion_lambda_13ffb26a_helper_func_cdecl

// @f4 0x14028bc40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRegion_lambda_14e14262_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESRegion_lambda_14e14262_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESRegion_lambda_14e14262_operator_call

// @f4 0x14028bc90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRegion_lambda_14e14262_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESRegion_lambda_14e14262_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESRegion_lambda_14e14262_helper_func_cdecl

// @f4 0x14028bd30  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESRegion_61_ctor {
class TESRegion;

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
ConcreteFormFactory<TESRegion, 61>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(61, this);
}
}   // namespace ns_ConcreteFormFactory_TESRegion_61_ctor

// @f4 0x14028bd60  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_TESRegionPointList_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_TESRegionPointList_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_TESRegionPointList_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_TESRegionPointList_dtor

// @f4 0x14028be00  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESRegion_61_dtor {

// src: RTTI
class IFormFactory
{
public:
    virtual ~IFormFactory();
};

void IFormFactory_UnregisterFormFactory(uint8_t formType);         // unregisters the factory for the form type
void IFormFactory_dtor(IFormFactory* factory);    // base class destructor

// src: RTTI
template <class Form, uint32_t FormType>
class ConcreteFormFactory : public IFormFactory
{
public:
    ConcreteFormFactory() {}
    virtual ~ConcreteFormFactory();

    void ConcreteFormFactory_TESRegion_61_dtor();
};

// Destructor: unregisters the factory, then runs the base destructor.
template <>
void ConcreteFormFactory<TESRegion, 0x3D>::ConcreteFormFactory_TESRegion_61_dtor()
{
    // A destructor first reinstalls its own vtable; the trivial constructor does exactly that.
    this->ConcreteFormFactory::ConcreteFormFactory();
    IFormFactory_UnregisterFormFactory(0x3D);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESRegion_61_dtor

// @f4 0x14028be30
namespace ns_BSSimpleList_TESRegionPointList_scalar_deleting_dtor {
// BSSimpleList_TESRegionPointList_scalar_deleting_dtor: the deleting
// destructor). Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class PooledObject
{
public:
    virtual PooledObject* BSSimpleList_TESRegionPointList_scalar_deleting_dtor(unsigned int a_flags);

    void BSSimpleList_TESRegionPointList_dtor();
};

PooledObject* PooledObject::BSSimpleList_TESRegionPointList_scalar_deleting_dtor(unsigned int a_flags)
{
    BSSimpleList_TESRegionPointList_dtor();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_TESRegionPointList_scalar_deleting_dtor

// @f4 0x14028be90
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESRegion_61_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESRegion;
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

ConcreteFormFactory<TESRegion, 61>* ConcreteFormFactory_TESRegion_61_scalar_deleting_dtor(ConcreteFormFactory<TESRegion, 61>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESRegion, 61>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESRegion_61_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14028bf00
namespace ns_TESRegion_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESRegion_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESRegion_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESRegion_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESRegion_scalar_deleting_dtor

// @f4 0x14028bf60
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESRegionDataList_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESRegionDataList_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESRegionDataList_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x14028bfc0
namespace ns_TESRegionPointList_scalar_deleting_dtor {
// TESRegionPointList_scalar_deleting_dtor: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class TESRegionPointList
{
public:
    virtual TESRegionPointList* TESRegionPointList_scalar_deleting_dtor(unsigned int a_flags);

    void TESRegionPointList_dtor();
};

TESRegionPointList* TESRegionPointList::TESRegionPointList_scalar_deleting_dtor(unsigned int a_flags)
{
    TESRegionPointList_dtor();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_TESRegionPointList_scalar_deleting_dtor

// @f4 0x14028c020  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_TESRegionPointList_AddTail {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode {
    explicit ListNode(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode* next;  // 08

    void BSSimpleList_TESRegionPointList_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_TESRegionPointList_AddTail(void* const& value, ListNode* (*apAllocateFn)(void* value, void* apArg), void* apArg)
{
    if (value == NULL)
    {
        return;
    }
    ListNode* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (apAllocateFn != NULL)
        {
            node->next = apAllocateFn(value, apArg);
            return;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ListNode), 0, false);
        node->next = memory ? new (memory) ListNode(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace ns_BSSimpleList_TESRegionPointList_AddTail

// @f4 0x14028c0f0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESRegion_61_Create {
struct Region;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
Region* TESRegion_ctor(void* memory);

Region* ConcreteFormFactory_TESRegion_61_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    return memory ? TESRegion_ctor(memory) : 0;
}
}   // namespace ns_ConcreteFormFactory_TESRegion_61_Create

// @f4 0x14028c150  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESRegion_61_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESRegion factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESRegionFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x3d);
}
}   // namespace ns_ConcreteFormFactory_TESRegion_61_GetFormID

// @f4 0x14028c160  shared/formcomponents/TESForm.h:215
class TESRegionFactory
{
public:
    virtual ~TESRegionFactory();
    virtual const char* ConcreteFormFactory_TESRegion_61_GetFormName() const;

private:
    const char* formName;
};

const char* TESRegionFactory::ConcreteFormFactory_TESRegion_61_GetFormName() const
{
    return formName;
}

// @f4 0x14028c170  bscore/BSSimpleList.inl:80
// Returns the object itself.
void* BSSimpleList_TESRegionData_GetItem(void* self) { return self; }

// @f4 0x14028c180  bscore/BSSimpleList.inl:80
// Returns the object itself.
void* BSSimpleList_TESRegionPointList_GetItem(void* self) { return self; }

// @f4 0x14028c190  bscore/BSSimpleList.inl:86
struct PointerField {
    void* unk00;   // 0x00
    void* value;   // 0x08
};

void* BSSimpleList_TESRegionData_GetNext(PointerField* self)
{
    return self->value;
}

// @f4 0x14028c1a0  bscore/BSSimpleList.inl:86
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_TESRegionPointList_GetNext(UnkObject* self) {
    return self->unk08;
}

// @f4 0x14028c1b0  shared/regions/TESRegionDataWeather.h:58
namespace ns_TESRegionDataWeather_GetRandomWeather {
struct TESRegionDataWeather;

struct TESRegionDataWeather
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    void GetRandomWeather();
};

void TESWeatherList_GetRandomWeather(void*);

void TESRegionDataWeather::GetRandomWeather()
{
    TESWeatherList_GetRandomWeather(&m10);
}
}   // namespace ns_TESRegionDataWeather_GetRandomWeather

// @f4 0x14028c1c0  shared/regions/TESRegion.h:78
namespace ns_TESRegion_GetRegionDataList {
class TESRegionDataList;
struct TESRegion {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    TESRegionDataList* pDataList;
    TESRegionDataList* GetRegionDataList();
};

TESRegionDataList* TESRegion::GetRegionDataList() {
    return pDataList;
}
}   // namespace ns_TESRegion_GetRegionDataList

// @f4 0x14028c1d0  shared/fileio/TESDataHandler.h:666
struct Obj {
    char m_pad_0x0[0x1018];
    void* m_value;
};

void* TESDataHandler_GetRegionDataManager(Obj* self) { return self->m_value; }

// @f4 0x14028c1e0  shared/regions/TESRegion.h:79
namespace ns_TESRegion_GetRegionPointLists {
struct TESRegion {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pDataList;
    void* pPointLists;
    void* GetRegionPointLists();
};

void* TESRegion::GetRegionPointLists() {
    return pPointLists;
}
}   // namespace ns_TESRegion_GetRegionPointLists

// @f4 0x14028c1f0  shared/regions/TESRegionDataWeather.h:67
namespace ns_TESRegionDataWeather_GetWeatherOfType {
struct TESRegionDataWeather;

struct TESRegionDataWeather
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    void GetWeatherOfType();
};

void TESWeatherList_GetWeatherOfType(void*);

void TESRegionDataWeather::GetWeatherOfType()
{
    TESWeatherList_GetWeatherOfType(&m10);
}
}   // namespace ns_TESRegionDataWeather_GetWeatherOfType

// @f4 0x14028c200  shared/regions/TESRegion.h:80
namespace ns_TESRegion_GetWorldSpace {
class TESWorldSpace;
struct TESRegion {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pDataList;
    uint64_t pPointLists;
    TESWorldSpace* pWorldSpace;
    TESWorldSpace* GetWorldSpace();
};

TESWorldSpace* TESRegion::GetWorldSpace() {
    return pWorldSpace;
}
}   // namespace ns_TESRegion_GetWorldSpace

// @f4 0x14028c210  bscore/BSSimpleList.inl:46

extern "C" bool BSSimpleList_TESRegionPointList_IsEmpty(TargetStruct* self)
{
    if (self->unk08 != 0 || self->unk00 != 0)
    {
        return false;
    }
    return true;
}

// @f4 0x14028c230  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_TESRegionPointList_Remove {
struct ListNode {
    void* item;
    ListNode* next;
};

void BSSimpleList_TESRegionPointList_dtor(ListNode* node);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

typedef void (*NodeCallback)(ListNode* node, void* context);

// Removes the first node holding the given item from a singly linked list whose head node is embedded.
void BSSimpleList_TESRegionPointList_Remove(ListNode* list, void** itemPointer, NodeCallback apDeallocateFn, void* apArg)
{
    void* item = *itemPointer;
    if (item == 0)
        return;
    ListNode* second = list->next;
    if (second == 0 && list->item == 0)
        return;
    ListNode* previous = list;
    ListNode* node = list;
    do {
        if (node->item == item)
            break;
        previous = node;
        node = node->next;
    } while (node);
    if (node == 0)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (apDeallocateFn) {
                apDeallocateFn(second, apArg);
                return;
            }
            BSSimpleList_TESRegionPointList_dtor(second);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
        } else {
            list->item = 0;
        }    } else {
        previous->next = node->next;
        node->next = 0;
        if (apDeallocateFn) {
            apDeallocateFn(node, apArg);
            return;
        }
        BSSimpleList_TESRegionPointList_dtor(node);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    }
}
}   // namespace ns_BSSimpleList_TESRegionPointList_Remove

// @f4 0x14028c360  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_TESRegionPointList_RemoveAll {

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* BSSimpleList_TESRegionPointList_scalar_deleting_dtor(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void BSSimpleList_TESRegionPointList_RemoveAll(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (apDeallocateFn != NULL)
            apDeallocateFn(list->head, apArg);
        else if (list->head != NULL)
            BSSimpleList_TESRegionPointList_scalar_deleting_dtor(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace ns_BSSimpleList_TESRegionPointList_RemoveAll

// @f4 0x14028c3f0  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_TESRegionPointList_RemoveHead {
extern "C" void BSSimpleList_TESRegionPointList_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Node {
    Node* next;
    Node* prev;
};

struct List {
    Node* head;
    Node* tail;
};

extern "C" void BSSimpleList_TESRegionPointList_RemoveHead(List* self, void (*apDeallocateFn)(void*, void*), void* apArg)
{
    Node* node = self->tail;
    if (node != nullptr) {
        self->tail = node->prev;
        self->head = node->next;
        node->prev = nullptr;
        if (apDeallocateFn != nullptr) {
            apDeallocateFn(node, apArg);
            return;
        }
        BSSimpleList_TESRegionPointList_dtor(node);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        return;
    }
    self->head = nullptr;
}
}   // namespace ns_BSSimpleList_TESRegionPointList_RemoveHead

// @f4 0x1429bf5f0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESRegion {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESRegion();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESRegion() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESRegion);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESRegion

// @f4 0x1429bf620  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESRegion(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429bf630  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESRegion;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESRegion(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESRegion);
}

// @f4 0x1429bf640  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESRegion {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESRegion;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESRegion(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESRegion);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESRegion

// @f4 0x1429bf650  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESRegion {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESRegion;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESRegion(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESRegion);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESRegion

// @f4 0x1429bf660  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESRegion {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESRegion;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESRegion(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESRegion);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESRegion

// @f4 0x1429bf670  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESRegion[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESRegion()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESRegion, 0);
}

// @f4 0x1429bf680  shared/regions/TESRegion.cpp:32
namespace ns_init_sRegionFactory {
extern unsigned char sRegionFactory[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sRegionFactory();

void init_sRegionFactory()
{
    IFormFactory_RegisterFormFactory(0x3d, sRegionFactory);
    atexit_atonexit(atexit_sRegionFactory);
}
}   // namespace ns_init_sRegionFactory

// @f4 0x142b61c40
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESRegion {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESRegion

// @f4 0x142b61ca0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESRegion {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESRegion()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESRegion

// @f4 0x142b61cb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESRegion {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESRegion()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESRegion

// @f4 0x142b61cc0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESRegion()
{
}

// @f4 0x142b61cd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESRegion {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESRegion()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESRegion
