// Functions of shared/tesforms/world/TESObjectCELL in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include <atomic>
#include <xmmintrin.h>
#include <string.h>
#include "BSScrapArray.h"
#include "TESObjectREFR.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTScatterTableBase.h"
#include "types/ExtraDataList.h"
#include "types/TESFullName.h"
#include "types/TESObjectLAND.h"
#include "types/NavMeshArray.h"
#include "types/LOADED_CELL_DATA.h"
#include "types/BGSLightingTemplate.h"
#include "types/BGSTerrainVisibilityData.h"
#include "types/EXTERIOR_DATA.h"
#include "types/INTERIOR_DATA.h"
#include "types/NiNode.h"
#include "types/NiUpdateData.h"
#include "types/NiCollisionObject.h"
#include "enums/BSContainer.h"

// @f4 0x1403ad0e0  shared/tesforms/world/TESObjectCELL.cpp:1234
namespace ns_TESObjectCELL_Load {
// src: RTTI (TESObjectCELL, virtual slot 9 = Load). Reads a cell record from the
// plugin file chunk by chunk; most extra-data chunks go to the extra data list.

struct TESFile
{
    uint64_t unk000[87];
    uint32_t chunkSize;          // +0x2b8
    uint32_t m_filesize;
    uint32_t loadOrderIndex;     // +0x2c0
};

struct CellGameSettings
{
    uint8_t unk0000[0x100a];
    bool    keepFlag40;          // +0x100a
};

struct EXTERIOR_DATA
{
    int32_t  iCellX;              // +0x00
    int32_t  iCellY;              // +0x04
    uint8_t* pMaxHeightData;            // +0x08
    void*    pLODVisData;            // +0x10
    float    MaxHeight;          // +0x18
    float    fWorldX;             // +0x1c
    float    fWorldY;             // +0x20
    uint8_t  flags;              // +0x24
};

struct CellGrid
{
    int32_t x;
    int32_t y;
    uint8_t flags;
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


class TESForm
{
public:
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void V05(); virtual void V06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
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

    uint64_t unk08[3];
};


class TESObjectCELL : public TESForm, public TESFullName
{
public:
    bool Load(TESFile* file);

    uint64_t       unk30[2];
    uint16_t       cellFlags;    // +0x40
    uint16_t       sCellGameFlags;
    uint32_t       unk44;
    ExtraDataList* extraList;    // +0x48
    uint64_t       unk50[2];
    float          waterHeight;  // +0x60
    uint32_t       unk64;
    uint64_t       unk68[14];
    uint64_t       lightingTemplate; // +0xd8
    uint64_t       hVisibilityData_pEntry;
    uint32_t       regionVis;    // +0xe8
    uint16_t       visibility;   // +0xec
    uint16_t       combinedMesh; // +0xee
};

uint8_t TESFile_GetTESForm(TESFile* file);
bool    TESFile_GetMaster(TESFile* file);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void    TESForm_LoadForm(TESObjectCELL* form, TESFile* file);
void    TESForm_SetInitialized(TESObjectCELL* form, uint32_t value);
void    TESForm_LoadVMData(TESObjectCELL* form, TESFile* file);
void    TESForm_LoadSoundTagComponent(TESObjectCELL* form, TESFile* file);
void    TESObjectCELL_CreateCellData(TESObjectCELL* cell);
void    TESObjectCELL_SetInteriorOffset(TESObjectCELL* cell, TESFile* file, uint32_t index);
EXTERIOR_DATA* TESObjectCELL_GetExteriorData(TESObjectCELL* cell);
INTERIOR_DATA* TESObjectCELL_GetInteriorData(TESObjectCELL* cell);
void    TESFullName_LoadFullNameChunk(TESFullName* fullName, TESFile* file);
void    BGSMod_Template_Items_Load(void* objectTemplate, TESFile* file);
void    ExtraDataList_Load(ExtraDataList* list, TESFile* file, TESObjectCELL* owner);
void    MemoryManager_AutoScrapBuffer_ctor_uint64(AutoScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* buffer);
uint8_t* operator_new_array(uint32_t size);
void*   AllocateDefaultAlignedBytes(size_t size);
void*   BGSTerrainVisibilityData_ctor_BSBitField(void* data, uint32_t value);
void    BGSTerrainVisibilityData_Load(void* data, TESFile* file);
extern CellGameSettings* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern bool bAllowPluginPreCalcDataWipe_uValue_str;

bool TESObjectCELL::Load(TESFile* apFile)
{
    ContextSave context(0x67);
    if (TESFile_GetTESForm(apFile) != 0x3f) {
        context.Restore();
        return false;
    }
    uint32_t index = 0;
    if (TESFile_GetMaster(apFile))
        index = apFile->loadOrderIndex;
    TESForm_LoadForm(this, apFile);
    do {
        switch (TESFile_GetTESChunk(apFile)) {
        case 'ATAD':
            {
                uint8_t wasSet = (uint8_t)(cellFlags >> 4) & 1;
                if (apFile->chunkSize == 1) {
                    uint8_t value = 0;
                    TESFile_GetChunkData_uint(apFile, &value, 1);
                    cellFlags = value;
                } else {
                    TESFile_GetChunkData_uint(apFile, &cellFlags, 2);
                }
                if (!(cellFlags & 1))
                    cellFlags |= 2;
                if (wasSet)
                    cellFlags |= 0x10;
                else
                    cellFlags &= ~0x10;
                if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler->keepFlag40)
                    cellFlags &= ~0x40;
                TESObjectCELL_CreateCellData(this);
                if ((cellFlags & 1) && index)
                    TESObjectCELL_SetInteriorOffset(this, apFile, index);
            }
            break;
        case 'BMCP':
            if (bAllowPluginPreCalcDataWipe_uValue_str || TESFile_GetMaster(apFile))
                TESFile_GetChunkData_uint(apFile, &combinedMesh, 2);
            break;
        case 'ISIV':
            if (bAllowPluginPreCalcDataWipe_uValue_str || TESFile_GetMaster(apFile))
                TESFile_GetChunkData_uint(apFile, &visibility, 2);
            break;
        case 'CLCX':
            {
                EXTERIOR_DATA* data = TESObjectCELL_GetExteriorData(this);
                if (data) {
                    CellGrid persist;
                    persist.x = data->iCellX;
                    persist.y = data->iCellY;
                    persist.flags = data->flags;
                    TESFile_GetChunkData_uint(apFile, &persist, 12);
                    data->iCellX = persist.x;
                    data->iCellY = persist.y;
                    data->fWorldX = (float)(persist.x << 12);
                    data->fWorldY = (float)(persist.y << 12);
                    data->flags = persist.flags;
                }
            }
            break;
        case 'DAMV':
            TESForm_LoadVMData(this, apFile);
            break;
        case 'DIDE':
            {
                ContextSave inner(0x62);
                AutoScrapBuffer buffer;
                MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, apFile->chunkSize, 8);
                char* text = buffer.pPtr;
                TESFile_GetChunkData_uint(apFile, text, apFile->chunkSize);
                SetFormEditorID(text);
                MemoryManager_AutoScrapBuffer_dtor(&buffer);
                inner.Restore();
            }
            break;
        case 'DNBO':
            LoadBounds(apFile);
            break;
        case 'NRTP':
            LoadPattern(apFile);
            break;
        case 'LLUF':
            TESFullName_LoadFullNameChunk(this, apFile);
            break;
        case 'LLCX':
            {
                INTERIOR_DATA* light = TESObjectCELL_GetInteriorData(this);
                if (light) {
                    uint32_t size = apFile->chunkSize;
                    size = size < 0x8c ? size : 0x8c;
                    TESFile_GetChunkData_uint(apFile, light, size);
                    if (!light->iFogColorFar)
                        light->iFogColorFar = light->iFogColorNear;
                    if (!light->iFogColorHighNear)
                        light->iFogColorHighNear = light->iFogColorNear;
                    if (!light->iFogColorHighFar)
                        light->iFogColorHighFar = light->iFogColorFar;
                    if (light->fFogFarHeightMid == 0.0f && light->fFogFarHeightRange == 0.0f) {
                        light->fFogFarHeightMid = light->fFogHeightMid;
                        light->fFogFarHeightRange = light->fFogHeightRange;
                    }
                }
            }
            break;
        case 'MANL':
            if (TESObjectCELL_GetInteriorData(this))
                TESFile_GetChunkData_uint(apFile, &TESObjectCELL_GetInteriorData(this)->uiLightingTemplateInheritanceFlags, 4);
            break;
        case 'PCTS':
            TESForm_LoadSoundTagComponent(this, apFile);
            break;
        case 'PMTL':
            {
                uint32_t id = 0;
                TESFile_GetChunkData_uint(apFile, &id, 4);
                lightingTemplate = id;
            }
            break;
        case 'SIVR':
            TESFile_GetChunkData_uint(apFile, &regionVis, 4);
            break;
        case 'TDHM':
            {
                uint32_t size = apFile->chunkSize;
                TESObjectCELL_GetExteriorData(this)->pMaxHeightData = operator_new_array(size);
                uint8_t* heights = TESObjectCELL_GetExteriorData(this)->pMaxHeightData;
                TESFile_GetChunkData_uint(apFile, heights, size);
                if (heights) {
                    uint32_t highest = 0;
                    for (uint32_t i = 4; i < size; ++i) {
                        uint32_t h = (uint32_t)heights[i] << 7;
                        if (h > highest)
                            highest = h;
                    }
                    float height = (float)highest + *(float*)heights;
                    TESObjectCELL_GetExteriorData(this)->MaxHeight = height;
                }
            }
            break;
        case 'TDVT':
            if (!(cellFlags & 1)) {
                if (!TESObjectCELL_GetExteriorData(this)->pLODVisData) {
                    void* mem = AllocateDefaultAlignedBytes(8);
                    void* nav;
                    if (mem)
                        nav = BGSTerrainVisibilityData_ctor_BSBitField(mem, 0);
                    else
                        nav = 0;
                    TESObjectCELL_GetExteriorData(this)->pLODVisData = nav;
                }
                BGSTerrainVisibilityData_Load(TESObjectCELL_GetExteriorData(this)->pLODVisData, apFile);
            }
            break;
        case 'ETBO':
        case 'LMBO':
        case 'TLBO':
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    BGSMod_Template_Items_Load(objectTemplate, apFile);
            }
            break;
        case 'WLCX':
            TESFile_GetChunkData_uint(apFile, &waterHeight, 4);
            if (waterHeight < 2147483648.0f) {
                int32_t whole = (int32_t)waterHeight;
                float part = waterHeight - (float)whole;
                waterHeight = (float)(whole + (part >= 0.5f));
            }
            break;
        case 'PSIX':
            break;
        case '2SIX': case 'APPX': case 'AZCX': case 'BGRX': case 'BILX': case 'BLGX': case 'BMLX': case 'CMAX':
        case 'CNEX': case 'COLX': case 'CPSX': case 'CRMX': case 'CVFX': case 'CZCX': case 'DARX': case 'DDPX':
        case 'DESX': case 'DGCX': case 'DGRX': case 'DOLX': case 'DOPX': case 'DPAX': case 'DROX': case 'DRPX':
        case 'DSBX': case 'DSWX': case 'ESUX': case 'GFRX': case 'GHCX': case 'GILX': case 'GPWX': case 'GVIX':
        case 'ICPX': case 'IMEX': case 'IRCX': case 'IRPX': case 'IRTX': case 'KLPX': case 'KNRX': case 'KRMX':
        case 'LDEX': case 'LETX': case 'LLIX': case 'LOSX': case 'LSPX': case 'LTPX': case 'LVCX': case 'MANR':
        case 'MCCX': case 'MCLX': case 'MEWX': case 'MICX': case 'MITX': case 'MNTX': case 'MRPX': case 'MTRX':
        case 'NCLX': case 'NCWX': case 'NPWX': case 'NSPX': case 'NWOX': case 'NZEX': case 'OBMX': case 'ODRX':
        case 'OMCX': case 'OORX': case 'PBMX': case 'PCOX': case 'PDNX': case 'PLAX': case 'PLCX': case 'PLHX':
        case 'PSAX': case 'PSEX': case 'PSMX': case 'PTAX': case 'PVNX': case 'RBMX': case 'RCAX': case 'RCDX':
        case 'RDGX': case 'RKLX': case 'RLCX': case 'RMRX': case 'ROHX': case 'RPAX': case 'RTAX': case 'RVCX':
        case 'RWPX': case 'RYLX': case 'RZCX': case 'SACX': case 'SBIX': case 'SCWX': case 'SDRX': case 'SRHX':
        case 'TCAX': case 'TECX': case 'TKLX': case 'TLHX': case 'TLWX': case 'TMAX': case 'TNCX': case 'TNWX':
        case 'TRLX': case 'TWCX': case 'UCWX': case 'WLIX': case 'WTHX': case 'WTLX':
            ExtraDataList_Load(extraList, apFile, this);
            break;
        }
    } while (TESFile_NextChunk(apFile));
    TESForm_SetInitialized(this, 0);
    context.Restore();
    return true;
}
}   // namespace ns_TESObjectCELL_Load

