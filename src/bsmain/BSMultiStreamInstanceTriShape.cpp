// Functions of bsmain/BSMultiStreamInstanceTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiTransform.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "BSFixedString.h"
#include "Setting.h"
#include "shared/DispatchObject.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "fields/BSMultiStreamInstanceTriShape.h"
#include "types/ScrapHeap.h"
#include "types/MemoryManager.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"
#include "types/NiCollisionObject.h"
#include "types/IRendererResourceManager.h"
#include "types/BSMultiStreamInstanceTriShape.h"

// @f4 0x141cc2f80  bsmain/BSMultiStreamInstanceTriShape.cpp:158
extern "C" void BSTriShape_CopyMembers(void* self, void* other);


extern "C" void BSMultiStreamInstanceTriShape_CopyMembers(BSMultiStreamInstanceTriShape* self, BSMultiStreamInstanceTriShape* other)
{
    BSTriShape_CopyMembers(self, other);
    other->uiNumTrianglesPerInstance = self->uiNumTrianglesPerInstance;
    other->uiMaxInstancesPerGroup = self->uiMaxInstancesPerGroup;
    other->fMaxFar = self->fMaxFar;
}

// @f4 0x141cc2fd0  bsmain/BSMultiStreamInstanceTriShape.cpp:147
namespace ns_BSMultiStreamInstanceTriShape_ctor {
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);

template <class T, class Allocator> class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase count;
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&count); }
};


class BSGeometry : public NiAVObject {
public:
    NiBound modelBound;
    class NiProperty* properties[2];
    void* skinInstance;
    void* rendererData;
    uint64_t vertexDesc;
    unsigned char type;
    bool registered;
};

class BSTriShape : public BSGeometry {
public:
    BSTriShape();
    unsigned int TriangleCount;
    unsigned short VertexCount;

};

static_assert(sizeof(BSTriShape) == 0x170, "BSTriShape layout");
class BSInstanceTriShape : public BSTriShape {};
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
public:
    struct InstanceGroup;
    BSMultiStreamInstanceTriShape();
    virtual ~BSMultiStreamInstanceTriShape();
    BSTArray<InstanceGroup*, BSTArrayHeapAllocator> GroupsA;
    unsigned int uiNumTrianglesPerInstance, uiMaxInstancesPerGroup;
    float fMaxFar;
    unsigned short* pfInstanceDataBuffer;
    unsigned int uiCurrentGroupInstanceCount, uiCurrentGroupFloatsPerInstance, uiActiveGroupCount;
};

// src: PC_PDB_2019 0x141cc2fd0
BSMultiStreamInstanceTriShape::BSMultiStreamInstanceTriShape() :
    uiNumTrianglesPerInstance(0), uiMaxInstancesPerGroup(0), fMaxFar(0),
    pfInstanceDataBuffer(0), uiCurrentGroupInstanceCount(0),
    uiCurrentGroupFloatsPerInstance(0), uiActiveGroupCount(0)
{
    type = 10;
}
}   // namespace ns_BSMultiStreamInstanceTriShape_ctor

// @f4 0x141cc3380  bsmain/BSMultiStreamInstanceTriShape.cpp:668
int BSMultiStreamInstanceTriShape_GetRenderableTris(int64_t self)

{

  int64_t value1;

  int value2;

  int64_t *value3;

  uint64_t value4;

  value4 = (uint64_t)((fields::BSMultiStreamInstanceTriShape *)self)->GroupsA_iSize;

  value2 = 0;

  if (((fields::BSMultiStreamInstanceTriShape *)self)->GroupsA_iSize != 0) {

    value3 = *(int64_t * *)&((fields::BSMultiStreamInstanceTriShape *)self)->GroupsA_pBuffer;

    do {

      value1 = *value3;

      if ((value1 != 0) && (*(char *)(value1 + 0x50) != '\0')) {

        value2 = value2 + *(int *)(value1 + 0x48);

      }

      value3 = value3 + 1;

      value4 = value4 - 1;

    } while (value4 != 0);

  }

  return value2;

}

// @f4 0x141cc33c0  bsmain/BSMultiStreamInstanceTriShape.cpp:179
namespace ns_BSMultiStreamInstanceTriShape_BeginAddingInstances {
// The engine's heap.  src: modding community (MemoryManager)

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t alignment);

struct BSMultiStreamInstanceTriShape {
    void BSMultiStreamInstanceTriShape_BeginAddingInstances(uint32_t capacity);

    uint8_t unk000[0x198];
    void* pfInstanceDataBuffer;
    uint32_t uiCurrentGroupInstanceCount;
    uint32_t uiCurrentGroupFloatsPerInstance;
};

// Starts a build: records the capacity and takes a 256 KB scratch buffer.
void BSMultiStreamInstanceTriShape::BSMultiStreamInstanceTriShape_BeginAddingInstances(uint32_t auiFloatsPerInstance) {
    uiCurrentGroupFloatsPerInstance = auiFloatsPerInstance;
    uiCurrentGroupInstanceCount = 0;
    pfInstanceDataBuffer = ScrapHeap_Allocate(GetMemoryManager().GetThreadScrapHeap(), 0x40000, 8);
}
}   // namespace ns_BSMultiStreamInstanceTriShape_BeginAddingInstances

