// Functions of shared/tesforms/world/ExteriorCellLoader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <new>
#include <atomic>
#include "BSSimpleList.h"
#include <emmintrin.h>
#include "BSTArray.h"
#include "shared/AlwaysMatch.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/Member10_Object.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTableCounts.h"
#include "shared/OwnedObject.h"
#include "shared/RefCounted.h"
#include "shared/ScatterEntry.h"
#include "shared/QueuedFile.h"
#include "NiPointer.h"
#include "shared/IOTask.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "types/TESObjectCELL.h"
#include "types/NiNode.h"
#include "types/TESObjectLAND.h"
#include "enums/BSContainer.h"
#include "enums/IO_TASK_PRIORITY.h"
#include "types/Sky.h"

// @f4 0x140391250  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ExteriorCellLoader_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ExteriorCellLoader_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_ExteriorCellLoader_lambda_3917b636_operator_call

// @f4 0x1403912a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExteriorCellLoader_lambda_4b841932_operator_call {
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

bool ExteriorCellLoader_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_ExteriorCellLoader_lambda_4b841932_operator_call

// @f4 0x1403914a0  shared/tesforms/world/ExteriorCellLoader.cpp:97
namespace ns_CellLoaderTask_ctor_TESObjectCELL {
// addr: 0x1403914a0
// src: reasoned name (CellLoaderTask constructor, symbol map)

extern unsigned char CellLoaderTask_vftable[];
extern void IOTask_ctor(void* self, int aePriority, bool bCreate);
extern int BGSCombinedCellGeometryDB_RequestPreload(unsigned int aiFormID, int a2, int a3, void* apWorld, void* arTask, int aePriority);


struct IOTask {
    IOTask(int aePriority, bool bCreate)
    {
        IOTask_ctor(this, aePriority, bCreate);
        vftable = CellLoaderTask_vftable;
    }
    void* vftable;
    char pad_08[0x38];
};

struct CELL_LOAD_DATA {
    void* pWorld;
    TESObjectCELL* pCell;
    int iX;
    int iY;
    int uiState;
    bool bFull3D;
    bool bInterior;
    bool bPreload;
    char pad_1F;
    CELL_LOAD_DATA(void* w, TESObjectCELL* c, bool f)
        : pWorld(w), pCell(c), iX(0), iY(0), uiState(0), bFull3D(f), bInterior(true), bPreload(false)
    {
    }
};

struct LocalCellLoaderTask : public IOTask {
    CELL_LOAD_DATA CellData;
    void* pLoader;
    void* spAuxLoadTask;
    LocalCellLoaderTask(void* apLoader, TESObjectCELL* apInterior, bool abFull3D, int aePriority);
};

LocalCellLoaderTask::LocalCellLoaderTask(void* apLoader, TESObjectCELL* apInterior, bool abFull3D, int aePriority)
    : IOTask(aePriority, true), CellData(0, apInterior, abFull3D), pLoader(apLoader), spAuxLoadTask(0)
{
    BGSCombinedCellGeometryDB_RequestPreload(apInterior->iFormID, 0, 0, 0, &spAuxLoadTask, aePriority);
}
}   // namespace ns_CellLoaderTask_ctor_TESObjectCELL

// @f4 0x140391550  shared/tesforms/world/ExteriorCellLoader.cpp:103
namespace ns_CellLoaderTask_dtor {
extern "C" void* CellLoaderTask_vftable;
extern "C" void IOTask_dtor(void* self);

struct QueuedFile {
    virtual void Release(uint32_t flags);
    uint64_t unk08[5];
    uint32_t iRefCount;
};

struct CellLoaderTask {
    void* vtable;
    uint64_t unk08[12];
    QueuedFile* spAuxLoadTask_m_pObject;
};

extern "C" void CellLoaderTask_dtor(CellLoaderTask* self)
{
    self->vtable = &CellLoaderTask_vftable;
    QueuedFile* ref = self->spAuxLoadTask_m_pObject;
    if (ref != nullptr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&ref->iRefCount)) == 0) {
            ref->Release(1);
        }
    }
    IOTask_dtor(self);
}
}   // namespace ns_CellLoaderTask_dtor

// @f4 0x140391590  shared/tesforms/world/ExteriorCellLoader.cpp:129
namespace ns_CellLoaderTask_Run {
class TESObjectCELL
{
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t flags;

    void QueueReferences(bool abImmediately);
};

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3(float afX, float afY, float afZ)
        : x(afX), y(afY), z(afZ)
    {
    }
};

class Sky
{
public:
    uint64_t unk00;
    uint64_t spRoot_m_pObject;
    uint64_t spMoonsRoot_m_pObject;
    uint64_t spAuroraRoot_m_pObject;
    uint64_t hAurora3d_pEntry;
    uint64_t pExtLightingOverride;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pCurrentClimate;
    uint64_t pCurrentWeather;
    uint64_t pLastWeather;
    uint64_t pDefaultWeather;
    uint64_t pOverrideWeather;
    uint64_t pCurrentRegion;
    uint64_t pAtmosphere;
    uint64_t pStars;
    uint64_t pSun;
    uint64_t pClouds;
    uint64_t pMasser;
    uint64_t pSecunda;
    uint64_t pPrecip;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t pPrevImageSpace;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint32_t fCurrentWeatherPct;
    uint32_t fLastWindDirection;
    uint32_t fLastWindDirectionRange;
    uint32_t eMode;

    void Preload(TESObjectCELL* apCell, const NiPoint3& arLoc);
};

class TES
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pGridDistantA;
    uint64_t pGridCellA;
    uint64_t pObjRoot;
    uint64_t pLODLandRoot;
    uint64_t pObjLODWaterRoot;
    uint64_t pObjLight;
    uint64_t pObjFog;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t pInteriorCell;
    uint64_t pInteriorBuffer;
    uint64_t pExteriorBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pfnTACCallbackFunc;
    uint64_t pTACCallbackData;
    uint64_t pTACRegionFilter;
    Sky* pSky;

    void LoadCell(TESObjectCELL* apCell);
};

struct CELL_LOAD_DATA
{
    uint64_t pWorld;
    TESObjectCELL* pCell;
    int32_t iX;
    int32_t iY;
    int32_t eState;
    bool bLowPriority;
    bool bUseCellPtr;
};

class ExteriorCellLoader
{
public:
    static void LoadCellData(CELL_LOAD_DATA& arData);
    bool CellIsQueued(TESObjectCELL* apCell) const;
    bool CellIsQueued(short asX, short asY) const;
};




class CellLoaderTask : public IOTask
{
public:
    CELL_LOAD_DATA CellData;
    ExteriorCellLoader* pLoader;
    NiPointer<QueuedFile> spAuxLoadTask;

    // src: PC_PDB_2019 0x140391590
    virtual void Run();
};

extern TES* tes_2;
extern TES* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// src: PC_PDB_2019 0x140391590
void CellLoaderTask::Run()
{
    if (_InterlockedCompareExchange(reinterpret_cast<long*>(&CellData.eState), 1, 0) != 0)
    {
        return;
    }

    ExteriorCellLoader::LoadCellData(CellData);

    if (CellData.pCell)
    {
        CellData.pCell->QueueReferences(!CellData.bLowPriority);
        if ((CellData.pCell->flags & 1) == 0)
        {
            Sky* pSky = tes_2->pSky;
            if (pSky->eMode <= ::Sky::SM_INTERIOR)
            {
                NiPoint3 loc(static_cast<float>(CellData.iX), static_cast<float>(CellData.iY), 0.0f);
                pSky->Preload(CellData.pCell, loc);
            }
        }
    }

    bool bNotQueued;
    if (CellData.bUseCellPtr)
    {
        bNotQueued = !CellData.pCell || !pLoader->CellIsQueued(CellData.pCell);
    }
    else
    {
        bNotQueued = !pLoader->CellIsQueued(static_cast<short>(CellData.iX), static_cast<short>(CellData.iY));
    }

    if (bNotQueued)
    {
        TESObjectCELL* pCell = CellData.pCell;
        CellData.eState = 6;
        if (pCell)
        {
            BSTSingletonSDMBase_pinstanceS_TESDataHandler->LoadCell(pCell);
            CellData.pCell = 0;
        }
    }
    else
    {
        CellData.eState = 2;
    }
}
}   // namespace ns_CellLoaderTask_Run

// @f4 0x140391690  shared/tesforms/world/ExteriorCellLoader.cpp:182
extern "C" {
    extern void* pIOManager_2;
    extern void IOManager_AddPostProcessTask(void* rcx, void* rdx);
}

struct CellLoaderTask_Finish_Object
{
    uint8_t unk00[0x58];
    long state;
};

extern "C" void CellLoaderTask_Finish(CellLoaderTask_Finish_Object* self)
{
    long expected = 2;
    long desired = 3;
    if (_InterlockedCompareExchange(&self->state, desired, expected) == expected)
    {
        void* arg_rcx = pIOManager_2;
        void* arg_rdx = self;
        IOManager_AddPostProcessTask(arg_rcx, arg_rdx);
    }
}

// @f4 0x1403916c0  shared/tesforms/world/ExteriorCellLoader.cpp:191
namespace ns_CellLoaderTask_PostProcess {
// Global filter table used by the ownership check.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_ModelLoader;

// Global queue used by the reschedule path.  src: reasoned name
extern "C" void* pIOManager_2;

// Tells whether the object passes the filter.  src: reasoned name
bool ModelLoader_IsFileQueuedForCell(void* filter, void* object, uint8_t mode);

// Reschedules through the queue.  src: reasoned name
void IOManager_AddPostProcessTask(void* queue, void* task);

// Starts the next stage of the transfer.  src: reasoned name
void ExteriorCellLoader_RemoveCell_short(void* context, uint16_t first, uint16_t second);
void ExteriorCellLoader_RemoveCell_uint(void* context, uint32_t value);
void ExteriorCellLoader_AttachLoadedCell(void* context, void* object, uint8_t mode);

// Packed progress word: 56 low bits plus the stage byte at the top.  src: reasoned name
struct Progress {
    uint64_t low : 56;
    uint64_t stage : 8;
};

// Transfer state machine.  src: reasoned name
class TESObjectCELL;
class ExteriorCellLoader;
struct CellLoaderTask {
    char pad000[8];
    uint64_t iKey;      // +8
    char pad010[0x38];
    TESObjectCELL* CellData_pCell;         // +0x48
    uint16_t first50;       // +0x50
    char pad052[2];
    uint16_t second54;      // +0x54
    volatile long state58;  // +0x58
    uint8_t CellData_bFull3D;
    uint8_t CellData_bInterior;         // +0x5d
    uint8_t CellData_bPreload;         // +0x5e
    char pad05f;
    ExteriorCellLoader* pLoader;        // +0x60
};

// Advances or restarts the transfer.  src: reasoned name
void CellLoaderTask_PostProcess(CellLoaderTask* self)
{
    void* object = self->CellData_pCell;
    if (object) {
        uint32_t bits = *(uint32_t*)((char*)object + 0x10);
        bool flagged = ((bits >> 4) & 1) != 0;
        if (flagged) {
            if (ModelLoader_IsFileQueuedForCell(BSTSingletonSDMBase_pinstanceS_ModelLoader, object, 1)) {
                uint8_t stage = *(uint8_t*)((char*)self + 0xf);
                if (stage < 5) {
                    ++stage;
                    self->iKey = ((uint64_t)stage << 56) +
                                     (self->iKey & 0x00ffffffffffffffULL);
                }
                IOManager_AddPostProcessTask(pIOManager_2, self);
                return;
            }
        }
    }

    if (_InterlockedCompareExchange(&self->state58, 4, 3) != 3)
        return;

    void* target = self->CellData_pCell;
    if (self->CellData_bInterior != 0)
        ExteriorCellLoader_RemoveCell_uint(self->pLoader, *(uint32_t*)((char*)target + 0x14));
    else
        ExteriorCellLoader_RemoveCell_short(self->pLoader, self->first50, self->second54);

    if (target)
        ExteriorCellLoader_AttachLoadedCell(self->pLoader, target, self->CellData_bPreload);

    self->state58 = 5;
}
}   // namespace ns_CellLoaderTask_PostProcess

// @f4 0x1403917a0  shared/tesforms/world/ExteriorCellLoader.cpp:231
namespace ns_CellLoaderTask_Cancel {
struct CellLoaderTask;
struct TESObjectCELL;

struct CellLoaderTask
{
	char pad00[0x48];
	TESObjectCELL* CellData_pCell;
	unsigned short u50;
	char pad52[0x2];
	unsigned short u54;
	char pad56[0x7];
	unsigned char CellData_bInterior;
	char pad5e[0x2];
	unsigned __int64 pLoader;
};

struct TESObjectCELL
{
	char pad00[0x10];
	unsigned int iFormFlags;
	unsigned int iFormID;
	char pad18[0x30];
	unsigned __int64 spExtraList;
};

extern unsigned __int64 tes_2;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void ExteriorCellLoader_RemoveCell_uint(unsigned __int64, unsigned int);
void ExtraDataList_RemoveExtra_uchar(unsigned __int64, unsigned char);
void ExteriorCellLoader_RemoveCell_short(unsigned __int64, unsigned int, unsigned int);
unsigned char TES_IsCellLoaded(unsigned __int64, TESObjectCELL*, unsigned int);
void TESDataHandler_UnloadCell_TESObjectCELL(unsigned __int64, TESObjectCELL*);

void CellLoaderTask_Cancel(CellLoaderTask* apThis)
{
	TESObjectCELL* p482 = apThis->CellData_pCell;
	if (apThis->CellData_bInterior)
	{
	if (!p482)
	{
	return;
	}
	ExteriorCellLoader_RemoveCell_uint(apThis->pLoader, p482->iFormID);
	if (((unsigned char)(p482->iFormFlags >> 4) & 1))
	{
	ExtraDataList_RemoveExtra_uchar(p482->spExtraList, 0x7f);
	}
	}
	else
	{
	ExteriorCellLoader_RemoveCell_short(apThis->pLoader, apThis->u50, apThis->u54);
	}
	if (p482)
	{
	unsigned char cellLoaded = TES_IsCellLoaded(tes_2, p482, 0);
	if ((unsigned char)cellLoaded)
	{
	TESDataHandler_UnloadCell_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_TESDataHandler, p482);
	return;
	}
	}
}
}   // namespace ns_CellLoaderTask_Cancel

// @f4 0x140391830  shared/tesforms/world/ExteriorCellLoader.cpp:254
namespace ns_CellLoaderTask_GetDescription {
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" const char str_CellLoaderTask_for_interior_cell_s_08X[];
extern "C" const char str_CellLoaderTask_for_interior_cell_NONE_ca[];
extern "C" const char str_CellLoaderTask_for_cell_i_i[];

struct CellLoaderTask {
    uint8_t unk00[0x48];
    TESObjectCELL* CellData_pCell;
    int32_t CellData_iX;
    int32_t CellData_iY;
    uint8_t unk58[5];
    uint8_t CellData_bInterior;
};

struct Sub {
    uint8_t unk00[0x14];
    int32_t unk14;
};

extern "C" bool CellLoaderTask_GetDescription(const CellLoaderTask* self, char* apDescription, uint32_t aiBufferSize)
{
    if (self->CellData_bInterior != 0) {
        void* p = self->CellData_pCell;
        if (p != nullptr) {
            int32_t ebx = reinterpret_cast<Sub*>(p)->unk14;
            const char* name = reinterpret_cast<TESObjectCELL*>(p)->GetFormEditorID();
            BSsprintf_char_uint64(apDescription, aiBufferSize, str_CellLoaderTask_for_interior_cell_s_08X, name, ebx);
            return true;
        }
        BSsprintf_char_uint64(apDescription, aiBufferSize, str_CellLoaderTask_for_interior_cell_NONE_ca);
        return true;
    }
    BSsprintf_char_uint64(apDescription, aiBufferSize, str_CellLoaderTask_for_cell_i_i, self->CellData_iX, self->CellData_iY);
    return true;
}
}   // namespace ns_CellLoaderTask_GetDescription

// @f4 0x1403918e0  shared/tesforms/world/ExteriorCellLoader.cpp:107
namespace ns_CellLoaderTask_GenerateKey {
extern "C" long volatile IOTask_iStaticCounter;
extern "C" long volatile IOTask_iStaticOffset;

enum BS_TASK_STATE : int;

class IOTask {
public:
    virtual void GenerateKey();

protected:
    union {
        uint64_t iKey;
        struct {
            uint16_t sequence;
            uint16_t serialLow;
            uint16_t serialHigh;
            uint8_t type;
            uint8_t priority;
        } keyFields;
    };
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

class CellLoaderTask : public IOTask {
public:
    void GenerateKey() override;
};

// src: PC_PDB_2019 0x1403918e0
void CellLoaderTask::GenerateKey()
{
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = keyFields.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    iKey = (int64_t(serial) << 16) + (uint64_t(priority) << 56) + static_cast<unsigned short>(sequence);
}
}   // namespace ns_CellLoaderTask_GenerateKey

// @f4 0x140391920  shared/tesforms/world/ExteriorCellLoader.cpp:112
struct CellLoaderTask_GetKey_Data
{
    uint8_t  unk00[0x14];
    uint32_t id; // 0x14
};

// Reasoned: the id: from the data (0x48) when linked (0x5d), else packed from 0x50/0x54.
struct CellLoaderTask_GetKey_Object
{
    uint32_t CellLoaderTask_GetKey() const;

    uint8_t             unk00[0x48];
    CellLoaderTask_GetKey_Data* data;  // 0x48
    uint32_t            high;  // 0x50
    uint16_t            low;   // 0x54
    uint8_t             unk56[7];
    bool                linked; // 0x5d
};

uint32_t CellLoaderTask_GetKey_Object::CellLoaderTask_GetKey() const
{
    if (linked)
        return data ? data->id : 0;
    return (high << 16) | low;
}

// @f4 0x140391950  shared/tesforms/world/ExteriorCellLoader.cpp:276
// Reasoned: moves the state from 0 to 6; true when it was 0.
struct CellLoaderTask_GetCanCancel_Task
{
    bool CellLoaderTask_GetCanCancel();

    uint8_t       unk00[0x58];
    volatile long state; // 0x58
};

bool CellLoaderTask_GetCanCancel_Task::CellLoaderTask_GetCanCancel()
{
    return _InterlockedCompareExchange(&state, 6, 0) == 0;
}

// @f4 0x140391970  shared/tesforms/world/ExteriorCellLoader.cpp:291
// Reasoned: moves the state from 2 to 3; true when the state was 2 or 3.
struct CellLoaderTask_GetCanAttach_Task
{
    bool CellLoaderTask_GetCanAttach();

    uint8_t       unk00[0x58];
    volatile long state; // 0x58
};

bool CellLoaderTask_GetCanAttach_Task::CellLoaderTask_GetCanAttach()
{
    uint32_t previous = _InterlockedCompareExchange(&state, 3, 2);
    return previous - 2 <= 1;
}

// @f4 0x140391990  shared/tesforms/world/ExteriorCellLoader.cpp:224
extern "C" {
    extern void* pIOManager_2;
    extern void IOManager_TryCancelTask(void* rcx, void* rdx, uint32_t r8);
}

struct CellLoaderTask_CancelAuxLoad_Object
{
    uint8_t unk00[0x68];
    void* unk68;
};

extern "C" void CellLoaderTask_CancelAuxLoad(CellLoaderTask_CancelAuxLoad_Object* rcx)
{
    void* rdx = rcx->unk68;

    if (rdx != nullptr)
    {
        void* rcx_param = pIOManager_2;
        IOManager_TryCancelTask(rcx_param, rdx, 0);
    }
}

// @f4 0x1403919b0  shared/tesforms/world/ExteriorCellLoader.cpp:304
namespace ns_ExteriorCellLoader_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char BSTScatterTableKernel_deadbeef_CellLoaderTask;
void MemoryManager_UpdateInitState(void *manager, int *state) throw();
struct LockWord { volatile uint64_t word; };
LockWord *BSReadWriteLock_ctor(void *self) throw();


struct Entry {
  char data[0x10];
  Entry *next;
};

struct ExteriorCellLoader {
  char lock[0x14];
  uint32_t QueuedCellMap_uiSize;
  uint32_t QueuedCellMap_uiFree;
  uint32_t QueuedCellMap_uiLastFree;
  void *QueuedCellMap_pTerminator;
  char pad[0x8];
  Entry *QueuedCellMap_pTable;
  ExteriorCellLoader *ExteriorCellLoader_ctor();
};

ExteriorCellLoader *ExteriorCellLoader::ExteriorCellLoader_ctor() {
  LockWord *r = BSReadWriteLock_ctor(this);
  uint32_t n = 1;
  (void)r->word;
  uint32_t c = 31;
  do {
    if (c-- == 0)
      break;
    n += n;
  } while (n < 32);
  QueuedCellMap_uiSize = n;
  QueuedCellMap_uiFree = n;
  QueuedCellMap_pTerminator = &BSTScatterTableKernel_deadbeef_CellLoaderTask;
  QueuedCellMap_uiLastFree = n;
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  QueuedCellMap_pTable = (Entry *)((MemoryManager *)&MemoryManager_Instance_cbuffer)->Allocate((size_t)n * 24, 0, false);
  if (QueuedCellMap_pTable && QueuedCellMap_uiSize) {
    Entry *e = QueuedCellMap_pTable;
    uint32_t c = QueuedCellMap_uiSize;
    do {
      e->next = 0;
      ++e;
      --c;
    } while (c);
  }
  return this;
}
}   // namespace ns_ExteriorCellLoader_ctor

// @f4 0x140391a60  shared/tesforms/world/ExteriorCellLoader.cpp:310
namespace ns_ExteriorCellLoader_dtor {
struct ExteriorCellLoader;

struct ExteriorCellLoader
{
	char pad00[0x10];
	Member10_Object k10;
};

void ExteriorCellLoader_ClearData();
void BSTScatterTableBase_dtor_CellLoaderTask(void*);

void ExteriorCellLoader_dtor(ExteriorCellLoader* apThis)
{
	ExteriorCellLoader_ClearData();
	BSTScatterTableBase_dtor_CellLoaderTask(&apThis->k10);
}
}   // namespace ns_ExteriorCellLoader_dtor

