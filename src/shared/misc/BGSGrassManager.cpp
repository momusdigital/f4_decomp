// Functions of shared/misc/BGSGrassManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>
#include <type_traits>
#include <emmintrin.h>
#include "NiPoint3.h"
#include "shared/BSTAtomicValue.h"
#include "shared/BucketNode.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/DispatchView.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapCtl.h"
#include "shared/HashTable.h"
#include "shared/InstancePool.h"
#include "shared/ManagedObject.h"
#include "shared/PointerBlockPool.h"
#include "shared/PolymorphicObject.h"
#include "shared/PoolState.h"
#include "shared/RefBase.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/ScatterTableEntry.h"
#include "shared/SlotBlock.h"
#include "shared/TableEntry.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "shared/VolInt.h"
#include "shared/Extra.h"
#include "shared/ResourceId.h"
#include "shared/RefCountedObject.h"
#include "shared/HeldObject.h"
#include "shared/OwnedObject.h"
#include "fields/BGSGrassManager.h"
#include "types/BGSGrassManager.h"
#include "types/BSIOStreamTraits.h"
#include "types/BSGrassShaderProperty.h"
#include "types/NiNode.h"
#include "types/BSInstanceTriShape.h"
#include "types/BSGeometry.h"
#include "types/NiProperty.h"
#include "types/NiShadeProperty.h"
#include "types/ExtraDataList.h"
#include "BSFixedString.h"
#include "enums/BSContainer.h"
#include "enums/BSResource.h"

// @f4 0x14018f7d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGrassManager_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSGrassManager_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSGrassManager_lambda_3917b636_operator_call

// @f4 0x14018f820  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGrassManager_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGrassManager_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSGrassManager_lambda_4b841932_operator_call

// @f4 0x14018f870  shared/misc/BGSGrassManager.cpp:121
namespace ns_BGSQueuedGrassModelHandles_ctor {
class QueuedFile;
// BGSQueuedGrassModelHandles: a BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2> (primary vtable at +0,
// BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BGSQueuedGrassModelHandles {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    volatile uint32_t queueState;  // shared with the loader threads
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t BusyList;
};

// vtables of the collection base and of BGSQueuedGrassModelHandles (primary, PostFlushNotify) (src: RTTI)
extern const void* const BSQueuedResourceCollection_vftable_BSModelDB_QueuedFile[];
extern const void* const BSQueuedResourceCollection_vftable_BSModelDB_IEntryDB[];
extern const void* const BGSQueuedGrassModelHandles_vftable_QueuedFile[];
extern const void* const BGSQueuedGrassModelHandles_vftable_BSResource[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(BGSQueuedGrassModelHandles* collection, void* arg1, void* arg2, bool arg3);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BGSQueuedGrassModelHandles (BSQueuedResourceCollection constructor inlined)
BGSQueuedGrassModelHandles* ConstructBGSQueuedGrassModelHandles(BGSQueuedGrassModelHandles* handles, void* aePriority, QueuedFile* apParent)
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(handles, aePriority, apParent, true);
    handles->vtable = BSQueuedResourceCollection_vftable_BSModelDB_QueuedFile;
    handles->postFlushNotifyVtable = BSQueuedResourceCollection_vftable_BSModelDB_IEntryDB;
    handles->queueState = 0x80000000;
    BSTArrayBase_ctor(&handles->queueSize);
    handles->BusyList = -1;
    handles->vtable = BGSQueuedGrassModelHandles_vftable_QueuedFile;
    handles->postFlushNotifyVtable = BGSQueuedGrassModelHandles_vftable_BSResource;
    return handles;
}
}   // namespace ns_BGSQueuedGrassModelHandles_ctor

// @f4 0x14018fe50  shared/misc/BGSGrassManager.cpp:185
namespace ns_BGSGrassManager_dtor {
class MemoryManager;
void BGSGrassManager_dtor(uint8_t *self);
class MemoryManager {
    friend void BGSGrassManager_dtor(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint64_t BSTSingletonSDMBase_pinstanceS_BGSGrassManager;
extern __declspec(thread) uint32_t etMemContextS;

void BSTArray_NiPointer_BSInstanceTriShape_BSTArrayHeapAllocator_dtor(uint8_t *);
void BSTScatterTableBase_dtor_GrassType(uint8_t *);

inline uint32_t decref_19(int64_t * v1, int64_t * v4)
{
    uint32_t count = _InterlockedDecrement((long *)&*v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v4 + 8))(v4);
    }
    return count;
}

void BGSGrassManager_dtor(uint8_t *self)
{
    int64_t *v1;
    struct { uint32_t v; } w_v2;
    uint8_t *v3;
    int64_t *v4;

    w_v2.v = etMemContextS;
    etMemContextS = 0x20;
    ((BGSGrassManager *)(self))->Clear();
    v3 = *(uint8_t * *)&((fields::BGSGrassManager *)self)->pInstanceData;
    if (v3 != (uint8_t *)0x0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(v3), false);
    }
    etMemContextS = w_v2.v;
    v4 = *(int64_t * *)&((fields::BGSGrassManager *)self)->spGrassNode_m_pObject;
    if (v4 != (int64_t *)0x0) {
        v1 = v4 + 1;
        decref_19(v1, v4);
    }
    BSTArray_NiPointer_BSInstanceTriShape_BSTArrayHeapAllocator_dtor ((uint8_t *)(self + 0x40));
    BSTScatterTableBase_dtor_GrassType ((uint8_t *)(self + 0x10));
    BSTSingletonSDMBase_pinstanceS_BGSGrassManager = 0;
    return;
}
}   // namespace ns_BGSGrassManager_dtor

// @f4 0x140191160  shared/misc/BGSGrassManager.cpp:830
namespace ns_BGSGrassManager_AddCellGrassFromFile {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern bool BSMultiStreamInstanceTriShape_bQueuedGroupAttach;
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(void *);
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase *, void *, unsigned, unsigned, unsigned);
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, void *, unsigned, unsigned);
struct GrassAllocatorFunctor {
  const void **vtable;
  BSTArrayHeapAllocator *allocator;
};
template <class T> struct GrassArray : BSTArrayHeapAllocator, BSTArrayBase {
  __forceinline GrassArray() {
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(&size);
  }
  __forceinline void reserve(unsigned requested) {
    unsigned current = capacity;
    if (requested > current) {
      GrassAllocatorFunctor f = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
      BSTArrayBase_SetAllocSize(this, &f, current, requested, sizeof(T));
    }
  }
  __forceinline void push_back(const T &value) {
    unsigned current = capacity;
    GrassAllocatorFunctor f = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(this, &f, current, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      new (static_cast<T *>(data) + index) T(value);
    }
  }
  __forceinline void appendGroup(T value) {
    unsigned current = capacity;
    GrassAllocatorFunctor f = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(this, &f, current, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    {
      new (static_cast<T *>(data) + index) T(value);
    }
  }
};
class BSFixedString {
public:
  const char *data;
  BSFixedString() throw();
  ~BSFixedString() throw();
  BSFixedString &operator=(const BSFixedString &) throw();
};
class BSInstanceTriShape {
public:
  struct Methods {
    void *destructor;
    void (*deleteThis)(BSInstanceTriShape *);
  } *methods;
  long refCount;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer &operator=(T *next) {
    T *old = ptr;
    if (old != next) {
      if (next)
        _InterlockedIncrement(&next->refCount);
      ptr = next;
      if (old) {
        long remaining = _InterlockedDecrement(&old->refCount);
        if (remaining == 0)
          old->methods->deleteThis(old);
      }
    }
    return *this;
  }
};
struct CellGrassData {
  unsigned __int64 uiGrassTypeKey;
  BSFixedString GrassModelKey;
  NiPointer<BSInstanceTriShape> pTriShape;
  GrassArray<unsigned> HandleA;
  __forceinline CellGrassData() {}
};
class TESWorldSpace {
public:
  struct Methods {
    void *formMethods[58];
    const char *(*editorID)(TESWorldSpace *);
  } *methods;
};
class TESObjectCELL {
public:
  char form[0x40];
  unsigned char cellFlags;
  ExtraDataList *extraList;
  char cellData[0x78];
  TESWorldSpace *worldSpace;
  TESWorldSpace *world() const { return cellFlags & 1 ? 0 : worldSpace; }
};
extern void TESObjectCELL_GetDataXandY(const TESObjectCELL *, int &, int &);
extern GrassArray<CellGrassData *> *ExtraDataList_GetGrassHandleArray(ExtraDataList *, bool);
extern CellGrassData *TESObjectCELL_GetGrassData(TESObjectCELL *, BSInstanceTriShape *);
extern int BSsprintf_char_uint64(char *, size_t, const char *, ...);
namespace BSResource {
class Location;
}
class BSIStream {
public:
  BSIOStreamTraits traits;
  BSIStream(const char *, BSResource::Location *, bool) throw();
  virtual ~BSIStream() throw();
};
class GrassParam {
public:
  const char *pcGeomFilename;
  unsigned iGrassID;
  float fPositionRange, fHeightRange, fColorRange, fWaveOffsetRange,
      fWavePeriod;
  bool bVertexLighting, bUniformScaing, bFitToSlope, bWind;
  GrassParam() throw();
};
class BGSGrassManager {
public:
  bool AddCellGrassFromFile(TESObjectCELL &arCell) throw();
};
extern BSInstanceTriShape *BGSGrassManager_LoadGrassType(BGSGrassManager *, GrassParam *, int,
                                         int, unsigned __int64 &,
                                         BSFixedString &);
extern void BSMultiStreamInstanceTriShape_AddGroupQueued(BSInstanceTriShape *, BSIStream *,
                          GrassArray<unsigned> *);
extern unsigned BSMultiStreamInstanceTriShape_AddGroup(BSInstanceTriShape *, BSIStream *);

// src: PC_PDB_2019 0x140191160
bool BGSGrassManager::AddCellGrassFromFile(TESObjectCELL &arCell) throw() {
  int icellx = 0;
  int icelly = 0;
  TESObjectCELL_GetDataXandY(&arCell, icellx, icelly);
  const int grassX = icellx / 12, grassY = icelly / 12;
  GrassArray<CellGrassData *> *records = ExtraDataList_GetGrassHandleArray(arCell.extraList, true);
  bool loaded = false;
  char pfilename[260];
  TESWorldSpace *world = arCell.world();
  BSsprintf_char_uint64(pfilename, sizeof(pfilename), "Grass\\%sx%04dy%04d.gid",
                world->methods->editorID(world), icellx, icelly);
  BSIStream is(pfilename, 0, false);
  if (is.traits.bValid) {
    loaded = true;
    unsigned uinumdata;
    is.traits.Read(&uinumdata, sizeof(uinumdata));
    records->reserve(records->size + uinumdata);
    for (unsigned i = 0; i < uinumdata; ++i) {
      char modelfilename[260];
      unsigned uimodelfilenamelen;
      is.traits.Read(&uimodelfilenamelen, sizeof(uimodelfilenamelen));
      is.traits.Read(modelfilename, uimodelfilenamelen);
      GrassParam gp;
      gp.pcGeomFilename = modelfilename;
      is.traits.Read(&gp.fWavePeriod, 4);
      is.traits.Read(&gp.iGrassID, 4);
      is.traits.Read(&gp.bFitToSlope, 1);
      is.traits.Read(&gp.bUniformScaing, 1);
      is.traits.Read(&gp.bVertexLighting, 1);
      unsigned uinumgroups;
      is.traits.Read(&uinumgroups, 4);
      BSFixedString grassName;
      unsigned __int64 uitypekey;
      BSInstanceTriShape *shape =
          BGSGrassManager_LoadGrassType(this, &gp, grassX, grassY, uitypekey, grassName);
      if (shape) {
        CellGrassData *record = TESObjectCELL_GetGrassData(&arCell, shape);
        if (!record) {
          if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
          record = new (
              MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),
                            sizeof(CellGrassData), 0, false)) CellGrassData;
          record->pTriShape = shape;
          record->uiGrassTypeKey = uitypekey;
          record->GrassModelKey = grassName;
          records->push_back(record);
        }
        for (unsigned group = 0; group < uinumgroups; ++group) {
          if (BSMultiStreamInstanceTriShape_bQueuedGroupAttach)
            BSMultiStreamInstanceTriShape_AddGroupQueued(shape, &is, &record->HandleA);
          else
            record->HandleA.appendGroup(BSMultiStreamInstanceTriShape_AddGroup(shape, &is));
        }
      } else {
        i = uinumdata;
      }
    }
  }
  return loaded;
}
}   // namespace ns_BGSGrassManager_AddCellGrassFromFile

// @f4 0x1401919f0  shared/misc/BGSGrassManager.cpp:959
namespace ns_BGSGrassManager_ShowCellGrass {
struct Slot {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint8_t unk50;
    uint8_t active;
};

struct SlotTable {
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    Slot** slots;
};

struct Entry {
    uint64_t key;
    SlotTable** binding;
    Entry* next;
};

struct IndexIterator {
    IndexIterator(uint32_t* p) : ptr(p) {}
    uint32_t operator*() const { return *ptr; }
    IndexIterator& operator++() { ++ptr; return *this; }
    bool operator!=(const IndexIterator& other) const { return ptr != other.ptr; }
    uint32_t* ptr;
};

struct IndexArray {
    IndexIterator begin() { return IndexIterator(size == 0 ? 0 : data); }
    IndexIterator end() { return IndexIterator(size == 0 ? 0 : data + size); }
    uint32_t* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
};

struct Item {
    uint64_t key;
    uint64_t unk08;
    uint64_t unk10;
    IndexArray indices;
};

struct ItemArray {
    Item** data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
};

struct TESObjectCELL {
    uint64_t unk0;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName;
    uint64_t GrassCreateLock;
    uint64_t GrassTaskLock;
    uint64_t unk40;
    ExtraDataList* spExtraList;
};

class BGSGrassManager {
public:
    void BGSGrassManager_ShowCellGrass(TESObjectCELL& source, bool flag);
    bool Lookup(const Item* item, uint32_t hash, SlotTable**& binding);

    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t GrassTypeMap_uiSize;
    uint64_t unk18;
    Entry* GrassTypeMap_pTerminator;
    uint64_t unk28;
    Entry* GrassTypeMap_pTable;
};

ItemArray* ExtraDataList_GetGrassHandleArray(void* owner, uint32_t arg);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

bool BGSGrassManager::Lookup(const Item* item, uint32_t hash, SlotTable**& binding)
{
    Entry* found = 0;
    Entry* entry = 0;
    if (GrassTypeMap_pTable)
        entry = (Entry*)((uint8_t*)GrassTypeMap_pTable + (size_t)((GrassTypeMap_uiSize - 1) & hash) * 0x18);
    if (entry && entry->next) {
        do {
            if (entry->key == item->key) {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != GrassTypeMap_pTerminator);
    }
    bool ok = found != 0;
    if (ok)
        binding = found->binding;
    return ok;
}

void BGSGrassManager::BGSGrassManager_ShowCellGrass(TESObjectCELL& source, bool abShow)
{
    ItemArray* array = ExtraDataList_GetGrassHandleArray(source.spExtraList, 0);
    if (!array)
        return;
    for (uint32_t i = 0; i < array->size; ++i) {
        Item* item = array->data[i];
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, item->key, 0);
        SlotTable** binding;
        if (Lookup(item, hash, binding)) {
            SlotTable* table = *binding;
            if (table) {
                IndexIterator it = item->indices.begin();
                IndexIterator end = item->indices.end();
                for (; it != end; ++it) {
                    Slot* slot = table->slots[*it];
                    if (slot)
                        slot->active = (abShow == 0);
                }
            }
        }
    }
}
}   // namespace ns_BGSGrassManager_ShowCellGrass

// @f4 0x140191d20  shared/misc/BGSGrassManager.cpp:1164
namespace ns_BGSGrassManager_SetEnabled {
class BGSGrassManager;
extern "C" uint8_t bDrawShaderGrass_uValue_str;
extern "C" float fGrassMinStartFadeDistance_uValue_str;
extern "C" float fGrassStartFadeDistance_uValue_str;
extern "C" float real_3f000000;

extern "C" void BGSGrassManager_SetEnabled(BGSGrassManager* self, bool abEnabled)
{
    if (abEnabled != 0 && bDrawShaderGrass_uValue_str != 0) {
        float threshold = real_3f000000 + fGrassMinStartFadeDistance_uValue_str;
        if (fGrassStartFadeDistance_uValue_str >= threshold) {
            *(reinterpret_cast<uint8_t*>(self) + 0x80) = 1;
            return;
        }
    }
    *(reinterpret_cast<uint8_t*>(self) + 0x80) = 0;
}
}   // namespace ns_BGSGrassManager_SetEnabled

// @f4 0x140191d60  shared/misc/BGSGrassManager.cpp:194


extern float fGrassFadeRange_uValue_str;
extern float fGrassStartFadeDistance_uValue_str;
extern uint32_t uGridsToLoad_uValue_str;

// src: PC_PDB_2019 0x140191d60
void BGSGrassManager::UpdateGrassRadius() {
    fGrassRadius = fGrassStartFadeDistance_uValue_str + fGrassFadeRange_uValue_str;
    float limit = (float)(int64_t)(uint32_t)(uGridsToLoad_uValue_str << 12);
    if (fGrassRadius > limit) fGrassRadius = limit;
    float nearFade = fGrassStartFadeDistance_uValue_str;
    if (nearFade > fGrassRadius) nearFade = fGrassRadius;
    BSGrassShaderProperty::SetFadeParameters(0.0f, 0.0f, nearFade, fGrassRadius);
}

// @f4 0x140191dc0  shared/misc/BGSGrassManager.cpp:1196
namespace ns_BGSGrassManager_CreateCellGrassDirectory {

struct FileID
{
    uint32_t nameHash;
    uint32_t extension;
};

extern ResourceId CellGrassDir;

ResourceId* BSResource_ID_ctor_char_BSResourceID(ResourceId* id, const char* path);
FileID* BSResource_FileID_ctor_char(FileID* hash, const char* name);
void BSResource_SDirectory2_ReplicateDirTo(const ResourceId* path, const ResourceId* replacement, bool matchExtension, uint32_t extension);

void BGSGrassManager_CreateCellGrassDirectory()
{
    ResourceId grassDir;
    BSResource_ID_ctor_char_BSResourceID(&grassDir, "meshes\\landscape\\grass\\");

    FileID nifName;
    const FileID* nif = BSResource_FileID_ctor_char(&nifName, ".nif");
    BSResource_SDirectory2_ReplicateDirTo(&grassDir, &CellGrassDir, true, nif->extension);
}
}   // namespace ns_BGSGrassManager_CreateCellGrassDirectory

// @f4 0x140192830  shared/misc/BGSGrassManager.cpp:442
namespace ns_BGSGrassManager_CheckCreateFromDensity {
namespace BSRandom { int Int(int aMin, int aMax); }

class BGSGrassManager
{
public:
    bool CheckCreateFromDensity(float fgrassSizeInv, const float* apfDensityA, float afX, float afY);
};

// src: PC_PDB_2019 0x140192830
bool BGSGrassManager::CheckCreateFromDensity(float fgrassSizeInv, const float* apfDensityA, float afX, float afY)
{
    float fx = afX * 2.0f * fgrassSizeInv;
    float fy = afY * 2.0f * fgrassSizeInv;
    int ix = (int)fx;
    int iy = (int)fy;
    fx -= (float)ix;
    fy -= (float)iy;
    float d00 = apfDensityA[iy * 3 + ix];
    float d01 = apfDensityA[iy * 3 + ix + 1];
    float d10 = apfDensityA[(iy + 1) * 3 + ix];
    float d11 = apfDensityA[(iy + 1) * 3 + ix + 1];
    float density = ((1.0f - fx) * d00 + fx * d01) * (1.0f - fy) + ((1.0f - fx) * d10 + fx * d11) * fy;
    int threshold = (int)(__int64)(density * 32768.0f);
    return threshold != 0 && BSRandom::Int(0, 0x7fff) < threshold;
}
}   // namespace ns_BGSGrassManager_CheckCreateFromDensity

// @f4 0x140193150  shared/misc/BGSGrassManager.cpp:713
namespace ns_ReadFromBuffer {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

unsigned int ReadFromBuffer(unsigned __int64 apInBufferEnd, Arg1* arpInBufferCursor, unsigned __int64 apOutBuffer, unsigned int auiToRead)
{
	unsigned __int64 v0 = arpInBufferCursor->u0;
	if (v0 < apInBufferEnd)
	{
	unsigned int v1;
	v1 = (unsigned int)auiToRead;
	if (((unsigned __int64)((unsigned int)auiToRead) + v0) > apInBufferEnd)
	{
	v1 = (unsigned int)apInBufferEnd - (unsigned int)v0;
	}
	memcpy_s((void*)apOutBuffer, (unsigned int)auiToRead, (const void*)v0, v1);
	arpInBufferCursor->u0 = arpInBufferCursor->u0 + (unsigned __int64)v1;
	return v1;
	}
	return 0;
}
}   // namespace ns_ReadFromBuffer

// @f4 0x140193410  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGrassManager_lambda_e7c8f72a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSGrassManager_lambda_e7c8f72a_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSGrassManager_lambda_e7c8f72a_operator_call

// @f4 0x140193490  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGrassManager_lambda_ac16a980_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSGrassManager_lambda_ac16a980_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSGrassManager_lambda_ac16a980_operator_call

// @f4 0x140193560  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGrassManager_lambda_37513625_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSGrassManager_lambda_37513625_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGrassManager_lambda_37513625_operator_call

// @f4 0x140193580  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGrassManager_lambda_37513625_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSGrassManager_lambda_37513625_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGrassManager_lambda_37513625_helper_func_cdecl

// @f4 0x1401935f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGrassManager_lambda_ab5d7a4d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGrassManager_lambda_ab5d7a4d_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGrassManager_lambda_ab5d7a4d_operator_call

// @f4 0x140193640  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGrassManager_lambda_ab5d7a4d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGrassManager_lambda_ab5d7a4d_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGrassManager_lambda_ab5d7a4d_helper_func_cdecl

// @f4 0x1401936c0  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_NiNode_BSModelDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
struct EntryBase;
void BSResource_EntryBase_ctor_BSResourceEntryDB(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor_BSResourceEntryDB(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
};
namespace BSModelDB {
struct DBTraits;
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiNode>,
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
extern ResourceEntry BSResource_REntryCache_deadbeef_NiNode;
ResourceEntry **BSResource_REntryCache_Search_NiNode(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create_NiPointer_NiNode_BSModelDB(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones_NiNode(Cache *);

// src: PC_PDB_2019 0x1401936c0
template <>
template <>
ResourceEntry *Cache::Acquire<void(const ResourceEntry &)>(
    const ID &arID, void (&arFunctor)(const ResourceEntry &)) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_NiNode(this, arID, &BSResource_REntryCache_deadbeef_NiNode);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &BSResource_REntryCache_deadbeef_NiNode;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create_NiPointer_NiNode_BSModelDB(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_NiNode(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *old = ppTable[i];
        if (old && old != &BSResource_REntryCache_deadbeef_NiNode)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_NiNode_BSModelDB

// @f4 0x140193a50  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_lambda_94f3b8e4 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor_BSResourceEntryDB(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor_BSResourceEntryDB(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> class Entry : public EntryBase {
public:
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> class EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> class REntryCache {
public:
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
};
namespace BSModelDB {
struct DBTraits;
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiNode>,
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource
class lambda_94f3b8e40301ab4a3ff1ae6b97e1f822 {
public:
  BSResource::SDirectory2::Cursor *&cursor;
  void operator()(BSResource::ResourceEntry &entry) const {
    BSResource::SDirectory2::Retrieve(*cursor, entry.pStream);
  }
};
namespace BSResource {

extern ResourceEntry BSResource_REntryCache_deadbeef_NiNode;
ResourceEntry **BSResource_REntryCache_Search_NiNode(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create_NiPointer_NiNode_BSModelDB(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones_NiNode(Cache *);

// src: PC_PDB_2019 0x140193a50
template <>
template <>
ResourceEntry *Cache::Acquire<lambda_94f3b8e40301ab4a3ff1ae6b97e1f822>(
    const ID &arID, const lambda_94f3b8e40301ab4a3ff1ae6b97e1f822 &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_NiNode(this, arID, &BSResource_REntryCache_deadbeef_NiNode);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &BSResource_REntryCache_deadbeef_NiNode;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create_NiPointer_NiNode_BSModelDB(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_NiNode(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &BSResource_REntryCache_deadbeef_NiNode)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_lambda_94f3b8e4

// @f4 0x140193e00  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSInstanceTriShape {

// Smart pointer that adds a reference when built from a raw pointer.
template <class T>
class RefPointer {
public:
    RefPointer(T* other) : object(other) {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }

    T* object;
};

// BSTArray of counted references on the heap allocator.
struct RefArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BSInstanceTriShape(RefCountedObject* item);
};

uint32_t RefArray::BSTArray_Add_BSInstanceTriShape(RefCountedObject* aP0) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(RefPointer<RefCountedObject>));
    if (index != 0xFFFFFFFF)
        new (static_cast<RefPointer<RefCountedObject>*>(data) + index) RefPointer<RefCountedObject>(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_BSInstanceTriShape

// @f4 0x140193e70  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_CellGrassData_BSTArrayHeapAllocator {
struct EightByteArrayStorage {
    uint64_t* data;
    uint32_t capacity;
};
struct EightByteArray : EightByteArrayStorage {
    uint32_t size;
};
struct HeapAllocatorView {
    const void* dispatch;
    EightByteArray* array;
};
extern "C" const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern "C" bool BSTArrayBase_SetAllocSize(uint32_t* size, HeapAllocatorView* allocator,
                              uint32_t capacity, uint32_t requested, uint32_t elementSize);

extern "C" void AllocateSufficient_CellGrassData_BSTArrayHeapAllocator(EightByteArray* arArray, uint32_t auiNumToAdd)
{
    const uint32_t requested = arArray->size + auiNumToAdd;
    if (requested > arArray->capacity) {
        HeapAllocatorView allocator = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, arArray };
        BSTArrayBase_SetAllocSize(&arArray->size, &allocator, arArray->capacity, requested, sizeof(uint64_t));
    }
}
}   // namespace ns_AllocateSufficient_CellGrassData_BSTArrayHeapAllocator

// @f4 0x140193ef0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_GrassType {
struct PointerMapEntry
{
    const void* key;
    void* value;
    PointerMapEntry* next;
};

struct PointerMap
{
    uint32_t growthLimit;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    PointerMapEntry* chainEnd;
};

struct RemovalOutput
{
    void** destination;

    void Store(void* value) const { *destination = value; }
};

bool BSTScatterTableKernel_ConditionalRemoveAt_GrassType(PointerMap* map, PointerMapEntry* apTable, uint32_t auiHashValue, const void* const& arKey, const RemovalOutput& arFunctor)
{
    bool removed = false;
    if (apTable)
    {
        PointerMapEntry* entry = apTable + ((map->capacity - 1) & auiHashValue);
        if (entry->next)
        {
            PointerMapEntry* previous = 0;
            do
            {
                if (entry->key == arKey)
                {
                    removed = true;
                    arFunctor.Store(entry->value);
                    PointerMapEntry* next = entry->next;
                    if (next == map->chainEnd)
                    {
                        if (previous)
                        {
                            previous->next = map->chainEnd;
                        }
                        entry->next = 0;
                    }
                    else
                    {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                        next->next = 0;
                    }
                    ++map->freeCount;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->chainEnd);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_GrassType

// @f4 0x140194040  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_GrassType_BGSGrassManager(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}

// @f4 0x1401940b0  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_BGSGrassManager {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_BGSGrassManager(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_BGSGrassManager
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140194170  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSGrassManager_2 {
// BSTScatterTableBase_KillTable_BGSGrassManager_2: clears a hash map. Every occupied entry is passed to a_visitor and unlinked.
// When a_release is set the entry block goes back to the pool. The free and good counts are
// reset to the remaining capacity.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct NameKey
{
    void* data;
};

struct NameEntry
{
    void* value;
    NameKey key;
    NameEntry* next;
};

typedef void (*EntryVisitor)(NameEntry* a_entry, NameKey* a_key);

struct NameMap
{
    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int good;
    void* sentinel;
    void* unk18;
    NameEntry* entries;
};

void BSTScatterTableBase_KillTable_BGSGrassManager_2(NameMap* a_map, EntryVisitor aFunctor, bool abFreeMemory)
{
    NameEntry* entry = a_map->entries;
    if (entry) {
        unsigned int remaining = a_map->capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                aFunctor(entry, &entry->key);
                entry->next = 0;
            }
            ++entry;
        }
        if (abFreeMemory) {
            NameEntry* block = a_map->entries;
            if (MemoryManager_Instance_uiinitFence.state != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            a_map->capacity = 0;
            a_map->entries = 0;
        }
    } else {
        a_map->capacity = 0;
    }
    a_map->free = a_map->capacity;
    a_map->good = a_map->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSGrassManager_2

// @f4 0x140194230  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_uint64_GrassType_BSTScatterTableHeapAllocator {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_uint64_GrassType_BSTScatterTableHeapAllocator(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_uint64_GrassType_BSTScatterTableHeapAllocator
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401942f0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint64_GrassType_BSContainer {

// One chained hash-table slot.
struct HashEntry
{
    void* key;                      // 0x00
    HeldObject* value;    // 0x08
    HashEntry* next;      // 0x10
};

// The table: bucket array at 0x20.
struct HashTable
{
    int unk00;
    uint32_t count;      // 0x04
    uint32_t limit;      // 0x08
    uint32_t unk0C;      // 0x0C
    void* end;           // 0x10
    int m_version;
    HashEntry* buckets;   // 0x20
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void GrassType_scalar_deleting_dtor(HeldObject* object, uint32_t flags);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

// Releases every node of the table and optionally frees its bucket array.
void BSTScatterTableBase_KillTable_uint64_GrassType_BSContainer(HashTable* table, void* aFunctor, bool abFreeMemory)
{
    HashEntry* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                if (entry->value != 0)
                    GrassType_scalar_deleting_dtor(entry->value, 1);
                entry->next = 0;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            HashEntry* block = table->buckets;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)block, 0);
            table->count = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->limit = table->count;
    table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint64_GrassType_BSContainer

// @f4 0x140194400  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_uint64_GrassType_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_GrassType(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_uint64_GrassType_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_uint64_GrassType_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_GrassType(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_uint64_GrassType_NoOpPreviousValueFunctor

// @f4 0x140194570  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_GrassType_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_GrassType(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_uint64_GrassType_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_uint64_GrassType_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_uint64_GrassType_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_GrassType(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_GrassType_BSTScatterTableKernel

// @f4 0x1401946c0  bscore/BSTScatterTable.h:1679
namespace ns_BSTDefaultScatterTable_unsigned_int64_GrassType_ctor {
void BSTScatterTableBase_ctor_GrassType(void* apThis);

void* BSTDefaultScatterTable_unsigned_int64_GrassType_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_GrassType(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_unsigned_int64_GrassType_ctor

// @f4 0x140194720  bscore/bsthashmap.h:455
namespace ns_BSTHashMap_unsigned_int64_GrassType_BSTDefaultScatterTable_ctor {
void BSTScatterTableBase_ctor_GrassType(void*);

void* BSTHashMap_unsigned_int64_GrassType_BSTDefaultScatterTable_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_GrassType(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMap_unsigned_int64_GrassType_BSTDefaultScatterTable_ctor

// @f4 0x140194780  bscore/bsthashmap.h:153
void BSTScatterTableBase_ctor_GrassType(void*);

void* BSTHashMapBase_ctor_GrassType(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_GrassType(ptr);
    return apArg1;
}

// @f4 0x1401947a0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_NiNode {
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

void* BSTObjectArena_ctor_NiNode(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_NiNode

// @f4 0x140194820  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_GrassType {
void BSTScatterTableBase_ctor_GrassType(void* apThis);

void* BSTScatterTable_ctor_GrassType(void* apThis)
{
	BSTScatterTableBase_ctor_GrassType(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_GrassType

// @f4 0x140194880  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_GrassType {
extern char BSTScatterTableKernel_deadbeef_GrassType;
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
Table* BSTScatterTableBase_ctor_GrassType(Table* table, uint32_t auiSize)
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
    table->field_10 = &BSTScatterTableKernel_deadbeef_GrassType;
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
}   // namespace ns_BSTScatterTableBase_ctor_GrassType

// @f4 0x140194ab0  bsresource/bsresourceentry.h:140
namespace ns_BSResource_Entry_ctor_NiPointer_NiNode_BSModelDB {
struct Object
{
    uint8_t unknown000[0x18];
    uint64_t unknown018;
    uint64_t unknown020;
    uint32_t unknown028;
};

void BSResource_EntryBase_ctor_BSResourceEntryDB(Object* object);

Object* BSResource_Entry_ctor_NiPointer_NiNode_BSModelDB(Object* object)
{
    BSResource_EntryBase_ctor_BSResourceEntryDB(object);
    object->unknown018 = 0;
    object->unknown020 = 0;
    object->unknown028 = 0;
    return object;
}
}   // namespace ns_BSResource_Entry_ctor_NiPointer_NiNode_BSModelDB

// @f4 0x140194bf0  bsresource/BSResourceEntryDB.h:436
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSModelDB_ArgsType {
// src: PC_PDB_2019 type information
class BSStringPool
{
public:
    struct Entry;
};

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther);  // src: PC_PDB_2019 0x141b41d70

private:
    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 type information
enum ENUM_LOD_MULT : int;

namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            ArgsType(const ArgsType& arOther)
                : eLODFadeMult(arOther.eLODFadeMult), uiLoadLevel(arOther.uiLoadLevel),
                  bPrepareAfterLoad(arOther.bPrepareAfterLoad), bFaceGenModel(arOther.bFaceGenModel),
                  bUseErrorMarker(arOther.bUseErrorMarker), bPerformProcess(arOther.bPerformProcess),
                  bCreateFadeNode(arOther.bCreateFadeNode), bLoadTextures(arOther.bLoadTextures)
            {
            }

            ENUM_LOD_MULT eLODFadeMult;
            unsigned int uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };
}

// src: PC_PDB_2019 type information
namespace BSResource
{
    template <class Traits>
    class EntryDB;

    template <class Traits, class DB>
    class EntryDBTraits
    {
    public:
        struct CArgs
        {
            CArgs(BSFixedString&& aNameText, const typename Traits::ArgsType& arUserArgs);

            typename Traits::ArgsType UserArgs;
            BSFixedString NameText;
        };
    };

    // src: PC_PDB_2019 0x140194bf0
    template <>
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs::CArgs(
        BSFixedString&& aNameText, const BSModelDB::DBTraits::ArgsType& arUserArgs)
        : UserArgs(arUserArgs), NameText(aNameText)
    {
    }
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSModelDB_ArgsType

// @f4 0x140194c80  bsresource/BSResourceEntryDB.h:440
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSGrassManager {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    void* data;
};

namespace BSModelDB
{
struct DBTraits
{
    struct ArgsType
    {
        uint32_t eLODFadeMult;
        uint32_t uiLoadLevel;
        bool bPrepareAfterLoad : 1;
        bool bFaceGenModel : 1;
        bool bUseErrorMarker : 1;
        bool bPerformProcess : 1;
        bool bCreateFadeNode : 1;
        bool bLoadTextures : 1;

        ArgsType(const ArgsType& other)
            : eLODFadeMult(other.eLODFadeMult)
            , uiLoadLevel(other.uiLoadLevel)
            , bPrepareAfterLoad(other.bPrepareAfterLoad)
            , bFaceGenModel(other.bFaceGenModel)
            , bUseErrorMarker(other.bUseErrorMarker)
            , bPerformProcess(other.bPerformProcess)
            , bCreateFadeNode(other.bCreateFadeNode)
            , bLoadTextures(other.bLoadTextures)
        {
        }
    };
};
}

namespace BSResource
{
template <class T>
class EntryDB
{
};

template <class TDBTraits, class TEntryDB>
class EntryDBTraits
{
public:
    struct CArgs
    {
        CArgs(const CArgs& arRhs);

        BSModelDB::DBTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};
}

// src: PC_PDB_2019 0x140194c80
BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs::CArgs(const CArgs& arRhs)
    : UserArgs(arRhs.UserArgs)
    , NameText(arRhs.NameText)
{
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSGrassManager

// @f4 0x140194d10
namespace ns_CellGrassData_ctor {
// src: PC_PDB_2019 0x140194d10


// Constructor: it builds the shared member at +0x08, clears a pointer-sized member, then constructs
// the array member (element count, then heap allocator).  Neither BSTArrayBase constructor is
// declared in include/BSTArray.h yet, so both are called by placeholder, as that header asks.

void BSFixedString_ctor(void* apThis);   // constructor of the member at +0x08

struct MemberCtor
{
	void BSFixedString_ctor();
	void* m_pData;      // +0x00
	MemberCtor() { BSFixedString_ctor(); }
};

struct ArrayCountCtor
{
	void BSTArrayHeapAllocator_ctor();
	int m_iSize;       // +0x00
	int m_iCapacity;   // +0x04
	int m_auPad0[2];   // +0x08
	ArrayCountCtor() { BSTArrayHeapAllocator_ctor(); }
};

struct HeapCtor
{
	void BSTArrayBase_ctor();
	void*        m_pData;      // +0x00
	unsigned int m_iCapacity;  // +0x08
	unsigned int m_uiPad;      // +0x0c
	HeapCtor() { BSTArrayBase_ctor(); }
};

struct ArrayPair
{
	ArrayCountCtor m_count;   // +0x00
	HeapCtor       m_alloc;   // +0x10
};

class LocalC
{
public:
	LocalC();

	unsigned char m_auPad00[0x08];
	MemberCtor m_m08;        // +0x08
	unsigned long long    m_q10;       // +0x10
	ArrayPair   m_arr;       // +0x18
};

LocalC::LocalC()
	: m_q10(0)
{
}
}   // namespace ns_CellGrassData_ctor

// @f4 0x140194d70  bsmain/BSQueuedResourceCollection.h:109
namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSModelDB_2 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
};

void BSFixedString_ctor_3(uint8_t* destination, uint8_t* source);

Object* BSQueuedResourceCollection_HandleEntry_ctor_BSModelDB_2(Object* destination, Object* aRhs)
{
    destination->unknown000 = aRhs->unknown000;
    aRhs->unknown000 = 0;
    BSFixedString_ctor_3(destination->unknown008, aRhs->unknown008);
    destination->unknown010 = aRhs->unknown010;
    aRhs->unknown010 = 0xffffffff;
    return destination;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSModelDB_2

// @f4 0x140194dc0  bsmain/BSQueuedResourceCollection.h:104
namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSModelDB_RHandleType_NiPointer_NiNode {
void BSFixedString_ctor_3(void* object, void* context);

struct Object
{
    void* unknown000;
    uint8_t unknown008[0x8];
    int unknown010;
};

Object* BSQueuedResourceCollection_HandleEntry_ctor_BSModelDB_RHandleType_NiPointer_NiNode(Object* object, void** amHandle, void* amName)
{
    object->unknown000 = *amHandle;
    *amHandle = nullptr;
    BSFixedString_ctor_3(&object->unknown008, amName);
    object->unknown010 = -1;
    return object;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSModelDB_RHandleType_NiPointer_NiNode

// @f4 0x140194e50  bsresource/BSResourceLooseFiles.h:41
namespace ns_BSResource_LooseFileLocation_ctor_BGSGrassManager {
// A resource location that names a loose file on disk: the vtable, a flag,
// the file name string and two trailing fields.  src: RTTI
// (??_7LooseFileLocation@BSResource@@6B@)
struct LooseFileLocation
{
    void* vtable;       // 0x00
    uint8_t flag08;     // 0x08
    uint8_t pad09[7];
    void* name;         // 0x10 (BSFixedString)
    uint32_t flags18;   // 0x18
    uint8_t flag1c;     // 0x1c
};

extern "C" void* BSResource_LooseFileLocation_vftable[];  // src: RTTI - LooseFileLocation vtable

// Constructs a BSFixedString from a character string.
// src: symbol (??0BSFixedString@@QEAA@PEBD@Z)
extern "C" void BSFixedString_ctor_char(void* string, const char* text);

// Builds a loose-file location for the given path.
extern "C" void* BSResource_LooseFileLocation_ctor_BGSGrassManager(LooseFileLocation* self, const char* apPrefix)
{
    self->flag08 = 0;
    self->vtable = BSResource_LooseFileLocation_vftable;
    BSFixedString_ctor_char(&self->name, apPrefix);
    self->flags18 = 0x10000;
    self->flag1c = 0;
    return self;
}
}   // namespace ns_BSResource_LooseFileLocation_ctor_BGSGrassManager

// @f4 0x140194e90  shared/misc/BGSGrassManager.cpp:80
extern "C" {
    void* BSResource_PrepareName(void* param1, uint32_t param2, const char* param3, const char* param4);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    void* unk_field_33;
    uint64_t unk_field_34;
};

TargetObject* NameContext_ctor(TargetObject* self, void* apNameText) {
    const char* mesh_path = "meshes\\";
    void* result = BSResource_PrepareName(self, 0x104, (const char*)apNameText, mesh_path);
    (self)->unk_field_33 = result;
    return self;
}

// @f4 0x140194fd0
void GrassParam_ctor(void* apThis);

void* TESGrassAreaParam_ctor(void* apThis)
{
	GrassParam_ctor(apThis);
	return apThis;
}

// @f4 0x140194ff0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_BSInstanceTriShape_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_BSInstanceTriShape_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_BSInstanceTriShape_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_BSInstanceTriShape_BSTArrayHeapAllocator_dtor

// @f4 0x1401950e0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_NiNode {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor_NiNode(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_dtor_NiNode

// @f4 0x140195230  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256 {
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

void BSTScatterTableKernel_NoOpFunctor_NiObject_BSTScatterTableHeapAllocator_256(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_NiObject_BSTScatterTableHeapAllocator_256(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256

// @f4 0x1401952f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_NiObject_bool_256 {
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

void BSTScatterTableKernel_NoOpFunctor_NiObject_bool_256(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_NiObject_bool_256(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_NiObject_bool_256(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_NiObject_bool_256

// @f4 0x1401953b0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_GrassType {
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

void BSTScatterTableKernel_NoOpFunctor_GrassType(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_GrassType(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_GrassType(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_GrassType

// @f4 0x1401955a0
namespace ns_BGSQueuedGrassModelHandles_dtor {
struct Member60;
struct ArrayCount;
struct Member88;
struct OwnerBase;
void BSTArray_Clear_BSModelDB_48(Member88* member, bool freeBlock) throw();
void BSTArrayBase_dtor(ArrayCount* count) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(Member60* member) throw();
void QueuedFile_dtor(OwnerBase* base) throw();

// src: reasoned name
struct Member60 {
    char unknown000;
    ~Member60() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
};

// The count of an array; its destructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ~ArrayCount() { BSTArrayBase_dtor(this); }
};

// A block owner whose array count sits at +0x38.  src: reasoned name
struct Member88 {
    char unknown000[0x38];
    ArrayCount count;
    ~Member88() { BSTArray_Clear_BSModelDB_48(this, true); }
};

// src: reasoned name
struct OwnerBase {
    char unknown000;
    ~OwnerBase() { QueuedFile_dtor(this); }
};

// An object whose members are torn down before its base.  src: reasoned name
struct Owner : OwnerBase {
    char unknown001[0x5f];
    Member60 member60;
    char unknown061[0x27];
    Member88 member88;

    ~Owner();
};

// The members and the base are torn down.
Owner::~Owner()
{
}
}   // namespace ns_BGSQueuedGrassModelHandles_dtor

// @f4 0x1401955f0

namespace BSModelDB {
struct DBTraits;
}

namespace BSResource {
struct EntryBase {};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* entry);
};

template <class T_DBTraits> class EntryDB;

template <class T_DBTraits, class T_EntryDB> struct EntryDBTraits {
    struct CArgs;
};

template <class T_Data, class T_CArgs> class Entry : public EntryBase {};

template <class T_Entry> class EntryQueue {
public:
    void Push(T_Entry* entry);

    T_Entry* head;
    T_Entry* tail;
    uint64_t lock;
};
}

typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

namespace BSResource {
template <> class EntryDB<BSModelDB::DBTraits> {
public:
    char pad0[0x88700];
    EntryQueue<ModelEntry> releaseQueues[512];
    uint32_t currentQueue;
};
}

extern BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSModelDB;

class GrassType {
public:
    ~GrassType();

    BSInstanceTriShape* pTriShape;
    ModelEntry* model;
};

// src: PC_PDB_2019 0x1401955f0
GrassType::~GrassType() {
    ModelEntry* entry = model;
    if (entry) {
        BSResource::EntryDB<BSModelDB::DBTraits>* db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(entry)) {
            const uint32_t current = db->currentQueue;
            const uint32_t previous = current + 0x1ff;
            __assume(previous >= 0x1ff);
            db->releaseQueues[previous % 0x200].Push(entry);
        }
    }
}

// @f4 0x140195670  bsresource/BSResourceLooseFiles.h:47
namespace ns_BSResource_LooseFileLocation_dtor {
uint64_t BSFixedString_dtor(uint64_t);
extern uint64_t (*lambda_b53adc36_operator_call_data)(uint64_t);

extern unsigned char BSResource_LooseFileLocation_vftable[];
extern unsigned char BSResource_Location_vftable[];

uint64_t BSResource_LooseFileLocation_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 16) - 0x10) = reinterpret_cast<uintptr_t>(BSResource_LooseFileLocation_vftable);
    BSFixedString_dtor((self + 16));
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(self + 0x8);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSResource_Location_vftable);
    if (value3 == 0) {
        return reinterpret_cast<uintptr_t>(BSResource_Location_vftable);
    }
    return lambda_b53adc36_operator_call_data(self);
}
}   // namespace ns_BSResource_LooseFileLocation_dtor

// @f4 0x1401956d0  gamebryo/corelibs/nimain/NiCloningProcess.h:54
extern "C" {
    void BSTScatterTableBase_dtor_NiObject_bool_256(void* param);
    void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(void* param);
}

void NiCloningProcess_dtor(void* param) {
    BSTScatterTableBase_dtor_NiObject_bool_256((uint8_t*)param + 0x38);
    BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256((uint8_t*)param + 8);
}

// @f4 0x1401956f0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BSMultiStreamInstanceTriShape {
struct NiRefObject {
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct RefCountedHandle {
    NiRefObject* object;
};

RefCountedHandle* BSTSmartPointer_operator_assign_BSMultiStreamInstanceTriShape(RefCountedHandle* handle, NiRefObject* apRhs)
{
    NiRefObject* oldObject = handle->object;
    if (apRhs != oldObject) {
        if (apRhs != 0) {
            _InterlockedIncrement(&apRhs->m_uiRefCount);
        }
        handle->object = apRhs;
        if (oldObject != 0 && _InterlockedDecrement(&oldObject->m_uiRefCount) == 0) {
            oldObject->DeleteThis();
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSMultiStreamInstanceTriShape

// @f4 0x140195730  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSInstanceTriShape_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSInstanceTriShape_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSInstanceTriShape_operator_assign

// @f4 0x140195770  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_NiProperty_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiProperty_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiProperty_operator_assign

// @f4 0x1401957b0  bsresource/BSResourceEntryDB.h:363
namespace ns_BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager {
// src: PC_PDB_2019 0x1401957b0
//
// Move-assignment for an entry handle: take the other handle's entry, clear it, and push
// any entry we were holding back onto the release queue. The queue is a 512-bucket ring of
// 24-byte buckets with the live count right after the array, so the bucket is chosen from
// the count.

struct Entry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_NiNode(void *apBucket, Entry *apEntry);

extern "C" void *BSTSingletonSDMBase_pinstanceS_BSModelDB;

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[512];        // +0x0000
    unsigned int m_uiCount;             // +0x3000
};

struct EntryDBBase
{
    char             m_pad00[0x88700];
    EntryBucketQueue ReleaseQueue;      // +0x88700
};

struct Holder
{
    Entry *m_pEntry;                    // +0x00

    Holder &operator=(Holder &aOther);
};

Holder &Holder::operator=(Holder &aOther)
{
    Entry *entry = aOther.m_pEntry;
    Entry *old   = m_pEntry;

    if (entry != old)
    {
        aOther.m_pEntry = 0;
        m_pEntry = entry;

        if (old)
        {
            EntryDBBase *db = (EntryDBBase *)BSTSingletonSDMBase_pinstanceS_BSModelDB;

            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(old))
            {
                EntryBucketQueue &queue = db->ReleaseQueue;

                unsigned int a[1];
                a[0] = queue.m_uiCount + 511;

                Bucket *bucket = &queue.m_Buckets[a[0] & 511];
                BSResource_EntryQueue_Push_NiNode(bucket, old);
            }
        }
    }

    return *this;
}
}   // namespace ns_BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager

// @f4 0x140195840  bsresource/BSResourceEntryDB.h:353
namespace ns_BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2 {
class NiNode;


namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class A> class Entry;

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint64_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        RHandleType& operator=(T* apRhs);
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk00000[0x88700];
        EntryBucketQueue<ModelEntry, 512> ReleaseQueue;
    };
}

extern "C" ModelDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;

// src: PC_PDB_2019 0x140195840
template <>
BSResource::RHandleType<ModelEntry, ModelDB>& BSResource::RHandleType<ModelEntry, ModelDB>::operator=(ModelEntry* apRhs) {
    ModelEntry* pOld = pEntry;
    if (apRhs != pOld) {
        pEntry = apRhs;
        if (pOld) {
            ModelDB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pOld))
                pDB->ReleaseQueue.Push(pOld);
        }
    }
    return *this;
}
}   // namespace ns_BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2

// @f4 0x1401958d0  bsmain/bstiostream.h:68
namespace ns_BSTIOStream_TIStream_BSIOStreamTraits_operator_shr_uchar {
void BSIOStreamTraits_Read(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 BSTIOStream_TIStream_BSIOStreamTraits_operator_shr_uchar(unsigned __int64 auiArg0, unsigned __int64 arVal)
{
	BSIOStreamTraits_Read(auiArg0 + 8, arVal, 1);
	return auiArg0;
}
}   // namespace ns_BSTIOStream_TIStream_BSIOStreamTraits_operator_shr_uchar

// @f4 0x140195900  bsmain/bstiostream.h:88
namespace ns_BSTIOStream_TIStream_BSIOStreamTraits_operator_shr_uint {
void BSIOStreamTraits_Read(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 BSTIOStream_TIStream_BSIOStreamTraits_operator_shr_uint(unsigned __int64 auiArg0, unsigned __int64 arVal)
{
	BSIOStreamTraits_Read(auiArg0 + 8, arVal, 4);
	return auiArg0;
}
}   // namespace ns_BSTIOStream_TIStream_BSIOStreamTraits_operator_shr_uint

// @f4 0x140195930  bsmain/bstiostream.h:103
namespace ns_BSTIOStream_TIStream_BSIOStreamTraits_operator_shr_float {
void BSIOStreamTraits_Read(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 BSTIOStream_TIStream_BSIOStreamTraits_operator_shr_float(unsigned __int64 auiArg0, unsigned __int64 arVal)
{
	BSIOStreamTraits_Read(auiArg0 + 8, arVal, 4);
	return auiArg0;
}
}   // namespace ns_BSTIOStream_TIStream_BSIOStreamTraits_operator_shr_float

// @f4 0x140195960  bsmain/bstiostream.h:186
void BSIOStreamTraits_Write(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 BSTIOStream_TOStream_BSIOStreamTraits_operator_shl_uchar(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	BSIOStreamTraits_Write(auiArg0 + 8, auiArg1, 1);
	return auiArg0;
}

// @f4 0x140195990  bsmain/bstiostream.h:206
namespace ns_BSTIOStream_TOStream_BSIOStreamTraits_operator_shl_uint {
void BSIOStreamTraits_Write(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 BSTIOStream_TOStream_BSIOStreamTraits_operator_shl_uint(unsigned __int64 auiArg0, unsigned __int64 arVal)
{
	BSIOStreamTraits_Write(auiArg0 + 8, arVal, 4);
	return auiArg0;
}
}   // namespace ns_BSTIOStream_TOStream_BSIOStreamTraits_operator_shl_uint

// @f4 0x1401959c0  bsmain/bstiostream.h:221
namespace ns_BSTIOStream_TOStream_BSIOStreamTraits_operator_shl_float {
void BSIOStreamTraits_Write(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 BSTIOStream_TOStream_BSIOStreamTraits_operator_shl_float(unsigned __int64 auiArg0, unsigned __int64 arVal)
{
	BSIOStreamTraits_Write(auiArg0 + 8, arVal, 4);
	return auiArg0;
}
}   // namespace ns_BSTIOStream_TOStream_BSIOStreamTraits_operator_shl_float

// @f4 0x140195b40  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_unsigned_int64_GrassType_operator_call {
void GrassType_scalar_deleting_dtor(void*, int, void*);

int BSContainer_HashMapDeleter_unsigned_int64_GrassType_operator_call(void* apArg1, void* apArg2, void* apItem)
{
    if (apItem != 0)
    {
        GrassType_scalar_deleting_dtor(apItem, 1, apItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_unsigned_int64_GrassType_operator_call

// @f4 0x140195b6c
namespace ns_BGSQueuedGrassModelHandles_vector_deleting_dtor {
// src: RTTI, primary base of BGSQueuedGrassModelHandles.
enum IO_TASK_PRIORITY : int;

class QueuedFile
{
public:
    QueuedFile(IO_TASK_PRIORITY priority, QueuedFile* parent);
    virtual ~QueuedFile();

private:
    // The queued task state is opaque here. Only the extent of the base is known.
    std::aligned_storage<0x58, 8>::type taskState;
};

// src: RTTI, secondary notification interface.
namespace BSResource
{
    class IEntryDB
    {
    public:
        class PostFlushNotify
        {
        public:
            virtual ~PostFlushNotify();
        };
    };
}

// src: RTTI, secondary destructor adjustment for BGSQueuedGrassModelHandles.
class BGSQueuedGrassModelHandles : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify
{
public:
    BGSQueuedGrassModelHandles(IO_TASK_PRIORITY priority, QueuedFile* parent);
    virtual ~BGSQueuedGrassModelHandles();
};

BGSQueuedGrassModelHandles::BGSQueuedGrassModelHandles(IO_TASK_PRIORITY priority, QueuedFile* parent)
    : QueuedFile(priority, parent)
{
}
}   // namespace ns_BGSQueuedGrassModelHandles_vector_deleting_dtor

// @f4 0x140195b80
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_48 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_48(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_48

// @f4 0x140195bd0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiObject_BSTScatterTableDefaultKVStorage {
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

// BSTScatterTableEntry<NiObject*, NiObject*>: one slot of the hash table.
struct NiObjectNiObjectEntry {
    void* key;
    void* value;
    NiObjectNiObjectEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    NiObjectNiObjectEntry* BSTScatterTableEntry_scalar_deleting_dtor_NiObject_BSTScatterTableDefaultKVStorage(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
NiObjectNiObjectEntry* NiObjectNiObjectEntry::BSTScatterTableEntry_scalar_deleting_dtor_NiObject_BSTScatterTableDefaultKVStorage(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiObject_BSTScatterTableDefaultKVStorage

// @f4 0x140195c20
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiObject_bool {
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

// BSTScatterTableEntry<NiObject*, bool>: one slot of the hash table.
struct NiObjectBoolEntry {
    void* key;
    bool value;
    NiObjectBoolEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    NiObjectBoolEntry* BSTScatterTableEntry_scalar_deleting_dtor_NiObject_bool(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
NiObjectBoolEntry* NiObjectBoolEntry::BSTScatterTableEntry_scalar_deleting_dtor_NiObject_bool(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiObject_bool

// @f4 0x140195c70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_GrassType {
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

// BSTScatterTableEntry<unsigned___int64, GrassType*>: one slot of the hash table.
struct Unsigned___int64GrassTypeEntry {
    uint64_t key;
    void* value;
    Unsigned___int64GrassTypeEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    Unsigned___int64GrassTypeEntry* BSTScatterTableEntry_scalar_deleting_dtor_GrassType(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
Unsigned___int64GrassTypeEntry* Unsigned___int64GrassTypeEntry::BSTScatterTableEntry_scalar_deleting_dtor_GrassType(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_GrassType

// @f4 0x140195cc0
namespace ns_NiPointer_BSInstanceTriShape_scalar_deleting_dtor {
class BSInstanceTriShape
{
public:
    virtual ~BSInstanceTriShape();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct ObjectPointer
{
    BSInstanceTriShape* object;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ObjectPointer* NiPointer_BSInstanceTriShape_scalar_deleting_dtor(ObjectPointer* pointer, uint32_t deleteFlags)
{
    BSInstanceTriShape* object = pointer->object;
    if (object && _InterlockedDecrement(&object->m_uiRefCount) == 0)
        object->DeleteThis();

    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pointer, false);
    }

    return pointer;
}
}   // namespace ns_NiPointer_BSInstanceTriShape_scalar_deleting_dtor

// @f4 0x140195d30
namespace ns_BGSQueuedGrassModelHandles_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140195d30
// BGSQueuedGrassModelHandles::`scalar deleting destructor'

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState) throw();
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned) throw();
void BSTArray_Clear_BSModelDB_48(void* state, bool flag) throw();
void BSTArrayBase_dtor(void* array) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(void* subObject) throw();
void QueuedFile_dtor(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { QueuedFile_dtor(this); }
    void* vtable;
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spParent_m_pObject;
    uint64_t pChildren;
    uint64_t unk58;
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t pNext;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA
struct HandleArray {
    ~HandleArray() throw() {
        BSTArray_Clear_BSModelDB_48(this, true);
        BSTArrayBase_dtor(&count);
    }
    uint64_t slot00;
    uint64_t HandleA_pBuffer;
    uint64_t slot10;
    uint64_t slot18;
    uint64_t slot20;
    uint64_t slot28;
    uint64_t slot30;
    uint32_t count;
};

// // src: PC_PDB_2019 0x140195d30
struct BGSQueuedGrassModelHandles : QueuedFile, PostFlushNotify {
    __forceinline ~BGSQueuedGrassModelHandles() throw() {}
    HandleArray HandlesA;
    uint32_t BusyList;
};

static inline void HeapFree(void* block) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// Destroys the queued collection and, when asked, returns its memory to the heap.
BGSQueuedGrassModelHandles* BGSQueuedGrassModelHandles_scalar_deleting_dtor(BGSQueuedGrassModelHandles* self, unsigned int flags) {
    self->~BGSQueuedGrassModelHandles();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace ns_BGSQueuedGrassModelHandles_scalar_deleting_dtor

// @f4 0x140195dc0
namespace ns_CellGrassData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void CellGrassData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* CellGrassData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    CellGrassData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_CellGrassData_scalar_deleting_dtor

// @f4 0x140195e20
namespace ns_GrassType_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140195e20
// GrassType::`scalar deleting destructor'(unsigned int)

class NiNode;
struct BSInstanceTriShape;
namespace BSResource {
struct EntryBase {};
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase*); };
}

struct RHandleTypeView { void* p; };

struct GrassType {
    BSInstanceTriShape* pTriShape;
    RHandleTypeView hCellGrassModel;
};

namespace BSModelDB { struct DBTraits {}; }
namespace BSResource {
template<class D> class EntryDB {};
template<class D, class T> struct EntryDBTraits { struct CArgs {}; };
template<class N, class T> class Entry { public: void* m[2]; };
template<class E> class EntryQueue { public: void* m[3]; void Push(E*); };
}


typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;
typedef BSResource::EntryQueue<ModelEntry> ModelQueue;

struct DBInst {
    char pad[0x88700];
    ModelQueue m_queues[512];
    unsigned int m_counter;
};
extern "C" DBInst* const BSTSingletonSDMBase_pinstanceS_BSModelDB;

extern unsigned int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern "C" void MemoryManager_Deallocate(char* mgr, void* p, bool align);

void* GrassType_scalar_deleting_dtor(GrassType* self, unsigned int flags)
{
    void* h = self->hCellGrassModel.p;
    if (h)
    {
        DBInst* db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)h)) {
            struct { unsigned int b : 32; } v;
            v.b = db->m_counter;
            v.b += 0x1ff;
            v.b &= 0x1ff;
            db->m_queues[v.b].Push((ModelEntry*)h);
        }
    }

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_GrassType_scalar_deleting_dtor

// @f4 0x140195ed0
namespace ns_BSResource_Location_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

namespace BSResource
{
    class Location;
}

extern void (*const lambda_b53adc36_operator_call_data)(BSResource::Location* location);

namespace BSResource
{
    class Location
    {
    public:
        virtual ~Location()
        {
            if (mounted)
                lambda_b53adc36_operator_call_data(this);
        }

        bool mounted;
    };
}

BSResource::Location* BSResource_Location_scalar_deleting_dtor(BSResource::Location* location, uint32_t flags)
{
    location->BSResource::Location::~Location();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, location, false);
    }
    return location;
}
}   // namespace ns_BSResource_Location_scalar_deleting_dtor

// @f4 0x140196000  bsresource/bsresourceentrycache.h:562
namespace ns_BSResource_REntryCache_AcquireIfExist_NiNode {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

template <class T>
class BSTAtomicValue {
public:
    union {
        T Value;
        long lValue;
    };

    __forceinline uint32_t CompareExchange(T aExpected, T aDesired)
    {
        return static_cast<uint32_t>(_InterlockedCompareExchange(
            &lValue,
            static_cast<long>(aDesired),
            static_cast<long>(aExpected)));
    }

    __forceinline uint32_t Decrement()
    {
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }
};

class NiNode;


namespace BSModelDB {
struct DBTraits {};
}

namespace BSResource {

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct DAP {};

template <class TTraits>
class EntryDB {};

template <class TTraits, class TDB>
struct EntryDBTraits {
    struct CArgs {};
};

template <class TType, class TCArgs>
class Entry;

template <class TType, class TCArgs, class TAlloc, uint32_t N>
struct EntryCacheTraits {
    typedef Entry<TType, TCArgs> TEntry;
};

template <class TTraits>
class REntryCache {
public:
    typedef typename TTraits::TEntry TEntry;

    BSTAtomicValue<volatile uint32_t> Ctrl;
    TEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

private:
    TEntry* AcquireIfExistImpl(const ID& arID) const;

public:
    TEntry* AcquireIfExist(const ID& arID);
};

typedef EntryCacheTraits<
    NiPointer<NiNode>,
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs,
    DAP,
    64> FaceGenCacheTraits;

// src: PC_PDB_2019 0x140196000
template <>
FaceGenCacheTraits::TEntry* REntryCache<FaceGenCacheTraits>::AcquireIfExist(const ID& arID)
{
    SpinBackoff spinCount;
    uint32_t expected = Ctrl.Value & 0x7fffffffU;
    uint32_t prev = Ctrl.CompareExchange(expected, expected + 1);
    while (prev != expected) {
        if (static_cast<int32_t>(prev) < 0) {
            spinCount.Wait();
            expected = Ctrl.Value;
        } else {
            expected = prev;
        }
        expected &= 0x7fffffffU;
        prev = Ctrl.CompareExchange(expected, expected + 1);
    }
    TEntry* pEntry = AcquireIfExistImpl(arID);
    Ctrl.Decrement();
    return pEntry;
}

} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_AcquireIfExist_NiNode

// @f4 0x1401960b0  bsresource/bsresourceentrycache.h:296
namespace ns_BSResource_REntryCache_AcquireIfExistImpl_NiNode {
struct ID
{
    uint32_t uiFile;    // 00
    uint32_t uiExt;    // 04
    uint32_t uiDir; // 08

    uint64_t Wide() const { return ((uint64_t)uiExt << 32) | uiFile; }
    bool operator==(const ID& a_rhs) const { return (Wide() == a_rhs.Wide()) & (uiDir == a_rhs.uiDir); }
};

struct Entry
{
    ID key;                // 00
    volatile long refCount; // 0C
};

extern Entry BSResource_REntryCache_deadbeef_NiNode;

Entry** BSResource_REntryCache_Search_NiNode(void* a_map, const ID* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_NiNode(void* a_map, const ID* arID)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_NiNode(a_map, arID, &BSResource_REntryCache_deadbeef_NiNode);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &BSResource_REntryCache_deadbeef_NiNode && entry->key == *arID) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExistImpl_NiNode

// @f4 0x140196130  bsresource/bsresourceentrycache.h:92

extern "C" {
extern void (__stdcall *imp_Sleep)(uint32_t ms);
}

struct SpinRWLock {
    VolInt lock;

    void LockRead(uint32_t& spins);
};

// Acquires a shared reader lock with spin-and-sleep backoff while an exclusive writer holds bit 31.
// src: reasoned name
void SpinRWLock::LockRead(uint32_t& spins) {
    int32_t cur = lock.v & 0x7FFFFFFF;
    VolInt expected(cur);
    VolInt desired(cur + 1);
    long prev = _InterlockedCompareExchange(&lock.v, desired.v, expected.v);
    while (prev != cur) {
        if (prev < 0) {
            if (spins < 10000) {
                ++spins;
                imp_Sleep(0);
            } else {
                imp_Sleep(1);
            }
            cur = lock.v & 0x7FFFFFFF;
        } else {
            cur = prev & 0x7FFFFFFF;
        }
        VolInt exp2(cur);
        VolInt des2(cur + 1);
        prev = _InterlockedCompareExchange(&lock.v, des2.v, exp2.v);
    }
}

// @f4 0x1401962d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_CellGrassData_BSTArrayHeapAllocator_Add {
struct CellGrassData;  // CellGrassData

// BSTArray<CellGrassData*, BSTArrayHeapAllocator>
struct CellGrassDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_CellGrassData_BSTArrayHeapAllocator_Add(CellGrassData* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t CellGrassDataPtrArray::BSTArray_CellGrassData_BSTArrayHeapAllocator_Add(CellGrassData* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(CellGrassData*));
    if (index != (uint32_t)-1) {
        new (&static_cast<CellGrassData**>(data)[index]) CellGrassData*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_CellGrassData_BSTArrayHeapAllocator_Add

// @f4 0x140196330  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_BSModelDB_48 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSTSmallArray with room for 48 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown_Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[6];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

struct BSFixedString {
    void* pData;
};

void BSFixedString_ctor_3(BSFixedString* field, BSFixedString* other) throw();

// An item of the array; moving it leaves the source empty.
struct Unknown_Item {
    Unknown_Item(Unknown_Item&& other)
    {
        unk00 = other.unk00;
        other.unk00 = nullptr;
        BSFixedString_ctor_3(&unk08, &other.unk08);
        unk10 = other.unk10;
        other.unk10 = 0xffffffff;
    }

    void* unk00;
    BSFixedString unk08;
    uint32_t unk10;
};

// A BSTSmallArray of 24-byte items.
class Unknown {
public:
    Unknown_Item* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<Unknown_Item*>(items);
    }

    uint32_t BSTArray_Add_BSModelDB_48(Unknown_Item& item);

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// Adds an item at the end, moving it in; returns its index.
uint32_t Unknown::BSTArray_Add_BSModelDB_48(Unknown_Item& amValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 24);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (Data() + index) Unknown_Item(static_cast<Unknown_Item&&>(amValue));
    return index;
}
}   // namespace ns_BSTArray_Add_BSModelDB_48

// @f4 0x1401963e0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_NiNode {
void** BSTObjectArena_Reserve_NiNode(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_NiNode(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_Reserve_NiNode(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_NiNode

// @f4 0x140196450  bscore/BSTArray.inl:731
namespace ns_BSTArray_CellGrassData_BSTArrayHeapAllocator_AddUninitialized {
struct CellGrassData;  // CellGrassData

// BSTArray<CellGrassData*, BSTArrayHeapAllocator>
struct CellGrassDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CellGrassDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CellGrassData*));
}
}   // namespace ns_BSTArray_CellGrassData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140196490  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSModelDB_48 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_BSModelDB_2();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_BSModelDB_2()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace ns_BSTArray_AddUninitialized_BSModelDB_48

// @f4 0x1401964d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSInstanceTriShape {
struct NiPointerBSInstanceTriShape;  // NiPointer<BSInstanceTriShape>

// BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>
struct NiPointerBSInstanceTriShapeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSInstanceTriShapeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSInstanceTriShape>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSInstanceTriShape

// @f4 0x140196520  bscore/BSTArray.h:838
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 48); }

// @f4 0x140196530  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_GrassType {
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

// BSTScatterTableEntry<unsigned___int64, GrassType*>: one slot of the hash table.
struct Unsigned___int64GrassTypeEntry {
    uint64_t key;
    void* value;
    Unsigned___int64GrassTypeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned___int64, GrassType*>>
struct Unsigned___int64GrassTypeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_GrassType(uint32_t count);
};

// Allocates the entry block for count entries.
void* Unsigned___int64GrassTypeEntryAllocator::BSTScatterTableHeapAllocator_Allocate_GrassType(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(Unsigned___int64GrassTypeEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_GrassType

// @f4 0x140196590  gamebryo/corelibs/nimain/BSGeometry.h:121







// src: PC_PDB_2019 0x140196590 (function name)
// src: PDB 1.10.155 (parameter name)
void BSGeometry::AttachProperty(NiShadeProperty* apProp)
{
    if (apProp != NULL)
    {
        apProp->SetupGeometry(this);
    }
    spProperties[1] = apProp;
}

// @f4 0x1401965f0  bscore/BSTObjectArena.h:554
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin_NiNode(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}

// @f4 0x1401966a0  bsresource/BSResourceEntryDB.h:635
namespace ns_BSResource_EntryDBBase_CallWaitForEntry_BSModelDB {
struct Target;

void BSResource_EntryDBBaseUtil_WaitForEntry(Target* target, bool flag, uint32_t value, Extra extra);

struct Forwarder
{
    void BSResource_EntryDBBase_CallWaitForEntry_BSModelDB(Target* target, bool flag, uint32_t value, Extra extra);
};

// Passes the call on to BSResource_EntryDBBaseUtil_WaitForEntry; the object itself is not used.
void Forwarder::BSResource_EntryDBBase_CallWaitForEntry_BSModelDB(Target* apEntry, bool abFlush, uint32_t auiMaxPriority, Extra arEntryDB)
{
    BSResource_EntryDBBaseUtil_WaitForEntry(apEntry, abFlush, auiMaxPriority, arEntryDB);
}
}   // namespace ns_BSResource_EntryDBBase_CallWaitForEntry_BSModelDB

// @f4 0x1401966d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_BSInstanceTriShape_BSTArrayHeapAllocator_Clear {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_BSInstanceTriShape_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_BSInstanceTriShape_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSInstanceTriShape_BSTArrayHeapAllocator_Clear

// @f4 0x140196750  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_NiNode {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_NiNode(ObjectArena* arena, bool abFreeMemory)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, abFreeMemory);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, abFreeMemory);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (abFreeMemory) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_NiNode

// @f4 0x1401968a0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_NiNode {
// BSTObjectArena_ClearFront_NiNode: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotPool
{
    void BSTObjectArena_ClearFront_NiNode(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_NiNode(bool abFreeMemory)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_NiNode

// @f4 0x140196950  bsresource/bsresourceentrycache.h:770
namespace ns_BSResource_REntryCache_Create_NiPointer_NiNode_BSModelDB {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* heap, int* state);
void* MemoryManager_Allocate(char* heap, size_t size, uint32_t alignment, bool flag);
void BSResource_EntryBase_ctor_BSResourceEntryDB(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* BSResource_REntryCache_Create_NiPointer_NiNode_BSModelDB(void* owner, void* arID)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeapObject* object = static_cast<HeapObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(HeapObject), 0, false));
    if (object) {
        BSResource_EntryBase_ctor_BSResourceEntryDB(object, arID);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_Create_NiPointer_NiNode_BSModelDB

// @f4 0x1401969d0  bscore/BSTArray.h:847
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}

// @f4 0x1401969e0  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_NiObject_BSTScatterTableDefaultKVStorage(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x140196a20  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiObject_bool {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_NiObject_bool(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiObject_bool

// @f4 0x140196a60  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_GrassType {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_GrassType(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_GrassType

// @f4 0x140196ab0  bsresource/BSResourceEntryDB.h:1604
namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_Demand_ID {
void BSResource_EntryDBBase_Demand_BSModelDB_char(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void BSResource_EntryDB_BSModelDB_DBTraits_Demand_ID(unsigned __int64 auiArg0, unsigned __int64 arNameID, unsigned __int64 arResult, unsigned char abCreateIfNotExist, unsigned __int64 aArgs)
{
	BSResource_EntryDBBase_Demand_BSModelDB_char(auiArg0 + 0x100, 0, arNameID, arResult, (unsigned char)abCreateIfNotExist, aArgs);
}
}   // namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_Demand_ID

// @f4 0x140196ae0  bsresource/BSResourceEntryDB.h:914
namespace ns_BSResource_EntryDBBase_Demand_BSModelDB_char {
struct BSResource_EntryDBBase_Demand_BSModelDB_char_Owner
{
    char  pad00[0x80];
    void* table;
};

void* BSResource_REntryCache_Acquire_NiNode_BSModelDB(void* table, void* key, void* create);
void* BSResource_REntryCache_AcquireIfExist_NiNode(void* table, void* key);
void* BSResource_REntryCache_Acquire_lambda_94f3b8e4(void* table, void* key, void* args);
void  BSResource_REntryCache_NoOpFunctor_NiNode();
void  BSResource_SDirectory2_GetReader(void** name);
bool  BSResource_SDirectory2_Exists(void* name, void* key);
void  BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* name);
void  BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(void** slot, void* value);
int   BSResource_EntryDBBase_DemandEntry_BSModelDB(BSResource_EntryDBBase_Demand_BSModelDB_char_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int BSResource_EntryDBBase_Demand_BSModelDB_char(BSResource_EntryDBBase_Demand_BSModelDB_char_Owner* owner, void* apNameText, void* arNameID, void** arResult, bool abCreateIfNotExist, void* arUserArgs)
{
    void* entry;
    if (abCreateIfNotExist)
    {
        entry = BSResource_REntryCache_Acquire_NiNode_BSModelDB(&owner->table, arNameID, (void*)&BSResource_REntryCache_NoOpFunctor_NiNode);
    }
    else
    {
        entry = BSResource_REntryCache_AcquireIfExist_NiNode(&owner->table, arNameID);
        if (entry)
            goto found;
        void* name;
        BSResource_SDirectory2_GetReader(&name);
        if (BSResource_SDirectory2_Exists(name, arNameID))
        {
            void* args = &name;
            entry = BSResource_REntryCache_Acquire_lambda_94f3b8e4(&owner->table, arNameID, &args);
        }
        BSResource_SDirectory2_HandlePolicy_ReleaseReader(name);
    }
    if (!entry)
        return BSResource::EC_NOT_EXIST;
found:
    if (*arResult == entry)
        BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(arResult, 0);
    return BSResource_EntryDBBase_DemandEntry_BSModelDB(owner, apNameText, entry, arResult, arUserArgs, abCreateIfNotExist);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BSModelDB_char

// @f4 0x140196bf0  bsresource/BSResourceEntryDB.h:1078
namespace ns_BSResource_EntryDBBase_Demand_BSModelDB_ID {
uint64_t BSResource_EntryDBBase_Demand_BSModelDB_char(uint64_t, uint32_t, uint64_t, uint64_t, uint8_t, uint64_t);

uint64_t BSResource_EntryDBBase_Demand_BSModelDB_ID(uint64_t self, uint64_t arNameID, uint64_t arResult, uint64_t abCreateIfNotExist, uint64_t arUserArgs)
{
    const uint64_t callResult1 = BSResource_EntryDBBase_Demand_BSModelDB_char(self, 0, arNameID, arResult, static_cast<uint8_t>(abCreateIfNotExist), arUserArgs);
    return callResult1;
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BSModelDB_ID

// @f4 0x140196c20  bsresource/BSResourceEntryDB.h:723
namespace ns_BSResource_EntryDBBase_DemandEntry_BSModelDB {
struct BSFixedString
{
    const char* pData;
};

struct NiPtr
{
    void* p;
};

struct QueryContext
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    NiPtr data;
    unsigned int userFlags;
};

struct Stream
{
    virtual void unk00(int flags) = 0;
    virtual void DoOpen() = 0;
    virtual void DoClose() = 0;
    virtual void DoGetKey() = 0;
    virtual void DoGetInfo() = 0;
    virtual void DoClone() = 0;
    virtual void DoRead() = 0;
    virtual void DoReadAt() = 0;
    virtual void DoWrite() = 0;
    virtual void DoSeek() = 0;
    virtual void DoSetEndOfStream() = 0;
    virtual void DoPrefetchAt() = 0;
    virtual void DoStartTaggedPrioritizedRead() = 0;
    virtual void DoWaitTags() = 0;
    virtual void DoPrefetchAll() = 0;
    virtual bool DoGetName(const BSFixedString* str) = 0;

    uint32_t uiTotalSize;
    long uiFlags;

    void DecRef()
    {
        long current = uiFlags;
        long expected;
        long released;
        do {
            expected = current;
            released = expected - 0x1000;
            current = _InterlockedCompareExchange(&uiFlags, released, expected);
        } while (current != expected);
        if ((released & 0xFFFFF000) == 0) {
            unk00(1);
        }
    }
};

uint32_t BSResource_EntryDBBaseUtil_DemandEntryAction(void* context, const char* name, QueryContext* query,
                       Stream** entry, int* state, bool flag);
void BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(void* arg4, QueryContext* query);
void BSFixedString_ctor(BSFixedString* str);
const char* BSFixedString_QString(BSFixedString* str);
void BSModelDB_DBTraits_Create(Stream** entry, const char* name, void* arg5,
                   NiPtr& first, unsigned int& second);
void BSResource_EntryDBBaseUtil_PostDemandEntryAction(QueryContext* query);
void BSFixedString_dtor(BSFixedString* str);

uint32_t BSResource_EntryDBBase_DemandEntry_BSModelDB(void* context, const char* apNameText, QueryContext* apEntry,
                       void* arResult, void* arUserArgs, bool abSearchIfNoStream)
{
    Stream* pcurr = 0;
    int eaction = 0;

    uint32_t result = BSResource_EntryDBBaseUtil_DemandEntryAction(context, apNameText, apEntry, &pcurr, &eaction, abSearchIfNoStream);
    BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(arResult, apEntry);

    if (eaction == 1)
    {
        const char* pName = apNameText;
        BSFixedString streamName;
        BSFixedString_ctor(&streamName);

        if (apNameText == 0 || *apNameText == 0)
        {
            if (pcurr->DoGetName(&streamName))
                pName = BSFixedString_QString(&streamName);
        }

        BSModelDB_DBTraits_Create(&pcurr, pName, arUserArgs, apEntry->data, apEntry->userFlags);
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(apEntry);
        BSFixedString_dtor(&streamName);
    }

    if (pcurr != 0)
        pcurr->DecRef();

    return result;
}
}   // namespace ns_BSResource_EntryDBBase_DemandEntry_BSModelDB

// @f4 0x140196d60  bscore/BSTArray.inl:1452
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems_BSInstanceTriShape(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}

// @f4 0x140196db0  bsresource/bsresourcelocation.h:489
namespace ns_BSResource_Location_DoCreateAsyncStream {
template <class T> class BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

namespace BSResource {
class Location;
class AsyncStream;
class LocationTraverser;
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };

// src: RTTI and the modding community virtual interface.
ErrorCode DoCreateAsyncStream(Location*, const char*, BSTSmartPointer<AsyncStream>&, Location*&, bool, LocationTraverser*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_Location_DoCreateAsyncStream

// @f4 0x140196dc0  bsresource/bsresourcelocation.h:499
namespace ns_BSResource_Location_DoDelete {
namespace BSResource {
class Location;
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };

// src: RTTI and the modding community virtual interface.
ErrorCode DoDelete(Location*, const char*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_Location_DoDelete

// @f4 0x140196dd0  bsresource/bsresourcelocation.h:496
namespace ns_BSResource_Location_DoGetInfo_BGSGrassManager {
namespace BSResource {
class Location;
class Info;
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };

// src: RTTI and the modding community virtual interface.
ErrorCode DoGetInfo(Location*, const char*, Info&, Location*&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_Location_DoGetInfo_BGSGrassManager

// @f4 0x140196de0  bsresource/bsresourcelocation.h:494
namespace ns_BSResource_Location_DoGetInfo_LocationTraverser {
namespace BSResource {
class Location;
class Info;
class LocationTraverser;
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };

// src: RTTI and the modding community virtual interface.
ErrorCode DoGetInfo(Location*, const char*, Info&, LocationTraverser*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_Location_DoGetInfo_LocationTraverser

// @f4 0x140196df0  bsresource/bsresourcelocation.h:506
namespace ns_BSResource_Location_DoGetMinimumAsyncPacketSize {
namespace BSResource {
class Location;

// src: RTTI and the modding community virtual interface.
uint32_t DoGetMinimumAsyncPacketSize(const Location*)
{
    return 64 * 1024;
}
}
}   // namespace ns_BSResource_Location_DoGetMinimumAsyncPacketSize

// @f4 0x140196e00  bsresource/bsresourcelocation.h:502
namespace ns_BSResource_Location_DoGetName {
// BSResource::Location is known from RTTI; only the part this function needs
// is declared here.
namespace BSResource {
    class Location {
    public:
        virtual int DoGetName();
    };
}

// src: RTTI - BSResource::Location vftable slot 9; stub returning zero.
int BSResource::Location::DoGetName()
{
    return 0;
}
}   // namespace ns_BSResource_Location_DoGetName

// @f4 0x140196e10  bsresource/bsresourcelocation.h:467
// Default virtual implementation for BSResource::Location, vtable slot 1;
// returns a zeroed 32-bit value and touches nothing else.
int BSResource_Location_DoMount() // src: RTTI (BSResource::Location, vtable slot 1)
{
    return 0;
}

// @f4 0x140196e20  bsresource/bsresourcelocation.h:504
namespace ns_BSResource_Location_DoQBufferHint {
namespace BSResource {
class Location;

// src: RTTI and the modding community virtual interface.
uint32_t DoQBufferHint(const Location*)
{
    return 64 * 1024;
}
}
}   // namespace ns_BSResource_Location_DoQBufferHint

// @f4 0x140196e30  bsresource/bsresourcelocation.h:469
namespace ns_BSResource_Location_DoUnmount {
namespace BSResource
{
    class Location;
}

// src: RTTI and CommonLibF4, BSResource::Location::DoUnmount, slot 2.
extern "C" void BSResource_Location_DoUnmount(BSResource::Location*)
{
}
}   // namespace ns_BSResource_Location_DoUnmount

// @f4 0x140196e40  bscore/BSTObjectArena.h:535
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary400(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x400) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x400);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}

// @f4 0x140196f50  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_GrassType_BGSGrassManager_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_GrassType_BGSGrassManager_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_GrassType_BGSGrassManager_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_GrassType_BGSGrassManager_2

// @f4 0x140196fb0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_GrassType {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_GrassType(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_GrassType

// @f4 0x140197070  bsresource/BSResourceEntryDB.h:795
namespace ns_BSResource_EntryDBBase_GetEntry_BSModelDB {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire_NiNode_BSModelDB(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor_NiNode();
extern void* BSResource_REntryCache_AcquireIfExist_NiNode(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(Handle* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire_lambda_94f3b8e4(char* table, void* key, Handle** handle);
extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry_BSModelDB(Owner* owner, void* arNameID, void** output, bool abCreateIfNotExist)
{
    void* entry;
    if (abCreateIfNotExist) {
        entry = BSResource_REntryCache_Acquire_NiNode_BSModelDB(&owner->table, arNameID, BSResource_REntryCache_NoOpFunctor_NiNode);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist_NiNode(&owner->table, arNameID);
        if (!entry) {
            Handle handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.value, arNameID)) {
                Handle* createStream = &handle;
                entry = BSResource_REntryCache_Acquire_lambda_94f3b8e4(&owner->table, arNameID, &createStream);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace ns_BSResource_EntryDBBase_GetEntry_BSModelDB

// @f4 0x140197160  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_GrassType {
// BSTScatterTableEntry<unsigned___int64, GrassType*>: one slot of the hash table.
struct Unsigned___int64GrassTypeEntry {
    uint64_t key;
    void* value;
    Unsigned___int64GrassTypeEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values GrassType*: the counts of a hash table.
struct Unsigned___int64GrassTypeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    Unsigned___int64GrassTypeEntry* BSTScatterTableKernel_GetNewEntry_GrassType(Unsigned___int64GrassTypeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
Unsigned___int64GrassTypeEntry* Unsigned___int64GrassTypeEntryKernel::BSTScatterTableKernel_GetNewEntry_GrassType(Unsigned___int64GrassTypeEntry* apTable)
{
    Unsigned___int64GrassTypeEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_GrassType

// @f4 0x140197270  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSInstanceTriShape {
extern const char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_BSInstanceTriShape(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_BSInstanceTriShape

// @f4 0x1401972f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NiPointer_BSInstanceTriShape_BSTArrayHeapAllocator_MoveItems {
struct NiPointerBSInstanceTriShape;  // NiPointer<BSInstanceTriShape>

// BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>
struct NiPointerBSInstanceTriShapeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSInstanceTriShapeArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(NiPointer<BSInstanceTriShape>) */);
}
}   // namespace ns_BSTArray_NiPointer_BSInstanceTriShape_BSTArrayHeapAllocator_MoveItems

// @f4 0x140197350  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiObject_BSTScatterTableHeapAllocator_256()
{
}

// @f4 0x140197360  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiObject_bool_256 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiObject_bool_256()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiObject_bool_256

// @f4 0x140197370  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_GrassType {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_GrassType()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_GrassType

// @f4 0x140197380  bsresource/bsresourceentrycache.h:69
namespace ns_BSResource_REntryCache_NoOpFunctor_NiNode {
// Does nothing (an empty override or callback).
void BSResource_REntryCache_NoOpFunctor_NiNode()
{
}
}   // namespace ns_BSResource_REntryCache_NoOpFunctor_NiNode

// @f4 0x140197390  bsresource/BSResourceEntryDB.h:96
// Does nothing (an empty override or callback).
void BSResource_IEntryDB_NoOpRequestQueuedCB()
{
}

// @f4 0x1401973a0  bsresource/BSResourceEntryDB.h:170
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)(void);

void BSResource_IEntryDB_OnRequestQueued(void)
{
    BSResource_IEntryDB_QRequestQueuedCB_instance();
    return;
}

// @f4 0x1401973b0  bsresource/BSResourceEntryDB.h:845
namespace ns_BSResource_EntryDBBase_OnWaitForEntry_BSModelDB {
extern "C" bool BSResource_EntryDBBaseUtil_WaitForEntry(void* self, uint8_t arg2, uint32_t arg3, void* arg4);
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB_NiPointer_NiNode_IEntryDB(void* self, void* arg2, void* arg3);

extern "C" void BSResource_EntryDBBase_OnWaitForEntry_BSModelDB(void* self, void* apEntry, uint8_t abFlush, uint32_t auiMaxPriority, void* arEntryDB)
{
    if (!BSResource_EntryDBBaseUtil_WaitForEntry(apEntry, abFlush, auiMaxPriority, arEntryDB)) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB_NiPointer_NiNode_IEntryDB(self, apEntry, arEntryDB);
    }
}
}   // namespace ns_BSResource_EntryDBBase_OnWaitForEntry_BSModelDB

// @f4 0x140197420  bsresource/BSResourceEntryDB.h:947
namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BSModelDB {
// The name a request holds.  src: reasoned name
struct RefGuard {
    void* value;
    uint8_t pad[8];
};

// The result of a lookup: the found entry plus the query options it was found with.  src: reasoned name
struct QueryResult {
    void* entry;      // 0x00

    uint8_t flag0 : 1;   // 0x08
    uint8_t flag1 : 1;
    uint8_t flag2 : 1;
    uint8_t flag3 : 1;
    uint8_t flag4 : 1;
    uint8_t flag5 : 1;
    uint8_t rest : 2;

    uint8_t pad[7];
    RefGuard guard;   // 0x10
};

struct QueryOwner {
    uint8_t unknown00[0x100];
    uint8_t map[0x20];
};

void BSFixedString_ctor(RefGuard* guard);
void BSFixedString_dtor(RefGuard* guard);
void* BSResource_Streamer_PopRequestIfSameOrBetter_NiNode(void* map, uint32_t id, QueryResult* result);
bool BSResource_EntryDBBase_LoadEntryFromQueue_BSModelDB(void* self, void* entry, QueryResult* result, bool flag);

// Looks the id up, feeds every match to the handler until one accepts it, and reports whether the id was found.
// src: reasoned name
bool queryEntries(QueryOwner* self, uint32_t aPriority, bool abSkipIfBusy)
{
    QueryResult cargs;
    QueryResult& query = cargs;
    memset(&query.entry, 0, sizeof(query.entry));
    query.flag0 = true;
    query.flag1 = false;
    query.flag2 = true;
    query.flag3 = true;
    query.flag4 = false;
    query.flag5 = true;

    BSFixedString_ctor(&query.guard);

    void* entry = BSResource_Streamer_PopRequestIfSameOrBetter_NiNode(self->map, aPriority, &query);
    bool found = entry != 0;
    if (found) {
        if (!BSResource_EntryDBBase_LoadEntryFromQueue_BSModelDB(self, entry, &query, abSkipIfBusy)) {
            entry = BSResource_Streamer_PopRequestIfSameOrBetter_NiNode(self->map, aPriority, &query);
            while (entry) {
                if (BSResource_EntryDBBase_LoadEntryFromQueue_BSModelDB(self, entry, &query, abSkipIfBusy))
                    break;
                entry = BSResource_Streamer_PopRequestIfSameOrBetter_NiNode(self->map, aPriority, &query);
            }
        }
    }

    BSFixedString_dtor(&query.guard);
    return found;
}
}   // namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BSModelDB

// @f4 0x140197520  bsresource/bsresourcestreamer.h:626
namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_NiNode {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct CacheObject;

struct CacheEntry
{
    uint64_t priorityKey;
    CacheEntry* root;
    CacheEntry* left;
    CacheEntry* right;
    CacheEntry* sibling;
    uintptr_t parentAndMark;
    CacheEntry** lookupSlot;
    CacheObject* object;

    CacheEntry* Parent() const
    {
        return reinterpret_cast<CacheEntry*>(parentAndMark & ~uintptr_t(1));
    }

    CacheEntry* Predecessor()
    {
        CacheEntry* child = this;
        CacheEntry* result = 0;
        if (right)
        {
            result = right;
            while (result->left)
                result = result->left;
        }
        else
        {
            for (CacheEntry* parent = Parent(); parent && !result;)
            {
                if (parent->left == child)
                    result = parent;
                else
                {
                    child = parent;
                    parent = parent->Parent();
                }
            }
        }
        return result;
    }
};

struct EntryProperties
{
    uint32_t key;
    uint32_t options;
    uint8_t enabled : 1;
    uint8_t persistent : 1;
    uint8_t requested : 1;
    uint8_t ready : 1;
    uint8_t resident : 1;
    uint8_t retained : 1;
    BSFixedString attachment;
};

BSFixedString* BSFixedString_operator_assign(BSFixedString* target, const BSFixedString* source);

inline void CopyProperties(EntryProperties& target, const EntryProperties& source)
{
    target.key = source.key;
    target.options = source.options;
    target.enabled = source.enabled;
    target.persistent = source.persistent;
    target.requested = source.requested;
    target.ready = source.ready;
    target.resident = source.resident;
    target.retained = source.retained;
    BSFixedString_operator_assign(&target.attachment, &source.attachment);
}

struct BSNonReentrantSpinLock
{
    long state;

    void Acquire()
    {
        unsigned int waits = 0;
        while (_InterlockedCompareExchange(&state, 1, 0))
        {
            if (waits < 10000)
            {
                ++waits;
                Sleep(0);
            }
            else
                Sleep(1);
        }
        _mm_mfence();
    }

    void Release()
    {
        _mm_mfence();
        _InterlockedExchange(&state, 0);
    }
};

struct ObjectCache
{
    CacheEntry* lookup[8192];
    CacheEntry entries[4096];
    unsigned char pendingQueue[0x10200];
    unsigned char freeQueue[0x10200];
    EntryProperties properties[4096];
    BSNonReentrantSpinLock lock;
    unsigned char treeState[0x8c];
    CacheEntry* firstEntry;
    CacheEntry* vacantSlot;
    uint32_t entryCount;
};

bool BSResource_Streamer_ConsumeToSchedule_NiNode(ObjectCache* cache, CacheEntry** discarded);
CacheEntry* BSResource_Streamer_PruneHeadProcessed_NiNode(ObjectCache* cache, CacheEntry** discarded);
void BSTIntrusiveRBTree_Remove_NiNode(CacheEntry* entry);
void BSResource_Streamer_ReleaseRequestList_NiNode(ObjectCache* cache, CacheEntry** discarded);

struct CacheLockScope
{
    BSNonReentrantSpinLock* lock;

    void Enter(BSNonReentrantSpinLock* target)
    {
        lock = target;
        lock->Acquire();
    }

    void Leave()
    {
        if (lock)
            lock->Release();
    }
};

CacheObject* BSResource_Streamer_PopRequestIfSameOrBetter_NiNode(ObjectCache* cache, uint32_t aPriority, EntryProperties* arArgsResult)
{
    CacheObject* object = 0;
    CacheEntry* discarded = 0;
    BSResource_Streamer_ConsumeToSchedule_NiNode(cache, &discarded);
    BSNonReentrantSpinLock* lock = &cache->lock;
    do
    {
        lock->Acquire();
        CacheEntry* entry = BSResource_Streamer_PruneHeadProcessed_NiNode(cache, &discarded);
        if (entry && uint32_t(entry->priorityKey >> 32) <= aPriority)
        {
            object = entry->object;
            uint32_t index = uint32_t(entry - cache->entries);
            CopyProperties(*arArgsResult, cache->properties[index]);
            entry->object = 0;
            if (entry == cache->firstEntry)
                cache->firstEntry = entry->Predecessor();
            BSTIntrusiveRBTree_Remove_NiNode(entry);
            *entry->lookupSlot = (&cache->vacantSlot)[0];
            CacheEntry* previous = discarded;
            entry->lookupSlot = 0;
            --cache->entryCount;
            discarded = entry;
            entry->right = previous;
        }
        if (lock)
            lock->Release();
    } while (!object && BSResource_Streamer_ConsumeToSchedule_NiNode(cache, &discarded));
    BSResource_Streamer_ReleaseRequestList_NiNode(cache, &discarded);
    return object;
}
}   // namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_NiNode

// @f4 0x140197780  bsresource/bsresourcestreamer.h:273
namespace ns_BSResource_Streamer_PruneHeadProcessed_NiNode {
struct TrackedTreeObj {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode {
    uint64_t fields0[2];
    TaggedRBNode* left;
    TaggedRBNode* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj* obj;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner {
    uint8_t headerData[0x88490];
    TaggedRBNode* minNode;
    void* sentinel;
    uint32_t count;
};

extern void BSTIntrusiveRBTree_Remove_NiNode(TaggedRBNode* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode* PruneExpiredTreeNodes(RBTreeOwner* owner, TaggedRBNode** appDeadHead) {
    TaggedRBNode* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode* child = cur;
        TaggedRBNode* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->minNode) {
            owner->minNode = next;
        }
        BSTIntrusiveRBTree_Remove_NiNode(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *appDeadHead;
        *appDeadHead = cur;
        cur = next;
    }
    return cur;
}
}   // namespace ns_BSResource_Streamer_PruneHeadProcessed_NiNode

// @f4 0x140197c90  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_GrassType {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_uint64_GrassType_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_GrassType(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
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
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_uint64_GrassType_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_GrassType
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140197e10  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_GrassType {
// BSTHashMapBase_RemoveAt_GrassType: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_GrassType(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_GrassType(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_GrassType(void* const& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_GrassType(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_GrassType

// @f4 0x140197e70  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_GrassType {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_GrassType(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_GrassType(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_GrassType(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_GrassType

// @f4 0x140197ea0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_GrassType {
// BSTScatterTableBase_RemoveAtImpl_GrassType: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_GrassType(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_GrassType(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_GrassType(void* const& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_GrassType(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_GrassType

// @f4 0x140197f00  bscore/BSTArray.inl:1146
namespace ns_BSTArray_NiPointer_BSInstanceTriShape_BSTArrayHeapAllocator_RemoveFast {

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

// A BSTArray of counted pointers.
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_NiPointer_BSInstanceTriShape_BSTArrayHeapAllocator_RemoveFast(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray::BSTArray_NiPointer_BSInstanceTriShape_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
	uint32_t tail = size - aiIndex - aiHowMany;
	uint32_t moveCount = tail < aiHowMany ? tail : aiHowMany;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + aiIndex;
	for (uint32_t i = 0; i < aiHowMany; ++i)
		items[i].Release();
	MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= aiHowMany;
}
}   // namespace ns_BSTArray_NiPointer_BSInstanceTriShape_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140197fa0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSModelDB {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage_BSModelDB(List* list, bool abFreeMemory)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSModelDB

// @f4 0x140198020  bsresource/bsresourceentrycache.h:881
namespace ns_BSResource_REntryCache_RemoveTombstones_NiNode {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor_NiNode(void* q);
extern "C" uint8_t BSResource_REntryCache_deadbeef_NiNode;

struct Entry {
    uint32_t hash;
};

struct BSTScatterTable {
    uint64_t f00;
    Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct Page {
    Entry* items[128];
    Page* next;
};

struct Iter {
    Entry** cur;
    Page* page;

    Iter(Entry** c, Page* p) : cur(c), page(p) {}
    bool operator!=(const Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct Alloc {
    uint64_t m_addr;
    Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct ChunkQueue {
    Alloc alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Entry** tailEnd;
    Entry** headPtr;
    uint32_t count;

    ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~ChunkQueue() {
        BSTObjectArena_dtor_NiNode(this);
    }

    Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    Entry** EndPtr() const {
        Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    Iter Begin() const {
        return (headPtr == tailEnd)
            ? Iter(EndPtr(), NULL)
            : Iter(head ? headPtr : NULL, head);
    }

    Iter End() const {
        return Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable::RehashClearTombstones() {
    if (count != 0) {
        ChunkQueue arena;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            Entry* const* slot = &buckets[i];
            Entry* e = *slot;
            if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_NiNode) {
                Entry** dst = arena.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        Iter it = arena.Begin();
        Iter end = arena.End();
        while (it != end) {
            Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace ns_BSResource_REntryCache_RemoveTombstones_NiNode

// @f4 0x1401982a0  bsresource/BSResourceEntryDB.h:1429
namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_Request_ID {
struct ResourceTable;
struct ResourceKey;
struct ResourceHandle;
struct RequestOptions;

struct ResourceManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    ResourceTable& GetTable()
    {
        return *reinterpret_cast<ResourceTable*>(&tableStorage);
    }

    uintptr_t tableStorage;
};

enum ResourceResult
{
    kReportFailure = 6
};

extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

ResourceResult BSResource_EntryDBBase_Request_BSModelDB_char(ResourceTable* table, void* requestContext, const ResourceKey* key,
                             ResourceHandle* handle, bool create, uint32_t flags,
                             const RequestOptions* options);

ResourceResult BSResource_EntryDB_BSModelDB_DBTraits_Request_ID(ResourceManager* manager, const ResourceKey* arNameID,
                             ResourceHandle* arResult, bool abCreateIfNotExist, uint32_t aPriority,
                             const RequestOptions* aArgs)
{
    const ResourceResult result = BSResource_EntryDBBase_Request_BSModelDB_char(&manager->GetTable(), 0, arNameID, arResult, abCreateIfNotExist,
                                               aPriority, aArgs);
    if (result == kReportFailure)
    {
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    }
    return result;
}
}   // namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_Request_ID

// @f4 0x1401982f0  bsresource/BSResourceEntryDB.h:877
namespace ns_BSResource_EntryDBBase_Request_BSModelDB_char {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire_NiNode_BSModelDB(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire_lambda_94f3b8e4(void* table, void* key, void*** ref);
void BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(void* slot, int value);
void* BSResource_REntryCache_AcquireIfExist_NiNode(void* table, void* key);
int BSResource_EntryDBBase_RequestEntry_BSModelDB(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void BSResource_SDirectory2_GetReader(void** handle);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_REntryCache_NoOpFunctor_NiNode();

// Finds or creates an entry for a key, then hands it on.
int BSResource_EntryDBBase_Request_BSModelDB_char(Container* container, void* apNameText, void* arNameID, void** arResult, bool abCreateIfNotExist, int aPriority, void* arUserArgs)
{
    void* item;
    if (abCreateIfNotExist) {
        item = BSResource_REntryCache_Acquire_NiNode_BSModelDB(container->sub_80, arNameID, &BSResource_REntryCache_NoOpFunctor_NiNode);
    } else {
        item = BSResource_REntryCache_AcquireIfExist_NiNode(container->sub_80, arNameID);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, arNameID)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire_lambda_94f3b8e4(container->sub_80, arNameID, &handleRef);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!item)
        return BSResource::EC_NOT_EXIST;
    if (*arResult == item)
        BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(arResult, 0);
    return BSResource_EntryDBBase_RequestEntry_BSModelDB(container, apNameText, item, arResult, aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BSModelDB_char

// @f4 0x1401983f0  bsresource/BSResourceEntryDB.h:1001
namespace ns_BSResource_EntryDBBase_Request_BSModelDB_ID {
void BSResource_EntryDBBase_Request_BSModelDB_char(void* object, int index, void* source, void* context, uint8_t flag, uint32_t count, void* data);

void BSResource_EntryDBBase_Request_BSModelDB_ID(void* object, void* arNameID, void* arResult, uint8_t abCreateIfNotExist, uint32_t aPriority, void* arUserArgs)
{
    BSResource_EntryDBBase_Request_BSModelDB_char(object, 0, arNameID, arResult, abCreateIfNotExist, aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BSModelDB_ID

// @f4 0x140198510  bsresource/BSResourceEntryDB.h:696
int BSResource_EntryDBBaseUtil_RequestEntryAction(void* object, uint64_t key, int* status, int value);
void BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(void* other, uint64_t key);
int BSResource_EntryDBBase_QueueToStreamer_BSModelDB(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int BSResource_EntryDBBase_RequestEntry_BSModelDB(void* object, void* first, uint64_t key, void* other, int value, void* extra) {
    int status = 0;
    int result = BSResource_EntryDBBaseUtil_RequestEntryAction(object, key, &status, value);
    BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(other, key);
    if (status == 1) {
        return BSResource_EntryDBBase_QueueToStreamer_BSModelDB(object, first, key, value, extra);
    }
    return result;
}

// @f4 0x1401985a0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_NiNode {
struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_Reserve_NiNode(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_NiNode

// @f4 0x140198660  bsresource/bsresourceentrycache.h:814
namespace ns_BSResource_REntryCache_Search_NiNode {
// A lookup key: two words compared as one 64-bit value plus a third word compared on its own.
struct EntryKey
{
    uint32_t id;
    uint32_t group;
    uint32_t variant;

    uint64_t GroupAndId() const
    {
        return (static_cast<uint64_t>(group) << 32) | id;
    }

    bool operator==(const EntryKey& other) const
    {
        return (GroupAndId() == other.GroupAndId()) & (variant == other.variant);
    }
};

// An open-addressed table of EntryKey: the bucket array, its power-of-two capacity and an entry count.
// An empty bucket holds null; a removed entry is left behind as the tombstone the caller passes in.
struct EntryTable
{
    uint64_t entryCount;
    EntryKey** buckets;
    uint32_t capacity;

    EntryKey** BSResource_REntryCache_Search_NiNode(const EntryKey& key, const EntryKey* deleted);
};

// Probes the table for key and returns the bucket that holds it, or, when there is none, the bucket where the
// key should be inserted: the first empty or tombstone bucket met on the way. The probe sequence advances as
// index * 5 + 1 masked to the capacity, and at most capacity buckets are visited.
EntryKey** EntryTable::BSResource_REntryCache_Search_NiNode(const EntryKey& arID, const EntryKey* apTombstone)
{
    uint32_t remaining = capacity;
    const uint32_t hash = arID.id;
    const uint32_t mask = remaining - 1;
    EntryKey** result = 0;
    uint32_t index = hash & mask;
    do
    {
        EntryKey* entry = buckets[index];
        if (!entry)
        {
            // Empty bucket: a usable insertion point, and the search stops here.
            if (!result)
                result = &buckets[index];
            remaining = 1;
        }
        else if (entry == apTombstone)
        {
            // Tombstone: remember it as an insertion point but keep looking for the key itself.
            if (!result)
                result = &buckets[index];
            index = (index * 5 + 1) & mask;
        }
        else if (*entry == arID)
        {
            // The key is already stored here.
            result = &buckets[index];
            remaining = 1;
        }
        else
        {
            index = (index * 5 + 1) & mask;
        }
    } while (--remaining);
    return result;
}
}   // namespace ns_BSResource_REntryCache_Search_NiNode

// @f4 0x140198720  bscore/BSTArray.inl:451
namespace ns_BSTArray_CellGrassData_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_CellGrassData_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_CellGrassData_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_CellGrassData_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1401987a0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_uint64_GrassType_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_GrassType(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_uint64_GrassType_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_GrassType(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_uint64_GrassType_BSTScatterTableHeapAllocator

// @f4 0x1401988f0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_GrassType_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_uint64_GrassType_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_GrassType(HashMap* map);

void BSTScatterTableBase_SetAtImpl_uint64_GrassType_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_uint64_GrassType_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_GrassType(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_GrassType_BSTScatterTableHeapAllocator

// @f4 0x140198980  bsshader/shaders/BSLightingShaderProperty.h:319
namespace ns_BSLightingShaderProperty_SetDiffuseTexture {
struct NiTexture {
    virtual void unk00();
    virtual void DeleteThis() = 0;

    uint64_t field08;
    long refCount;
};

struct HolderSlot {
    uint64_t unk00[9];
    NiTexture* current;
};

struct BSLightingShaderProperty {
    uint64_t unk00[11];
    HolderSlot* pMaterial;
    void SetDiffuseTexture(NiTexture* object);
};

void BSLightingShaderProperty::SetDiffuseTexture(NiTexture* apTexture)
{
    HolderSlot* slot = pMaterial;
    NiTexture* previous = slot->current;

    if (previous != apTexture) {
        if (apTexture != 0)
            _InterlockedIncrement((long*)&apTexture->field08);

        slot->current = apTexture;

        if (previous != 0 && _InterlockedDecrement((long*)&previous->field08) == 0)
            previous->DeleteThis();
    }
}
}   // namespace ns_BSLightingShaderProperty_SetDiffuseTexture

// @f4 0x1401989b0  bsshader/shaders/BSLightingShaderProperty.h:576
namespace ns_BSLightingShaderProperty_SetEmitColor {
// An object with a position pointer at +0xb8.  src: reasoned name
struct BSLightingShaderProperty {
    char unknown000[0xb8];
    NiPoint3* pEmitColor;

    void BSLightingShaderProperty_SetEmitColor(const NiPoint3* value);
};

// Copies the value into the position.
void BSLightingShaderProperty::BSLightingShaderProperty_SetEmitColor(const NiPoint3* akColor)
{
    *pEmitColor = *akColor;
}
}   // namespace ns_BSLightingShaderProperty_SetEmitColor

// @f4 0x1401989d0  bsshader/shaders/BSLightingShaderProperty.h:520
void BSLightingShaderProperty_SetEmitColorScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xc8) = value;
}

// @f4 0x1401989e0  bsshader/BSShaderProperty.h:368
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void BSShaderProperty_SetFlags(UnkObject* self, void* value) {
    self->unk30 = value;
}

// @f4 0x1401989f0  bsresource/bsresourcestreamer.h:50
void BSResource_StreamerTraits_StreamRequest_SetKey(uint64_t self, uint64_t aStreamKey, uint64_t aPriority, uint64_t aID)
{
    *reinterpret_cast<uint64_t*>(self) = ((static_cast<uint64_t>(static_cast<uint32_t>(aPriority)) << 0x20) | (aStreamKey >> 0x20));
    *reinterpret_cast<uint64_t*>(self + 0x8) = ((aStreamKey << 0x20) | static_cast<uint64_t>(static_cast<uint32_t>(aID)));
}

// @f4 0x140198a20  bsmain/BSMultiStreamInstanceTriShape.h:115
void BSMultiStreamInstanceTriShape_SetMaxFar(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x190) = value;
}

// @f4 0x140198a30  gamebryo/corelibs/nimain/NiMatrix3.inl:168
// Reasoned: four points stored by component (x at 0x00, y at 0x10, z at 0x20); sets point i.
struct NiMatrix3_SetRow_Points
{
    void NiMatrix3_SetRow(uint32_t index, float x, float y, float z);

    float x[4]; // 0x00
    float y[4]; // 0x10
    float z[4]; // 0x20
};

void NiMatrix3_SetRow_Points::NiMatrix3_SetRow(uint32_t index, float px, float py, float pz)
{
    z[index] = pz;
    x[index] = px;
    y[index] = py;
}

// @f4 0x140198a50  bscore/BSTScatterTable.h:221
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_uint64(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}

// @f4 0x140198a60  gamebryo/corelibs/nimain/NiAVObject.inl:234
// An object with a position vector at 0x60.
// src: reasoned name
struct PositionedObject {
    uint8_t pad00[0x60];
    float x;  // 0x60
    float y;  // 0x64
    float z;  // 0x68
};

// Stores the position of the object.
// src: reasoned name
void PositionedObject_SetPosition(PositionedObject* self, float x, float y, float z)
{
    self->x = x;
    self->y = y;
    self->z = z;
}

// @f4 0x140198a70  bscore/BSTScatterTable.h:1617
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_GrassType_SetValue {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableDefaultKVStorage_unsigned_int64_GrassType_SetValue(Object* obj, void** aValue)
{
    obj->ptr = *aValue;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_GrassType_SetValue

// @f4 0x140198a80  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_GrassType {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableEntry_SetValue_GrassType(Object* obj, void** aValue)
{
    obj->ptr = *aValue;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_GrassType

// @f4 0x140198a90  bsshader/shaders/BSGrassShaderProperty.h:58
void BSGrassShaderProperty_SetWavePeriod(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xf4) = value;
}

// @f4 0x140198aa0  bsmain/BSMultiStreamInstanceTriShape.h:145
void BSMultiStreamInstanceTriShape_ShowGroup(uint64_t self, uint64_t auiIndex, uint64_t abShow)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x170);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + (static_cast<uint64_t>(static_cast<uint32_t>(auiIndex)) * 8));
    if (!(value2 == 0)) {
        *reinterpret_cast<uint8_t*>(value2 + 0x51) = static_cast<uint8_t>(static_cast<uint8_t>(abShow) == 0);
    }
}

// @f4 0x140198ac0  bsresource/bsresourceentrycache.h:156
namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_NiNode {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal {
    volatile long raw;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl_NiNode(LockVal* lockVal, uint32_t* arSleeper) {
    LockVal desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*arSleeper < 10000) {
            ++(*arSleeper);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_NiNode

// @f4 0x140198b90  bsresource/BSResourceEntryDB.h:1551
namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_WaitFor {
struct RefOwner;

bool BSResource_EntryDBBaseUtil_WaitForEntry(void* ref, bool flag, uint32_t type, void* owner);
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB_NiPointer_NiNode_IEntryDB(void* list, void* ref, void* owner);

struct RefHolder
{
    void* ref;
};

struct Owner
{
    char pad[0x100];
    void* list;
};

int BSResource_EntryDB_BSModelDB_DBTraits_WaitFor(Owner* owner, RefHolder* arHandle, bool abFlush, uint32_t auiMaxPriority)
{
    int result = 1;
    void* ref = arHandle->ref;
    if (ref)
    {
        if (!BSResource_EntryDBBaseUtil_WaitForEntry(ref, abFlush, auiMaxPriority, owner))
        {
            BSResource_EntryDBBase_ForceLoadEntry_BSModelDB_NiPointer_NiNode_IEntryDB(&owner->list, ref, owner);
        }
        uint32_t v = *(uint32_t*)((uint8_t*)ref + 0xc) & 0x70000000;
        if (v == 0x30000000 || v == 0x40000000)
            result = 0;
    }
    return result;
}
}   // namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_WaitFor

// @f4 0x1429ae310  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGrassManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGrassManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGrassManager);
}

// @f4 0x1429ae340  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSGrassManager(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429ae350  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGrassManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGrassManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGrassManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGrassManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGrassManager

// @f4 0x1429ae360  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSGrassManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSGrassManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSGrassManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSGrassManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSGrassManager

// @f4 0x1429ae370  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGrassManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGrassManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGrassManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGrassManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGrassManager

// @f4 0x1429ae380  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSGrassManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSGrassManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSGrassManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSGrassManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSGrassManager

// @f4 0x1429ae390  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSGrassManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSGrassManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSGrassManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSGrassManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSGrassManager

// @f4 0x1429ae3a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGrassManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGrassManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGrassManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGrassManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGrassManager

// @f4 0x1429ae3b0  shared/misc/BGSGrassManager.cpp:90
// src: reasoned name

extern unsigned char CellGrassDir[];
void* BSResource_ID_ctor_char_BSResourceID(void*, void*);

void* init_CellGrassDir()
{
    return BSResource_ID_ctor_char_BSResourceID(CellGrassDir, "meshes\\landscape\\cellgrass\\");
}

// @f4 0x1429ae3d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSGrassManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGrassManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGrassManager, 0);
}

// @f4 0x1429ae780  shared/misc/BGSGrassManager.cpp:51
namespace ns_init_fGrassStartFadeDistance {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void Add(void*);
};

extern Object* SettingT_INIPrefSettingCollection_pCollection;
extern __declspec(thread) int etMemContextS;
extern float fGrassDefaultStartFadeDistance_uValue_str;
extern float fGrassStartFadeDistance_uValue_str;
extern unsigned char fGrassStartFadeDistance[];
void SettingT_INIPrefSettingCollection_InitCollection(float);
void atexit_atonexit(void (*)());
void atexit_fGrassStartFadeDistance();

void init_fGrassStartFadeDistance()
{
    fGrassStartFadeDistance_uValue_str = fGrassDefaultStartFadeDistance_uValue_str;
    int value = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection(fGrassDefaultStartFadeDistance_uValue_str);
    SettingT_INIPrefSettingCollection_pCollection->Add(fGrassStartFadeDistance);
    etMemContextS = value;
    atexit_atonexit(atexit_fGrassStartFadeDistance);
}
}   // namespace ns_init_fGrassStartFadeDistance

// @f4 0x142b58f10
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGrassManager {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGrassManager

// @f4 0x142b58f70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGrassManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGrassManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGrassManager

// @f4 0x142b58f80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSGrassManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSGrassManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSGrassManager

// @f4 0x142b58f90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGrassManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGrassManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGrassManager

// @f4 0x142b58fa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSGrassManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSGrassManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSGrassManager

// @f4 0x142b58fb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSGrassManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSGrassManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSGrassManager

// @f4 0x142b58fc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGrassManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGrassManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGrassManager

// @f4 0x142b59110
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_anonymous_namespace_BGSGrassManagerDemandGrassModel_cellGrassArgs()
{
}

// @f4 0x142b59220
namespace ns_atexit_fGrassStartFadeDistance {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "fGrassStartFadeDistance:Grass" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fGrassStartFadeDistance;

void SettingDestructor_fGrassStartFadeDistance_Grass()
{
    fGrassStartFadeDistance = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&fGrassStartFadeDistance);

    Setting_dtor(&fGrassStartFadeDistance);
}
}   // namespace ns_atexit_fGrassStartFadeDistance