// @f4 0x141cc3430  bsmain/BSMultiStreamInstanceTriShape.cpp:192
namespace ns_BSMultiStreamInstanceTriShape_AddInstances {
// src: RTTI (.?AVBSMultiStreamInstanceTriShape@@); fields from this function
class BSMultiStreamInstanceTriShape {
public:
    virtual ~BSMultiStreamInstanceTriShape();

    void* unk008;
    void* m_kName_pData;
    NiTimeController* m_spControllers_m_pObject;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    NiCollisionObject* m_spCollisionObject_m_pObject;
    void* m_uFlags_Flags;
    void* uiUserData;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* spSkinInstance_m_pObject;
    void* pRendererData;
    void* uiVertexDesc;
    void* unk158;
    void* unk160;
    void* unk168;
    void* GroupsA_pBuffer;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    uint16_t* instanceData;   // 198 (room for 0x20000 values)
    uint32_t instanceCount;   // 1A0
    uint32_t instanceStride;  // 1A4 (values per instance)
};

// src: RTTI (slot 67 of BSMultiStreamInstanceTriShape's vtable) and a reasoned name. Appends count instances to the
// instance buffer when they still fit in it.
void AddInstances(BSMultiStreamInstanceTriShape* shape, uint32_t auiInstanceCount, const void* apfInstanceData)
{
    uint32_t used = shape->instanceCount * shape->instanceStride;
    uint32_t bytes = shape->instanceStride * auiInstanceCount * 2;
    if ((size_t)bytes + (size_t)used * 2 < 0x40000) {
        memcpy_s(shape->instanceData + used, (int)(0x20000 - used) * 2, apfInstanceData, bytes);
        shape->instanceCount += auiInstanceCount;
    }
}
}   // namespace ns_BSMultiStreamInstanceTriShape_AddInstances

// @f4 0x141cc3650  bsmain/BSMultiStreamInstanceTriShape.cpp:235
struct Obj {
    char m_pad_0x0[0x198];
    void* m_value;
};

bool BSMultiStreamInstanceTriShape_GetIsAddingInstances(Obj* self) { return self->m_value != 0; }

// @f4 0x141cc4400  bsmain/BSMultiStreamInstanceTriShape.cpp:518
namespace ns_BSMultiStreamInstanceTriShape_RemoveGroup {
// Sleep is the Win32 one, reached through the import table.
extern "C" __declspec(dllimport) void Sleep(unsigned long milliseconds);

extern "C" uint32_t BSMultiStreamInstanceTriShape_AddGroupLock;   // guard around the item table
extern "C" uint32_t MemoryManager_Instance_uiinitFence;   // memory-manager state
extern "C" uint32_t NiRefObject_ms_uiObjects;   // live-item counter
extern "C" uint8_t MemoryManager_Instance_cbuffer[];  // the memory manager
extern "C" uint8_t NiRefObject_vftable[];  // NiRefObject vtable
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);

// The engine's heap.  src: symbol (?Deallocate@MemoryManager@@QEAAXPEAX_N@Z)
typedef class
{
public:
    void Deallocate(void* block, bool flag);
} MemoryManager;

// The renderer-side manager that is notified when an item goes away.
// src: reasoned name (global singleton, vtable slot 0x148)
typedef struct
{
    void* slot[0x148 / 8];
    void (*Notify)(void* self, void* value);
} ManagerVtbl;

typedef struct
{
    ManagerVtbl* vtbl;   // 0x00
} Manager;

extern "C" Manager* IRendererResourceManager_pInstance;

// One item of the table: a reference-counted object with a payload handle.
// src: reasoned name (vtable and +0x40 are the only fields read)
typedef struct
{
    void* vtbl;         // 0x00
    char pad08[0x38];
    void* field40;      // 0x40
} Element;

// The owner of the table: the item block at +0x170 and the count at +0x1A8.
// src: reasoned name
typedef struct
{
    char pad000[0x170];
    Element** items;    // 0x170
    char pad178[0x30];
    uint32_t count;     // 0x1A8
} Owner;

// Drops one item from the table: unlinks it, notifies the renderer, and frees it.
// src: reasoned name
void RemoveItem(Owner* owner, uint32_t auiIndex)
{
    uint32_t spin = 0;
    if (_InterlockedCompareExchange((long*)&BSMultiStreamInstanceTriShape_AddGroupLock, 1, 0) != 0)
    {
        do
        {
            if (spin < 10000)
            {
                ++spin;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        } while (_InterlockedCompareExchange((long*)&BSMultiStreamInstanceTriShape_AddGroupLock, 1, 0) != 0);
    }
    _mm_mfence();

    Element* elem = owner->items[auiIndex];
    if (elem)
    {
        IRendererResourceManager_pInstance->vtbl->Notify(IRendererResourceManager_pInstance, elem->field40);
        elem->vtbl = NiRefObject_vftable;
        _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(elem, false);
    }
    owner->items[auiIndex] = 0;
    --owner->count;

    _mm_mfence();
    _InterlockedExchange((long*)&BSMultiStreamInstanceTriShape_AddGroupLock, 0);
}
}   // namespace ns_BSMultiStreamInstanceTriShape_RemoveGroup

