// Functions of Scaleform/render/Render_TextPrimitiveBundle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <xlocale>
#include "BSTArray.h"
#include "shared/ArrayData.h"
#include "shared/Matrix3x4.h"
#include "shared/ObjectSlot.h"

// @f4 0x142477900  Scaleform/kernel/sf_allocator.h:80
namespace ns_Scaleform_ConstructAlt_Ptr {
void Scaleform_RefCountImpl_AddRef(void* object);

struct HandleSlot
{
    void* value;
};

HandleSlot* Scaleform_ConstructAlt_Ptr(HandleSlot* p, HandleSlot* source)
{
    if (p != nullptr)
    {
        if (source->value != nullptr)
            Scaleform_RefCountImpl_AddRef(source->value);

        p->value = source->value;
        return p;
    }

    return nullptr;
}
}   // namespace ns_Scaleform_ConstructAlt_Ptr

// @f4 0x142477960  Scaleform/kernel/sf_allocator.h:119
void Scaleform_RefCountImpl_Release(void* object);

void Scaleform_DestructArray(void** items, uint64_t count)
{
    if (count == 0)
        return;
    void** cursor = items;
    do {
        void* item = *cursor;
        if (item != 0)
            Scaleform_RefCountImpl_Release(item);
        cursor += 1;
        --count;
    } while (count != 0);
}

// @f4 0x1424779b0  Scaleform/kernel/SF_RefCount.h:402
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_TextLayerPrimitive_ctor_Render_TextPrimitiveBundle(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}

// @f4 0x1424779f0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_TextLayerPrimitive_ctor_Render_TextPrimitiveBundle_2 {
struct Resource;

struct ResourceReference
{
    Resource* resource;
};

void Scaleform_RefCountImpl_AddRef(Resource* resource);

ResourceReference* Scaleform_Ptr_Scaleform_Render_TextLayerPrimitive_ctor_Render_TextPrimitiveBundle_2(ResourceReference* result, Resource* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    result->resource = pobj;
    return result;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TextLayerPrimitive_ctor_Render_TextPrimitiveBundle_2

// @f4 0x142477a60  Scaleform/render/Render_TextPrimitiveBundle.cpp:696
namespace ns_Scaleform_Render_SortKey_ctor_SortKeyTextType {
// A sort key keeps a pointer to its text-type implementation and an opaque data word.
struct SortKeyVtable {
    void* reserved;
    void (*initialize)(void* object, int flags);
};

struct SortKeyInterface {
    SortKeyVtable* vtable;
};

struct SortKey {
    SortKeyInterface* pImpl;
    void* Data;
};

extern SortKeyInterface Scaleform_Render_SKI_TextPrimitive_Instance;
extern SortKeyInterface Scaleform_Render_SKI_TextPrimitive_Instance3D;

// src: PC_PDB_2019 0x142477a60
SortKey* Scaleform_Render_SortKey_ctor_SortKeyTextType(SortKey* self, int textType, bool is3D) {
    self->Data = nullptr;
    if (!is3D) {
        self->pImpl = &Scaleform_Render_SKI_TextPrimitive_Instance;
        Scaleform_Render_SKI_TextPrimitive_Instance.vtable->initialize(&Scaleform_Render_SKI_TextPrimitive_Instance, 0);
    } else {
        self->pImpl = &Scaleform_Render_SKI_TextPrimitive_Instance3D;
        Scaleform_Render_SKI_TextPrimitive_Instance3D.vtable->initialize(&Scaleform_Render_SKI_TextPrimitive_Instance3D, 0);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_SortKey_ctor_SortKeyTextType

// @f4 0x142477ac0  Scaleform/render/Render_TextPrimitiveBundle.h:53
// The engine's refcount-base constructor at +0x00 (called, not inlined).
// src: traced callee
extern "C" void Scaleform_Render_Primitive_ctor(void* self, void* a2, void* a3);

// The primary base: the refcounted core object; its first slot holds the
// primary interface table.  src: reasoned name
struct RefCountedCore {
    void* table;     // 0x00
    uint64_t pad08;  // 0x08

    RefCountedCore(void* a, void* b) { Scaleform_Render_Primitive_ctor(this, a, b); }
};

// The secondary base at +0x10: its first slot holds the secondary interface
// table and its int member sits at +0x50 (absolute +0x60).
// src: reasoned name (layout from the constructor's stores)
struct InterfaceBase {
    void* table;           // 0x00 (absolute +0x10)
    uint8_t pad008[0x48];  // 0x08
    int value;             // 0x50 (absolute +0x60)

    InterfaceBase(int f) : value(f) {}
};

// The two interface tables the object installs.  The primary table's first
// entry is the deleting destructor at 0x142477e30; the secondary table holds
// the adjustor thunk at 0x142477da4.  src: reasoned name (constructor targets)
extern "C" void* Scaleform_Render_TextLayerPrimitive_vftable_RefCountBase;
extern "C" void* Scaleform_Render_TextLayerPrimitive_vftable_RenderQueueItem;

// Installs both interface tables into the object's two slots, after the
// refcount core and the interface base are initialized.
// src: reasoned name
struct InterfaceInstaller {
    InterfaceInstaller(RefCountedCore* primary, InterfaceBase* secondary)
    {
        primary->table = &Scaleform_Render_TextLayerPrimitive_vftable_RefCountBase;
        secondary->table = &Scaleform_Render_TextLayerPrimitive_vftable_RenderQueueItem;
    }
};

// The 0x80-byte object built by the factory at 0x142478ad0: the two bases,
// then three pointer fields at +0x68.  src: reasoned name
struct BuiltObject : RefCountedCore, InterfaceBase, InterfaceInstaller {
    void* field68;  // 0x68
    void* field70;  // 0x70
    void* field78;  // 0x78

    BuiltObject(void* a, int f, void* b);
};

// Builds the object: core constructor with the two pointers, the interface
// base's int, both interface tables, then the three null fields.
// src: reasoned name
BuiltObject::BuiltObject(void* a, int f, void* b)
    : RefCountedCore(a, b), InterfaceBase(f),
      InterfaceInstaller(this, this),
      field68(NULL), field70(NULL), field78(NULL)
{
}

// @f4 0x142477b10  Scaleform/render/Render_TextPrimitiveBundle.cpp:399
namespace ns_Scaleform_Render_TextPrimitiveBundle_ctor {
struct TextPrimitiveBundle;

struct TextPrimitiveBundle
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x8];
    unsigned char m30; // +0x30
    uint8_t pad31[0x3];
    int m34; // +0x34
    void* m38; // +0x38
    void* m40; // +0x40
    uint8_t pad48[0x10];
    void* m58; // +0x58
};

extern unsigned char Scaleform_Render_Bundle_vftable[];
extern unsigned char Scaleform_Render_TextPrimitiveBundle_vftable_Bundle[];
extern unsigned char Scaleform_Render_TextPrimitiveBundle_vftable_RenderQueueItem[];
void Scaleform_Render_Bundle_UpdateChain(TextPrimitiveBundle*, int);

TextPrimitiveBundle* Scaleform_Render_TextPrimitiveBundle_ctor(TextPrimitiveBundle* apArg1)
{
    apArg1->m8 = 1;
    (&apArg1->m0)[0] = Scaleform_Render_Bundle_vftable;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    (&apArg1->m20)[0] = 0;
    apArg1->m30 = 1;
    apArg1->m34 = 0;
    Scaleform_Render_Bundle_UpdateChain(apArg1, 0);
    apArg1->m30 = 1;
    (&apArg1->m0)[0] = Scaleform_Render_TextPrimitiveBundle_vftable_Bundle;
    apArg1->m38 = Scaleform_Render_TextPrimitiveBundle_vftable_RenderQueueItem;
    (&apArg1->m40)[0] = 0;
    apArg1->m58 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_TextPrimitiveBundle_ctor

// @f4 0x142477b80  Scaleform/render/render_containers.h:1222
namespace ns_Scaleform_Render_ArrayReserveLH_Mov_dtor {
extern void* Scaleform_Memory_pGlobalHeap;

struct MemoryHeap {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* arg);
};

struct InlineRefHandle {
    uint64_t count;
    union {
        void* inlineItems[2];
        struct {
            void** items;
        } heap;
    };
};

void Scaleform_RefCountImpl_Release(void* item);

void Scaleform_Render_ArrayReserveLH_Mov_dtor(InlineRefHandle* container)
{
    uint64_t count = container->count;
    void** items = count > 2 ? container->heap.items : container->inlineItems;

    while (count != 0) {
        if (*items != 0)
            Scaleform_RefCountImpl_Release(*items);
        items++;
        count--;
    }

    if (container->count > 2)
        ((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->unk60(container->heap.items);
}
}   // namespace ns_Scaleform_Render_ArrayReserveLH_Mov_dtor

// @f4 0x142477c30
namespace ns_Scaleform_Render_TextLayerPrimitive_dtor {
class MemoryHeap;
struct TextLayerPrimitive;

class MemoryHeap
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(unsigned __int64);
};

struct TextLayerPrimitive
{
	char pad00[0x68];
	unsigned __int64 u68;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_Primitive_dtor(TextLayerPrimitive*);

void Scaleform_Render_TextLayerPrimitive_dtor(TextLayerPrimitive* apThis)
{
	unsigned __int64 u682 = apThis->u68;
	Scaleform_Memory_pGlobalHeap->V12(u682);
	Scaleform_Render_Primitive_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_TextLayerPrimitive_dtor

// @f4 0x142477c60  Scaleform/render/Render_TextPrimitiveBundle.cpp:402
namespace ns_Scaleform_Render_TextPrimitiveBundle_dtor {
struct TextPrimitiveBundle;
struct MemoryHeap;

struct TextPrimitiveBundle
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x20];
    void* m38; // +0x38
    unsigned char m40; // +0x40
    uint8_t pad41[0x17];
    void* m58; // +0x58
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_RenderQueueItem_Interface_vftable[];
extern unsigned char Scaleform_Render_Bundle_vftable[];
extern unsigned char Scaleform_Render_TextPrimitiveBundle_vftable_Bundle[];
extern unsigned char Scaleform_Render_TextPrimitiveBundle_vftable_RenderQueueItem[];
void Scaleform_RefCountNTSImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_Render_ArrayReserveLH_Mov_dtor(void*);

void Scaleform_Render_TextPrimitiveBundle_dtor(TextPrimitiveBundle* apArg1)
{
    apArg1->m0 = Scaleform_Render_TextPrimitiveBundle_vftable_Bundle;
    apArg1->m38 = Scaleform_Render_TextPrimitiveBundle_vftable_RenderQueueItem;
    if (apArg1->m58 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m58);
    }
    Scaleform_Render_ArrayReserveLH_Mov_dtor(&apArg1->m40);
    apArg1->m38 = Scaleform_Render_RenderQueueItem_Interface_vftable;
    apArg1->m0 = Scaleform_Render_Bundle_vftable;
    Scaleform_Memory_pGlobalHeap->vf12((&apArg1->m10)[0]);
    Scaleform_RefCountNTSImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_TextPrimitiveBundle_dtor

// @f4 0x142477cd0  Scaleform/kernel/SF_RefCount.h:223
namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_67_operator_new {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070(uint64_t source, uint64_t object, uint32_t* code);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_67_operator_new(uint64_t sz, uint64_t adr)
{
    uint32_t code = 0x43;
    Scaleform_Memory_pGlobalHeap->unknown070(adr, sz, &code);
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_67_operator_new

// @f4 0x142477d00  Scaleform/kernel/SF_RefCount.h:462
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

uint64_t Scaleform_Ptr_Scaleform_Render_MaskPrimitive_operator_assign_Render_TextPrimitiveBundle(uint64_t self, uint64_t src)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    if (!(value1 == 0)) {
        Scaleform_RefCountImpl_Release(value1);
        *reinterpret_cast<uint64_t*>(self) = src;
        return self;
    }
    *reinterpret_cast<uint64_t*>(self) = src;
    return self;
}

// @f4 0x142477dc0
uint64_t operator_delete_BGSAIWorldLocation(uint64_t);
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

uint64_t Scaleform_Ptr_Scaleform_Render_TextLayerPrimitive_scalar_deleting_dtor(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value131 == 0)) {
        Scaleform_RefCountImpl_Release(value131);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        operator_delete_BGSAIWorldLocation(arg1);
    }
    return arg1;
}

// @f4 0x142477e00
namespace ns_Scaleform_Render_SKI_TextPrimitive_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_Render_SortKeyInterface_vftable;

struct SKI_TextPrimitive {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
SKI_TextPrimitive *Scaleform_Render_SKI_TextPrimitive_scalar_deleting_dtor(SKI_TextPrimitive *object, unsigned char flags)
{
    object->vftable = &Scaleform_Render_SortKeyInterface_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_Render_SKI_TextPrimitive_scalar_deleting_dtor

// @f4 0x142477e30
extern void* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_Primitive_dtor(void* pPrimitive);

void* Scaleform_Render_TextLayerPrimitive_scalar_deleting_dtor(void* pTextLayerPrimitive, uint32_t flags)
{
    void** pHeap = *(void***)Scaleform_Memory_pGlobalHeap;
    ((void (*)(void*, void*))pHeap[0x60 / 8])(Scaleform_Memory_pGlobalHeap, *(void**)((char*)pTextLayerPrimitive + 0x68));
    Scaleform_Render_Primitive_dtor(pTextLayerPrimitive);
    if (flags & 1)
    {
        pHeap = *(void***)Scaleform_Memory_pGlobalHeap;
        ((void (*)(void*, void*))pHeap[0x60 / 8])(Scaleform_Memory_pGlobalHeap, pTextLayerPrimitive);
    }
    return pTextLayerPrimitive;
}

// @f4 0x142477e80
namespace ns_Scaleform_Render_TextPrimitiveBundle_scalar_deleting_dtor {
class MemoryHeap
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
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_TextPrimitiveBundle_dtor(void* apThis);

void* Scaleform_Render_TextPrimitiveBundle_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_TextPrimitiveBundle_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_TextPrimitiveBundle_scalar_deleting_dtor

// @f4 0x142477ec0  Scaleform/render/Render_TextPrimitiveBundle.cpp:338
namespace ns_Scaleform_Render_TextLayerPrimitive_AddEntry {
namespace Scaleform
{
	typedef unsigned __int64 UPInt;

	struct ArrayDefaultPolicy
	{
		UPInt GetCapacity() const { return Capacity; }

		UPInt Capacity;
	};

	template <class T, int SID>
	struct AllocatorLH
	{
		static void Construct(void* p, const T& source) { ::new (p) T(source); }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase
	{
		typedef T ValueType;

		void Reserve(const void* pheapAddr, UPInt newCapacity);

		void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
		{
			UPInt oldSize = Size;
			if (newSize < oldSize)
			{
				if (newSize < (Policy.GetCapacity() >> 1))
				{
					Reserve(pheapAddr, newSize);
				}
			}
			else if (newSize > Policy.GetCapacity())
			{
				Reserve(pheapAddr, newSize + (newSize >> 2));
			}
			Size = newSize;
		}

		ValueType* Data;
		UPInt Size;
		SizePolicy Policy;
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
	{
		void PushBack(const T& val)
		{
			this->ResizeNoConstruct(this, this->Size + 1);
			Allocator::Construct(this->Data + this->Size - 1, val);
		}
	};

	template <class ArrayData>
	class ArrayBase
	{
	public:
		typedef typename ArrayData::ValueType ValueType;

		void PushBack(const ValueType& val) { Data.PushBack(val); }

		ArrayData Data;
	};

	template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
	class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
	{
	};

	namespace Render
	{
		class Mesh;
		class BundleEntry;

		class MatrixPoolImpl
		{
		public:
			class HMatrix
			{
			public:
				void* pHandle;
			};
		};

		class Primitive
		{
		public:
			unsigned int GetMeshCount() const { return static_cast<unsigned int>(MeshCount); }
			bool Insert(unsigned int index, Mesh* pmesh, const MatrixPoolImpl::HMatrix& m);

			unsigned char pad00[0x48];
			UPInt MeshCount;
			unsigned char pad50[0x60 - 0x50];
		};

		enum TextLayerType
		{
		};

		class TextLayerPrimitive : public Primitive
		{
		public:
			bool AddEntry(BundleEntry* e, Mesh* pmesh, const MatrixPoolImpl::HMatrix& m);

			TextLayerType Type;
			ArrayLH<BundleEntry*> Entries;
		};
	}
}

// src: PC_PDB_2019 0x142477ec0
bool Scaleform::Render::TextLayerPrimitive::AddEntry(BundleEntry* e, Mesh* pmesh, const MatrixPoolImpl::HMatrix& m)
{
	if (Insert(GetMeshCount(), pmesh, m))
	{
		Entries.PushBack(e);
		return true;
	}
	return false;
}
}   // namespace ns_Scaleform_Render_TextLayerPrimitive_AddEntry

// @f4 0x142477f60  Scaleform/render/render_containers.h:1292
namespace ns_Scaleform_Render_ArrayReserveLH_Mov_Clear {
extern void* Scaleform_Memory_pGlobalHeap;

struct MemoryHeap {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* arg);
};

struct InlineRefHandle {
    uint64_t count;
    union {
        void* inlineItems[2];
        struct {
            void** items;
        } heap;
    };
};

void Scaleform_RefCountImpl_Release(void* item);

void Scaleform_Render_ArrayReserveLH_Mov_Clear(InlineRefHandle* container)
{
    uint64_t count = container->count;
    void** items = count > 2 ? container->heap.items : container->inlineItems;

    while (count != 0) {
        if (*items != 0)
            Scaleform_RefCountImpl_Release(*items);
        items++;
        count--;
    }

    if (container->count > 2)
        ((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->unk60(container->heap.items);

    container->count = 0;
}
}   // namespace ns_Scaleform_Render_ArrayReserveLH_Mov_Clear

// @f4 0x142477fe0  Scaleform/kernel/SF_RefCount.h:521
void Scaleform_RefCountImpl_Release(void* object);

void Scaleform_Ptr_Scaleform_Render_MaskPrimitive_Clear(ObjectSlot* slot)
{
    void* object = slot->object;
    if (object)
        Scaleform_RefCountImpl_Release(object);
    slot->object = 0;
}

// @f4 0x142478010  Scaleform/render/Render_TextPrimitiveBundle.h:80
namespace ns_Scaleform_Render_TextPrimitiveBundle_Draw {
struct TextPrimitiveBundle {
    char pad[0x38];
    char member;            // 0x38
};

struct Pair {
    Pair(void* p) : first(p), second(0) {}
    void* first;
    void* second;
};

struct HAL {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void Accept(Pair* pair);     // slot 33
};

void Scaleform_Render_TextPrimitiveBundle_Draw(TextPrimitiveBundle* source, HAL* hal) {
    Pair pair(source ? &source->member : 0);
    hal->Accept(&pair);
}
}   // namespace ns_Scaleform_Render_TextPrimitiveBundle_Draw

// @f4 0x142478050  Scaleform/render/Render_TextPrimitiveBundle.cpp:679
struct Obj_V {
    char pad_0[0x38];
    char field_38;
};

struct Obj_A {
    char pad_0[0x28];
    Obj_V *p28;
};

struct Obj_B;

struct Obj_StackArg {
    void *p0;
    void *p8;
};

struct Obj_BVtbl {
    char pad_0[0x108];
    void (*fn108)(Obj_B *, Obj_StackArg *);
};

struct Obj_B {
    Obj_BVtbl *vtbl;
};

struct Obj_C {
    char pad_0[0x50];
    Obj_B *p50;
};

void Scaleform_Render_SKI_TextPrimitive_DrawBundleEntry(void *self, void *a2, Obj_A *p, Obj_C *r)
{
    Obj_V *v = p->p28;
    if (v) {
        Obj_B *obj = r->p50;
        Obj_StackArg arg;
        arg.p0 = &v->field_38;
        Obj_BVtbl *vtbl = obj->vtbl;
        arg.p8 = 0;
        vtbl->fn108(obj, &arg);
    }
}

// @f4 0x142478090  Scaleform/render/Render_TextPrimitiveBundle.cpp:267
namespace ns_Scaleform_Render_TextEmitBuffer_EmitPrimitive {
struct Element
{
    char unk00[0x60];
    int32_t kind;
};

struct TextPrimitiveBundle
{
    char unk00[0x40];
    uint64_t count;
    Element** data;
    uint64_t unk50;
    void* unk58;
};

struct TextPrepareBuffer
{
    void* unk00;
    char unk08[0x20];
    uint64_t position;
    char unk30[0x10];
    uint64_t PPBuffer_pItem;
};

struct TextEmitBuffer
{
    void* unk00;
    TextPrimitiveBundle* container;
    uint64_t index;
    int32_t phase;
    uint64_t PEBuffer_pItem;
};

struct HAL
{
    void** vtbl;
};

typedef void (*CallbackStartMethod)(HAL* self, void* context);
typedef void (*CallbackMethod)(HAL* self);

extern "C" void Scaleform_Render_Primitive_emitToHAL(Element* element, Element* owner, uint64_t* context, uint64_t* result, HAL* callback);

void Scaleform_Render_TextEmitBuffer_EmitPrimitive(TextEmitBuffer* state, TextPrepareBuffer* prepareBuffer, HAL* hal)
{
    uint64_t bound;
    bool finished = true;
    if (state->unk00 != prepareBuffer->unk00) {
        bound = state->container->count;
    } else {
        bound = prepareBuffer->position;
        if (bound < state->container->count) {
            ++bound;
            finished = false;
        }
    }

    if (state->index < bound) {
        do {
            TextPrimitiveBundle* container = state->container;
            Element** elements;
            if (container->count > 2)
                elements = container->data;
            else
                elements = (Element**)&container->data;

            Element* element = elements[state->index];
            int32_t kind = element->kind;
            if (kind >= 11) {
                if (kind == 11) {
                    if (state->phase == 0 && container->unk58 != 0) {
                        ((CallbackStartMethod)hal->vtbl[0x24])(hal, container->unk58);
                        state->phase = 1;
                    }
                } else if (state->phase == 1) {
                    ((CallbackMethod)hal->vtbl[0x25])(hal);
                    state->phase = 2;
                }
            }
            Scaleform_Render_Primitive_emitToHAL(element, element, &prepareBuffer->PPBuffer_pItem, &state->PEBuffer_pItem, hal);
            ++state->index;
        } while (state->index < bound);
    }

    if (finished) {
        if (state->phase != 0) {
            ((CallbackMethod)hal->vtbl[0x26])(hal);
            state->phase = 0;
        }
        state->unk00 = 0;
    } else {
        --state->index;
    }
}
}   // namespace ns_Scaleform_Render_TextEmitBuffer_EmitPrimitive

// @f4 0x1424781d0  Scaleform/render/Render_TextPrimitiveBundle.cpp:464
namespace ns_Scaleform_Render_TextPrimitiveBundle_EmitToHAL {
class TextPrimitiveBundle;

struct OwnerBase0
{
    virtual ~OwnerBase0();

    uint8_t unk08[0x30];
};

struct RenderQueueProcessor;

class OwnerInterface
{
public:
    virtual ~OwnerInterface();
    virtual void Scaleform_Render_TextPrimitiveBundle_EmitToHAL(const void* key, RenderQueueProcessor* context);
};

class TextPrimitiveBundle : public OwnerBase0, public OwnerInterface
{
public:
    virtual void Scaleform_Render_TextPrimitiveBundle_EmitToHAL(const void* key, RenderQueueProcessor* context);
};

// Per-key cache of the owner being drawn.
struct TextEmitBuffer
{
    const void* key;
    TextPrimitiveBundle* owner;
    void* unk10;
    uint32_t unk18;
    void* unk20;
};

struct RenderQueueProcessor
{
    void* unk00;
    uint8_t unk08[0x28];
    uint32_t skip;
    uint8_t unk34[0x14];
    uint8_t unk48[0xc0];
    TextEmitBuffer cache;
};

void Scaleform_Render_TextEmitBuffer_EmitPrimitive(TextEmitBuffer* cache, void* data, void* first);

void TextPrimitiveBundle::Scaleform_Render_TextPrimitiveBundle_EmitToHAL(const void* item, RenderQueueProcessor* qp)
{
    if (qp->skip != 0)
        return;
    TextEmitBuffer& cache = qp->cache;
    void* data = qp->unk48;
    if (item != cache.key)
    {
        cache.key = item;
        cache.owner = this;
        cache.unk10 = 0;
        cache.unk18 = 0;
        cache.unk20 = 0;
    }
    Scaleform_Render_TextEmitBuffer_EmitPrimitive(&cache, data, qp->unk00);
}
}   // namespace ns_Scaleform_Render_TextPrimitiveBundle_EmitToHAL

// @f4 0x142478210  Scaleform/render/Render_TextPrimitiveBundle.cpp:131
namespace ns_Scaleform_Render_TextEmitBuffer_EndEmitting {
struct TextEmitBuffer {
    void* m_value;
    void EndEmitting();
};

void TextEmitBuffer::EndEmitting() { m_value = 0; }
}   // namespace ns_Scaleform_Render_TextEmitBuffer_EndEmitting

// @f4 0x142478220  Scaleform/render/render_containers.h:1144
void* Scaleform_Render_ArrayReserveLH_Mov_GetAllocSize(void* p)
{
    return (void*)(((size_t)p + 3) & ~((size_t)3));
}

// @f4 0x142478230  Scaleform/render/render_containers.h:1301
uint64_t Scaleform_Render_ArrayReserveLH_Mov_GetBuffer_Ptr(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    if (!(value1 <= 2)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        return value2;
    }
    return self + 0x8;
}

// @f4 0x142478240  Scaleform/render/Render_TextMeshProvider.h:430
namespace ns_Scaleform_Render_TextMeshProvider_GetBundle {
struct TextMeshProvider {
    char m_pad_0x0[0x90];
    void* m_value;
    void* GetBundle();
};

void* TextMeshProvider::GetBundle() { return m_value; }
}   // namespace ns_Scaleform_Render_TextMeshProvider_GetBundle

// @f4 0x142478250  Scaleform/render/Render_Queue.h:157
// Wrapper around a single pointer.
struct PointerHolder
{
    void* pointer;

    void* Scaleform_Render_RQEmitBuffer_GetItem() const;
};

// Returns the held pointer.
void* PointerHolder::Scaleform_Render_RQEmitBuffer_GetItem() const
{
    return pointer;
}

// @f4 0x142478260  Scaleform/render/render_containers.h:1299
__int64 Scaleform_Render_ArrayReserveLH_Mov_GetSize_Ptr(const __int64* value)
{
    return *value;
}

// @f4 0x142478270  Scaleform/render/render_containers.h:1240
namespace ns_Scaleform_Render_ArrayReserveLH_Mov_InsertAt {
struct Obj { void* field; };

Obj* Scaleform_Render_ArrayReserveLH_Mov_insertSpot_Ptr(void* a, void* b) throw();
void Scaleform_RefCountImpl_AddRef(void* p) throw();

bool Scaleform_Render_ArrayReserveLH_Mov_InsertAt(void* a, void* index, void** val)
{
    Obj* slot = Scaleform_Render_ArrayReserveLH_Mov_insertSpot_Ptr(a, index);
    if (slot) {
        if (*val)
            Scaleform_RefCountImpl_AddRef(*val);
        slot->field = *val;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_ArrayReserveLH_Mov_InsertAt

// @f4 0x1424782c0  Scaleform/render/Render_TextPrimitiveBundle.cpp:406
void Scaleform_Render_Bundle_InsertEntry();

void Scaleform_Render_TextPrimitiveBundle_InsertEntry(void)
{
    Scaleform_Render_Bundle_InsertEntry();
    return;
}

// @f4 0x1424782d0  Scaleform/render/Render_TextMeshProvider.h:427
// Object whose only known field is the 64-bit counter at 0x88.
struct Unk {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    unsigned __int64 unk88;
};

static_assert(offsetof(Unk, unk88) == 0x88, "counter must sit at 0x88");

// Increments the counter at 0x88.
void Scaleform_Render_TextMeshProvider_Pin(Unk* object)
{
    ++object->unk88;
}

// @f4 0x1424782e0  Scaleform/render/Render_TextPrimitiveBundle.cpp:373
namespace ns_Scaleform_Render_TextLayerPrimitive_PinEntryBatches {
namespace Scaleform {
namespace Render {

class TextMeshProvider {
public:
    uint64_t Slot00;
    uint64_t Slot08;
    uint64_t Slot10;
    uint64_t Slot18;
    uint64_t Slot20;
    uint64_t Slot28;
    uint64_t Slot30;
    uint64_t Slot38;
    uint64_t Slot40;
    uint64_t Slot48;
    uint64_t Slot50;
    uint64_t Slot58;
    uint64_t Slot60;
    uint64_t Slot68;
    uint64_t Slot70;
    uint64_t Slot78;
    uint64_t Slot80;
    uint64_t PinCount;
};

struct TreeCacheText {
    TextMeshProvider* GetMeshProvider();
};

struct BundleEntry {
    BundleEntry* pNextPattern;
    BundleEntry* pChain;
    uint16_t ChainHeight;
    uint16_t IndexHint;
    uint32_t Reserved0;
    void* Key0;
    void* Key1;
    void* pBundle;
    void* Reserved30;
    TreeCacheText* pSourceNode;
};

struct Primitive {
    void* Slot00;
    void* Slot08;
    void* Slot10;
    void* Slot18;
    void* Slot20;
    void* Slot28;
    void* Slot30;
    void* Slot38;
    void* Slot40;
    void* Slot48;
    void* Slot50;
    void* Slot58;
};

struct TextLayerPrimitive : Primitive {
    int Type;
    int Reserved64;
    BundleEntry** Data;
    uint64_t Size;
    uint64_t Capacity;

    void PinEntryBatches();
};

// src: PC_PDB_2019 0x1424782e0
void TextLayerPrimitive::PinEntryBatches()
{
    for (uint64_t i = 0; i < Size; ++i) {
        BundleEntry* entry = Data[i];
        TreeCacheText* node = entry->pSourceNode;
        TextMeshProvider* provider = node->GetMeshProvider();
        ++provider->PinCount;
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TextLayerPrimitive_PinEntryBatches

// @f4 0x142478330  Scaleform/render/Render_TextPrimitiveBundle.cpp:453
extern uint64_t Scaleform_Render_TextPrepareBuffer_ProcessPrimitive(uint64_t, uint64_t);
extern void Scaleform_Render_TextPrimitiveBundle_startPrimitive(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_Render_TextPrimitiveBundle_Prepare(int64_t self,int64_t item,int64_t qp,uint8_t waitForCache)
{
  uint64_t processPrimitive;

  if (*(int *)(qp + 0x2c) != 0) {
    return 0;
  }
  if (item != *(int64_t *)(qp + 0x48)) {
    Scaleform_Render_TextPrimitiveBundle_startPrimitive((uint64_t)(self + -0x38), (uint64_t)(item), (uint64_t)(qp + 0x48), (uint64_t)(qp));
  }
  processPrimitive = Scaleform_Render_TextPrepareBuffer_ProcessPrimitive((uint64_t)(qp + 0x48), (uint64_t)(waitForCache));
  return processPrimitive;
}

// @f4 0x142478380  Scaleform/render/Render_TextPrimitiveBundle.cpp:221
namespace ns_Scaleform_Render_TextPrepareBuffer_ProcessPrimitive {
namespace Scaleform { namespace Render {

class HAL;
class MeshCache;
class TreeCacheText;
class TextPrepareBuffer;
class RenderQueueItem {
public:
    enum QIPrepareResult { QIP_Done, QIP_NeedCache };
};
class RQPrepareBuffer {
    RenderQueueItem* pItem;
public:
    void SetItem(RenderQueueItem* item) { pItem = item; }
};
class PrimitivePrepareBuffer : public RQPrepareBuffer {};
class PrimitiveEmitBuffer;
class TextEmitBuffer {
public:
    PrimitiveEmitBuffer* GetPrimitiveBuffer()
    {
        return reinterpret_cast<PrimitiveEmitBuffer*>(reinterpret_cast<char*>(this) + 0x20);
    }
};
class Primitive {
    friend class TextPrepareBuffer;
protected:
    RenderQueueItem::QIPrepareResult prepare(void* data, PrimitivePrepareBuffer* prepareBuffer,
                                             PrimitiveEmitBuffer* emitBuffer, HAL* hal,
                                             MeshCache* cache, bool waitForCache);
};
class TextLayerPrimitive : public Primitive {};

template<class T, size_t InlineCapacity> class ArrayReserveLH_Mov {
    size_t Size;
    union {
        T Inline[InlineCapacity];
        T* Dynamic;
    } Data;
public:
    size_t GetSize() const { return Size; }
    const T& operator[](size_t index) const
    {
        return (Size > InlineCapacity ? Data.Dynamic : Data.Inline)[index];
    }
};

class TextPrimitiveBundle {
    friend class TextPrepareBuffer;
    void clearBatchLayers();
    void unpinLayerBatches(); // Unpin all layer batches.

    const ArrayReserveLH_Mov<TextLayerPrimitive*, 2>& GetLayers() const
    {
        return *reinterpret_cast<const ArrayReserveLH_Mov<TextLayerPrimitive*, 2>*>(
            this + 0x40);
    }
};

class TextPrepareBuffer : public RQPrepareBuffer {
    TextEmitBuffer* pEmitBuffer;
    HAL* pHal;
    MeshCache* pCache;
    TextPrimitiveBundle* pBundle;
    size_t ProcessingLayer;
    bool LayersPinned;
    bool LayersFinished;
    TreeCacheText* pRemainingTextFields;
    PrimitivePrepareBuffer PPBuffer;

    void addTextFieldLayers(bool start);
public:
    RenderQueueItem::QIPrepareResult ProcessPrimitive(bool waitForCache);
};

// src: reasoned from the registered method and text queue call sites
RenderQueueItem::QIPrepareResult TextPrepareBuffer::ProcessPrimitive(bool waitForCache)
{
    if (LayersFinished) {
        PPBuffer.SetItem(nullptr);
        pBundle->clearBatchLayers();
        addTextFieldLayers(false);
        LayersFinished = false;
        ProcessingLayer = 0;
    }
    for (; ProcessingLayer < pBundle->GetLayers().GetSize(); ++ProcessingLayer) {
        TextLayerPrimitive* layer = pBundle->GetLayers()[ProcessingLayer];
        if (layer->prepare(layer, &PPBuffer, pEmitBuffer->GetPrimitiveBuffer(), pHal, pCache,
                           waitForCache) == RenderQueueItem::QIP_NeedCache)
            return RenderQueueItem::QIP_NeedCache;
    }
    if (LayersPinned) {
        pBundle->unpinLayerBatches();
        LayersPinned = false;
    }
    if (pRemainingTextFields) {
        LayersFinished = true;
        return RenderQueueItem::QIP_NeedCache;
    }
    return RenderQueueItem::QIP_Done;
}

}}
}   // namespace ns_Scaleform_Render_TextPrepareBuffer_ProcessPrimitive

// @f4 0x142478490  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_BundleEntry {
void Scaleform_ArrayDataBase_Reserve_BundleEntry(void* obj, void* array, uint64_t newCapacity);

struct GrowableArray {
    void** data;        // +0x00
    uint64_t count;     // +0x08
    uint64_t capacity;  // +0x10
};

static inline void Resize(GrowableArray* array, uint64_t newCount)
{
    if (newCount < array->count) {
        if (newCount < (array->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_BundleEntry(array, array, newCount);
        }
    } else if (newCount > array->capacity) {
        Scaleform_ArrayDataBase_Reserve_BundleEntry(array, array, newCount + (newCount >> 2));
    }
    array->count = newCount;
}

void Scaleform_ArrayData_PushBack_BundleEntry(GrowableArray* array, void** val)
{
    Resize(array, array->count + 1);
    void** slot = &array->data[array->count - 1];
    if (slot != 0) {
        *slot = *val;
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_BundleEntry

// @f4 0x142478510  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_BundleEntry {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void* memmove_2(void* destination, const void* source, uint64_t size);

void Scaleform_ArrayBase_RemoveAt_BundleEntry(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint64_t* elements = object->elements;
            if (elements != NULL)
            {
                MemoryHeap* allocator = Scaleform_Memory_pGlobalHeap;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint64_t* elements = object->elements;
        memmove_2(elements + index, elements + index + 1, (count - index) * 8 - 8);
        --object->count;
    }
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_BundleEntry

// @f4 0x142478590  Scaleform/render/render_containers.h:1261
namespace ns_Scaleform_Render_ArrayReserveLH_Mov_RemoveAt_Ptr {
void* memmove_2(void* destination, const void* source, unsigned __int64 size);   // CRT memmove

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* apMemory);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
class RefCountVImpl;
}
void Scaleform_RefCountImpl_Release(Scaleform::RefCountVImpl* p);   // Scaleform::RefCountVImpl::Release

namespace Scaleform
{

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            Scaleform_RefCountImpl_Release((RefCountVImpl*)pObject);
    }
    C* pObject;
};

namespace Render
{

struct TextLayerPrimitive;

template <class T, int N>
class ArrayReserveLH_Mov
{
public:
    void RemoveAt(unsigned __int64 index);

    struct AllocData
    {
        T* pData;
        T* pHeapSave;   // second word of the inline buffer
    };

    unsigned __int64 Size;
    AllocData AD;

    T* GetDataPtr() { return (Size <= N) ? (T*)&AD : AD.pData; }
};

// src: PC_PDB_2019 0x142478590
template <class T, int N>
void ArrayReserveLH_Mov<T, N>::RemoveAt(unsigned __int64 index)
{
    T* data;
    if (Size > N)
        data = AD.pData;
    else
        data = (T*)&AD;
    T* p = data + index;
    p->~T();
    memmove_2(p, p + 1, (Size - index - 1) * sizeof(T));
    --Size;
    if (Size == N)
    {
        AllocData* heap = (AllocData*)AD.pData;
        AD = *heap;
        Scaleform_Memory_pGlobalHeap->Free(heap);
    }
}

template class ArrayReserveLH_Mov<Ptr<TextLayerPrimitive>, 2>;

}
}
}   // namespace ns_Scaleform_Render_ArrayReserveLH_Mov_RemoveAt_Ptr

// @f4 0x142478800  Scaleform/render/Render_TextPrimitiveBundle.cpp:348
namespace ns_Scaleform_Render_TextLayerPrimitive_RemoveEntry {
// memmove import thunk (unnamed in the symbol map)
extern "C" void* memmove_2(void* dest, const void* src, unsigned __int64 count);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
        virtual void VirtualSlot13();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info);
    };

    // Memory::pGlobalHeap
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    template <class T, int SID>
    struct AllocatorLH
    {
        static void* Alloc(const void* pheapAddr, UPInt size)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, AllocInfo(SID));
        }
        static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
        static void Construct(T* p, const T& src) { ::new (p) T(src); }
        static bool IsMovable() { return true; }
        static void Destruct(T* p) { p->~T(); }
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    struct ArrayDefaultPolicy
    {
        enum { Granularity = 4 };

        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }
        bool NeverShrinking() const { return false; }

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;
        typedef Allocator AllocatorType;

        void Reserve(const void* pheapAddr, UPInt newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
                return;
            if (newCapacity == 0)
            {
                if (Data)
                {
                    Allocator::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                UPInt gran = SizePolicy::Granularity;
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    if (Allocator::IsMovable())
                    {
                        Data = static_cast<T*>(Allocator::Realloc(Data, sizeof(T) * newCapacity));
                    }
                    else
                    {
                        T* newData = static_cast<T*>(Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity));
                        UPInt i, s;
                        s = (Size < newCapacity) ? Size : newCapacity;
                        for (i = 0; i < s; ++i)
                        {
                            Allocator::Construct(&newData[i], Data[i]);
                            Allocator::Destruct(&Data[i]);
                        }
                        for (i = s; i < Size; ++i)
                            Allocator::Destruct(&Data[i]);
                        Allocator::Free(Data);
                        Data = newData;
                    }
                }
                else
                    Data = static_cast<T*>(Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity));
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                Allocator::DestructArray(Data + newSize, oldSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(this, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(this, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        ~ArrayDataBase()
        {
            Allocator::DestructArray(Data, Size);
            Allocator::Free(Data);
        }

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        void Resize(UPInt newSize) { this->ResizeNoConstruct(newSize); }
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        ValueType& operator[](UPInt index) { return Data.Data[index]; }
        void Clear() { Data.Resize(0); }

        void RemoveAt(UPInt index)
        {
            if (Data.Size == 1)
            {
                Clear();
            }
            else
            {
                ArrayData::AllocatorType::Destruct(Data.Data + index);
                memmove_2(Data.Data + index, Data.Data + index + 1, (Data.Size - 1 - index) * sizeof(ValueType));
                --Data.Size;
            }
        }

        ArrayData Data;
    };
}

namespace Scaleform
{
    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    };

    namespace Render
    {
        class BundleEntry;

        enum TextLayerType
        {
            TextLayer_Background
        };

        class Primitive
        {
        public:
            void Remove(unsigned index, unsigned count);

            void* unk00[12];
        };

        struct TextLayerPrimitive : public Primitive
        {
            bool RemoveEntry(BundleEntry* e);

            TextLayerType Type;
            ArrayLH<BundleEntry*> Entries;
        };

        // src: PC_PDB_2019 0x142478800
        bool TextLayerPrimitive::RemoveEntry(BundleEntry* e)
        {
            for (UPInt i = 0; i < Entries.GetSize(); i++)
            {
                if (Entries[i] == e)
                {
                    Entries.RemoveAt(i);
                    Remove((unsigned)i, 1);
                    i--;
                }
            }
            return false;
        }
    }
}
}   // namespace ns_Scaleform_Render_TextLayerPrimitive_RemoveEntry

// @f4 0x142478900  Scaleform/render/Render_TextPrimitiveBundle.cpp:159
namespace ns_Scaleform_Render_TextPrepareBuffer_StartPrimitive {
struct HAL
{
    virtual void unk00(); virtual void unk01(); virtual void unk02(); virtual void unk03(); virtual void unk04();
    virtual void unk05(); virtual void unk06(); virtual void unk07(); virtual void unk08(); virtual void unk09();
    virtual void unk0A(); virtual void unk0B(); virtual void unk0C(); virtual void unk0D(); virtual void unk0E();
    virtual void unk0F(); virtual void unk10(); virtual void unk11(); virtual void unk12(); virtual void unk13();
    virtual void unk14(); virtual void unk15(); virtual void unk16(); virtual void unk17(); virtual void unk18();
    virtual void unk19(); virtual void unk1A(); virtual void unk1B(); virtual void unk1C(); virtual void unk1D();
    virtual void unk1E(); virtual void unk1F(); virtual void unk20(); virtual void unk21(); virtual void unk22();
    virtual void unk23(); virtual void unk24(); virtual void unk25(); virtual void unk26(); virtual void unk27();
    virtual void unk28(); virtual void unk29(); virtual void unk2A(); virtual void unk2B(); virtual void unk2C();
    virtual void unk2D(); virtual void unk2E(); virtual void unk2F(); virtual void unk30(); virtual void unk31();
    virtual void unk32(); virtual void unk33(); virtual void unk34(); virtual void unk35(); virtual void unk36();
    virtual void unk37(); virtual void unk38(); virtual void unk39(); virtual void unk3A(); virtual void unk3B();
    virtual void unk3C(); virtual void unk3D();
    virtual void* GetData(); // slot 62
};

struct TextPrepareBuffer
{
    void Scaleform_Render_TextPrepareBuffer_StartPrimitive(void* a, void* c, void* d, void* b, HAL* source);
    void Scaleform_Render_TextPrepareBuffer_addTextFieldLayers(bool start); // starts the request

    void*             a;      // 0x00
    void*             b;      // 0x08
    HAL* source; // 0x10
    void*             data;   // 0x18
    void*             c;      // 0x20
    uint64_t          unk28;  // 0x28
    uint16_t          unk30;  // 0x30
    uint8_t           unk32[6];
    void*             d;      // 0x38
    uint64_t          unk40;  // 0x40
};

// Sets up the request from the arguments and the source's data, then starts it.
void TextPrepareBuffer::Scaleform_Render_TextPrepareBuffer_StartPrimitive(void* item, void* bundle, void* remainingTextFields, void* emitBuffer, HAL* hal)
{
    this->a = item;
    this->b = emitBuffer;
    this->source = hal;
    data = hal->GetData();
    this->c = bundle;
    unk28 = 0;
    unk30 = 0;
    this->d = remainingTextFields;
    unk40 = 0;
    Scaleform_Render_TextPrepareBuffer_addTextFieldLayers(true);
}
}   // namespace ns_Scaleform_Render_TextPrepareBuffer_StartPrimitive

// @f4 0x142478980  Scaleform/render/Render_TextPrimitiveBundle.cpp:383
namespace ns_Scaleform_Render_TextLayerPrimitive_UnpinEntryBatches {
// Scaleform::Render::TreeCacheText::GetMeshProvider  // src: PDB 1.10.155
extern "C" struct TextMeshProvider* Scaleform_Render_TreeCacheText_GetMeshProvider(void* pSourceNode);

// Scaleform::Render::TextMeshProvider  // src: PDB 1.10.155
struct TextMeshProvider {
    char pad_00[0x88];
    unsigned __int64 PinCount;  // 0x88  // src: PDB 1.10.155
};

// Scaleform::Render::BundleEntry  // src: PDB 1.10.155
struct BundleEntry {
    char pad_00[0x38];
    void* pSourceNode;  // 0x38  // src: PDB 1.10.155
};

// Scaleform::ArrayData  // src: PDB 1.10.155
struct ArrayData {
    BundleEntry** Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
};

// Scaleform::ArrayLH  // src: PDB 1.10.155
struct ArrayLH {
    ArrayData Data;
};

// Scaleform::Render::TextLayerPrimitive  // src: PDB 1.10.155
struct TextLayerPrimitive {
    char pad_00[0x68];
    ArrayLH Entries;  // 0x68  // src: PDB 1.10.155
    void UnpinEntryBatches();
};

// Scaleform::Render::TextLayerPrimitive::UnpinEntryBatches  // src: PDB 1.10.155
void TextLayerPrimitive::UnpinEntryBatches()
{
    unsigned __int64 i = 0;
    while (i < Entries.Data.Size)
    {
        TextMeshProvider* meshProvider = Scaleform_Render_TreeCacheText_GetMeshProvider(Entries.Data.Data[i++]->pSourceNode);
        --meshProvider->PinCount;
    }
}
}   // namespace ns_Scaleform_Render_TextLayerPrimitive_UnpinEntryBatches

// @f4 0x1424789d0  Scaleform/render/Render_TextPrimitiveBundle.cpp:668
namespace ns_Scaleform_Render_SKI_TextPrimitive_UpdateBundleEntry {
struct BundleEntry {
    uint8_t unk00[0x28];
    void* field28;
};

struct MemoryHeap {
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* unk40();
    virtual void* unk48();
    virtual void* unk50();
    virtual void* unk58();
    virtual void* unk60();
    virtual void* unk68();
    virtual void* create(void* arg, uint32_t size, uint32_t* type);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void* Scaleform_Render_TextPrimitiveBundle_ctor(void* object);
void Scaleform_Render_BundleEntry_SetBundle(BundleEntry* target, void* value, uint32_t flags);
void Scaleform_RefCountNTSImpl_Release(void* object);

bool Scaleform_Render_SKI_TextPrimitive_UpdateBundleEntry(void* unused, void* arg, BundleEntry* target, void* tr)
{
    if (target->field28 == 0)
    {
        uint32_t type = 0x43;
        void* created = Scaleform_Memory_pGlobalHeap->create(tr, 0x60, &type);
        void* value;
        if (created)
            value = Scaleform_Render_TextPrimitiveBundle_ctor(created);
        else
            value = 0;

        Scaleform_Render_BundleEntry_SetBundle(target, value, 0);

        if (value)
            Scaleform_RefCountNTSImpl_Release(value);
    }

    return target->field28 != 0;
}
}   // namespace ns_Scaleform_Render_SKI_TextPrimitive_UpdateBundleEntry

// @f4 0x142478a60  Scaleform/render/Render_TextPrimitiveBundle.cpp:434
namespace ns_Scaleform_Render_TextPrimitiveBundle_UpdateMesh {
struct LinkManager;
struct LinkHandle;
struct LinkEntry;

// Per-item link state; the pair at 0x90 is cleared once the link is released.
struct LinkState
{
    uint8_t headerData[0x90];
    void* linkedObject;  // 0x90
    void* linkedData;    // 0x98
};

// Data block the item points at.
struct LinkData
{
    uint8_t headerData[0x70];
    LinkHandle* handle;  // 0x70
};

struct BundleEntry
{
    uint8_t headerData[0x38];
    LinkData* data;  // 0x38
};

bool Scaleform_Render_Bundle_findEntryIndex(LinkManager* manager, LinkEntry** entry, BundleEntry* item);
LinkState* Scaleform_Render_TreeCacheText_GetMeshProvider(LinkData* data);
void Scaleform_Render_TextPrimitiveBundle_removeEntryFromLayers(LinkManager* manager, LinkHandle** handle);

// Releases the item's link if the manager knows the item and the link is still held.
void Scaleform_Render_TextPrimitiveBundle_UpdateMesh(LinkManager* manager, BundleEntry* entry)
{
    LinkEntry* index;
    if (Scaleform_Render_Bundle_findEntryIndex(manager, &index, entry))
    {
        LinkData* data = entry->data;
        LinkState* state = Scaleform_Render_TreeCacheText_GetMeshProvider(data);
        if (state && state->linkedObject)
        {
            Scaleform_Render_TextPrimitiveBundle_removeEntryFromLayers(manager, &data->handle);
            state->linkedObject = 0;
            state->linkedData = 0;
        }
    }
}
}   // namespace ns_Scaleform_Render_TextPrimitiveBundle_UpdateMesh

// @f4 0x142478df0  Scaleform/render/Render_TextPrimitiveBundle.cpp:179
namespace ns_Scaleform_Render_TextPrepareBuffer_addTextFieldLayers {
namespace Scaleform {
namespace Render {

class TextMeshProvider
{
public:
    void AddToInUseList();

    char pad[0x90];
    void* bundle;   // 0x90
    void* source;   // 0x98
};

class TreeCacheText;
class TextPrimitiveBundle;

class TreeCacheText
{
public:
    TextMeshProvider* GetMeshProvider();
    TextMeshProvider* CreateMeshProvider();

    char pad[0x70];
    char sourceData[0x48];  // 0x70
    TreeCacheText* pNext;   // 0xb8
};

class TextPrimitiveBundle
{
    friend class TextBundleOwner;

private:
    void pinLayerBatches();
    bool addAndPinBatchLayers(TreeCacheText* pCache, TextMeshProvider* pProvider);
};

class TextBundleOwner
{
public:
    void Scaleform_Render_TextPrepareBuffer_addTextFieldLayers(bool keep);

    char pad[0x20];
    TextPrimitiveBundle* pBundle;   // 0x20
    char pad2[8];
    bool pinned;                    // 0x30
    TreeCacheText* pCache;          // 0x38
};

void TextBundleOwner::Scaleform_Render_TextPrepareBuffer_addTextFieldLayers(bool startFlag)
{
    TreeCacheText* pStart = pCache;
    while (pCache)
    {
        TreeCacheText* pNext = pCache->pNext;
        if (!pinned)
        {
            pBundle->pinLayerBatches();
            pinned = true;
        }
        TextMeshProvider* pProvider = pCache->GetMeshProvider();
        if (!pProvider)
        {
            pProvider = pCache->CreateMeshProvider();
            if (!pProvider)
                break;
        }
        pProvider->AddToInUseList();
        if (pBundle->addAndPinBatchLayers(pCache, pProvider))
        {
            void* pSource = pCache->sourceData;
            pProvider->bundle = pBundle;
            pProvider->source = pSource;
        }
        pCache->pNext = 0;
        pCache = pNext;
    }
    if (!startFlag && pStart == pCache)
        pCache = 0;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TextPrepareBuffer_addTextFieldLayers

// @f4 0x142478ee0  Scaleform/render/render_containers.h:1147
namespace ns_Scaleform_Render_ArrayReserveLH_Mov_allocInsertCopy_Ptr {
typedef uint64_t (*Callback4R)(uint64_t, uint64_t, uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;

int64_t Scaleform_Render_ArrayReserveLH_Mov_allocInsertCopy_Ptr(uint64_t self,uint64_t index,int64_t source,uint64_t size, int64_t allocSize)
{
  int64_t value1;

  value1 = ((Callback4R)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x70)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(self), (uint64_t)(allocSize * 8), (uint64_t)(0));
  if (value1 != 0) {
    if (index != 0) {
      memcpy((void *)(value1), (const void *)(source), (size_t)(index * 8));
    }
    if (index < size) {
      memcpy((void *)(value1 + (index + 1) * 8), (const void *)(source + index * 8), (size_t)((size - index) * 8));
    }
  }
  return value1;
}
}   // namespace ns_Scaleform_Render_ArrayReserveLH_Mov_allocInsertCopy_Ptr

// @f4 0x142478f80  Scaleform/render/Render_TextPrimitiveBundle.cpp:634
namespace ns_Scaleform_Render_TextPrimitiveBundle_clearBatchLayers {
// src: PC_PDB_2019 0x142478f80
namespace Scaleform {

typedef unsigned __int64 UPInt;

class MemoryHeap
{
public:
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void Free(void* apMem); // slot 12 (+0x60)
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

class RefCountVImpl
{
public:
    void Scaleform_RefCountImpl_Release(); // Scaleform::RefCountVImpl::Release
};

template <class C> class Ptr
{
public:
    ~Ptr() { if (pObject) pObject->Scaleform_RefCountImpl_Release(); }
    void Clear() { if (pObject) pObject->Scaleform_RefCountImpl_Release(); pObject = 0; }
    C* pObject;
};

template <class T, int N> class ArrayStaticBuff
{
public:
    static void DestructArray(T* apItems, UPInt auiCount)
    {
        for (UPInt i = 0; i < auiCount; ++i, ++apItems)
            apItems->~T();
    }
    T* GetData() { return Size > N ? pData : (T*)Static; }
    void Clear()
    {
        DestructArray(GetData(), Size);
        if (Size > N)
            Scaleform_Memory_pGlobalHeap->Free(pData);
        Size = 0;
    }
    UPInt Size;
    union
    {
        T* pData;
        UPInt Static[N * sizeof(T) / sizeof(UPInt)];
    };
};

namespace Render {

class TextMeshProvider
{
public:
    char pad00[0x90];
    void* pBundle;  // +0x90
    void* pEntry;   // +0x98
};

class TreeCacheNode {};
class TreeCacheText : public TreeCacheNode
{
public:
    TextMeshProvider* GetMeshProvider();
};

struct BundleEntry
{
    char pad00[0x38];
    TreeCacheNode* pSourceNode; // +0x38
};

class TextMeshLayer : public RefCountVImpl {};

class TextPrimitiveBundle
{
    void clearBatchLayers();
    char pad00[0x10];
    BundleEntry** pEntries;        // +0x10
    UPInt uiEntryCount;            // +0x18
    char pad20[0x20];
    ArrayStaticBuff<Ptr<TextMeshLayer>, 2> Layers; // +0x40
    Ptr<TextMeshLayer> pMask;                                // +0x58
};

void TextPrimitiveBundle::clearBatchLayers()
{
    for (UPInt i = 0; i < uiEntryCount; ++i)
    {
        TreeCacheText* pTextNode = (TreeCacheText*)pEntries[i]->pSourceNode;
        TextMeshProvider* pProvider = pTextNode->GetMeshProvider();
        if (pProvider)
        {
            pProvider->pBundle = 0;
            pProvider->pEntry = 0;
        }
    }
    Layers.Clear();
    pMask.Clear();
}

} }
}   // namespace ns_Scaleform_Render_TextPrimitiveBundle_clearBatchLayers

// @f4 0x142479080  Scaleform/render/render_containers.h:1167
namespace ns_Scaleform_Render_ArrayReserveLH_Mov_insertSpot_Ptr {
extern "C" void* memmove_2(void* d, const void* s, unsigned long long n);   // memmove, src: reasoned

// src: PC_PDB_2019 0x142479080 Scaleform::Render::ArrayReserveLH_Mov<Ptr<TextLayerPrimitive>,2>::insertSpot
class MemoryHeap {
public:
    virtual void v0(); virtual void CreateArena(); virtual void DestroyArena(); virtual void ArenaIsEmpty();
    virtual void CreateHeap(); virtual void SetLimitHandler(); virtual void SetLimit(); virtual void AddRef();
    virtual void Release(); virtual void v9(); virtual void v10(); virtual void Realloc();
    virtual void Free(void* p);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // src: reasoned

struct MeshArr {
    unsigned long long Size;
    union {
        void* Data[2];
        struct { void** pData; unsigned long long Cap; };
    };
};

void** Scaleform_Render_ArrayReserveLH_Mov_allocInsertCopy_Ptr(MeshArr* self, unsigned long long idx, void** old, unsigned long long oldSize, unsigned long long newCap);

void** Scaleform_Render_ArrayReserveLH_Mov_insertSpot_Ptr(MeshArr* self, unsigned long long index)
{
    unsigned long long n = self->Size;
    void** p;
    if (n < 2) {
        void** base = self->Data;
        if (index < n)
            memmove_2(base + index + 1, base + index, (n - index) * 8);
        p = (void**)self + (index + 1);
    } else if (n == 2) {
        void** r = Scaleform_Render_ArrayReserveLH_Mov_allocInsertCopy_Ptr(self, index, self->Data, 2, 4);
        if (!r) return 0;
        p = r + index;
        self->pData = r;
        self->Cap = 4;
    } else if (n < self->Cap) {
        void** d = self->pData;
        if (index < n)
            memmove_2(d + index + 1, d + index, (n - index) * 8);
        p = self->pData + index;
    } else {
        unsigned long long newCap = (n + 4) & ~3ULL;
        void** r = Scaleform_Render_ArrayReserveLH_Mov_allocInsertCopy_Ptr(self, index, self->pData, n, newCap);
        if (!r) return 0;
        p = r + index;
        Scaleform_Memory_pGlobalHeap->Free(self->pData);
        self->pData = r;
        self->Cap = newCap;
    }
    ++self->Size;
    return p;
}
}   // namespace ns_Scaleform_Render_ArrayReserveLH_Mov_insertSpot_Ptr

// @f4 0x142479190  Scaleform/render/Render_TextPrimitiveBundle.h:103
namespace ns_Scaleform_Render_TextPrimitiveBundle_pinLayerBatches {
struct Counter {
    uint8_t pad00[0x88];
    uint64_t count;             // 0x88
};

struct Target {
    uint8_t pad00[0x38];
    void* handle;               // 0x38
};

struct Group {
    uint8_t pad00[0x68];
    Target** items;   // 0x68
    uint64_t size;              // 0x70
};

Counter* Scaleform_Render_TreeCacheText_GetMeshProvider(void* handle);

struct TextPrimitiveBundle {
    uint8_t pad00[0x40];
    uint64_t size;                      // 0x40
    union {
        Group* inlineData[2]; // 0x48
        Group** heapData;
    };

    void Scaleform_Render_TextPrimitiveBundle_pinLayerBatches();
};

void TextPrimitiveBundle::Scaleform_Render_TextPrimitiveBundle_pinLayerBatches()
{
    for (uint64_t i = 0; i < size; ++i) {
        Group* group = (size > 2 ? heapData : inlineData)[i];
        for (uint64_t j = 0; j < group->size; ++j)
            ++Scaleform_Render_TreeCacheText_GetMeshProvider(group->items[j]->handle)->count;
    }
}
}   // namespace ns_Scaleform_Render_TextPrimitiveBundle_pinLayerBatches

// @f4 0x142479350  Scaleform/render/Render_TextPrimitiveBundle.cpp:481
namespace ns_Scaleform_Render_TextPrimitiveBundle_startPrimitive {
namespace Scaleform {
namespace Render {

class RenderQueueItem;
class MeshCache;
class TextPrimitiveBundle;

class HAL {
    struct VTable {
        void* preMeshCacheMethods[62];
        MeshCache& (*GetMeshCache)(HAL* hal);
    };
    const VTable* pMethods;

public:
    MeshCache& GetMeshCache() { return pMethods->GetMeshCache(this); }
};

class TextMeshProvider {
    unsigned char meshState[0x90];
    TextPrimitiveBundle* pBundle;

public:
    TextPrimitiveBundle* GetBundle() const { return pBundle; }
    void AddToInUseList();
};

class TreeCacheText {
    unsigned char cacheState[0xb8];

public:
    TreeCacheText* pNextPending;
    TextMeshProvider* GetMeshProvider();
};

class BundleEntry {
    unsigned char sortState[0x38];

public:
    TreeCacheText* pSource;
};

class RenderQueueItem;
class RenderQueueEmitBuffer {
    RenderQueueItem* pItem;
};

class RenderQueueProcessor {
    HAL* pHAL;
    unsigned char processingState[0x100];
    RenderQueueEmitBuffer EmitBuffer;

public:
    HAL* GetHAL() const { return pHAL; }
    RenderQueueEmitBuffer& GetEmitBuffer() { return EmitBuffer; }
};

class PrimitivePrepareBuffer;
class TextPrepareBuffer {
    friend class TextPrimitiveBundle;
    RenderQueueItem* pItem;
    RenderQueueEmitBuffer* pEmitBuffer;
    HAL* pHAL;
    MeshCache* pMeshCache;
    TextPrimitiveBundle* pBundle;
    size_t LayerIndex;
    bool LayersPinned;
    bool LayersNeedRebuild;
    TreeCacheText* pPendingText;
    PrimitivePrepareBuffer* pLayerPrepareBuffer;

    void addTextFieldLayers(bool start);
};

class TextPrimitiveBundle {
    unsigned char bundleState[0x10];
    BundleEntry** Entries;
    size_t EntryCount;

    void startPrimitive(RenderQueueItem& item, TextPrepareBuffer* prepare, RenderQueueProcessor& processor);
};

// src: PC_PDB_2019 0x142479350
void TextPrimitiveBundle::startPrimitive(RenderQueueItem& item, TextPrepareBuffer* prepareBuffer,
                                         RenderQueueProcessor& qp)
{
    TreeCacheText* pending = nullptr;
    for (size_t index = 0; index < EntryCount; ++index) {
        TreeCacheText* text = Entries[index]->pSource;
        TextMeshProvider* mesh = text->GetMeshProvider();
        if (mesh && mesh->GetBundle() == this) {
            mesh->AddToInUseList();
        } else {
            text->pNextPending = pending;
            pending = text;
        }
    }

    HAL* hal = qp.GetHAL();
    prepareBuffer->pItem = &item;
    prepareBuffer->pHAL = hal;
    prepareBuffer->pEmitBuffer = &qp.GetEmitBuffer();
    MeshCache* meshCache = &hal->GetMeshCache();
    prepareBuffer->pBundle = this;
    prepareBuffer->pPendingText = pending;
    prepareBuffer->LayerIndex = 0;
    prepareBuffer->pMeshCache = meshCache;
    prepareBuffer->LayersPinned = false;
    prepareBuffer->LayersNeedRebuild = false;
    prepareBuffer->pLayerPrepareBuffer = nullptr;
    prepareBuffer->addTextFieldLayers(true);
}

}
}
}   // namespace ns_Scaleform_Render_TextPrimitiveBundle_startPrimitive

// @f4 0x142479440  Scaleform/render/Render_TextPrimitiveBundle.h:108
namespace ns_Scaleform_Render_TextPrimitiveBundle_unpinLayerBatches {
// No real name is bound to 0x142479440 in the shared symbol map, so the
// address placeholder is kept.  // src: unknown (no RTTI or string binding)

struct ReleaseTarget {
    uint64_t slot00;
    uint64_t slot01;
    uint64_t slot02;
    uint64_t slot03;
    uint64_t slot04;
    uint64_t slot05;
    uint64_t slot06;
    uint64_t slot07;
    uint64_t slot08;
    uint64_t slot09;
    uint64_t slot10;
    uint64_t slot11;
    uint64_t slot12;
    uint64_t slot13;
    uint64_t slot14;
    uint64_t slot15;
    uint64_t slot16;
    uint64_t refCount;              // 0x88
};

extern "C" ReleaseTarget* Scaleform_Render_TreeCacheText_GetMeshProvider(void* source);

struct GroupItem {
    uint64_t slot00;
    uint64_t slot01;
    uint64_t slot02;
    uint64_t slot03;
    uint64_t slot04;
    uint64_t slot05;
    uint64_t slot06;
    void* source;                   // 0x38
};

struct ItemGroup {
    uint64_t slot00;
    uint64_t slot01;
    uint64_t slot02;
    uint64_t slot03;
    uint64_t slot04;
    uint64_t slot05;
    uint64_t slot06;
    uint64_t slot07;
    uint64_t slot08;
    uint64_t slot09;
    uint64_t slot10;
    uint64_t slot11;
    uint64_t slot12;
    GroupItem** items;              // 0x68
    uint64_t itemCount;             // 0x70
};

struct TextPrimitiveBundle {
    uint64_t slot00;
    uint64_t slot01;
    uint64_t Entries_Data_Data;
    uint64_t Entries_Data_Size;
    uint64_t Entries_Data_Policy;
    uint64_t pTop;
    uint64_t slot06;
    uint64_t slot07;
    uint64_t Layers_Size;            // 0x40
    void* Layers_AD_pData;           // 0x48
    void unpinLayerBatches();
};

void TextPrimitiveBundle::unpinLayerBatches()
{
    for (uint64_t i = 0; i < Layers_Size; ++i) {
        ItemGroup** groups;
        if (Layers_Size > 2)
            groups = static_cast<ItemGroup**>(Layers_AD_pData);
        else
            groups = reinterpret_cast<ItemGroup**>(&Layers_AD_pData);
        ItemGroup* group = groups[i];

        for (uint64_t j = 0; j < group->itemCount; ++j) {
            GroupItem* item = group->items[j];
            ReleaseTarget* target = Scaleform_Render_TreeCacheText_GetMeshProvider(item->source);
            --target->refCount;
        }
    }
}
}   // namespace ns_Scaleform_Render_TextPrimitiveBundle_unpinLayerBatches

// @f4 0x142479690
namespace ns_png_malloc {
struct AllocManager
{
    uint8_t unk00[0x158];
    uint32_t flags;
    uint8_t unk15c[0x2dc];
    void* (*customAlloc)(void* manager, size_t size);
};

extern "C" void* malloc(size_t size);

void png_error(void* manager, const char* message);

void* png_malloc(AllocManager* manager, size_t size)
{
    if (manager == 0 || size == 0)
        return 0;

    void* (*allocator)(void*, size_t) = manager->customAlloc;
    void* result;
    if (allocator != 0)
        result = allocator(manager, size);
    else
        result = malloc(size);

    if (result == 0 && (manager->flags & 0x100000) == 0) {
        png_error(manager, "Out of Memory");
        __assume(0);
    }

    return result;
}
}   // namespace ns_png_malloc

// @f4 0x142479720
namespace ns_png_malloc_warn {
struct Object;

struct Object
{
    uint8_t pad0[0x158];
    int m158;
    uint8_t pad15c[0x2dc];
    void* m438;
};

extern char str_Out_of_Memory[];

void* png_error(void*, const char*);
void* malloc_2(void*);

void* png_malloc_warn(Object* apArg1, void* apArg2)
{
    void* value6;
    int value;
    void* result;
    void* result2;
    void* result3;
    if (apArg1 == 0)
    {
        return 0;
    }
    value = apArg1->m158;
    apArg1->m158 = apArg1->m158 | 0x100000;
    if (apArg2 != 0)
    {
        void* value4;
        if (apArg1->m438 != 0)
        {
            result = ((void* (*)(Object*, void*))apArg1->m438)(apArg1, apArg2);
            value4 = result;
        }
        else
        {
            result2 = malloc_2(apArg2);
            value4 = result2;
        }
        if (!(value4 == 0 && (apArg1->m158 & 0x100000) == 0))
        {
            value6 = value4;
            goto L_6d;
        }
        result3 = png_error(apArg1, str_Out_of_Memory);
        __debugbreak();
    }
    value6 = 0;
    L_6d: ;
    apArg1->m158 = value;
    return value6;
}
}   // namespace ns_png_malloc_warn

// @f4 0x142b380b0  Scaleform/kernel/sf_array.h:61
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}

// @f4 0x142b380f0  Scaleform/render/Render_TextPrimitiveBundle.cpp:691
void atexit_Scaleform_Render_SKI_TextPrimitive_Instance3D();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_TextPrimitive_Instance3D()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_TextPrimitive_Instance3D);
}

// @f4 0x142b38100  Scaleform/render/Render_TextPrimitiveBundle.cpp:690
void atexit_Scaleform_Render_SKI_TextPrimitive_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_TextPrimitive_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_TextPrimitive_Instance);
}

// @f4 0x142c01c20
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_TextPrimitive_Instance3D;

void atexit_Scaleform_Render_SKI_TextPrimitive_Instance3D()
{
    Scaleform_Render_SKI_TextPrimitive_Instance3D = &Scaleform_Render_SortKeyInterface_vftable;
}

// @f4 0x142c01c30
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_TextPrimitive_Instance;

void atexit_Scaleform_Render_SKI_TextPrimitive_Instance()
{
    Scaleform_Render_SKI_TextPrimitive_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
