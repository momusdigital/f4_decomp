// Functions of bspathfinding/BSNavmeshInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include "shared/AttenIndexPair.h"
#include "shared/BSStream.h"
#include "shared/FactoryCreator.h"
#include "types/BSPathingDoor.h"
#include "types/BSPathingCell.h"
#include "types/BSNavmesh.h"
#include "types/BSCompressedNavmeshBounds.h"
#include "shared/BSPathingStreamRead.h"

// @f4 0x14250e270  bspathfinding/BSNavmeshInfo.cpp:49
namespace ns_BSNavmeshInfo_ctor {
// src: PC_PDB_2019 0x14250e270
// BSPathfinding/BSNavmeshInfo.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pAllocator);
void BSTArrayBase_ctor(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
};

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

class BSNavmeshInfo
{
public:
    BSNavmeshInfo();

    unsigned int NavMeshID;
    NiPoint3 ApproxLocation;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* pConnectedDoorsA;
    unsigned int* pAdjacentMeshesA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
    unsigned short usConnectedDoorCount;
    unsigned short usAdjacentMeshCount;
    float fPreferredPercent;
    BSNavmesh* pNavMesh;
    BSCompressedNavmeshBounds* pBounds;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usPreferredStartIndex;
    unsigned char uiFlags;
};

BSNavmeshInfo::BSNavmeshInfo()
    : NavMeshID(0), ApproxLocation(NiPoint3_ZERO), pConnectedDoorsA(0), pAdjacentMeshesA(0), usConnectedDoorCount(0),
      usAdjacentMeshCount(0), fPreferredPercent(0.0f), pNavMesh(0), pBounds(0), usPreferredStartIndex(0), uiFlags(0)
{
}
}   // namespace ns_BSNavmeshInfo_ctor

// @f4 0x14250e300  bspathfinding/BSNavmeshInfo.cpp:55
namespace ns_BSNavmeshInfo_dtor {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

// src: modding community (NiRefObject: reference count at 0x08)
struct BSPathingCell
{
    virtual void DeleteThis(uint32_t flags); // slot 0, deleting destructor

    volatile long refCount; // 0x08
};

struct BSCompressedNavmeshBounds
{
    void BSCompressedNavmeshBounds_dtor(); // destructor
};

struct Array
{
    // Destructor body: frees the storage.
    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

struct BSNavmeshInfo
{
    void BSNavmeshInfo_dtor();

    uint8_t                unk00[0x20];
    Array        items;  // 0x20
    uint8_t                unk38[0x10];
    BSCompressedNavmeshBounds*       pBounds;  // 0x48
    BSPathingCell* spCell; // 0x50
};

// Destructor: deletes the owned object, releases the shared one and frees the array.
void BSNavmeshInfo::BSNavmeshInfo_dtor()
{
    BSCompressedNavmeshBounds* object = pBounds;
    if (object)
    {
        object->BSCompressedNavmeshBounds_dtor();
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), object, false);
    }
    BSPathingCell* reference = spCell;
    if (reference && _InterlockedDecrement(&reference->refCount) == 0)
    {
        reference->DeleteThis(1);
    }
    items.Destroy();
}
}   // namespace ns_BSNavmeshInfo_dtor

// @f4 0x14250ed10  bspathfinding/BSNavmeshInfo.cpp:250
namespace ns_BSNavmeshInfo_FixupNumericIDs {
class BSPathingNumericIDVisitor
{
public:
    virtual void unk00();
    virtual void FixupNumericID(void* value);
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* context);
    virtual void unk28(void* context);
};

class BSPathingDoor
{
public:
    virtual void unk00();
    virtual void GetType(void* context);
    virtual void GetNumericID();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID(void* context);
};

struct BSNavmeshInfo
{
    uint8_t unk00[0x10];
    BSPathingDoor** pConnectedDoorsA;
    uint32_t* pAdjacentMeshesA;
    uint8_t unk20[0x18];
    uint16_t usConnectedDoorCount;
    uint16_t usAdjacentMeshCount;
    uint8_t unk3e[0x12];
    BSPathingNumericIDVisitor* spCell;
    void FixupNumericIDs(BSPathingNumericIDVisitor& visitor);
};

void BSNavmeshInfo::FixupNumericIDs(BSPathingNumericIDVisitor& arVisitor)
{
    arVisitor.FixupNumericID(this);

    uint32_t valueCount = usAdjacentMeshCount;
    uint32_t* value = pAdjacentMeshesA;
    for (uint32_t i = 0; i < valueCount; ++i)
    {
        arVisitor.FixupNumericID(value);
        ++value;
    }

    uint32_t itemCount = usConnectedDoorCount;
    BSPathingDoor** item = pConnectedDoorsA;
    for (uint32_t i = 0; i < itemCount; ++i)
    {
        (*item)->FixupNumericID(&arVisitor);
        ++item;
    }

    spCell->unk20(&arVisitor);
}
}   // namespace ns_BSNavmeshInfo_FixupNumericIDs

// @f4 0x14250edb0  bspathfinding/BSNavmeshInfo.cpp:97
struct Counted {
    virtual void DeletingDestructor(uint32_t flags);
    volatile long refCount;
};

// Hands out the reference-counted object held at +0x40 through *out (a reference taken, the old one released);
// answers whether there is one.
bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer(const char* object, Counted** out)
{
    Counted* held = *reinterpret_cast<Counted* const*>(object + 0x40);
    if (held) {
        _InterlockedIncrement(&held->refCount);
    }
    Counted* old = *out;
    if (old != held) {
        *out = held;
        held = old;
    }
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        held->DeletingDestructor(1);
    }
    return *out != 0;
}

// @f4 0x14250ee00  bspathfinding/BSNavmeshInfo.cpp:109
// Copies the object's pointer at offset 0x40 into *out and answers whether it is set.
bool BSNavmeshInfo_GetNavMesh(char* object, void** out)
{
    *out = *reinterpret_cast<void**>(object + 0x40);
    return *reinterpret_cast<void**>(object + 0x40) != 0;
}

// @f4 0x14250ee20  bspathfinding/BSNavmeshInfo.cpp:120
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void BSNavmeshInfo_SetNavMesh(UnkObject* self, void* value) {
    self->unk40 = value;
}

// @f4 0x14250ee30  bspathfinding/BSNavmeshInfo.cpp:65
struct NavigationQuery;

struct NavigationContext
{
    uint8_t queryState[0x48];
    NavigationQuery* query;
};

void BSCompressedNavmeshBounds_ToBSNavmeshBounds(NavigationQuery* query);

uint32_t BSNavmeshInfo_GetBounds(NavigationContext* context)
{
    NavigationQuery* query = context->query;
    const bool available = query != 0;
    if (available)
        BSCompressedNavmeshBounds_ToBSNavmeshBounds(query);
    return available;
}

// @f4 0x14250ef40  bspathfinding/BSNavmeshInfo.cpp:260
namespace ns_BSNavmeshInfo_RemoveAdjacentMeshByIndex {
struct MemAccess;
class MemoryManager {
public:
    friend struct MemAccess;
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* mem, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
};
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
struct MemAccess {
    static void Update() { MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); }
};
class BSNavmeshInfo {
public:
    void RemoveAdjacentMeshByIndex(unsigned short auiIndex);
    char pad0[0x18];
    unsigned int* pAdjacentMeshesA;
    char pad1[0x30 - 0x20];
    unsigned short usA;
    char pad2[0x3a - 0x32];
    unsigned short usAdjacentCount;
    char pad3[0x58 - 0x3c];
    unsigned short usB;
};

// src: PC_PDB_2019 0x14250ef40
void BSNavmeshInfo::RemoveAdjacentMeshByIndex(unsigned short auiIndex)
{
    if (!pAdjacentMeshesA)
        return;
    unsigned short n = usA + usAdjacentCount;
    if (auiIndex < n) {
        unsigned short newCount = n - 1;
        unsigned int* newArr = 0;
        if (newCount) {
            newArr = new unsigned int[newCount];
            memcpy_s(newArr, (unsigned short)(auiIndex * 4), pAdjacentMeshesA, (unsigned short)(auiIndex * 4));
            if (auiIndex < newCount)
                memcpy_s(newArr + auiIndex, (unsigned short)((newCount - auiIndex) * 4), pAdjacentMeshesA + auiIndex + 1, (unsigned short)((newCount - auiIndex) * 4));
        }
        if (auiIndex < usB)
            --usB;
        unsigned int* old = pAdjacentMeshesA;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemAccess::Update();
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(old, false);
        pAdjacentMeshesA = newArr;
        usAdjacentCount = newCount;
    }
}
}   // namespace ns_BSNavmeshInfo_RemoveAdjacentMeshByIndex

// @f4 0x14250f060  bspathfinding/BSNavmeshInfo.cpp:297
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);

struct FormEntry { uint32_t formID; };

void BSNavmeshInfo_PrintDebugText(FormEntry* form, char* out, uint32_t size) {
    char name[0x104];
    FormatTextBuffer(name, sizeof(name), "<Unknown Cell>");
    FormatTextBuffer(out, size, "0x%08x (%s)", form->formID, name);
}

// @f4 0x14250f0d0  bspathfinding/BSNavmeshInfo.cpp:314
namespace ns_BSNavmeshArrayLock_ctor {
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    volatile long uiRefCount;       // 0x08
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : ptr(0) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) throw()
    {
        T* newPtr = rhs.ptr;
        if (newPtr)
            _InterlockedIncrement(&newPtr->uiRefCount);
        T* oldPtr = ptr;
        if (oldPtr != newPtr)
        {
            ptr = newPtr;
            newPtr = oldPtr;
        }
        if (newPtr && _InterlockedDecrement(&newPtr->uiRefCount) == 0)
            delete newPtr;
        return *this;
    }
    T* ptr;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() throw() : capacity(0), usingInternal(1) {}
    uint32_t capacity : 31;
    uint32_t usingInternal : 1;
    uint32_t pad04;
    union
    {
        void* external;
        char internal[N];
    };
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase_ctor_
{
public:
    bool SetSize(unsigned int newSize);

    T* GetData() { return Allocator::usingInternal ? (T*)Allocator::internal : (T*)Allocator::external; }
};

class BSNavmeshInfo
{
public:
    char pad[0x40];
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spNavmesh;     // 0x40
};

template <class T>
class BSScrapArray
{
public:
    void* allocator;
    T* data;
    char pad[8];
    uint32_t size;
};

class BSNavmeshArrayLock
{
public:
    BSNavmeshArrayLock(const BSScrapArray<const BSNavmeshInfo*>& arNavmeshes);

    BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256> > Navmeshes;
};

// src: PC_PDB_2019 0x14250f0d0
BSNavmeshArrayLock::BSNavmeshArrayLock(const BSScrapArray<const BSNavmeshInfo*>& arNavmeshes)
{
    unsigned int count = arNavmeshes.size;
    Navmeshes.SetSize(count);
    for (unsigned int i = 0; i < count; ++i)
    {
        const BSNavmeshInfo* info = arNavmeshes.data[i];
        if (info)
            Navmeshes.GetData()[i] = info->spNavmesh;
    }
}
}   // namespace ns_BSNavmeshArrayLock_ctor

// @f4 0x14250f190  bspathfinding/bspathingnumericidvisitorhelper.h:62
class Writer
{
public:
    virtual void unk00();
    virtual void unk08(uint32_t* value);
};

void BSPathingNumericIDVisitorHelper_ArrayFixupNumericID_unsigned_int(Writer* writer, uint32_t* values, uint16_t count)
{
    for (uint32_t i = 0; i < count; ++i)
        writer->unk08(&values[i]);
}

// @f4 0x14250f1e0  bspathfinding/bspathingnumericidvisitorhelper.h:62
class ArrayItem
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(void* context);
};

void BSPathingNumericIDVisitorHelper_ArrayFixupNumericID_BSTSmartPointer(void* context, ArrayItem** items, uint16_t count)
{
    for (uint32_t i = 0; i < count; ++i)
        items[i]->unk28(context);
}

// @f4 0x14250f230  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_BSNavmeshInfo {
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
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_BSNavmeshInfo(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_BSNavmeshInfo

// @f4 0x14250f2a0  bspathfinding/bspathingstream.h:122
namespace ns_BSPathingStreamRead_Read_BSPathingDoor {
// The destination list; the element pointer array is at +0x08.  src: reasoned name
struct Destination
{
    uint8_t pad000[8];
    void**  items;   // +0x08
};

// The source object; virtual slot +0x20 reports the entry count.  src: reasoned name
struct BSPathingStreamRead
{
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual void slot18();
    virtual void getCount(uint32_t* count);
    bool Read(Destination* dest);
};

extern "C" void BSTArray_SetSize_BSPathingDoor(Destination* dest, uint32_t count);
extern "C" void BSTPathingFactoryManager_Read_BSPathingDoor(BSPathingStreamRead* self, void** item);

// Copies every entry of the source into the destination list.  src: reasoned name
bool BSPathingStreamRead::Read(Destination* arRetVal)
{
    uint32_t count;
    getCount(&count);

    BSTArray_SetSize_BSPathingDoor(arRetVal, count);

    for (uint32_t i = 0; i < count; ++i)
        BSTPathingFactoryManager_Read_BSPathingDoor(this, &arRetVal->items[i]);

    return true;
}
}   // namespace ns_BSPathingStreamRead_Read_BSPathingDoor

// @f4 0x14250f310  bspathfinding/bspathingstream.h:152
namespace ns_BSPathingStreamRead_ReadNumericIDArray_BSScrapArrayAllocator {
extern "C" void BSTArray_unsigned_int_BSScrapArrayAllocator_SetSize(void* self, uint32_t count);

struct BSPathingStreamRead {
    void** vtable;
};

struct Cls_arg {
    uint8_t unk00[8];
    uint32_t* data;
};

extern "C" bool BSPathingStreamRead_ReadNumericIDArray_BSScrapArrayAllocator(BSPathingStreamRead* self, Cls_arg* arRetArray)
{
    uint32_t count;
    reinterpret_cast<void(*)(BSPathingStreamRead*, uint32_t*)>(self->vtable[4])(self, &count);
    BSTArray_unsigned_int_BSScrapArrayAllocator_SetSize(arRetArray, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            uint32_t* elem = arRetArray->data + i;
            void** vtbl = self->vtable;
            reinterpret_cast<void(*)(BSPathingStreamRead*, uint32_t*)>(vtbl[12])(self, elem);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace ns_BSPathingStreamRead_ReadNumericIDArray_BSScrapArrayAllocator

// @f4 0x14250f390  bspathfinding/bspathingstream.h:236
struct Stream_140250f390;

struct Source_140250f390 {
    uint8_t unk00[0x8];
    uint32_t* values;
    uint8_t unk10[0x8];
    uint32_t count;
};

struct Stream_140250f390 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(uint32_t count);
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58(uint32_t value);
};

bool BSPathingStreamWrite_WriteNumericIDArray_BSScrapArrayAllocator(Stream_140250f390* stream, Source_140250f390* source)
{
    uint32_t count = source->count;
    stream->unk20(count);
    for (uint32_t i = 0; i < count; i++)
    {
        stream->unk58(source->values[i]);
    }
    return true;
}

// @f4 0x14250f400  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSNavmesh_256 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_BSNavmesh_256(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_BSNavmesh_256

// @f4 0x14250f430  bscore/BSTArray.inl:72
namespace ns_BSTArray_ctor_BSTSmartPointer_BSPathingDoor_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator_uint {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_InitialSetup_BSPathingDoor(Object* object, uint32_t count, uint32_t flags);

Object* BSTArray_ctor_BSTSmartPointer_BSPathingDoor_BSTSmartPointerIntrusiveRefCount_uint(Object* object, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_InitialSetup_BSPathingDoor(object, aiReserveSize, aiInitialSize);
    return object;
}
}   // namespace ns_BSTArray_ctor_BSTSmartPointer_BSPathingDoor_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator_uint

// @f4 0x14250f480  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ctor_BSNavmesh {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor_BSNavmesh(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_ctor_BSNavmesh

// @f4 0x14250f4d0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSTSmartPointer_256 {
extern "C" void BSTArray_ConstructDefaultItems_BSTSmartPointer_256(void* self, uint32_t aiStartIndex, uint32_t aiCount)
{
    uint8_t* base;
    if ((*reinterpret_cast<uint32_t*>(self) & 0x80000000U) != 0) {
        base = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        base = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self) + 8);
    }
    uint64_t* elem = reinterpret_cast<uint64_t*>(base + static_cast<uint64_t>(aiStartIndex) * 8);
    if (aiCount != 0) {
        uint64_t n = aiCount;
        do {
            if (elem != nullptr) {
                *elem = 0;
            }
            ++elem;
        } while (--n);
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSTSmartPointer_256

// @f4 0x14250f510  bssystem/bstcreatefactory.h:79
namespace ns_BSTCreateFactoryManager_unsigned_int_BSPathingDoor_64_Create {
class BSFixedString;
class FactoryManager;

FactoryManager* BSTSingletonImplicit_QInstance_BSPathingDoor();
FactoryCreator* BSTFactoryManager_GetFactory_BSPathingDoor(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& arIdentifier)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_BSPathingDoor(BSTSingletonImplicit_QInstance_BSPathingDoor(), arIdentifier);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace ns_BSTCreateFactoryManager_unsigned_int_BSPathingDoor_64_Create

// @f4 0x14250f580  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_BSNavmeshInfo_2 {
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

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_BSNavmeshInfo_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_BSNavmeshInfo_2(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_IBSTCreator_BSPathingDoor_BSNavmeshInfo_2

// @f4 0x14250f5e0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSPathingDoor {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_BSPathingDoor(const void* table, const uint32_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x618);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *aKey) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *aValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSPathingDoor

// @f4 0x14250f680  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_BSPathingDoor {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry { uint32_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint32_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_BSPathingDoor

// @f4 0x14250f730  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSPathingDoor {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_BSPathingDoor(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_BSPathingDoor(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_BSPathingDoor

// @f4 0x14250f770  bscore/BSTArray.inl:1495
struct AttenIndexArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct ScrapFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* allocator;
};

extern "C" {
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, ScrapFunctor* functor, uint32_t count, uint32_t elemSize);
}

// BSTArray<AttenIndexPair,BSScrapArrayAllocator>::InitialSetup  // src: PDB 1.10.155
bool AttenIndexArrayInitialSetup(AttenIndexArray* this_, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    this_->base.size = 0;
    uint32_t initial = aiInitialSize;
    if (aiReserveSize > aiInitialSize)
        aiInitialSize = aiReserveSize;

    ScrapFunctor functor;
    functor.allocator = &this_->allocator;
    functor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

    bool result = BSTArrayBase_InitialReserve(&this_->base, &functor, aiInitialSize, sizeof(AttenIndexPair));
    if (result && initial != 0)
    {
        uint64_t* pBuffer = (uint64_t*)this_->allocator.data;
        for (uint64_t i = initial; i != 0; --i)
        {
            if (pBuffer != nullptr)
                *pBuffer = 0;
            ++pBuffer;
        }
        this_->base.size = initial;
    }
    return result;
}

// @f4 0x14250f7f0  bspathfinding/bstpathingfactory.h:42
namespace ns_BSTPathingFactoryManager_Read_BSPathingDoor {
struct BSPathingDoor {
    void (**vtbl)(void);
    volatile long refCount;

    __forceinline void Read(BSStream* stream) {
        ((void (*)(BSPathingDoor*, BSStream*))vtbl[4])(this, stream);
    }
    __forceinline void Delete() {
        ((void (*)(BSPathingDoor*, int32_t))vtbl[0])(this, 1);
    }
};

struct Creator {
    void (**vtbl)(void);
    __forceinline BSPathingDoor* Create() {
        return ((BSPathingDoor* (*)(Creator*))vtbl[1])(this);
    }
};

struct FactoryEntry {
    uint32_t key;
    uint32_t unk04;
    Creator* creator;
    FactoryEntry* next;
};

struct FactoryManager {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint8_t unk10[0x08];
    FactoryEntry* sentinel;
    uint8_t unk20[0x600];
    FactoryEntry* entries;

    __forceinline FactoryEntry* Find(uint32_t key, uint32_t hash) {
        FactoryEntry* found = 0;
        if (entries != 0) {
            FactoryEntry* e = &entries[hash & (capacity - 1)];
            if (e != 0 && e->next != 0) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e != 0 && e != sentinel);
            }
        }
        return found;
    }
};

struct SmartPtr {
    BSPathingDoor* ptr;

    __forceinline void Assign(BSPathingDoor* p) {
        BSPathingDoor* old = ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    old->Delete();
                }
            }
        }
    }

    __forceinline void Clear() {
        if (ptr != 0) {
            BSPathingDoor* old = ptr;
            ptr = 0;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                old->Delete();
            }
        }
    }
};

extern "C" {
FactoryManager& BSTSingletonImplicit_QInstance_BSPathingDoor();
void BSCRC32_GenerateCRC_2(uint32_t& outCrc, uint32_t val, uint32_t seed);
}

// src: PC_PDB_2019 0x14250f7f0
bool LocalRead(BSStream* stream, SmartPtr& aspRetObject) {
    uint32_t typeId;
    stream->ReadU32(typeId);
    if (typeId != 0) {
        BSPathingDoor* created = 0;
        FactoryManager& mgr = BSTSingletonImplicit_QInstance_BSPathingDoor();
        uint32_t crc;
        BSCRC32_GenerateCRC_2(crc, typeId, 0);
        FactoryEntry* e = mgr.Find(typeId, crc);
        if (e != 0 && e->creator != 0) {
            created = e->creator->Create();
        }
        aspRetObject.Assign(created);
        aspRetObject.ptr->Read(stream);
    } else {
        aspRetObject.Clear();
    }
    return true;
}
}   // namespace ns_BSTPathingFactoryManager_Read_BSPathingDoor

// @f4 0x14250f910  bspathfinding/bspathingstreamhelper.h:239
namespace ns_BSPathingStream_Trait_Read_BSPathingDoor {
extern "C" void BSTArray_SetSize_BSPathingDoor(void* self, uint32_t count);
extern "C" void BSTPathingFactoryManager_Read_BSPathingDoor(void* self, void* item);


struct Cls_arg {
    uint8_t unk00[8];
    void** data;
};

extern "C" bool BSPathingStream_Trait_Read_BSPathingDoor(BSPathingStreamRead* self, Cls_arg* arRetVal)
{
    uint32_t count;
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*, uint32_t*)>(vtbl[4])(self, &count);
    BSTArray_SetSize_BSPathingDoor(arRetVal, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            void** data = arRetVal->data;
            BSTPathingFactoryManager_Read_BSPathingDoor(self, &data[i]);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Read_BSPathingDoor

// @f4 0x14250f990  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BSNavmesh {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSScrapArrayAllocator_Allocate(void* alloc, uint32_t count, uint32_t itemSize);
bool BSScrapArrayAllocator_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSTSmallArrayHeapAllocatorCore_Allocate(void* alloc, uint32_t count, uint32_t itemSize, uint32_t localSize);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* alloc);
void BSTArrayBase_dtor(void* base);
void operator_delete_array(void* ptr);
}

extern "C" void BSTArray_ConstructDefaultItems_BSTSmartPointer_256(void* arr, uint32_t startIndex, uint32_t count);
extern "C" void BSTArray_DestructItems_BSNavmesh_256(void* arr, uint32_t startIndex, uint32_t count);

class SmallAlloc {
public:
    void* GetData() {
        return local ? localBuf : heapData;
    }
    uint32_t GetCapacity() const {
        return capacity;
    }
    bool Allocate(uint32_t count, uint32_t itemSize) {
        return BSTSmallArrayHeapAllocatorCore_Allocate(this, count, itemSize, 256u);
    }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(this, minCount, frontCount, shiftCount, backCount, itemSize, 256u);
    }

    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t unk04;
    union {
        void* heapData;
        uint8_t localBuf[256];
    };
};


struct BSNavmesh {
    virtual ~BSNavmesh();
    volatile long refCount;
};
struct BSSmartPtr {
    BSNavmesh* ptr;
    BSSmartPtr() : ptr(0) {}
    ~BSSmartPtr() {
        BSNavmesh* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }
};

struct Elem {
    BSSmartPtr ptr;
};

class BSTArraySetSize : public SmallAlloc, public BSTArrayBase {
public:

    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x14250f990
bool BSTArraySetSize::SetSize(uint32_t aiNewSize) {
    bool ok = true;
    if (aiNewSize == 0) {
        if (GetData()) {
            uint32_t count = size;
            Elem* p = static_cast<Elem*>(GetData());
            for (uint32_t i = 0; i < count; ++i) {
                p->~Elem();
                ++p;
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else if (aiNewSize > GetCapacity()) {
        if (GetCapacity() == 0) {
            ok = Allocate(aiNewSize, sizeof(Elem));
        } else {
            ok = Reallocate(aiNewSize, size, 0, 0, sizeof(Elem));
        }
        if (ok) {
            BSTArray_ConstructDefaultItems_BSTSmartPointer_256(this, size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        BSTArray_DestructItems_BSNavmesh_256(this, aiNewSize, size - aiNewSize);
    } else {
        BSTArray_ConstructDefaultItems_BSTSmartPointer_256(this, size, aiNewSize - size);
    }
    if (ok) {
        size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_BSNavmesh

// @f4 0x14250fad0  bspathfinding/bstpathingfactory.h:67
// BSTPathingFactoryManager_Write_BSPathingDoor: writes an object to a stream: its 32-bit type (the object's virtual at +8) through the stream's
// virtual at +0x20, then the object itself (its virtual at +0x18); for no object only a 0 is written. Always returns
// true. The stream and the object are private stand-ins with their virtuals named by offset.

class SaveStream
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(uint32_t value);   // writes a 32-bit value
};

class SavedObject
{
public:
    virtual void unknown000();
    virtual uint32_t unknown008();             // the object's type
    virtual void unknown010();
    virtual void unknown018(SaveStream& stream);   // writes the object
};

bool BSTPathingFactoryManager_Write_BSPathingDoor(SaveStream& stream, SavedObject* const& object)
{
    if (object)
    {
        uint32_t type = object->unknown008();
        stream.unknown020(type);
        object->unknown018(stream);
    }
    else
    {
        stream.unknown020(0);
    }
    return true;
}

// @f4 0x14250fb30  bspathfinding/bspathingstreamhelper.h:226
// Writes a count followed by each entry's type id and the entry itself
// (a null entry writes a zero id).

struct Saver_BSPathingStream_Trait_Write_BSPathingDoor_BSScrapArrayAllocator;

struct Item_BSPathingStream_Trait_Write_BSPathingDoor_BSScrapArrayAllocator {
    virtual void Unk00();
    virtual uint32_t GetTypeID();
    virtual void Unk10();
    virtual void Save(Saver_BSPathingStream_Trait_Write_BSPathingDoor_BSScrapArrayAllocator* saver);
};

struct Saver_BSPathingStream_Trait_Write_BSPathingDoor_BSScrapArrayAllocator {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void WriteUInt(uint32_t value);
};

struct ItemList_BSPathingStream_Trait_Write_BSPathingDoor_BSScrapArrayAllocator {
    void* unk00;
    Item_BSPathingStream_Trait_Write_BSPathingDoor_BSScrapArrayAllocator** items;  // +0x08
    uint64_t unk10;
    uint32_t count;              // +0x18
};

bool BSPathingStream_Trait_Write_BSPathingDoor_BSScrapArrayAllocator(Saver_BSPathingStream_Trait_Write_BSPathingDoor_BSScrapArrayAllocator* saver, ItemList_BSPathingStream_Trait_Write_BSPathingDoor_BSScrapArrayAllocator* list)
{
    uint32_t count = list->count;
    saver->WriteUInt(count);
    for (uint32_t i = 0; i < count; ++i) {
        Item_BSPathingStream_Trait_Write_BSPathingDoor_BSScrapArrayAllocator** items = list->items;
        if (items[i]) {
            uint32_t id = items[i]->GetTypeID();
            saver->WriteUInt(id);
            items[i]->Save(saver);
        } else {
            saver->WriteUInt(0);
        }
    }
    return true;
}

// @f4 0x14250fbc0  bspathfinding/bspathingstreamhelper.h:196
struct RecordWriter
{
    virtual ~RecordWriter();
    virtual void BeginRecord();
    virtual void EndRecord();
    virtual void WriteBytes(const void* data, size_t size);
    virtual void WriteType(uint32_t type);
};

struct SerializableRecord
{
    virtual ~SerializableRecord();
    virtual uint32_t Type();
    virtual void Read(RecordWriter* stream);
    virtual void Write(RecordWriter* stream);
};

bool BSPathingStream_Trait_Write_BSTSmartPointer_BSPathingDoor(RecordWriter* stream, SerializableRecord* const& record)
{
    if (record)
    {
        const uint32_t type = record->Type();
        stream->WriteType(type);
        record->Write(stream);
    }
    else
    {
        stream->WriteType(0);
    }
    return true;
}