// @f4 0x141cc4510  bsmain/BSMultiStreamInstanceTriShape.cpp:531
namespace ns_BSMultiStreamInstanceTriShape_SaveGroup {
extern "C" void BSIOStreamTraits_Write(void* self, void* out, uint32_t size, uint32_t arg);

struct BSMultiStreamInstanceTriShape {
    uint8_t unk00[0x170];
    void** GroupsA_pBuffer;
};

struct Item {
    uint8_t unk00[0x20];
    float f20;
    float f24;
    float f28;
    uint32_t unk2c;
    float f30;
    float f34;
    float f38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
};

struct Out {
    float f00;
    float f04;
    float f08;
    float f0c;
    float f10;
    float f14;
    uint32_t u18;
    uint32_t u1c;
    uint32_t u20;
};

extern "C" void BSMultiStreamInstanceTriShape_SaveGroup(BSMultiStreamInstanceTriShape* self, uint32_t auiIndex, void* apOStream, uint32_t auiFloatsPerInstance)
{
    Item* item = static_cast<Item*>(self->GroupsA_pBuffer[auiIndex]);
    Out gh;
    gh.f00 = item->f20;
    gh.f04 = item->f24;
    gh.f08 = item->f28;
    gh.f0c = item->f30;
    gh.f10 = item->f34;
    gh.f14 = item->f38;
    gh.u20 = auiFloatsPerInstance;
    gh.u1c = item->unk4c;
    gh.u18 = item->unk48;
    BSIOStreamTraits_Write(static_cast<uint8_t*>(apOStream) + 8, &gh, 0x24, auiFloatsPerInstance);
}
}   // namespace ns_BSMultiStreamInstanceTriShape_SaveGroup

// @f4 0x141cc4a00  bsmain/BSMultiStreamInstanceTriShape.cpp:243
namespace ns_BSMultiStreamInstanceTriShape_ProcessGroupAttachQueue {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  long value;
  void Lock() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0)
      spin.wait();
    _mm_mfence();
  }
  void Unlock() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct HeapArrayFunctor {
  const void *const *vtable;
  BSTArrayHeapAllocator *allocator;
};

template <class T> class BSTArray {
public:
  T *Data() const { return static_cast<T *>(allocator.data); }
  uint32_t Push(const T &item) {
    HeapArrayFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        allocator.capacity, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff)
      new (&Data()[index]) T(item);
    return index;
  }
  uint32_t GetItemIndex(const T &item) const {
    uint32_t index = 0xffffffff;
    for (uint32_t j = 0; j < base.size && index == 0xffffffff; ++j) {
      if (Data()[j] == item)
        index = j;
    }
    return index;
  }
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;
};

class BSMultiStreamInstanceTriShape {
public:
  struct InstanceGroup;
  struct AttachEntry {
    BSMultiStreamInstanceTriShape *pShape;
    InstanceGroup *pGroup;
    BSTArray<uint32_t> *pGroupIndices;
  };

  char pad0[0x170];
  BSTArray<InstanceGroup *> GroupsA;
  uint32_t uiNumTrianglesPerInstance;
  uint32_t uiMaxInstancesPerGroup;
  float fMaxFar;
  unsigned short *pfInstanceDataBuffer;
  uint32_t uiCurrentGroupInstanceCount;
  uint32_t uiCurrentGroupFloatsPerInstance;
  uint32_t uiActiveGroupCount;

  static void ProcessGroupAttachQueue();
};

extern BSTArray<BSMultiStreamInstanceTriShape::AttachEntry> BSMultiStreamInstanceTriShape_GroupAttachQueue;
extern BSNonReentrantSpinLock BSMultiStreamInstanceTriShape_AddGroupLock;

// src: PC_PDB_2019 0x141cc4a00
void BSMultiStreamInstanceTriShape::ProcessGroupAttachQueue() {
  BSMultiStreamInstanceTriShape_AddGroupLock.Lock();
  for (uint32_t i = 0; i < BSMultiStreamInstanceTriShape_GroupAttachQueue.base.size; ++i) {
    BSMultiStreamInstanceTriShape *pShape = BSMultiStreamInstanceTriShape_GroupAttachQueue.Data()[i].pShape;
    BSTArray<InstanceGroup *> &groups = pShape->GroupsA;
    uint32_t uiIndex = groups.GetItemIndex(0);
    if (uiIndex == 0xffffffff)
      uiIndex = groups.Push(BSMultiStreamInstanceTriShape_GroupAttachQueue.Data()[i].pGroup);
    else
      groups.Data()[uiIndex] = BSMultiStreamInstanceTriShape_GroupAttachQueue.Data()[i].pGroup;
    BSMultiStreamInstanceTriShape_GroupAttachQueue.Data()[i].pGroupIndices->Push(uiIndex);
    ++pShape->uiActiveGroupCount;
  }
  if (BSMultiStreamInstanceTriShape_GroupAttachQueue.Data())
    BSMultiStreamInstanceTriShape_GroupAttachQueue.base.size = 0;
  BSMultiStreamInstanceTriShape_AddGroupLock.Unlock();
}
}   // namespace ns_BSMultiStreamInstanceTriShape_ProcessGroupAttachQueue

// @f4 0x141cc4bd0  bsmain/BSMultiStreamInstanceTriShape.cpp:261
namespace ns_BSMultiStreamInstanceTriShape_RemoveFromGroupAttachQueue {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* initFence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool zero);

extern const unsigned char NiRefObject_vftable[];  // NiRefObject vtable
extern unsigned char MemoryManager_Instance_cbuffer[];        // MemoryManager instance buffer
extern unsigned int MemoryManager_Instance_uiinitFence;           // MemoryManager init fence
extern unsigned int NiRefObject_ms_uiObjects;           // live object count
extern void* BSMultiStreamInstanceTriShape_GroupAttachQueue;                  // queue data
extern unsigned int BSMultiStreamInstanceTriShape_GroupAttachQueue_iSize;           // queue size
extern unsigned int BSMultiStreamInstanceTriShape_AddGroupLock;           // queue lock

// src: PDB 1.10.155
class BSMultiStreamInstanceTriShape
{
public:
    void RemoveFromGroupAttachQueue();
};

// The renderer-side group of streamed instances a queue entry carries.  src: PDB 1.10.155
struct InstanceGroup
{
    const void* __vftable;  // 0x00
    char pad08[0x38];       // 0x08
    void* pVertexStream;    // 0x40
};

// src: PDB 1.10.155
struct GroupAttachTask
{
    BSMultiStreamInstanceTriShape* pTriShape;  // 0x00
    InstanceGroup* pGroup;                     // 0x08
    void* pHandles;                            // 0x10
};


extern IRendererResourceManager* IRendererResourceManager_pInstance;

// Drops every queue entry that waits to attach a group of this shape, releasing the
// group's vertex stream and compacting the queue under its lock.  src: PDB 1.10.155
void BSMultiStreamInstanceTriShape::RemoveFromGroupAttachQueue()
{
    unsigned int spinCount = 0;
    while (_InterlockedCompareExchange((long*)&BSMultiStreamInstanceTriShape_AddGroupLock, 1, 0) != 0)
    {
        if (spinCount < 0x2710)
        {
            ++spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    unsigned int iSize = BSMultiStreamInstanceTriShape_GroupAttachQueue_iSize;
    for (unsigned int i = 0; i < iSize; ++i)
    {
        GroupAttachTask* pTask = &((GroupAttachTask*)BSMultiStreamInstanceTriShape_GroupAttachQueue)[i];
        if (this == pTask->pTriShape)
        {
            InstanceGroup* pGroup = pTask->pGroup;
            if (pGroup != nullptr)
            {
                IRendererResourceManager_pInstance->DecRefVertexBuffer(pGroup->pVertexStream);
                pGroup->__vftable = NiRefObject_vftable;
                _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
                if (MemoryManager_Instance_uiinitFence != 2)
                {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pGroup, false);
                iSize = BSMultiStreamInstanceTriShape_GroupAttachQueue_iSize;
            }

            unsigned int count = 1;
            unsigned int tail = iSize - i - 1;
            if (tail < count)
            {
                count = tail;
            }
            ((BSTArrayBase*)&BSMultiStreamInstanceTriShape_GroupAttachQueue_iSize)->MoveItems(BSMultiStreamInstanceTriShape_GroupAttachQueue, i, iSize - count, count, sizeof(GroupAttachTask));

            iSize = BSMultiStreamInstanceTriShape_GroupAttachQueue_iSize - 1;
            --i;
            --BSMultiStreamInstanceTriShape_GroupAttachQueue_iSize;
        }
    }

    _mm_mfence();
    _InterlockedExchange((long*)&BSMultiStreamInstanceTriShape_AddGroupLock, 0);
}
}   // namespace ns_BSMultiStreamInstanceTriShape_RemoveFromGroupAttachQueue

// @f4 0x141cc4e90  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_GroupAttachTask {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

unsigned int BSTArray_Add_BSMultiStreamInstanceTriShape(Object* apThis, unsigned __int64 aP0, unsigned __int64 aP1, unsigned __int64 aP2)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x18);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = aP0;
	v1->u8 = aP1;
	v1->u10 = aP2;
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_Add_GroupAttachTask

