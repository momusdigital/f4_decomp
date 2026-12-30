// Functions of shared/tesforms/world/TESWorldSpace in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiMatrix3.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <string.h>
#include "BSSimpleList.h"
#include "Setting.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <new>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include <float.h>
#include "shared/FormFactoryBase.h"
#include "TESObjectREFR.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "OBJ_REFR.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/TESClimate.h"
#include "types/BGSLightingTemplate.h"
#include "types/TESWaterForm.h"
#include "types/BGSEncounterZone.h"
#include "types/BGSLocation.h"
#include "types/BGSMusicType.h"
#include "types/TESFullName.h"
#include "types/TESTexture.h"
#include "types/BSPortalGraph.h"
#include "types/BSMultiBound.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/WORLD_MAP_DATA.h"

// @f4 0x140490b10  shared/tesforms/world/TESWorldSpace.cpp:1577
namespace ns_TESWorldSpace_CreateDuplicateForm {
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class TESObjectCELL;

template <class Key, class T>
struct BSTScatterTableEntry
{
    Key key;
    T value;
    BSTScatterTableEntry* pNext;
};

void BSTScatterTableKernel_NoOpFunctor_int_TESObjectCELL(const int& arKey, TESObjectCELL* const& arValue);

struct BSTDefaultScatterTable;

template <class Key, class T, class Table>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, T> Entry;

    class iterator
    {
    public:
        iterator(Entry* apTable, uint32_t auiSize) : pCur(0), pEnd(0)
        {
            if (apTable)
            {
                pCur = apTable;
                pEnd = apTable + auiSize;
                while (pCur < pEnd ? !pCur->pNext : false)
                    ++pCur;
            }
        }
        iterator(Entry* apEnd) : pCur(apEnd), pEnd(0) {}
        iterator& operator++()
        {
            do
            {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
        bool operator!=(const iterator& arRhs) const { return pCur != arRhs.pCur; }
        Entry* operator->() const { return pCur; }

        Entry* pCur;
        Entry* pEnd;
    };

    iterator begin() { return iterator(pEntries, uiCapacity); }
    iterator end() { return iterator(pEntries ? pEntries + uiCapacity : 0); }

    __forceinline void Clear()
    {
        if (pEntries)
        {
            uint32_t uiCount = uiCapacity;
            Entry* pEntry = pEntries;
            if (uiCount)
            {
                do
                {
                    --uiCount;
                    if (pEntry->pNext)
                    {
                        BSTScatterTableKernel_NoOpFunctor_int_TESObjectCELL(pEntry->key, pEntry->value);
                        pEntry->pNext = 0;
                    }
                    ++pEntry;
                } while (uiCount);
            }
            Entry* pOld = pEntries;
            GetMemoryManager().Deallocate(pOld, false);
            uiCapacity = 0;
            pEntries = 0;
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

    uint64_t uiPad0;
    uint32_t uiPad8;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    Entry* pSentinel;
    uint64_t uiPad20;
    Entry* pEntries;
};

class TESWorldSpace;

class TESFileArray;
class TESForm
{
public:
    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered(bool abAltered);

    TESFileArray* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESObjectCELL : public TESForm
{
public:
    void AssignPersistentRefsToCellsInWorld(TESWorldSpace* apWorld);
};

class TESWorldSpace : public TESForm
{
public:
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    bool AddCell(TESObjectCELL* apCell);

    char pad20[0x40 - 0x20];
    BSTHashMap<int, TESObjectCELL*, BSTDefaultScatterTable> CellMap;
    TESObjectCELL* pPersistentCell;
};

TESForm* TESWorldSpace::CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap)
{
    MemoryContextScope context(0x68);
    TESWorldSpace* pNewWorld = dynamic_cast<TESWorldSpace*>(TESForm::CreateDuplicateForm(abCreateEditorID, apCopyMap));
    pNewWorld->CellMap.Clear();
    for (BSTHashMap<int, TESObjectCELL*, BSTDefaultScatterTable>::iterator it = CellMap.begin(), e = CellMap.end(); it != e; ++it)
    {
        TESObjectCELL* pCell = it.pCur ? it->value : 0;
        if (pCell)
        {
            TESObjectCELL* pNewCell = dynamic_cast<TESObjectCELL*>(pCell->CreateDuplicateForm(false, apCopyMap));
            if (pNewCell)
            {
                pNewCell->SetAltered(true);
                pNewWorld->AddCell(pNewCell);
            }
        }
    }
    if (pPersistentCell)
    {
        TESObjectCELL* pNewCell = dynamic_cast<TESObjectCELL*>(pPersistentCell->CreateDuplicateForm(false, apCopyMap));
        if (pNewCell)
        {
            pNewWorld->pPersistentCell = pNewCell;
            pNewCell->SetAltered(true);
        }
    }
    if (pNewWorld->pPersistentCell)
        pNewWorld->pPersistentCell->AssignPersistentRefsToCellsInWorld(pNewWorld);
    return pNewWorld;
}
}   // namespace ns_TESWorldSpace_CreateDuplicateForm

// @f4 0x140491910  shared/tesforms/world/TESWorldSpace.cpp:1292
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESWorldSpace_InitItemImpl {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

template <class T, class Alloc, unsigned N> class BSTObjectArena : private Alloc
{
  public:
    struct Page
    {
        T entries[N];
        Page* next;
    };
    Page* head;
    Page** next;
    Page* tail;
    Page* freePages;
    T* endPos;
    T* beginPos;
    unsigned size;
    BSTObjectArena() : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0), size(0) {}
    ~BSTObjectArena();
    struct Iterator
    {
        T* value;
        Page* page;
        Iterator(T* value, Page* page) : value(value), page(page) {}
        Iterator(const Iterator& rhs) : value(rhs.value), page(rhs.page) {}
        void advance()
        {
            ++value;
            if (value >= page->entries + N)
            {
                page = page->next;
                if (page)
                    value = page->entries;
            }
        }
    };
    Iterator end() const
    {
        T* current = endPos;
        if (tail && current >= tail->entries + N && tail->next)
            current = tail->next->entries;
        return Iterator(current, 0);
    }
    Iterator begin() const { return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head); }
};

typedef BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> DoorArena;
class TESObjectCELL : public TESForm
{
  public:
    void BuildTeleportDoorList(DoorArena&);
};
class TESWorldSpace;
class BGSTerrainManager
{
  public:
    BGSTerrainManager(TESWorldSpace*);
    char terrainState[0x100];
};
class TESFile;
extern TESFile* TESForm_GetFile(const TESForm*, int);
extern void TESForm_AddCompileIndex(unsigned&, TESFile*);
extern TESForm* TESForm_GetFormByNumericID(unsigned);
extern void TESForm_SetInitialized(TESForm*, bool);
extern void TESForm_InitItem(TESForm*);
extern __declspec(thread) unsigned etMemContextS;
class AutoMemoryContext
{
    unsigned previous;

  public:
    AutoMemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemoryContext() { etMemContextS = previous; }
};
typedef BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> DoorCache;
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> DoorAllocator;
static inline void Clear(DoorCache& cache)
{
    if (cache.QBuffer())
    {
        cache.Deallocate();
        cache.size = 0;
    }
}
static inline void Reserve(DoorCache& cache, unsigned count)
{
    unsigned capacity = cache.QAllocSize();
    cache.SetAllocSize(DoorAllocator(&cache), capacity, count, sizeof(TESObjectREFR*));
}
static inline void Append(DoorCache& cache, TESObjectREFR* door)
{
    unsigned capacity = cache.QAllocSize();
    unsigned index = cache.AddUninitialized(DoorAllocator(&cache), capacity, sizeof(TESObjectREFR*));
    if (index != ~0u)
    {
        TESObjectREFR** slot = static_cast<TESObjectREFR**>(cache.QBuffer()) + index;
        if (slot)
            new (slot) TESObjectREFR*(door);
    }
}
struct CellMapData
{
    struct Entry
    {
        int key;
        TESObjectCELL* value;
        Entry* next;
    };
    char hashState[0xc];
    unsigned capacity;
    char scatterState[0x18];
    Entry* entries;
    static bool IsEmpty(Entry* current, Entry* limit) { return current < limit && !current->next; }
    struct Iterator
    {
        Entry* current;
        Entry* limit;
        void SkipEmpty()
        {
            while (IsEmpty(current, limit))
                ++current;
        }
        void advance()
        {
            ++current;
            SkipEmpty();
        }
    };
    Iterator begin() const
    {
        Iterator i = {0, 0};
        if (entries)
        {
            i.current = entries;
            i.limit = entries + capacity;
            i.SkipEmpty();
        }
        return i;
    }
    Entry* end() const { return entries ? entries + capacity : 0; }
};
class TESWorldSpace : public TESForm, public TESFullName, public TESTexture
{
  public:
    CellMapData CellMap;
    TESObjectCELL* pPersistentCell;
    BGSTerrainManager* pTerrainManager;
    TESClimate* pClimate;
    unsigned char cFlags;
    unsigned short sParentUseFlags;
    char worldData[0x148 - 0x8c];
    DoorCache TeleportDoorCache;
    char portalData[0x188 - 0x160];
    TESWorldSpace* pParentWorld;
    BGSLightingTemplate* pLightingTemplate;
    TESWaterForm* pWorldWater;
    TESWaterForm* pLODWater;
    char mapData[0x1d0 - 0x1a8];
    BGSMusicType* pMusicType;
    char offsetData[0x228 - 0x1d8];
    BGSEncounterZone* pEncounterZone;
    BGSLocation* pLocation;
    void InitItemImpl() override;
    TESForm* Resolve(unsigned& id)
    {
        TESForm_AddCompileIndex(id, TESForm_GetFile(this, -1));
        return TESForm_GetFormByNumericID(id);
    }
    template <class T> void ResolveTyped(T*& field, unsigned& id)
    {
        id = static_cast<unsigned>(reinterpret_cast<size_t>(field));
        if (id)
        {
            T* resolved = dynamic_cast<T*>(Resolve(id));
            if (!resolved)
                GetFormEditorIDLength();
            field = resolved;
        }
    }
};
// src: PC_PDB_2019 0x140491910
void TESWorldSpace::InitItemImpl()
{
    AutoMemoryContext context(0x68);
    if (!static_cast<bool>((iFormFlags >> 3) & 1))
    {
        unsigned tempint;
        ResolveTyped(pClimate, tempint);
        tempint = static_cast<unsigned>(reinterpret_cast<size_t>(pLightingTemplate));
        if (tempint)
        {
            TESForm* f = Resolve(tempint);
            if (f && f->cFormType == 0x70)
                pLightingTemplate = static_cast<BGSLightingTemplate*>(f);
            else
                pLightingTemplate = 0;
        }
        ResolveTyped(pEncounterZone, tempint);
        tempint = static_cast<unsigned>(reinterpret_cast<size_t>(pLocation));
        if (tempint)
        {
            TESForm* f = Resolve(tempint);
            if (f && f->cFormType == 0x6b)
                pLocation = static_cast<BGSLocation*>(f);
            else
            {
                GetFormEditorIDLength();
                pLocation = 0;
            }
        }
        ResolveTyped(pWorldWater, tempint);
        ResolveTyped(pLODWater, tempint);
        ResolveTyped(pMusicType, tempint);
        tempint = static_cast<unsigned>(reinterpret_cast<size_t>(pParentWorld));
        if (tempint)
        {
            TESWorldSpace* parent = dynamic_cast<TESWorldSpace*>(Resolve(tempint));
            if (!parent)
                GetFormEditorIDLength();
            pParentWorld = parent;
            if (!parent)
                sParentUseFlags = 0;
        }
        TESForm_SetInitialized(this, true);
    }
    pTerrainManager =
        new (MemoryManager::Instance().Allocate(sizeof(BGSTerrainManager), 0, false)) BGSTerrainManager(this);
    CellMapData::Iterator it = CellMap.begin();
    CellMapData::Entry* end = CellMap.end();
    for (; it.current != end; it.advance())
        if (it.current && it.current->value)
            TESForm_InitItem(it.current->value);
    TESObjectCELL* cell = pPersistentCell;
    if (cell)
    {
        if (!static_cast<bool>((cell->iFormFlags >> 3) & 1))
            TESForm_InitItem(cell);
        DoorArena doors;
        cell->BuildTeleportDoorList(doors);
        Clear(TeleportDoorCache);
        Reserve(TeleportDoorCache, doors.size);
        DoorArena::Iterator door = doors.begin();
        DoorArena::Iterator last = doors.end();
        for (; door.value != last.value; door.advance())
            Append(TeleportDoorCache, *door.value);
    }
}
}   // namespace ns_TESWorldSpace_InitItemImpl
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140492870  shared/tesforms/world/TESWorldSpace.cpp:2077
namespace ns_TESWorldSpace_UnLoadCell {
// addr: 0x140492870
// src: reasoned; PC_PDB_2019 0x140492870 (TESWorldSpace::UnLoadCell)

struct TESForm;
struct TESFile;
struct TESObjectCELL;
struct TESDataHandler;
struct BGSSaveLoadGame;
struct BGSLargeRefData;

extern __declspec(thread) unsigned int etMemContextS;

struct ContextGuard
{
    unsigned int saved;
    ContextGuard(unsigned int id) : saved(etMemContextS) { etMemContextS = id; }
    ~ContextGuard() { etMemContextS = saved; }
};

struct TESWorldSpace
{
    char pad0[0x258];
    char largeRefData[8];
    void TESWorldSpace_UnLoadCell(TESObjectCELL* apCell);
};

struct TESObjectCELL
{
    virtual void Destroy(unsigned int auiFlags);
    char pad8[0x14 - 8];
    unsigned int iFormID;
    char pad18[0x40 - 0x18];
    unsigned char cCellFlags;
    char pad41[0xc8 - 0x41];
    TESWorldSpace* pWorldSpace;
};

void BGSLargeRefData_DemoteLargeRefsForCell(void* apLargeRefData, TESObjectCELL* apCell);
TESFile* TESForm_GetFile(TESObjectCELL* apForm, int aiIndex);
bool TESFile_GetMaster(const TESFile* apFile);
bool TESDataHandler_IsFormIDCreated(TESDataHandler* apHandler, unsigned int aiFormID);
void BGSSaveLoadGame_UnloadForm(BGSSaveLoadGame* apSaveLoad, TESObjectCELL* apForm, bool abFlag);
void TESWorldSpace_ReleaseCell(TESWorldSpace* apWorld, TESObjectCELL* apCell);

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern BGSSaveLoadGame* pSaveLoadGame;

void TESWorldSpace::TESWorldSpace_UnLoadCell(TESObjectCELL* apCell)
{
    ContextGuard guard(0x67);
    if (apCell)
    {
        TESWorldSpace* pWorld = (apCell->cCellFlags & 1) ? 0 : apCell->pWorldSpace;
        if (pWorld == this)
        {
            BGSLargeRefData_DemoteLargeRefsForCell(largeRefData, apCell);
            TESFile* pFile = TESForm_GetFile(apCell, -1);
            if (!pFile || TESFile_GetMaster(pFile))
            {
                if (!TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, apCell->iFormID))
                    BGSSaveLoadGame_UnloadForm(pSaveLoadGame, apCell, false);
                TESWorldSpace_ReleaseCell(this, apCell);
                apCell->Destroy(1);
            }
        }
    }
}
}   // namespace ns_TESWorldSpace_UnLoadCell

// @f4 0x140492950  shared/tesforms/world/TESWorldSpace.cpp:1868
namespace ns_TESWorldSpace_GetExtCellDataFromFileByEditorID {
// src: FO3 world-cell editor-ID grid-search reference. Target file/grid layouts, coordinate floor conversion, CELL63 and heap/TLS bindings recovered from FO4.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};
extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);void MemoryManager_Deallocate(void*,bool);};extern Heap MemoryManager_Instance_cbuffer;
inline void* Allocate(size_t n){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(n,0,false);}inline void Free(void* p){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(p,false);}
struct File{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;void* field1d0;void* field1d8;void* field1e0;void* field1e8;void* field1f0;void* field1f8;void* field200;void* field208;void* field210;void* field218;void* field220;void* field228;void* field230;void* field238;void* field240;void* field248;void* field250;void* field258;void* field260;void* field268;void* field270;void* field278;void* field280;void* field288;void* field290;void* field298;void* field2a0;void* field2a8;void* field2b0;int chunkSize;File* TESFile_GetThreadSafeFile(unsigned);void TESFile_SetOffset(unsigned);unsigned TESFile_GetTESForm();unsigned TESFile_GetTESChunk();void TESFile_GetChunkData_char(void*);};
struct Grid{unsigned* offsets;void* field8;float minX,minY,maxX,maxY;unsigned base;};struct FileList{void* data;unsigned count;};
inline int Coordinate(float value){float integer=(float)(int)value;if(!(value-integer>=0.f))integer-=1.f;return (int)integer>>12;}
struct TESWorldSpace{void* field0;FileList* sources;File* TESForm_GetFile(unsigned);Grid* TESWorldSpace_GetOffsetData(File*);int TESWorldSpace_GetIndexForCellCoord(File*,int,int);bool TESWorldSpace_GetExtCellDataFromFileByEditorID(const char*,int*,int*);};
bool TESWorldSpace::TESWorldSpace_GetExtCellDataFromFileByEditorID(const char* apCellID,int* aiOutX,int* aiOutY){Tag tag(0x68);unsigned count=sources?sources->count:0;for(unsigned i=0;i<count;++i){File* file=TESForm_GetFile(i)->TESFile_GetThreadSafeFile(0x4000);Grid* grid=TESWorldSpace_GetOffsetData(file);if(!grid)continue;int x=Coordinate(grid->minX);int startY=Coordinate(grid->minY);int endX=Coordinate(grid->maxX);int endY=Coordinate(grid->maxY);for(;x<=endX;++x){for(int y=startY;y<=endY;++y){int index=TESWorldSpace_GetIndexForCellCoord(file,x,y);if(index==-1)continue;unsigned offset=grid->offsets[(unsigned)index];if(!offset)continue;file->TESFile_SetOffset(offset+grid->base);if(file->TESFile_GetTESForm()!=63)continue;if(file->TESFile_GetTESChunk()!=0x44494445)continue;int bytes=file->chunkSize+1;char* buffer=(char*)Allocate(bytes);memset(buffer,0,bytes);file->TESFile_GetChunkData_char(buffer);if(_stricmp(buffer,apCellID)!=0){Free(buffer);continue;}*aiOutX=x;*aiOutY=y;Free(buffer);return true;}}}return false;}
}   // namespace ns_TESWorldSpace_GetExtCellDataFromFileByEditorID