// @f4 0x140391a90  shared/tesforms/world/ExteriorCellLoader.cpp:316
namespace ns_ExteriorCellLoader_Initialize {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* pExteriorCellLoader;

void* ExteriorCellLoader_ctor(void*);
void* MemoryManager_Allocate(void*, uint32_t, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void ExteriorCellLoader_Initialize()
{
    if (pExteriorCellLoader == 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 56, 0, 0);
        if (result != 0) {
            pExteriorCellLoader = ExteriorCellLoader_ctor(result);
            return;
        }
        pExteriorCellLoader = 0;
    }
}
}   // namespace ns_ExteriorCellLoader_Initialize

// @f4 0x140391b00  shared/tesforms/world/ExteriorCellLoader.cpp:323
namespace ns_ExteriorCellLoader_Release {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Singleton manager with a container at 0x10.
struct ManagerSingleton
{
    uint8_t headerData[0x10];
    uint8_t container[0x30];  // 0x10
};

extern ManagerSingleton* pExteriorCellLoader;

void ExteriorCellLoader_ClearData(ManagerSingleton* manager);
void BSTScatterTableBase_dtor_CellLoaderTask(void* container);

// Destroys the singleton instance, if any, and clears the pointer.
void ExteriorCellLoader_Release()
{
    ManagerSingleton* manager = pExteriorCellLoader;
    if (manager)
    {
        ExteriorCellLoader_ClearData(manager);
        BSTScatterTableBase_dtor_CellLoaderTask(manager->container);
        GameHeapFree(manager);
        pExteriorCellLoader = 0;
    }
}
}   // namespace ns_ExteriorCellLoader_Release

// @f4 0x140391b70  shared/tesforms/world/ExteriorCellLoader.cpp:371
namespace ns_ExteriorCellLoader_CellIsQueued_short {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern "C" void BSReadWriteLock_LockForRead(void* lock);
extern "C" void BSReadWriteLock_UnlockRead(void* lock);

struct QueuedCellEntry {
    uint32_t key;
    uint8_t pad04[0xc];
    QueuedCellEntry* next;
};

struct QueuedCellMap {
    uint8_t pad0[0xc];
    uint32_t capacity;
    uint8_t pad10[0x8];
    QueuedCellEntry* sentinel;
    uint8_t pad20[0x8];
    QueuedCellEntry* entries;

    QueuedCellEntry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        QueuedCellEntry* result = 0;
        if (entries) {
            QueuedCellEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

struct ExteriorCellLoader {
    uint8_t MapLock[8];
    QueuedCellMap QueuedCellMap;
    uint8_t pad38[0x18];

    bool CellIsQueued(short aiCellX, short aiCellY) const;
};

// src: PC_PDB_2019 0x140391b70
bool ExteriorCellLoader::CellIsQueued(short aiCellX, short aiCellY) const
{
    ExteriorCellLoader* loader = (ExteriorCellLoader*)this;
    uint32_t key = ((uint32_t)(int32_t)aiCellX << 0x10) | (uint32_t)(uint16_t)aiCellY;
    BSReadWriteLock_LockForRead(loader);
    QueuedCellEntry* entry = loader->QueuedCellMap.find(key);
    bool result = entry != 0;
    if (loader)
        BSReadWriteLock_UnlockRead(loader);
    return result;
}
}   // namespace ns_ExteriorCellLoader_CellIsQueued_short

// @f4 0x140392250  shared/tesforms/world/ExteriorCellLoader.cpp:570
extern void ExteriorCellLoader_QueueCellLoad(void *owner, uint32_t mode, void *object,
    uint16_t kind, uint16_t subtype, uint8_t options, uint32_t extra,
    bool immediate);
// src: reasoned forwarding with the default mode, extra value and delivery option.
void DispatchDefaultObjectRequest(void *owner, void *object, uint16_t kind,
                                  uint16_t subtype, uint8_t options) {
  ExteriorCellLoader_QueueCellLoad(owner, 0, object, kind, subtype, options, IO_TASK_PRIORITY_CRITICAL, false);
}

// @f4 0x140392290  shared/tesforms/world/ExteriorCellLoader.cpp:575
void ExteriorCellLoader_ClearData();

void ExteriorCellLoader_CancelAllCellLoads(void)
{
    ExteriorCellLoader_ClearData();
    return;
}

// @f4 0x140392ed0  shared/tesforms/world/ExteriorCellLoader.cpp:601
// addr: 0x140392ed0
// src: reasoned

struct Task
{
    void** vtbl;
    char pad08[0x28];
    volatile long refCount;
    char pad34[0x24];
    long state;
};

struct Functor
{
    Task** out;
};

struct Map { char pad[0x20]; void* table; };
struct ExteriorCellLoader
{
    char lock[0x10];
    char map[0x20];
    void* table;
    void TryCancelInterior(unsigned int key);
};

void BSReadWriteLock_LockForWrite(void* lock);
void BSReadWriteLock_UnlockWrite(void* lock);
void BSCRC32_GenerateCRC_2(unsigned int& out, unsigned int key, unsigned int extra);
void BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_CellLoaderTask_AlwaysMatchExtractValueFunctor(void* map, void* table, unsigned int hash, const unsigned int& key, Functor& f);

void ExteriorCellLoader::TryCancelInterior(unsigned int key)
{
    unsigned int k = key;
    Map* m = (Map*)map;
    BSReadWriteLock_LockForWrite(this);
    unsigned int crc;
    Task* task = 0;
    BSCRC32_GenerateCRC_2(crc, k, 0);
    Functor f = { &task };
    BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_CellLoaderTask_AlwaysMatchExtractValueFunctor(m, m->table, crc, key, f);
    if (task)
    {
        _InterlockedCompareExchange(&task->state, 6, 0);
        Task* t = task;
        if (t && _InterlockedDecrement(&t->refCount) == 0)
            ((void (*)(Task*, int))t->vtbl[0])(t, 1);
    }
    if (this) BSReadWriteLock_UnlockWrite(this);
}

// @f4 0x140392f80  shared/tesforms/world/ExteriorCellLoader.cpp:611
struct Obj {
    char m_pad_0x0[0x14];
    int m_a;
    int m_b;
};
int ExteriorCellLoader_QueuedCellCount(Obj* self) { return self->m_a - self->m_b; }

// @f4 0x140392f90  shared/tesforms/world/ExteriorCellLoader.cpp:618
namespace ns_ExteriorCellLoader_FinishLoadingAllQueuedCells {
extern "C" void* pIOManager_2;
extern "C" void  IOManager_LoadQueuedPriority(void* a, uint32_t b);

// src: reasoned name
struct ExteriorCellLoader
{
    uint8_t  m_auGap00[0x14];
    uint32_t QueuedCellMap_uiSize;  // 0x14
    uint32_t QueuedCellMap_uiFree;  // 0x18
    void FinishLoadingAllQueuedCells();
};

// src: reasoned name — drains the queue until the two indices meet.
void ExteriorCellLoader::FinishLoadingAllQueuedCells()
{
    while ((QueuedCellMap_uiSize - QueuedCellMap_uiFree) != 0)
        IOManager_LoadQueuedPriority(pIOManager_2, IO_TASK_PRIORITY_CRITICAL);
}
}   // namespace ns_ExteriorCellLoader_FinishLoadingAllQueuedCells

// @f4 0x140392fd0  shared/tesforms/world/ExteriorCellLoader.cpp:629
namespace ns_ExteriorCellLoader_LoadCellData {
// src: PC_PDB_2019 0x140392fd0

class TESWorldSpace;
class TESObjectCELL;
class TESDataHandler;
class BGSAutoWater;


struct CELL_LOAD_DATA
{
    TESWorldSpace* pWorld;      // 0x00
    TESObjectCELL* pCell;       // 0x08
    int iX;                     // 0x10
    int iY;                     // 0x14
    unsigned int uiState;       // 0x18
    bool bFull3D;               // 0x1c
    bool bInterior;             // 0x1d
    bool bPreload;              // 0x1e
};

struct LandBorderSettings
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    unsigned int unk70;
    unsigned int unk74;
    unsigned int unk78;
    unsigned int unk7c;
    unsigned int unk80;
    unsigned int unk84;
    unsigned int unk88;
    unsigned int unk8c;
    unsigned int unk90;
    unsigned int unk94;
    unsigned int unk98;
    unsigned int unk9c;
    unsigned int unkA0;
    unsigned int unkA4;
    unsigned int unkA8;
    unsigned int unkAC;
    unsigned int unkB0;
    unsigned int unkB4;
    unsigned int unkB8;
    unsigned int unkBC;
    unsigned char unkC0;
    bool bLandBorder;           // 0xc1
};

struct CellFlags40
{
    unsigned short bInterior : 1;
    unsigned short bWater : 1;
    unsigned short rest : 14;
};

class TESObjectCELL
{
public:
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int GrassCreateLock_OwningThread;
    unsigned int GrassCreateLock_uiLockCount;
    unsigned int GrassTaskLock_OwningThread;
    unsigned int GrassTaskLock_uiLockCount;
    CellFlags40 flags;          // 0x40
    unsigned char unk42;
    unsigned char unk43;
    unsigned char cCellState;
    unsigned char uc45;         // 0x45

    bool LoadAllTempData();
    NiNode* Load3D();
    TESObjectLAND* GetLand();
    float GetExteriorWaterHeight();
};


class TESWorldSpace
{
public:
    TESObjectCELL* LoadCell(int aiX, int aiY);
};

class TESDataHandler
{
public:
    TESObjectCELL* NewCell(const char* apName, int aiX, int aiY, TESWorldSpace* apWorld);
};

class BGSAutoWater
{
public:
    void GeneratePlaceableWaterForCell(TESObjectCELL* apCell);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern BGSAutoWater* BSTSingletonSDMBase_pinstanceS_BGSAutoWater;
extern bool TESWaterSystem_bUseWater_uValue_str;
extern LandBorderSettings* tes_2;

class ExteriorCellLoader
{
public:
    static void LoadCellData(CELL_LOAD_DATA& arCellData);
};

// src: PC_PDB_2019 0x140392fd0
void ExteriorCellLoader::LoadCellData(CELL_LOAD_DATA& arCellData)
{
    if (arCellData.bInterior)
    {
        arCellData.pCell->LoadAllTempData();
    }
    else if (!arCellData.pCell)
    {
        arCellData.pCell = arCellData.pWorld->LoadCell(arCellData.iX, arCellData.iY);
    }

    if (!arCellData.pCell)
    {
        arCellData.pCell = BSTSingletonSDMBase_pinstanceS_TESDataHandler->NewCell(0, arCellData.iX, arCellData.iY, arCellData.pWorld);
    }

    if (!arCellData.pCell)
        return;

    arCellData.pCell->Load3D();

    if (arCellData.bInterior)
        return;

    TESObjectLAND* pLand = arCellData.pCell->GetLand();
    if (pLand)
    {
        pLand->LoadVertices(true, true);
        pLand->DrawLandBorder(tes_2->bLandBorder, 0);
    }

    if (arCellData.pCell->uc45)
        return;

    NiPoint2 extents = arCellData.pCell->GetLand()->GetMinMaxLandHeight();
    float fWaterHeight = arCellData.pCell->GetExteriorWaterHeight();
    TESObjectCELL* pCell = arCellData.pCell;
    bool bWater = fWaterHeight > extents.x;
    if (bWater)
        pCell->flags.bWater = 1;
    if (!bWater)
        pCell->flags.bWater = 0;

    bool bHasWater = arCellData.pCell->flags.bWater;
    if (TESWaterSystem_bUseWater_uValue_str && bHasWater && !arCellData.pCell->uc45)
    {
        BSTSingletonSDMBase_pinstanceS_BGSAutoWater->GeneratePlaceableWaterForCell(arCellData.pCell);
    }

    arCellData.pCell->uc45 = 1;
}
}   // namespace ns_ExteriorCellLoader_LoadCellData

// @f4 0x140393110  shared/tesforms/world/ExteriorCellLoader.cpp:689
namespace ns_ExteriorCellLoader_AttachLoadedCell {
class ExteriorCellLoader;



class TESObjectCELL {
public:
    NiNode* Get3D() const;

    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint32_t flags;
};

struct GridCell {
    TESObjectCELL* pCell;
};

class TES {
protected:
    friend class ExteriorCellLoader;

    void AddToPreloadedExtCellBuffer(TESObjectCELL& cell);
    void AddToBuffer(TESObjectCELL* cell);

public:
    GridCell* GetGridCellForCell(TESObjectCELL* cell);
};

struct CellAttachMap {
    uint64_t unk00;
    uint64_t kernel;
};

struct CellAttachLoader {
    BSReadWriteLock MapLock;
    CellAttachMap QueuedCells;
};

struct CellAttachState {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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

    CellAttachLoader Loader;
};

struct CellAttachFunctor {
    TESObjectCELL*& pCell;
};

class ExteriorCellLoader {
public:
    void AttachLoadedCell(TESObjectCELL* apCell, bool abPreload);
};

extern TES* tes_2;
extern CellAttachState* pLoadedReferenceCollection;
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_67051cf4(void* pTable, CellAttachFunctor** ppFunctor);

// src: PC_PDB_2019 0x140393110
void ExteriorCellLoader::AttachLoadedCell(TESObjectCELL* apCell, bool abPreload)
{
    if (!apCell)
        return;

    if (!apCell->Get3D())
        return;

    if (abPreload)
        tes_2->AddToPreloadedExtCellBuffer(*apCell);
    else
        tes_2->AddToBuffer(apCell);

    GridCell* pGridCell = tes_2->GetGridCellForCell(apCell);
    if (pGridCell && !pGridCell->pCell)
        pGridCell->pCell = apCell;

    const bool bAttach = ((apCell->flags >> 4) & 1) != 0;
    if (bAttach) {
        CellAttachState* pState = pLoadedReferenceCollection;
        CellAttachLoader* pLoader = &pState->Loader;
        CellAttachFunctor functor = { apCell };
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(pLoader->MapLock);
        CellAttachFunctor* pFunctor = &functor;
        BSTScatterTableBase_ForEachImpl_lambda_67051cf4(&pLoader->QueuedCells.kernel, &pFunctor);
    }
}
}   // namespace ns_ExteriorCellLoader_AttachLoadedCell

// @f4 0x1403931e0  shared/tesforms/world/ExteriorCellLoader.cpp:730
namespace ns_ExteriorCellLoader_QQueuedCells {

extern "C" void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoReadLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
    BSAutoReadLock& operator=(const BSAutoReadLock& rhs) {
        if (lock != rhs.lock) {
            BSReadWriteLock* old = lock;
            lock = rhs.lock;
            if (old) {
                BSReadWriteLock_UnlockRead(old);
            }
        }
        return *this;
    }
};

struct ExteriorCellLoader {
    BSReadWriteLock MapLock;
    uint8_t QueuedCellMap[0x30];
};

// src: PC_PDB_2019 0x1403931e0
const void* LocalFn(ExteriorCellLoader* self, BSAutoReadLock& arLockAcqire) {
    BSAutoReadLock tmp(&self->MapLock);
    BSReadWriteLock* old = arLockAcqire.lock;
    if (tmp.lock != old) {
        tmp.lock = old;
        arLockAcqire.lock = &self->MapLock;
    }
    return &self->QueuedCellMap;
}
}   // namespace ns_ExteriorCellLoader_QQueuedCells

// @f4 0x140393240  shared/tesforms/world/ExteriorCellLoader.cpp:337
namespace ns_ExteriorCellLoader_ClearData {
struct CellLoaderTask
{
    virtual void Destroy(uint32_t deallocate);

    uint64_t requestState[5];
    long references;

    void Release()
    {
        long count0 = _InterlockedDecrement(&references);
        if (count0 == 0)
        {
            Destroy(1);
        }
    }
};

extern void IOManager_CancelTask(void* manager, CellLoaderTask* task, void* callback);

extern void* pIOManager_2;

struct CellLoaderEntry;

struct CellLoaderValue
{
    CellLoaderTask* task;
    CellLoaderEntry* next;
};

struct CellLoaderEntry
{
    uint64_t key;
    CellLoaderValue value;
};

extern CellLoaderEntry BSTScatterTableKernel_deadbeef_CellLoaderTask;

template<class T>
T Replace(T& field, T replacement)
{
    T old = field;
    field = replacement;
    return old;
}

struct CellLoaderTable
{
    uint32_t count;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchStart;
    CellLoaderEntry* sentinel;
    void* allocator;
    CellLoaderEntry* entries;

    void TakeFrom(CellLoaderTable* source, CellLoaderEntry* emptySentinel)
    {
        capacity = Replace(source->capacity, uint32_t(0));
        freeCount = Replace(source->freeCount, uint32_t(0));
        freeSearchStart = Replace(source->freeSearchStart, uint32_t(0));
        sentinel = Replace(source->sentinel, emptySentinel);
        entries = Replace(source->entries, static_cast<CellLoaderEntry*>(0));
    }
};

struct CellLoaderHash
{
    uint64_t hashPolicy;
};

struct CellLoaderMap : CellLoaderHash, CellLoaderTable
{
};


extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
extern "C" void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);
struct CellLoaderVisitor {};
extern "C" void BSTScatterTableBase_ConditionalRemoveImpl_CellLoaderTask(CellLoaderTable* table, CellLoaderVisitor* visitor);
extern "C" void BSTScatterTableBase_dtor_CellLoaderTask(CellLoaderTable* table);

struct ExteriorCellLoader
{
    BSReadWriteLock MapLock;
    CellLoaderMap QueuedCellMap;

    void ClearData();
};

inline CellLoaderTable* GetTable(CellLoaderMap* map)
{
    if (map)
    {
        return map;
    }
    return 0;
}

// src: PC_PDB_2019 0x140393240
void ExteriorCellLoader::ClearData()
{
    CellLoaderMap localmap;
    BSReadWriteLock* lock = &this->MapLock;
    BSReadWriteLock_LockForWrite(lock);
    CellLoaderTable* table = GetTable(&this->QueuedCellMap);
    localmap.TakeFrom(table, &BSTScatterTableKernel_deadbeef_CellLoaderTask);
    if (lock)
    {
        BSReadWriteLock_UnlockWrite(lock);
    }

    CellLoaderVisitor visitor;
    BSTScatterTableBase_ConditionalRemoveImpl_CellLoaderTask(&localmap, &visitor);
    CellLoaderEntry* entry = localmap.entries;
    if (entry)
    {
        uint32_t remaining = localmap.capacity;
        while (remaining)
        {
            --remaining;
            CellLoaderValue& value = entry->value;
            if (value.next)
            {
                IOManager_CancelTask(pIOManager_2, value.task, 0);
                CellLoaderTask* task = value.task;
                value.next = 0;
                if (task)
                {
                    task->Release();
                }
            }
            ++entry;
        }
    }
    else
    {
        localmap.capacity = 0;
    }
    localmap.freeCount = localmap.capacity;
    localmap.freeSearchStart = localmap.capacity;

    BSTScatterTableBase_dtor_CellLoaderTask(&localmap);
}
}   // namespace ns_ExteriorCellLoader_ClearData

// @f4 0x140393360  shared/tesforms/world/ExteriorCellLoader.cpp:351
namespace ns_ExteriorCellLoader_lambda_8599f87e_operator_call {
extern "C" void* pIOManager_2;
extern "C" bool IOManager_TryCancelTask(void* self, void* ptr, int flag);

extern "C" int ExteriorCellLoader_lambda_8599f87e_operator_call(void* self, void* parameter0, void** arspTask, bool* arbRemove)
{
    void* v = *arspTask;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(v) + 0x68);
    if (p != nullptr) {
        IOManager_TryCancelTask(pIOManager_2, p, 0);
    }
    bool r = IOManager_TryCancelTask(pIOManager_2, *arspTask, 0);
    *arbRemove = r;
    return BSContainer::Continue;
}
}   // namespace ns_ExteriorCellLoader_lambda_8599f87e_operator_call

// @f4 0x1403933c0  shared/tesforms/world/ExteriorCellLoader.cpp:356
namespace ns_ExteriorCellLoader_lambda_8599f87e_helper_func_cdecl {
extern void *pIOManager_2;
extern bool IOManager_TryCancelTask(void *manager, void *task, bool wait);
// src: reasoned — processes a task dependency and records the task's completion
// result.
uint32_t RecordTaskCompletion(void *context, void **arspTask, bool *arbRemove) {
  (void)context;
  void *dependency =
      *reinterpret_cast<void **>(static_cast<uint8_t *>(*arspTask) + 0x68);
  if (dependency)
    IOManager_TryCancelTask(pIOManager_2, dependency, false);
  *arbRemove = IOManager_TryCancelTask(pIOManager_2, *arspTask, false);
  return BSContainer::Continue;
}
}   // namespace ns_ExteriorCellLoader_lambda_8599f87e_helper_func_cdecl

// @f4 0x140393430  shared/tesforms/world/ExteriorCellLoader.cpp:359
namespace ns_ExteriorCellLoader_lambda_390961f0_operator_call {
struct Arg2;

struct Arg2
{
	unsigned __int64 u0;
};

extern unsigned __int64 pIOManager_2;
void IOManager_CancelTask(unsigned __int64, unsigned __int64, unsigned int);

unsigned int ExteriorCellLoader_lambda_390961f0_operator_call(void*, void*, Arg2* arspTask)
{
	IOManager_CancelTask(pIOManager_2, arspTask->u0, 0);
	return BSContainer::Continue;
}
}   // namespace ns_ExteriorCellLoader_lambda_390961f0_operator_call

// @f4 0x140393460  shared/tesforms/world/ExteriorCellLoader.cpp:362
namespace ns_ExteriorCellLoader_lambda_390961f0_helper_func_cdecl {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

extern unsigned __int64 pIOManager_2;
void IOManager_CancelTask(unsigned __int64, unsigned __int64, unsigned int);

unsigned int ExteriorCellLoader_lambda_390961f0_helper_func_cdecl(void*, Arg1* arspTask)
{
	IOManager_CancelTask(pIOManager_2, arspTask->u0, 0);
	return BSContainer::Continue;
}
}   // namespace ns_ExteriorCellLoader_lambda_390961f0_helper_func_cdecl

// @f4 0x1403934b0  shared/tesforms/world/ExteriorCellLoader.cpp:714
extern "C" int BGSOpenCloseForm_GetOpenState(void* self);
extern "C" void* TESObjectREFR_GetTeleport(void* self);
extern "C" void TESObjectDOOR_AttachTransitionCell(void* self);

extern "C" int ExteriorCellLoader_lambda_eac3d95a_operator_call(void** self, void* arg)
{
    if (BGSOpenCloseForm_GetOpenState(arg) == 1) {
        void* p = TESObjectREFR_GetTeleport(arg);
        if (p != nullptr) {
            void* v = *static_cast<void**>(*self);
            if (*static_cast<void**>(p) == v) {
                TESObjectDOOR_AttachTransitionCell(arg);
            }
        }
    }
    return 1;
}

// @f4 0x140393520  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ExteriorCellLoader_lambda_f57a1424_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1403935a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ExteriorCellLoader_lambda_7b22be9c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ExteriorCellLoader_lambda_7b22be9c_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_ExteriorCellLoader_lambda_7b22be9c_operator_call

// @f4 0x140393620  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ExteriorCellLoader_lambda_e2875505_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ExteriorCellLoader_lambda_e2875505_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_ExteriorCellLoader_lambda_e2875505_operator_call

// @f4 0x1403936d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExteriorCellLoader_lambda_17b00bed_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool ExteriorCellLoader_lambda_17b00bed_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ExteriorCellLoader_lambda_17b00bed_operator_call

// @f4 0x1403936f0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool ExteriorCellLoader_lambda_17b00bed_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x140393740  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExteriorCellLoader_lambda_89844855_operator_call {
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

bool ExteriorCellLoader_lambda_89844855_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_ModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_ExteriorCellLoader_lambda_89844855_operator_call

// @f4 0x140393790  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExteriorCellLoader_lambda_89844855_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ExteriorCellLoader_lambda_89844855_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ExteriorCellLoader_lambda_89844855_helper_func_cdecl

// @f4 0x140393850  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExteriorCellLoader_lambda_ae255a08_operator_call {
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

bool ExteriorCellLoader_lambda_ae255a08_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_ExteriorCellLoader_lambda_ae255a08_operator_call

// @f4 0x1403938a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExteriorCellLoader_lambda_ae255a08_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ExteriorCellLoader_lambda_ae255a08_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ExteriorCellLoader_lambda_ae255a08_helper_func_cdecl

// @f4 0x140393910  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_ExteriorCellLoader_lambda_67051cf4_operator_call {
// src: reasoned name unknown; kept as the placeholder.



class DoorTeleportData {
public:
    TESForm* pLinkedDoor;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    DoorTeleportData* GetTeleport() const;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <int A, int B>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};


template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

class BGSOpenCloseForm {
public:
    enum OPEN_STATE { };
    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};

class TESObjectDOOR {
public:
    static void AttachTransitionCell(TESObjectREFR& arRef);
};

struct Context {
    TESForm** ppDoor;
};

// Attaches the transition cell to each open door that links to the given door. Always continues.
struct LinkedDoors {
    Context* pContext;

    uint32_t ExteriorCellLoader_lambda_67051cf4_operator_call(void* apUnused, BSPointerHandle<TESObjectREFR>& arHandle);
};