// @f4 0x141cc4f80  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSMultiStreamInstanceTriShape(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x141cc4fd0  bscore/bstarrayalg.h:220
namespace ns_Find_BSMultiStreamInstanceTriShape_InstanceGroup_BSTArray {
struct BSMultiStreamInstanceTriShape_InstanceGroup;  // BSMultiStreamInstanceTriShape::InstanceGroup

// BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup*, BSTArrayHeapAllocator>
struct BSMultiStreamInstanceTriShape_InstanceGroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSMultiStreamInstanceTriShape_InstanceGroupPtrArray& arArray, BSMultiStreamInstanceTriShape_InstanceGroup*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSMultiStreamInstanceTriShape_InstanceGroup**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSMultiStreamInstanceTriShape_InstanceGroup_BSTArray

// @f4 0x141cc5020  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_InstanceGroup {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_BSMultiStreamInstanceTriShape(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_InstanceGroup

// @f4 0x141cc5040  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_GroupAttachTask {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor18ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, aiReserveSize, 0x18);
    return fields;
}
}   // namespace ns_BSTArray_ctor_GroupAttachTask

// @f4 0x141cc50a0  bsmain/BSInstanceTriShape.h:41
namespace ns_BSInstanceTriShape_ctor_uint64 {
struct BSInstanceTriShape;

struct BSInstanceTriShape
{
	void** pVtable;
};

extern void* BSInstanceTriShape_vftable[];
void BSTriShape_ctor_uint64(BSInstanceTriShape*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

BSInstanceTriShape* BSInstanceTriShape_ctor_uint64(BSInstanceTriShape* apThis, unsigned __int64 apRendererData, unsigned __int64 auiVertexDesc, unsigned __int64 auiVertexCount, unsigned int auiTriangleCount)
{
	BSTriShape_ctor_uint64(apThis, apRendererData, auiVertexDesc, auiVertexCount, (unsigned int)auiTriangleCount);
	apThis->pVtable = BSInstanceTriShape_vftable;
	return apThis;
}
}   // namespace ns_BSInstanceTriShape_ctor_uint64

// @f4 0x141cc50d0  bsmain/BSInstanceTriShape.h:43
namespace ns_BSInstanceTriShape_ctor_BSMultiStreamInstanceTriShape {
extern const char BSInstanceTriShape_vftable[];
void BSTriShape_ctor(DispatchObject* self);

DispatchObject* BSInstanceTriShape_ctor_BSMultiStreamInstanceTriShape(DispatchObject* self)
{
    BSTriShape_ctor(self);
    self->dispatch = BSInstanceTriShape_vftable;
    return self;
}
}   // namespace ns_BSInstanceTriShape_ctor_BSMultiStreamInstanceTriShape

// @f4 0x141cc5110  bsmain/BSMultiStreamInstanceTriShape.cpp:51
namespace ns_BSMultiStreamInstanceTriShape_InstanceGroup_ctor_ushort {
class IRendererResourceManager
{
public:
    virtual void slot00() {}
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void CreateTriShapeRendererData() {}
    virtual void CreateSubIndexTriShape() {}
    virtual void IncRefTriShape() {}
    virtual void DecRefTriShape() {}
    virtual void slot08() {}
    virtual void slot09() {}
    virtual void IncRefDynamicTriShape() {}
    virtual void DecRefDynamicTriShape() {}
    virtual void ConvertBSTriShapeToBSDynamicTriShape() {}
    virtual void ApplyMaterials() {}
    virtual void SetTriShapeStreamDynamicFlags() {}
    virtual void CreateParticleShape() {}
    virtual void IncRefParticleShape() {}
    virtual void DecRefParticleShape() {}
    virtual void CreateLineShape() {}
    virtual void slot13() {}
    virtual void slot14() {}
    virtual void slot15() {}
    virtual void IncRefLines() {}
    virtual void DecRefLines() {}
    virtual void IncRefDynamicLines() {}
    virtual void DecRefDynamicLines() {}
    virtual void LoadTexture() {}
    virtual void CreateStreamingTexture() {}
    virtual void ReadStreamingTextureData() {}
    virtual void CreateStreamingTextureArraySlice() {}
    virtual void ReadStreamingTextureDataToArraySlice() {}
    virtual void FinishStreamingTexture() {}
    virtual void IncRefTexture() {}
    virtual void DecRefTexture() {}
    virtual void GetTextureWidthHeight() {}
    virtual void GetTextureFormat() {}
    virtual void UpdateTextureToDesiredMipLevel() {}
    virtual void LoadUpgradeTextureData() {}
    virtual void UpdateStreamingTextureToDesiredMipLevel() {}
    virtual void FinishStreamingTextureUpgade() {}
    virtual void* CreateVertexBuffer(unsigned int* size, void* source, unsigned int flags, void* reserved);
};

extern IRendererResourceManager* IRendererResourceManager_pInstance;
extern const unsigned char BSMultiBoundAABB_vftable[];

void BSMultiBoundShape_ctor(void* object);

class BSMultiStreamInstanceTriShape
{
public:
    struct InstanceGroup
    {
        InstanceGroup(const NiPoint3& arCenter, const NiPoint3& arHalfExtends, bool abVisible,
                      unsigned int auiNumTriangles, unsigned int auiInstanceCount,
                      unsigned short* apfInstanceData, unsigned int auiFloatsPerInstance); // src: PC_PDB_2019 0x141cc5110

        void* vtable;
        unsigned __int64 unk08;
        unsigned __int64 unk10;
        unsigned __int64 unk18;
        NiPoint3 center;
        unsigned int unk2c;
        NiPoint3 halfExtents;
        unsigned int unk3c;
        void* pVertexStream;
        unsigned int uiNumTriangles;
        unsigned int uiInstanceCount;
        bool bVisible;
        bool bHidden;
    };
};

BSMultiStreamInstanceTriShape::InstanceGroup::InstanceGroup(const NiPoint3& arCenter, const NiPoint3& arHalfExtends,
                                                             bool abVisible, unsigned int auiNumTriangles,
                                                             unsigned int auiInstanceCount,
                                                             unsigned short* apfInstanceData,
                                                             unsigned int auiFloatsPerInstance)
{
    BSMultiBoundShape_ctor(this);
    this->vtable = (void*)BSMultiBoundAABB_vftable;
    this->center = arCenter;
    this->halfExtents = arHalfExtends;
    unsigned char* bytes = (unsigned char*)this;
    bytes[0x50] = abVisible;
    this->uiNumTriangles = auiNumTriangles;
    bytes[0x51] = false;
    this->uiInstanceCount = auiInstanceCount;
    unsigned int uisize = auiInstanceCount * auiFloatsPerInstance * 2;
    this->pVertexStream = IRendererResourceManager_pInstance->CreateVertexBuffer(&uisize, apfInstanceData, 0, 0);
}
}   // namespace ns_BSMultiStreamInstanceTriShape_InstanceGroup_ctor_ushort

// @f4 0x141cc53d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_InstanceGroup {
struct BSMultiStreamInstanceTriShape_InstanceGroup;  // BSMultiStreamInstanceTriShape::InstanceGroup
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup*, BSTArrayHeapAllocator>
struct BSMultiStreamInstanceTriShape_InstanceGroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_InstanceGroup();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSMultiStreamInstanceTriShape_InstanceGroupPtrArray::BSTArray_dtor_InstanceGroup()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_InstanceGroup

// @f4 0x141cc5410  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_GroupAttachTask {
struct BSMultiStreamInstanceTriShape_GroupAttachTask;  // BSMultiStreamInstanceTriShape::GroupAttachTask
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator>
struct BSMultiStreamInstanceTriShape_GroupAttachTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_GroupAttachTask();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSMultiStreamInstanceTriShape_GroupAttachTaskArray::BSTArray_dtor_GroupAttachTask()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_GroupAttachTask

// @f4 0x141cc5460  bsmain/BSMultiStreamInstanceTriShape.cpp:78
namespace ns_BSMultiStreamInstanceTriShape_InstanceGroup_dtor {
extern "C" void* IRendererResourceManager_pInstance;
extern "C" long NiRefObject_ms_uiObjects;
extern "C" void* NiRefObject_vftable;

extern "C" void BSMultiStreamInstanceTriShape_InstanceGroup_dtor(void* self)
{
    void* obj = IRendererResourceManager_pInstance;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*, void*);
    Func func = reinterpret_cast<Func>(vtable[0x148 / 8]);
    func(obj, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x40));
    *reinterpret_cast<void**>(self) = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_BSMultiStreamInstanceTriShape_InstanceGroup_dtor

// @f4 0x141cc54d0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSTriShape_dtor(void*, int);

void* BSInstanceTriShape_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTriShape_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}

// @f4 0x141cc5530
namespace ns_BSMultiStreamInstanceTriShape_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSMultiStreamInstanceTriShape_dtor(void*, int);

void* BSMultiStreamInstanceTriShape_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSMultiStreamInstanceTriShape_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BSMultiStreamInstanceTriShape_scalar_deleting_dtor