// @f4 0x140493070  shared/tesforms/world/TESWorldSpace.cpp:2352
namespace ns_TESWorldSpace_GetTerrainManager {
class TESWorldSpace;

// The terrain and LOD manager of a world space.  src: PC_PDB_2019 (size 0x100)
class BGSTerrainManager
{
public:
    BGSTerrainManager(TESWorldSpace* apWorld);         // 0x1407c0ec0

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pv) { MemoryManager::Instance().Deallocate(pv, false); }

    char cData[0x100];
};

// A world space; only what this function reads is declared.  src: PC_PDB_2019 (names and offsets)
class TESWorldSpace
{
public:
    // What a child world space takes from its parent: one bit each in sParentUseFlags.
    enum PARENT_USE_FLAG
    {
        PARENT_USE_LAND = 0,
        PARENT_USE_LOD = 1,
        PARENT_USE_MAP = 2,
        PARENT_USE_WATER = 3,
        PARENT_USE_CLIMATE = 4,
        PARENT_USE_IMAGE_SPACE = 5,
        PARENT_USE_SKY_CELL = 6
    };

    BGSTerrainManager* GetTerrainManager(bool abAllowCreate);

    // The parent world when this one takes eFlag's data from it (or for a flag out of range), else null. The game
    // keeps a copy at 0x1404935a0 and inlines it here.
    TESWorldSpace* GetParentWorld(PARENT_USE_FLAG eFlag) const
    {
        if (pParentWorld && static_cast<uint32_t>(eFlag) <= PARENT_USE_SKY_CELL && !(sParentUseFlags & static_cast<uint8_t>(1 << eFlag)))
            return 0;
        return pParentWorld;
    }

    char cFormData[0x78];                               // 0x00 TESForm, TESFullName, TESTexture, CellMap, pPersistentCell
    BGSTerrainManager* pTerrainManager;                 // 0x78
    char cClimateData[0x8A - 0x80];                     // 0x80 pClimate, cFlags
    uint16_t sParentUseFlags;                           // 0x8A
    char cWorldData[0x188 - 0x8C];                      // 0x8C cWorldFlags ... spPortalSharedNode
    TESWorldSpace* pParentWorld;                        // 0x188
};

// src: PC_PDB_2019 0x140493070
// The terrain manager of the top world this one takes its LOD data from; created there on request.
BGSTerrainManager* TESWorldSpace::GetTerrainManager(bool abAllowCreate)
{
    TESWorldSpace* pWorld = this;
    while (pWorld->GetParentWorld(PARENT_USE_LOD))
        pWorld = pWorld->GetParentWorld(PARENT_USE_LOD);
    if (abAllowCreate && !pWorld->pTerrainManager)
        pWorld->pTerrainManager = new BGSTerrainManager(pWorld);
    return pWorld->pTerrainManager;
}
}   // namespace ns_TESWorldSpace_GetTerrainManager

// @f4 0x1404937f0  shared/tesforms/world/TESWorldSpace.cpp:2655
namespace ns_TESWorldSpace_ClearSharableData {
// src: PC_PDB_2019 0x1404937f0
// Shared/TESForms/World/TESWorldSpace.cpp


class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);

    void* pData;  // 0x00
};

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~BSMemoryContext()
    {
        etMemContextS = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};


class TESTexture : public BaseFormComponent
{
public:
    BSFixedString name;  // 0x08
};




class TESWorldSpace : public TESForm, public TESFullName, public TESTexture
{
public:
    void ClearSharableData();

    uint64_t unk40;  // 0x40
    uint64_t unk48;  // 0x48
    uint64_t unk50;  // 0x50
    uint64_t CellMap_pTerminator;  // 0x58
    uint64_t unk60;  // 0x60
    uint64_t CellMap_pTable;  // 0x68
    uint64_t pPersistentCell;  // 0x70
    uint64_t pTerrainManager;  // 0x78
    TESClimate* pClimate;  // 0x80
    uint64_t unk88;  // 0x88
    uint64_t unk90;  // 0x90
    uint64_t unk98;  // 0x98
    uint64_t unkA0;  // 0xA0
    uint64_t unkA8;  // 0xA8
    uint64_t FixedPersistentRefMap_pTerminator;  // 0xB0
    uint64_t unkB8;  // 0xB8
    uint64_t FixedPersistentRefMap_pTable;  // 0xC0
    uint64_t MobilePersistentRefs_pBuffer;  // 0xC8
    uint64_t unkD0;  // 0xD0
    uint64_t unkD8;  // 0xD8
    uint64_t unkE0;  // 0xE0
    uint64_t unkE8;  // 0xE8
    uint64_t unkF0;  // 0xF0
    uint64_t OverlappedMultiboundMap_pTerminator;  // 0xF8
    uint64_t unk100; // 0x100
    uint64_t OverlappedMultiboundMap_pTable; // 0x108
    uint64_t pSkyCell; // 0x110
    uint64_t unk118; // 0x118
    uint64_t unk120; // 0x120
    uint64_t unk128; // 0x128
    uint64_t LocationMap_pTerminator; // 0x130
    uint64_t unk138; // 0x138
    uint64_t LocationMap_pTable; // 0x140
    uint64_t TeleportDoorCache_pBuffer; // 0x148
    uint64_t unk150; // 0x150
    uint64_t unk158; // 0x158
    uint64_t spPortalGraph_m_pObject; // 0x160
    uint64_t pMultiboundRefMap; // 0x168
    uint64_t pRefMultiboundMap; // 0x170
    uint64_t spMultiboundNode_m_pObject; // 0x178
    uint64_t spPortalSharedNode_m_pObject; // 0x180
    uint64_t pParentWorld; // 0x188
    uint64_t pLightingTemplate; // 0x190
    TESWaterForm* pWorldWater;  // 0x198
    TESWaterForm* pLODWater;    // 0x1A0
    float fLODWaterHeight;      // 0x1A8
    WORLD_MAP_DATA WorldMapData;  // 0x1AC
    uint32_t WorldMapOffsetData_fMapScale;  // 0x1BC
    uint32_t WorldMapOffsetData_fMapOffsetX;  // 0x1C0
    uint32_t WorldMapOffsetData_fMapOffsetY;  // 0x1C4
    uint32_t WorldMapOffsetData_fMapOffsetZ;  // 0x1C8
    uint32_t unk1CC;  // 0x1CC
    BGSMusicType* pMusicType;  // 0x1D0
    uint64_t MinimumCoords;  // 0x1D8
    uint64_t MaximumCoords;  // 0x1E0
    uint64_t unk1E8;  // 0x1E8
    uint64_t unk1F0;  // 0x1F0
    uint64_t OffsetDataMap_m_ppkHashTable;  // 0x1F8
    uint64_t unk200;  // 0x200
    BSFixedString cEditorID;  // 0x208
    uint64_t unk210;  // 0x210
    float fDefaultLandHeight;   // 0x218
    float fDefaultWaterHeight;  // 0x21C
};

void TESWorldSpace::ClearSharableData()
{
    fDefaultLandHeight = -2048.0f;
    pClimate = 0;
    pWorldWater = 0;
    pLODWater = 0;
    fLODWaterHeight = 0.0f;
    fDefaultWaterHeight = 0.0f;

    {
        BSMemoryContext context(0x62);
        TESTexture::name = 0;
    }

    memset(&WorldMapData, 0, sizeof(WorldMapData));
}
}   // namespace ns_TESWorldSpace_ClearSharableData

// @f4 0x140493f20  shared/tesforms/world/TESWorldSpace.cpp:3024
namespace ns_TESWorldSpace_AddCell {
extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetNewEntry();

    template <class T>
    int SetAtIfNotPresent(Entry* table, unsigned int hash, const Key& key, const T& value, Value& previous);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14049a2a0
template <class Traits>
template <class T>
int BSTScatterTableKernel<Traits>::SetAtIfNotPresent(Entry* table, unsigned int hash, const Key& key, const T& value, Value& previous)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return 1;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                previous = current->GetValue();
                return -1;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return 1;
        }
        return 0;
    }
    return 0;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    template <class T>
    __forceinline bool SetAtIfNotPresent(const typename Kernel::Key& key, const T& value, typename Kernel::Value& previous)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        int result;
        while (!(result = Kernel::SetAtIfNotPresent(this->entries, hash, key, value, previous)))
            Rehash();
        return result == 1;
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    template <class T>
    bool SetAtIfNotPresent(const K& key, const T& value, V& previous) { return table.SetAtIfNotPresent(key, value, previous); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class TESWorldSpace;

class TESObjectCELL : public TESForm {
public:
    bool IsInterior() const { return sCellFlags & 1; }
    bool GetPersistentCell() const;
    void GetDataXandY(int& ariCellX, int& ariCellY) const;
    void SetWorldSpace(TESWorldSpace* apWorldSpace);

    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
};

class TESWorldSpace {
public:
    bool AddCell(TESObjectCELL* apCell);

    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t TextureName_pData;
    BSTHashMap<int, TESObjectCELL*, BSTDefaultScatterTable> CellMap;
    TESObjectCELL* pPersistentCell;
};

extern BSSpinLock CellMapLock;

// src: PC_PDB_2019 0x140493f20
bool TESWorldSpace::AddCell(TESObjectCELL* apCell)
{
    AutoMemContext context(0x68);

    if (!apCell || apCell->IsInterior())
        return false;

    if (apCell->GetPersistentCell()) {
        if (pPersistentCell)
            return false;
        pPersistentCell = apCell;
    } else {
        BSAutoLock<BSSpinLock> lock(CellMapLock);
        int icellx;
        int icelly;
        apCell->GetDataXandY(icellx, icelly);
        int key = (static_cast<int16_t>(icellx) << 16) | static_cast<uint16_t>(icelly);
        TESObjectCELL* pprev;
        if (!CellMap.SetAtIfNotPresent(key, apCell, pprev))
            return false;
    }

    apCell->SetWorldSpace(this);
    return true;
}
}   // namespace ns_TESWorldSpace_AddCell

// @f4 0x140494260  shared/tesforms/world/TESWorldSpace.cpp:3116
namespace ns_TESWorldSpace_ClearCellMap {
typedef uint64_t vfunc_t(...);

class TESWorldSpace;
class TESWorldSpace {
public:
    void ClearCellMap();
};

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
inline bool bit_0xe(uint32_t f) { return (f >> 0xe) & 1; }

// src: PC_PDB_2019 0x140494260
void TESWorldSpace::ClearCellMap()
{
    uint8_t *self = (uint8_t *)this;
    uint64_t *v2;
    int v3;
    int64_t *v4;

    MemoryContextScope ctx0(0x68);
    if (!bit_0xe(*(uint32_t *)(self + 0x10))) {
        if (*(int64_t *)(self + 0x68) != 0) {
            v3 = *(int *)(self + 0x4c);
            if (v3 != 0) {
                v4 = (int64_t *)(*(int64_t *)(self + 0x68) + 0x10);
                do {
                    v3 = v3 + -1;
                    if (*v4 != 0) {
                        v2 = (uint64_t *)v4[-1];
                        if (v2 != (uint64_t *)0x0) {
                            (*(vfunc_t *)(*(vfunc_t **)*v2))(v2,1);
                        }
                        *v4 = 0;
                    }
                    v4 = v4 + 3;
                } while (v3 != 0);
            }
        }
        else {
            *(uint32_t *)(self + 0x4c) = 0;
        }
        *(uint32_t *)(self + 0x50) = *(uint32_t *)(self + 0x4c);
        *(uint32_t *)(self + 0x54) = *(uint32_t *)(self + 0x4c);
    }
    return;
}
}   // namespace ns_TESWorldSpace_ClearCellMap

// @f4 0x140494d50  shared/tesforms/world/TESWorldSpace.cpp:388
namespace ns_TESWorldSpace_ClearPortalGraph {
class NiNode : public NiRefObject {};

class BSMultiBoundNode : public NiNode
{
public:
    char pad10[0x140 - 0x10];
    BSMultiBound* pMultiBound;
};



template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    void Acquire(const NiPointer& other)
    {
        if (other.pObject) {
            pObject = other.pObject;
            pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    void Reset()
    {
        T* object = pObject;
        if (object) {
            pObject = 0;
            object->DecRefCount();
        }
    }

    T* pObject;
};

extern "C" unsigned int BSUntypedPointerHandle_21_5_hNull;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : handle(BSUntypedPointerHandle_21_5_hNull) {}
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& object);
};

typedef BSPointerHandle<TESObjectREFR> RefHandle;

template <class K, class V>
class BSTHashMap
{
public:
    struct Entry
    {
        K key;
        V value;
        Entry* pNext;
    };

    class const_iterator
    {
    public:
        explicit const_iterator(const BSTHashMap& map)
        {
            Entry* current = 0;
            Entry* limit = 0;
            if (map.pEntries) {
                limit = map.pEntries + map.uiCapacity;
                current = map.pEntries;
                bool done = false;
                do {
                    if (current < limit && !current->pNext)
                        ++current;
                    else
                        done = true;
                } while (!done);
            }
            pCurrent = current;
            pLimit = limit;
        }
        explicit const_iterator(Entry* end) : pCurrent(end), pLimit(end) {}
        bool operator!=(const const_iterator& other) const { return pCurrent != other.pCurrent; }


        static __forceinline void Advance(Entry*& current, Entry* limit)
        {
            do {
                ++current;
            } while (current < limit && !current->pNext);
        }

        void Get(K& key, V& value) const
        {
            if (pCurrent) {
                key = pCurrent->key;
                value.Acquire(pCurrent->value);
            }
        }

        Entry* pCurrent;
        Entry* pLimit;
    };

    const_iterator begin() const { return const_iterator(*this); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }

    char pad00[0x0c];
    unsigned int uiCapacity;
    char pad10[0x18];
    Entry* pEntries;
};

typedef BSTHashMap<RefHandle, NiPointer<BSMultiBoundNode> > MultiboundRefMap;

class MultiboundEntryAdvance
{
public:
    __forceinline MultiboundEntryAdvance(MultiboundRefMap::Entry*& current, MultiboundRefMap::Entry* limit)
        : pCurrent(current), pLimit(limit) {}

    __forceinline void operator()() const
    {
        MultiboundRefMap::const_iterator::Advance(pCurrent, pLimit);
    }

private:
    MultiboundRefMap::Entry*& pCurrent;
    MultiboundRefMap::Entry* pLimit;
};

class ShadowSceneNode
{
public:
    virtual void Reserved00() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void Reserved03() = 0;
    virtual void Reserved04() = 0;
    virtual void IsSwitchNode() = 0;
    virtual void IsFadeNode() = 0;
    virtual void IsMultiBoundNode() = 0;
    virtual void IsGeometry() = 0;
    virtual void IsTriStrips() = 0;
    virtual void IsTriShape() = 0;
    virtual void IsDynamicTriShape() = 0;
    virtual void IsSegmentedTriShape() = 0;
    virtual void IsSubIndexTriShape() = 0;
    virtual void IsNiGeometry() = 0;
    virtual void IsNiTriBasedGeom() = 0;
    virtual void IsNiTriShape() = 0;
    virtual void IsParticlesGeom() = 0;
    virtual void IsParticleSystem() = 0;
    virtual void IsLinesGeom() = 0;
    virtual void IsLight() = 0;
    virtual void IsBhkNiCollisionObject() = 0;
    virtual void IsBhkBlendCollisionObject() = 0;
    virtual void IsBhkRigidBody() = 0;
    virtual void IsBhkLimitedHingeConstraint() = 0;
    virtual void IsbhkNPCollisionObject() = 0;
    virtual void CreateClone() = 0;
    virtual void LoadBinary() = 0;
    virtual void LinkObject() = 0;
    virtual void RegisterStreamables() = 0;
    virtual void SaveBinary() = 0;
    virtual void IsEqual() = 0;
    virtual void ProcessClone() = 0;
    virtual void PostLinkObject() = 0;
    virtual void StreamCanSkip() = 0;
    virtual void GetStreamableRTTI() = 0;
    virtual void GetBlockAllocationSize() = 0;
    virtual void GetGroup() = 0;
    virtual void SetGroup() = 0;
    virtual void IsNiControllerManager() = 0;
    virtual void UpdateControllers() = 0;
    virtual void PerformOp() = 0;
    virtual void AttachProperty() = 0;
    virtual void SetMaterialNeedsUpdate() = 0;
    virtual void SetDefaultMaterialNeedsUpdateFlag() = 0;
    virtual void SetAppCulled() = 0;
    virtual void GetObjectByName() = 0;
    virtual void SetSelectiveUpdateFlags() = 0;
    virtual void UpdateDownwardPass() = 0;
    virtual void UpdateSelectedDownwardPass() = 0;
    virtual void UpdateRigidDownwardPass() = 0;
    virtual void UpdateWorldBound() = 0;
    virtual void UpdateWorldData() = 0;
    virtual void UpdateTransformAndBounds() = 0;
    virtual void UpdateTransforms() = 0;
    virtual void PreAttachUpdate() = 0;
    virtual void PostAttachUpdate() = 0;
    virtual void OnVisible() = 0;
    virtual void AttachChild() = 0;
    virtual void InsertChildAt() = 0;
    virtual void Reserved60() = 0;
    virtual void DetachChild(NiNode* child) = 0;

    void SetPortalGraph(BSPortalGraph* graph);

    char pad08[0x238 - 8];
    NiPointer<BSPortalGraph> spPortalGraph;
};

extern "C" ShadowSceneNode* BSShaderManager_St;

class TESWorldSpace
{
public:
    void ClearPortalGraph();

    char pad00[0x160];
    NiPointer<BSPortalGraph> spPortalGraph;
    MultiboundRefMap* pMultiboundRefMap;
    void* pRefMultiboundMap;
    NiPointer<NiNode> spMultiboundNode;
    NiPointer<NiNode> spPortalSharedNode;
};

// src: PC_PDB_2019 0x140494d50
void TESWorldSpace::ClearPortalGraph()
{
    if (!spPortalGraph || spPortalGraph->GetRefCount() != 1)
        return;

    ShadowSceneNode* scene = BSShaderManager_St;
    if (scene->spPortalGraph == spPortalGraph)
        scene->SetPortalGraph(0);

    spPortalGraph.Reset();
    BSShaderManager_St->DetachChild(spMultiboundNode);
    BSShaderManager_St->DetachChild(spPortalSharedNode);
    spMultiboundNode.Reset();
    spPortalSharedNode.Reset();

    if (pMultiboundRefMap) {
        auto iter = pMultiboundRefMap->begin();
        const auto limit = iter.pLimit;
        const auto end = pMultiboundRefMap->end();
        while (iter != end) {
            RefHandle href;
            NiPointer<BSMultiBoundNode> spNode;
            iter.Get(href, spNode);
            MultiboundEntryAdvance(iter.pCurrent, limit)();

            NiPointer<TESObjectREFR> spref;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
            if (spref && spNode && spNode->pMultiBound->GetRefCount() == 2)
                spref->FreeMultiBound();
        }
    }
}
}   // namespace ns_TESWorldSpace_ClearPortalGraph

// @f4 0x140495050  shared/tesforms/world/TESWorldSpace.cpp:451
namespace ns_TESWorldSpace_AttachMultiBoundNodes {
// src: PC_PDB_2019 0x140495050


template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    class const_iterator
    {
    public:
        explicit const_iterator(const BSTHashMap& arMap)
        {
            Entry* pEntry = 0;
            Entry* pEnd = 0;
            if (arMap.pEntries) {
                pEnd = arMap.pEntries + arMap.uiCapacity;
                pEntry = arMap.pEntries;
                bool bDone = false;
                do {
                    if (pEntry < pEnd && !pEntry->pNext)
                        ++pEntry;
                    else
                        bDone = true;
                } while (!bDone);
            }
            pCurrent = pEntry;
            pLimit = pEnd;
        }
        explicit const_iterator(Entry* apEnd) : pCurrent(apEnd), pLimit(apEnd) {}
        typename V::element_type* GetValue() const
        {
            typename V::element_type* pValue = 0;
            if (pCurrent)
                pValue = pCurrent->value;
            return pValue;
        }
        static __forceinline void Advance(Entry*& arpEntry, Entry* apLimit)
        {
            do {
                ++arpEntry;
            } while (arpEntry < apLimit && !arpEntry->pNext);
        }
        const_iterator& operator++()
        {
            Advance(pCurrent, pLimit);
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }

        Entry* pCurrent;
        Entry* pLimit;
    };

    const_iterator begin() const { return const_iterator(*this); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x18];
    Entry* pEntries;           // +0x28
};


template <class T>
class NiPointer
{
public:
    typedef T element_type;
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (apObject)
            apObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (apObject)
                apObject->IncRefCount();
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiNode;

class NiAVObject : public NiRefObject
{
public:
    char pad10[0x28 - 0x10];
    NiNode* pParent;   // +0x28
};

class NiNode : public NiAVObject
{
public:
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // +0x1d0
};

class BSMultiBoundNode : public NiNode
{
};


typedef BSTHashMap<unsigned int, NiPointer<BSMultiBoundNode> > MultiboundMap;

class TESWorldSpace
{
public:
    void AttachMultiBoundNodes();

    char pad00[0x160];
    NiPointer<BSPortalGraph> spPortalGraph;   // +0x160
    MultiboundMap* pMultiboundMap;            // +0x168
    void* pRefMultiboundMap;                  // +0x170
    NiPointer<NiNode> spMultiboundNode;       // +0x178
};

struct EntryAdvance
{
    __forceinline EntryAdvance(MultiboundMap::Entry*& arpEntry, MultiboundMap::Entry* apLimit) : rpEntry(arpEntry), pLimit(apLimit) {}
    __forceinline void operator()() const { MultiboundMap::const_iterator::Advance(rpEntry, pLimit); }
    MultiboundMap::Entry*& rpEntry;
    MultiboundMap::Entry* pLimit;
};


void TESWorldSpace::AttachMultiBoundNodes()
{
    if (spMultiboundNode && spPortalGraph) {
        MultiboundMap::const_iterator iter = pMultiboundMap->begin();
        MultiboundMap::Entry* const pLimit = iter.pLimit;
        const MultiboundMap::const_iterator kEnd = pMultiboundMap->end();
        while (iter != kEnd) {
            NiPointer<BSMultiBoundNode> spNode;
            spNode = iter.GetValue();
            EntryAdvance(iter.pCurrent, pLimit)();
            if (spNode && !spNode->pParent)
                spMultiboundNode->AttachChild(spNode, true);
        }
    }
}
}   // namespace ns_TESWorldSpace_AttachMultiBoundNodes

// @f4 0x1404951e0  shared/tesforms/world/TESWorldSpace.cpp:3253
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESWorldSpace_AddToPersistentRefData {
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}

    template <class U>
    uint32_t Add(U item);
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140499fc0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

__declspec(align(16)) class NiPoint3A : public NiPoint3 {
};


class TESObjectREFR : public TESForm {
public:
    bool IsTemporary() const { return (iFormFlags >> 14) & 1; }
    const NiPoint3& GetLocation() const { return data.Location; }

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    class TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class TESWorldSpace {
public:
    typedef BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> PersistentRefArray;

    static bool IsFixedRef(TESObjectREFR* apRef);
    static int GetKeyForWorldCoord(const NiPoint3& arLocation);
    void AddToPersistentRefData(TESObjectREFR* apRef);

    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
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
    class TESObjectCELL* pPersistentCell;
    class BGSTerrainManager* pTerrainManager;
    class TESClimate* pClimate;
    uint8_t cFlags;
    uint16_t sParentUseFlags;
    uint8_t cWorldFlags;
    int16_t FixedCenterX;
    int16_t FixedCenterY;
    BSTHashMap<unsigned int, PersistentRefArray*, BSTDefaultScatterTable> FixedPersistentRefMap;
    PersistentRefArray MobilePersistentRefs;
};

extern BSSpinLock TESWorldSpace_PersistentDataLock;

// src: PC_PDB_2019 0x1404951e0
void TESWorldSpace::AddToPersistentRefData(TESObjectREFR* apRef)
{
    AutoMemContext context(0x68);

    if (apRef && !apRef->IsTemporary()) {
        TESWorldSpace_PersistentDataLock.Lock();
        if (!IsFixedRef(apRef)) {
            MobilePersistentRefs.Add(apRef);
        } else {
            unsigned int ikey = GetKeyForWorldCoord(apRef->GetLocation());
            PersistentRefArray* prefarray;
            if (!FixedPersistentRefMap.GetAt(ikey, prefarray) || !prefarray) {
                prefarray = new PersistentRefArray;
                FixedPersistentRefMap.table.SetAt(ikey, prefarray);
            }
            prefarray->Add(apRef);
        }
        TESWorldSpace_PersistentDataLock.Unlock();
    }
}
}   // namespace ns_TESWorldSpace_AddToPersistentRefData
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140495410  shared/tesforms/world/TESWorldSpace.cpp:3287
namespace ns_TESWorldSpace_RemoveFromPersistentRefData {
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return ((T*)data)[auiIndex]; }

    template <class U>
    __forceinline uint32_t GetItemIndex(const U& arItem) const
    {
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiIndex == 0xFFFFFFFF; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    template <class U>
    __forceinline void Remove(const U& arItem)
    {
        uint32_t uiIndex = GetItemIndex(arItem);
        if (uiIndex != 0xFFFFFFFF)
            RemoveFast(uiIndex, 1);
    }
};

template <class Key, class T>
struct BSTScatterTableEntry
{
    Key key;
    T value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class T>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, T> Entry;

    static unsigned int Hash(Key aKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        return uiHash;
    }

    __forceinline Entry* Find(const Key& arKey) const
    {
        unsigned int uiHash = Hash(arKey);
        if (!pEntries)
            return 0;
        Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pEntry || !pEntry->pNext)
            return 0;
         Entry* pResult = 0;
        do
        {
            if (pEntry->key == arKey)
            {
                pResult = pEntry;
                break;
            }
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
        return pResult;
    }

    __forceinline void RemoveAt(const Key& arKey)
    {
        unsigned int uiHash = Hash(arKey);
        if (!pEntries)
            return;
        Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pEntry->pNext)
            return;
        Entry* pPrevious = 0;
        do
        {
            if (pEntry->key == arKey)
            {
                Entry* pNext = pEntry->pNext;
                if (pNext == pSentinel)
                {
                    if (pPrevious)
                        pPrevious->pNext = pSentinel;
                    pEntry->pNext = 0;
                }
                else
                {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
                    pNext->pNext = 0;
                }
                ++uiFree;
                return;
            }
            pPrevious = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);
    }

    uint64_t uiPad0;
    uint32_t uiPad8;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    Entry* pSentinel;
    uint64_t uiPad20;
    Entry* pEntries;
};

class TESObjectREFR;
typedef BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> RefArray;

class TESObjectREFR
{
public:
    bool IsTemporary() const { return (iFormFlags >> 14) & 1; }

    char pad0[0x10];
    uint32_t iFormFlags;
    char pad14[0xd0 - 0x14];
    NiPoint3 location;
};

extern BSSpinLock TESWorldSpace_PersistentDataLock;

class TESWorldSpace
{
public:
    static bool IsFixedRef(TESObjectREFR* apRef);
    static int GetKeyForWorldCoord(const NiPoint3& arPoint);

    void RemoveFromPersistentRefData(TESObjectREFR* apRef);

    char pad0[0x98];
    BSTHashMap<unsigned int, RefArray*> FixedPersistentRefMap;
    RefArray MobilePersistentRefs;
};

void TESWorldSpace::RemoveFromPersistentRefData(TESObjectREFR* apRef)
{
    MemoryContextScope context(0x68);
    if (apRef && !apRef->IsTemporary())
    {
        BSAutoLock<BSSpinLock> locker(TESWorldSpace_PersistentDataLock);
        if (!IsFixedRef(apRef))
        {
            MobilePersistentRefs.Remove(apRef);
        }
        else
        {
            unsigned int uiKey = GetKeyForWorldCoord(apRef->location);
            BSTHashMap<unsigned int, RefArray*>::Entry* pEntry = FixedPersistentRefMap.Find(uiKey);
            RefArray* pArray;
            if (pEntry && (pArray = pEntry->value) != 0)
            {
                pArray->Remove(apRef);
                if (pArray->GetSize() == 0)
                {
                    pArray->~RefArray();
                    GetMemoryManager().Deallocate(pArray, false);
                    FixedPersistentRefMap.RemoveAt(uiKey);
                }
            }
        }
    }
}
}   // namespace ns_TESWorldSpace_RemoveFromPersistentRefData

// @f4 0x1404956d0  shared/tesforms/world/TESWorldSpace.cpp:3325
namespace ns_TESWorldSpace_ClearPersistentRefData {
// src: PC_PDB_2019 0x1404956d0

extern "C" __declspec(thread) int etMemContextS;

struct MemoryContextScope
{
    MemoryContextScope(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~MemoryContextScope() { etMemContextS = iOld; }
    int iOld;
};





template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    static __forceinline void DestructItems(T* apItems, unsigned __int64 auiCount)
    {
        do {
            apItems->~T();
            ++apItems;
        } while (--auiCount);
    }

    __forceinline void clear()
    {
        if (Allocator::data) {
            if (size) {
                DestructItems(static_cast<T*>(Allocator::data), size);
            }
            Allocator::Deallocate();
            size = 0;
        }
    }
};

typedef BSTArray<NiPointer<TESObjectREFR> > RefArray;

namespace BSContainer
{
    template <class K, class V>
    class HashMapDeleter {};
}

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits {};

class TESWorldSpace;

template <class Traits>
class BSTScatterTableBase
{
    friend class TESWorldSpace;

private:
    template <class D>
    void KillTable(D& arDeleter, bool abFlag);

public:
    char pad00[0x28];
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, RefArray*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, RefArray*, BSTScatterTableDefaultKVStorage> >, 8> > RefTable;

struct RefMap
{
    void* pPad00;
    RefTable kTable;   // +0x08
};

extern "C" BSSpinLock TESWorldSpace_PersistentDataLock;

class TESWorldSpace
{
public:
    void ClearPersistentRefData();

    char pad00[0x98];
    RefMap FixedPersistentRefMap;   // +0x98
    RefArray MobilePersistentRefs;  // +0xc8
};

void TESWorldSpace::ClearPersistentRefData()
{
    MemoryContextScope kContext(0x68);
    TESWorldSpace_PersistentDataLock.Lock();
    MobilePersistentRefs.clear();
    BSContainer::HashMapDeleter<unsigned int, RefArray*> kDeleter;
    FixedPersistentRefMap.kTable.KillTable(kDeleter, true);
    TESWorldSpace_PersistentDataLock.Unlock();
}
}   // namespace ns_TESWorldSpace_ClearPersistentRefData

// @f4 0x140495b00  shared/tesforms/world/TESWorldSpace.cpp:3657
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESWorldSpace_AssignPersistentRefsToCell {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray();

    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    // Q14: the engine inlines these container members into this function; this stand-in class is smaller than the
    // engine's, so the inlining is requested by hand here and on the three members marked the same way below.
    __forceinline void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - count;
        uint32_t moved = tail < count ? tail : count;
        for (uint32_t i = 0; i < count; ++i)
            static_cast<T*>(this->data)[index + i].~T();
        MoveItems(this->data, index, size - moved, moved, sizeof(T));
        size -= count;
    }
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    ~BSTScatterTableEntry() { next = 0; }
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    template <class F>
    __forceinline bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor)
{
    bool removed = false;
    if (!table)
        return removed;
    Entry* entry = GetEntry(table, hash);
    if (entry->IsEmpty())
        return removed;
    Entry* previous = 0;
    do {
        if (Traits::Hasher::Equal(entry->GetKey(), key)) {
            if (!functor(entry->GetValue()))
                break;
            Entry* next = entry->GetNext();
            if (next == sentinel) {
                if (previous)
                    previous->SetNext(sentinel);
                entry->SetNext(0);
            } else {
                entry->~Entry();
                entry->Relocate(*next);
                next->~Entry();
            }
            ++freeCount;
            removed = true;
            break;
        }
        previous = entry;
        entry = entry->GetNext();
    } while (entry != sentinel);
    return removed;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    __forceinline bool RemoveAt(const K& key) { return table.RemoveAt(key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class TESObjectCELL;


class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2A0();
    virtual bool unk2A8();

    TESObjectCELL* GetParentCell() const { return pParentCell; }

    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class TESObjectCELL : public TESForm {
public:
    void GetDataXandY(int& aiX, int& aiY) const;
    void AddReference(TESObjectREFR* apRef, bool abSkipAttach);
    bool IsPointInCellExterior(const NiPoint3& arPoint);
    bool GetFlag13() const { return (iFormFlags >> 13) & 1; }
};

extern BSSpinLock TESWorldSpace_PersistentDataLock;

class TESWorldSpace : public TESForm {
public:
    typedef BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> RefArray;

    void AssignPersistentRefsToCell(TESObjectCELL* apCell);

    uint64_t unk020;
    uint64_t strFullName_StringData_pData;
    uint64_t unk030;
    uint64_t TextureName_pData;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t CellMap_pTerminator;
    uint64_t unk060;
    uint64_t CellMap_pTable;
    uint64_t pPersistentCell;
    uint64_t pTerrainManager;
    uint64_t pClimate;
    uint64_t unk088;
    uint64_t unk090;
    BSTHashMap<unsigned int, RefArray*, BSTDefaultScatterTable> FixedPersistentRefMap;
    RefArray MobilePersistentRefs;
};

// src: PC_PDB_2019 0x140495b00
void TESWorldSpace::AssignPersistentRefsToCell(TESObjectCELL* apCell)
{
    if (apCell) {
        BSAutoLock<BSSpinLock> lock(TESWorldSpace_PersistentDataLock);

        int icellx;
        int icelly;
        apCell->GetDataXandY(icellx, icelly);
        unsigned int uikey = ((short)icellx << 16) | (unsigned short)icelly;

        RefArray* prefarray = 0;
        if (!FixedPersistentRefMap.GetAt(uikey, prefarray) || !prefarray)
            goto mobile_walk;   // Q14: with the block under a positive test the fixed-array part is laid out differently
        {
            unsigned int count = prefarray->size;
            for (unsigned int i = 0; i < count; ++i) {
                NiPointer<TESObjectREFR> spref((*prefarray)[i]);
                if (spref) {
                    if (!spref->unk2A8()) {
                        TESObjectCELL* pcell = spref->GetParentCell();
                        if ((!pcell || !pcell->GetFlag13()) && pcell != apCell)
                            apCell->AddReference(spref, false);
                    }
                } else {
                    prefarray->RemoveFast(i, 1);
                    --i;
                    --count;
                }
            }
            if (!prefarray->size) {
                delete prefarray;
                FixedPersistentRefMap.RemoveAt(uikey);
            }
        }
    mobile_walk:

        unsigned int count = MobilePersistentRefs.size;
        for (unsigned int i = 0; i < count; ++i) {
            NiPointer<TESObjectREFR> spref(MobilePersistentRefs[i]);
            if (spref) {
                TESObjectCELL* pcell = spref->GetParentCell();
                bool btemp = pcell ? pcell->GetFlag13() : false;
                if (pcell != apCell && !btemp && !spref->unk2A8() && apCell->IsPointInCellExterior(spref->data.Location))
                    apCell->AddReference(spref, false);
            } else {
                MobilePersistentRefs.RemoveFast(i, 1);
                --i;
                --count;
            }
        }
    }
}
}   // namespace ns_TESWorldSpace_AssignPersistentRefsToCell
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1404968a0  shared/tesforms/world/TESWorldSpace.cpp:584
namespace ns_TESWorldSpace_GetSkyCell {
// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t etMemContextS;

// The memory contexts allocations are filed under. Only the one this function uses is listed; its name is reasoned.
enum MEM_CONTEXT
{
    MEM_CONTEXT_SKY_CELL = 0x67
};

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
// src: shared symbol map ??0AutoMemContext@@QEAA@W4MEM_CONTEXT@@_NPEBDH@Z (the constructor, which the game inlines
// here). Its last three parameters leave no code in this build, so their defaults are reasoned.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool = false, const char* = 0, int = 0) : uiPreviousContext(etMemContextS)
    {
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

class TESWorldSpace;

// A cell; only what creating the sky cell touches is declared.  src: PC_PDB_2019 (size 0xF0)
class TESObjectCELL
{
public:
    TESObjectCELL();                                    // 0x1403acbd0

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pv) { MemoryManager::Instance().Deallocate(pv, false); }

    void SetInterior(bool abInterior);                  // 0x1403b5540
    void CreateCellData();                              // 0x1403aff30
    void SetWorldSpace(TESWorldSpace* apWorld);         // 0x1403bb640

    char cFormHeader[0x10];                             // 0x00 TESForm: vtable, source files
    uint32_t iFormFlags;                                // 0x10 TESForm::iFormFlags
    char cCellData[0xF0 - 0x14];                        // 0x14 the rest of TESForm and the cell
};

// A world space; only what this function reads is declared.  src: PC_PDB_2019 (names and offsets)
class TESWorldSpace
{
public:
    // What a child world space takes from its parent: one bit each in sParentUseFlags.
    enum PARENT_USE_FLAG
    {
        PARENT_USE_LAND = 0,
        PARENT_USE_LOD = 1,
        PARENT_USE_MAP = 2,
        PARENT_USE_WATER = 3,
        PARENT_USE_CLIMATE = 4,
        PARENT_USE_IMAGE_SPACE = 5,
        PARENT_USE_SKY_CELL = 6
    };

    TESObjectCELL* GetSkyCell();

    // The parent world when this one takes eFlag's data from it (or for a flag out of range), else null. The game
    // keeps a copy at 0x1404935a0 and inlines it here.
    TESWorldSpace* GetParentWorld(PARENT_USE_FLAG eFlag) const
    {
        if (pParentWorld && static_cast<uint32_t>(eFlag) <= PARENT_USE_SKY_CELL && !(sParentUseFlags & static_cast<uint8_t>(1 << eFlag)))
            return 0;
        return pParentWorld;
    }

    char cFormData[0x88];                               // 0x00 TESForm, TESFullName, TESTexture, CellMap, ...
    uint8_t cFlags;                                     // 0x88
    uint16_t sParentUseFlags;                           // 0x8A
    char cWorldData[0x110 - 0x8C];                      // 0x8C cWorldFlags, FixedCenter, the ref maps
    TESObjectCELL* pSkyCell;                            // 0x110
    char cLocationData[0x188 - 0x118];                  // 0x118 LocationMap, TeleportDoorCache, portal and multibound data
    TESWorldSpace* pParentWorld;                        // 0x188
};

// src: PC_PDB_2019 0x1404968a0
// The world's sky cell: the parent's when this world uses its parent's sky, else its own, created on first use.
TESObjectCELL* TESWorldSpace::GetSkyCell()
{
    AutoMemContext kMemContext(MEM_CONTEXT_SKY_CELL);
    TESObjectCELL* pResult = pSkyCell;
    if (!pResult)
    {
        TESWorldSpace* pParent = GetParentWorld(PARENT_USE_SKY_CELL);
        if (pParent)
        {
            pResult = pParent->GetSkyCell();
        }
        else
        {
            TESObjectCELL* pCell = new TESObjectCELL();
            pCell->SetInterior(false);
            pCell->iFormFlags |= 0x2000;
            pCell->CreateCellData();
            pCell->SetWorldSpace(this);
            pSkyCell = pCell;
            pResult = pCell;
        }
    }
    return pResult;
}
}   // namespace ns_TESWorldSpace_GetSkyCell

// @f4 0x140497150  shared/tesforms/world/TESWorldSpace.cpp:4611
namespace ns_TESWorldSpace_LoadLowResMaxHeightData {
extern __declspec(thread) uint32_t etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(uint32_t context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previous; }

private:
    uint32_t previous;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* state);
};

extern "C" __declspec(dllimport) unsigned long GetCurrentThreadId();

class IOManager;
extern "C" IOManager* pIOManager_2;

class IOManager {
public:
    void Pause();
    void Resume();
    uint32_t GetThreadID() const { return threadId; }

private:
    unsigned char threadState[0x1420];
    uint32_t threadId;
};

class TESFile;

class TESForm {
public:
    TESFile* GetFile(int index);

private:
    unsigned char formState[0x20];
};

enum CHUNK_ID {
    kNoChunk = 0,
    kMaxHeightData = 0x5444484d // MHDT
};

class TESFile {
public:
    bool FindForm(TESForm* form);
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* buffer, uint32_t size);
    uint32_t GetChunkSize() const { return chunkSize; }

private:
    unsigned char fileState[0x2b8];
    uint32_t chunkSize;
};

class TESWorldSpace : public TESForm {
public:
    void LoadLowResMaxHeightData();

private:
    unsigned char worldState[0x2a8];
    void* lowResMaxHeightData;
};

// src: PC_PDB_2019 0x140497150
void TESWorldSpace::LoadLowResMaxHeightData()
{
    AutoMemContext memoryContext(0x68);
    if (!lowResMaxHeightData) {
        IOManager* ioManager = pIOManager_2;
        const unsigned long currentThreadId = GetCurrentThreadId();
        bool paused;
        if (currentThreadId != ioManager->GetThreadID()) {
            ioManager->Pause();
            paused = true;
        } else {
            paused = false;
        }

        TESFile* file = GetFile(-1);
        if (file && file->FindForm(this)) {
            for (CHUNK_ID chunk = file->GetTESChunk(); chunk != kNoChunk; chunk = file->GetTESChunk()) {
                if (chunk == kMaxHeightData) {
                    const uint32_t size = file->GetChunkSize();
                    lowResMaxHeightData = MemoryManager::GetSingleton().Allocate(size, 0, false);
                    file->GetChunkData(lowResMaxHeightData, size);
                    break;
                }
                if (!file->NextChunk())
                    break;
            }
        }

        if (paused)
            pIOManager_2->Resume();
    }
}
}   // namespace ns_TESWorldSpace_LoadLowResMaxHeightData

// @f4 0x1404982b0  shared/tesforms/world/TESWorldSpace.cpp:4174
namespace ns_TESWorldSpace_CreateOffsetData {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

extern __declspec(thread) uint32_t etMemContextS;

class TESFile;
TESFile* TESFile_GetThreadSafeParent(TESFile* file);

// Sets the thread's memory context for the lifetime of the scope.
struct MemoryContextScope {
    uint32_t saved;
    MemoryContextScope(uint32_t context) {
        saved = etMemContextS;
        etMemContextS = context;
    }
    ~MemoryContextScope() { etMemContextS = saved; }
};

// TESWorldSpace::OFFSET_DATA: the cell offset table and coordinate bounds one file gives the worldspace.
struct NiPoint2 {
    float x;
    float y;

    NiPoint2(float x, float y) : x(x), y(y) {}
};

class BGSConstructFormsMap;
struct OffsetData {
    void* unk00;
    BGSConstructFormsMap* pFormsMap;
    NiPoint2 minCoords;
    NiPoint2 maxCoords;
    uint32_t unk20;

    OffsetData() : unk00(0), pFormsMap(0), minCoords(FLT_MAX, FLT_MAX), maxCoords(-FLT_MAX, -FLT_MAX), unk20(0) {}
};

struct OffsetDataMapItem {
    OffsetDataMapItem* next;
    TESFile* key;
    OffsetData* value;
};

// NiTPointerMap<TESFile*, OffsetData*>
struct OffsetDataMap {
    virtual ~OffsetDataMap();
    virtual uint32_t KeyToHashIndex(TESFile* key) const;
    virtual bool IsKeysEqual(TESFile* key1, TESFile* key2) const;

    void NiTMapBase_SetAt_TESWorldSpace(TESFile* key, OffsetData* value);

    bool GetAt(TESFile* key, OffsetData*& value) const {
        uint32_t index = KeyToHashIndex(key);
        OffsetDataMapItem* item = table[index];
        while (item) {
            if (IsKeysEqual(key, item->key)) {
                value = item->value;
                return true;
            }
            item = item->next;
        }
        return false;
    }

    uint32_t hashSize;
    OffsetDataMapItem** table;
    uint32_t count;
};

// src: RTTI (TESWorldSpace vtable)
class TESWorldSpace {
public:
    OffsetData* CreateOffsetData(TESFile* file);
};

OffsetData* TESWorldSpace::CreateOffsetData(TESFile* apFile) {
    TESFile* root = apFile;
    MemoryContextScope scope(0x68);
    while (root && TESFile_GetThreadSafeParent(root))
        root = TESFile_GetThreadSafeParent(root);
    OffsetDataMap& offsetMap = *reinterpret_cast<OffsetDataMap*>(reinterpret_cast<uint8_t*>(this) + 0x1e8);
    OffsetData* result = 0;
    if (offsetMap.GetAt(root, result) && result)
        return result;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(OffsetData), 0, false);
    result = memory ? new (memory) OffsetData() : 0;
    offsetMap.NiTMapBase_SetAt_TESWorldSpace(root, result);
    return result;
}
}   // namespace ns_TESWorldSpace_CreateOffsetData

// @f4 0x140498410  shared/tesforms/world/TESWorldSpace.cpp:4196
namespace ns_TESWorldSpace_FreeOffsetData {
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned t):old(etMemContextS){etMemContextS=t;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator MemoryManager_Instance_cbuffer;void Free(void* p){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(p,false);}struct Value{void* first;void* second;};struct Item{Item* next;size_t key;Value* value;};struct Map{virtual void v0();virtual unsigned Hash(size_t)const;unsigned count;Item** buckets;void* First()const{for(unsigned i=0;i<count;++i)if(buckets[i])return buckets[i];return 0;}void Next(void*& pos,size_t& key,Value*& value)const{Item* item=(Item*)pos;key=item->key;value=item->value;if(item->next){pos=item->next;return;}unsigned i=Hash(item->key);for(++i;i<count;++i){item=buckets[i];if(item){pos=item;return;}}pos=0;}void NiTMapBase_RemoveAll_TESWorldSpace();};struct TESWorldSpace{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;void* field1d0;void* field1d8;void* field1e0;Map map;void TESWorldSpace_FreeOffsetData();};void TESWorldSpace::TESWorldSpace_FreeOffsetData(){Tag tag(0x68);void* pos=map.First();while(pos){size_t key=0;Value* value=0;map.Next(pos,key,value);if(value){Free(value->first);Free(value->second);Free(value);}}map.NiTMapBase_RemoveAll_TESWorldSpace();}
}   // namespace ns_TESWorldSpace_FreeOffsetData

// @f4 0x14049a2a0  bscore/BSTScatterTable.h:527
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_int {
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
    ScatterEntry(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_int_TESObjectCELL(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value, uint64_t* prevVal);
};

// src: PC_PDB_2019 0x14049a2a0
int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint64_t* aValue, uint64_t* arPreviousValueHandler) {
    int result = 0;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    *arPreviousValueHandler = cur->value;
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_int_TESObjectCELL(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_int

// @f4 0x14049b6c0  shared/tesforms/world/TESWorldSpace.cpp:3342
namespace ns_CallFunctorForEachDragonMarkerInRefPtrArray_operator_call {
namespace BSContainer
{
    // Tells a for-each walk whether to go on.  src: PC_PDB_2019 (enum name); values: reasoned name
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};



// Base of every game object.  src: PC_PDB_2019 (class name)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    // src: reasoned name
    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    // src: reasoned name
    bool IsDisabled() const { return (formFlags >> 11) & 1; }

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint64_t unk18;
};

class TESBoundObject;

// A placed object in the world.  src: PC_PDB_2019 (class name)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    TESBoundObject* baseObject;
};


// Base object of the reference is the first dragon marker default object.  src: reasoned description
bool TESObjectREFR_IsDragonLandMarker(TESObjectREFR* ref);
// Base object of the reference is the second dragon marker default object.  src: reasoned description
bool TESObjectREFR_IsDragonCrashMarker(TESObjectREFR* ref);

// Picks the closest dragon landing zone.  src: PC_PDB_2019 (class name)
class FindClosestLandingZoneFunctor
{
public:
    // src: PC_PDB_2019
    bool operator()(TESObjectREFR* ref);
};

// Calls the functor for each enabled, not deleted dragon marker in an array of references.
// src: PC_PDB_2019 (class name)
template <class Functor>
class CallFunctorForEachDragonMarkerInRefPtrArray
{
public:
    BSContainer::ForEachResult operator()(unsigned int key, const BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>* refs);

    Functor* functor;
};

// src: PC_PDB_2019 0x14049b6c0
template <class Functor>
BSContainer::ForEachResult CallFunctorForEachDragonMarkerInRefPtrArray<Functor>::operator()(unsigned int key, const BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>* refs)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (refs) {
        uint32_t count = refs->size;
        for (uint32_t i = 0; i < count; ++i) {
            TESObjectREFR* refr = (*refs)[i];
            if (refr) {
                NiPointer<TESObjectREFR> ref(refr);
                if (!ref->IsDisabled() && !ref->IsDeleted() && (TESObjectREFR_IsDragonLandMarker(ref) || TESObjectREFR_IsDragonCrashMarker(ref))) {
                    if (!(*functor)(ref)) {
                        result = BSContainer::kStop;
                        break;
                    }
                }
            }
        }
    }
    return result;
}

template class CallFunctorForEachDragonMarkerInRefPtrArray<FindClosestLandingZoneFunctor>;
}   // namespace ns_CallFunctorForEachDragonMarkerInRefPtrArray_operator_call

// @f4 0x14049bc10  shared/tesforms/world/TESWorldSpace.cpp:149
namespace ns_FlightAvoidAreaCheckFunctor_operator_call {
namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& kPt) const { return NiPoint3(x - kPt.x, y - kPt.y, z - kPt.z); }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};


class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiNode;
class NiAVObject : public NiRefObject
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class BGSPrimitive
{
public:
    virtual ~BGSPrimitive();
    virtual void UnknownVirtual08();   // pure in BGSPrimitive
    virtual void SetRadii(const NiPoint3& arRadii);
    virtual bool IsInside(const NiPoint3& arPoint) const;

    uint32_t uiUnknown08;      // meaning unknown
    NiPoint3 kRadii;           // name is a guess (set by SetRadii)
    NiAVObject* pNode;         // name is a guess
};

class ExtraDataList
{
public:
    BGSPrimitive* GetPrimitive() const;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};



class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };

class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 name guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;       // +B8
    OBJ_REFR data;                    // +C0
    LOADED_REF_DATA* pLoadedData;     // +F0
    BGSInventoryList* pInventoryList; // +F8
    BSTSmartPointer<ExtraDataList> spExtraList; // +100
};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

namespace {
struct FlightAvoidAreaCheckFunctor
{
    const NiPoint3& point;
    float radius;
    float& maxHeight;
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& arRef) const;
};

// src: PC_PDB_2019 0x14049bc10
BSContainer::ForEachResult FlightAvoidAreaCheckFunctor::operator()(const BSPointerHandle<TESObjectREFR>& arRef) const
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arRef, spref);
    if (spref)
    {
        BGSPrimitive* pPrimitive = spref->spExtraList.pPtr->GetPrimitive();
        if (pPrimitive && pPrimitive->pNode)
        {
            float height = pPrimitive->pNode->m_kWorld.m_Translate.z + pPrimitive->kRadii.z;
            if (height > maxHeight)
            {
                const NiPoint3 offset = point - pPrimitive->pNode->m_kWorld.m_Translate;
                NiPoint3 top(offset.x, offset.y, offset.z + radius);
                NiPoint3 bottom(offset.x, offset.y, offset.z - radius);
                if (pPrimitive->IsInside(top) == true || pPrimitive->IsInside(bottom) == true)
                    maxHeight = height;
            }
        }
    }
    return BSContainer::kContinue;
}
}
}   // namespace ns_FlightAvoidAreaCheckFunctor_operator_call

// @f4 0x1429cecc0  shared/tesforms/world/TESWorldSpace.cpp:112
namespace ns_init_fDragonLandingZoneClearRadius {
// src: PC_PDB_2019 0x1429cecc0: fDragonLandingZoneClearRadius. One definition, two functions: its dynamic initializer 0x1429cecc0 and its atexit
// destructor 0x142b6af50.
SettingT<GameSettingCollection> fDragonLandingZoneClearRadius("fDragonLandingZoneClearRadius", 256.0f);
}   // namespace ns_init_fDragonLandingZoneClearRadius

// @f4 0x1429ced90  shared/tesforms/world/TESWorldSpace.cpp:85
namespace ns_init_iPrefetchCellBufferSize {
// src: PC_PDB_2019 0x1429ced90: iPrefetchCellBufferSize. One definition, two functions: its dynamic initializer 0x1429ced90 and its atexit
// destructor 0x142b6af90.
SettingT<INISettingCollection> iPrefetchCellBufferSize("iPrefetchCellBufferSize:General", 65536);
}   // namespace ns_init_iPrefetchCellBufferSize

// @f4 0x142b6af50
namespace ns_atexit_fDragonLandingZoneClearRadius {
// src: PC_PDB_2019 0x1429cecc0: fDragonLandingZoneClearRadius. One definition, two functions: its dynamic initializer 0x1429cecc0 and its atexit
// destructor 0x142b6af50.
SettingT<GameSettingCollection> fDragonLandingZoneClearRadius("fDragonLandingZoneClearRadius", 256.0f);
}   // namespace ns_atexit_fDragonLandingZoneClearRadius

// @f4 0x142b6af90
// src: PC_PDB_2019 0x1429ced90: iPrefetchCellBufferSize. One definition, two functions: its dynamic initializer 0x1429ced90 and its atexit
// destructor 0x142b6af90.
SettingT<INISettingCollection> iPrefetchCellBufferSize("iPrefetchCellBufferSize:General", 65536);

// @f4 0x142b6b000
namespace ns_atexit_sWorldSpaceFactory {
// Destroys the global ConcreteFormFactory<TESWorldSpace, 74>: clears the factory slot of form type 74 (0x4a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESWorldSpace;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESWorldSpace (form type 74).
extern ConcreteFormFactory<TESWorldSpace, 74> sWorldSpaceFactory;

// Destroys the global factory at shutdown.
void atexit_sWorldSpaceFactory()
{
    sWorldSpaceFactory.ConcreteFormFactory<TESWorldSpace, 74>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sWorldSpaceFactory
