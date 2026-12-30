// Functions of bsmain/BSGeometryListCullingProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "NiBound.h"
#include "NiAVObject.h"

// @f4 0x142977b10  bsmain/BSGeometryListCullingProcess.cpp:32
namespace ns_BSGeometryListCullingProcess_dtor {
struct BSGeometryListCullingProcess;

#pragma pack(push, 1)
struct BSGeometryListCullingProcess
{
	void** pVtable;
	char pad08[0x198];
	BSTArrayHeapAllocator k1a0;
	unsigned int pObjectA_iSize;
	char pad1b4[0x4];
	BSTArrayHeapAllocator k1b8;
	unsigned int AlphaGroupStartIndexA_iSize;
	char pad1cc[0x4];
	BSTArrayHeapAllocator k1d0;
	unsigned int AlphaGroupStopIndexA_iSize;
	char pad1e4[0x4];
	BSTArrayHeapAllocator k1e8;
	unsigned int AlphaGroupBoundA_iSize;
	char pad1fc[0x4];
	BSTArrayHeapAllocator k200;
	unsigned int AlphaGroupZPrePassA_iSize;
};
#pragma pack(pop)

extern void* BSGeometryListCullingProcess_vftable[];
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void BSCullingProcess_dtor(BSGeometryListCullingProcess*);

void BSGeometryListCullingProcess_dtor(BSGeometryListCullingProcess* apThis)
{
	apThis->pVtable = BSGeometryListCullingProcess_vftable;
	if (apThis->k200.data)
	{
	apThis->k200.Deallocate();
	apThis->AlphaGroupZPrePassA_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->AlphaGroupZPrePassA_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->k200);
	if (apThis->k1e8.data)
	{
	apThis->k1e8.Deallocate();
	apThis->AlphaGroupBoundA_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->AlphaGroupBoundA_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->k1e8);
	if (apThis->k1d0.data)
	{
	apThis->k1d0.Deallocate();
	apThis->AlphaGroupStopIndexA_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->AlphaGroupStopIndexA_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->k1d0);
	if (apThis->k1b8.data)
	{
	apThis->k1b8.Deallocate();
	apThis->AlphaGroupStartIndexA_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->AlphaGroupStartIndexA_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->k1b8);
	if (apThis->k1a0.data)
	{
	apThis->k1a0.Deallocate();
	apThis->pObjectA_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->pObjectA_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->k1a0);
	BSCullingProcess_dtor(apThis);
}
}   // namespace ns_BSGeometryListCullingProcess_dtor

// @f4 0x142977c50  bsmain/BSGeometryListCullingProcess.cpp:40
namespace ns_BSGeometryListCullingProcess_AppendVirtual {
class BSGeometry;

class NiBoundPtrArray {
public:
    unsigned Add(NiBound* const& bound);

private:
    unsigned char arrayData[0x18];
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(data)[index]; }
    unsigned GetSize() const { return size; }

    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        unsigned index = AddUninitialized(allocator, capacity, sizeof(T));
        if (index != ~0u)
            new (static_cast<T*>(data) + index) T(value);
    }

    void EmplaceBack(T value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        unsigned index = AddUninitialized(allocator, capacity, sizeof(T));
        new (static_cast<T*>(data) + index) T(value);
    }
};

class NiVisibleArray;

class BSCullingProcess {
public:
    virtual ~BSCullingProcess();
    virtual void AppendVirtual(BSGeometry& geometry);

protected:
    unsigned char cullingData[0x188];
    NiVisibleArray* visibleArray;
    unsigned char visibilityState[8];
};

class BSGeometryListCullingProcess : public BSCullingProcess {
public:
    virtual void AppendVirtual(BSGeometry& geometry);

private:
    BSTArray<BSGeometry*> geometries;
    BSTArray<unsigned> groupStarts;
    BSTArray<unsigned> groupEnds;
    NiBoundPtrArray groupBounds;
    BSTArray<bool> groupFlags;
    NiBound* currentBound;
    unsigned currentGroup;
    bool currentGroupFlag;
    bool collectGroups;
};

// src: PC_PDB_2019 0x142977c50
void BSGeometryListCullingProcess::AppendVirtual(BSGeometry& arVisible)
{
    if (collectGroups) {
        if (currentGroup == ~0u) {
            currentGroup = groupStarts.GetSize();
            groupStarts.EmplaceBack(geometries.GetSize());
            groupEnds.EmplaceBack(geometries.GetSize());
            groupBounds.Add(currentBound);
            groupFlags.PushBack(currentGroupFlag);
        } else {
            ++groupEnds[currentGroup];
        }
    }
    geometries.PushBack(&arVisible);
    if (visibleArray)
        BSCullingProcess::AppendVirtual(arVisible);
}
}   // namespace ns_BSGeometryListCullingProcess_AppendVirtual

// @f4 0x142977df0  bsmain/BSGeometryListCullingProcess.cpp:74
// src: modding community (Gamebryo NiAVObject); slot 8 hands back the object as a node-like type, or null
class CulledObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual CulledObject* Slot08();  // slot 8
};

// src: modding community (BSTArray<NiAVObject*>: heap block, then the count; PushBack inlined)
struct CulledObjectArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10

    void PushBack(CulledObject* const& object)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(CulledObject*));
        new (&static_cast<CulledObject**>(allocator.data)[index]) CulledObject*(object);
    }
};

// src: RTTI (.?AVBSGeometryListCullingProcess@@, a BSCullingProcess); fields from this function
class GeometryListCullingView {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27(CulledObject* object);  // slot 27

    void BSGeometryListCullingProcess_AppendNonAccum(CulledObject* object);

    uint8_t unk008[0x1a0 - 8];
    CulledObjectArray geometry;  // 1A0 the collected objects
};

// src: RTTI (slot 28 of BSGeometryListCullingProcess's vtable); the function's name is not known. Objects that
// answer slot 8 go to slot 27 with that answer; the rest are appended to the list at +0x1A0.
void GeometryListCullingView::BSGeometryListCullingProcess_AppendNonAccum(CulledObject* object)
{
    CulledObject* node = object->Slot08();
    if (node) {
        Slot27(node);
        return;
    }
    geometry.PushBack(object);
}

// @f4 0x142977e80  bsmain/BSGeometryListCullingProcess.cpp:97
namespace ns_BSGeometryListCullingProcess_ClearCollectedGeometry {
struct Array {
    void* data;      // 00
    char pad08[8];
    uint32_t size;   // 10
    char pad14[4];
};
struct BSGeometryListCullingProcess {
    char pad00[0x1a0];
    Array arrays[5];  // 1A0
    void ClearCollectedGeometry();
};

// Empties the five arrays at +0x1a0 that have storage.
void BSGeometryListCullingProcess::ClearCollectedGeometry()
{
    if (arrays[0].data) {
        arrays[0].size = 0;
    }
    if (arrays[1].data) {
        arrays[1].size = 0;
    }
    if (arrays[2].data) {
        arrays[2].size = 0;
    }
    if (arrays[3].data) {
        arrays[3].size = 0;
    }
    if (arrays[4].data) {
        arrays[4].size = 0;
    }
}
}   // namespace ns_BSGeometryListCullingProcess_ClearCollectedGeometry

// @f4 0x142977ee0  bsmain/BSGeometryListCullingProcess.cpp:112
class GroupedItemVisitor
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void BeginGroup(void* group, uint8_t flags);
    virtual void EndGroup();
    virtual void VisitItem(void* item);
};

// Items with groups laid over them: group g spans items groupBegin[g] to groupEnd[g]. Each list is a BSTArray.
struct GroupedItemList {
    uint8_t unknown000[0x1a0];
    BSTArrayHeapAllocator items;       // void*
    BSTArrayBase itemCount;
    BSTArrayHeapAllocator groupBegin;  // uint32_t
    BSTArrayBase groupCount;
    BSTArrayHeapAllocator groupEnd;    // uint32_t
    BSTArrayBase groupEndCount;
    BSTArrayHeapAllocator groups;      // void*
    BSTArrayBase groupsCount;
    BSTArrayHeapAllocator groupFlags;  // uint8_t
};

// src: reasoned name (walks the items in order, opening and closing each group around the items it spans)
void BSGeometryListCullingProcess_RegisterCollectedGeometry(GroupedItemList* list, GroupedItemVisitor* visitor)
{
    uint32_t group = 0;
    for (uint32_t i = 0; i < list->itemCount.size; ++i) {
        if (group < list->groupCount.size && i == static_cast<uint32_t*>(list->groupBegin.data)[group]) {
            visitor->BeginGroup(static_cast<void**>(list->groups.data)[group], static_cast<uint8_t*>(list->groupFlags.data)[group]);
        }
        visitor->VisitItem(static_cast<void**>(list->items.data)[i]);
        if (group < list->groupCount.size && i == static_cast<uint32_t*>(list->groupEnd.data)[group]) {
            visitor->EndGroup();
            ++group;
        }
    }
}

// @f4 0x142977fb0  bsmain/BSGeometryListCullingProcess.cpp:147
namespace ns_BSGeometryListCullingProcess_CullCollectedGeometry {
struct BSCullingProcess;
struct NiAVObject;

struct CullerVtbl
{
    char pad[0xc8];
    void (*addObject)(BSCullingProcess*, NiAVObject*);
    void (*processFirst)(BSCullingProcess*, void*, NiAVObject*, int);
};

struct Culler
{
    CullerVtbl* vptr;
    char pad[0x10];
    void* field18;
};

struct ObjectArray
{
    NiAVObject** data;
    char pad[8];
    unsigned int size;
};

struct BSGeometryListCullingProcess
{
    char pad[0x1a0];
    ObjectArray objects;

    // src: PC_PDB_2019 0x142977fb0
    void CullCollectedGeometry(BSCullingProcess* apCuller) const;
};

void BSGeometryListCullingProcess::CullCollectedGeometry(BSCullingProcess* apCuller) const
{
    unsigned int n = objects.size;
    if (n)
    {
        Culler* c = (Culler*)apCuller;
        NiAVObject* first = objects.data[0];
        void* p = c->field18;
        c->vptr->processFirst(apCuller, p, first, 0);
        for (unsigned int i = 1; i < n; ++i)
        {
            Culler* cv = (Culler*)apCuller;
            NiAVObject* obj = objects.data[i];
            cv->vptr->addObject(apCuller, obj);
        }
    }
}
}   // namespace ns_BSGeometryListCullingProcess_CullCollectedGeometry

// @f4 0x142978040  bsmain/BSGeometryListCullingProcess.cpp:177
namespace ns_BSGeometryListCullingProcess_ResetCollectedGeometryArray {
// BSGeometryListCullingProcess_ResetCollectedGeometryArray: 100 bytes.
// Real name (PC_PDB_2019): BSGeometryListCullingProcess::ResetCollectedGeometryArray
// Declaration: void BSGeometryListCullingProcess::ResetCollectedGeometryArray()
// Decorated: ?ResetCollectedGeometryArray@BSGeometryListCullingProcess@@QEAAXXZ
// Original source file: BSMain/BSGeometryListCullingProcess.cpp
// src: PC_PDB_2019 0x142978040


extern "C" {
    bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* self, unsigned int count, unsigned int itemSize);
    bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* self, unsigned int minCount, unsigned int frontCount, unsigned int shiftCount, unsigned int backCount, unsigned int itemSize);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray : Allocator, BSTArrayBase {
    void Resize(unsigned int newSize) {
        if (size == newSize || capacity >= newSize) {
            size = newSize;
            return;
        }
        bool ok;
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(T));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(T));
        }
        if (ok) {
            size = newSize;
        }
    }
};

class BSGeometryListCullingProcess {
public:
    char pad0[416];
    BSTArray<NiAVObject*, BSTArrayHeapAllocator> pObjectA;

    // src: PC_PDB_2019 0x142978040
    void ResetCollectedGeometryArray();
};

void BSGeometryListCullingProcess::ResetCollectedGeometryArray()
{
    pObjectA.Resize(500);
}
}   // namespace ns_BSGeometryListCullingProcess_ResetCollectedGeometryArray

// @f4 0x1429780b0  bscore/BSTArray.inl:629
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_Add_BSGeometry {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_NiAVObject_BSTArrayHeapAllocator_Add_BSGeometry(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_Add_BSGeometry

// @f4 0x1429781a0  bscore/BSTArray.inl:602
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_NiAVObject_BSTArrayHeapAllocator_Add_BSGeometryListCullingProcess(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}

// @f4 0x142978200  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiBound_BSTArrayHeapAllocator_Add {
struct NiBound;  // NiBound

// BSTArray<NiBound*, BSTArrayHeapAllocator>
struct NiBoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(NiBound* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t NiBoundPtrArray::Add(NiBound* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(NiBound*));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiBound**>(data)[index]) NiBound*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NiBound_BSTArrayHeapAllocator_Add

// @f4 0x142978260  bscore/BSTArray.inl:584
struct BSTArray_bool_BSTArrayHeapAllocator_Add_Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a byte to the heap-allocated array and returns its index.
uint32_t BSTArray_bool_BSTArrayHeapAllocator_Add(BSTArray_bool_BSTArrayHeapAllocator_Add_Array* array, const uint8_t* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 1);
    if (index != 0xffffffff) {
        uint8_t* slot = (uint8_t*)array->allocator.data + index;
        if (slot) {
            *slot = *value;
        }
    }
    return index;
}

// @f4 0x1429782c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiBound_BSTArrayHeapAllocator_AddUninitialized {
struct NiBound;  // NiBound

// BSTArray<NiBound*, BSTArrayHeapAllocator>
struct NiBoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiBoundPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiBound*));
}
}   // namespace ns_BSTArray_NiBound_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x142978300  bscore/BSTArray.inl:731
namespace ns_BSTArray_bool_BSTArrayHeapAllocator_AddUninitialized {
// BSTArray<bool, BSTArrayHeapAllocator>
struct BoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BoolArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 1  /* sizeof(bool) */);
}
}   // namespace ns_BSTArray_bool_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x142b51570  bsmain/BSGeometryListCullingProcess.cpp:24
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSGeometryListCullingProcess_ms_RTTI;
extern TypeInfo BSCullingProcess_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSGeometryListCullingProcess type by name.  src: STRING "BSGeometryListCullingProcess"
void init_BSGeometryListCullingProcess_ms_RTTI()
{
    NiRTTI_ctor(&BSGeometryListCullingProcess_ms_RTTI, "BSGeometryListCullingProcess", &BSCullingProcess_ms_RTTI);
}