// @f4 0x141cc5590
namespace ns_BSMultiStreamInstanceTriShape_InstanceGroup_scalar_deleting_dtor {
struct IRendererResourceManager;
struct InstanceGroup;

struct IRendererResourceManager
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void CreateTriShapeRendererData();
    virtual void CreateSubIndexTriShape();
    virtual void IncRefTriShape();
    virtual void DecRefTriShape();
    virtual void vf8();
    virtual void vf9();
    virtual void IncRefDynamicTriShape();
    virtual void DecRefDynamicTriShape();
    virtual void ConvertBSTriShapeToBSDynamicTriShape();
    virtual void ApplyMaterials();
    virtual void SetTriShapeStreamDynamicFlags();
    virtual void CreateParticleShape();
    virtual void IncRefParticleShape();
    virtual void DecRefParticleShape();
    virtual void CreateLineShape();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void IncRefLines();
    virtual void DecRefLines();
    virtual void IncRefDynamicLines();
    virtual void DecRefDynamicLines();
    virtual void LoadTexture();
    virtual void CreateStreamingTexture();
    virtual void ReadStreamingTextureData();
    virtual void CreateStreamingTextureArraySlice();
    virtual void ReadStreamingTextureDataToArraySlice();
    virtual void FinishStreamingTexture();
    virtual void IncRefTexture();
    virtual void DecRefTexture();
    virtual void GetTextureWidthHeight();
    virtual void GetTextureFormat();
    virtual void UpdateTextureToDesiredMipLevel();
    virtual void LoadUpgradeTextureData();
    virtual void UpdateStreamingTextureToDesiredMipLevel();
    virtual void FinishStreamingTextureUpgade();
    virtual void CreateVertexBuffer();
    virtual void* DecRefVertexBuffer(void*);
};

struct InstanceGroup
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* pVertexStream; // +0x40
};


extern IRendererResourceManager* IRendererResourceManager_pInstance;
extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSMultiStreamInstanceTriShape_InstanceGroup_scalar_deleting_dtor(InstanceGroup* apArg1, int apArg2)
{
    IRendererResourceManager_pInstance->DecRefVertexBuffer(apArg1->pVertexStream);
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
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
}   // namespace ns_BSMultiStreamInstanceTriShape_InstanceGroup_scalar_deleting_dtor

// @f4 0x141cc5610  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSMultiStreamInstanceTriShape_InstanceGroup {
struct BSMultiStreamInstanceTriShape_InstanceGroup;  // BSMultiStreamInstanceTriShape::InstanceGroup

// BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup*, BSTArrayHeapAllocator>
struct BSMultiStreamInstanceTriShape_InstanceGroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSMultiStreamInstanceTriShape_InstanceGroup* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSMultiStreamInstanceTriShape_InstanceGroupPtrArray::Add(BSMultiStreamInstanceTriShape_InstanceGroup* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSMultiStreamInstanceTriShape_InstanceGroup*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSMultiStreamInstanceTriShape_InstanceGroup**>(data)[index]) BSMultiStreamInstanceTriShape_InstanceGroup*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSMultiStreamInstanceTriShape_InstanceGroup

// @f4 0x141cc5670  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_InstanceGroup {
struct BSMultiStreamInstanceTriShape_InstanceGroup;  // BSMultiStreamInstanceTriShape::InstanceGroup

// BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup*, BSTArrayHeapAllocator>
struct BSMultiStreamInstanceTriShape_InstanceGroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMultiStreamInstanceTriShape_InstanceGroupPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSMultiStreamInstanceTriShape_InstanceGroup*));
}
}   // namespace ns_BSTArray_AddUninitialized_InstanceGroup

// @f4 0x141cc56b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_GroupAttachTask {
struct BSMultiStreamInstanceTriShape_GroupAttachTask;  // BSMultiStreamInstanceTriShape::GroupAttachTask

// BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator>
struct BSMultiStreamInstanceTriShape_GroupAttachTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMultiStreamInstanceTriShape_GroupAttachTaskArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSMultiStreamInstanceTriShape::GroupAttachTask) */);
}
}   // namespace ns_BSTArray_AddUninitialized_GroupAttachTask

// @f4 0x141cc56f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_InstanceGroup {
struct BSMultiStreamInstanceTriShape_InstanceGroup;  // BSMultiStreamInstanceTriShape::InstanceGroup

// BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup*, BSTArrayHeapAllocator>
struct BSMultiStreamInstanceTriShape_InstanceGroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSMultiStreamInstanceTriShape_InstanceGroupPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_InstanceGroup

// @f4 0x141cc5720  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_GroupAttachTask {
struct BSMultiStreamInstanceTriShape_GroupAttachTask;  // BSMultiStreamInstanceTriShape::GroupAttachTask

// BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator>
struct BSMultiStreamInstanceTriShape_GroupAttachTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSMultiStreamInstanceTriShape_GroupAttachTaskArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_GroupAttachTask

// @f4 0x141cc5760  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSMultiStreamInstanceTriShape {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSMultiStreamInstanceTriShape()
{
}
}   // namespace ns_BSTArray_DestructItems_BSMultiStreamInstanceTriShape

// @f4 0x141cc5770  bsmain/BSInstanceTriShape.h:38
namespace ns_BSInstanceTriShape_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSInstanceTriShape_ms_RTTI;

class BSInstanceTriShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSInstanceTriShape::GetRTTI() const
{
    return &BSInstanceTriShape_ms_RTTI;
}
}   // namespace ns_BSInstanceTriShape_GetRTTI

// @f4 0x141cc5780  bsmain/BSMultiStreamInstanceTriShape.h:41
namespace ns_BSMultiStreamInstanceTriShape_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSMultiStreamInstanceTriShape_ms_RTTI;

class BSMultiStreamInstanceTriShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiStreamInstanceTriShape::GetRTTI() const
{
    return &BSMultiStreamInstanceTriShape_ms_RTTI;
}
}   // namespace ns_BSMultiStreamInstanceTriShape_GetRTTI

// @f4 0x141cc5790  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSMultiStreamInstanceTriShape {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BSMultiStreamInstanceTriShape(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BSMultiStreamInstanceTriShape(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 24);
}
}   // namespace ns_BSTArray_InitialReserve_BSMultiStreamInstanceTriShape

// @f4 0x141cc57d0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSMultiStreamInstanceTriShape {
struct BSMultiStreamInstanceTriShape_GroupAttachTask;  // BSMultiStreamInstanceTriShape::GroupAttachTask

// BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator>
struct BSMultiStreamInstanceTriShape_GroupAttachTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSMultiStreamInstanceTriShape_GroupAttachTaskArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 24  /* sizeof(BSMultiStreamInstanceTriShape::GroupAttachTask) */);
}
}   // namespace ns_BSTArray_MoveItems_BSMultiStreamInstanceTriShape

// @f4 0x141cc5820  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSMultiStreamInstanceTriShape(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 24);
    array->elements.size -= count;
}

// @f4 0x142af4980  bsmain/BSMultiStreamInstanceTriShape.cpp:239
void atexit_BSMultiStreamInstanceTriShape_AddGroupLock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSMultiStreamInstanceTriShape_AddGroupLock()
{
    atexit_atonexit(atexit_BSMultiStreamInstanceTriShape_AddGroupLock);
}

// @f4 0x142af4990  bsmain/BSMultiStreamInstanceTriShape.cpp:36
namespace ns_init_BSMultiStreamInstanceTriShape_GroupAttachQueue {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char BSMultiStreamInstanceTriShape_GroupAttachQueue[];
extern unsigned char BSMultiStreamInstanceTriShape_GroupAttachQueue_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BSMultiStreamInstanceTriShape_GroupAttachQueue();

void init_BSMultiStreamInstanceTriShape_GroupAttachQueue()
{
    BSTArrayHeapAllocator_ctor(BSMultiStreamInstanceTriShape_GroupAttachQueue);
    BSTArrayBase_ctor(BSMultiStreamInstanceTriShape_GroupAttachQueue_iSize);
    {
        StackObj20 tmp;
        tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        tmp.m8 = BSMultiStreamInstanceTriShape_GroupAttachQueue;
        BSTArrayBase_InitialReserve(BSMultiStreamInstanceTriShape_GroupAttachQueue_iSize, &tmp, 0x200, 0x18);
    }
    atexit_atonexit(atexit_BSMultiStreamInstanceTriShape_GroupAttachQueue);
}
}   // namespace ns_init_BSMultiStreamInstanceTriShape_GroupAttachQueue

// @f4 0x142af49f0  bsmain/BSMultiStreamInstanceTriShape.cpp:33
namespace ns_init_BSMultiStreamInstanceTriShape_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiStreamInstanceTriShape_ms_RTTI;
extern TypeInfo BSInstanceTriShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiStreamInstanceTriShape type by name.  src: STRING "BSMultiStreamInstanceTriShape"
void init_BSMultiStreamInstanceTriShape_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiStreamInstanceTriShape_ms_RTTI, "BSMultiStreamInstanceTriShape", &BSInstanceTriShape_ms_RTTI);
}
}   // namespace ns_init_BSMultiStreamInstanceTriShape_ms_RTTI

// @f4 0x142bfe560
namespace ns_atexit_BSMultiStreamInstanceTriShape_AddGroupLock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSMultiStreamInstanceTriShape_AddGroupLock()
{
}
}   // namespace ns_atexit_BSMultiStreamInstanceTriShape_AddGroupLock

// @f4 0x142bfe570
namespace ns_atexit_BSMultiStreamInstanceTriShape_GroupAttachQueue {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSMultiStreamInstanceTriShape_GroupAttachQueue;
void BSTArray_DestructItems_BSMultiStreamInstanceTriShape(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSMultiStreamInstanceTriShape_GroupAttachQueue()
{
    if (BSMultiStreamInstanceTriShape_GroupAttachQueue.heap.data) {
        BSTArray_DestructItems_BSMultiStreamInstanceTriShape(&BSMultiStreamInstanceTriShape_GroupAttachQueue, 0, BSMultiStreamInstanceTriShape_GroupAttachQueue.base.size);
        BSMultiStreamInstanceTriShape_GroupAttachQueue.heap.Deallocate();
        BSMultiStreamInstanceTriShape_GroupAttachQueue.base.size = 0;
    }
    BSTArrayBase_dtor(&BSMultiStreamInstanceTriShape_GroupAttachQueue.base);
    BSTArrayHeapAllocator_dtor(&BSMultiStreamInstanceTriShape_GroupAttachQueue.heap);
}
}   // namespace ns_atexit_BSMultiStreamInstanceTriShape_GroupAttachQueue