uint32_t LinkedDoors::ExteriorCellLoader_lambda_67051cf4_operator_call(void*, BSPointerHandle<TESObjectREFR>& ahRef)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    TESObjectREFR* pRef = spref;
    if (pRef) {
        Context* pCtx = pContext;
        if (BGSOpenCloseForm::GetOpenState(pRef) == 1) {
            DoorTeleportData* pTeleport = pRef->GetTeleport();
            if (pTeleport && pTeleport->pLinkedDoor == *pCtx->ppDoor)
                TESObjectDOOR::AttachTransitionCell(*pRef);
        }
        pRef->DecRefCount();
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExteriorCellLoader_lambda_67051cf4_operator_call

// @f4 0x1403939f0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_CellLoaderTask_AlwaysMatchExtractValueFunctor {
struct CellLoaderTask {
    virtual ~CellLoaderTask();
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct NiPtr {
    CellLoaderTask* ptr;

    __forceinline ~NiPtr() {
        CellLoaderTask* p = ptr;
        if (p) {
            long c = _InterlockedDecrement(&p->refCount);
            if (c == 0) {
                delete p;
            }
        }
    }

    __forceinline NiPtr& operator=(const NiPtr& o) {
        CellLoaderTask* old = ptr;
        CellLoaderTask* np = o.ptr;
        if (old != np) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old) {
                long c = _InterlockedDecrement(&old->refCount);
                if (c == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
};

struct ScatterEntry {
    uint32_t key;
    NiPtr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct ExtractFunctor {
    NiPtr* outValue;
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, ExtractFunctor* pred);
};

// src: PC_PDB_2019 0x1403939f0
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey, ExtractFunctor* arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *arKey) {
                    *arFunctor->outValue = cur->value;
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_CellLoaderTask_AlwaysMatchExtractValueFunctor

// @f4 0x140393b50  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_CellLoaderTask_AlwaysMatchFunctor {
struct CellLoaderTask {
    virtual ~CellLoaderTask();
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct NiPtr {
    CellLoaderTask* ptr;

    __forceinline ~NiPtr() {
        CellLoaderTask* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                delete p;
            }
        }
    }

};

struct ScatterEntry {
    uint32_t key;
    NiPtr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, AlwaysMatch* pred);
};

// src: PC_PDB_2019 0x140393b50
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey, AlwaysMatch* arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *arKey) {
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_CellLoaderTask_AlwaysMatchFunctor

// @f4 0x140393c70  bscore/BSTScatterTable.h:1181
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_CellLoaderTask {
struct CellLoaderTask {
  virtual ~CellLoaderTask();
  char state[0x28];
  long iRefCount;
  unsigned eState;
  char taskData[0x30];
  CellLoaderTask *spAuxLoadTask;
  void retain() { _InterlockedIncrement(&iRefCount); }
  void release() {
    unsigned int uRefs = _InterlockedDecrement(&iRefCount);
    if (!uRefs)
      delete this;
  }
};
struct StoredObject {
  CellLoaderTask *ptr;
  void assign(const StoredObject &other) {
    CellLoaderTask *old = ptr;
    CellLoaderTask *value = other.ptr;
    if (old != value) {
      if (value)
        value->retain();
      ptr = value;
      if (old)
        old->release();
    }
  }
};
struct ObjectEntry {
  unsigned key;
  StoredObject object;
  ObjectEntry *next;
};
struct ObjectIterator {
  ObjectEntry *current, *end;
  ObjectIterator(ObjectEntry *p = 0, ObjectEntry *e = 0) : current(p), end(e) {}
  ObjectIterator(const ObjectIterator &o) : current(o.current), end(o.end) {}
  static bool occupiedOrEnd(ObjectEntry *entry, ObjectEntry *limit) {
    return entry >= limit || entry->next != 0;
  }
  void skipEmpty() {
    while (!occupiedOrEnd(current, end))
      ++current;
  }
  void advance() {
    do {
      ++current;
    } while (current < end && !current->next);
  }
};
extern void BSCRC32_GenerateCRC_2(unsigned *, unsigned, unsigned);
struct ObjectTable {
  unsigned flags, capacity, freeCount, lastFree;
  ObjectEntry *sentinel;
  void *allocator;
  ObjectEntry *entries;
  ObjectEntry *end() const { return entries ? entries + capacity : 0; }
  ObjectIterator begin() const {
    ObjectIterator it;
    if (entries) {
      it.current = entries;
      it.end = entries + capacity;
      it.skipEmpty();
    }
    return ObjectIterator(it);
  }
};
struct ResourceManager;
struct TaskContext;
extern ResourceManager *pIOManager_2;
extern bool IOManager_TryCancelTask(ResourceManager *, CellLoaderTask *, TaskContext *);
struct LoadTaskVisitor {
  bool operator()(ObjectEntry &entry) const {
    StoredObject &object = entry.object;
    if (object.ptr->spAuxLoadTask)
      IOManager_TryCancelTask(pIOManager_2, object.ptr->spAuxLoadTask, 0);
    return IOManager_TryCancelTask(pIOManager_2, object.ptr, 0);
  }
};
void BSTScatterTableBase_ConditionalRemoveImpl_CellLoaderTask(ObjectTable *table, const LoadTaskVisitor &aFunctor) {
  ObjectIterator curr = table->begin();
  ObjectEntry *end = table->end();
  while (curr.current != end) {
    if (aFunctor(*curr.current)) {
      ObjectEntry *cursor = curr.current;
      ObjectEntry *const &entry = curr.current;
      if (entry) {
        ObjectEntry *removed = entry->next;
        if (removed) {
          if (removed == table->sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
            ObjectEntry *prev =
                table->entries + (size_t(table->capacity - 1) & hash);
            if (prev != entry) {
              while (prev->next != entry)
                prev = prev->next;
              prev->next = table->sentinel;
            }
            removed = entry;
            ++cursor;
          } else {
            entry->key = removed->key;
            entry->object.assign(removed->object);
            entry->next = removed->next;
            if (removed < entry)
              ++cursor;
          }
          removed->next = 0;
          CellLoaderTask *value = removed->object.ptr;
          if (value)
            value->release();
          ++table->freeCount;
        }
        while (!ObjectIterator::occupiedOrEnd(cursor, curr.end))
          ++cursor;
      }
      curr.current = cursor;
    } else
      curr.advance();
  }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_CellLoaderTask

// @f4 0x140393fa0  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_LoadedReferenceMap_ForEachRef_lambda_eac3d95a {
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BSTScatterTableBase_ForEachImpl_lambda_67051cf4(void* entry, void** value);

struct BSReadWriteLock {
    void* owner;
};

struct EntrySlot {
    char unk00[0x08];
};

struct LoadedReferenceMap {
    BSReadWriteLock Lock;              // 0x00
    char unk08[0x08];
    EntrySlot entry;           // 0x10

    void LoadedReferenceMap_ForEachRef_lambda_eac3d95a(void* value);
};

void LoadedReferenceMap::LoadedReferenceMap_ForEachRef_lambda_eac3d95a(void* arFunctor)
{
    BSReadWriteLock_LockForRead(this);
    void* copy = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_67051cf4(&this->entry, &copy);
    if (this != 0) {
        BSReadWriteLock_UnlockRead(this);
    }
}
}   // namespace ns_LoadedReferenceMap_ForEachRef_lambda_eac3d95a

// @f4 0x140393fe0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_CellLoaderTask_NoOpPreviousValueFunctor {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_CellLoaderTask_NoOpPreviousValueFunctor(HashTable* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned int* aKey)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (apTable) {
        entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CellLoaderTask_NoOpPreviousValueFunctor

// @f4 0x140394040  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_CellLoaderTask_ExteriorCellLoader {
// Reference-counted object whose release goes through the vtable's first slot.
struct CellLoaderTask
{
    virtual void Delete(uint32_t flags);

    uint8_t reserved08[0x28];   // 0x08 - 0x2F
    long iRefCount;              // +0x30
};

// One entry of the chained bucket array: key, referenced object, chain link.
struct HashEntry
{
    uint32_t key;               // +0x00
    uint32_t reserved04;        // +0x04
    CellLoaderTask* value;           // +0x08
    HashEntry* next;            // +0x10
};

// The owner of the bucket array.
struct HashTable
{
    uint32_t reserved00;        // +0x00
    uint32_t bucketCount;       // +0x04
    uint32_t reserved08;        // +0x08
    uint32_t reserved0C;        // +0x0C
    HashEntry* lastEntry;       // +0x10
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_CellLoaderTask_ExteriorCellLoader(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, CellLoaderTask** aValue)
{
    HashEntry* found = 0;
    if (apTable)
    {
        uint64_t index = (uint64_t)(table->bucketCount - 1) & auiHashValue;
        HashEntry* entry = &apTable[index];
        if (entry)
        {
            if (entry->next)
            {
                uint32_t id = *aKey;
                do
                {
                    if (entry->key == id)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != table->lastEntry);
            }
        }
    }

    bool result = found != 0;
    if (result)
    {
        CellLoaderTask* value = found->value;
        CellLoaderTask* old = *aValue;
        if (old != value)
        {
            if (value)
                _InterlockedIncrement(&value->iRefCount);
            *aValue = value;
            if (old && _InterlockedDecrement(&old->iRefCount) == 0)
                old->Delete(1);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_CellLoaderTask_ExteriorCellLoader

// @f4 0x1403940e0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_NiPointer_CellLoaderTask {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class CellLoaderTask
{
public:
    virtual void* Delete(uint32_t flags);
    char pad08[0x28];
    long iRefCount;      // 0x30
};

struct Entry
{
    char pad0[8];
    CellLoaderTask* value;  // 0x08
    uint64_t used;              // 0x10
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

typedef void (*Callback)(Entry*, CellLoaderTask**);

struct Table
{
    char pad0[4];
    uint32_t count;             // 0x04
    uint32_t a;                 // 0x08
    uint32_t b;                 // 0x0c
    char pad10[0x10];
    Entry* entries;   // 0x20

    void BSTScatterTableBase_KillTable_NiPointer_CellLoaderTask(Callback callback, bool freeEntries);
};

void Table::BSTScatterTableBase_KillTable_NiPointer_CellLoaderTask(Callback aFunctor, bool abFreeMemory)
{
    Entry* e = entries;
    if (e) {
        uint32_t n = count;
        if (n) {
            do {
                --n;
                if (e->used != 0) {
                    aFunctor(e, &e->value);
                    CellLoaderTask* r = e->value;
                    e->used = 0;
                    if (r && AtomicDecrement(&r->iRefCount) == 0)
                        r->Delete(1);
                }
                ++e;
            } while (n != 0);
        }
        if (abFreeMemory) {
            Entry* p = entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(p, false);
            count = 0;
            entries = 0;
        }
    } else {
        count = 0;
    }
    a = count;
    b = count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NiPointer_CellLoaderTask

// @f4 0x1403941c0  bscore/BSTScatterTable.h:962
#pragma push_macro("LocalIOManager")
#pragma push_macro("LocalIOTask")
#pragma push_macro("LocalMemoryManager")
namespace ns_BSTScatterTableBase_KillTable_lambda_390961f0 {
// addr: 0x1403941c0
// src: public symbol name, PC_PDB_2019 0x1403941c0

extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

#define LocalMemoryManager MemoryManager
#define LocalIOManager IOManager
#define LocalIOTask IOTask

class LocalIOTask;
class LocalIOManager;

class LocalMemoryManager
{
public:
    static LocalMemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(LocalMemoryManager*)MemoryManager_Instance_cbuffer;
    }
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class LocalIOManager
{
public:
    void CancelTask(LocalIOTask* apTask, void* apUserData);
};

class LocalIOTask
{
public:
    virtual ~LocalIOTask();
    unsigned char auc08[0x28];
    volatile long iRefCount;
};

extern LocalIOManager* pIOManager_2;

class CellLoaderTask : public LocalIOTask
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
        {
            long ref = _InterlockedDecrement(&pObject->iRefCount);
            if (ref == 0)
                delete pObject;
        }
    }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

struct BSTScatterTableEntry
{
    unsigned int uiKey;
    NiPointer<CellLoaderTask> spTask;
    BSTScatterTableEntry* pNext;
};

struct CancelFunctor
{
    void operator()(const unsigned int& auiKey, NiPointer<CellLoaderTask>& aspTask) const
    {
        pIOManager_2->CancelTask(aspTask, 0);
    }
};

struct CellLoaderTaskMap
{
    unsigned char auc00[4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry* pSentinel;
    unsigned __int64 uiAllocSize;
    BSTScatterTableEntry* pTable;

    void BSTScatterTableBase_KillTable_lambda_390961f0(CancelFunctor& aFunctor, bool abFreeMemory);
};

void CellLoaderTaskMap::BSTScatterTableBase_KillTable_lambda_390961f0(CancelFunctor& aFunctor, bool abFreeMemory)
{
    if (pTable)
    {
        BSTScatterTableEntry* pEntry = pTable;
        for (unsigned int i = uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                aFunctor(pEntry->uiKey, pEntry->spTask);
                pEntry->pNext = 0;
                pEntry->~BSTScatterTableEntry();
            }
            ++pEntry;
        }
        if (abFreeMemory)
        {
            pEntry = pTable;
            LocalMemoryManager::GetSingleton().Deallocate(pEntry, false);
            uiSize = 0;
            pTable = 0;
        }
    }
    else
    {
        uiSize = 0;
    }
    uiFree = uiSize;
    uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_390961f0
#pragma pop_macro("LocalIOManager")
#pragma pop_macro("LocalIOTask")
#pragma pop_macro("LocalMemoryManager")

// @f4 0x140394290  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_NiPointer_CellLoaderTask_NoOpPreviousValueFunctor {
struct IOTask {
    virtual ~IOTask() = 0;
    uint8_t pad08[0x28];
    volatile long refCount;
};
struct SmartVal {
    IOTask* ptr;
    __forceinline SmartVal(const SmartVal& o) {
        ptr = o.ptr;
        IOTask* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
    __forceinline SmartVal& operator=(const SmartVal& o) {
        IOTask* op = ptr;
        IOTask* np = o.ptr;
        if (op != np) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (op) {
                if (_InterlockedDecrement(&op->refCount) == 0) {
                    delete op;
                }
            }
        }
        return *this;
    }
};
typedef uint32_t ScatterKey;
typedef SmartVal ScatterVal;
struct ScatterEntry {
    ScatterKey key;
    uint32_t pad04;
    ScatterVal val;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterKey k, const ScatterVal& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall BSTScatterTableKernel_GetNewEntry_CellLoaderTask(void* table, ScatterEntry* entries);
void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x140394290
    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const ScatterKey& aKey, const ScatterVal& aValue, void* arPreviousValueHandler) {
    (void)arPreviousValueHandler;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & auiHashValue];
        ScatterKey k = aKey;
        if (!slot->next) {
            new (slot) ScatterEntry(k, aValue, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = aValue;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry_CellLoaderTask(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_2(&homeHash, slot->key, 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(aKey, aValue, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(aKey, aValue, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiPointer_CellLoaderTask_NoOpPreviousValueFunctor

// @f4 0x140394460  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_NiPointer_CellLoaderTask_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_NiPointer_CellLoaderTask_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_CellLoaderTask(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_NiPointer_CellLoaderTask_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_NiPointer_CellLoaderTask_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_CellLoaderTask(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_NiPointer_CellLoaderTask_BSTScatterTableKernel

// @f4 0x140394510  bscore/BSTScatterTable.h:1679
namespace ns_BSTDefaultScatterTable_unsigned_int_NiPointer_CellLoaderTask_ctor {
void BSTScatterTableBase_ctor_CellLoaderTask(void* apThis);

void* BSTDefaultScatterTable_unsigned_int_NiPointer_CellLoaderTask_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_CellLoaderTask(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_unsigned_int_NiPointer_CellLoaderTask_ctor

// @f4 0x140394550  bscore/bsthashmap.h:455
void BSTScatterTableBase_ctor_CellLoaderTask(void*);

void* BSTHashMap_ctor_NiPointer(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_CellLoaderTask(ptr);
    return apArg1;
}

// @f4 0x140394590  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_CellLoaderTask {
void BSTScatterTableBase_ctor_CellLoaderTask(void*);

void* BSTHashMapBase_ctor_CellLoaderTask(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_CellLoaderTask(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_CellLoaderTask

// @f4 0x1403945d0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_NiPointer_CellLoaderTask_BSTObjectArenaScrapAlloc_64_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_NiPointer_CellLoaderTask_BSTObjectArenaScrapAlloc_64_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_NiPointer_CellLoaderTask_BSTObjectArenaScrapAlloc_64_ctor

// @f4 0x140394610  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_CellLoaderTask {
void BSTScatterTableBase_ctor_CellLoaderTask(void* apThis);

void* BSTScatterTable_ctor_CellLoaderTask(void* apThis)
{
	BSTScatterTableBase_ctor_CellLoaderTask(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_CellLoaderTask

// @f4 0x140394650  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_CellLoaderTask {
extern char BSTScatterTableKernel_deadbeef_CellLoaderTask;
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
Table* BSTScatterTableBase_ctor_CellLoaderTask(Table* table, uint32_t auiSize)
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
    table->field_10 = &BSTScatterTableKernel_deadbeef_CellLoaderTask;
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
}   // namespace ns_BSTScatterTableBase_ctor_CellLoaderTask

// @f4 0x140394940  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiPointer_CellLoaderTask_BSTObjectArenaScrapAlloc_64_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);
struct IOTask {
    virtual void ReleaseThis(uint32_t flags) = 0;
    uint8_t pad08[0x28];
    long iRefCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&iRefCount);
        if (r == 0) ReleaseThis(1);
        return r;
    }
};
struct SmartPtr {
    IOTask* ptr;
    ~SmartPtr() { if (ptr) ptr->DecRef(); }
};
struct Page { SmartPtr items[64]; Page* next; };
// Releases remaining smart pointers and resets queue pages.
// src: reasoned name
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; SmartPtr* headPtr; SmartPtr* curItem; uint32_t count;
    void PopFront() {
        Page* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, head); head = next;
    }
    ~ChunkQueue();
};
ChunkQueue::~ChunkQueue() {
    while (count != 0) { curItem->~SmartPtr(); ++curItem; if (curItem >= &head->items[64]) PopFront(); --count; }
    while (head != NULL) { PopFront(); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_NiPointer_CellLoaderTask_BSTObjectArenaScrapAlloc_64_dtor

// @f4 0x140394a80  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_CellLoaderTask {

struct CellLoaderTask
{
    virtual void unk00(int flags) = 0;
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    long iRefCount;
};

struct MapEntry
{
    uint64_t Name_HeapTypeBits;
    CellLoaderTask* value;
    MapEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* allocator;
    MapEntry* buckets;
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_CellLoaderTask(MapEntry* entry, CellLoaderTask** value);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

void BSTScatterTableBase_dtor_CellLoaderTask(HashMap* map)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_CellLoaderTask(entry, &entry->value);
                    CellLoaderTask* value = entry->value;
                    entry->next = 0;
                    if (value != 0) {
                        long count0 = _InterlockedDecrement(&value->iRefCount);
                        if (count0 == 0)
                            value->unk00(1);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = map->buckets;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((uint64_t*)(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate((uint64_t*)(&MemoryManager_Instance_cbuffer), (OwnedObject*)block, false);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_CellLoaderTask

// @f4 0x140394c20  bscore/BSTScatterTable.h:75
namespace ns_BSTScatterTableEntry_operator_assign_CellLoaderTask {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class IOTask
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         iKey;       // 08
	void*         pLeft;       // 10
	void*         pRight;       // 18
	void*         ppRoot;       // 20
	void*         uiParentAndBlack;       // 28
	volatile long m_refCount;  // 30
};

// A dword, a pointer to such an object and a word; BSTScatterTableEntry_operator_assign_CellLoaderTask copies another one into it (the copy assignment).
struct PointerRecordeaee0
{
	unsigned int                  m_key;     // 00
	NiPointer<IOTask> m_object;  // 08
	void*                         m_value;   // 10

	PointerRecordeaee0& BSTScatterTableEntry_operator_assign_CellLoaderTask(const PointerRecordeaee0& a_other);
};

PointerRecordeaee0& PointerRecordeaee0::BSTScatterTableEntry_operator_assign_CellLoaderTask(const PointerRecordeaee0& aRhs)
{
	m_key = aRhs.m_key;
	IOTask* old = m_object.m_object;
	IOTask* object = aRhs.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = aRhs.m_value;
	return *this;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_CellLoaderTask

// @f4 0x140394c80  gamebryo/corelibs/nimain/nismartpointer.h:143
namespace ns_NiPointer_CellLoaderTask_operator_assign_ExteriorCellLoader {
struct IOTask
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

IOTask** NiPointer_CellLoaderTask_operator_assign_ExteriorCellLoader(IOTask** apThis, IOTask* const* arPtr)
{
	IOTask* pNew = *arPtr;
	IOTask* pOld = *apThis;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apThis = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_NiPointer_CellLoaderTask_operator_assign_ExteriorCellLoader

// @f4 0x140394cc0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CellLoaderTask_operator_assign_ExteriorCellLoader_2 {
struct IOTask
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

IOTask** NiPointer_CellLoaderTask_operator_assign_ExteriorCellLoader_2(IOTask** apThis, IOTask* apObject)
{
	IOTask* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_NiPointer_CellLoaderTask_operator_assign_ExteriorCellLoader_2

// @f4 0x140394de0  bscore/BSTScatterTable.h:137
// Reference-counted object: vtable pointer, payload, then the count.
struct RefObject
{
    virtual void Release(int flags) = 0;

    char pad08[0x28];
    long refCount;              // 0x30
};

// Replaces the object a handle points at, keeping the reference counts right.
bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_CellLoaderTask(RefObject*** handle, void* unusedTag, RefObject** source)
{
    RefObject** slot = *handle;
    RefObject* previous = *slot;
    RefObject* incoming = *source;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        *slot = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }

    return true;
}

// @f4 0x140394e30
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CellLoaderTask {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// A shared object: its reference count is at 0x30 and its first virtual function destroys it.
class CellLoaderTask {
public:
    virtual void Destroy(uint32_t flags);

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            Destroy(1);
        }
    }

    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    volatile long refCount;
};

// A counted reference to a shared object.
struct SharedPointer {
    ~SharedPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    CellLoaderTask* object;
};

struct Holder {
    ~Holder() { unk10 = 0; }

    Holder* BSTScatterTableEntry_scalar_deleting_dtor_CellLoaderTask(uint32_t flags);

    void* unk00;
    SharedPointer shared;
    void* unk10;
};

// Destroys the holder and, when bit 0 of `flags` is set, frees its memory; returns the holder's address.
Holder* Holder::BSTScatterTableEntry_scalar_deleting_dtor_CellLoaderTask(uint32_t flags)
{
    this->~Holder();
    if (flags & 1) {
        MemoryManager_Deallocate(GetMemoryManager(), this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CellLoaderTask

// @f4 0x140394eb0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiPointer_CellLoaderTask_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 48)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140394f20
namespace ns_CellLoaderTask_scalar_deleting_dtor {
extern "C" void* CellLoaderTask_vftable;
extern "C" void IOTask_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct CellLoaderTask {
    void* vtable;
    uint64_t unk08[12];
    void* spAuxLoadTask_m_pObject;
};

struct RefCounted {
    void** vtable;
    uint64_t unk08[5];
    volatile long refCount;
};

extern "C" CellLoaderTask* CellLoaderTask_scalar_deleting_dtor(CellLoaderTask* self, int flags)
{
    self->vtable = &CellLoaderTask_vftable;
    RefCounted* ref = static_cast<RefCounted*>(self->spAuxLoadTask_m_pObject);
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*ReleaseFn)(void*, int);
            ReleaseFn fn = reinterpret_cast<ReleaseFn>(ref->vtable[0]);
            fn(ref, 1);
        }
    }
    IOTask_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_CellLoaderTask_scalar_deleting_dtor

// @f4 0x140394fa0
namespace ns_ExteriorCellLoader_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member10
{
	char data[0x8];
};

struct ExteriorCellLoader
{
	char pad00[0x10];
	Member10 k10;
};
void ExteriorCellLoader_ClearData(ExteriorCellLoader* apThis);
void BSTScatterTableBase_dtor_CellLoaderTask(void* apThis);

ExteriorCellLoader* ExteriorCellLoader_scalar_deleting_dtor(ExteriorCellLoader* apThis, unsigned int auiFlags)
{
	ExteriorCellLoader_ClearData(apThis);
	BSTScatterTableBase_dtor_CellLoaderTask(&apThis->k10);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_ExteriorCellLoader_scalar_deleting_dtor

// @f4 0x140395010  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_NiPointer_CellLoaderTask_BSTObjectArenaScrapAlloc_64_Add {
extern "C" void* BSTObjectArena_Reserve_CellLoaderTask(void* self);

struct RefCounted {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Cls {
    uint8_t unk00[0x38];
    uint32_t count;
};

extern "C" uint32_t BSTObjectArena_NiPointer_CellLoaderTask_BSTObjectArenaScrapAlloc_64_Add(Cls* self, RefCounted** arElem)
{
    void* p = BSTObjectArena_Reserve_CellLoaderTask(self);
    if (p != nullptr) {
        RefCounted* v = *arElem;
        *static_cast<RefCounted**>(p) = v;
        RefCounted* r = *arElem;
        if (r != nullptr) {
            _InterlockedIncrement(&r->refCount);
        }
        *static_cast<RefCounted**>(p) = r;
    }
    return self->count - 1;
}
}   // namespace ns_BSTObjectArena_NiPointer_CellLoaderTask_BSTObjectArenaScrapAlloc_64_Add

// @f4 0x140395050  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_CellLoaderTask {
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

// BSTScatterTableEntry<uint, NiPointer<CellLoaderTask>>: one slot of the hash table.
struct UintNiPointerCellLoaderTaskEntry {
    uint32_t key;
    void* value;
    UintNiPointerCellLoaderTaskEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, NiPointer<CellLoaderTask>>>
struct UintNiPointerCellLoaderTaskEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_CellLoaderTask(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintNiPointerCellLoaderTaskEntryAllocator::BSTScatterTableHeapAllocator_Allocate_CellLoaderTask(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(UintNiPointerCellLoaderTaskEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CellLoaderTask

// @f4 0x1403950e0  bscore/BSTObjectArena.h:554
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_Begin_CellLoaderTask();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_Begin_CellLoaderTask() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}

// @f4 0x140395190  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_CellLoaderTask {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct IOTask {
    virtual void Destroy(uint32_t flags) = 0;
    uint64_t pad08[5];
    volatile long refCount;

    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) {
            Destroy(1);
        }
        return r;
    }
};

struct Item {
    IOTask* ptr;

    ~Item() {
        IOTask* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page {
    Item items[64];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases queued smart pointers and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[64]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_CellLoaderTask

// @f4 0x1403952f0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_CellLoaderTask {
uint64_t BSTObjectArena_RemoveHeadPage_CellLoaderTask(uint64_t, uint32_t);
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
class IOTask {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t BSTObjectArena_ClearFront_CellLoaderTask(uint64_t self, uint8_t abFreeMemory)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(value101);
    if (!(value201 == 0)) {
        const uint32_t atomicValue281 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value201)->value));
        if (!(atomicValue281 != 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value201);
            reinterpret_cast<IOTask*>(value201)->Invoke(1);
        }
    }
    const uint64_t value441 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x30) = (*reinterpret_cast<const uint64_t*>(self + 0x30) + 8);
    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    if (value591 < (value441 + 0x200)) {
        *reinterpret_cast<uint32_t*>(self + 0x38) = (*reinterpret_cast<const uint32_t*>(self + 0x38) - 1);
        return (value441 + 0x200);
    } else {
        const uint64_t callResult721 = BSTObjectArena_RemoveHeadPage_CellLoaderTask(self, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(abFreeMemory))));
        *reinterpret_cast<uint32_t*>(self + 0x38) = (*reinterpret_cast<const uint32_t*>(self + 0x38) - 1);
        return callResult721;
    }
}
}   // namespace ns_BSTObjectArena_ClearFront_CellLoaderTask

// @f4 0x140395380  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CellLoaderTask {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CellLoaderTask(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CellLoaderTask

// @f4 0x140395490  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_CellLoaderTask {
// BSTHashMapBase_GetAt_CellLoaderTask: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_CellLoaderTask_ExteriorCellLoader(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_GetAt_CellLoaderTask(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_GetAt_CellLoaderTask(const uint32_t& aKey, void* aValue)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_CellLoaderTask_ExteriorCellLoader(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_CellLoaderTask

// @f4 0x1403954f0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_CellLoaderTask_ExteriorCellLoader_2 {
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

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_CellLoaderTask_ExteriorCellLoader_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_CellLoaderTask_ExteriorCellLoader_2(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_CellLoaderTask_ExteriorCellLoader_2

// @f4 0x140395550  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_CellLoaderTask {
// BSTScatterTableBase_GetAtImpl_CellLoaderTask: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_CellLoaderTask_ExteriorCellLoader(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_CellLoaderTask(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_CellLoaderTask(const uint32_t& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_CellLoaderTask_ExteriorCellLoader(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_CellLoaderTask

// @f4 0x1403955a0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_CellLoaderTask {
// BSTScatterTableEntry<uint, NiPointer<CellLoaderTask>>: one slot of the hash table.
struct UintNiPointerCellLoaderTaskEntry {
    uint32_t key;
    void* value;
    UintNiPointerCellLoaderTaskEntry* next;
};

// BSTScatterTableKernel for keys uint and values NiPointer<CellLoaderTask>: the counts of a hash table.
struct UintNiPointerCellLoaderTaskEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintNiPointerCellLoaderTaskEntry* BSTScatterTableKernel_GetNewEntry_CellLoaderTask(UintNiPointerCellLoaderTaskEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintNiPointerCellLoaderTaskEntry* UintNiPointerCellLoaderTaskEntryKernel::BSTScatterTableKernel_GetNewEntry_CellLoaderTask(UintNiPointerCellLoaderTaskEntry* apTable)
{
    UintNiPointerCellLoaderTaskEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CellLoaderTask

// @f4 0x140395730  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CellLoaderTask()
{
}

// @f4 0x140395740  bscore/BSTObjectArena.h:66
void* BSTObjectArena_PageEnd_CellLoaderTask(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}

// @f4 0x140395750  bscore/BSTObjectArena.h:68
void* BSTObjectArena_PageEndT_CellLoaderTask(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}

// @f4 0x140395760  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_CellLoaderTask {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_CellLoaderTask(void*);

void BSTHashMapBase_QContainsKey_CellLoaderTask(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_CellLoaderTask(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_CellLoaderTask

// @f4 0x140395770  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_CellLoaderTask {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_QContainsKey_CellLoaderTask(HashTable* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned int* aKey)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (apTable) {
        entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_CellLoaderTask

// @f4 0x1403957d0  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_CellLoaderTask {
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, int unused);

struct HashEntry
{
    unsigned int key;     // 0x00
    void* value;          // 0x08
    HashEntry* next;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    HashEntry* eol;       // 0x10
    void* allocator;      // 0x18
    HashEntry* entries;   // 0x20
};

bool BSTScatterTableBase_QContainsKeyImpl_CellLoaderTask(HashTable* table, const unsigned int* aKey)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_CellLoaderTask

// @f4 0x1403958f0  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_CellLoaderTask {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_NiPointer_CellLoaderTask_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_CellLoaderTask(unsigned char* table)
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
                BSTScatterTableKernel_SetAt_NiPointer_CellLoaderTask_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CellLoaderTask
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140395a20  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_CellLoaderTask {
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
bool BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_CellLoaderTask_AlwaysMatchFunctor(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_CellLoaderTask(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_CellLoaderTask_AlwaysMatchFunctor(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_CellLoaderTask

// @f4 0x140395a70  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_CellLoaderTask {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_CellLoaderTask_AlwaysMatchFunctor(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_CellLoaderTask(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_CellLoaderTask_AlwaysMatchFunctor(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_CellLoaderTask

// @f4 0x140395a90  bscore/bsthashmap.h:410
void BSTScatterTableBase_RemoveAtImpl_NiPointer_CellLoaderTask_Iterator(void*, void*);

void* BSTHashMapBase_RemoveAt_NiPointer_CellLoaderTask_BSTScatterTableBase(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl_NiPointer_CellLoaderTask_Iterator(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}

// @f4 0x140395ab0  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_uint_NiPointer_CellLoaderTask {
void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t key, uint32_t seed);


struct RefPointer {
    RefCounted* object;
};


struct CopyValue {
    RefPointer* out;
};

struct RefScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t unk0C;
    ScatterEntry* sentinel;
    uint64_t unk18;
    ScatterEntry* entries;

    bool BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_CellLoaderTask_AlwaysMatchExtractValueFunctor(ScatterEntry* table, uint32_t hash, const uint32_t& key, const CopyValue& copy);
};

struct RefScatterOwner {
    const void* const* vtable;
    RefScatterTable table;

    bool BSTHashMapBase_RemoveAt_uint_NiPointer_CellLoaderTask(const uint32_t& key, RefPointer& out);
};

bool RefScatterOwner::BSTHashMapBase_RemoveAt_uint_NiPointer_CellLoaderTask(const uint32_t& aKey, RefPointer& out)
{
    RefScatterTable& map = table;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(hash, aKey, 0);
    CopyValue copy = {&out};
    return map.BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_CellLoaderTask_AlwaysMatchExtractValueFunctor(map.entries, hash, aKey, copy);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_uint_NiPointer_CellLoaderTask

// @f4 0x140395b10  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_CellLoaderTask {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_CellLoaderTask_AlwaysMatchExtractValueFunctor(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_CellLoaderTask(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_CellLoaderTask_AlwaysMatchExtractValueFunctor(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_CellLoaderTask

// @f4 0x140395b40  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_NiPointer_CellLoaderTask_Iterator {
extern "C" {
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, int seed);
    void BSTScatterTableEntry_operator_assign_CellLoaderTask(void* dst, const void* src);
}

struct CellLoaderTask {
    void (**vtbl)(...);
    uint8_t pad08[0x28];
    volatile long uiRefCount;
    void Destroy(uint32_t flag) {
        reinterpret_cast<void (*)(CellLoaderTask*, uint32_t)>(vtbl[0])(this, flag);
    }
};
struct Entry {
    uint32_t key;
    uint32_t pad04;
    CellLoaderTask* val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry* sentinel;
    uint64_t pad18;
    Entry* entries;

    Iter RemoveAtImpl(Iter pos);
};

// Erases an occupied entry from the scatter table and returns the next valid iterator.
// src: PC_PDB_2019 0x140395b40
Iter Table::RemoveAtImpl(Iter aWhere)
{
    Entry* cur = aWhere.cur;
    if (cur) {
        Entry* next = cur->next;
        if (next) {
            Entry* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC_2(&h, cur->key, 0);
                Entry* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                BSTScatterTableEntry_operator_assign_CellLoaderTask(cur, next);
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            CellLoaderTask* v = toFree->val;
            toFree->next = 0;
            if (v && _InterlockedDecrement(&v->uiRefCount) == 0) {
                v->Destroy(1);
            }
            ++freeCount;
        }
        bool go = true;
        Entry* end = aWhere.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter ret;
    ret.cur = cur;
    ret.end = aWhere.end;
    return ret;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_NiPointer_CellLoaderTask_Iterator

// @f4 0x140395c40  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_NiPointer_CellLoaderTask_BSTScatterTableHeapAllocator {
// BSTScatterTableBase_RemoveAtImpl_uint_NiPointer_CellLoaderTask: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_CellLoaderTask_AlwaysMatchExtractValueFunctor(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_uint_NiPointer_CellLoaderTask(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_uint_NiPointer_CellLoaderTask(const uint32_t& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_CellLoaderTask_AlwaysMatchExtractValueFunctor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_NiPointer_CellLoaderTask_BSTScatterTableHeapAllocator

// @f4 0x140395ca0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_CellLoaderTask {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_CellLoaderTask(Object* object, bool abFreeMemory)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_CellLoaderTask

// @f4 0x140395d20  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_CellLoaderTask {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_CellLoaderTask_AlwaysMatchFunctor(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_CellLoaderTask(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_CellLoaderTask_AlwaysMatchFunctor(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_CellLoaderTask

// @f4 0x140395d70  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_CellLoaderTask {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_CellLoaderTask(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_CellLoaderTask

// @f4 0x140395ec0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_NiPointer_CellLoaderTask_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_CellLoaderTask(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_NiPointer_CellLoaderTask_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CellLoaderTask(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_NiPointer_CellLoaderTask_BSTScatterTableHeapAllocator

// @f4 0x140396010  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_NiPointer_CellLoaderTask_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NiPointer_CellLoaderTask_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_CellLoaderTask(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_NiPointer_CellLoaderTask_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_NiPointer_CellLoaderTask_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_CellLoaderTask(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_NiPointer_CellLoaderTask_BSTScatterTableHeapAllocator

// @f4 0x140396250  bscore/BSTObjectArena.h:555
struct QueueRecord
{
    void* payload;
};

struct QueuePage
{
    QueueRecord records[64];
    QueuePage* next;
};

struct QueueIterator
{
    QueueRecord* record;
    QueuePage* page;

    QueueIterator(QueueRecord* position, QueuePage* owner)
        : record(owner ? position : 0), page(owner) {}

    explicit QueueIterator(QueueRecord* finish) : record(finish), page(0) {}
};

struct PagedQueue
{
    QueuePage** appendLink;
    QueuePage* firstPage;
    QueuePage* freePages;
    QueuePage* lastPage;
    QueuePage* recycledPages;
    QueueRecord* writeCursor;
    QueueRecord* readCursor;

    QueueRecord* EndPosition(QueueRecord* finish) const
    {
        if (lastPage && finish >= lastPage->records + 64 && lastPage->next)
        {
            finish = lastPage->next->records;
        }
        return finish;
    }

    QueueIterator BSTObjectArena_begin_CellLoaderTask() const;
};

QueueIterator PagedQueue::BSTObjectArena_begin_CellLoaderTask() const
{
    QueueRecord* position = readCursor;
    QueueRecord* finish = writeCursor;
    const QueueIterator& iterator = position == finish
        ? QueueIterator(EndPosition(finish))
        : QueueIterator(position, firstPage);
    return iterator;
}

// @f4 0x1429cb170  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExteriorCellLoader {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExteriorCellLoader();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExteriorCellLoader() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExteriorCellLoader);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExteriorCellLoader

// @f4 0x1429cb1a0  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ExteriorCellLoader {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ExteriorCellLoader()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ExteriorCellLoader

// @f4 0x1429cb1b0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExteriorCellLoader();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExteriorCellLoader()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExteriorCellLoader);
}

// @f4 0x1429cb1c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExteriorCellLoader {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExteriorCellLoader();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExteriorCellLoader()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExteriorCellLoader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExteriorCellLoader

// @f4 0x1429cb1d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExteriorCellLoader {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExteriorCellLoader();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExteriorCellLoader()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExteriorCellLoader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExteriorCellLoader

// @f4 0x1429cb1e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_ExteriorCellLoader {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_ExteriorCellLoader();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_ExteriorCellLoader()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_ExteriorCellLoader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_ExteriorCellLoader

// @f4 0x1429cb1f0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_ExteriorCellLoader();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_ExteriorCellLoader()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_ExteriorCellLoader);
}

// @f4 0x1429cb200  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExteriorCellLoader {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExteriorCellLoader();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExteriorCellLoader()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExteriorCellLoader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExteriorCellLoader

// @f4 0x1429cb210  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExteriorCellLoader {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExteriorCellLoader();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExteriorCellLoader()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExteriorCellLoader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExteriorCellLoader

// @f4 0x1429cb220  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ExteriorCellLoader[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ExteriorCellLoader()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ExteriorCellLoader, 0);
}

// @f4 0x142b686a0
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

// @f4 0x142b68700
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExteriorCellLoader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExteriorCellLoader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExteriorCellLoader

// @f4 0x142b68710
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExteriorCellLoader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExteriorCellLoader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExteriorCellLoader

// @f4 0x142b68720
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExteriorCellLoader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExteriorCellLoader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExteriorCellLoader

// @f4 0x142b68730
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_ExteriorCellLoader()
{
}

// @f4 0x142b68740
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_ExteriorCellLoader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_ExteriorCellLoader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_ExteriorCellLoader

// @f4 0x142b68750
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExteriorCellLoader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExteriorCellLoader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExteriorCellLoader

// @f4 0x142b68760
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExteriorCellLoader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExteriorCellLoader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExteriorCellLoader
