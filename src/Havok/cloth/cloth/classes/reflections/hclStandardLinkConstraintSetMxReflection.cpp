// Functions of Havok/cloth/cloth/classes/reflections/hclStandardLinkConstraintSetMxReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e02560  Havok/cloth/cloth/classes/reflections/hclStandardLinkConstraintSetMxReflection.cpp:72
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclStandardLinkConstraintSetMxBatch()
{
}

// @f4 0x141e02570  Havok/cloth/cloth/classes/reflections/hclStandardLinkConstraintSetMxReflection.cpp:121
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclStandardLinkConstraintSetMxSingle()
{
}

// @f4 0x141e025c0  Havok/cloth/cloth/classes/reflections/hclStandardLinkConstraintSetMxReflection.cpp:176
namespace ns_cleanupLoadedObjecthclStandardLinkConstraintSetMx {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclStandardLinkConstraintSetMx;

struct hclStandardLinkConstraintSetMx
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclStandardLinkConstraintSetMx(hclStandardLinkConstraintSetMx* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclStandardLinkConstraintSetMx

// @f4 0x141e025d0  Havok/cloth/cloth/classes/reflections/hclStandardLinkConstraintSetMxReflection.cpp:180
namespace ns_getVtablehclStandardLinkConstraintSetMx {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const hclConstraintSet_vftable[];
extern const void* const hclStandardLinkConstraintSetMx_vftable[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclStandardLinkConstraintSetMx()
{
    ConstraintSet u;
    u.vftable = hclConstraintSet_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(u.name, 0);
    return hclStandardLinkConstraintSetMx_vftable;
}
}   // namespace ns_getVtablehclStandardLinkConstraintSetMx

// @f4 0x141e02660  Havok/cloth/cloth/constraint/standardlink/hclStandardLinkConstraintSetMx.h:99
// The default constructor of hclStandardLinkConstraintSetMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (13).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString {
    NameString() { hkStringPtr_ctor_hkFinishLoadedObjectFlag(); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclStandardLinkConstraintSetMx : public hclConstraintSet {
public:
    hclStandardLinkConstraintSetMx();
    virtual ~hclStandardLinkConstraintSetMx();
};

hclStandardLinkConstraintSetMx::hclStandardLinkConstraintSetMx()
{
    type = 13;
}

// @f4 0x141e026a0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclStandardLinkConstraintSetMx_Batch {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_hclStandardLinkConstraintSetMx_Batch(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hclStandardLinkConstraintSetMx_Batch

// @f4 0x141e02700  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclStandardLinkConstraintSetMx_Single {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_hclStandardLinkConstraintSetMx_Single(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hclStandardLinkConstraintSetMx_Single

// @f4 0x141e02780
namespace ns_hclStandardLinkConstraintSetMx_dtor {
// Reference: saved FNV hkxattributeholder.cpp two-array cleanup; own task0848 allocator helper; target strides16/256 and global allocator.
struct hkMemoryAllocator {virtual void slot0();virtual void blockAlloc();virtual void blockFree();virtual void bufAlloc();virtual void ReturnMemory(void*,unsigned);};extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
template<class T>struct Array {T* data;int count;unsigned capacity;void Clear(hkMemoryAllocator* allocator){count=0;if((capacity&0x80000000)==0)allocator->ReturnMemory(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000;}};
struct SmallEntry {unsigned __int64 field0,field8;};
struct LargeEntry {unsigned __int64 field0;unsigned __int64 field8;unsigned __int64 field10;unsigned __int64 field18;unsigned __int64 field20;unsigned __int64 field28;unsigned __int64 field30;unsigned __int64 field38;unsigned __int64 field40;unsigned __int64 field48;unsigned __int64 field50;unsigned __int64 field58;unsigned __int64 field60;unsigned __int64 field68;unsigned __int64 field70;unsigned __int64 field78;unsigned __int64 field80;unsigned __int64 field88;unsigned __int64 field90;unsigned __int64 field98;unsigned __int64 fielda0;unsigned __int64 fielda8;unsigned __int64 fieldb0;unsigned __int64 fieldb8;unsigned __int64 fieldc0;unsigned __int64 fieldc8;unsigned __int64 fieldd0;unsigned __int64 fieldd8;unsigned __int64 fielde0;unsigned __int64 fielde8;unsigned __int64 fieldf0;unsigned __int64 fieldf8;};
struct hclStandardLinkConstraintSetMx {void* field0;void* field8;void* field10;void* field18;Array<LargeEntry> first;Array<SmallEntry> second;void hclConstraintSet_dtor();void hclStandardLinkConstraintSetMx_dtor();};
void hclStandardLinkConstraintSetMx::hclStandardLinkConstraintSetMx_dtor(){second.Clear(&hkContainerHeapAllocator_s_alloc);first.Clear(&hkContainerHeapAllocator_s_alloc);hclConstraintSet_dtor();}
}   // namespace ns_hclStandardLinkConstraintSetMx_dtor

// @f4 0x141e02820  Havok/cloth/cloth/constraint/standardlink/hclStandardLinkConstraintSetMx.h:30
namespace ns_hclStandardLinkConstraintSetMx_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclStandardLinkConstraintSetMx_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclStandardLinkConstraintSetMx_operator_delete

// @f4 0x141e02870
namespace ns_hclStandardLinkConstraintSetMx_scalar_deleting_dtor {
void hclStandardLinkConstraintSetMx_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclStandardLinkConstraintSetMx; REASONED destroys the object and conditionally releases its storage.
void* DeletehclStandardLinkConstraintSetMx(void* object, uint32_t flags) {
    hclStandardLinkConstraintSetMx_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 64 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclStandardLinkConstraintSetMx_scalar_deleting_dtor

// @f4 0x141e028d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclStandardLinkConstraintSetMx_Batch_clearAndDeallocate {
struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArrayBase_hclStandardLinkConstraintSetMx_Batch_clearAndDeallocate(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclStandardLinkConstraintSetMx_Batch_clearAndDeallocate

// @f4 0x141e02930  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclStandardLinkConstraintSetMx_Single_clearAndDeallocate {
struct Single { void* agent; void* collidable; };
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Single* data;
    int count;
    int capacity;
    void hkArrayBase_hclStandardLinkConstraintSetMx_Single_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclStandardLinkConstraintSetMx_Single_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Single));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclStandardLinkConstraintSetMx_Single_clearAndDeallocate

// @f4 0x141e029b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclStandardLinkConstraintSetMx_Batch {
// Havok array clearAndDeallocate for 256-byte elements: empties the array, returns its buffer to the container heap
// allocator unless the array does not own it, and leaves it empty and non-owning.

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int a_numBytes);
	virtual void blockFree(void* a_ptr, int a_numBytes);
	virtual void* bufAlloc(int& a_reqNumBytesInOut);
	virtual void bufFree(void* a_ptr, int a_numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Batch
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
	uint64_t unkA0;  // A0
	uint64_t unkA8;  // A8
	uint64_t unkB0;  // B0
	uint64_t unkB8;  // B8
	uint64_t unkC0;  // C0
	uint64_t unkC8;  // C8
	uint64_t unkD0;  // D0
	uint64_t unkD8;  // D8
	uint64_t unkE0;  // E0
	uint64_t unkE8;  // E8
	uint64_t unkF0;  // F0
	uint64_t unkF8;  // F8
};

struct hkArrayOfElement256
{
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};

	void hkArray_clearAndDeallocate_hclStandardLinkConstraintSetMx_Batch();

	Batch* data;  // 00
	int32_t size;              // 08
	int32_t capacityAndFlags;  // 0C
};

void hkArrayOfElement256::hkArray_clearAndDeallocate_hclStandardLinkConstraintSetMx_Batch()
{
	size = 0;
	if ((capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
		hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
		allocator.bufFree(data, (capacityAndFlags & CAPACITY_MASK) * (int)sizeof(Batch));
	}
	data = 0;
	capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclStandardLinkConstraintSetMx_Batch

// @f4 0x141e02a10  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclStandardLinkConstraintSetMx_Single {
struct MemoryManager;

struct MemoryManagerVtable {
    void* slots[4];
    void (*Free)(MemoryManager* manager, void* block, uint32_t size);
};

struct MemoryManager {
    const MemoryManagerVtable* vtable;
};

struct Array16 {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

extern MemoryManager hkContainerHeapAllocator_s_alloc;

void hkArray_clearAndDeallocate_hclStandardLinkConstraintSetMx_Single(Array16* array)
{
    array->size = 0;
    if ((int)array->capacity >= 0) {
        hkContainerHeapAllocator_s_alloc.vtable->Free(&hkContainerHeapAllocator_s_alloc, array->data, (array->capacity & 0x3fffffff) * 16);
    }
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclStandardLinkConstraintSetMx_Single

// @f4 0x142b0eda0  Havok/cloth/cloth/classes/reflections/hclStandardLinkConstraintSetMxReflection.cpp:62
namespace ns_init_hclStandardLinkConstraintSetMxBatchClass {
extern unsigned char hclStandardLinkConstraintSetMx_BatchClass_Members[];
extern unsigned char hclStandardLinkConstraintSetMxBatchClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStandardLinkConstraintSetMxBatchClass()
{
    hkClass_ctor(hclStandardLinkConstraintSetMxBatchClass, "hclStandardLinkConstraintSetMxBatch", 0, 256, 0, 0, 0, 0, hclStandardLinkConstraintSetMx_BatchClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace ns_init_hclStandardLinkConstraintSetMxBatchClass

// @f4 0x142b0ee00  Havok/cloth/cloth/classes/reflections/hclStandardLinkConstraintSetMxReflection.cpp:160
extern unsigned char hclStandardLinkConstraintSetMxClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclStandardLinkConstraintSetMxClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStandardLinkConstraintSetMxClass()
{
    hkClass_ctor(hclStandardLinkConstraintSetMxClass, "hclStandardLinkConstraintSetMx", hclConstraintSetClass, 64, 0, 0, 0, 0, hclStandardLinkConstraintSetMxClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142b0ee70  Havok/cloth/cloth/classes/reflections/hclStandardLinkConstraintSetMxReflection.cpp:111
extern "C" {
    extern char hclStandardLinkConstraintSetMxSingleClass;
    extern char hclStandardLinkConstraintSetMx_SingleClass_Members;
    void hkClass_ctor(void* dst, const char* name, void* p, int a,
                       unsigned long long a5, unsigned int a6,
                       unsigned long long a7, unsigned int a8,
                       void* a9, unsigned int a10,
                       unsigned long long a11, unsigned long long a12,
                       unsigned int a13, unsigned int a14);
}

void init_hclStandardLinkConstraintSetMxSingleClass()
{
    hkClass_ctor(&hclStandardLinkConstraintSetMxSingleClass, "hclStandardLinkConstraintSetMxSingle", 0, 0x10,
                  0ULL, 0U, 0ULL, 0U, &hclStandardLinkConstraintSetMx_SingleClass_Members, 5U, 0ULL, 0ULL, 0U, 0U);
}

// @f4 0x142b0eed0  Havok/cloth/cloth/classes/reflections/hclStandardLinkConstraintSetMxReflection.cpp:202
extern const char* hclStandardLinkConstraintSetMxTypeInfo;
extern const char* hclStandardLinkConstraintSetMxTypeInfo_m_scopedName;
extern void* hclStandardLinkConstraintSetMxTypeInfo_m_finishLoadedObjectFunction;
extern void* hclStandardLinkConstraintSetMxTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclStandardLinkConstraintSetMxTypeInfo_m_vtable;
extern unsigned __int64 hclStandardLinkConstraintSetMxTypeInfo_m_size;
void* getVtablehclStandardLinkConstraintSetMx();
void finishLoadedObjecthclStandardLinkConstraintSetMx(void* apObject);
void cleanupLoadedObjecthclStandardLinkConstraintSetMx(void* apObject);

void init_hclStandardLinkConstraintSetMxTypeInfo()
{
	void* pType = getVtablehclStandardLinkConstraintSetMx();
	hclStandardLinkConstraintSetMxTypeInfo = "hclStandardLinkConstraintSetMx";
	hclStandardLinkConstraintSetMxTypeInfo_m_scopedName = "!hclStandardLinkConstraintSetMx";
	hclStandardLinkConstraintSetMxTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclStandardLinkConstraintSetMx;
	hclStandardLinkConstraintSetMxTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclStandardLinkConstraintSetMx;
	hclStandardLinkConstraintSetMxTypeInfo_m_vtable = pType;
	hclStandardLinkConstraintSetMxTypeInfo_m_size = 0x40;
}