// @f4 0x1403afb80  shared/tesforms/world/TESObjectCELL.cpp:15882
namespace ns_TESObjectCELL_GetOverlappedCells {
struct CellBounds {
  NiPoint3 lo, hi;
  bool intersects(const CellBounds &b) const {
    if (lo.x > b.hi.x || hi.x < b.lo.x)
      return false;
    if (lo.y > b.hi.y || hi.y < b.lo.y)
      return false;
    return !(lo.z > b.hi.z || hi.z < b.lo.z);
  }
};
struct TESObjectCELL {
  char formState[0x40];
  unsigned char flags;
  char cellState[3];
  unsigned char state;
};
struct TESWorldSpace;
struct CellList;
struct TES;
extern TES *tes_2;
extern TESObjectCELL *TES_GetCurrentCell(TES *);
extern TESObjectCELL **BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_Reserve(CellList *);
extern TESWorldSpace *TESObjectCELL_GetWorldSpace(TESObjectCELL *);
extern TESObjectCELL *TESWorldSpace_GetCellFromKey(TESWorldSpace *, unsigned);
extern const float real_3f800000;
extern const float real_45800000;
static int cellCoordinate(float world) {
  float base = static_cast<float>(static_cast<int>(world));
  if (world - base < 0)
    base -= real_3f800000;
  return static_cast<int>(base) >> 12;
}
static void append(CellList *output, TESObjectCELL *cell) {
  TESObjectCELL **slot = BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_Reserve(output);
  if (slot)
    *slot = cell;
}
static void cellBounds(CellBounds &result, int x, int y) {
  float left = static_cast<float>(x * 4096),
        bottom = static_cast<float>(y * 4096);
  CellBounds cell = {{left, bottom, -FLT_MAX},
                     {left + real_45800000, bottom + real_45800000, FLT_MAX}};
  result = cell;
}
void TESObjectCELL_GetOverlappedCells(const NiPoint3 &arBoundsMin, const NiPoint3 &arBoundsMax,
                   CellList *arOUTOverlappingCellsA) {
  TESObjectCELL *current = TES_GetCurrentCell(tes_2);
  if (!current)
    return;
  CellBounds query = {arBoundsMin, arBoundsMax};
  const NiPoint3 &lo = query.lo, &hi = query.hi;
  if (current->flags & 1) {
    append(arOUTOverlappingCellsA, current);
  } else {
    float mx = (hi.x + lo.x) * 0.5f, my = (hi.y + lo.y) * 0.5f;
    short cx = static_cast<short>(cellCoordinate(mx));
    short cy = static_cast<short>(cellCoordinate(my));
    float dx = hi.x - lo.x, dy = hi.y - lo.y;
    short radius = static_cast<short>(
        static_cast<int>(ceilf(sqrtf(dy * dy + dx * dx) / 4096.f)));
    for (short x = cx - radius; x <= cx + radius; ++x) {
      for (short y = cy - radius; y <= cy + radius; ++y) {
        TESWorldSpace *world = TESObjectCELL_GetWorldSpace(current);
        TESObjectCELL *cell =
            TESWorldSpace_GetCellFromKey(world, (static_cast<unsigned>(x) << 16) |
                                     static_cast<unsigned short>(y));
        if (cell && cell->state == 8) {
          CellBounds bounds = {{0, 0, 0}, {0, 0, 0}};
          cellBounds(bounds, x, y);
          if (query.intersects(bounds))
            append(arOUTOverlappingCellsA, cell);
        }
      }
    }
  }
}
}   // namespace ns_TESObjectCELL_GetOverlappedCells

// @f4 0x1403b58e0  shared/tesforms/world/TESObjectCELL.cpp:2711
namespace ns_TESObjectCELL_GetHideLand_NiPoint3A {

class TESObjectCELL
{
public:
    enum QUAD_HIDE_STATE
    {
        QUAD_HIDE_NONE = 0
    };

    QUAD_HIDE_STATE GetHideLand(unsigned int aiQuad) const;
    QUAD_HIDE_STATE GetHideLand(NiPoint3A const& arPos) const;
};
// src: PC_PDB_2019 0x1403b58e0
TESObjectCELL::QUAD_HIDE_STATE TESObjectCELL::GetHideLand(NiPoint3A const& arPos) const
{
    float x = fmodf(arPos.x, 4096.0f);
    float y = fmodf(arPos.y, 4096.0f);
    if (!(x > 0.0f)) {
        x += 4096.0f;
    }
    x = fabsf(x);
    if (!(y > 0.0f)) {
        y += 4096.0f;
    }
    y = fabsf(y);
    unsigned int quad = !(y >= 2048.0f) ? 0 : 2;
    quad += (x >= 2048.0f);
    return GetHideLand(quad);
}
}   // namespace ns_TESObjectCELL_GetHideLand_NiPoint3A

// @f4 0x1403b6a10  shared/tesforms/world/TESObjectCELL.cpp:15709
namespace ns_TESObjectCELL_FindQualifyingMaxHeightLocationsFromPoint {
// A point in world space.
class NiPoint3 {
public:
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ScrapArrayFunctor {
    const void* const* pVtable;
    BSScrapArrayAllocator* pAllocator;
};

// A dynamic array on the thread's scrap heap.
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const T& arItem) {
        ScrapArrayFunctor kFunctor;
        kFunctor.pVtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        kFunctor.pAllocator = this;
        uint32_t uiIndex = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(kFunctor), capacity, sizeof(T));
        kFunctor.pVtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (uiIndex != (uint32_t)-1) {
            new (&static_cast<T*>(data)[uiIndex]) T(arItem);
        }
    }
};

// The highest point of each 128-unit square of an exterior cell.
struct OBJ_CELL_MAXHEIGHT {
    float fOffset;
    uint8_t cHeights[32 * 32];
};

// The grid position and max height data of an exterior cell.
struct EXTERIOR_DATA {
    int32_t iCellX;
    int32_t iCellY;
    OBJ_CELL_MAXHEIGHT* pMaxHeightData;
};

// A cell: an interior space or one square of a worldspace grid.
class TESObjectCELL {
public:
    int32_t GetDataX() const;
    int32_t GetDataY() const;

    bool IsInterior() const { return (cCellFlags & 1) != 0; }
    EXTERIOR_DATA* GetExteriorData() const { return IsInterior() ? nullptr : pCellDataExterior; }
    bool HasMaxHeightData() const { return !IsInterior() && GetExteriorData()->pMaxHeightData; }
    const uint8_t* GetMaxHeights() const { return HasMaxHeightData() ? GetExteriorData()->pMaxHeightData->cHeights : nullptr; }
    float GetMaxHeightOffset() const { return HasMaxHeightData() ? GetExteriorData()->pMaxHeightData->fOffset : 0.0f; }

    void FindQualifyingMaxHeightLocationsFromPoint(const NiPoint3& arPointC, float afRadiusMinC, float afRadiusMaxC,
                                                   float afHeightMaxC, BSScrapArray<NiPoint3>& arLocationsA) const;

    uint8_t pad00[0x40];
    uint8_t cCellFlags;                    // +0x40, bit 0: interior
    uint8_t pad41[0x50 - 0x41];
    EXTERIOR_DATA* pCellDataExterior;      // +0x50
};

// Collects the centres of the cell's 128-unit squares whose max height is at most afHeightMaxC and that lie
// between afRadiusMinC and afRadiusMaxC of the point (in the XY plane).
// src: PC_PDB_2019 0x1403b6a10
void TESObjectCELL::FindQualifyingMaxHeightLocationsFromPoint(const NiPoint3& arPointC, float afRadiusMinC,
                                                              float afRadiusMaxC, float afHeightMaxC,
                                                              BSScrapArray<NiPoint3>& arLocationsA) const {
    const uint8_t* pHeights = GetMaxHeights();
    if (pHeights) {
        const float fOffset = GetMaxHeightOffset();
        for (uint32_t i = 0; i < 32; ++i) {
            const float fX = (float)(GetDataX() << 12) + 64.0f + (float)(i * 128);
            for (uint32_t j = 0; j < 32; ++j) {
                const float fY = (float)(GetDataY() << 12) + 64.0f + (float)(j * 128);
                const float fZ = (float)(uint32_t)(pHeights[i * 32 + j] << 7) + fOffset;
                if (fZ <= afHeightMaxC) {
                    const float fDX = fX - arPointC.x;
                    const float fDY = fY - arPointC.y;
                    float fDistSq = fDX * fDX;
                    fDistSq += fDY * fDY;
                    const float fDistance = sqrtf(fDistSq);
                    if (fDistance >= afRadiusMinC && fDistance <= afRadiusMaxC) {
                        arLocationsA.Add(NiPoint3(fX, fY, fZ));
                    }
                }
            }
        }
    }
}
}   // namespace ns_TESObjectCELL_FindQualifyingMaxHeightLocationsFromPoint

// @f4 0x1403ba850  shared/tesforms/world/TESObjectCELL.cpp:7373
namespace ns_TESObjectCELL_EnumReferencesCloseToPoint {
struct NiPoint3 {
  float x, y, z;
  float squaredDistance(const NiPoint3 &other) const {
    float dx = x - other.x, dy = y - other.y, dz = z - other.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
extern bool NiPoint3_operator_eq(const NiPoint3 *, const NiPoint3 *);
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void retain() { _InterlockedIncrement(&refCount); }
  void release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
struct TESObjectREFR {
  char form[0x20];
  BSHandleRefObject handle;
  char referenceData[0xa0];
  NiPoint3 position;
};
struct RefPtr {
  TESObjectREFR *ref;
};
struct CellReferences : BSTArrayHeapAllocator, BSTArrayBase {};
inline void UnlockCell(BSSpinLock &spinLock) {
  long count = spinLock.lockCount;
  long *depth = (long*)&spinLock.lockCount;
  if (count - 1 == 0) {
    spinLock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(depth, 0, count);
  } else
    _InterlockedDecrement(depth);
}
struct TESObjectCELL {
  char formData[0x44];
  unsigned char state;
  char cellData[0x2b];
  CellReferences references;
  char objectLists[0x38];
  BSSpinLock spinLock;
};
extern void TESObjectCELL_CellRefLockEnter(TESObjectCELL *);
typedef bool (*ReferenceVisitor)(TESObjectREFR *, void *);
bool TESObjectCELL_EnumReferencesCloseToPoint(TESObjectCELL *cell, const NiPoint3 &aPoint1,
                   float afRadius1, const NiPoint3 &aPoint2,
                   float afRadius2, ReferenceVisitor apfnEnumFunc, void *aiEnumData) {
  if (!apfnEnumFunc)
    return false;
  TESObjectCELL_CellRefLockEnter(cell);
  if (cell->state != 1 && cell->state != 2 && cell->state != 3) {
    for (int i = int(cell->references.size) - 1; i >= 0; --i) {
      TESObjectREFR *reference =
          static_cast<RefPtr *>(cell->references.data)[i].ref;
      if (!reference)
        continue;
      reference->handle.retain();
      if ((afRadius1 == FLT_MAX || reference->position.squaredDistance(
                                         aPoint1) < afRadius1 * afRadius1) &&
          (afRadius2 == FLT_MAX ||
           (afRadius1 == afRadius2 && NiPoint3_operator_eq(&aPoint1, &aPoint2)) ||
           reference->position.squaredDistance(aPoint2) <
               afRadius2 * afRadius2) &&
          apfnEnumFunc(reference, aiEnumData)) {
        UnlockCell(cell->spinLock);
        reference->handle.release();
        return false;
      }
      reference->handle.release();
    }
  }
  UnlockCell(cell->spinLock);
  return true;
}
}   // namespace ns_TESObjectCELL_EnumReferencesCloseToPoint

// @f4 0x1403bc730  shared/tesforms/world/TESObjectCELL.cpp:8227
namespace ns_TESObjectCELL_LineSegmentIntersectsCell {
// Integer bounds of a cell in world units.
struct tagRECT {
    int left;
    int top;
    int right;
    int bottom;
};

// The grid position of an exterior cell.
struct EXTERIOR_DATA {
    int cellX;
    int cellY;
};

bool TES_LineVsRect(const tagRECT& rect, const NiPoint3& start, const NiPoint3& end, NiPoint3& hit);

extern const float real_3f800000;

// Rounds down and converts to a cell index (4096 units per cell).
inline int ToCellIndex(float value)
{
    float whole = static_cast<float>(static_cast<int>(value));
    return static_cast<int>(value - whole >= 0.0f ? whole : whole - real_3f800000) >> 12;
}

// Tests whether value lies between the two bounds, in either order.
inline bool IsBetween(float value, float to, float from)
{
    if (from < to) {
        return value >= from && value <= to;
    }
    return value <= from && value >= to;
}

struct TESObjectCELL {
    uint8_t unk00[0x40];
    uint16_t sCellFlags;
    uint8_t unk42[0x0e];
    EXTERIOR_DATA* pCellData;

    bool TESObjectCELL_LineSegmentIntersectsCell(const NiPoint3& start, const NiPoint3& end);
};

bool TESObjectCELL::TESObjectCELL_LineSegmentIntersectsCell(const NiPoint3& aStartPt, const NiPoint3& aEndPt)
{
    int cellX;
    int cellY;
    if (!(sCellFlags & 1) && pCellData) {
        cellX = pCellData->cellX;
        cellY = pCellData->cellY;
    } else {
        cellX = 0;
        cellY = 0;
    }
    if (ToCellIndex(aStartPt.x) == cellX && ToCellIndex(aStartPt.y) == cellY) {
        return true;
    }
    if (ToCellIndex(aEndPt.x) == cellX && ToCellIndex(aEndPt.y) == cellY) {
        return true;
    }
    NiPoint3 intersectpt;
    tagRECT cellrect;
    cellrect.left = cellX << 12;
    cellrect.bottom = cellY << 12;
    cellrect.right = cellrect.left + 0x1000;
    cellrect.top = cellrect.bottom + 0x1000;
    if (!TES_LineVsRect(cellrect, aStartPt, aEndPt, intersectpt)) {
        return false;
    }
    if (!IsBetween(intersectpt.x, aEndPt.x, aStartPt.x)) {
        return false;
    }
    if (!IsBetween(intersectpt.y, aEndPt.y, aStartPt.y)) {
        return false;
    }
    return true;
}
}   // namespace ns_TESObjectCELL_LineSegmentIntersectsCell

// @f4 0x1403bc8e0  shared/tesforms/world/TESObjectCELL.cpp:8282
namespace ns_TESObjectCELL_GetDistanceFromPoint {
// src: PC_PDB_2019 0x1403bc8e0

class TESWorldSpace;

namespace BGSWaterCollisionManager {
    class AutoWater;
    class BGSWaterUpdateI;
}




struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};




template <class K>
struct BSTScatterTableDefaultHashPolicy {};



template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};


template <class K, class HashPolicy>
class BSTSet : public BSTScatterTableBase<
    BSTScatterTableTraits<
        K,
        void*,
        BSTScatterTableDefaultKVStorage,
        HashPolicy,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, void*, BSTScatterTableDefaultKVStorage> >,
        8
    >
> {
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    bool IsInteriorCell() const { return (sCellFlags & 1) != 0; }
    float GetDistanceFromPoint(const NiPoint3& aPos);

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    union {
        INTERIOR_DATA* pCellData;
        EXTERIOR_DATA* pCellDataExterior;
        INTERIOR_DATA* pCellDataInterior;
    };
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater, BSTSmartPointerIntrusiveRefCount> spAutoWater;
    BSTSet<
        BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI, BSTSmartPointerIntrusiveRefCount>,
        BSTScatterTableDefaultHashPolicy<
            BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI, BSTSmartPointerIntrusiveRefCount>
        >
    > WaterSet;
    BSSpinLock kSpinLock;
    union {
        TESWorldSpace* pWorldSpace;
        uint32_t iTempDataOffset;
    };
    LOADED_CELL_DATA* pLoadedData;
    BGSLightingTemplate* pLightingTemplate;
    uint64_t hVisibilityData;
    uint32_t RootVisibilityCellID;
    uint16_t usVisCalcDate;
    uint16_t usPreCombineDate;
};

// src: PC_PDB_2019 0x1403bc8e0
float TESObjectCELL::GetDistanceFromPoint(const NiPoint3& aPos) {
    float fMinX;
    float fMinY;
    if (!IsInteriorCell() && pCellDataExterior) {
        fMinX = pCellDataExterior->fWorldX;
        fMinY = pCellDataExterior->fWorldY;
    } else {
        fMinX = 0.0f;
        fMinY = 0.0f;
    }

    float fMaxX = fMinX + 4096.0f;
    float fMaxY = fMinY + 4096.0f;
    if (aPos.x < fMinX) {
        if (aPos.y > fMaxY) {
            float dx = aPos.x - fMinX;
            float dy = aPos.y - fMaxY;
            return sqrtf(dx * dx + dy * dy);
        } else if (aPos.y < fMinY) {
            float dx = aPos.x - fMinX;
            float dy = aPos.y - fMinY;
            return sqrtf(dx * dx + dy * dy);
        } else {
            return fMinX - aPos.x;
        }
    } else if (aPos.x > fMaxX) {
        if (aPos.y > fMaxY) {
            float dx = aPos.x - fMaxX;
            float dy = aPos.y - fMaxY;
            return sqrtf(dx * dx + dy * dy);
        } else if (aPos.y < fMinY) {
            float dx = aPos.x - fMaxX;
            float dy = aPos.y - fMinY;
            return sqrtf(dx * dx + dy * dy);
        } else {
            return fMinX - aPos.x;
        }
    } else {
        if (aPos.y > fMaxY) {
            return aPos.y - fMaxY;
        } else if (aPos.y < fMinY) {
            return fMinY - aPos.y;
        } else {
            return 0.0f;
        }
    }
}
}   // namespace ns_TESObjectCELL_GetDistanceFromPoint

// @f4 0x1403bcd10  shared/tesforms/world/TESObjectCELL.cpp:9475
namespace ns_TESObjectCELL_IsDefault {
// addr: 0x1403bcd10
// src: PC_PDB_2019 0x1403bcd10
// src: public symbol name, PC_PDB_2019 0x1403bcd10

class TESFullName {
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual int GetValue();
};

bool ByteAt28HasMaskBitsWith27(const unsigned char* p);
bool TESWorldSpace_CantTravelFrom(void* world);
bool TESWorldSpace_GetCantWaitHere(void* world);
void* ExtraDataList_GetExtraData(void* extraList, unsigned char type);

union CellFlags {
    unsigned char raw;
    struct {
        unsigned char interior : 1;
        unsigned char unknown1 : 1;
        unsigned char unknown2 : 1;
        unsigned char rest : 5;
    } bits;
};

class ExtraDataList;
class TESObjectCELL {
public:
    bool TESObjectCELL_IsDefault();
    char pad0[0x10];
    unsigned int formFlags;
    char pad1[0x20 - 0x14];
    TESFullName sub;
    char pad2[0x40 - 0x28];
    CellFlags cellFlags;
    char pad3[0x48 - 0x41];
    ExtraDataList* extraList;
    char pad4[0x58 - 0x50];
    const unsigned char* pLoaded;
    float fWait;
    char pad5[0x80 - 0x64];
    int loadState;
    char pad6[0xc8 - 0x84];
    void* worldSpace;
};

bool TESObjectCELL::TESObjectCELL_IsDefault()
{
    if (loadState != 0)
        goto fail;
    if (pLoaded) {
        if (ByteAt28HasMaskBitsWith27(pLoaded))
            goto fail;
    }
    bool b = false;
    if (cellFlags.raw & 4)
        b = true;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    bool interior = cellFlags.bits.interior;
    if (interior)
        b = !b;
    if (b)
        goto fail;
    if (!interior) {
        if (worldSpace) {
            if (TESWorldSpace_CantTravelFrom(worldSpace))
                goto fail;
        }
    }
    if (cellFlags.bits.interior) {
        if (formFlags & 0x80000)
            goto fail;
    } else if (worldSpace && TESWorldSpace_GetCantWaitHere(worldSpace)) {
        goto fail;
    }
    if (cellFlags.bits.interior) {
        std::atomic_signal_fence(std::memory_order_seq_cst);
        unsigned char f = cellFlags.raw;
        unsigned char g = f >> 1;
        if ((g & 1) && (g & 1))
            goto fail;
    }
    if (sub.GetValue())
        goto fail;
    if (ExtraDataList_GetExtraData(extraList, 8))
        goto fail;
    if (ExtraDataList_GetExtraData(extraList, 0x56))
        goto fail;
    if (ExtraDataList_GetExtraData(extraList, 3))
        goto fail;
    if (ExtraDataList_GetExtraData(extraList, 7))
        goto fail;
    return 2147483648.0f <= fWait;
fail:
    return false;
}
}   // namespace ns_TESObjectCELL_IsDefault

// @f4 0x1403c0ef0  shared/tesforms/world/TESObjectCELL.cpp:11678
namespace ns_TESObjectCELL_AdjustCoordForNorthRotation {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float nx, float ny, float nz) {
    y = ny;
    z = nz;
    x = nx;
  }
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};
extern void DirectX_XMScalarSinCos(float *sine, float *cosine, float radians);
extern const __m128 DirectX_g_XMNegateX, DirectX_g_XMIdentityR2;
struct Rotation4 {
  __m128 rows[4];
  static Rotation4 aroundZ(float angle) {
    float sine, cosine;
    DirectX_XMScalarSinCos(&sine, &cosine, angle);
    __m128 sinRow = _mm_set_ss(sine);
    __m128 cosRow = _mm_set_ss(cosine);
    cosRow = _mm_unpacklo_ps(cosRow, sinRow);
    Rotation4 value;
    value.rows[0] = cosRow;
    cosRow = _mm_shuffle_ps(cosRow, cosRow, 0xe1);
    value.rows[1] = _mm_mul_ps(cosRow, DirectX_g_XMNegateX);
    value.rows[2] = DirectX_g_XMIdentityR2;
    value.rows[3] = _mm_setr_ps(0, 0, 0, 1);
    return value;
  }
};
struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
  void Set(float nx, float ny, float nz, float nw) {
    x = nx;
    y = ny;
    z = nz;
    w = nw;
  }
  void SetVector(__m128 v) {
    Set(v.m128_f32[0], v.m128_f32[1], v.m128_f32[2], 0.0f);
  }
  float Dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
};
struct NiMatrix3 {
  NiPoint4 rows[3];
  NiMatrix3(const NiMatrix3 &r) {
    _mm_store_ps(&rows[0].x, _mm_load_ps(&r.rows[0].x));
    _mm_store_ps(&rows[1].x, _mm_load_ps(&r.rows[1].x));
    _mm_store_ps(&rows[2].x, _mm_load_ps(&r.rows[2].x));
  }
  void set(const Rotation4 &v) {
    rows[0].SetVector(v.rows[0]);
    rows[1].SetVector(v.rows[1]);
    rows[2].SetVector(v.rows[2]);
  }
  NiPoint3 transposeMultiply(const NiPoint3 &p) const {
    return NiPoint3(rows[0].Dot(p), rows[1].Dot(p), rows[2].Dot(p));
  }
};
extern NiMatrix3 NiMatrix3_IDENTITY;
extern float ExtraDataList_GetNorthRotation(ExtraDataList *);
class TESWorldSpace {
public:
  unsigned char worldData[0x2b8];
  float fNorthRotation;
};
class TESObjectCELL {
public:
  unsigned char formAndLocks[0x40];
  unsigned short sCellFlags, sCellGameFlags;
  unsigned char cCellState;
  bool bAutoWaterLoaded, bCellDetached;
  ExtraDataList *spExtraList;
  unsigned char cellData[0x78];
  TESWorldSpace *pWorldSpace;
  float GetNorthRotation() const {
    return sCellFlags & 1 ? ExtraDataList_GetNorthRotation(spExtraList)
                          : pWorldSpace->fNorthRotation;
  }
  void AdjustCoordForNorthRotation(const NiPoint3 &, NiPoint3 &, bool);
};

// src: PC_PDB_2019 0x1403c0ef0
void TESObjectCELL::AdjustCoordForNorthRotation(const NiPoint3 &aStartCoord,
                                                NiPoint3 &aOutCoord,
                                                bool abClockwise) {
  float rotation = abClockwise ? -1.0f : 1.0f;
  rotation *= GetNorthRotation();
  if (rotation != 0.0f) {
    NiMatrix3 rotmat = NiMatrix3_IDENTITY;
    rotmat.set(Rotation4::aroundZ(-rotation));
    aOutCoord = rotmat.transposeMultiply(aStartCoord);
  } else {
    aOutCoord = aStartCoord;
  }
}
}   // namespace ns_TESObjectCELL_AdjustCoordForNorthRotation

// @f4 0x1403c10f0  shared/tesforms/world/TESObjectCELL.cpp:11713
namespace ns_TESObjectCELL_UpdateSeenDataForPlayerLoc {
struct Point2 {
  float x, y;
  Point2(float a, float b) : x(a), y(b) {}
};
struct TESWorldSpace;
struct TESObjectCELL {
  char formAndCellState[0x40];
  unsigned short cellFlags;
  char cellData[0x86];
  TESWorldSpace *worldSpace;
};
extern unsigned S41_TESObjectCELL;
extern NiPoint3 lastcoord;
extern float TESObjectCELL_fSeenDataUpdateRadius_uValue_str;
extern void SeenData_ShiftCoordToSeenPos(NiPoint3 &position);
extern void TESObjectCELL_UpdateSeenData(TESObjectCELL *cell, const NiPoint3 &position);
extern TESObjectCELL *TESWorldSpace_GetCellFromKey(TESWorldSpace *world, unsigned key);

extern const float real_3f800000;
static int cellCoordinate(float position) {
  float base = static_cast<float>(static_cast<int>(position));
  if (position - base < 0.0f)
    base -= real_3f800000;
  return static_cast<int>(base) >> 12;
}

static unsigned cellKey(int x, unsigned short y) { return (x << 16) | y; }
void TESObjectCELL_UpdateSeenDataForPlayerLoc(const NiPoint3 &aWorldCoord, TESObjectCELL *apParentCell) {
  if (!(S41_TESObjectCELL & 1)) {
    S41_TESObjectCELL |= 1;
    lastcoord.x = FLT_MAX;
    lastcoord.y = FLT_MAX;
    lastcoord.z = FLT_MAX;
  }
  NiPoint3 shiftcoord = aWorldCoord;
  SeenData_ShiftCoordToSeenPos(shiftcoord);
  if (shiftcoord.x == lastcoord.x && shiftcoord.y == lastcoord.y &&
      shiftcoord.z == lastcoord.z)
    return;
  lastcoord = shiftcoord;
  if (!apParentCell)
    return;
  if (!(apParentCell->cellFlags & 1)) {
    TESObjectCELL *pcells[4];
    memset(pcells, 0, sizeof(pcells));
    pcells[0] = apParentCell;
    TESWorldSpace *world = apParentCell->worldSpace;
    if (world) {
      const int column = cellCoordinate(shiftcoord.x);
      const int row = cellCoordinate(shiftcoord.y);
      const int x = static_cast<short>(column);
      const int y = static_cast<short>(row);
      Point2 lower(static_cast<float>(x * 4096), static_cast<float>(y * 4096));
      Point2 upper(lower.x + 4096.0f, lower.y + 4096.0f);
      short dx = 0, dy = 0;
      if (shiftcoord.x - TESObjectCELL_fSeenDataUpdateRadius_uValue_str <= lower.x)
        dx = -1;
      else if (shiftcoord.x + TESObjectCELL_fSeenDataUpdateRadius_uValue_str >= upper.x)
        dx = 1;
      if (shiftcoord.y - TESObjectCELL_fSeenDataUpdateRadius_uValue_str <= lower.y)
        dy = -1;
      else if (shiftcoord.y + TESObjectCELL_fSeenDataUpdateRadius_uValue_str >= upper.y)
        dy = 1;
      int count = 1;
      if (dx)
        pcells[count++] = TESWorldSpace_GetCellFromKey(
            world, cellKey(x + dx, static_cast<unsigned short>(row)));
      if (dy)
        pcells[count++] = TESWorldSpace_GetCellFromKey(
            world, cellKey(x, static_cast<unsigned short>(y + dy)));
      if (dx && dy)
        pcells[count++] = TESWorldSpace_GetCellFromKey(
            world, cellKey(x + dx, static_cast<unsigned short>(y + dy)));
    }
    for (int i = 0; i < 4 && pcells[i]; ++i)
      TESObjectCELL_UpdateSeenData(pcells[i], shiftcoord);
  } else {
    TESObjectCELL_UpdateSeenData(apParentCell, shiftcoord);
  }
}
}   // namespace ns_TESObjectCELL_UpdateSeenDataForPlayerLoc

// @f4 0x1403c8a90  shared/tesforms/world/TESObjectCELL.cpp:5654
extern unsigned char fSmallObjectSize_uValue_str[];
__int64 TESObjectCELL_QueueAttachChild(__int64, __int64, int);
__int64 TESWorldSpace_GetPortalGraph(__int64);
__int64 BSPortalGraph_DetachAlwaysRenderChild(__int64, __int64);

__int64 AttachToStaticOrActorNode(__int64 apCell, __int64 apRef, __int64 apChild)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    unsigned int v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    float v1016;
    unsigned int v1017;
    __int64 v1018;
    __int64 v1031;
    __int64 v1044;
    __int64 v1045;
    unsigned char t9;
    unsigned char t23;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(apCell)) + 208));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(apChild)) + 40));
    v1006 = (__int64)((__int64)(apChild));
    v1007 = (unsigned int)((unsigned int)0);
    v1008 = (__int64)((__int64)(apRef));
    v1009 = (__int64)((__int64)(apCell));
    if (v1004 != (__int64)0) {
        v1010 = (__int64)(*(__int64*)((char*)(v1004) + 448));
        if (v1010 != (__int64)0) {
            v1011 = (unsigned int)((int)3);
            if ((unsigned short)(v1011) < (unsigned short)*(unsigned short*)((char*)(v1010) + 306)) {
                v1012 = (__int64)(*(__int64*)((char*)(v1010) + 296));
                v1013 = (__int64)(*(__int64*)((char*)(v1012) + 24));
                goto LocalL;
            }
        }
    }
    v1013 = (__int64)(v1007);
    LocalL:;
    v1014 = (__int64)(v1007);
    v1015 = (__int64)(((unsigned char)*(unsigned char*)((char*)(v1008) + 26) == (unsigned char)65) ? v1008 : v1014);
    if (v1015 != (__int64)0) {
        if (v1004 == (__int64)0) goto LCopy;
        v1015 = (__int64)(*(__int64*)((char*)(v1004) + 448));
        if (v1015 == (__int64)0) goto LCopy;
        if ((unsigned short)(v1007) >= (unsigned short)*(unsigned short*)((char*)(v1015) + 306)) goto LCopy;
        v1015 = (__int64)(*(__int64*)((char*)(v1015) + 296));
        v1013 = (__int64)(*(__int64*)((char*)(v1015)));
        goto LType;
    }
    t9 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1009) + 64) & (unsigned char)1);
    if (t9 != (unsigned char)0) goto LType;
    v1016 = (float)((float)(*(float*)fSmallObjectSize_uValue_str));
    if (v1016 <= (float)*(float*)((char*)(v1006) + 188)) goto LType;
    if (v1004 != (__int64)0) {
        v1015 = (__int64)(*(__int64*)((char*)(v1004) + 448));
        if (v1015 != (__int64)0) {
            v1017 = (unsigned int)((int)9);
            if ((unsigned short)(v1017) < (unsigned short)*(unsigned short*)((char*)(v1015) + 306)) {
                v1015 = (__int64)(*(__int64*)((char*)(v1015) + 296));
                v1013 = (__int64)(*(__int64*)((char*)(v1015) + 72));
                goto LType;
            }
        }
    }
    LCopy:;
    v1013 = (__int64)(v1007);
    LType:;
    if (v1005 != v1013) {
        v1018 = (__int64)(v1008);
        v1015 = (__int64)TESObjectCELL_QueueAttachChild((__int64)(v1018), (__int64)(v1013), (int)((int)(v1007)));
    }
    if (v1005 == (__int64)0) {
        v1015 = (__int64)(*(__int64*)((char*)(v1009) + 208));
        if (v1015 != (__int64)0) {
            v1015 = (__int64)(*(__int64*)((char*)(v1015) + 440));
            if (v1015 != (__int64)0) goto L1403c8ba9;
        }
        t23 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1009) + 64) & (unsigned char)1);
        if (t23 != (unsigned char)0) goto L1403c8bb4;
        v1031 = (__int64)(*(__int64*)((char*)(v1009) + 200));
        if (v1031 == (__int64)0) goto L1403c8bb4;
        v1015 = (__int64)TESWorldSpace_GetPortalGraph((__int64)(v1031));
        if (v1015 == (__int64)0) goto L1403c8bb4;
        L1403c8ba9:;
        v1044 = (__int64)(v1006);
        v1045 = (__int64)(v1015);
        v1015 = (__int64)BSPortalGraph_DetachAlwaysRenderChild((__int64)(v1045), (__int64)(v1044));
    }
    L1403c8bb4:;
    return (__int64)(v1015);
}

// @f4 0x1403d6950  shared/tesforms/world/TESObjectCELL.cpp:7152
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BuildTeleportDoorsA_operator_call {
#define NIPOINT3OPS_SPECIAL_MEMBERS

class TESWorldSpace;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

template <class T> class NiPointer
{
public:
    NiPointer(const NiPointer& aspObject)
    {
        T* pObject = aspObject.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;   // 0x0
};

// Only the cell flags this function tests; bit 0 marks an interior cell.
class TESObjectCELL
{
public:
    unsigned char pad00[0x40];
    unsigned char cCellFlags;   // 0x40
};

class DoorTeleportData
{
public:
    TESWorldSpace* GetTeleportWorldSpace();
    TESObjectCELL* GetTeleportCell();
    const NiPoint3& GetTeleportPosition();
};

template <class T> class NiTListItem
{
public:
    NiTListItem* pNext;   // 0x0
    NiTListItem* pPrev;   // 0x8
    T item;                 // 0x10
};

template <class T> class NiTPointerList
{
public:
    const T& GetNext(void*& akPos) const
    {
        const T& element = ((NiTListItem<T>*)akPos)->item;
        akPos = ((NiTListItem<T>*)akPos)->pNext;
        return element;
    }
    void* FindPos(const T& element) const
    {
        void* kStart = pHead;
        while (kStart)
        {
            void* kPos = kStart;
            if (element == GetNext(kStart))
                return kPos;
        }
        return 0;
    }
    NiTListItem<T>* pHead;   // 0x0
};

extern TESForm* pJailMarker;

DoorTeleportData* TESObjectREFR_GetTeleport(TESObjectREFR* apRef);                     // TESObjectREFR::GetTeleport
float TESObjectREFR_GetDistanceFromPoint(TESObjectREFR* apRef, const NiPoint3& arPoint);         // TESObjectREFR::GetDistanceFromPoint
unsigned int BSTArray_TESObjectREFR_BSScrapArrayAllocator_Add_NiPointer_TESObjectREFR(BSTArray<TESObjectREFR*, BSScrapArrayAllocator>* apArray, NiPointer<TESObjectREFR> aspRef);   // BSTArray::Add

namespace
{
    struct BuildTeleportDoorsA
    {
        const NiPoint3* pPoint1;                                     // 0x0
        const NiPoint3* pPoint2;                                     // 0x8
        float fRadius1;                                              // 0x10
        float fRadius2;                                              // 0x14
        float* pBestDistance;                                        // 0x18
        TESWorldSpace* pBestWorldSpace;                              // 0x20
        NiPoint3* pBestPosition;                                     // 0x28
        bool (*pFilter)(TESObjectREFR* apRef, void* apData);         // 0x30
        void* pFilterData;                                           // 0x38
        bool bFound;                                                 // 0x40
        BSTArray<TESObjectREFR*, BSScrapArrayAllocator>* pDoors;     // 0x48
        NiTPointerList<TESObjectCELL*>* pCells;                      // 0x50

        BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR>& aspRef) const;
    };

    // src: PC_PDB_2019 0x1403d6950
    BSContainer::ForEachResult BuildTeleportDoorsA::operator()(NiPointer<TESObjectREFR>& aspRef) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        TESObjectREFR* pRef = aspRef.m_pObject;
        if (pRef)
        {
            bool bInRange = true;
            const NiPoint3& rPos = pRef->data.Location;
            if (fRadius1 != FLT_MAX)
            {
                float fDX = rPos.x - pPoint1->x;
                float fDY = rPos.y - pPoint1->y;
                float fDZ = rPos.z - pPoint1->z;
                if (fDX * fDX + fDY * fDY + fDZ * fDZ >= fRadius1 * fRadius1)
                    bInRange = false;
            }
            if (bInRange && fRadius2 != FLT_MAX && (fRadius1 != fRadius2 || *pPoint1 != *pPoint2))
            {
                float fDX = rPos.x - pPoint2->x;
                float fDY = rPos.y - pPoint2->y;
                float fDZ = rPos.z - pPoint2->z;
                if (fDY * fDY + fDX * fDX + fDZ * fDZ >= fRadius2 * fRadius2)
                    bInRange = false;
            }
            if (bInRange)
            {
                if (pFilter(pRef, pFilterData))
                {
                    eResult = BSContainer::Stop;
                    const_cast<BuildTeleportDoorsA*>(this)->bFound = true;
                }
                else
                {
                    TESForm* pBase = (TESForm*)aspRef.m_pObject->data.pObjectReference;
                    if (pBase->cFormType == 0x20 && pBase != pJailMarker)
                    {
                        DoorTeleportData* pTeleport = TESObjectREFR_GetTeleport(aspRef.m_pObject);
                        if (pTeleport)
                        {
                            TESWorldSpace* pWorldSpace = pTeleport->GetTeleportWorldSpace();
                            TESObjectCELL* pCell = pTeleport->GetTeleportCell();
                            if (pCell && !(pCell->cCellFlags & 1))
                                pCell = 0;
                            if (pWorldSpace)
                            {
                                float fScore = FLT_MAX;
                                if (fRadius1 != FLT_MAX)
                                {
                                    float fDiff = fRadius1 - TESObjectREFR_GetDistanceFromPoint(aspRef.m_pObject, *pPoint1);
                                    if (fDiff < FLT_MAX)
                                        fScore = fDiff;
                                }
                                if (fRadius2 != FLT_MAX && fRadius2 != fRadius1)
                                {
                                    float fDiff = fRadius2 - TESObjectREFR_GetDistanceFromPoint(aspRef.m_pObject, *pPoint2);
                                    if (fDiff < fScore)
                                        fScore = fDiff;
                                }
                                if (!pBestWorldSpace || fScore > *pBestDistance)
                                {
                                    *pBestDistance = fScore;
                                    *pBestPosition = pTeleport->GetTeleportPosition();
                                    const_cast<BuildTeleportDoorsA*>(this)->pBestWorldSpace = pWorldSpace;
                                }
                            }
                            else if (pCell)
                            {
                                if (!pCells->FindPos(pCell))
                                    BSTArray_TESObjectREFR_BSScrapArrayAllocator_Add_NiPointer_TESObjectREFR(pDoors, aspRef);
                            }
                        }
                    }
                }
            }
        }
        return eResult;
    }
}
}   // namespace ns_BuildTeleportDoorsA_operator_call
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1403d6de0  shared/tesforms/world/TESObjectCELL.cpp:600
namespace ns_CELLJobs_TransUpdateFunctor_operator_call {
struct NiAVObject;


// src: PDB 1.10.155 - the animated-reference job data read by the functor.
struct AnimatedRefJobData
{
    char pad[0x14];
    unsigned char bAllowTransformUpdates;
};



// src: PDB 1.10.155 - NiTFlags<unsigned __int64, NiAVObject>.
struct NiTFlags
{
    unsigned __int64 Flags;
};

// src: PDB 1.10.155 - NiAVObject vtable slots used by the update pass.
struct NiAVObject
{
    virtual void V00() {}
    virtual void DeleteThis() {}
    virtual void GetRTTI() {}
    virtual void V03() {}
    virtual NiNode* IsNode_2() { return nullptr; }
    virtual void IsSwitchNode() {}
    virtual void IsFadeNode() {}
    virtual void IsMultiBoundNode() {}
    virtual void IsGeometry() {}
    virtual void IsTriStrips() {}
    virtual void IsTriShape() {}
    virtual void IsDynamicTriShape() {}
    virtual void IsSegmentedTriShape() {}
    virtual void IsSubIndexTriShape() {}
    virtual void IsNiGeometry() {}
    virtual void IsNiTriBasedGeom() {}
    virtual void IsNiTriShape() {}
    virtual void IsParticlesGeom() {}
    virtual NiAVObject* IsParticleSystem() { return nullptr; }
    virtual void IsLinesGeom() {}
    virtual void IsLight() {}
    virtual void IsBhkNiCollisionObject() {}
    virtual void IsBhkBlendCollisionObject() {}
    virtual void IsBhkRigidBody() {}
    virtual void IsBhkLimitedHingeConstraint() {}
    virtual void IsbhkNPCollisionObject() {}
    virtual void CreateClone() {}
    virtual void LoadBinary() {}
    virtual void LinkObject() {}
    virtual void RegisterStreamables() {}
    virtual void SaveBinary() {}
    virtual void IsEqual() {}
    virtual void ProcessClone() {}
    virtual void PostLinkObject() {}
    virtual void StreamCanSkip() {}
    virtual void GetStreamableRTTI() {}
    virtual void GetBlockAllocationSize() {}
    virtual void GetGroup() {}
    virtual void SetGroup() {}
    virtual void IsNiControllerManager() {}
    virtual void UpdateControllers() {}
    virtual void PerformOp() {}
    virtual void AttachProperty() {}
    virtual void SetMaterialNeedsUpdate() {}
    virtual void SetDefaultMaterialNeedsUpdateFlag() {}
    virtual void SetAppCulled() {}
    virtual void GetObjectByName() {}
    virtual void SetSelectiveUpdateFlags() {}
    virtual void UpdateDownwardPass() {}
    virtual void UpdateSelectedDownwardPass(NiUpdateData& kUpdateData, int i) {}
    virtual void UpdateRigidDownwardPass(NiUpdateData& kUpdateData, int i) {}
    virtual void UpdateWorldBound() {}
    virtual void UpdateWorldData(NiUpdateData& kUpdateData) {}
    virtual void UpdateTransformAndBounds(NiUpdateData& kUpdateData) {}

    char padNET[0x20];
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    NiTFlags m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};


// src: PDB 1.10.155 - CELLJobs::TransUpdateFunctor holds two references.
struct TransUpdateFunctor
{
    const AnimatedRefJobData& rData;
    NiUpdateData& rUpdateData;
};

// src: PDB 1.10.155 - NiNode::ForEachChild<CELLJobs::TransUpdateFunctor>
extern "C" void __fastcall NiNode_ForEachChild_CELLJobs_TransUpdateFunctor(NiNode* apNode, const TransUpdateFunctor* apFunctor);

// src: PDB 1.10.155 - BSUtilities::HasMorpherController
extern "C" bool __fastcall BSUtilities_HasMorpherController(NiAVObject* apObject);

int CELLJobs_TransUpdateFunctor_operator_call(TransUpdateFunctor* this_, NiAVObject* apObject)
{
    bool update = this_->rData.bAllowTransformUpdates != 0 &&
                  (((unsigned char)(apObject->m_uFlags.Flags >> 2)) & 1) != 0;

    NiNode* node = apObject->IsNode_2();

    if (update && apObject->m_kWorld.m_fScale <= 0.0f)
        update = false;

    if (node != nullptr)
    {
        if (update)
            apObject->UpdateWorldData(this_->rUpdateData);
        NiNode_ForEachChild_CELLJobs_TransUpdateFunctor(node, this_);
        if (update)
            node->UpdateWorldBound();
    }
    else
    {
        if ((apObject->IsParticleSystem() != nullptr ||
             (((unsigned char)(this_->rUpdateData.Flags >> 0x11)) & 1) != 0 &&
                 BSUtilities_HasMorpherController(apObject)) &&
            apObject->m_kWorld.m_fScale > 0.0f)
        {
            unsigned __int64 flags = apObject->m_uFlags.Flags;
            NiUpdateData& rUpdateData = this_->rUpdateData;
            if (((unsigned char)(flags >> 1)) & 1)
            {
                if (((unsigned char)(flags >> 4)) & 1)
                {
                    apObject->UpdateRigidDownwardPass(rUpdateData, 0);
                    apObject->IsParticlesGeom();
                    return BSContainer::Continue;
                }
                apObject->UpdateSelectedDownwardPass(rUpdateData, 0);
            }
            apObject->IsParticlesGeom();
            return BSContainer::Continue;
        }
        if (update)
            apObject->UpdateTransformAndBounds(this_->rUpdateData);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CELLJobs_TransUpdateFunctor_operator_call

// @f4 0x1403de740  shared/tesforms/world/TESObjectCELL.cpp:352
namespace ns_ShouldUpdateAnimatedRef {
class NiRTTI;
class NiTimeController;
class BSFadeNode;

class NiObjectNET
{
public:
    NiTimeController* GetController(const NiRTTI* apRTTI) const;
};

class BSFadeNode : public NiObjectNET
{
public:
    struct FadeUpdateData
    {
        NiPoint3 kPos;
        float fUnk0C;
    };

    unsigned char pad00[0xbc];
    unsigned int uiUnkBC;         // +0xbc
    unsigned char padC0[0x48];
    unsigned long long ullFlags;  // +0x108
    unsigned char pad110[0x8];
    float fUnk118;                // +0x118
    unsigned char ucFadeType;     // +0x11c
    unsigned char pad11D[0x83];
    float fCurrentFade;           // +0x1a0

    bool GetFlag(unsigned int auiBit) const { return ((unsigned char)(ullFlags >> auiBit) & 1) != 0; }
    bool GetNotFlag(unsigned int auiBit) const { return ((unsigned char)(~(ullFlags >> auiBit)) & 1) != 0; }
    bool UpdateFadeAmount(float afUnk, const FadeUpdateData& arData);
};

class TESObjectCELL
{
public:
    unsigned char pad00[0x20];
    unsigned short usFlags;       // +0x20

    bool GetFlag(unsigned int auiBit) const { return (((unsigned short)(usFlags >> auiBit)) & 1) == 1; }
};

class TESObjectREFR
{
public:
    virtual void vfn000(); virtual void vfn001(); virtual void vfn002(); virtual void vfn003();
    virtual void vfn004(); virtual void vfn005(); virtual void vfn006(); virtual void vfn007();
    virtual void vfn008(); virtual void vfn009(); virtual void vfn010(); virtual void vfn011();
    virtual void vfn012(); virtual void vfn013(); virtual void vfn014(); virtual void vfn015();
    virtual void vfn016(); virtual void vfn017(); virtual void vfn018(); virtual void vfn019();
    virtual void vfn020(); virtual void vfn021(); virtual void vfn022(); virtual void vfn023();
    virtual void vfn024(); virtual void vfn025(); virtual void vfn026(); virtual void vfn027();
    virtual void vfn028(); virtual void vfn029(); virtual void vfn030(); virtual void vfn031();
    virtual void vfn032(); virtual void vfn033(); virtual void vfn034(); virtual void vfn035();
    virtual void vfn036(); virtual void vfn037(); virtual void vfn038(); virtual void vfn039();
    virtual void vfn040(); virtual void vfn041(); virtual void vfn042(); virtual void vfn043();
    virtual void vfn044(); virtual void vfn045(); virtual void vfn046(); virtual void vfn047();
    virtual void vfn048(); virtual void vfn049(); virtual void vfn050(); virtual void vfn051();
    virtual void vfn052(); virtual void vfn053(); virtual void vfn054(); virtual void vfn055();
    virtual void vfn056(); virtual void vfn057(); virtual void vfn058(); virtual void vfn059();
    virtual void vfn060(); virtual void vfn061(); virtual void vfn062(); virtual void vfn063();
    virtual void vfn064(); virtual void vfn065(); virtual void vfn066(); virtual void vfn067();
    virtual void vfn068(); virtual void vfn069(); virtual void vfn070(); virtual void vfn071();
    virtual void vfn072(); virtual void vfn073(); virtual void vfn074(); virtual void vfn075();
    virtual void vfn076(); virtual void vfn077(); virtual void vfn078(); virtual void vfn079();
    virtual void vfn080(); virtual void vfn081(); virtual void vfn082(); virtual void vfn083();
    virtual void vfn084(); virtual void vfn085(); virtual void vfn086(); virtual void vfn087();
    virtual void vfn088(); virtual void vfn089(); virtual void vfn090(); virtual void vfn091();
    virtual void vfn092(); virtual void vfn093(); virtual void vfn094(); virtual void vfn095();
    virtual void vfn096(); virtual void vfn097(); virtual void vfn098(); virtual void vfn099();
    virtual void vfn100(); virtual void vfn101(); virtual void vfn102(); virtual void vfn103();
    virtual void vfn104(); virtual void vfn105(); virtual void vfn106(); virtual void vfn107();
    virtual void vfn108(); virtual void vfn109(); virtual void vfn110(); virtual void vfn111();
    virtual void vfn112(); virtual void vfn113(); virtual void vfn114(); virtual void vfn115();
    virtual void vfn116(); virtual void vfn117(); virtual void vfn118(); virtual void vfn119();
    virtual void vfn120(); virtual void vfn121(); virtual void vfn122(); virtual void vfn123();
    virtual void vfn124(); virtual void vfn125(); virtual void vfn126(); virtual void vfn127();
    virtual void vfn128(); virtual void vfn129(); virtual void vfn130(); virtual void vfn131();
    virtual void vfn132(); virtual void vfn133(); virtual void vfn134(); virtual void vfn135();
    virtual void vfn136(); virtual void vfn137(); virtual void vfn138(); virtual void vfn139();
    virtual BSFadeNode* Get3D() const; // +0x460 (slot 140)

    unsigned char pad08[0xe8];
    TESObjectCELL* pParentCell; // +0xf0
};

class NiTimeController
{
public:
    unsigned char pad00[0x90];
    TESObjectREFR* pRef; // +0x90
};

struct CameraData
{
    unsigned char pad00[0xa0];
    NiPoint3 kPos;          // +0xa0
    unsigned char padAC[0xe8];
    float fUnk194;          // +0x194
};

extern "C" CameraData* Main_WorldRootCamera();
extern "C" float BSFadeNode_fFadeDistanceOverride;
extern "C" unsigned char bUseAttachRefController_uValue_str;
extern "C" NiRTTI BSAttachRefController_ms_RTTI;

namespace {
// src: PC_PDB_2019 0x1403de740
bool ShouldUpdateAnimatedRef(const TESObjectREFR& arRef, BSFadeNode& arFadeNode)
{
    bool bResult = false;

    if (arFadeNode.GetFlag(28) || arFadeNode.GetFlag(25))
    {
        bResult = true;
    }
    else
    {
        if (arFadeNode.GetFlag(42))
        {
            bResult = arFadeNode.fCurrentFade > 0.0f;
        }
        else if (arFadeNode.GetNotFlag(40))
        {
            if (arFadeNode.uiUnkBC == 0)
            {
                bResult = true;
            }
            else
            {
                if (arFadeNode.ucFadeType != 6 || BSFadeNode_fFadeDistanceOverride != -1.0f)
                {
                    CameraData* pCam = Main_WorldRootCamera();
                    BSFadeNode::FadeUpdateData kData;
                    kData.kPos.x = pCam->kPos.x;
                    kData.kPos.y = pCam->kPos.y;
                    kData.kPos.z = pCam->kPos.z;
                    kData.fUnk0C = pCam->fUnk194;
                    arFadeNode.UpdateFadeAmount(arFadeNode.fUnk118, kData);
                }
                bResult = arFadeNode.fCurrentFade > 0.0f;
            }
        }
        else if (arFadeNode.uiUnkBC == 0)
        {
            bResult = true;
        }

        if (!bResult)
        {
            TESObjectCELL* pCell = arRef.pParentCell;
            if ((pCell ? pCell->GetFlag(13) : false) && bUseAttachRefController_uValue_str)
            {
                NiTimeController* pCtrl = arFadeNode.GetController(&BSAttachRefController_ms_RTTI);
                if (pCtrl)
                {
                    BSFadeNode* pParent3D = pCtrl->pRef->Get3D();
                    if (pParent3D)
                        bResult = ShouldUpdateAnimatedRef(*pCtrl->pRef, *pParent3D);
                }
            }
        }
    }

    return bResult;
}
}
}   // namespace ns_ShouldUpdateAnimatedRef
