// Functions of bsshader/BSShaderPropertyLightData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <emmintrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include "shared/HandleOwner.h"
#include "NiBound.h"

// @f4 0x1428b0b80
namespace Umbra_QueryState_ctor {
struct BufferContext {
    BufferContext(void* data, uint64_t size, void* context);
};
}

void* Umbra_QueryState_ctor_caller(void* basePtr, uint64_t size, uint64_t unused, void* context)
{
    uintptr_t base = (uintptr_t)basePtr;
    uintptr_t aligned = base ? (base + 7) & ~(uintptr_t)7 : 0;
    uintptr_t dataEnd = (aligned + 0xef) & ~(uintptr_t)0xf;
    uint64_t remaining = base - dataEnd + size;
    return new ((void*)aligned) Umbra_QueryState_ctor::BufferContext((void*)dataEnd, remaining, context);
}

// @f4 0x1428b9750  bsshader/BSShaderPropertyLightData.cpp:32
struct PointerList {
    uint64_t unk00;
    uint64_t unk08;
    void** items;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t size;
};

bool BSShaderPropertyLightData_IsAttachedToLight(PointerList* list, void* value, int unused, int* outIndex)
{
    uint32_t count = list->size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (list->items[i] == value)
            index = i;
    }
    *outIndex = index;
    return index != ~0u;
}

// @f4 0x1428b97b0  bsshader/BSShaderPropertyLightData.cpp:42
class Track;
float BSLight_GetLuminanceToBound(Track* track, void* time);

extern float real_c47a0000;

struct TrackSet {
    uint32_t count;
    uint32_t unk04;
    uint64_t unk08;
    Track** tracks;
    uint64_t unk18;
    uint32_t limit;
};

// True when the last two present tracks decrease at time (or when fewer than two are present).
bool BSShaderPropertyLightData_AreLightsSorted(TrackSet* set, void* time) {
    uint32_t count = set->limit < set->count ? set->limit : set->count;
    float previous = real_c47a0000;
    bool decreasing = true;
    for (uint32_t i = 0; i < count; ++i) {
        Track* track = set->tracks[i];
        if (track) {
            float value = BSLight_GetLuminanceToBound(track, time);
            decreasing = previous > value;
            previous = value;
        }
    }
    return decreasing;
}

// @f4 0x1428b9840  bsshader/BSShaderPropertyLightData.cpp:68
namespace ns_BSShaderPropertyLightData_RemoveFromLights {
class BSFadeNode;
struct Arr {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    __forceinline void** first() const {
        if (!base.size)
            return 0;
        return static_cast<void**>(heap.data);
    }
    __forceinline void** last() const {
        if (!base.size)
            return 0;
        return static_cast<void**>(heap.data) + base.size;
    }
};

struct BSShaderPropertyLightData {
    int32_t uiLightListFence;
    int32_t uiShadowAccumFlags;
    int64_t unk08;
    Arr lLightList;
    void RemoveFromLights(BSFadeNode* arg);
};

void BSLight_RemoveFadeNode(void* item, void* arg);

void BSShaderPropertyLightData::RemoveFromLights(BSFadeNode* apFadeNode)
{
    if (!apFadeNode)
        return;

    void** items = lLightList.first();
    void** end = lLightList.last();

    for (void** it = items; it != end; ++it) {
        BSLight_RemoveFadeNode(*it, apFadeNode);
        uiLightListFence = -1;
    }

    if (lLightList.heap.data)
        lLightList.base.size = 0;
}
}   // namespace ns_BSShaderPropertyLightData_RemoveFromLights

// @f4 0x1428b98e0  bsshader/BSShaderPropertyLightData.cpp:84
extern "C" float BSLight_GetLuminanceAtPoint(void* a, void* b, void* c);

struct Cls {
    uint8_t unk00[0x10];
    void** data;
    uint8_t unk18[8];
    uint32_t count;
};

extern "C" float BSShaderPropertyLightData_GetTotaledLuminanceAtPoint(Cls* self, void* b, void* c, uint32_t start)
{
    float sum = 0.0f;
    for (uint32_t i = start; i < self->count; ++i) {
        void** data = self->data;
        sum += BSLight_GetLuminanceAtPoint(data[i], b, c);
    }
    return sum;
}

// @f4 0x1428b9960  bsshader/BSShaderPropertyLightData.cpp:99
namespace ns_BSShaderPropertyLightData_AttachLight {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) throw() : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContextScope() throw() { etMemContextS = previous; }
};

class BSLight;

extern void BSTArray_BSLight_BSTArrayHeapAllocator_Remove(void *self, unsigned int aiIndex, unsigned int aiHowMany) throw();
extern bool BSTArrayBase_InsertUninitialized(BSTArrayBase *self, void *arFunctor, void *apBuffer, unsigned int auiAllocSize,
                          unsigned int auiIndex, unsigned int auiElemSize) throw();

extern unsigned int BSShaderManager_St_uiFrameCount;

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned index) throw() { return static_cast<T *>(data)[index]; }
  unsigned Find(const T &value) throw() {
    unsigned idx = unsigned(-1);
    for (unsigned i = 0; i < size && idx == unsigned(-1); ++i)
      if (static_cast<T *>(data)[i] == value)
        idx = i;
    return idx;
  }
  void Remove(unsigned index, unsigned count) throw() { BSTArray_BSLight_BSTArrayHeapAllocator_Remove(this, index, count); }
  void Insert(unsigned index, const T &value) throw() {
    uint32_t uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    if (BSTArrayBase_InsertUninitialized(this, &functor, data, uiCapacity, index, sizeof(T)))
      new (static_cast<T *>(data) + index) T(value);
  }
  unsigned Add(const T &value) throw() {
    uint32_t uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned index = AddUninitialized(functor, uiCapacity, sizeof(T));
    if (index != unsigned(-1))
      new (static_cast<T *>(data) + index) T(value);
    return index;
  }
};

class BSShaderPropertyLightData {
public:
  unsigned int uiLightListFence;
  unsigned int uiShadowAccumFlags;
  unsigned int uiLightListChanged;
  BSTArray<BSLight *> lLightList;

  void AttachLight(BSLight *apSSLight, NiBound *apObjBound);
};

// src: PC_PDB_2019 0x1428b9960
void BSShaderPropertyLightData::AttachLight(BSLight *apSSLight, NiBound *apObjBound) {
  MemoryContextScope context(0x1c);
  if (uiLightListFence != unsigned(-1)) {
    unsigned idx = lLightList.Find(apSSLight);
    if (idx != unsigned(-1)) {
      BSLight *pLight = lLightList[idx];
      lLightList.Remove(idx, 1);
      lLightList.Insert(uiLightListFence, pLight);
    } else {
      lLightList.Insert(uiLightListFence, apSSLight);
      uiLightListChanged = BSShaderManager_St_uiFrameCount;
    }
    ++uiLightListFence;
  } else if (lLightList.Find(apSSLight) == unsigned(-1)) {
    lLightList.Add(apSSLight);
    uiLightListChanged = BSShaderManager_St_uiFrameCount;
  }
}
}   // namespace ns_BSShaderPropertyLightData_AttachLight

// @f4 0x1428b9b50  bsshader/BSShaderPropertyLightData.cpp:140
namespace ns_BSShaderPropertyLightData_RemoveLight {
extern int BSShaderManager_St_uiFrameCount;

class Item;

// A BSTArray<Item*> that can remove an element by value.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void RemoveFirstEqual_BSLight_BSTArrayHeapAllocator_BSLight(Item* const& item);
};

struct BSShaderPropertyLightData {
    int uiLightListFence;
    int uiShadowAccumFlags;
    int uiLightListChanged;
    int unk0C;
    ItemArray items;

    void BSShaderPropertyLightData_RemoveLight(Item* item);
};

// When the id is unset, drops the item from the array and resets the field at +0x08.
void BSShaderPropertyLightData::BSShaderPropertyLightData_RemoveLight(Item* apSSLight)
{
    if (uiLightListFence == -1) {
        items.RemoveFirstEqual_BSLight_BSTArrayHeapAllocator_BSLight(apSSLight);
        uiLightListChanged = BSShaderManager_St_uiFrameCount;
    }
}
}   // namespace ns_BSShaderPropertyLightData_RemoveLight

// @f4 0x1428b9b90  bsshader/BSShaderPropertyLightData.cpp:159
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int unk20;
};

int BSShaderPropertyLightData_GetNumberofLights(UnkObject* self) {
    return self->unk20;
}

// @f4 0x1428b9ba0  bsshader/BSShaderPropertyLightData.cpp:166
struct Owner {
    char pad00[0x108];
    uint8_t flags;  // 108
};
struct Entry {
    char pad00[0x18];
    uint32_t kind;          // 18
    char pad1c[0x9c];
    Owner* owner; // B8
};
struct List {
    char pad00[0x10];
    Entry** entries;  // 10
    char pad18[8];
    uint32_t count;             // 20
};

// The number of entries that are set, not of kind 0xff, and whose owner lacks flag bit 0.
uint32_t BSShaderPropertyLightData_GetNumberofActiveLights(List* list)
{
    uint32_t count = list->count;
    uint32_t result = 0;
    if (count) {
        Entry** entry = list->entries;
        size_t n = count;
        do {
            Entry* e = *entry;
            if (e && e->kind != 0xFF && !(e->owner->flags & 1)) {
                ++result;
            }
            ++entry;
        } while (--n);
    }
    return result;
}

// @f4 0x1428b9bf0  bsshader/BSShaderPropertyLightData.cpp:189
int BSShaderPropertyLightData_GetNumberofShadowLights()
{
    return 0;
}

// @f4 0x1428b9c00  bsshader/BSShaderPropertyLightData.cpp:224
struct Obj {
    int m_value;
};

void BSShaderPropertyLightData_FenceAllLights(Obj* self) { self->m_value = 0; }

// @f4 0x1428b9c10  bsshader/BSShaderPropertyLightData.cpp:236
namespace ns_BSShaderPropertyLightData_RemoveFencedLights {
class BSFadeNode;
// src: reasoned name unknown; kept as the placeholder.
// Runs and removes the queued items from the back down to the cursor, then clears the cursor.

extern uint32_t BSShaderManager_St_uiFrameCount;   // the current time

struct Item;
void BSLight_RemoveFadeNode(Item* item, void* context);

// A BSTArray of item pointers.
struct ItemArray
{
    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
        {
            if (allocator.data)
                base.size = 0;
        }
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(Item*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSShaderPropertyLightData
{
    uint32_t uiLightListFence;
    uint32_t uiShadowAccumFlags;
    uint32_t uiLightListChanged;
    uint32_t unk0c;
    ItemArray items;

    void BSShaderPropertyLightData_RemoveFencedLights(BSFadeNode* context);
};

void BSShaderPropertyLightData::BSShaderPropertyLightData_RemoveFencedLights(BSFadeNode* apFadeNode)
{
    if (uiLightListFence != 0xffffffff)
        uiLightListChanged = BSShaderManager_St_uiFrameCount;
    uint32_t i = items.base.size - 1;
    if (items.base.size)
    {
        do
        {
            if (i < uiLightListFence || i == 0xffffffff)
                break;
            BSLight_RemoveFadeNode(((Item**)items.allocator.data)[i], apFadeNode);
            items.RemoveAt(i);
            --i;
        } while (items.base.size > 0);
    }
    uiLightListFence = 0xffffffff;
}
}   // namespace ns_BSShaderPropertyLightData_RemoveFencedLights

// @f4 0x1428b9cf0  bsshader/BSShaderPropertyLightData.cpp:266
namespace ns_BSShaderPropertyLightData_CreateActiveLightList {
struct NiLight
{
	uint8_t unk000[0x108];
	uint8_t ucFlags;  // 108
};

class BSLight
{
public:
	uint8_t unk00[0xB8];
	NiLight* pLight;  // B8
};

class ShadowSceneNode
{
public:
	uint8_t unk000[0x1F8];
	BSLight* pSunLight;        // 1F8
	uint64_t pCloudSunLight;           // 200
	BSLight* pShadowDirLight;  // 208
};

class BSShaderPropertyLightData
{
public:
	unsigned CreateActiveLightList(BSLight** const apLights, unsigned auiLightArraySize, ShadowSceneNode* apSSN, bool abShadowDir);

	uint8_t unk00[0x10];
	BSLight** pLights;     // 10
	uint64_t unk18;        // 18
	unsigned uiNumLights;  // 20
};

// src: PC_PDB_2019 0x1428b9cf0
unsigned BSShaderPropertyLightData::CreateActiveLightList(BSLight** const apLights, unsigned auiLightArraySize, ShadowSceneNode* apSSN, bool abShadowDir)
{
	apLights[0] = !abShadowDir ? apSSN->pSunLight : apSSN->pShadowDirLight;
	unsigned uiCount = 1;
	for (unsigned i = 0; i < uiNumLights && uiCount < auiLightArraySize; ++i) {
		BSLight* pLight = pLights[i];
		if (!pLight || !(pLight->pLight->ucFlags & 1))
			apLights[uiCount++] = pLight;
	}
	return uiCount;
}
}   // namespace ns_BSShaderPropertyLightData_CreateActiveLightList

// @f4 0x1428b9d80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSShaderPropertyLightData_lambda_2ce9f3be_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSShaderPropertyLightData_lambda_2ce9f3be_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSShaderPropertyLightData_lambda_2ce9f3be_operator_call

// @f4 0x1428b9e10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShaderPropertyLightData_lambda_c06ad7b4_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSShaderPropertyLightData_lambda_c06ad7b4_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSShaderPropertyLightData_lambda_c06ad7b4_operator_call

// @f4 0x1428b9e30  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSShaderPropertyLightData_lambda_c06ad7b4_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}

// @f4 0x1428b9e60  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_BSLight {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_BSLight(PointerArray* arArray, void** arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (arArray->base.size == 1) {
            if (arArray->allocator.data) {
                arArray->base.size = 0;
            }
        } else {
            uint32_t count = arArray->base.size - index - 1;
            arArray->base.MoveItems(arArray->allocator.data, index, index + 1, count, sizeof(void*));
            --arArray->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_BSLight

// @f4 0x1428b9f00  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_BSLight_BSTArrayHeapAllocator_BSLight {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_BSLight_BSTArrayHeapAllocator_BSLight(PointerArray* arArray, void** arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (arArray->base.size == 1) {
            if (arArray->allocator.data) {
                arArray->base.size = 0;
            }
        } else {
            uint32_t count = arArray->base.size - index - 1;
            arArray->base.MoveItems(arArray->allocator.data, index, index + 1, count, sizeof(void*));
            --arArray->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_BSLight_BSTArrayHeapAllocator_BSLight

// @f4 0x1428b9fb0  bscore/BSTArray.inl:745
namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_Insert {
struct BSTArray_BSLight_BSTArrayHeapAllocator_Insert_Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// Inserts an 8-byte value at the given index of the heap-allocated array; returns whether room was made.
bool BSTArray_BSLight_BSTArrayHeapAllocator_Insert(BSTArray_BSLight_BSTArrayHeapAllocator_Insert_Array* array, uint32_t aiIndex, const uint64_t* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, aiIndex, 8);
    if (inserted) {
        uint64_t* slot = (uint64_t*)array->allocator.data + aiIndex;
        if (slot) {
            *slot = *aValue;
        }
    }
    return inserted;
}
}   // namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_Insert

// @f4 0x1428ba020  bscore/BSTArray.inl:1024
namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSLight_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_BSLight_BSTArrayHeapAllocator_InsertUninitialized(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 8);
}
}   // namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x142b4f930  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderPropertyLightData {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderPropertyLightData;

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderPropertyLightData()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderPropertyLightData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderPropertyLightData

// @f4 0x142c0b710
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderPropertyLightData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderPropertyLightData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderPropertyLightData
