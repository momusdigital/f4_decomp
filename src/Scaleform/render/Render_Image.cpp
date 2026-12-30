// Functions of Scaleform/render/Render_Image in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <windows.h>
#include <string.h>
#include "BSTArray.h"
#include "shared/ArrData.h"
#include "shared/ObjectSlot.h"
#include "shared/MemoryHeap.h"
#include "shared/RefCountedBlock.h"

// @f4 0x142137430  Scaleform/kernel/sf_alg.h:43
int Scaleform_Alg_Max_unsigned_long(int apArg1, int apArg2)
{
    return ((unsigned int)apArg2 < (unsigned int)apArg1 ? apArg1 : apArg2);
}

// @f4 0x142137440  Scaleform/kernel/sf_array.h:430
namespace ns_Scaleform_ArrayBase_ctor_TextureFormat {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayBase_ctor_TextureFormat(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayBase_ctor_TextureFormat

// @f4 0x142137460  Scaleform/kernel/sf_array.h:430
namespace ns_Scaleform_ArrayBase_ctor_uint64_4 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayBase_ctor_uint64_4(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayBase_ctor_uint64_4

// @f4 0x142137480  Scaleform/kernel/sf_array.h:61
namespace ns_Scaleform_ArrayConstPolicy_4_4_0_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* Scaleform_ArrayConstPolicy_4_4_0_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayConstPolicy_4_4_0_ctor

// @f4 0x142137490  Scaleform/kernel/sf_array.h:219
namespace ns_Scaleform_ArrayData_ctor_TextureFormat {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayData_ctor_TextureFormat(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayData_ctor_TextureFormat

// @f4 0x1421374b0  Scaleform/kernel/sf_array.h:219
namespace ns_Scaleform_ArrayData_ctor_uint64_4 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayData_ctor_uint64_4(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayData_ctor_uint64_4

// @f4 0x1421374d0  Scaleform/kernel/sf_array.h:88
namespace ns_Scaleform_ArrayDataBase_ctor_TextureFormat {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayDataBase_ctor_TextureFormat(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayDataBase_ctor_TextureFormat

// @f4 0x1421374f0  Scaleform/kernel/sf_array.h:88
namespace ns_Scaleform_ArrayDataBase_ctor_uint64 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayDataBase_ctor_uint64(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayDataBase_ctor_uint64

// @f4 0x142137510  Scaleform/kernel/sf_array.h:873
namespace ns_Scaleform_ArrayLH_ctor_TextureFormat {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayLH_ctor_TextureFormat(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayLH_ctor_TextureFormat

// @f4 0x142137530  Scaleform/kernel/sf_array.h:873
namespace ns_Scaleform_ArrayLH_ctor_uint64 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayLH_ctor_uint64(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayLH_ctor_uint64

// @f4 0x142137550  Scaleform/kernel/sf_list.h:133
// Intrusive list of textures.
class TextureList
{
public:
    TextureList();

    struct Node
    {
        Node* pNext;   // 0x00
        Node* pPrev;   // 0x08
    };

    Node Root;   // 0x00
};

// src: PC_PDB_2019 0x142137550
TextureList::TextureList()
{
    Node* pRoot = this ? (Node*)((char*)this - 0x10) : 0;
    Root.pNext = pRoot;
    Root.pPrev = pRoot;
}

// @f4 0x142137580  Scaleform/kernel/sf_list.h:133
struct ListLinks
{
    ListLinks* links[2];
};

ListLinks* Scaleform_List_Scaleform_Render_Texture_Scaleform_Render_Texture_ctor(ListLinks* node)
{
    ListLinks* target = node ? node - 1 : 0;
    node->links[0] = target;
    node->links[1] = target;
    return node;
}

// @f4 0x1421375b0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_Image_ctor {
struct Image
{
    virtual void unknown000();
    virtual void unknown008();
};


ObjectSlot* Scaleform_Ptr_Scaleform_Render_Image_ctor(ObjectSlot* slot, Image* pobj)
{
    if (pobj)
        pobj->unknown008();
    slot->object = pobj;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Image_ctor

// @f4 0x142137610  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_TextureCache_ctor {
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_TextureCache_ctor(ObjectSlot* slot, void* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    slot->object = pobj;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TextureCache_ctor

// @f4 0x142137650  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_TextureManagerLocks_ctor {
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_TextureManagerLocks_ctor(ObjectSlot* slot, void* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    slot->object = pobj;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TextureManagerLocks_ctor

// @f4 0x1421377d0  Scaleform/render/Render_Image.cpp:1455
namespace ns_Scaleform_Render_ImageUpdate_ctor {
extern uint8_t Scaleform_RefCountImplCore_vftable[];
extern uint8_t Scaleform_Render_ImageUpdate_vftable[];

struct Image
{
    virtual void vf0();
    virtual void AddRef();
};

struct ImageUpdate
{
    void* volatile vftable;
    int volatile RefCount;
    Image* pImage;

    ImageUpdate* Scaleform_Render_ImageUpdate_ctor(Image* pimage);
};

ImageUpdate* ImageUpdate::Scaleform_Render_ImageUpdate_ctor(Image* pimage)
{
    vftable = Scaleform_RefCountImplCore_vftable;
    RefCount = 1;
    vftable = Scaleform_Render_ImageUpdate_vftable;
    if (pimage != 0)
        pimage->AddRef();
    pImage = pimage;
    return this;
}
}   // namespace ns_Scaleform_Render_ImageUpdate_ctor

// @f4 0x142137bc0  Scaleform/render/Render_Image.h:771
namespace ns_Scaleform_Render_TextureManagerLocks_ctor {
extern void* Scaleform_Render_TextureManagerLocks_vftable;
extern const void* const Scaleform_RefCountImplCore_vftable[];

struct TextureManagerLocks
{
    const void* const* vtable;
    volatile uint32_t refCount;
    uint32_t unk0C;
    void* unk10;
    uint64_t ImageLock_cs_DebugInfo;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t TextureInitWC;
};

void Scaleform_Lock_ctor(void* object, int mode);
void Scaleform_Mutex_ctor(void* object, uint8_t flag, int mode);
void Scaleform_WaitCondition_ctor(void* object);

void* Scaleform_Render_TextureManagerLocks_ctor(TextureManagerLocks* object, void* pmanager)
{
    object->unk10 = pmanager;
    object->vtable = Scaleform_RefCountImplCore_vftable;
    object->refCount = 1;
    object->vtable = &Scaleform_Render_TextureManagerLocks_vftable;
    Scaleform_Lock_ctor(&object->ImageLock_cs_DebugInfo, 0);
    Scaleform_Mutex_ctor(&object->unk40, 1, 0);
    Scaleform_WaitCondition_ctor(&object->TextureInitWC);
    return object;
}
}   // namespace ns_Scaleform_Render_TextureManagerLocks_ctor

// @f4 0x142137e00  Scaleform/render/Render_Image.cpp:850
namespace ns_Scaleform_Render_Image_dtor {
struct MemoryHeap {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C(__int64);
};
typedef void (*Callback)(__int64);

extern unsigned char Scaleform_Render_Image_vftable[];
extern __int64 Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(__int64);
void Scaleform_RefCountImpl_Release(__int64);

void Scaleform_Render_Image_dtor(__int64 obj)
{
    *(__int64*)obj = (__int64)Scaleform_Render_Image_vftable;
    __int64 ptr = _InterlockedExchange64((__int64*)(obj + 0x10), (__int64)(unsigned int)0);
    if (ptr != 0) {
        ((Callback)*(__int64*)((char*)*(__int64*)ptr + 0x40))(ptr);
        Scaleform_RefCountImpl_Release(ptr);
    }
    __int64 value = *(__int64*)(obj + 0x20);
    if (value != 0) {
        ((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->Unk_0C(value);
    }
    Scaleform_RefCountImplCore_dtor(obj);
}
}   // namespace ns_Scaleform_Render_Image_dtor

// @f4 0x142137e70
namespace ns_Scaleform_Render_ImageUpdate_dtor {
struct ImageUpdate;
struct Image;

struct ImageUpdate
{
    uint8_t pad0[0x10];
    Image* pImage; // +0x10
};

struct Image
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

void Scaleform_RefCountImplCore_dtor(void*);

void Scaleform_Render_ImageUpdate_dtor(ImageUpdate* apArg1)
{
    if (apArg1->pImage != 0)
    {
        apArg1->pImage->vf2();
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_ImageUpdate_dtor

// @f4 0x142137ea0  Scaleform/render/Render_Image.cpp:1460
namespace ns_Scaleform_Render_ImageUpdateQueue_dtor {
struct Object;

extern Object* Scaleform_Memory_pGlobalHeap;
extern void Scaleform_RefCountImpl_Release(void* ptr);

struct ImageUpdateQueue {
    void** Queue_Data_Data;
    uint64_t count;
};

void Scaleform_Render_ImageUpdateQueue_dtor(ImageUpdateQueue* array)
{
    uint32_t i = 0;
    if (array->count > 0) {
        do {
            uintptr_t value = (uintptr_t)array->Queue_Data_Data[i];
            if (value & 1) {
                void** obj = (void**)(value & ~(uintptr_t)1);
                void (*fn)(void*) = *(void (**)(void*))((uint8_t*)*obj + 0x10);
                fn(obj);
            } else {
                Scaleform_RefCountImpl_Release((void*)value);
            }
            ++i;
        } while ((uint64_t)i < array->count);
    }
    void** vtable = *(void***)Scaleform_Memory_pGlobalHeap;
    void (*freeFn)(void*, void*) = *(void (**)(void*, void*))((uint8_t*)vtable + 0x60);
    freeFn(Scaleform_Memory_pGlobalHeap, array->Queue_Data_Data);
}
}   // namespace ns_Scaleform_Render_ImageUpdateQueue_dtor

// @f4 0x142137f20  Scaleform/render/Render_Image.cpp:1139
namespace ns_Scaleform_Render_RawImage_dtor {
struct MemoryHeap
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void deallocate(void* ptr) = 0;
};

struct RefCounter
{
    long refCount;
};

struct Texture
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
};

struct RawImage
{
    const void* const* vtable;
    uint64_t unk08;
    Texture* binding;
    uint64_t unk18;
    void* unk20;
    uint64_t unk28;
    uint8_t flags;
    void* data;
    RefCounter* counter;
    uint8_t inlineData[0x20];
};

extern const void* const Scaleform_Render_RawImage_vftable[];
extern const void* const Scaleform_Render_Image_vftable[];
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_RawImage_freeData(RawImage* object);
void Scaleform_RefCountImpl_Release(Texture* object);
RawImage* Scaleform_RefCountImplCore_dtor(RawImage* object);

// src: PC_PDB_2019 0x142137f20
RawImage* Scaleform_Render_RawImage_dtor(RawImage* object)
{
    object->vtable = Scaleform_Render_RawImage_vftable;
    Scaleform_Render_RawImage_freeData(object);

    uint8_t flags = object->flags;
    if (flags & 2) {
        void* oldData = object->data;
        object->flags = flags & 0xFD;
        Scaleform_Memory_pGlobalHeap->deallocate(oldData);
    }

    object->data = &object->inlineData;

    RefCounter* counter = (&object->counter)[0];
    if (counter != 0) {
        if (_InterlockedDecrement(&counter->refCount) == 0)
            Scaleform_Memory_pGlobalHeap->deallocate(counter);
    }

    Texture* previous = 0;
    object->vtable = Scaleform_Render_Image_vftable;
    previous = (Texture*)_InterlockedExchangePointer(reinterpret_cast<void**>(&object->binding), previous);

    if (previous != 0) {
        previous->unk40();
        Scaleform_RefCountImpl_Release(previous);
    }

    void* extra = object->unk20;
    if (extra != 0)
        Scaleform_Memory_pGlobalHeap->deallocate(extra);

    return Scaleform_RefCountImplCore_dtor(object);
}
}   // namespace ns_Scaleform_Render_RawImage_dtor

// @f4 0x142138050
namespace ns_Scaleform_Render_TextureImage_dtor {
struct MemoryHeap {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C(__int64);
};
typedef void (*Callback)(__int64);

extern unsigned char Scaleform_Render_Image_vftable[];
extern __int64 Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(__int64);
void Scaleform_RefCountImpl_Release(__int64);

void Scaleform_Render_TextureImage_dtor(__int64 obj)
{
    *(__int64*)obj = (__int64)Scaleform_Render_Image_vftable;
    __int64 ptr = _InterlockedExchange64((__int64*)(obj + 0x10), (__int64)(unsigned int)0);
    if (ptr != 0) {
        ((Callback)*(__int64*)((char*)*(__int64*)ptr + 0x40))(ptr);
        Scaleform_RefCountImpl_Release(ptr);
    }
    __int64 value = *(__int64*)(obj + 0x20);
    if (value != 0) {
        ((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->Unk_0C(value);
    }
    Scaleform_RefCountImplCore_dtor(obj);
}
}   // namespace ns_Scaleform_Render_TextureImage_dtor

// @f4 0x1421381e0  Scaleform/render/Render_Image.h:772
namespace ns_Scaleform_Render_TextureManagerLocks_dtor {
extern void* Scaleform_Render_TextureManagerLocks_vftable;

void Scaleform_WaitCondition_dtor(void* obj);
void Scaleform_Mutex_dtor(void* obj);
void Scaleform_Lock_dtor(void* obj);
void Scaleform_RefCountImplCore_dtor(void* obj);

struct TextureManagerLocks {
    void* vtable;
    uint8_t unk08[0x60];
    void* unk68;
};

void Scaleform_Render_TextureManagerLocks_dtor(TextureManagerLocks* object)
{
    void* vtable = &Scaleform_Render_TextureManagerLocks_vftable;
    object->vtable = vtable;
    Scaleform_WaitCondition_dtor((uint8_t*)object + 0x68);
    Scaleform_Mutex_dtor((uint8_t*)object + 0x40);
    Scaleform_Lock_dtor((uint8_t*)object + 0x18);
    Scaleform_RefCountImplCore_dtor(object);
}
}   // namespace ns_Scaleform_Render_TextureManagerLocks_dtor

// @f4 0x142138230  Scaleform/kernel/SF_RefCount.h:223
namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_72_operator_new {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_72_operator_new(void* sz, void* adr)
{
    int tmp;
    tmp = 0x48;
    Scaleform_Memory_pGlobalHeap->vf14(adr, sz, &tmp);
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_72_operator_new

// @f4 0x1421382a0  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_Palette_operator_assign_Render_Image {

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Memory::pGlobalHeap


namespace Scaleform
{
	namespace Render
	{
		class Palette
		{
		public:
			void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
			void Release()
			{
				if (_InterlockedExchangeAdd(&RefCount, -1) - 1 == 0)
					Scaleform_Memory_pGlobalHeap->Free(this);
			}
			long RefCount;  // 00
		};
	}

	template <class C> class Ptr
	{
	public:
		const Ptr& operator=(const Ptr& src);
		C* pObject;
	};

	// src: PC_PDB_2019 0x1421382a0
	template <>
	const Ptr<Render::Palette>& Ptr<Render::Palette>::operator=(const Ptr<Render::Palette>& src)
	{
		if (src.pObject)
			src.pObject->AddRef();
		if (pObject)
			pObject->Release();
		pObject = src.pObject;
		return *this;
	}
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Palette_operator_assign_Render_Image

// @f4 0x1421382f0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_Palette_operator_assign_Render_Image_2 {
struct LocalObject;

struct RefObject {
    long refCount;
};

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
    virtual void unk60(RefObject* obj);
};

extern LocalObject* Scaleform_Memory_pGlobalHeap;

RefObject** Scaleform_Ptr_Scaleform_Render_Palette_operator_assign_Render_Image(RefObject** slot, RefObject* psrc)
{
    if (psrc != 0)
        _InterlockedExchangeAdd(&psrc->refCount, 1);

    RefObject* old = *slot;
    if (old != 0 && _InterlockedDecrement(&old->refCount) == 0)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(old);

    *slot = psrc;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Palette_operator_assign_Render_Image_2

// @f4 0x142138350  Scaleform/kernel/SF_RefCount.h:462
struct RefTarget {
    virtual void unk00();
    virtual void unk08();
    virtual void Release();
};

struct RefHolder {
    RefTarget* target;
};

RefHolder* Scaleform_Ptr_Scaleform_Render_RawImage_operator_assign_Render_Image(RefHolder* holder, RefTarget* value)
{
    RefTarget* current = holder->target;
    if (current)
        current->Release();
    holder->target = value;
    return holder;
}

// @f4 0x142138390  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_TextureManagerLocks_operator_assign {
// src: PC_PDB_2019 0x142138390
namespace Scaleform
{
	namespace Render
	{
		class TextureManagerLocks;
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Render::TextureManagerLocks>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TextureManagerLocks_operator_assign

// @f4 0x1421383e0  Scaleform/render/Render_Image.cpp:199
namespace ns_Scaleform_Render_ImageData_operator_assign {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Image.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421383e0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
    struct FullSync {  };
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::FullSync    O_FullSync;
    inline static O_T   ExchangeAdd_Sync(O_T* p, O_T val)             { O_FullSync    sync; (sync); return AtomicOpsRaw_DefImpl<O>::ExchangeAdd_NoSync(p, val); }
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_Sync(C* p, C val)          { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_Sync((PT)p, u.t); return u.c; }
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    T  Value;
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
public:
    inline T     ExchangeAdd_Sync(T val)            { return Ops::ExchangeAdd_Sync(&this->Value, val); }
    inline T     ExchangeAdd_NoSync(T val)          { return Ops::ExchangeAdd_NoSync(&this->Value, val); }
    inline T operator ++ (int)   { return ExchangeAdd_Sync((T)1); }
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size(T width, T height)     { SetSize(width, height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
    void        SetData(const ImageSize &sz, UPInt pitch, UPInt dataSize = 0, UByte* pdata = 0)
    {
        Width   = sz.Width;
        Height  = sz.Height;
        Pitch   = pitch;
        DataSize= dataSize;
        pData   = pdata;
    }
    void        operator = (const ImagePlane& src)
    {
        Width  = src.Width;
        Height = src.Height;
        Pitch  = src.Pitch;
        DataSize=src.DataSize;
        pData  = src.pData;
    }
};
class Palette
{
    mutable AtomicInt<int> RefCount;
public:
    void AddRef()   { RefCount ++; }
    void Release()  { if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0) Scaleform::Memory::Free((this)); }
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    UByte       LevelCount;
    UInt16      RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
    enum {
        Flag_SeparateMipmaps  = 0x01,
        Flag_AllocPlanes      = 0x02,
        Flag_LocalHeap        = 0x04,
        Flag_ImageMapped      = 0x10
    };
private:
    ImagePlane  Plane0;
    bool    allocPlanes(ImageFormat format, unsigned mipLevelCount, bool separateMipmaps = false);
    void    freePlanes();
public:
    ImageData& operator=(const ImageData& rhs);
    void            SetPlane(unsigned plane, const ImageSize &sz, UPInt pitch,
                             UPInt dataSize = 0, UByte* pdata = 0)
    {
        pPlanes[plane].SetData(sz, pitch, dataSize, pdata);
    }
};
}}
namespace Scaleform { namespace Render {
// @f4-second-body 0x14213d880
void    ImageData::freePlanes()
{
    if (Flags & Flag_AllocPlanes)
    {
        Flags &= ~Flag_AllocPlanes;
        Scaleform::Memory::Free((pPlanes));
    }
    pPlanes = &Plane0;
}
ImageData& ImageData::operator=(const ImageData& rhs)
{
    freePlanes();
    Format = rhs.Format;
    Use = rhs.Use;
    Flags = rhs.Flags;
    LevelCount = rhs.LevelCount;
    RawPlaneCount = rhs.RawPlaneCount;
    pPalette = rhs.pPalette;
    Plane0 = rhs.Plane0;
    if (rhs.Flags & Flag_AllocPlanes)
    {
        Flags &= ~Flag_AllocPlanes;
        allocPlanes(Format, LevelCount, (Flags & Flag_SeparateMipmaps) != 0);
        for (UInt16 p = 0; p < rhs.RawPlaneCount; p++)
        {
            SetPlane(p, ImageSize(rhs.pPlanes[p].Width, rhs.pPlanes[p].Height),
                rhs.pPlanes[p].Pitch, rhs.pPlanes[p].DataSize, rhs.pPlanes[p].pData);
        }
    }
    else
    {
        pPlanes = &Plane0;
    }
    return *this;
}
}}
}   // namespace ns_Scaleform_Render_ImageData_operator_assign

// @f4 0x142138570  Scaleform/render/Render_Image.cpp:585
namespace ns_Scaleform_Render_ImageData_operator_eq {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned short UInt16;
    typedef size_t UPInt;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }
        C& operator*() const { return *pObject; }

        C* pObject;
    };

    namespace Render
    {
        enum ImageFormat
        {
            Image_None = 0,
            Image_Y8_U2_V2 = 200,
            Image_Y8_U2_V2_A8 = 201,
            ImageFormat_Mask = 0xfff
        };

        class Palette
        {
        public:
            bool operator!=(const Palette& other) const;
        };

        struct ImagePlane
        {
            void GetMipLevel(ImageFormat format, unsigned level, ImagePlane* p, unsigned plane = 0) const;

            bool MatchSizes(const ImagePlane& other) const
            {
                return Width == other.Width && Height == other.Height && Pitch == other.Pitch && DataSize == other.DataSize;
            }

            ImagePlane& operator=(const ImagePlane& src)
            {
                Width = src.Width;
                Height = src.Height;
                Pitch = src.Pitch;
                DataSize = src.DataSize;
                pData = src.pData;
                return *this;
            }

            unsigned long Width;
            unsigned long Height;
            UPInt Pitch;
            UPInt DataSize;
            UByte* pData;
        };

        class ImageData
        {
        public:
            static unsigned GetFormatPlaneCount(ImageFormat fmt)
            {
                switch (fmt & ImageFormat_Mask)
                {
                case Image_None:
                    return 0;
                case Image_Y8_U2_V2:
                    return 3;
                case Image_Y8_U2_V2_A8:
                    return 4;
                default:
                    return 1;
                }
            }

            ImageFormat GetFormat() const { return Format; }

            bool operator==(const ImageData& other) const;

            ImageFormat Format;
            unsigned Use;
            UByte Flags;
            UByte LevelCount;
            UInt16 RawPlaneCount;
            ImagePlane* pPlanes;
            Ptr<Palette> pPalette;
            ImagePlane Plane0;
        };
    }
}

// Same format, use, level and plane counts, palette, plane sizes and pixel data.
// src: PC_PDB_2019 0x142138570
bool Scaleform::Render::ImageData::operator==(const ImageData& other) const
{
    UInt16 planeCount;
    if (Format != other.Format || Use != other.Use || LevelCount != other.LevelCount || (planeCount = RawPlaneCount) != other.RawPlaneCount)
        return false;

    if (pPalette.GetPtr())
    {
        if (!other.pPalette.GetPtr() || *pPalette != *other.pPalette)
            return false;
    }
    else if (other.pPalette.GetPtr())
    {
        return false;
    }

    unsigned i;
    for (i = 0; i < planeCount; i++)
    {
        if (!pPlanes[i].MatchSizes(other.pPlanes[i]))
            return false;
    }
    for (i = 0; i < planeCount; i++)
    {
        if (memcmp(pPlanes[i].pData, other.pPlanes[i].pData, pPlanes[i].DataSize) != 0)
            return false;
    }
    return true;
}
}   // namespace ns_Scaleform_Render_ImageData_operator_eq

// @f4 0x1421386a0  Scaleform/render/Render_Image.h:463
namespace ns_Scaleform_Render_Palette_operator_eq {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern "C" int memcmp_2(const void* first, const void* second, uint64_t length);

namespace Scaleform {
namespace Render {

class Palette
{
public:
    uint8_t unknown000[4];
    uint16_t unknown004;
    uint8_t unknown006;
    uint8_t unknown007;
    uint32_t unknown008[1];

    bool Scaleform_Render_Palette_operator_eq(const Palette& other) const;
};

}

}

bool Scaleform::Render::Palette::Scaleform_Render_Palette_operator_eq(const Palette& other) const
{
    if (unknown004 == other.unknown004 &&
        unknown006 == other.unknown006 &&
        memcmp_2(unknown008, other.unknown008, unknown004 * sizeof(uint32_t)) == 0)
        return true;
    return false;
}
}   // namespace ns_Scaleform_Render_Palette_operator_eq

// @f4 0x142138700  Scaleform/render/Render_Image.h:469
namespace ns_Scaleform_Render_Palette_operator_ne {
// bool Scaleform::Render::Palette::operator!=(Scaleform::Render::Palette const& other) const
// src: PC_PDB_2019 0x142138700
namespace Scaleform { namespace Render {

class Palette
{
public:
    int RefCount;
    unsigned short NumColors;
    bool HasAlpha;
    unsigned int Colors[1];

    bool operator==(const Palette& other) const
    {
        return NumColors == other.NumColors && HasAlpha == other.HasAlpha &&
               memcmp(Colors, other.Colors, NumColors * sizeof(unsigned int)) == 0;
    }
    bool operator!=(const Palette& other) const;
};

// src: PC_PDB_2019 0x142138700
bool Palette::operator!=(const Palette& other) const
{
    return !(*this == other);
}

}}
}   // namespace ns_Scaleform_Render_Palette_operator_ne

// @f4 0x142138860
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ImageUpdate {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_ImageUpdate(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ImageUpdate

// @f4 0x1421388a0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_TextureManager {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_TextureManager(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_TextureManager

// @f4 0x1421388e0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_TextureManagerLocks {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_TextureManagerLocks(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_TextureManagerLocks

// @f4 0x142138920
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ThreadCommand {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_ThreadCommand(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ThreadCommand

// @f4 0x142138960
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_72 {
struct MemoryHeap;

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
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_72(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_72

// @f4 0x1421389a0
namespace ns_Scaleform_Render_ImageSwizzler_scalar_deleting_dtor {
struct ImageSwizzler;

struct ImageSwizzler
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_ImageSwizzler_vftable[];
void operator_delete_BGSAIWorldLocation(ImageSwizzler*, unsigned char);

void* Scaleform_Render_ImageSwizzler_scalar_deleting_dtor(ImageSwizzler* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_Render_ImageSwizzler_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ImageSwizzler_scalar_deleting_dtor

// @f4 0x1421389d0
namespace ns_Scaleform_Render_ImageUpdate_scalar_deleting_dtor {
struct ImageUpdate;
struct RefCountVImpl;
struct MemoryHeap;

struct ImageUpdate
{
    uint8_t pad0[0x10];
    RefCountVImpl* m10; // +0x10
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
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
void Scaleform_RefCountImplCore_dtor(void*);

void* Scaleform_Render_ImageUpdate_scalar_deleting_dtor(ImageUpdate* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf2(apArg2);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ImageUpdate_scalar_deleting_dtor

// @f4 0x142138a20
namespace ns_Scaleform_Render_ImageUpdateSync_scalar_deleting_dtor {
struct ImageUpdateSync;

struct ImageUpdateSync
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_ImageUpdateSync_vftable[];
void operator_delete_BGSAIWorldLocation(ImageUpdateSync*, unsigned char);

void* Scaleform_Render_ImageUpdateSync_scalar_deleting_dtor(ImageUpdateSync* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_Render_ImageUpdateSync_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ImageUpdateSync_scalar_deleting_dtor

// @f4 0x142138a50
namespace ns_Scaleform_Render_RawImage_scalar_deleting_dtor {
struct MemoryHeap;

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
void Scaleform_Render_RawImage_dtor(void*, int);

void* Scaleform_Render_RawImage_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_RawImage_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_RawImage_scalar_deleting_dtor

// @f4 0x142138a90
namespace ns_Scaleform_Render_TextureManager_ServiceCommand_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_Render_TextureManager_ServiceCommand_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_TextureManager_ServiceCommand_scalar_deleting_dtor

// @f4 0x142138ad0
namespace ns_Scaleform_Render_SubImage_scalar_deleting_dtor {
struct MemoryHeap;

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
void Scaleform_Render_SubImage_dtor(void*, int);

void* Scaleform_Render_SubImage_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_SubImage_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_SubImage_scalar_deleting_dtor

// @f4 0x142138ba0
namespace ns_Scaleform_Render_TextureManager_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_TextureManager_dtor(void*, int);

void* Scaleform_Render_TextureManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_TextureManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_TextureManager_scalar_deleting_dtor

// @f4 0x142138be0
namespace ns_Scaleform_Render_TextureManagerLocks_scalar_deleting_dtor {
struct LocalObject;

extern void* Scaleform_Render_TextureManagerLocks_vftable;
extern LocalObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_WaitCondition_dtor(void* object);
void Scaleform_Mutex_dtor(void* object);
void Scaleform_Lock_dtor(void* object);
void Scaleform_RefCountImplCore_dtor(void* object);

struct TextureManagerLocks
{
    void* vtable;
    char unk08[0x10];
    char unk18[0x28];
    char unk40[0x28];
    char unk68[0x08];
};

TextureManagerLocks* Scaleform_Render_TextureManagerLocks_scalar_deleting_dtor(TextureManagerLocks* self, int flags)
{
    self->vtable = &Scaleform_Render_TextureManagerLocks_vftable;
    Scaleform_WaitCondition_dtor(&self->unk68);
    Scaleform_Mutex_dtor(&self->unk40);
    Scaleform_Lock_dtor(&self->unk18);
    Scaleform_RefCountImplCore_dtor(self);

    if (flags & 1)
    {
        void** manager = (void**)Scaleform_Memory_pGlobalHeap;
        void* vtable = *manager;
        ((void (__fastcall*)(void*, TextureManagerLocks*))*(void**)((char*)vtable + 0x60))(Scaleform_Memory_pGlobalHeap, self);
    }

    return self;
}
}   // namespace ns_Scaleform_Render_TextureManagerLocks_scalar_deleting_dtor

// @f4 0x142138c40
namespace ns_Scaleform_Render_ThreadCommand_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_Render_ThreadCommand_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ThreadCommand_scalar_deleting_dtor

// @f4 0x142138c80  Scaleform/render/Render_Image.cpp:1499
namespace ns_Scaleform_Render_ImageUpdateQueue_Add_Image {
namespace Scaleform {
namespace Render {

struct ImageUpdateSync;

struct Image_138c80
{
    void* base[2];
    void* pTexture;
    ImageUpdateSync* pUpdateSync;
    void* pInverseMatrix;
};

struct ImageUpdateQueueData
{
    void* data;
    uint64_t size;
    uint64_t capacity;
};

struct ImageUpdateQueue
{
    ImageUpdateQueueData Queue;

    // src: PC_PDB_2019 0x142138c80
    void Add(Image_138c80* pimage);
};

}

void Scaleform_ArrayDataBase_Reserve_72_4(Scaleform::Render::ImageUpdateQueueData* data, const void* oldData, uint64_t newCapacity);

namespace Render {

void ImageUpdateQueue::Add(Image_138c80* pimage)
{
    uint64_t oldSize = Queue.size;
    uint64_t newSize = oldSize + 1;
    uint64_t value = reinterpret_cast<uint64_t>(pimage) | 1;

    if (newSize < oldSize) {
        uint64_t halfCapacity = Queue.capacity >> 1;
        if (newSize < halfCapacity) {
            Scaleform_ArrayDataBase_Reserve_72_4(&Queue, this, newSize);
        }
    }
    else {
        if (newSize > Queue.capacity) {
            Scaleform_ArrayDataBase_Reserve_72_4(&Queue, this, newSize + (newSize >> 2));
        }
    }

    uint64_t* entry = reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(Queue.data) + newSize * 8 - 8);
    Queue.size = newSize;
    if (entry)
        *entry = value;

    void** vtable = *reinterpret_cast<void***>(pimage);
    reinterpret_cast<void (__fastcall*)(Image_138c80*)>(vtable[1])(pimage);
}

}
}
}   // namespace ns_Scaleform_Render_ImageUpdateQueue_Add_Image

// @f4 0x142138d10  Scaleform/render/Render_Image.cpp:1506
namespace ns_Scaleform_Render_ImageUpdateQueue_Add_ImageUpdate {
struct ImageUpdateQueue {
    void** data;
    uint64_t size;
    uint64_t capacity;
    void* Add(void* item);
};

void Scaleform_ArrayDataBase_Reserve_72_4(ImageUpdateQueue* array, ImageUpdateQueue* context, uint64_t newCapacity);
void* Scaleform_RefCountImpl_AddRef(void* item);

void* ImageUpdateQueue::Add(void* pupdate)
{
    uint64_t size = this->size;
    uint64_t newSize = size + 1;

    if (newSize < size) {
        if (newSize < capacity / 2)
            Scaleform_ArrayDataBase_Reserve_72_4(this, this, newSize);
    } else if (newSize > capacity) {
        Scaleform_ArrayDataBase_Reserve_72_4(this, this, newSize + newSize / 4);
    }

    void** data = this->data;
    this->size = newSize;
    void** slot = data + newSize - 1;
    if (slot)
        *slot = pupdate;

    return Scaleform_RefCountImpl_AddRef(pupdate);
}
}   // namespace ns_Scaleform_Render_ImageUpdateQueue_Add_ImageUpdate

// @f4 0x142138dd0  Scaleform/render/Render_Image.cpp:1815
namespace ns_Scaleform_Render_Texture_ApplyTexture {
// virtual void Scaleform::Render::Texture::ApplyTexture(unsigned int stage, Scaleform::Render::ImageFillMode const& fillMode)
// src: PC_PDB_2019 0x142138dd0
namespace Scaleform { namespace Render {

class Texture;
class ImageFillMode;

class TextureManagerPart
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(Texture* texture);
};

class TextureManager
{
public:
    char pad[0x40];
    TextureManagerPart* pPart40;
};

class TextureManagerLocks
{
public:
    char pad[0x10];
    TextureManager* pManager;
};

class Texture
{
public:
    enum CreateState { State_Lost = 3 };
    virtual void V0();
    virtual void V1();
    virtual void ApplyTexture(unsigned int stage, const ImageFillMode& fillMode);
    char pad[0x18];
    TextureManagerLocks* pManagerLocks;
    char pad2[0x38 - 0x28];
    int State;

    TextureManager* GetManager() const { return pManagerLocks ? pManagerLocks->pManager : 0; }
};

// src: PC_PDB_2019 0x142138dd0
void Texture::ApplyTexture(unsigned int stage, const ImageFillMode& fillMode)
{
    if (State == State_Lost)
        V1();
    TextureManagerPart* part = GetManager()->pPart40;
    if (part)
        part->V5(this);
}

}}
}   // namespace ns_Scaleform_Render_Texture_ApplyTexture

// @f4 0x142138e20  Scaleform/render/Render_Image.cpp:2106
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_Texture_BGS_OnTextureConstructed() {
}

// @f4 0x142138e30  Scaleform/render/Render_Image.cpp:2110
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_Texture_BGS_OnTextureDestructed() {
}

// @f4 0x142138e40  Scaleform/render/Render_Image.cpp:1555
namespace ns_Scaleform_Render_TextureManager_BeginFrame {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
};

struct FieldBase
{
    uint8_t unknown008[0x38];
};

struct TextureManager : FieldBase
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
    Child* child;
};

}
}

void Scaleform_Render_TextureManager_BeginFrame(Scaleform::Render::TextureManager* object)
{
    object->unknown040();
    Scaleform::Render::Child* child = object->child;
    if (child != NULL)
        child->unknown008();
}
}   // namespace ns_Scaleform_Render_TextureManager_BeginFrame

// @f4 0x142138e70  Scaleform/render/Render_Image.h:1169
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_TextureManager_BeginScene() {
}

// @f4 0x142138e80  Scaleform/render/Render_Image.cpp:785
namespace ns_Scaleform_Render_ImageSwizzler_CacheScanline {
// src: PC_PDB_2019 0x142138e80

namespace Scaleform
{
namespace Render
{

class ImageSwizzler;

// One plane of an image. Only the stride (+0x08) and the first pixel pointer
// (+0x18) that this scanline walk reads are modelled.
struct ImagePlane
{
    unsigned char* pReserved00;   // 0x00
    __int64        Stride;        // 0x08
    unsigned char* pReserved10;   // 0x10
    unsigned char* pData;         // 0x18
};

class ImageData
{
public:
    unsigned char m_header[0x10];   // the image header this function does not read
    ImagePlane*   pPlanes;          // 0x10
};

struct ImageSwizzlerContext
{
    ImageSwizzler*  pSwizzler;         // 0x00
    unsigned char*  pCurrentScanline;  // 0x08
    ImageData*      pImage;            // 0x10
    unsigned int    CachedBlockY;      // 0x18
    const int*      CachedBlockLine;   // 0x20
    void*           pPlane;            // 0x28
};

class ImageSwizzler
{
public:
    virtual void CacheScanline(ImageSwizzlerContext& ctx, unsigned int y);
};

void ImageSwizzler::CacheScanline(ImageSwizzlerContext& ctx, unsigned int y)
{
    const ImagePlane* pPlane = ctx.pImage->pPlanes;
    ctx.pCurrentScanline = pPlane->pData + pPlane->Stride * y;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_ImageSwizzler_CacheScanline

// @f4 0x142138ea0  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_TextureFormat {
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

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_Clear_TextureFormat(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace ns_Scaleform_ArrayBase_Clear_TextureFormat

// @f4 0x142138f00  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_uint64_4 {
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
    virtual void* unknown058(void* pointer, uint32_t size);
    virtual void unknown060();
    virtual void unknown068();
    virtual void* unknown070(void* data, uint32_t size, uint32_t* policy);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Object
{
    void* data;
    uint64_t count;
    uint64_t capacity;
};

void Scaleform_ArrayBase_Clear_uint64_72(Object* object)
{
    if (object->count <= 0ull || (object->capacity & ~1ull) <= 0ull)
    {
        object->count = 0ull;
        return;
    }
    void* pointer = object->data;
    void* result;
    if (pointer != NULL)
    {
        result = Scaleform_Memory_pGlobalHeap->unknown058(pointer, 0x20u);
    }
    else
    {
        uint32_t policy = 0x48u;
        result = Scaleform_Memory_pGlobalHeap->unknown070(object, 0x20u, &policy);
    }
    object->data = result;
    object->capacity = 4ull;
    object->count = 0ull;
}
}   // namespace ns_Scaleform_ArrayBase_Clear_uint64_4

// @f4 0x142138f80  Scaleform/kernel/SF_RefCount.h:521
namespace ns_Scaleform_Ptr_Scaleform_Render_Palette_Clear {

struct Owner
{
    RefCountedBlock* block;
};

struct MemoryHeap
{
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
    virtual void unk60(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Ptr_Scaleform_Render_Palette_Clear(Owner* owner)
{
    RefCountedBlock* block = owner->block;
    if (block != 0 && _InterlockedDecrement(&block->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->unk60(block);
    owner->block = 0;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Palette_Clear

// @f4 0x142138fc0  Scaleform/render/Render_Image.cpp:230
namespace ns_Scaleform_Render_ImageData_Clear {
struct ImageData;
struct MemoryHeap;
struct Palette;
struct Object4;

struct ImageData
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    unsigned char m9; // +0x9
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
    Palette* m18; // +0x18
    unsigned char m20; // +0x20
    void Clear();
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

struct Palette
{
    int m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void ImageData::Clear()
{
    if ((m8 & 2) != 0)
    {
        void* value = m10;
        m8 = m8 & 0xfd;
        Scaleform_Memory_pGlobalHeap->vf12(value);
    }
    m8 &= -5;
    m0 = 0;
    m9 = 0;
    m10 = &m20;
    (&ma)[0] = 1;
    if (m18 != 0)
    {
        void* value3 = m18;
        if (_InterlockedDecrement((long*)&m18->m0) == 0)
        {
            Scaleform_Memory_pGlobalHeap->vf12(value3);
        }
    }
    m18 = 0;
    Object4* sub = (Object4*)&m20;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0;
    sub->m18 = 0;
}
}   // namespace ns_Scaleform_Render_ImageData_Clear

// @f4 0x1421391d0  Scaleform/render/Render_Image.cpp:817
void memcpy_2();

void Scaleform_Render_ImageBase_CopyScanlineDefault(void)
{
    memcpy_2();
    return;
}

// @f4 0x1421391e0  Scaleform/render/Render_Image.cpp:877
extern uint8_t * Scaleform_Memory_pGlobalHeap;
uint64_t Scaleform_Render_TextureImage_ctor(uint8_t *, uint32_t, uint8_t *, uint32_t, uint8_t *, uint8_t *);
uint8_t * Scaleform_Render_RawImage_Create(uint32_t, uint32_t, uint8_t *, uint32_t, uint8_t *, uint8_t *);

uint8_t * Scaleform_Render_Image_Create(uint32_t format,uint32_t mipLevels,uint8_t *size,uint32_t use, uint8_t *pheap,uint8_t *pmanager,uint8_t *pupdateSync)
{
    char v1;
    uint32_t v2;
    uint8_t *self;
    uint8_t *create;
    int64_t v4;

    if (pheap == (uint8_t *)0x0) {
        pheap = Scaleform_Memory_pGlobalHeap;
    }
    if (pupdateSync == (uint8_t *)0x0) {
        if (pmanager != (uint8_t *)0x0) {
            pupdateSync = (uint8_t *)(pmanager + 0x10);
        }
        else {
            pupdateSync = (uint8_t *)0x0;
        }
    }
    if (((use & 2) != 0) && (mipLevels != 1)) {
        return (uint8_t *)0x0;
    }
    if (pmanager != (uint8_t *)0x0) {
        v1 = (*(char (**)(uint8_t *))(*(int64_t *)pmanager + 0x38))(pmanager);
        if (v1 == '\0') {
            pmanager = (uint8_t *)0x0;
        }
        else {
            v2 = (*(uint32_t (**)(uint8_t *, uint32_t))(*(int64_t *)pmanager + 0x18))(pmanager,format);
            if (((((v2 >> 8 & 1) != 0) && (((v2 ^ use) & 0xc0) == 0)) && (self = (uint8_t *)(*(uint64_t (**)(uint8_t *, uint64_t, uint32_t))(*(int64_t *)pheap + 0x50))(pheap,0x38,0), self != (uint8_t *)0x0)) && (create = (uint8_t *)Scaleform_Render_TextureImage_ctor(self,format,size,use,(uint8_t *)0x0,pupdateSync), create != (uint8_t *)0x0)) goto LAB;
        }
    }
    create = Scaleform_Render_RawImage_Create(format,mipLevels,size,use,pheap,pupdateSync);
    if (create == (uint8_t *)0x0) {
        return (uint8_t *)0x0;
    }
LAB:
    if (pmanager == (uint8_t *)0x0) {
        return create;
    }
    v4 = (*(int64_t (**)(uint8_t *, uint32_t, uint32_t, uint8_t *, uint32_t, uint8_t *, uint64_t))(*(int64_t *)pmanager + 8))(pmanager,format,mipLevels,size,use,create,0);
    if (v4 == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)create + 0x10))(create);
        return (uint8_t *)0x0;
    }
    *(int64_t *)(create + 0x10) = v4;
    return create;
}

// @f4 0x142139340  Scaleform/render/Render_Image.cpp:132
namespace ns_Scaleform_Render_Palette_Create {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual void* Alloc(size_t size, const void* info);   // 0x50
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Render {

// Scaleform AtomicInt<int> (PDB field type): volatile value, stored through AtomicOps::Store_Release.
struct AtomicOps { static void Store_Release(volatile int* p, int val) { *p = val; } };
template <class T>
class AtomicInt
{
public:
    volatile T Value;
    void operator=(T val) { AtomicOps::Store_Release(&Value, val); }
};
struct Color { uint32_t Raw; };
class Palette
{
public:
    static Palette* Create(unsigned int colorCount, bool hasAlpha, MemoryHeap* pheap);

    AtomicInt<int> RefCount;
    unsigned short ColorCount;
    bool HasAlphaFlag;
    Color Colors[1];
};

// src: PC_PDB_2019 0x142139340
Palette* Palette::Create(unsigned int colorCount, bool hasAlpha, MemoryHeap* pheap)
{
    if (!pheap)
        pheap = Scaleform_Memory_pGlobalHeap;
    Palette* p = (Palette*)pheap->Alloc(sizeof(Palette) + (colorCount - 1) * sizeof(Color), 0);
    if (p)
    {
        p->RefCount = 1;
        p->ColorCount = (unsigned short)colorCount;
        p->HasAlphaFlag = hasAlpha;
        memset(p->Colors, 0, colorCount * sizeof(Color));
    }
    return p;
}

}
}
}   // namespace ns_Scaleform_Render_Palette_Create

// @f4 0x142139830  Scaleform/render/Render_Image.cpp:937
namespace ns_Scaleform_Render_Image_CreateSubImage {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct MemoryHeap;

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
    virtual void* vf10(int, int);
};

void* Scaleform_Render_SubImage_ctor(void*, void*, void*);

struct Image
{
    void* CreateSubImage(void* rect, MemoryHeap* pheap);
};

// src: PC_PDB_2019 0x142139830
void* Image::CreateSubImage(void* rect, MemoryHeap* pheap)
{
    void* result = pheap->vf10(0 + 0x40, 0);
    if (result != 0)
    {
        return Scaleform_Render_SubImage_ctor(result, this, rect);
    }
    return result;
}
}   // namespace ns_Scaleform_Render_Image_CreateSubImage

// @f4 0x142139880  Scaleform/render/Render_Image.cpp:1268
namespace ns_Scaleform_Render_RawImage_Decode {
namespace Scaleform {
template <class T> class Ptr {
    T *pObject;

  public:
    operator T *() const { return pObject; }
};
namespace Render {
class Palette;
class Texture;
class ImageUpdateSync;
template <class T> class Matrix2x4;
enum ImageFormat {
    Image_None = 0,
    Image_DXT1 = 50,
    Image_First16ByteDXT = 51,
    Image_LastDXT = 53,
    Image_First16ByteBlock = 64,
    Image_Last16ByteBlock = 65,
    Image_YUV420 = 200,
    Image_YUVA420 = 201,
    Image_FormatMask = 0xfff,
    Image_Convertible = 0x100000
};
typedef void (*ScanlineCopy)(unsigned char *, const unsigned char *, size_t, Palette *, void *);

struct ImagePlane {
    unsigned long Width, Height;
    size_t Pitch, DataSize;
    unsigned char *pData;
    ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}
    void operator=(const ImagePlane &p) {
        Width = p.Width;
        Height = p.Height;
        Pitch = p.Pitch;
        DataSize = p.DataSize;
        pData = p.pData;
    }
};

template <class T> static inline T Min(T a, T b) { return a < b ? a : b; }
// GetMipLevel receives the source plane first and writes the fourth argument.
void Scaleform_Render_ImagePlane_GetMipLevel(const ImagePlane *self, ImageFormat format, unsigned level, ImagePlane *p,
                   unsigned plane);
class ImageData {
  public:
    ImageFormat Format;
    unsigned Use;
    unsigned char Flags, LevelCount;
    unsigned short RawPlaneCount;
    ImagePlane *pPlanes;
    Ptr<Palette> pPalette;
    ImagePlane Plane0;

    bool HasPackedMipLevels() const { return (Flags & 1) != 0; }
    unsigned GetPlaneCount() const { return RawPlaneCount * (HasPackedMipLevels() ? LevelCount : 1); }
    static unsigned GetFormatPlaneCount(ImageFormat format) {
        switch (format & Image_FormatMask) {
        case Image_None:
            return 0;
        case Image_YUV420:
            return 3;
        case Image_YUVA420:
            return 4;
        default:
            return 1;
        }
    }
    static unsigned GetFormatBitsPerPixel(ImageFormat fmt, unsigned plane = 0);
    static size_t GetFormatPitch(ImageFormat fmt, unsigned long width, unsigned plane);
    void GetPlane(unsigned index, ImagePlane *p) const {
        if (index < RawPlaneCount)
            *p = pPlanes[index];
        else {
            unsigned plane = index % RawPlaneCount;
            Scaleform_Render_ImagePlane_GetMipLevel(&pPlanes[plane], Format, index / RawPlaneCount, p, plane);
        }
    }
};

static inline unsigned long blockCount(unsigned long extent) {
    unsigned long blocks = (extent + 3) >> 2;
    return blocks < 1 ? 1 : blocks;
}
static inline size_t levelSize(ImageFormat format, unsigned long width, unsigned long height,
                               unsigned plane) {
    int base = format & Image_FormatMask;
    if (base == Image_DXT1)
        return blockCount(width) * blockCount(height) * 8;
    if ((base >= Image_First16ByteDXT && base <= Image_LastDXT) || base == Image_First16ByteBlock ||
        base == Image_Last16ByteBlock)
        return blockCount(width) * blockCount(height) * 16;
    return ImageData::GetFormatPitch(format, width, plane) * height;
}
// ImagePlane::GetMipLevel takes the source plane as its first argument.
// @f4-second-body 0x14213a720
void Scaleform_Render_ImagePlane_GetMipLevel(const ImagePlane *self, ImageFormat format, unsigned level, ImagePlane *p,
                   unsigned plane) {
    *p = *self;
    size_t offset = 0;
    unsigned remaining = level;
    if (remaining) {
        unsigned long width = p->Width, height = p->Height;
        size_t pitch;
        unsigned char *data = p->pData;
        do {
            size_t size = levelSize(format, width, height, plane);
            data += size;
            width = (width >> 1) < 1 ? 1 : (width >> 1);
            height = (height >> 1) < 1 ? 1 : (height >> 1);
            pitch = ImageData::GetFormatPitch(format, width, plane);
            offset += size;
        } while (--remaining);
        p->pData = data;
        p->Width = width;
        p->Height = height;
        p->Pitch = pitch;
    }
    p->DataSize = self->DataSize - offset;
}

class ImageBase {
    long RefCount;

  public:
    virtual bool Decode(ImageData *, ScanlineCopy, void *) const = 0;
};
class Image : public ImageBase {
    Texture *pTexture;
    ImageUpdateSync *pUpdateSync;
    Matrix2x4<float> *pInverseMatrix;
};
class RawImage : public Image {
    ImageData Data;

  public:
    virtual bool Decode(ImageData *pdest, ScanlineCopy copyScanline, void *arg) const;
};

// src: PC_PDB_2019 0x142139880
bool RawImage::Decode(ImageData *pdest, ScanlineCopy copyScanline, void *arg) const {
    ImagePlane splane, dplane;
    unsigned format = Data.Format & Image_FormatMask;
    unsigned formatPlanes = ImageData::GetFormatPlaneCount(Data.Format);
    unsigned srcCount = Data.GetPlaneCount();
    unsigned dstCount = pdest->GetPlaneCount();
    if ((Data.Format & ~Image_Convertible) >= 0x1000) {
        for (unsigned i = 0; i < srcCount; ++i) {
            Data.GetPlane(i, &splane);
            pdest->GetPlane(i, &dplane);
            memcpy(dplane.pData, splane.pData, splane.DataSize);
        }
        return true;
    }
    unsigned count = Min(srcCount, dstCount);
    for (unsigned i = 0; i < count; ++i) {
        // Packed mip chains keep a running scanline pointer across levels.
        unsigned plane = count % formatPlanes;
        if ((!Data.HasPackedMipLevels() && Data.LevelCount != 1) ||
            (!pdest->HasPackedMipLevels() && pdest->LevelCount != 1)) {
            unsigned char *src = 0, *dst = 0;
            for (unsigned level = 0; level < Min(Data.LevelCount, pdest->LevelCount); ++level) {
                if (Data.HasPackedMipLevels()) {
                    Data.GetPlane(plane + level * formatPlanes, &splane);
                    src = src ? src : splane.pData;
                } else {
                    Data.GetPlane(i + level * formatPlanes, &splane);
                    src = splane.pData;
                }
                size_t srcPitch = splane.Pitch;
                unsigned long height = splane.Height;
                if (pdest->HasPackedMipLevels()) {
                    pdest->GetPlane(plane + level * formatPlanes, &dplane);
                    dst = dst ? dst : dplane.pData;
                } else {
                    pdest->GetPlane(i + level * formatPlanes, &dplane);
                    dst = dplane.pData;
                }
                size_t dstPitch = dplane.Pitch;
                size_t rows = format >= Image_DXT1 && format <= Image_LastDXT
                                  ? (size_t(height + 3) >> 2)
                                  : height;
                unsigned bytes = (splane.Width * ImageData::GetFormatBitsPerPixel(Data.Format)) >> 3;
                for (size_t y = 0; y < rows; ++y) {
                    copyScanline(dst, src, bytes, Data.pPalette, arg);
                    src += srcPitch;
                    dst += dstPitch;
                }
            }
        } else {
            Data.GetPlane(i, &splane);
            pdest->GetPlane(i, &dplane);
            unsigned char *src = splane.pData, *dst = dplane.pData;
            size_t rows = format >= Image_DXT1 && format <= Image_LastDXT
                              ? (size_t(splane.Height + 3) >> 2)
                              : splane.Height;
            unsigned bytes = (splane.Width * ImageData::GetFormatBitsPerPixel(Data.Format)) >> 3;
            for (size_t y = 0; y < rows; ++y) {
                copyScanline(dst, src, bytes, Data.pPalette, arg);
                src += splane.Pitch;
                dst += dplane.Pitch;
            }
        }
    }
    return true;
}
}
}
}   // namespace ns_Scaleform_Render_RawImage_Decode

// @f4 0x142139ef0  Scaleform/render/Render_Image.h:1783
namespace ns_Scaleform_Render_SubImage_Decode {
struct SubImage;
struct Image;

struct SubImage
{
    uint8_t pad0[0x28];
    Image* m28; // +0x28
};

struct Image
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
    virtual void GetImageType();
    virtual void GetFormat();
    virtual void GetSize();
    virtual void GetRect();
    virtual void GetMipmapCount();
    virtual void Decode();
};


void Scaleform_Render_SubImage_Decode(SubImage* apArg1)
{
    apArg1->m28->Decode();
}
}   // namespace ns_Scaleform_Render_SubImage_Decode

// @f4 0x142139f00  Scaleform/kernel/sf_allocator.h:359
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorMov_Scaleform_Render_TextureFormat_Destruct() {
}

// @f4 0x142139f10  Scaleform/kernel/sf_allocator.h:359
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorMov_unsigned_int64_Destruct() {
}

// @f4 0x142139f20  Scaleform/kernel/sf_allocator.h:365
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorMov_Scaleform_Render_TextureFormat_DestructArray() {
}

// @f4 0x142139f30  Scaleform/kernel/sf_allocator.h:365
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorMov_unsigned_int64_DestructArray() {
}

// @f4 0x142139f40  Scaleform/render/Render_Image.cpp:1562
namespace ns_Scaleform_Render_TextureManager_EndFrame {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {

struct TextureManager
{
    uint8_t unknown000[0x40];
    struct Callback
    {
        virtual void unknown000();
        virtual void unknown008();
        virtual void unknown010();
    }* callback;
};

}
}

void Scaleform_Render_TextureManager_EndFrame(Scaleform::Render::TextureManager* object)
{
    Scaleform::Render::TextureManager::Callback* callback = object->callback;
    if (callback != NULL)
        callback->unknown010();
}
}   // namespace ns_Scaleform_Render_TextureManager_EndFrame

// @f4 0x142139f60  Scaleform/kernel/SF_Atomic.h:828
// Atomically adds 'value' to the location pointed to by 'target' and returns its previous contents.
long Scaleform_AtomicInt_int_ExchangeAdd_Sync(volatile long *target, long value)
{
    return _InterlockedExchangeAdd(target, value);
}

// @f4 0x142139f70  Scaleform/kernel/SF_Atomic.h:712
namespace ns_Scaleform_AtomicOps_int_ExchangeAdd_Sync {
namespace Scaleform {

typedef volatile long AtomicLong;

template <typename T>
class AtomicOps;

template <>
class AtomicOps<int>
{
public:
    // src: PC_PDB_2019 0x142139f70
    static int ExchangeAdd_Sync(int volatile* p, int val);
};

} // namespace Scaleform

int Scaleform::AtomicOps<int>::ExchangeAdd_Sync(int volatile* p, int val)
{
    return _InterlockedExchangeAdd((Scaleform::AtomicLong*)p, val);
}
}   // namespace ns_Scaleform_AtomicOps_int_ExchangeAdd_Sync

// @f4 0x142139f80  Scaleform/kernel/SF_Atomic.h:711
namespace ns_Scaleform_AtomicOps_Scaleform_Render_Texture_Exchange_NoSync {
// The 8-byte atomic primitives the renderer's image code uses.
namespace Scaleform {

struct AtomicOpsRawBase {};

struct AtomicOpsRaw_8ByteImpl : AtomicOpsRawBase {
    static __int64 Exchange_NoSync(__int64 volatile* p, __int64 val);
};

} // namespace Scaleform

// src: PC_PDB_2019 0x142139f80
__int64 Scaleform::AtomicOpsRaw_8ByteImpl::Exchange_NoSync(__int64 volatile* p, __int64 val)
{
    return _InterlockedExchange64(p, val);
}
}   // namespace ns_Scaleform_AtomicOps_Scaleform_Render_Texture_Exchange_NoSync

// @f4 0x142139f90  Scaleform/kernel/SF_Atomic.h:748
namespace ns_Scaleform_AtomicValueBase_Scaleform_Render_Texture_Exchange_NoSync {
namespace Scaleform {

namespace Render {
class Texture;
}

// A value that is exchanged atomically; the value sits at offset 0 of the object.
template <class T>
class AtomicValueBase {
public:
    T Exchange_NoSync(T val);

private:
    T Value;
};

} // namespace Scaleform

// src: PC_PDB_2019 0x142139f90
template <class T>
T Scaleform::AtomicValueBase<T>::Exchange_NoSync(T val)
{
    return (T)_InterlockedExchange64((__int64*)&Value, (__int64)val);
}

template class Scaleform::AtomicValueBase<Scaleform::Render::Texture*>;
}   // namespace ns_Scaleform_AtomicValueBase_Scaleform_Render_Texture_Exchange_NoSync

// @f4 0x142139fa0  Scaleform/kernel/SF_Atomic.h:538
namespace ns_Scaleform_AtomicOpsRaw_8ByteImpl_Exchange_NoSync {
// src: PC_PDB_2019 0x142139fa0
// Scaleform::AtomicOpsRaw_8ByteImpl::Exchange_NoSync
// Stores val in *p and returns the value that was there, as one atomic exchange.

namespace Scaleform
{

class AtomicOpsRaw_8ByteImpl
{
public:
	static __int64 Exchange_NoSync(__int64 volatile* p, __int64 val);
};

__int64 AtomicOpsRaw_8ByteImpl::Exchange_NoSync(__int64 volatile* p, __int64 val)
{
	return _InterlockedExchange64(p, val);
}

}   // namespace Scaleform
}   // namespace ns_Scaleform_AtomicOpsRaw_8ByteImpl_Exchange_NoSync

// @f4 0x142139fb0  Scaleform/render/Render_Image.h:1202
namespace ns_Scaleform_Render_TextureManager_ServiceCommand_Execute {
struct ServiceCommand;
struct TextureManager;

struct ServiceCommand
{
    uint8_t pad0[0x10];
    TextureManager* pManager; // +0x10
};

struct TextureManager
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
};


void Scaleform_Render_TextureManager_ServiceCommand_Execute(ServiceCommand* apArg1)
{
    apArg1->pManager->vf8();
}
}   // namespace ns_Scaleform_Render_TextureManager_ServiceCommand_Execute

// @f4 0x142139fc0  Scaleform/kernel/sf_allocator.h:165
namespace ns_Scaleform_AllocatorBaseLH_72_Free {
struct MemoryHeap;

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

void Scaleform_AllocatorBaseLH_72_Free(void* p)
{
    Scaleform_Memory_pGlobalHeap->vf12(p);
}
}   // namespace ns_Scaleform_AllocatorBaseLH_72_Free

// @f4 0x142139fe0  Scaleform/render/Render_Color.h:219
namespace ns_Scaleform_Render_Color_FromColor32 {
namespace Scaleform {
namespace Render {

class Color
{
public:
    unsigned long Raw;

    Color() {}
    Color(const Color& other) : Raw(other.Raw) {}
    ~Color() {}

    static Color FromColor32(unsigned long c);
};

// src: PC_PDB_2019 0x142139fe0
Color Color::FromColor32(unsigned long c)
{
    Color result;
    result.Raw = c;
    return result;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Color_FromColor32

// @f4 0x142139ff0  Scaleform/render/Render_Image.cpp:548
namespace ns_Scaleform_Render_GImageBase_BernsteinHash {
// src: PC_PDB_2019 0x142139ff0
// Scaleform::Render::GImageBase_BernsteinHash
// Original source file: Scaleform/Render/Render_Image.cpp
//
// Bernstein hash over a raw buffer: fold the running value forward by 33 and mix in one byte at a
// time, walking the buffer from its last byte back to the first. An empty buffer leaves the seed
// untouched, so it is returned as the hash.

namespace Scaleform
{
	namespace Render
	{
		unsigned __int64 GImageBase_BernsteinHash(void const* pdataIn, unsigned __int64 size, unsigned __int64 seed)
		{
			unsigned __int64 uiHash = seed;
			unsigned char const* pData = static_cast<unsigned char const*>(pdataIn);

			while (size > 0)
			{
				--size;
				uiHash = static_cast<unsigned __int64>(pData[size]) ^ (uiHash * 33);
			}

			return uiHash;
		}
	}
}
}   // namespace ns_Scaleform_Render_GImageBase_BernsteinHash

// @f4 0x14213a020  Scaleform/render/Render_Image.h:1689
namespace ns_Scaleform_Render_RawImage_GetAsImage {
struct RawImage
{
    void* Scaleform_Render_RawImage_GetAsImage();
};

void* RawImage::Scaleform_Render_RawImage_GetAsImage()
{
    return this;
}
}   // namespace ns_Scaleform_Render_RawImage_GetAsImage

// @f4 0x14213a030  Scaleform/render/Render_Image.h:1788
namespace ns_Scaleform_Render_SubImage_GetAsImage {
struct SubImage
{
    void* Scaleform_Render_SubImage_GetAsImage();
};

void* SubImage::Scaleform_Render_SubImage_GetAsImage()
{
    return this;
}
}   // namespace ns_Scaleform_Render_SubImage_GetAsImage

// @f4 0x14213a040  Scaleform/render/Render_Image.h:1741
namespace ns_Scaleform_Render_TextureImage_GetAsImage {
struct TextureImage
{
    void* Scaleform_Render_TextureImage_GetAsImage();
};

void* TextureImage::Scaleform_Render_TextureImage_GetAsImage()
{
    return this;
}
}   // namespace ns_Scaleform_Render_TextureImage_GetAsImage

// @f4 0x14213a050  Scaleform/render/Render_Image.h:661
namespace ns_Scaleform_Render_ImageData_GetBitsPerPixel {
struct ImageData;

struct ImageData
{
    int m0; // +0x0
    void GetBitsPerPixel();
};

void Scaleform_Render_ImageData_GetFormatBitsPerPixel(int, int);

void ImageData::GetBitsPerPixel()
{
    Scaleform_Render_ImageData_GetFormatBitsPerPixel(m0, 0);
}
}   // namespace ns_Scaleform_Render_ImageData_GetBitsPerPixel

// @f4 0x14213a060  Scaleform/render/Render_Image.cpp:2081
namespace ns_Scaleform_Render_Texture_GetBytes {
namespace Scaleform {

inline unsigned int Blocks(unsigned int v) { unsigned int b = (v + 3) >> 2; return b < 1 ? 1 : b; }

namespace Render {

enum ImageFormat { Image_None = 0 };

struct ImageData
{
    static unsigned __int64 GetFormatPitch(ImageFormat format, unsigned long width, unsigned int alignment);
};

class Texture
{
public:
    virtual ~Texture();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ImageFormat GetFormat() const;      // 0x20
    virtual unsigned __int64 GetBytes(int* memRegion) const;

    char pad08[0x28];
    unsigned long ImgSizeW;     // 0x30
    unsigned long ImgSizeH;     // 0x34
};

// src: PC_PDB_2019 0x14213a060
unsigned __int64 Texture::GetBytes(int* memRegion) const
{
    if (memRegion)
        *memRegion = 1;
    unsigned long w = ImgSizeW;
    unsigned long h = ImgSizeH;
    ImageFormat fmt = GetFormat();
    unsigned int base = fmt & 0xfff;
    if (base == 0x32)
        return Blocks(w) * Blocks(h) * 8;
    if (base - 0x33 > 2 && base - 0x40 > 1)
        return ImageData::GetFormatPitch(fmt, w, 0) * h;
    return Blocks(w) * Blocks(h) * 16;
}

}
}
}   // namespace ns_Scaleform_Render_Texture_GetBytes

// @f4 0x14213a180  Scaleform/render/Render_Image.h:1678
namespace ns_Scaleform_Render_RawImage_GetFormat {
struct RawImage
{
    char pad[40];
    int f;
    int Scaleform_Render_RawImage_GetFormat();
};

int RawImage::Scaleform_Render_RawImage_GetFormat()
{
    return f;
}
}   // namespace ns_Scaleform_Render_RawImage_GetFormat

// @f4 0x14213a190  Scaleform/render/Render_Image.h:1770
namespace ns_Scaleform_Render_SubImage_GetFormat {
struct SubImage;
struct Image;

struct SubImage
{
    uint8_t pad0[0x28];
    Image* m28; // +0x28
};

struct Image
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
};


void Scaleform_Render_SubImage_GetFormat(SubImage* apArg1)
{
    apArg1->m28->vf4();
}
}   // namespace ns_Scaleform_Render_SubImage_GetFormat

// @f4 0x14213a1a0  Scaleform/render/Render_Image.h:1729
namespace ns_Scaleform_Render_TextureImage_GetFormat {
struct TextureImage
{
    char pad[40];
    int f;
    int Scaleform_Render_TextureImage_GetFormat();
};

int TextureImage::Scaleform_Render_TextureImage_GetFormat()
{
    return f;
}
}   // namespace ns_Scaleform_Render_TextureImage_GetFormat

// @f4 0x14213a1b0  Scaleform/render/Render_Image.cpp:641
namespace ns_Scaleform_Render_ImageData_GetFormatBitsPerPixel {
// src: PC_PDB_2019 0x14213a1b0
unsigned int LocalFn(int fmt) {
    switch (fmt & 0xfff) {
    case 1:
    case 2:
    case 51:
    case 52:
    case 53:
        return 32;
    case 3:
    case 4:
        return 24;
    case 50:
        return 16;
    case 9:
    case 100:
    case 200:
    case 201:
        return 8;
    case 56:
    case 57:
        return 2;
    case 54:
    case 55:
    case 58:
        return 4;
    default:
        return 0;
    }
}
}   // namespace ns_Scaleform_Render_ImageData_GetFormatBitsPerPixel

// @f4 0x14213a2f0  Scaleform/render/Render_Image.h:1284
namespace ns_Scaleform_Render_ImageBase_GetFormatNoConv {
typedef uint64_t (*Callback0R)(void);

uint32_t Scaleform_Render_ImageBase_GetFormatNoConv(int64_t *self)
{
  uint32_t value1;

  value1 = (uint32_t)(((Callback0R)(*(uint64_t *)(*self + 0x20)))());
  return value1 & 0xffefffff;
}
}   // namespace ns_Scaleform_Render_ImageBase_GetFormatNoConv

// @f4 0x14213a320  Scaleform/render/Render_Image.cpp:680
namespace ns_Scaleform_Render_ImageData_GetFormatPitch {
// src: PC_PDB_2019 0x14213a320
unsigned long long LocalFn(int fmt, unsigned int width) {
    switch (fmt & 0xfff) {
    case 9:
    case 61:
    case 64:
    case 100:
    case 200:
    case 201:
        return width;
    case 1:
    case 2:
        return width * 4;
    case 3:
    case 4:
        return (width + 1) * 3 & ~3U;
    case 50:
        return (unsigned int)(((width + 3) >> 2) * 8);
    case 51:
    case 52:
    case 53:
        return (unsigned int)(((width + 3) >> 2) * 16);
    case 56:
    case 57:
        return width >> 2;
    case 54:
    case 55:
    case 58:
    case 60:
    case 62:
    case 63:
        return width >> 1;
    default:
        return 0;
    }
}
}   // namespace ns_Scaleform_Render_ImageData_GetFormatPitch

// @f4 0x14213a480  Scaleform/render/Render_Image.cpp:626
// src: PC_PDB_2019 0x14213a480
// Number of image planes for a Scaleform render format.

unsigned int Scaleform_Render_ImageData_GetFormatPlaneCount(unsigned int fmt)
{
    switch (fmt & 0x0fff)
    {
    case 0:
        return 0;
    case 0xc8:
        return 3;
    case 0xc9:
        return 4;
    default:
        return 1;
    }
}

// @f4 0x14213a4b0  Scaleform/render/Render_Image.cpp:738
namespace ns_Scaleform_Render_ImageData_GetFormatPlaneSize {
namespace Scaleform { namespace Render
{
    typedef unsigned long UInt32;

    class Palette;
    class ImagePlane;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    template<class T>
    class Size
    {
    public:
        Size(T w, T h) : Width(w), Height(h) {}
        Size(const Size& sz) : Width(sz.Width), Height(sz.Height) {}

        T Width;
        T Height;
    };

    typedef Size<UInt32> ImageSize;

    enum ImageFormat
    {
        Image_None = 0,
        Image_Y8_U2_V2 = 200,
        Image_Y8_U2_V2_A8 = 201,
        ImageFormat_Mask = 0xFFF
    };

    class ImageData
    {
    public:
        static ImageSize GetFormatPlaneSize(ImageFormat fmt, const ImageSize& sz, unsigned plane);
    };

    // The U and V planes of the YUV formats are half size in each direction.
    // src: PC_PDB_2019 0x14213a4b0
    ImageSize ImageData::GetFormatPlaneSize(ImageFormat fmt, const ImageSize& sz, unsigned plane)
    {
        switch (fmt & ImageFormat_Mask)
        {
        case Image_Y8_U2_V2:
        case Image_Y8_U2_V2_A8:
            if ((plane == 1) || (plane == 2))
                return ImageSize(sz.Width / 2, sz.Height / 2);
        default:
            break;
        }
        return sz;
    }
} }
}   // namespace ns_Scaleform_Render_ImageData_GetFormatPlaneSize

// @f4 0x14213a4f0  Scaleform/render/Render_Image.cpp:722
namespace ns_Scaleform_Render_ImageData_GetFormatScanlineCount {
namespace Scaleform
{
namespace Render
{

enum ImageFormat
{
    ImageFormat_None = 0,
    ImageFormat_Invalid = 0x31,
    ImageFormat_A8R8G8B8 = 0x32,
    ImageFormat_Count
};

class ImageData
{
public:
    static unsigned __int64 GetFormatScanlineCount(ImageFormat fmt, unsigned long height, unsigned int plane);
};

// src: PC_PDB_2019 0x14213a4f0
unsigned __int64 ImageData::GetFormatScanlineCount(ImageFormat fmt, unsigned long height, unsigned int plane)
{
    switch (fmt & 0xfff)
    {
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
        return static_cast<unsigned __int64>(height + 3) >> 2;
    default:
        return height;
    }
}

}
}
}   // namespace ns_Scaleform_Render_ImageData_GetFormatScanlineCount

// @f4 0x14213a510  Scaleform/kernel/sf_array.h:65
// Fixed result: always reports four.
int Scaleform_ArrayConstPolicy_4_4_0_GetGranularity()
{
    return 4;
}

// @f4 0x14213a520  Scaleform/render/Render_Image.h:664
namespace ns_Scaleform_Render_ImageData_GetHeight {
struct ImageData;
struct ImagePlane;

struct ImageData
{
    uint8_t pad0[0x10];
    ImagePlane* m10; // +0x10
    int GetHeight();
};

struct ImagePlane
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};


int ImageData::GetHeight()
{
    return m10->m4;
}
}   // namespace ns_Scaleform_Render_ImageData_GetHeight

// @f4 0x14213a530  Scaleform/render/Render_Image.cpp:1228
namespace ns_Scaleform_Render_RawImage_GetImageData {
// src: PC_PDB_2019 0x14213a530
// Scaleform::Render::RawImage::GetImageData

namespace Scaleform { namespace Render {

class ImageData
{
public:
    ImageData& operator=(const ImageData& other);
};

class Image
{
private:
    unsigned char m_state[0x28];    // 0x00, state of the base image
};

class RawImage : public Image
{
public:
    bool GetImageData(ImageData* pdata);

private:
    ImageData Data;                 // 0x28
};

} } // namespace Scaleform::Render

bool Scaleform::Render::RawImage::GetImageData(Scaleform::Render::ImageData* pdata)
{
    *pdata = Data;
    return true;
}
}   // namespace ns_Scaleform_Render_RawImage_GetImageData

// @f4 0x14213a550  Scaleform/render/Render_Image.cpp:1739
namespace ns_Scaleform_Render_TextureManager_GetImageSwizzler {
extern int S1_Render_Image;
extern unsigned char Scaleform_Render_ImageSwizzler_vftable[];
extern void* swizzler;
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_TextureManager_GetImageSwizzler_swizzler();

void* Scaleform_Render_TextureManager_GetImageSwizzler()
{
    if ((S1_Render_Image & 1) == 0)
    {
        S1_Render_Image = S1_Render_Image | 1;
        swizzler = Scaleform_Render_ImageSwizzler_vftable;
        atexit_atonexit(atexit_Scaleform_Render_TextureManager_GetImageSwizzler_swizzler);
    }
    return &swizzler;
}
}   // namespace ns_Scaleform_Render_TextureManager_GetImageSwizzler

// @f4 0x14213a590  Scaleform/render/Render_Image.h:1677
namespace ns_Scaleform_Render_RawImage_GetImageType {
namespace Scaleform {
namespace Render {

class ImageBase {
public:
    enum ImageType {
        ImageType_None = 0,
        ImageType_Image = 1,
        ImageType_Texture = 2,
        ImageType_Depth = 3
    };
};

class Image : public ImageBase {
public:
    virtual ImageBase::ImageType GetImageType() const = 0;
};

class TextureImage : public Image {
public:
    virtual ImageBase::ImageType GetImageType() const;
};

// src: PC_PDB_2019 0x14213a590
Scaleform::Render::ImageBase::ImageType Scaleform::Render::TextureImage::GetImageType() const {
    return ImageType_Texture;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_RawImage_GetImageType

// @f4 0x14213a5a0  Scaleform/render/Render_Image.h:1769
namespace ns_Scaleform_Render_SubImage_GetImageType {
namespace Scaleform
{
namespace Render
{

class ImageBase
{
public:
    enum ImageType
    {
        ImageType_None = 0,
        ImageType_Image,
        ImageType_SubImage,
        ImageType_Texture,
        ImageType_Aliased,
        ImageType_External
    };
};

class Image
{
};

class SubImage : public Image
{
public:
    virtual ImageBase::ImageType GetImageType() const;
};

// src: PC_PDB_2019 0x14213a5a0
ImageBase::ImageType SubImage::GetImageType() const
{
    return ImageBase::ImageType_External;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_SubImage_GetImageType

// @f4 0x14213a5b0  Scaleform/render/Render_Image.h:1728
// Fixed result: always reports four.
int Scaleform_Render_TextureImage_GetImageType()
{
    return 4;
}

// @f4 0x14213a5c0  Scaleform/render/Render_Image.cpp:966
namespace ns_Scaleform_Render_Image_GetMatrix {
struct Quat
{
    float x;
    float y;
    float z;
    float w;
};

struct Transform
{
    Quat rotate;
    float translateX;
    float translateY;
    float translateZ;
    float scale;
};

struct Image
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Transform* transform;
};

void Scaleform_Render_Matrix2x4_float_Invert(Transform* out);

void Scaleform_Render_Image_GetMatrix(Image* node, Transform* mat)
{
    Transform* transform = node->transform;
    if (transform != 0)
    {
        *mat = *transform;
        Scaleform_Render_Matrix2x4_float_Invert(mat);
        return;
    }

    mat->rotate.x = 1.0f;
    mat->rotate.y = 0.0f;
    mat->rotate.z = 0.0f;
    mat->rotate.w = 0.0f;
    mat->translateX = 0.0f;
    mat->translateY = 1.0f;
    mat->translateZ = 0.0f;
    mat->scale = 0.0f;
}
}   // namespace ns_Scaleform_Render_Image_GetMatrix

// @f4 0x14213a630  Scaleform/render/Render_Image.cpp:978
namespace ns_Scaleform_Render_Image_GetMatrixInverse {
struct Image;
struct Object2;
struct Object3;

struct Image
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
};


bool Scaleform_Render_Image_GetMatrixInverse(Image* apArg1, Object3* mat)
{
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        mat->m0 = apArg1->m20->m0;
        mat->m4 = value->m4;
        mat->m8 = value->m8;
        mat->mc = value->mc;
        mat->m10 = value->m10;
        mat->m14 = value->m14;
        mat->m18 = value->m18;
        mat->m1c = value->m1c;
    }
    return (apArg1->m20 != 0);
}
}   // namespace ns_Scaleform_Render_Image_GetMatrixInverse

// @f4 0x14213a680  Scaleform/render/Render_Image.cpp:1429
namespace ns_Scaleform_Render_SubImage_GetMatrixInverse {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct SubImage;
struct Image;
struct Object3;
struct Object4;

struct SubImage
{
    unsigned char GetMatrixInverse(Object4* mat) const;
    uint8_t pad0[0x20];
    Object3* pInverseMatrix; // +0x20
    Image* pImage_pObject; // +0x28
};

struct Image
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual unsigned char vf16(void*);
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object4
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
};

void* Scaleform_Render_Matrix2x4_float_Append(void*, void*);

// src: PC_PDB_2019 0x14213a680
unsigned char SubImage::GetMatrixInverse(Object4* mat) const
{
    unsigned char result = this->pImage_pObject->vf16(mat);
    if (result == 0)
    {
        if (this->pInverseMatrix == 0)
        {
            return result;
        }
        Object3* value2 = this->pInverseMatrix;
        mat->m0 = this->pInverseMatrix->m0;
        mat->m4 = value2->m4;
        mat->m8 = value2->m8;
        mat->mc = value2->mc;
        mat->m10 = value2->m10;
        mat->m14 = value2->m14;
        mat->m18 = value2->m18;
        mat->m1c = value2->m1c;
    }
    if (this->pInverseMatrix != 0 && result != 0)
    {
        Scaleform_Render_Matrix2x4_float_Append(mat, this->pInverseMatrix);
    }
    return 1;
}
}   // namespace ns_Scaleform_Render_SubImage_GetMatrixInverse

// @f4 0x14213a720  Scaleform/render/Render_Image.cpp:111
namespace ns_Scaleform_Render_ImagePlane_GetMipLevel {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned short UInt16;
    typedef size_t UPInt;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    namespace Alg
    {
        template<class T>
        inline const T Max(const T a, const T b) { return (a > b) ? a : b; }
    }

    template<class T>
    class Size
    {
    public:
        Size(T w, T h) : Width(w), Height(h) {}

        T Width, Height;
    };

    namespace Render
    {
        typedef Size<unsigned> ImageSize;

        enum ImageFormat
        {
            Image_None = 0,
            Image_DXT1 = 50,
            Image_DXT3 = 51,
            Image_DXT5 = 53,  // 51..53: 16-byte blocks
            Image_BC_First16 = 64,  // 64..65: 16-byte blocks too
            Image_BC_Last16 = 65,
            Image_Y8_U2_V2 = 200,
            Image_Y8_U2_V2_A8 = 201,
            ImageFormat_Mask = 0xfff
        };

        class Palette;

        struct ImagePlane
        {
            void GetMipLevel(ImageFormat format, unsigned level, ImagePlane* p, unsigned plane = 0) const;

            ImageSize GetSize() const { return ImageSize(Width, Height); }

            void SetNextMipSize()
            {
                Width = Alg::Max(1u, (unsigned)Width / 2);
                Height = Alg::Max(1u, (unsigned)Height / 2);
            }

            ImagePlane& operator=(const ImagePlane& src)
            {
                Width = src.Width;
                Height = src.Height;
                Pitch = src.Pitch;
                DataSize = src.DataSize;
                pData = src.pData;
                return *this;
            }

            unsigned long Width;
            unsigned long Height;
            UPInt Pitch;
            UPInt DataSize;
            UByte* pData;
        };

        class ImageData
        {
        public:
            static unsigned GetFormatPlaneCount(ImageFormat fmt)
            {
                switch (fmt & ImageFormat_Mask)
                {
                case Image_None:
                    return 0;
                case Image_Y8_U2_V2:
                    return 3;
                case Image_Y8_U2_V2_A8:
                    return 4;
                default:
                    return 1;
                }
            }

            ImageFormat GetFormat() const { return Format; }

            static __declspec(noalias) UPInt GetFormatPitch(ImageFormat fmt, unsigned long width, unsigned plane = 0);

            static UPInt GetMipLevelSize(ImageFormat format, const ImageSize& sz, unsigned plane = 0)
            {
                unsigned fmt = format & ImageFormat_Mask;
                if (fmt == Image_DXT1)
                    return Alg::Max(1u, (sz.Width + 3) / 4) * Alg::Max(1u, (sz.Height + 3) / 4) * 8;
                if ((fmt >= Image_DXT3 && fmt <= Image_DXT5) || (fmt >= Image_BC_First16 && fmt <= Image_BC_Last16))
                    return Alg::Max(1u, (sz.Width + 3) / 4) * Alg::Max(1u, (sz.Height + 3) / 4) * 16;
                return GetFormatPitch(format, sz.Width, plane) * sz.Height;
            }

            void GetMipLevelPlane(unsigned mipLevel, unsigned plane, ImagePlane* pplane) const;

            ImageFormat Format;
            unsigned Use;
            UByte Flags;
            UByte LevelCount;
            UInt16 RawPlaneCount;
            ImagePlane* pPlanes;
            Ptr<Palette> pPalette;
            ImagePlane Plane0;
        };
    }
}

// Describes mip level `level` of this plane: steps the data pointer past each larger level, halving the size.
// src: PC_PDB_2019 0x14213a720
void Scaleform::Render::ImagePlane::GetMipLevel(ImageFormat format, unsigned level, ImagePlane* p, unsigned plane) const
{
    *p = *this;
    UPInt offset = 0;
    for (unsigned i = level; i > 0; i--)
    {
        UPInt levelSize = ImageData::GetMipLevelSize(format, p->GetSize(), plane);
        p->pData += levelSize;
        p->SetNextMipSize();
        p->Pitch = ImageData::GetFormatPitch(format, p->Width, plane);
        offset += levelSize;
    }
    p->DataSize = DataSize - offset;
}
}   // namespace ns_Scaleform_Render_ImagePlane_GetMipLevel

// @f4 0x14213a8b0  Scaleform/render/Render_Image.h:650
namespace ns_Scaleform_Render_ImageData_GetMipLevelPlane {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned short UInt16;
    typedef size_t UPInt;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    namespace Render
    {
        enum ImageFormat
        {
            Image_None = 0,
            Image_Y8_U2_V2 = 200,
            Image_Y8_U2_V2_A8 = 201,
            ImageFormat_Mask = 0xfff
        };

        class Palette;

        struct ImagePlane
        {
            void GetMipLevel(ImageFormat format, unsigned level, ImagePlane* p, unsigned plane = 0) const;

            ImagePlane& operator=(const ImagePlane& src)
            {
                Width = src.Width;
                Height = src.Height;
                Pitch = src.Pitch;
                DataSize = src.DataSize;
                pData = src.pData;
                return *this;
            }

            unsigned long Width;
            unsigned long Height;
            UPInt Pitch;
            UPInt DataSize;
            UByte* pData;
        };

        class ImageData
        {
        public:
            static unsigned GetFormatPlaneCount(ImageFormat fmt)
            {
                switch (fmt & ImageFormat_Mask)
                {
                case Image_None:
                    return 0;
                case Image_Y8_U2_V2:
                    return 3;
                case Image_Y8_U2_V2_A8:
                    return 4;
                default:
                    return 1;
                }
            }

            ImageFormat GetFormat() const { return Format; }

            void GetMipLevelPlane(unsigned mipLevel, unsigned plane, ImagePlane* pplane) const;

            ImageFormat Format;
            unsigned Use;
            UByte Flags;
            UByte LevelCount;
            UInt16 RawPlaneCount;
            ImagePlane* pPlanes;
            Ptr<Palette> pPalette;
            ImagePlane Plane0;
        };
    }
}

// Returns plane `plane` of mip level mipLevel: stored directly when the image keeps one plane per level, otherwise
// computed from the level-0 plane.
// src: PC_PDB_2019 0x14213a8b0
void Scaleform::Render::ImageData::GetMipLevelPlane(unsigned mipLevel, unsigned plane, ImagePlane* pplane) const
{
    unsigned formatPlaneCount = GetFormatPlaneCount(GetFormat());
    unsigned planeIndex = mipLevel * formatPlaneCount + plane;

    if (planeIndex < RawPlaneCount)
    {
        *pplane = pPlanes[planeIndex];
    }
    else
    {
        unsigned rawPlane = planeIndex % RawPlaneCount;
        pPlanes[rawPlane].GetMipLevel(GetFormat(), planeIndex / RawPlaneCount, pplane, rawPlane);
    }
}
}   // namespace ns_Scaleform_Render_ImageData_GetMipLevelPlane

// @f4 0x14213a950  Scaleform/render/Render_Image.cpp:754
namespace ns_Scaleform_Render_ImageData_GetMipLevelSize {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;

    namespace Alg
    {
        template<class T>
        inline const T Max(const T a, const T b)
        {
            return (a < b) ? b : a;
        }
    }

    namespace Render
    {
        template<class T>
        class Size
        {
        public:
            T Width;
            T Height;
        };

        typedef Size<UInt32> ImageSize;

        enum ImageFormat
        {
            Image_DXT1 = 50,
            Image_DXT3 = 51,
            Image_DXT5 = 52,
            Image_BC4 = 53,
            Image_BC6 = 64,
            Image_BC7 = 65,
            ImageFormat_Mask = 0xFFF
        };

        class ImageData
        {
        public:
            static UPInt GetFormatPitch(ImageFormat format, UInt32 width, unsigned plane);
            static UPInt GetMipLevelSize(ImageFormat format, const ImageSize& sz, unsigned plane);
        };

        // Block-compressed formats store 4x4 blocks of 8 (DXT1) or 16 bytes.
        // src: PC_PDB_2019 0x14213a950
        UPInt ImageData::GetMipLevelSize(ImageFormat format, const ImageSize& sz, unsigned plane)
        {
            const unsigned fmt = format & ImageFormat_Mask;
            if (fmt == Image_DXT1)
                return Alg::Max<UInt32>((sz.Width + 3) / 4, 1) * Alg::Max<UInt32>((sz.Height + 3) / 4, 1) * 8;
            else if (fmt == Image_DXT3 || fmt == Image_DXT5 || fmt == Image_BC4 || fmt == Image_BC6 || fmt == Image_BC7)
                return Alg::Max<UInt32>((sz.Width + 3) / 4, 1) * Alg::Max<UInt32>((sz.Height + 3) / 4, 1) * 16;
            return GetFormatPitch(format, sz.Width, plane) * sz.Height;
        }
    }
}
}   // namespace ns_Scaleform_Render_ImageData_GetMipLevelSize

// @f4 0x14213a9f0  Scaleform/render/Render_Image.cpp:770
namespace ns_Scaleform_Render_ImageData_GetMipLevelsSize {
namespace Scaleform {
namespace Render {

enum ImageFormat { Image_None = 0 };

template <class T>
class Size
{
public:
    T Width, Height;
};

class ImageData
{
public:
    static unsigned __int64 GetFormatPitch(ImageFormat format, unsigned long width, unsigned int plane);
    static unsigned __int64 GetMipLevelsSize(ImageFormat format, const Size<unsigned long>& sz, unsigned int levels, unsigned int plane);
};

inline unsigned int MaxOne(unsigned int v) { return 1 > v ? 1 : v; }

// src: PC_PDB_2019 0x14213a9f0
unsigned __int64 ImageData::GetMipLevelsSize(ImageFormat format, const Size<unsigned long>& sz, unsigned int levels, unsigned int plane)
{
    unsigned __int64 size = 0;
    unsigned int w = sz.Width;
    unsigned int h = sz.Height;
    for (; levels; --levels)
    {
        unsigned __int64 delta;
        unsigned int fmt = format & 0xfff;
        if (fmt == 0x32)
            delta = (MaxOne((h + 3) / 4) * MaxOne((w + 3) / 4)) * 8;
        else if (fmt - 0x33 <= 2 || fmt - 0x40 <= 1)
            delta = (MaxOne((w + 3) / 4) * MaxOne((h + 3) / 4)) * 16;
        else
            delta = GetFormatPitch(format, w, plane) * h;
        size += delta;
        w = MaxOne(w >> 1);
        h = MaxOne(h >> 1);
    }
    return size;
}

}
}
}   // namespace ns_Scaleform_Render_ImageData_GetMipLevelsSize

// @f4 0x14213aae0  Scaleform/render/Render_Image.h:1681
namespace ns_Scaleform_Render_RawImage_GetMipmapCount {
namespace Scaleform {
namespace Render {

struct ImageData
{
    unsigned short Width;
    unsigned short Height;
    unsigned int Pitch;
    unsigned char Format;
    unsigned char MipCount;
};

class Image
{
    unsigned char _base[40];
};

class RawImage : public Image
{
public:
    ImageData Data;

    // src: PC_PDB_2019 0x14213aae0
    unsigned int GetMipmapCount() const;
};

unsigned int RawImage::GetMipmapCount() const
{
    return Data.MipCount;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_RawImage_GetMipmapCount

// @f4 0x14213aaf0  Scaleform/render/Render_Image.h:1773
namespace ns_Scaleform_Render_SubImage_GetMipmapCount {
struct SubImage;
struct Image;

struct SubImage
{
    uint8_t pad0[0x28];
    Image* pImage; // +0x28
};

struct Image
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
    virtual void GetImageType();
    virtual void GetFormat();
    virtual void GetSize();
    virtual void GetRect();
    virtual void GetMipmapCount();
};


void Scaleform_Render_SubImage_GetMipmapCount(SubImage* apArg1)
{
    apArg1->pImage->GetMipmapCount();
}
}   // namespace ns_Scaleform_Render_SubImage_GetMipmapCount

// @f4 0x14213ab00  Scaleform/render/Render_Image.h:878
namespace ns_Scaleform_Render_Texture_GetMipmapCount {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {

class Texture
{
public:
    unsigned int GetMipmapCount() const;

    uint8_t unknown000[0x3c];
    uint8_t mipmapCount;
    uint8_t unknown03d;
    uint8_t flags;
};

unsigned int Texture::GetMipmapCount() const
{
    if (flags & 2)
        return 1;
    return mipmapCount;
}

} }
}   // namespace ns_Scaleform_Render_Texture_GetMipmapCount

// @f4 0x14213ab20  Scaleform/render/Render_Image.h:1732
namespace ns_Scaleform_Render_TextureImage_GetMipmapCount {
namespace Scaleform {

template <class T>
class AtomicPtr {
public:
    T* volatile Value;

    operator T*() const { return Value; }
    T* operator->() const { return Value; }
};

namespace Render {

class Texture {
public:
    uint8_t pad00[0x3C];
    uint8_t MipLevels;
    uint8_t pad3D;
    uint8_t TextureFlags;

    unsigned int GetMipmapCount() const {
        return (TextureFlags & 2) ? 1 : MipLevels;
    }
};

class Image {
public:
    virtual ~Image();
    uint8_t pad08[0x08];
    AtomicPtr<Texture> pTexture;
};

class TextureImage : public Image {
public:
    virtual unsigned int GetMipmapCount() const;
};

// src: PC_PDB_2019 0x14213ab20
unsigned int TextureImage::GetMipmapCount() const {
    if (pTexture) {
        return pTexture->GetMipmapCount();
    }
    return 1;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TextureImage_GetMipmapCount

// @f4 0x14213ab40  Scaleform/render/Render_Image.cpp:369
extern void Scaleform_Render_ImageData_GetPixelInScanline(uint64_t, uint64_t, uint64_t, uint32_t);

uint32_t * Scaleform_Render_ImageData_GetPixel(int64_t argument1,uint32_t *argument2,uint32_t argument3,uint32_t argument4)
{
  uint32_t *value1;

  value1 = *(uint32_t **)(argument1 + 0x10);
  if ((argument3 < *value1) && (argument4 < value1[1])) {
    Scaleform_Render_ImageData_GetPixelInScanline((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(*(int64_t *)(value1 + 2) * (uint64_t)argument4 + *(int64_t *)(value1 + 6)), (uint32_t)(argument3));
    return argument2;
  }
  *argument2 = 0;
  return argument2;
}

// @f4 0x14213ab90  Scaleform/render/Render_Image.cpp:379
namespace ns_Scaleform_Render_ImageData_GetPixelInScanline {
// src: PC_PDB_2019 0x14213ab90 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, enum values)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (enum values)
        enum ImageFormat
        {
            Image_R8G8B8A8 = 1,
            Image_B8G8R8A8 = 2,
            Image_R8G8B8 = 3,
            Image_B8G8R8 = 4,
            Image_A8 = 9,
            Image_PS3_A8R8G8B8 = 0x3001,
            ImageFormat_Convertible = 0x100000
        };

        // src: PDB 1.10.155 (members, constructors, SetRGBA, SetColor)
        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color() {}
            Color(const Color& c) : Channels(c.Channels) {}

            void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }
            void SetColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { SetRGBA(r, g, b, a); }

            Rgb32 Channels;
        };

        // src: PDB 1.10.155 (member, GetFormatNoConv, GetPixelInScanline)
        class ImageData
        {
        public:
            ImageFormat GetFormatNoConv() const { return (ImageFormat)(Format & ~ImageFormat_Convertible); }

            Color GetPixelInScanline(const unsigned char* pline, unsigned int x) const;

            ImageFormat Format;
        };

        Color ImageData::GetPixelInScanline(const unsigned char* pline, unsigned int x) const
        {
            // four bytes per pixel, channel order by format
            Color color;
            switch (GetFormatNoConv())
            {
            case Image_B8G8R8A8:
                color.SetColor(*(pline + x * 4 + 2), *(pline + x * 4 + 1), *(pline + x * 4 + 0), *(pline + x * 4 + 3));
                break;
            case Image_R8G8B8A8:
                color.SetColor(*(pline + x * 4 + 0), *(pline + x * 4 + 1), *(pline + x * 4 + 2), *(pline + x * 4 + 3));
                break;
            case Image_R8G8B8:
                color.SetColor(*(pline + x * 4 + 0), *(pline + x * 4 + 1), *(pline + x * 4 + 2), 0xFF);
                break;
            case Image_B8G8R8:
                color.SetColor(*(pline + x * 4 + 2), *(pline + x * 4 + 1), *(pline + x * 4 + 0), 0xFF);
                // no break here: this format goes on into the alpha-only case, as in the game
            case Image_A8:
                color.SetColor(0xFF, 0xFF, 0xFF, *(pline + x * 4 + 0));
                break;
            case Image_PS3_A8R8G8B8:
                color.SetColor(*(pline + x * 4 + 1), *(pline + x * 4 + 2), *(pline + x * 4 + 3), *(pline + x * 4 + 0));
                break;
            default:
                break;
            }
            return color;
        }
    }
}
}   // namespace ns_Scaleform_Render_ImageData_GetPixelInScanline

// @f4 0x14213acd0  Scaleform/render/Render_Image.cpp:800
namespace ns_Scaleform_Render_ImageSwizzler_GetPixelInScanline {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
};

void Scaleform_Render_ImageData_GetPixelInScanline(void*, void*, void*);

void* Scaleform_Render_ImageSwizzler_GetPixelInScanline(void* apArg1, void* apArg2, Object* ctx)
{
    Scaleform_Render_ImageData_GetPixelInScanline(ctx->m10, apArg2, ctx->m8);
    return apArg2;
}
}   // namespace ns_Scaleform_Render_ImageSwizzler_GetPixelInScanline

// @f4 0x14213acf0  Scaleform/render/Render_Image.cpp:291
namespace ns_Scaleform_Render_ImageData_GetPlane {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {

enum ImageFormat {
    ImageFormat_Unknown = 0
};

struct ImagePlane {
    uint32_t unknown000;
    uint32_t unknown004;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;

    void GetMipLevel(ImageFormat format, unsigned int level, ImagePlane* outPlane, unsigned int index) const;
};

struct ImageData {
    ImageFormat format;
    uint8_t unknown004[0x6];
    uint16_t count;
    uint8_t unknown00c[0x4];
    ImagePlane* planes;
};

}
}

void Scaleform_Render_ImageData_GetPlane(const Scaleform::Render::ImageData* image, unsigned int index, Scaleform::Render::ImagePlane* pplane)
{
    if (index < image->count) {
        const Scaleform::Render::ImagePlane* source = &image->planes[index];
        pplane->unknown000 = source->unknown000;
        pplane->unknown004 = source->unknown004;
        pplane->unknown008 = source->unknown008;
        pplane->unknown010 = source->unknown010;
        pplane->unknown018 = source->unknown018;
    } else {
        unsigned int level = index / image->count;
        unsigned int planeIndex = index % image->count;
        image->planes[planeIndex].GetMipLevel(image->format, level, pplane, planeIndex);
    }
}
}   // namespace ns_Scaleform_Render_ImageData_GetPlane

// @f4 0x14213ad60  Scaleform/render/Render_Image.cpp:286
struct Dims
{
    uint64_t unk00;
    uint8_t flags;
    uint8_t count;
    uint16_t size;
};

int Scaleform_Render_ImageData_GetPlaneCount(const Dims* dims)
{
    int count;
    if ((dims->flags & 1) != 0)
        count = dims->count;
    else
        count = 1;

    int size = dims->size;
    return size * count;
}

// @f4 0x14213ad80  Scaleform/render/Render_Image.h:645
namespace ns_Scaleform_Render_ImageData_GetPlaneRef {
struct ImageData
{
    uint64_t unk00;
    uint64_t unk08;
    void* entries;
    void* GetPlaneRef(uint32_t index);
};

void* ImageData::GetPlaneRef(uint32_t plane)
{
    return (uint8_t*)entries + (uint64_t)plane * 32;
}
}   // namespace ns_Scaleform_Render_ImageData_GetPlaneRef

// @f4 0x14213ad90  Scaleform/render/Render_Image.h:646
namespace ns_Scaleform_Render_ImageData_GetPlaneRef_2 {
struct ImageData
{
    uint64_t unk00;
    uint64_t unk08;
    void* entries;
    void* GetPlaneRef(uint32_t index);
};

void* ImageData::GetPlaneRef(uint32_t plane)
{
    return (uint8_t*)entries + (uint64_t)plane * 32;
}
}   // namespace ns_Scaleform_Render_ImageData_GetPlaneRef_2

// @f4 0x14213ada0  Scaleform/kernel/SF_RefCount.h:530
namespace ns_Scaleform_Ptr_Scaleform_Render_Palette_GetPtr {
struct Obj
{
    void* f;
    void* Scaleform_Ptr_Scaleform_Render_Palette_GetPtr();
};

void* Obj::Scaleform_Ptr_Scaleform_Render_Palette_GetPtr()
{
    return f;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Palette_GetPtr

// @f4 0x14213adb0  Scaleform/render/Render_Image.h:1774
namespace ns_Scaleform_Render_SubImage_GetRect {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};


Object2* Scaleform_Render_SubImage_GetRect(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m30;
    apArg2->m4 = apArg1->m34;
    apArg2->m8 = apArg1->m38;
    apArg2->mc = apArg1->m3c;
    return apArg2;
}
}   // namespace ns_Scaleform_Render_SubImage_GetRect

// @f4 0x14213add0  Scaleform/render/Render_Image.h:669
namespace ns_Scaleform_Render_ImageData_GetScanline {
namespace Scaleform { namespace Render {

enum ImageFormat { Image_None = 0 };

// One plane of image pixels.
struct ImagePlane {
    const uint8_t* GetScanline(unsigned y) const { return pData + Pitch * y; }

    unsigned Width;
    unsigned Height;
    size_t Pitch;       // 0x08
    size_t DataSize;    // 0x10
    uint8_t* pData;     // 0x18
};

class Palette;

// The pixels of an image, as one or more planes.
class ImageData {
public:
    const uint8_t* GetScanline(unsigned y) const;

    ImageFormat Format;
    unsigned Use;
    uint8_t Flags;
    uint8_t LevelCount;
    uint16_t RawPlaneCount;
    ImagePlane* pPlanes;    // 0x10
    Palette* pPalette;      // 0x18
    ImagePlane Plane0;      // 0x20
};

// src: PC_PDB_2019 0x14213add0
const uint8_t* ImageData::GetScanline(unsigned y) const
{
    return pPlanes[0].GetScanline(y);
}

} }
}   // namespace ns_Scaleform_Render_ImageData_GetScanline

// @f4 0x14213adf0  Scaleform/render/Render_Image.h:670
int64_t Scaleform_Render_ImageData_GetScanline(int64_t self,uint32_t y)
{
  return *(int64_t *)(*(int64_t *)(self + 0x10) + 8) * (uint64_t)y +
         *(int64_t *)(*(int64_t *)(self + 0x10) + 0x18);
}

// @f4 0x14213ae10  Scaleform/render/Render_Image.h:361
namespace ns_Scaleform_Render_ImagePlane_GetScanline {
struct ImagePlane {
    uint64_t unk00;
    uint64_t stride;
    uint64_t unk10;
    uint8_t* base;
    uint8_t* GetScanline(uint32_t index);
};

uint8_t* ImagePlane::GetScanline(uint32_t y) {
    return base + stride * y;
}
}   // namespace ns_Scaleform_Render_ImagePlane_GetScanline

// @f4 0x14213ae20  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_TextureFormat {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_TextureFormat();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_TextureFormat()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_TextureFormat

// @f4 0x14213ae30  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_uint64 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_uint64();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_uint64()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_uint64

// @f4 0x14213ae40  Scaleform/render/render_types2d.h:452
struct Scaleform_Render_Rect_unsigned_long_GetSize_Point
{
    int32_t x;
    int32_t y;
    int32_t endX;
    int32_t endY;
};

Scaleform_Render_Rect_unsigned_long_GetSize_Point& Scaleform_Render_Rect_unsigned_long_GetSize(const Scaleform_Render_Rect_unsigned_long_GetSize_Point* source, Scaleform_Render_Rect_unsigned_long_GetSize_Point* result)
{
    result->x = source->endX - source->x;
    result->y = source->endY - source->y;
    return *result;
}

// @f4 0x14213ae60  Scaleform/render/Render_Image.h:665
namespace ns_Scaleform_Render_ImageData_GetSize {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
};


Object3* Scaleform_Render_ImageData_GetSize(Object* apArg1, Object3* apArg2)
{
    Object2* value = apArg1->m10;
    apArg2->m0 = apArg1->m10->m0;
    apArg2->m4 = value->m4;
    return apArg2;
}
}   // namespace ns_Scaleform_Render_ImageData_GetSize

// @f4 0x14213ae80  Scaleform/render/Render_Image.h:322
namespace ns_Scaleform_Render_ImagePlane_GetSize {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};


Object2* Scaleform_Render_ImagePlane_GetSize(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m0;
    apArg2->m4 = apArg1->m4;
    return apArg2;
}
}   // namespace ns_Scaleform_Render_ImagePlane_GetSize

// @f4 0x14213ae90  Scaleform/render/Render_Image.h:1680
namespace ns_Scaleform_Render_RawImage_GetSize {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
};


Object3* Scaleform_Render_RawImage_GetSize(Object* apArg1, Object3* apArg2)
{
    Object2* value = apArg1->m38;
    apArg2->m0 = apArg1->m38->m0;
    apArg2->m4 = value->m4;
    return apArg2;
}
}   // namespace ns_Scaleform_Render_RawImage_GetSize

// @f4 0x14213aeb0  Scaleform/render/Render_Image.h:1772
namespace ns_Scaleform_Render_SubImage_GetSize {
struct Object;
struct Image;

struct Object
{
    uint8_t pad0[0x28];
    Image* m28; // +0x28
};

struct Image
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*);
};


void* Scaleform_Render_SubImage_GetSize(Object* apArg1, void* apArg2)
{
    apArg1->m28->vf5(apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_Render_SubImage_GetSize

// @f4 0x14213aee0  Scaleform/render/Render_Image.h:1731
namespace ns_Scaleform_Render_TextureImage_GetSize {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x2c];
    int m2c; // +0x2c
    int m30; // +0x30
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};


Object2* Scaleform_Render_TextureImage_GetSize(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m2c;
    apArg2->m4 = apArg1->m30;
    return apArg2;
}
}   // namespace ns_Scaleform_Render_TextureImage_GetSize

// @f4 0x14213aef0  Scaleform/render/Render_Image.cpp:1375
namespace ns_Scaleform_Render_RawImage_GetTexture {
namespace Scaleform
{
namespace Render
{
    class TextureManager;
    class ImageBase;
    class ImageUpdateSync;
    class ImageHeap;
    class Matrix2F;

    struct ImageSize
    {
        unsigned long Width;
        unsigned long Height;

        ImageSize(unsigned long width, unsigned long height) : Width(width), Height(height) {}
        ImageSize(const ImageSize& size) : Width(size.Width), Height(size.Height) {}
    };

    struct ImagePlane
    {
        unsigned long Width;
        unsigned long Height;
        size_t Pitch;
        size_t DataSize;
        unsigned char* pData;
    };

    struct ImageData
    {
        unsigned int Format;
        unsigned int Use;
        unsigned char Flags;
        unsigned char LevelCount;
        uint16_t RawPlaneCount;
        ImagePlane* pPlanes;

        ImageSize GetSize() const
        {
            return ImageSize(pPlanes[0].Width, pPlanes[0].Height);
        }
    };

    struct TextureManagerLocks
    {
        const void* dispatch;
        long refCount;
        TextureManager* pManager;
    };

    struct Texture
    {
        const void* dispatch;
        long refCount;
        Texture* pPrev;
        Texture* pNext;
        TextureManagerLocks* pManagerLocks;

        TextureManager* GetManager() const
        {
            TextureManagerLocks* locks = pManagerLocks;
            return locks ? locks->pManager : 0;
        }
    };

    class ImageBase
    {
    public:
        virtual ~ImageBase();

    private:
        long refCount;
    };

    class Image : public ImageBase
    {
    protected:
        Texture* volatile pTexture;
        ImageUpdateSync* pUpdateSync;
        Matrix2F* pInverseMatrix;
    };

    class TextureManager
    {
    public:
        virtual ~TextureManager();
        virtual Texture* CreateTexture(unsigned int format, unsigned char mipLevels,
                                       const ImageSize& size, unsigned int use, ImageBase* image,
                                       ImageHeap* heap);
    };

    class RawImage : public Image
    {
        ImageData Data;

    public:
        Texture* GetTexture(TextureManager* pmanager);
    };
}
}

Scaleform::Render::Texture* Scaleform::Render::RawImage::GetTexture(TextureManager* pmanager)
{
    if (pTexture && pTexture->GetManager() == pmanager)
        return pTexture;
    if (!pmanager)
        return 0;

    pTexture = 0;
    Texture* texture = pmanager->CreateTexture(Data.Format, (&Data.LevelCount)[0], Data.GetSize(),
                                               Data.Use & ~0xc0u, this, 0);
    pTexture = texture;
    return texture;
}
}   // namespace ns_Scaleform_Render_RawImage_GetTexture

// @f4 0x14213af90  Scaleform/render/Render_Image.h:1784
namespace ns_Scaleform_Render_SubImage_GetTexture {
struct SubImage;
struct Image;

struct SubImage
{
    uint8_t pad0[0x28];
    Image* pImage; // +0x28
};

struct Image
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
};


void Scaleform_Render_SubImage_GetTexture(SubImage* apArg1)
{
    apArg1->pImage->vf21();
}
}   // namespace ns_Scaleform_Render_SubImage_GetTexture

// @f4 0x14213afa0  Scaleform/render/Render_Image.h:1189
namespace ns_Scaleform_Render_TextureManager_GetTextureCache {
// src: PC_PDB_2019 0x14213afa0
namespace Scaleform {
namespace Render {

class TextureCache;

class TextureManager {
public:
    TextureCache* GetTextureCache() const;
private:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    TextureCache* pTextureCache;
};

TextureCache* TextureManager::GetTextureCache() const {
    return pTextureCache;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TextureManager_GetTextureCache

// @f4 0x14213afb0  Scaleform/render/Render_Image.h:860
namespace ns_Scaleform_Render_Texture_GetTextureManager {
struct TextureManagerLocks
{
    uint64_t unk00;
    uint64_t unk08;
    void* pManager;
};

struct Texture
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TextureManagerLocks* unk20;
    void* GetTextureManager();
};

void* Texture::GetTextureManager()
{
    TextureManagerLocks* inner = unk20;
    if (inner != 0)
        return inner->pManager;
    return inner;
}
}   // namespace ns_Scaleform_Render_Texture_GetTextureManager

// @f4 0x14213b320  Scaleform/render/Render_Image.h:1679
namespace ns_Scaleform_Render_RawImage_GetUse {
struct RawImage
{
    char pad[44];
    int f;
};

int Scaleform_Render_RawImage_GetUse(RawImage* p)
{
    return p->f;
}
}   // namespace ns_Scaleform_Render_RawImage_GetUse

// @f4 0x14213b330  Scaleform/render/Render_Image.h:1771
namespace ns_Scaleform_Render_SubImage_GetUse {
struct SubImage;
struct Image;

struct SubImage
{
    uint8_t pad0[0x28];
    Image* pImage; // +0x28
};

struct Image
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
    virtual void vf12();
};


void Scaleform_Render_SubImage_GetUse(SubImage* apArg1)
{
    apArg1->pImage->vf12();
}
}   // namespace ns_Scaleform_Render_SubImage_GetUse

// @f4 0x14213b340  Scaleform/render/Render_Image.h:1730
namespace ns_Scaleform_Render_TextureImage_GetUse {
// src: PC_PDB_2019 0x14213b340
namespace Scaleform {
namespace Render {
class TextureImage {
public:
    virtual unsigned int GetUse() const;
};
}
}

unsigned int Scaleform::Render::TextureImage::GetUse() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x34);
}
}   // namespace ns_Scaleform_Render_TextureImage_GetUse

// @f4 0x14213b350  Scaleform/render/Render_Image.h:663
namespace ns_Scaleform_Render_ImageData_GetWidth {
// src: PC_PDB_2019 0x14213b350

namespace Scaleform
{
namespace Render
{

enum ImageFormat
{
    ImgFormat_None = 0
};

class ImagePlane
{
public:
    unsigned int Width;   // 0x00
};

class ImageData
{
public:
    unsigned long GetWidth() const;

private:
    ImageFormat Format;             // 0x00
    unsigned int Use;               // 0x04
    unsigned char Flags;            // 0x08
    unsigned char LevelCount;       // 0x09
    unsigned short RawPlaneCount;   // 0x0a
    ImagePlane *pPlanes;            // 0x10
};

unsigned long ImageData::GetWidth() const
{
    return pPlanes->Width;
}

}   // namespace Render
}   // namespace Scaleform
}   // namespace ns_Scaleform_Render_ImageData_GetWidth

// @f4 0x14213b360  Scaleform/render/Render_Image.h:1077
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ImageUpdate_HandleUpdate() {
}

// @f4 0x14213b370  Scaleform/render/Render_Image.h:452
namespace ns_Scaleform_Render_Palette_HasAlpha {
struct Palette
{
    char pad[6];
    unsigned char f;
    unsigned char Scaleform_Render_Palette_HasAlpha();
};

unsigned char Palette::Scaleform_Render_Palette_HasAlpha()
{
    return f;
}
}   // namespace ns_Scaleform_Render_Palette_HasAlpha

// @f4 0x14213b380  Scaleform/render/Render_Image.h:659
namespace ns_Scaleform_Render_ImageData_HasSeparateMipmaps {
namespace Scaleform { namespace Render {

class ImagePlane;
class Palette;

class ImageData
{
public:
    enum ImageDataFlags
    {
        Flag_SeparateMipmaps = 0x01
    };

    bool HasSeparateMipmaps() const;

    unsigned int   Format;
    unsigned int   Use;
    unsigned char  Flags;
    unsigned char  LevelCount;
    unsigned short RawPlaneCount;
    ImagePlane*    pPlanes;
    Palette*       pPalette;
};

// src: PC_PDB_2019 0x14213b380
// True when the mip levels are kept in separate planes.
bool ImageData::HasSeparateMipmaps() const
{
    return (Flags & Flag_SeparateMipmaps) != 0;
}

} }
}   // namespace ns_Scaleform_Render_ImageData_HasSeparateMipmaps

// @f4 0x14213b390  Scaleform/render/Render_Image.cpp:95
namespace ns_Scaleform_Render_ImageSize_MipLevelCount {
namespace Scaleform
{
    typedef unsigned long UInt32;

    namespace Alg
    {
        template<class T>
        inline const T Max(const T a, const T b)
        {
            return (a < b) ? b : a;
        }
    }

    namespace Render
    {
        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}
            Size(const Size& sz) : Width(sz.Width), Height(sz.Height) {}

            T Width;
            T Height;
        };

        typedef Size<UInt32> ImageSize;

        // The number of mip levels down to a 1-pixel-wide or 1-pixel-high level.
        // src: PC_PDB_2019 0x14213b390
        unsigned ImageSize_MipLevelCount(ImageSize sz)
        {
            unsigned levels = 1;
            while ((sz.Width > 1) && (sz.Height > 1))
            {
                sz.Width = Alg::Max<UInt32>(sz.Width / 2, 1);
                sz.Height = Alg::Max<UInt32>(sz.Height / 2, 1);
                levels++;
            }
            return levels;
        }
    }
}
}   // namespace ns_Scaleform_Render_ImageSize_MipLevelCount

// @f4 0x14213b3d0  Scaleform/render/Render_Image.cpp:88
struct Size2D
{
    uint32_t width;
    uint32_t height;
};

Size2D* Scaleform_Render_ImageSize_NextMipSize(Size2D* out, Size2D* in)
{
    uint32_t width = in->width >> 1;
    if (width < 1)
        width = 1;
    uint32_t height = in->height >> 1;
    if (height < 1)
        height = 1;

    in->width = width;
    out->width = width;
    in->height = height;
    out->height = height;

    return out;
}

// @f4 0x14213b400  Scaleform/render/Render_Image.cpp:80
struct SizePair
{
    uint32_t width;
    uint32_t height;
};

SizePair* Scaleform_Render_ImageSize_RoundUpPow2(SizePair* result, const SizePair* source)
{
    result->width = 1;
    result->height = 1;

    uint32_t w = source->width;
    if (w > 1)
    {
        uint32_t pow = 1;
        while (pow < w)
            pow += pow;
        result->width = pow;
    }

    uint32_t h = source->height;
    if (h > 1)
    {
        uint32_t pow = 1;
        while (pow < h)
            pow += pow;
        result->height = pow;
    }

    return result;
}

// @f4 0x14213b440  Scaleform/render/Render_Image.h:585
namespace ns_Scaleform_Render_ImageData_Initialize_ImagePlane {
struct ImageData;
struct ImagePlane;

struct ImageData
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    unsigned char m9; // +0x9
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    int m20; // +0x20
    int m24; // +0x24
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void Initialize(int apArg2, unsigned int apArg3, ImagePlane* apArg4, unsigned int apArg5, bool apArg6);
};

struct ImagePlane
{
    int m0; // +0x0
    int m4; // +0x4
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

void Scaleform_Render_ImageData_Clear(void*, int, int, void*);

void ImageData::Initialize(int format, unsigned int mipLevels, ImagePlane* pplanes, unsigned int planeCount, bool separateMipmaps)
{
    Scaleform_Render_ImageData_Clear(this, format, mipLevels, pplanes);
    m0 = format;
    m9 = mipLevels;
    ma = planeCount;
    m10 = pplanes;
    if (separateMipmaps != 0)
    {
        m8 |= 1;
    }
    if (pplanes != 0 && planeCount == 1)
    {
        m20 = pplanes->m0;
        m24 = pplanes->m4;
        m28 = pplanes->m8;
        m30 = pplanes->m10;
        m38 = pplanes->m18;
    }
}
}   // namespace ns_Scaleform_Render_ImageData_Initialize_ImagePlane

// @f4 0x14213b4d0  Scaleform/render/Render_Image.cpp:247
namespace ns_Scaleform_Render_ImageData_Initialize {
namespace Scaleform {

template <class T>
class Ptr {
public:
    T* pObject;
};

namespace Render {

enum ImageFormat {
    Image_None = 0,
    Image_Y8_U8_V8 = 0xc8,
    Image_Y8_U8_V8_A8 = 0xc9
};

class Palette;

struct ImagePlane {
    unsigned int Width;
    unsigned int Height;
    unsigned __int64 Pitch;
    unsigned __int64 DataSize;
    unsigned char* pData;

    void GetMipLevel(ImageFormat format, unsigned int levelIndex, ImagePlane* pplane, unsigned int planeIndex = 0) const;
};

class ImageData {
    bool allocPlanes(ImageFormat format, unsigned int mipLevelCount, bool separateMipmaps);
public:
    enum {
        Flag_SeparateMipmaps = 0x01
    };

    ImageFormat Format;
    unsigned int Use;
    unsigned char Flags;
    unsigned char LevelCount;
    unsigned short RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
    ImagePlane Plane0;

    bool HasSeparateMipmaps() const { return (Flags & Flag_SeparateMipmaps) != 0; }

    static unsigned int GetFormatPlaneCount(ImageFormat fmt) {
        switch (fmt & 0xfff) {
        case 0: return 0;
        case 0xc8: return 3;
        case 0xc9: return 4;
        default: return 1;
        }
    }

    void Clear();
    void Initialize(ImageFormat format, unsigned int mipLevelCount, ImagePlane* pplanes, unsigned int planeCount, bool separateMipmaps = false);

    // src: PC_PDB_2019 0x14213b4d0
    bool Initialize(ImageData const& source, unsigned int levelIndex, unsigned int levelCount);
};

bool ImageData::Initialize(ImageData const& source, unsigned int levelIndex, unsigned int levelCount) {
    if (!levelCount)
        levelCount = source.LevelCount - levelIndex;

    if (levelIndex && !source.HasSeparateMipmaps()) {
        ImageFormat format = source.Format;
        Clear();
        if (!allocPlanes(format, levelCount, false))
            return false;

        for (unsigned int i = 0; i < source.RawPlaneCount; ++i)
            source.pPlanes[i].GetMipLevel(source.Format, levelIndex, &pPlanes[i], i);
    } else {
        unsigned int formatPlaneCount = GetFormatPlaneCount(source.Format);
        bool separate = source.HasSeparateMipmaps();
        Initialize(source.Format,
                   levelCount,
                   source.pPlanes + formatPlaneCount * levelIndex,
                   formatPlaneCount * (separate ? levelCount : 1),
                   separate);
    }
    return true;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_ImageData_Initialize

// @f4 0x14213b5f0  Scaleform/render/Render_Image.h:574
namespace ns_Scaleform_Render_ImageData_Initialize_ImageFormat_bool {
void Scaleform_Render_ImageData_Clear(void* self, int a, int b, uint8_t c);
void Scaleform_Render_ImageData_allocPlanes(void* self, int a, int b, uint8_t c);

void Scaleform_Render_ImageData_Initialize(void* self, int format, unsigned int mipLevels, bool separateMipmaps)
{
    Scaleform_Render_ImageData_Clear(self, format, mipLevels, separateMipmaps);
    Scaleform_Render_ImageData_allocPlanes(self, format, mipLevels, separateMipmaps);
}
}   // namespace ns_Scaleform_Render_ImageData_Initialize_ImageFormat_bool

// @f4 0x14213b640  Scaleform/render/Render_Image.h:723
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ImageSwizzler_Initialize() {
}

// @f4 0x14213b650  Scaleform/render/Render_Image.cpp:1747
namespace ns_Scaleform_Render_Texture_Initialize {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Texture;

struct TextureCache
{
    virtual void unknown000() = 0;
    virtual void BeginFrame() = 0;
    virtual void EndFrame() = 0;
    virtual void TextureCreation(Texture* object) = 0;
};

struct Unknown010
{
    uint8_t unknown000[0x40];
    TextureCache* unknown040;
};

struct Unknown020
{
    uint8_t unknown000[0x10];
    Unknown010* unknown010;
};

struct Texture
{
    uint8_t unknown000[0x20];
    Unknown020* unknown020;
    uint8_t unknown028[0x10];
    uint32_t unknown038;
};

bool Scaleform_Render_Texture_Initialize(Texture* object)
{
    Unknown010* owner = object->unknown020 != NULL ? object->unknown020->unknown010 : NULL;
    TextureCache* iface = owner->unknown040;
    if (object->unknown038 == 2 && iface != NULL)
    {
        iface->TextureCreation(object);
    }
    return true;
}
}   // namespace ns_Scaleform_Render_Texture_Initialize

// @f4 0x14213b690  Scaleform/render/Render_Image.cpp:1043
namespace ns_Scaleform_Render_ImageSource_IsDecodeOnlyImageCompatible {
struct InnerVTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    int (*unk20)(void* self);
};

struct InnerSubVTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    int (*unk18)(void* self, int value);
};

struct TextureManager
{
    void* vtable;
    uint8_t unk08[0x38];
    void* unk40;
};

struct OuterVTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    int (*unk20)(void* self);
};

struct ImageSource
{
    OuterVTable* vtable;
};

struct ImageCreateArgs
{
    uint32_t Use;
    uint32_t unk04;
    uint64_t pHeap;
    TextureManager* pManager;
};

uint8_t Scaleform_Render_ImageSource_IsDecodeOnlyImageCompatible(ImageSource* outer, ImageCreateArgs* args)
{
    TextureManager* inner = args->pManager;
    if (inner != 0)
    {
        InnerSubVTable* sub = *(InnerSubVTable**)inner;
        int value = outer->vtable->unk20(outer);
        int result = sub->unk18(args->pManager, value);
        if (((~result) & args->Use & 0xc0) == 0 && (result & 0x100) != 0 && args->pManager->unk40 == 0)
            return false;
    }
    return (args->Use & 0xc0) == 0;
}
}   // namespace ns_Scaleform_Render_ImageSource_IsDecodeOnlyImageCompatible

// @f4 0x14213b700  Scaleform/render/Render_Image.h:1182
namespace ns_Scaleform_Render_TextureManager_IsDrawableImageFormat {
// src: PC_PDB_2019 0x14213b700

namespace Scaleform
{
namespace Render
{

enum ImageFormat
{
    ImgFormat_None = 0,
    ImgFormat_R8   = 1
};

class TextureManager
{
public:
    virtual bool IsDrawableImageFormat(ImageFormat format) const;
};

bool TextureManager::IsDrawableImageFormat(ImageFormat format) const
{
    return format == ImgFormat_R8;
}

}   // namespace Render
}   // namespace Scaleform
}   // namespace ns_Scaleform_Render_TextureManager_IsDrawableImageFormat

// @f4 0x14213b710  Scaleform/render/Render_Image.h:695
// src: REASONED (no name in the shared symbol map; range-checks a 12-bit field)
bool Scaleform_Render_ImageData_IsFormatCompressed(unsigned int value)
{
    const unsigned int field = value & 0xfff;
    return field >= 50 && field <= 65;
}

// @f4 0x14213b720  Scaleform/render/Render_Image.h:658
bool Scaleform_Render_ImageData_IsHWSpecific(const int32_t& value)
{
    int32_t masked = value;
    masked &= ~(1u << 20);
    return masked >= 0x1000;
}

// @f4 0x14213b730  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_Scaleform_Render_TextureFormat_IsMovable()
{
    return true;
}

// @f4 0x14213b740  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_unsigned_int64_IsMovable()
{
    return true;
}

// @f4 0x14213b750  Scaleform/render/Render_Image.cpp:66
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_BGSTextureUseDebug_LogTextureUse_Size() {
}

// @f4 0x14213b760  Scaleform/render/Render_Image.cpp:70
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_BGSTextureUseDebug_LogTextureUse_Texture() {
}

// @f4 0x14213b890  Scaleform/render/Render_Image.cpp:1247
namespace ns_Scaleform_Render_RawImage_Map {
namespace Scaleform { namespace Render
{
    class Palette;

    enum ImageFormat
    {
        Image_None = 0
    };

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class ImagePlane
    {
    public:
        unsigned Width;
        unsigned Height;
        size_t   Pitch;
        size_t   DataSize;
        uint8_t* pData;
    };

    class ImageData
    {
    public:
        enum ImageDataFlags
        {
            Flag_ImageMapped = 0x10
        };

        bool Initialize(const ImageData& source, unsigned levelIndex, unsigned levelCount);

        ImageFormat   Format;
        unsigned      Use;
        uint8_t       Flags;
        uint8_t       LevelCount;
        uint16_t      RawPlaneCount;
        ImagePlane*   pPlanes;
        Ptr<Palette>  pPalette;
        ImagePlane    Plane0;
    };

    class Image
    {
    public:
        virtual ~Image();
        virtual bool Map(ImageData* pdata, unsigned levelIndex, unsigned levelCount);

        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
    };

    class RawImage : public Image
    {
    public:
        virtual bool Map(ImageData* pdata, unsigned levelIndex, unsigned levelCount);

        ImageData Data;
    };

    // src: PC_PDB_2019 0x14213b890
    bool RawImage::Map(ImageData* pdata, unsigned levelIndex, unsigned levelCount)
    {
        if (pdata->Initialize(Data, levelIndex, levelCount))
        {
            Data.Flags |= ImageData::Flag_ImageMapped;
            return true;
        }
        return false;
    }
} }
}   // namespace ns_Scaleform_Render_RawImage_Map

// @f4 0x14213b8c0  Scaleform/render/Render_Image.h:1779
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_SubImage_Map()
{
    return false;
}

// @f4 0x14213b8d0  Scaleform/render/Render_Image.cpp:1829
namespace ns_Scaleform_Render_Texture_Map {
struct Texture;
struct TextureManagerLocks;
struct TextureManager;
struct MappedTextureBase;
struct ImagePlane;
struct ImageData;

struct ImagePlane
{
    uint32_t field00;
    uint32_t field04;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
};

struct MappedTextureBase
{
    uint8_t unk00[0x22];
    uint16_t kind;
    uint8_t unk24[4];
    ImagePlane* payload;
};

struct TextureManager
{
    virtual void LocalUnk00() = 0;
    virtual void unk01() = 0;
    virtual void unk02() = 0;
    virtual void unk03() = 0;
    virtual void unk04() = 0;
    virtual void unk05() = 0;
    virtual void unk06() = 0;
    virtual void unk07() = 0;
    virtual void LocalUnk08() = 0;
    virtual void unk09() = 0;
    virtual void unk0a() = 0;
    virtual void unk0b() = 0;
    virtual void LocalUnk0c() = 0;
    virtual void unk0d() = 0;
    virtual void unk0e() = 0;
    virtual void unk0f() = 0;
    virtual void GetTextureFormatSupport() = 0;
    virtual void unk11() = 0;
    virtual void unk12() = 0;
    virtual void unk13() = 0;
    virtual void unk14() = 0;
    virtual void* resolve(Texture* source, uint32_t arg2, uint32_t arg3) = 0;
};

struct TextureManagerLocks
{
    void* unk00;
    void* unk08;
    TextureManager* pManager;
};

struct Texture
{
    virtual void LocalUnk00() = 0;
    virtual void unk01() = 0;
    virtual void unk02() = 0;
    virtual void unk03() = 0;
    virtual void unk04() = 0;
    virtual uint32_t getStatus() = 0;

    uint8_t unk08[0x18];
    TextureManagerLocks* provider;
    uint8_t unk28[0x14];
    uint8_t count;
    uint16_t code;
    uint8_t unk40[0x08];
    MappedTextureBase* detail;
};

struct ImageData
{
    uint32_t status;
    uint32_t code;
    uint8_t flags;
    uint8_t count;
    uint16_t kind;
    uint8_t unk0c[4];
    ImagePlane* payloadPtr;
    uint8_t unk18[8];
    ImagePlane data;
};

void Scaleform_Render_ImageData_Clear(ImageData* object);

bool Scaleform_Render_Texture_Map(Texture* source, ImageData* pdata, uint32_t mipLevel, uint32_t levelCount)
{
    uint32_t value = levelCount;
    if (levelCount == 0)
        value = (uint32_t)source->count - mipLevel;

    TextureManager* resolver;
    if (source->provider)
        resolver = source->provider->pManager;
    else
        resolver = 0;

    void* result = resolver->resolve(source, mipLevel, value);
    if (!result)
        return false;

    MappedTextureBase* detail = source->detail;
    ImagePlane* payload = detail->payload;
    uint32_t kind = detail->kind;
    uint32_t status = source->getStatus();

    Scaleform_Render_ImageData_Clear(pdata);

    pdata->flags |= 1;
    pdata->status = status;
    pdata->count = (uint8_t)value;
    pdata->payloadPtr = payload;
    pdata->kind = (uint16_t)kind;

    if (payload && kind == 1)
    {
        pdata->data.field00 = payload->field00;
        pdata->data.field04 = payload->field04;
        pdata->data.field08 = payload->field08;
        pdata->data.field10 = payload->field10;
        pdata->data.field18 = payload->field18;
    }

    pdata->code = source->code;
    return true;
}
}   // namespace ns_Scaleform_Render_Texture_Map

// @f4 0x14213b9b0  Scaleform/render/Render_Image.cpp:1415
namespace ns_Scaleform_Render_TextureImage_Map {
struct TextureImage;
struct Texture;

struct TextureImage
{
    uint8_t pad0[0x10];
    Texture* m10; // +0x10
};

struct Texture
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
    virtual void vf12();
    virtual void vf13();
};


void Scaleform_Render_TextureImage_Map(TextureImage* apArg1)
{
    apArg1->m10->vf13();
}
}   // namespace ns_Scaleform_Render_TextureImage_Map

// @f4 0x14213b9c0  Scaleform/render/Render_Image.h:352
uint8_t Scaleform_Render_ImagePlane_MatchSizes(uint32_t *self,uint32_t *other)
{
  uint64_t value1;

  value1 = (uint64_t)*other;
  if ((((*self == *other) && (value1 = (uint64_t)other[1], self[1] == other[1])) &&
      (value1 = *(uint64_t *)(other + 2), *(uint64_t *)(self + 2) == value1)) &&
     (value1 = *(uint64_t *)(other + 4), *(uint64_t *)(self + 4) == value1)) {
    return (1);
  }
  return (uint8_t)(value1 & 0xffffffffffffff00);
}

// @f4 0x14213b9f0  Scaleform/kernel/sf_array.h:66
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_ArrayConstPolicy_4_4_0_NeverShrinking()
{
    return false;
}

// @f4 0x14213ba00  Scaleform/kernel/SF_File.h:215
namespace ns_Scaleform_File_PRead16 {
struct File;

struct File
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
    virtual void vf10(void*, int);
    int PRead16();
};


int File::PRead16()
{
    unsigned short v;
    v = 0;
    vf10(&v, 2);
    return v;
}
}   // namespace ns_Scaleform_File_PRead16

// @f4 0x14213ba30  Scaleform/kernel/SF_File.h:219
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void Scaleform_File_PWrite16(int64_t *self,uint16_t v)
{

  ((Callback3V)(*(uint64_t *)(*self + 0x48)))((uint64_t)(self), (uint64_t)(&v), (uint64_t)(2));
  return;
}

// @f4 0x14213ba50  Scaleform/kernel/SF_File.h:220
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void Scaleform_File_PWrite8(int64_t *self,uint8_t v)
{

  ((Callback3V)(*(uint64_t *)(*self + 0x48)))((uint64_t)(self), (uint64_t)(&v), (uint64_t)(1));
  return;
}

// @f4 0x14213ba70  Scaleform/render/Render_Matrix2x4.h:626
namespace ns_Scaleform_Render_Matrix2x4_float_PrependScaling {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    Matrix2x4() {}

    Matrix2x4(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }

    Matrix2x4(T sx, T shx, T tx, T shy, T sy, T ty)
    {
        M[0][0] = sx;
        M[0][1] = shx;
        M[0][2] = 0;
        M[0][3] = tx;
        M[1][0] = shy;
        M[1][1] = sy;
        M[1][2] = 0;
        M[1][3] = ty;
    }

    static Matrix2x4 Scaling(T sx, T sy) { return Matrix2x4(sx, 0, 0, 0, sy, 0); }

    // Multiplies m in before this matrix (this = this * m).
    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        Matrix2x4 t(*this);
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[1][2] = 0;
        M[0][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }

    // Scales by (sx, sy) before applying this matrix.
    // src: PC_PDB_2019 0x14213ba70
    Matrix2x4& PrependScaling(T sx, T sy)
    {
        return Prepend(Scaling(sx, sy));
    }

    T M[2][4];
};

template Matrix2x4<float>& Matrix2x4<float>::PrependScaling(float sx, float sy);

}
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_PrependScaling

// @f4 0x14213bb80  Scaleform/render/Render_Image.cpp:1547
namespace ns_Scaleform_Render_TextureManager_ProcessQueues {
struct TextureManager;
struct TextureManagerLocks;

struct TextureManager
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    uint8_t pad8[0x40];
    TextureManagerLocks* m48; // +0x48
    unsigned char m50; // +0x50
};

struct TextureManagerLocks
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void Scaleform_Mutex_DoLock(void*);
void Scaleform_Mutex_Unlock(void*);
void Scaleform_Render_ImageUpdateQueue_ProcessUpdates(void*, TextureManager*);

void Scaleform_Render_TextureManager_ProcessQueues(TextureManager* apArg1)
{
    TextureManagerLocks* value = apArg1->m48;
    Scaleform_Mutex_DoLock(&apArg1->m48->m40);
    apArg1->vf16();
    apArg1->vf17();
    Scaleform_Render_ImageUpdateQueue_ProcessUpdates(&apArg1->m50, apArg1);
    Scaleform_Mutex_Unlock(&value->m40);
}
}   // namespace ns_Scaleform_Render_TextureManager_ProcessQueues

// @f4 0x14213bbe0  Scaleform/render/Render_Image.cpp:1477
namespace ns_Scaleform_Render_ImageUpdateQueue_ProcessUpdates {
// src: PC_PDB_2019 0x14213bbe0
// Scaleform::Render::ImageUpdateQueue::ProcessUpdates (Scaleform/Render/Render_Image.cpp): runs every queued image
// update (tagged pointers: bit 0 set = an image whose texture must be refreshed) and empties the queue.

namespace Scaleform
{
    typedef size_t UPInt;

    // src: Scaleform SDK (AllocInfo)
    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: Scaleform SDK (MemoryHeap; the overloaded virtuals sit in reverse order in the vtable)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena();
        virtual void DestroyArena();
        virtual bool ArenaIsEmpty();
        virtual MemoryHeap* CreateHeap();
        virtual void SetLimitHandler();
        virtual void SetLimit();
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc(unsigned __int64 size, const AllocInfo* info);
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, unsigned __int64 newSize);
        virtual void Free(void* ptr);
        virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, const AllocInfo* info);
        virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, unsigned __int64 align,
                                    const AllocInfo* info);
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

    // src: Scaleform SDK (Memory)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
        }
        static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    };

    // src: Scaleform SDK (AllocatorLH: allocations from the heap that holds the array)
    template <class T, int SID>
    struct AllocatorLH
    {
        static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
        static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
        static void DestructArray(T*, UPInt) {}
    };

    // src: Scaleform SDK (ArrayConstPolicy)
    template <int MinCapacity, int Granularity, bool NeverShrink>
    struct ArrayConstPolicy
    {
        UPInt GetMinCapacity() const { return MinCapacity; }
        UPInt GetGranularity() const { return Granularity; }
        bool NeverShrinking() const { return NeverShrink; }
        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }

        UPInt Capacity;
    };

    // src: Scaleform SDK (ArrayDataBase / ArrayData, reduced)
    template <class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
                return;

            if (newCapacity < Policy.GetMinCapacity())
                newCapacity = Policy.GetMinCapacity();

            if (newCapacity == 0)
            {
                Policy.SetCapacity(0);
            }
            else
            {
                UPInt gran = Policy.GetGranularity();
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
                else
                    Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;

            if (newSize < oldSize)
            {
                Allocator::DestructArray(Data + newSize, oldSize - newSize);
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

        void Resize(UPInt newSize) { ResizeNoConstruct(this, newSize); }

        T* Data;             // 00
        UPInt Size;          // 08
        SizePolicy Policy;   // 10
    };

    // src: Scaleform SDK (ArrayLH<T, SID, SizePolicy>, reduced)
    template <class T, int SID, class SizePolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        void Clear() { Data.Resize(0); }

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    // src: Scaleform SDK (RefCountVImpl: virtual AddRef/Release)
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        virtual void AddRef();
        virtual void Release();
    };

    void Scaleform_RefCountImpl_Release(void* pobject);   // the update's (non-virtual) Release

    namespace Render
    {
        class TextureManager;
        class ImageData;
        struct UpdateDesc;
        struct ImagePlane;

        // src: Scaleform SDK (Render::Texture; slot order from the D3D1x texture vtable)
        class Texture
        {
        public:
            virtual ~Texture();
            virtual bool Initialize();
            virtual bool IsValid() const;
            virtual void* GetImage() const;
            virtual int GetFormat() const;
            virtual int GetImageFormat() const;
            virtual void GetTextureSize() const;
            virtual void GetUVGenMatrix() const;
            virtual void ImageLost();
            virtual void LoseManager();
            virtual void LoseTextureData();
            virtual void ReleaseHWTextures(bool);
            virtual void ApplyTexture();
            virtual bool Map(ImageData* pdata, unsigned mipLevel, unsigned levelCount);
            virtual bool Unmap();
            virtual bool Copy(ImageData* pdata);
            virtual bool Upload(unsigned itemIndex, unsigned level, const ImagePlane& plane);
            virtual bool Update(const UpdateDesc* updates, unsigned count, unsigned mipLevel);
            virtual bool Update();
        };

        // src: Scaleform SDK (Render::Image; slot order from its vtable)
        class Image : public RefCountVImpl
        {
        public:
            virtual int GetImageType() const;
            virtual int GetFormat() const;
            virtual unsigned GetUse() const;
            virtual void GetSize() const;
            virtual unsigned GetMipmapCount() const;
            virtual Image* GetAsImage();
            virtual bool Decode() const;
            virtual bool IsDataCompressed() const;
            virtual Image* CreateSubImage();
            virtual unsigned GetBitsPerPixel() const;
            virtual void SetMatrix();
            virtual void GetMatrix() const;
            virtual void SetMatrixInverse();
            virtual bool GetMatrixInverse() const;
            virtual bool Map(ImageData* pdata, unsigned mipLevel, unsigned levelCount);
            virtual bool Unmap();
            virtual bool Update(void* pupdate);
            virtual bool Update();
            virtual Texture* GetTexture(TextureManager* pmanager);
        };

        // src: Scaleform SDK (Render::ImageUpdate)
        class ImageUpdate
        {
        public:
            virtual ~ImageUpdate();
            virtual void HandleUpdate(TextureManager* pmanager);

            void Release() { Scaleform_RefCountImpl_Release(this); }
        };

        // src: PC_PDB_2019
        struct ImageUpdateQueue
        {
            void ProcessUpdates(TextureManager* pmanager);

            ArrayLH<UPInt, 72, ArrayConstPolicy<4, 4, false> > Queue;   // 00
        };

        void ImageUpdateQueue::ProcessUpdates(TextureManager* pmanager)
        {
            for (unsigned i = 0; i < Queue.GetSize(); i++)
            {
                UPInt data = Queue[i];
                if (data & 1)
                {
                    Image* pimage = (Image*)(data & ~(UPInt)1);
                    Texture* ptexture = pimage->GetTexture(pmanager);
                    if (ptexture)
                        ptexture->Update();
                    pimage->Release();
                }
                else
                {
                    ImageUpdate* pupdate = (ImageUpdate*)data;
                    pupdate->HandleUpdate(pmanager);
                    pupdate->Release();
                }
            }
            Queue.Clear();
        }
    }
}
}   // namespace ns_Scaleform_Render_ImageUpdateQueue_ProcessUpdates

// @f4 0x14213bdb0  Scaleform/render/Render_Image.cpp:460
namespace ns_Scaleform_Render_ImageData_Read {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Image.cpp, ImageData::Read (Palette::Create, freePlanes inlined)
// src: PC_PDB_2019 0x14213bdb0
// Note: volatile is copied from the library's own declaration: Value (Kernel/SF_Atomic.h:733), Store_Release (Kernel/SF_Atomic.h:664).

extern "C" void* memset(void*, int, size_t);

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned long UInt32L;
typedef int SInt32;
typedef size_t UPInt;

class MemoryHeap
{
public:
    virtual void h0(); virtual void h1(); virtual void h2(); virtual void h3(); virtual void h4();
    virtual void h5(); virtual void h6(); virtual void h7(); virtual void h8(); virtual void h9();
    virtual void* Alloc(UPInt size, const void* pinfo);
    virtual void h11();
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class File
{
public:
    virtual ~File();
    virtual const char* GetFilePath() = 0;
    virtual bool IsValid() = 0;
    virtual bool IsWritable() = 0;
    virtual int Tell() = 0;
    virtual long long LTell() = 0;
    virtual int GetLength() = 0;
    virtual long long LGetLength() = 0;
    virtual int GetErrorCode() = 0;
    virtual int Write(const UByte* pbuffer, int numBytes) = 0;
    virtual int Read(UByte* pbuffer, int numBytes) = 0;

    UInt32 PRead32() { UInt32 v = 0; Read((UByte*)&v, 4); return v; }
    UInt16 PRead16() { UInt16 v = 0; Read((UByte*)&v, 2); return v; }
    UInt8  PRead8()  { UInt8  v = 0; Read((UByte*)&v, 1); return v; }

    inline UByte  ReadUByte()  { return (UByte)PRead8(); }
    inline UInt16 ReadUInt16() { return (UInt16)PRead16(); }
    inline UInt32 ReadUInt32() { return (UInt32)PRead32(); }
    inline SInt32 ReadSInt32() { return (SInt32)PRead32(); }
};

template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    C* operator -> () const { return pObject; }
    operator C* () const { return pObject; }
};

namespace Render {

enum ImageFormat { Image_None = 0 };

struct ImageSize
{
    UInt32 Width, Height;
    ImageSize(UInt32 w, UInt32 h) : Width(w), Height(h) {}
};

class Color
{
public:
    UInt32 Raw;
    Color() {}
    Color(UInt32 c) { Raw = c; }
    Color(const Color& c) { Raw = c.Raw; }
    const Color& operator = (const Color& c) { Raw = c.Raw; return *this; }
    static Color FromColor32(const UInt32 c) { return Color(c); }
};

struct AtomicInt
{
    volatile int Value;
    int operator = (int val) { Store_Release(val); return val; }
    void Store_Release(int val) { StoreRelease(&Value, val); }
    static void StoreRelease(volatile int* p, int val) { *p = val; }
    int ExchangeAdd_NoSync(int val) { return _InterlockedExchangeAdd((long*)&Value, val); }
};

class Palette
{
    mutable AtomicInt RefCount;
protected:
    UInt16 ColorCount;
    bool HasAlphaFlag;
    Color Colors[1];

public:
    Color& operator[] (unsigned i) { return Colors[i]; }

    void AddRef() { RefCount.ExchangeAdd_NoSync(1); }
    void Release() { if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0) Scaleform_Memory_pGlobalHeap->Free(this); }

    static Palette* Create(unsigned colorCount, bool hasAlpha, MemoryHeap* pheap = 0)
    {
        if (!pheap)
            pheap = Scaleform_Memory_pGlobalHeap;
        Palette* pmap = (Palette*)pheap->Alloc(sizeof(Palette) + (colorCount - 1) * sizeof(Color), 0);
        if (pmap)
        {
            pmap->RefCount = 1;
            pmap->ColorCount = (UInt16)colorCount;
            pmap->HasAlphaFlag = hasAlpha;
            memset(pmap->Colors, 0, sizeof(Color) * colorCount);
        }
        return pmap;
    }
};

struct ImagePlane
{
    UInt32 Width, Height;
    UPInt Pitch;
    UPInt DataSize;
    UByte* pData;

    void SetData(const ImageSize& sz, UPInt pitch, UPInt dataSize = 0, UByte* pdata = 0)
    {
        Width = sz.Width;
        Height = sz.Height;
        Pitch = pitch;
        DataSize = dataSize;
        pData = pdata;
    }
};

class ImageData
{
public:
    enum { Flag_AllocPlanes = 2, Flag_SeparateMipmaps = 1 };

    void Read(File& file, UInt32L version);

    ImageFormat Format;
    unsigned Use;
    UByte Flags;
    UByte LevelCount;
    UInt16 RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
    ImagePlane Plane0;

private:
    bool allocPlanes(ImageFormat format, unsigned mipLevelCount, bool separateMipmaps);
public:
    void SetPlane(unsigned plane, const ImageSize& sz, UPInt pitch, UPInt dataSize = 0, UByte* pdata = 0)
    {
        pPlanes[plane].SetData(sz, pitch, dataSize, pdata);
    }
    void freePlanes()
    {
        if (Flags & Flag_AllocPlanes)
        {
            Flags &= ~Flag_AllocPlanes;
            Scaleform_Memory_pGlobalHeap->Free(pPlanes);
        }
        pPlanes = &Plane0;
    }
};

void ImageData::Read(File& file, UInt32L version)
{
    freePlanes();

    Format = static_cast<ImageFormat>(file.ReadSInt32());
    Use = file.ReadUInt32();
    Flags = UByte((file.ReadUByte() & (~Flag_AllocPlanes)));
    LevelCount = file.ReadUByte();
    RawPlaneCount = file.ReadUInt16();

    allocPlanes(Format, LevelCount, (Flags & Flag_SeparateMipmaps) != 0);
    for (UInt16 i = 0; i < RawPlaneCount; ++i)
    {
        UInt32 width = file.ReadUInt32();
        UInt32 height = file.ReadUInt32();
        ImageSize planeSize(width, height);
        UInt32 pitch = file.ReadUInt32();
        UInt32 dataSize = file.ReadUInt32();
        UByte* pdata = (UByte*)Scaleform_Memory_pGlobalHeap->Alloc(dataSize, 0);
        SetPlane(i, planeSize, pitch, dataSize, pdata);
        for (UPInt j = 0; j < pPlanes[i].DataSize; ++j)
        {
            pPlanes[i].pData[j] = file.ReadUByte();
        }
    }

    UInt16 colorCount = file.ReadUInt16();
    if (colorCount > 0)
    {
        bool hasAlpha = (file.ReadUByte() != 0);
        pPalette = Palette::Create(colorCount, hasAlpha);
        for (UInt16 i = 0; i < colorCount; ++i)
        {
            (*pPalette)[i] = Color::FromColor32(file.ReadUInt32());
        }
    }
    else
    {
        pPalette = 0;
    }
}

}}
}   // namespace ns_Scaleform_Render_ImageData_Read

// @f4 0x14213c0d0  Scaleform/kernel/SF_File.h:259
namespace ns_Scaleform_File_ReadSInt32 {
// src: PC_PDB_2019 0x14213c0d0

namespace Scaleform
{
    // The file interface: the read entry sits at vtable slot 10.
    class File
    {
    public:
        virtual void Slot0();
        virtual void Slot1();
        virtual void Slot2();
        virtual void Slot3();
        virtual void Slot4();
        virtual void Slot5();
        virtual void Slot6();
        virtual void Slot7();
        virtual void Slot8();
        virtual void Slot9();
        virtual void Read(void* pData, unsigned int numBytes);
        virtual void Slot11();

    private:
        unsigned long PRead32();
    };

    // src: PC_PDB_2019 0x14213c0d0
    unsigned long Scaleform_File_ReadSInt32(File* pFile)
    {
        unsigned long value = 0;
        pFile->Read(&value, sizeof(value));
        return value;
    }
}
}   // namespace ns_Scaleform_File_ReadSInt32

// @f4 0x14213c100  Scaleform/kernel/SF_File.h:256
namespace ns_Scaleform_File_ReadUInt16 {
namespace Scaleform {
class File {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual int Read(uint8_t* pbufer, int numBytes);

    uint16_t ReadUInt16();
};
}

// src: PC_PDB_2019 0x14213c100
uint16_t Scaleform::File::ReadUInt16() {
    uint16_t v = 0;
    Read(reinterpret_cast<uint8_t*>(&v), 2);
    return v;
}
}   // namespace ns_Scaleform_File_ReadUInt16

// @f4 0x14213c150  Scaleform/render/Render_Image.cpp:1806
namespace ns_Scaleform_Render_Texture_ReleaseHWTextures {
struct TextureManagerLocks {
    void* unk00;
    void* unk08;
    void* pManager;
};

struct Texture {
    uint8_t pad00[0x20];
    TextureManagerLocks* node;
};

struct Target {
    uint8_t pad00[0x40];
    void* unk40;
};

struct Vtable {
    void* pad0[6];
    void (*unk30)(void* self, void* arg);
};

void Scaleform_Render_Texture_ReleaseHWTextures(Texture* self) {
    TextureManagerLocks* node = self->node;
    void* inner = node ? node->pManager : 0;
    void* target = ((Target*)inner)->unk40;
    if (target) {
        Vtable* vt = *(Vtable**)target;
        vt->unk30(target, self);
    }
}
}   // namespace ns_Scaleform_Render_Texture_ReleaseHWTextures

// @f4 0x14213c180  Scaleform/kernel/sf_list.h:49
void Scaleform_ListNode_Scaleform_Render_Texture_RemoveNode(int64_t *self)
{
  *(int64_t *)(*self + 0x18) = self[1];
  *(int64_t *)(self[1] + 0x10) = *self;
  *self = -1;
  self[1] = -1;
  return;
}

// @f4 0x14213c1b0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_TextureFormat {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace Render {
struct TextureFormat;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14213c1b0
template <>
void ArrayDataBase<Scaleform::Render::TextureFormat*, AllocatorLH<Scaleform::Render::TextureFormat*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::TextureFormat*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::TextureFormat**)Allocator::Realloc(Data, sizeof(Scaleform::Render::TextureFormat*) * newCapacity);
        } else {
            Data = (Scaleform::Render::TextureFormat**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::TextureFormat*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_TextureFormat

// @f4 0x14213c320  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_TextureFormat {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace Render { struct TextureFormat; }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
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

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x14213c320
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<Render::TextureFormat*, AllocatorLH<Render::TextureFormat*, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace ns_Scaleform_ArrayData_Resize_TextureFormat

// @f4 0x14213c420  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_TextureFormat {
extern "C" void Scaleform_ArrayDataBase_Reserve_TextureFormat(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_TextureFormat(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_TextureFormat(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_TextureFormat

// @f4 0x14213c480  Scaleform/kernel/sf_array.h:176
extern "C" void Scaleform_ArrayDataBase_Reserve_72_4(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_72_4(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_72_4(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}

// @f4 0x14213c550  Scaleform/render/Render_Image.cpp:1240
namespace ns_Scaleform_Render_RawImage_SetImageData {
struct RawImage;

struct RawImage
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
    void SetImageData(void* apArg2);
};

void Scaleform_Render_ImageData_operator_assign(void*, void*);
void Scaleform_Render_RawImage_freeData(void*, void*);

void RawImage::SetImageData(void* pdata)
{
    Scaleform_Render_RawImage_freeData(this, pdata);
    Scaleform_Render_ImageData_operator_assign(&m28, pdata);
}
}   // namespace ns_Scaleform_Render_RawImage_SetImageData

// @f4 0x14213c580  Scaleform/render/Render_Image.cpp:944
namespace ns_Scaleform_Render_Image_SetMatrix {
namespace Scaleform
{
typedef unsigned __int64 UPInt;

struct AllocInfo;
class SysAllocPaged;
struct HeapDesc;
class MemoryHeap;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc);
    virtual void DestroyArena(UPInt arena);
    virtual bool ArenaIsEmpty(UPInt arena);
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(UPInt newLimit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
    virtual void* AllocAutoHeapAligned(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info);
    virtual void* AllocAutoHeapTracked(const void* thisPtr, UPInt size, const AllocInfo* info);
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
};

namespace Render
{
template <class T>
class Matrix2x4
{
public:
    T M[2][4];
    Matrix2x4& Invert();
};

class Image
{
public:
    virtual void SetMatrix(const Matrix2x4<float>& mat, MemoryHeap* heap);

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    Matrix2x4<float>* pInverseMatrix;
};
}
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x14213c580
void Scaleform::Render::Image::SetMatrix(const Matrix2x4<float>& mat, MemoryHeap* heap)
{
    if (!pInverseMatrix)
    {
        MemoryHeap* allocHeap = heap ? heap : Scaleform_Memory_pGlobalHeap->GetAllocHeap(this);
        pInverseMatrix = (Matrix2x4<float>*)allocHeap->Alloc(sizeof(Matrix2x4<float>), 16, 0);
    }
    *pInverseMatrix = mat;
    pInverseMatrix->Invert();
}
}   // namespace ns_Scaleform_Render_Image_SetMatrix

// @f4 0x14213c610  Scaleform/render/Render_Image.cpp:955
namespace ns_Scaleform_Render_Image_SetMatrixInverse {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void vh0();
    virtual void vh1();
    virtual void vh2();
    virtual void vh3();
    virtual void vh4();
    virtual void vh5();
    virtual void vh6();
    virtual void vh7();
    virtual void vh8();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info = 0);
    virtual void vh9();
    virtual void vh10();
    virtual void vh11();
    virtual void vh12();
    virtual void vh13();
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform { namespace Render {

template <class T>
struct Matrix2x4 {
    Matrix2x4& operator=(const Matrix2x4& src)
    {
        M[0][0] = src.M[0][0]; M[0][1] = src.M[0][1]; M[0][2] = src.M[0][2]; M[0][3] = src.M[0][3];
        M[1][0] = src.M[1][0]; M[1][1] = src.M[1][1]; M[1][2] = src.M[1][2]; M[1][3] = src.M[1][3];
        return *this;
    }
    T M[2][4];
};

class Image {
public:
    virtual void vi0();
    virtual void vi1();
    virtual void vi2();
    virtual void vi3();
    virtual void vi4();
    virtual void vi5();
    virtual void vi6();
    virtual void vi7();
    virtual void vi8();
    virtual void vi9();
    virtual void vi10();
    virtual void vi11();
    virtual void vi12();
    virtual void vi13();
    virtual void vi14();
    virtual void SetMatrixInverse(const Matrix2x4<float>& mat, MemoryHeap* heap);

    char pad08[0x20 - 8];
    Matrix2x4<float>* pInverseMatrix;   // 0x20
};

// src: PC_PDB_2019 0x14213c610
void Image::SetMatrixInverse(const Matrix2x4<float>& mat, MemoryHeap* heap)
{
    if (!pInverseMatrix) {
        MemoryHeap* h = heap ? heap : Scaleform_Memory_pGlobalHeap->GetAllocHeap(this);
        pInverseMatrix = (Matrix2x4<float>*)h->Alloc(sizeof(Matrix2x4<float>), 16, 0);
    }
    *pInverseMatrix = mat;
}
}}
}   // namespace ns_Scaleform_Render_Image_SetMatrixInverse

// @f4 0x14213c750  Scaleform/render/Render_Image.cpp:321
namespace ns_Scaleform_Render_ImageData_SetPixelInScanline {
// src: PC_PDB_2019 0x14213c750 (function name, class names)
// src: PDB 1.10.155 (member, parameter names, layouts, enum values)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (enum values)
        enum ImageFormat
        {
            Image_R8G8B8A8 = 1,
            Image_B8G8R8A8 = 2,
            Image_R8G8B8 = 3,
            Image_B8G8R8 = 4,
            Image_A8 = 9,
            Image_PS3_A8R8G8B8 = 0x3001,
            ImageFormat_Convertible = 0x100000
        };

        // src: PDB 1.10.155 (member, GetFormatNoConv, SetPixelInScanline)
        class ImageData
        {
        public:
            ImageFormat GetFormatNoConv() const { return (ImageFormat)(Format & ~ImageFormat_Convertible); }

            void SetPixelInScanline(unsigned char* pline, unsigned int x, unsigned long color);

            ImageFormat Format;
            uint8_t unknown004[0x3c];
        };

        // stores one 32-bit ARGB color into a scanline in the image's channel order
        void ImageData::SetPixelInScanline(unsigned char* pline, unsigned int x, unsigned long color)
        {
            switch (GetFormatNoConv())
            {
            case Image_B8G8R8A8:
                *(pline + x * 4 + 0) = (unsigned char)color;
                *(pline + x * 4 + 1) = (unsigned char)(color >> 8);
                *(pline + x * 4 + 2) = (unsigned char)(color >> 16);
                *(pline + x * 4 + 3) = (unsigned char)(color >> 24);
                break;
            case Image_R8G8B8A8:
                *(pline + x * 4 + 0) = (unsigned char)(color >> 16);
                *(pline + x * 4 + 1) = (unsigned char)(color >> 8);
                *(pline + x * 4 + 2) = (unsigned char)color;
                *(pline + x * 4 + 3) = (unsigned char)(color >> 24);
                break;
            case Image_R8G8B8:
                // three bytes per pixel, red first
                *(pline + x * 3 + 0) = (unsigned char)(color >> 16);
                *(pline + x * 3 + 1) = (unsigned char)(color >> 8);
                *(pline + x * 3 + 2) = (unsigned char)color;
                break;
            case Image_B8G8R8:
                *(pline + x * 3 + 0) = (unsigned char)color;
                *(pline + x * 3 + 1) = (unsigned char)(color >> 8);
                *(pline + x * 3 + 2) = (unsigned char)(color >> 16);
                break;
            case Image_A8:
                *(pline + x) = (unsigned char)(color >> 24);
                break;
            case Image_PS3_A8R8G8B8:
                *(pline + x * 4 + 0) = (unsigned char)(color >> 24);
                *(pline + x * 4 + 1) = (unsigned char)(color >> 16);
                *(pline + x * 4 + 2) = (unsigned char)(color >> 8);
                *(pline + x * 4 + 3) = (unsigned char)color;
                break;
            default:
                break;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ImageData_SetPixelInScanline

// @f4 0x14213c860  Scaleform/render/Render_Image.cpp:795
namespace ns_Scaleform_Render_ImageSwizzler_SetPixelInScanline_ulong {
struct ImageSwizzlerContext;

struct ImageSwizzlerContext
{
    uint8_t pad0[0x8];
    void* pCurrentScanline; // +0x8
    void* pImage; // +0x10
};

void Scaleform_Render_ImageData_SetPixelInScanline(void*, void*);

void Scaleform_Render_ImageSwizzler_SetPixelInScanline_ulong(void* apArg1, ImageSwizzlerContext* ctx)
{
    Scaleform_Render_ImageData_SetPixelInScanline(ctx->pImage, ctx->pCurrentScanline);
}
}   // namespace ns_Scaleform_Render_ImageSwizzler_SetPixelInScanline_ulong

// @f4 0x14213c870  Scaleform/render/Render_Image.cpp:790
namespace ns_Scaleform_Render_ImageSwizzler_SetPixelInScanline_Color {
struct ImageSwizzler;
struct Object2;

struct ImageSwizzler
{
    virtual void vf0();
    virtual void Initialize();
    virtual void CacheScanline();
    virtual void vf3(void*, void*, int);
};

struct Object2
{
    int m0; // +0x0
};


void Scaleform_Render_ImageSwizzler_SetPixelInScanline_Color(ImageSwizzler* apArg1, void* ctx, void* x, Object2* c)
{
    apArg1->vf3(ctx, x, c->m0);
}
}   // namespace ns_Scaleform_Render_ImageSwizzler_SetPixelInScanline_Color

// @f4 0x14213c880  Scaleform/render/Render_Image.h:634
void Scaleform_Render_ImageData_SetPlane(int64_t self,uint32_t plane,uint32_t *sz,uint64_t pitch, uint64_t dataSize,uint64_t pdata)
{
  uint32_t value1;
  uint32_t *value2;

  value2 = (uint32_t *)((uint64_t)plane * 0x20 + *(int64_t *)(self + 0x10));
  *value2 = *sz;
  value1 = sz[1];
  *(uint64_t *)(value2 + 2) = pitch;
  value2[1] = value1;
  *(uint64_t *)(value2 + 4) = dataSize;
  *(uint64_t *)(value2 + 6) = pdata;
  return;
}

// @f4 0x14213c8b0  Scaleform/render/render_types2d.h:378
// src: reasoned name - no symbol is bound to 0x14213c8b0 in the 2019-10-20 PC build

// The pair of counts carried by the source record.
struct BSCountPair
{
   unsigned int m_uiCount;      // 0x00
   unsigned int m_uiCapacity;   // 0x04
};

// A counted block with a back link. Detaching it clears the link and copies
// the counts into the block itself.
struct BSCountedLink
{
   void* mpPrev;                // 0x00
   unsigned int m_uiCount;      // 0x08
   unsigned int m_uiCapacity;   // 0x0c
};

void Scaleform_Render_Rect_unsigned_long_SetRect(BSCountedLink* dst, const BSCountPair* src)
{
   unsigned int capacity = src->m_uiCapacity;
   unsigned int count = src->m_uiCount;
   const unsigned int* pCount = &count;
   const unsigned int* pCapacity = &capacity;

   void* pNull;
   memset(&pNull, 0, sizeof(pNull));

   dst->m_uiCount = *pCount;
   dst->m_uiCapacity = *pCapacity;
   dst->mpPrev = pNull;
}

// @f4 0x14213c8d0  Scaleform/render/render_types2d.h:62
namespace ns_Scaleform_Render_Size_unsigned_long_SetSize_Render_Image {
// src: PC_PDB_2019 0x14213c8d0

namespace Scaleform
{
    namespace Render
    {
        // A width and a height.
        template <class T>
        class Size
        {
        public:
            // src: PC_PDB_2019 0x14213c8d0
            void SetSize(const Size<T>& sz)
            {
                T width = sz.Width;
                T height = sz.Height;
                Width = width;
                Height = height;
            }

            T Width;
            T Height;
        };

        template class Size<unsigned long>;
    }
}
}   // namespace ns_Scaleform_Render_Size_unsigned_long_SetSize_Render_Image

// @f4 0x14213c8e0  Scaleform/render/render_types2d.h:60
namespace ns_Scaleform_Render_Size_unsigned_long_SetSize_Render_Image_2 {
namespace Scaleform {
namespace Render {

template <class T>
class Size
{
public:
    T Width;
    T Height;

    void SetSize(T val);
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x14213c8e0
void Scaleform::Render::Size<unsigned long>::SetSize(unsigned long val)
{
    Width = val;
    Height = val;
}
}   // namespace ns_Scaleform_Render_Size_unsigned_long_SetSize_Render_Image_2

// @f4 0x14213c8f0  Scaleform/kernel/SF_Atomic.h:721
// Writes a 32-bit value through the given pointer.
void Scaleform_AtomicOps_int_Store_Release(int* target, int value)
{
    *target = value;
}

// @f4 0x14213c900  Scaleform/kernel/SF_Atomic.h:754
// Writes a 32-bit value through the given pointer.
void Scaleform_AtomicValueBase_int_Store_Release(int* target, int value)
{
    *target = value;
}

// @f4 0x14213c910  Scaleform/kernel/SF_Atomic.h:754
namespace ns_Scaleform_AtomicValueBase_Scaleform_Render_Texture_Store_Release {
struct Obj
{
    __int64 f;
};

void Scaleform_AtomicValueBase_Scaleform_Render_Texture_Store_Release(Obj* p, __int64 val)
{
    p->f = val;
}
}   // namespace ns_Scaleform_AtomicValueBase_Scaleform_Render_Texture_Store_Release

// @f4 0x14213c920  Scaleform/kernel/sf_alg.h:975
namespace ns_Scaleform_Alg_ByteUtil_SystemToLE_uchar {
// src: PC_PDB_2019 0x14213c920
namespace Scaleform { namespace Alg { namespace ByteUtil { unsigned char SystemToLE(unsigned char); } } }

unsigned char Scaleform::Alg::ByteUtil::SystemToLE(unsigned char v)
{
    return v;
}
}   // namespace ns_Scaleform_Alg_ByteUtil_SystemToLE_uchar

// @f4 0x14213c930  Scaleform/kernel/sf_alg.h:977
namespace ns_Scaleform_Alg_ByteUtil_SystemToLE_ushort {
// src: PC_PDB_2019 0x14213c930
namespace Scaleform { namespace Alg { namespace ByteUtil { unsigned short SystemToLE(unsigned short); } } }

unsigned short Scaleform::Alg::ByteUtil::SystemToLE(unsigned short v)
{
    return v;
}
}   // namespace ns_Scaleform_Alg_ByteUtil_SystemToLE_ushort

// @f4 0x14213c940  Scaleform/kernel/sf_alg.h:980
// src: PC_PDB_2019 0x14213c940  long Scaleform::Alg::ByteUtil::SystemToLE(long v)
int Scaleform_Alg_ByteUtil_SystemToLE(int v)
{
    return v;
}

// @f4 0x14213c950  Scaleform/render/Render_Image.h:1785
namespace ns_Scaleform_Render_SubImage_TextureLost {
struct SubImage;
struct Image;

struct SubImage
{
    uint8_t pad0[0x28];
    Image* pImage; // +0x28
};

struct Image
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
};


void Scaleform_Render_SubImage_TextureLost(SubImage* apArg1)
{
    apArg1->pImage->vf24();
}
}   // namespace ns_Scaleform_Render_SubImage_TextureLost

// @f4 0x14213c960  Scaleform/render/Render_Image.h:1739
namespace ns_Scaleform_Render_TextureImage_TextureLost {
// TextureImage and Image, Render_Image.h.

namespace Scaleform
{

// Base for classes with a virtual destructor and a thread-safe reference count.
class RefCountVImpl
{
protected:
    int RefCount;

public:
    RefCountVImpl() : RefCount(1) { }
    virtual ~RefCountVImpl() { }
    void AddRef() { ++RefCount; }
};

namespace Render
{

enum ImageFormat : uint32_t
{
    Image_None   = 0,
    Image_R8G8B8A8 = 1,
};

// Pointer that can be exchanged atomically.
template<class T>
class AtomicPtr
{
    T* pValue;

public:
    AtomicPtr() : pValue(0) { }
    explicit AtomicPtr(T* pvalue) : pValue(pvalue) { }

    T* Exchange_NoSync(T* pvalue)
    {
        union PtrBits { T* ptr; int64_t bits; } old, next;
        next.ptr = pvalue;
        old.bits = _InterlockedExchange64((int64_t*)&pValue, next.bits);
        return old.ptr;
    }
};

class Image;

// Scaleform::RefCountVImpl::Release of the texture it is given.
extern "C" void Scaleform_RefCountImpl_Release(void* self);

// Hardware texture held by an image.
class Texture : public RefCountVImpl
{
public:
    virtual bool        Initialize() = 0;
    virtual bool        IsValid() const = 0;
    virtual Image*      GetImage() const = 0;
    virtual ImageFormat GetFormat() const = 0;
    virtual ImageFormat GetImageFormat() const;
    virtual void        GetTextureSize() const = 0;
    virtual void        GetUVGenMatrix() const;

    // Notifies the texture that its image is about to be unavailable.
    virtual void        ImageLost();
};

class ImageBase : public RefCountVImpl
{
public:
    virtual ~ImageBase() { }
};

// Reference-counted image; pTexture may be released from another thread.
class Image : public ImageBase
{
public:
    enum TextureLossReason
    {
        TLR_ManagerDestroyed,
        TLR_DeviceLost,
        TLR_SwappedOut
    };

protected:
    AtomicPtr<Texture> pTexture;
    void*              pUpdateSync;
    void*              pInverseMatrix;

    // Releases the texture atomically with proper notification.
    void releaseTexture()
    {
        Texture* ptexture = pTexture.Exchange_NoSync(0);
        if (ptexture)
        {
            ptexture->ImageLost();
            Scaleform_RefCountImpl_Release(ptexture);
        }
    }

public:
    virtual void TextureLost(TextureLossReason reason) = 0;
};

class TextureImage : public Image
{
    ImageFormat Format;
    int         SizeWidth;
    int         SizeHeight;
    uint32_t    Use;

public:
    // TextureImage can't be restored by default.
    virtual void TextureLost(TextureLossReason reason);
};

// src: PC_PDB_2019 0x14213c960
void TextureImage::TextureLost(TextureLossReason reason)
{
    releaseTexture();
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TextureImage_TextureLost

// @f4 0x14213c9a0  Scaleform/render/Render_Image.cpp:806
namespace ns_Scaleform_Render_MappedTextureBase_Unmap {
struct MappedTextureBase;
struct Texture;

struct MappedTextureBase
{
    uint8_t pad0[0x8];
    Texture* m8; // +0x8
    void* m10; // +0x10
};

struct Texture
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};


void* Scaleform_Render_MappedTextureBase_Unmap(MappedTextureBase* apArg1)
{
    void* value = apArg1->m8;
    apArg1->m8->m48 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return value;
}
}   // namespace ns_Scaleform_Render_MappedTextureBase_Unmap

// @f4 0x14213c9c0  Scaleform/render/Render_Image.cpp:1258
class ScaleformImage
{
public:
    void* m_pVtable;       // 0x00
    void* m_pRenderer;     // 0x08
    void* m_pTexture;      // 0x10
    unsigned int m_width;  // 0x18
    unsigned int m_height; // 0x1c
    unsigned int m_format; // 0x20
    unsigned int m_flags;  // 0x24
};

struct ScaleformImageData
{
    void* m_pPixels;       // 0x00
    unsigned char m_flags; // 0x08
};

class ScaleformRawImage : public ScaleformImage
{
public:
    ScaleformImageData Data; // 0x28
};

// src: PC_PDB_2019 0x14213c9c0
bool Scaleform_Render_RawImage_Unmap(ScaleformRawImage* apImage)
{
    apImage->Data.m_flags &= ~0x10;
    return true;
}

// @f4 0x14213c9d0  Scaleform/render/Render_Image.h:1780
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_SubImage_Unmap()
{
    return false;
}

// @f4 0x14213c9e0  Scaleform/render/Render_Image.cpp:1849
namespace ns_Scaleform_Render_Texture_Unmap {
struct Texture;

struct TextureManager
{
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0(Texture* handler, bool flag);
};

struct TextureManagerLocks
{
    uint64_t unk00;
    uint64_t unk08;
    TextureManager* pManager;
};

struct Texture
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TextureManagerLocks* inner20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* active48;
};

bool Scaleform_Render_Texture_Unmap(Texture* handler)
{
    if (handler->active48 == 0)
        return false;

    TextureManagerLocks* inner = handler->inner20;
    TextureManager* dispatcher;
    if (inner != 0)
        dispatcher = inner->pManager;
    else
        dispatcher = 0;

    dispatcher->unkb0(handler, true);
    return true;
}
}   // namespace ns_Scaleform_Render_Texture_Unmap

// @f4 0x14213ca20  Scaleform/render/Render_Image.cpp:1420
namespace ns_Scaleform_Render_TextureImage_Unmap {
struct TextureImage;
struct Texture;

struct TextureImage
{
    uint8_t pad0[0x10];
    Texture* pTexture; // +0x10
};

struct Texture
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
};


void Scaleform_Render_TextureImage_Unmap(TextureImage* apArg1)
{
    apArg1->pTexture->vf14();
}
}   // namespace ns_Scaleform_Render_TextureImage_Unmap

// @f4 0x14213d470  Scaleform/render/Render_Image.cpp:503
namespace ns_Scaleform_Render_ImageData_Write {
// src: Scaleform GFx 4.3.28, Render/Render_Image.cpp, ImageData::Write
// src: PC_PDB_2019 0x14213d470

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef int SInt32;
typedef size_t UPInt;

class File
{
public:
    virtual ~File();
    virtual const char* GetFilePath() = 0;
    virtual bool IsValid() = 0;
    virtual bool IsWritable() = 0;
    virtual int Tell() = 0;
    virtual long long LTell() = 0;
    virtual int GetLength() = 0;
    virtual long long LGetLength() = 0;
    virtual int GetErrorCode() = 0;
    virtual int Write(const UByte* pbuffer, int numBytes) = 0;

    void PWrite32(UInt32 v) { Write((UByte*)&v, 4); }
    void PWrite16(UInt16 v) { Write((UByte*)&v, 2); }
    void PWrite8(UInt8 v) { Write((UByte*)&v, 1); }

    inline void WriteUByte(UByte v) { PWrite8((UInt8)v); }
    inline void WriteUInt16(UInt16 v) { PWrite16((UInt16)v); }
    inline void WriteUInt32(UInt32 v) { PWrite32((UInt32)v); }
    inline void WriteSInt32(SInt32 v) { PWrite32((UInt32)v); }
};

namespace Render {

typedef int ImageFormat;

struct Color
{
    UInt32 Raw;
    UInt32 ToColor32() const { return Raw; }
};

class Palette
{
    mutable int RefCount;
protected:
    UInt16 ColorCount;
    bool HasAlphaFlag;
    Color Colors[1];

public:
    bool HasAlpha() const { return HasAlphaFlag; }
    unsigned GetColorCount() const { return ColorCount; }
    const Color& operator[] (unsigned i) const { return Colors[i]; }
};

struct ImagePlane
{
    UInt32 Width, Height;
    UPInt Pitch;
    UPInt DataSize;
    UByte* pData;
};

template<class T>
class Ptr
{
public:
    T* operator -> () const { return pObject; }
    operator T* () const { return pObject; }
    T* pObject;
};

class ImageData
{
public:
    void Write(File& file, unsigned long version) const;

    ImageFormat Format;
    unsigned Use;
    UByte Flags;
    UByte LevelCount;
    UInt16 RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;

private:
    ImagePlane Plane0;
};

void ImageData::Write(File& file, unsigned long version) const
{
    file.WriteSInt32(Format);
    file.WriteUInt32(Use);
    file.WriteUByte(Flags);
    file.WriteUByte(LevelCount);
    file.WriteUInt16(RawPlaneCount);
    for (UInt16 i = 0; i < RawPlaneCount; ++i)
    {
        file.WriteUInt32(pPlanes[i].Width);
        file.WriteUInt32(pPlanes[i].Height);
        file.WriteUInt32((UInt32)pPlanes[i].Pitch);
        file.WriteUInt32((UInt32)pPlanes[i].DataSize);
        for (UPInt j = 0; j < pPlanes[i].DataSize; ++j)
        {
            file.WriteUByte(pPlanes[i].pData[j]);
        }
    }

    if (pPalette)
    {
        file.WriteUInt16(static_cast<UInt16>(pPalette->GetColorCount()));
        file.WriteUByte(pPalette->HasAlpha() ? 1 : 0);
        for (unsigned i = 0; i < pPalette->GetColorCount(); ++i)
        {
            file.WriteUInt32((*pPalette)[i].ToColor32());
        }
    }
    else
    {
        file.WriteUInt16(0);
    }
}

}}
}   // namespace ns_Scaleform_Render_ImageData_Write

// @f4 0x14213d6b0  Scaleform/kernel/SF_File.h:232
namespace ns_Scaleform_File_WriteSInt32 {
// src: REASONED 0x14213d6b0

namespace Scaleform
{
class File
{
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();

    // The byte sink the typed writers funnel into.
    virtual void Write(const void* pData, unsigned int size);

    void WriteUInt32(unsigned int v);
};
}

void Scaleform::File::WriteUInt32(unsigned int v)
{
    unsigned int value = v;
    Write(&value, sizeof(value));
}
}   // namespace ns_Scaleform_File_WriteSInt32

// @f4 0x14213d6d0  Scaleform/kernel/SF_File.h:225
namespace ns_Scaleform_File_WriteUByte {
// src: PC_PDB_2019 0x14213d6d0

namespace Scaleform
{
class File
{
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();

    // The byte sink the typed writers funnel into.
    virtual void Write(const void* pData, unsigned int size);

    void WriteUByte(unsigned char v);
};
}

void Scaleform::File::WriteUByte(unsigned char v)
{
    unsigned char value = v;
    Write(&value, sizeof(value));
}
}   // namespace ns_Scaleform_File_WriteUByte

// @f4 0x14213d6f0  Scaleform/kernel/SF_File.h:229
namespace ns_Scaleform_File_WriteUInt16 {
// src: PC_PDB_2019 0x14213d6f0

namespace Scaleform
{
class File
{
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();

    // The byte sink the typed writers funnel into.
    virtual void Write(const void* pData, unsigned int size);

    void WriteUInt16(unsigned short v);
};
}

void Scaleform::File::WriteUInt16(unsigned short v)
{
    unsigned short value = v;
    Write(&value, sizeof(value));
}
}   // namespace ns_Scaleform_File_WriteUInt16

// @f4 0x14213d710  Scaleform/render/Render_Image.cpp:155
namespace ns_Scaleform_Render_ImageData_allocPlanes {
// src: PC_PDB_2019 0x14213d710 (Scaleform/Render/Render_Image.cpp)
// Sets up the plane table of an image: more than one plane (multi-plane formats, or one plane per mip level when
// mipmaps are kept separate) comes from the image's heap; on failure it falls back to the embedded first plane.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;
typedef unsigned short UInt16;

struct AllocInfo;
struct HeapDesc;
class SysAllocPaged;

// src: Scaleform SDK (MemoryHeap virtual interface, in declaration order)
class MemoryHeap
{
public:
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc);
    virtual void DestroyArena(UPInt arena);
    virtual bool ArenaIsEmpty(UPInt arena);
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(UPInt newLimit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
};

// Memory::pGlobalHeap
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Render {

enum ImageFormat
{
    Image_None = 0,
    Image_Y8_U2_V2 = 200,
    Image_Y8_U2_V2_A8 = 201,
    ImageFormat_Mask = 0xFFF
};

class Palette;

// src: PC_PDB_2019 (Scaleform::Render::ImagePlane, 32 bytes)
struct ImagePlane
{
    unsigned Width;
    unsigned Height;
    UPInt Pitch;
    UPInt DataSize;
    UByte* pData;
};

// src: PC_PDB_2019 (Scaleform::Render::ImageData)
class ImageData
{
public:
    enum ImageDataFlags
    {
        Flag_SeparateMipmaps = 0x01,
        Flag_AllocPlanes = 0x02,
        Flag_LocalHeap = 0x04
    };

    static unsigned GetFormatPlaneCount(ImageFormat fmt)
    {
        switch (fmt & ImageFormat_Mask)
        {
        case Image_None:
            return 0;
        case Image_Y8_U2_V2:
            return 3;
        case Image_Y8_U2_V2_A8:
            return 4;
        }
        return 1;
    }

private:
    bool allocPlanes(ImageFormat format, unsigned mipLevelCount, bool separateMipmaps);

public:
    ImageFormat Format;      // 00
    unsigned Use;            // 04
    UByte Flags;             // 08
    UByte LevelCount;        // 09
    UInt16 RawPlaneCount;    // 0a
    ImagePlane* pPlanes;     // 10
    Palette* pPalette;       // 18 Ptr<Palette>
    ImagePlane Plane0;       // 20
};

bool ImageData::allocPlanes(ImageFormat format, unsigned mipLevelCount, bool separateMipmaps)
{
    unsigned planeCount = GetFormatPlaneCount(format) * (separateMipmaps ? mipLevelCount : 1);

    if (planeCount > 1)
    {
        MemoryHeap* pheap = Scaleform_Memory_pGlobalHeap;
        if (Flags & Flag_LocalHeap)
            pheap = pheap->GetAllocHeap(this);
        pPlanes = (ImagePlane*)pheap->Alloc(sizeof(ImagePlane) * planeCount);
        if (!pPlanes)
        {
            RawPlaneCount = 1;
            pPlanes = &Plane0;
            return false;
        }
        memset(pPlanes, 0, sizeof(ImagePlane) * planeCount);
        Flags |= Flag_AllocPlanes;
    }

    Format = format;
    RawPlaneCount = (UInt16)planeCount;
    LevelCount = (UByte)mipLevelCount;
    if (separateMipmaps)
        Flags |= Flag_SeparateMipmaps;
    return true;
}

}
}
}   // namespace ns_Scaleform_Render_ImageData_allocPlanes

// @f4 0x14213d810  Scaleform/render/Render_Image.cpp:1158
namespace ns_Scaleform_Render_RawImage_freeData {
class MemoryHeap
{
public:
    virtual void v00(); virtual void CreateArena(); virtual void DestroyArena(); virtual void ArenaIsEmpty();
    virtual void CreateHeap(); virtual void SetLimitHandler(); virtual void SetLimit(); virtual void AddRef();
    virtual void Release(); virtual void v09(); virtual void v0a(); virtual void Realloc();
    virtual void Free(void* block);     // 0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace Render {

struct ImagePlane
{
    unsigned int Width;
    unsigned int Height;
    unsigned int Pitch;
    unsigned int DataSize;
    unsigned long long Extra;
    unsigned char* pData;
};

struct ImageData
{
    unsigned char hdr[10];
    unsigned short RawPlaneCount;
    unsigned char pad[4];
    ImagePlane* pPlanes;
};

class Image
{
public:
    virtual void v0();
    unsigned char pad[0x20];
};

class RawImage : public Image
{
public:
    ImageData Data;
    void freeData();
};

// src: PC_PDB_2019 0x14213d810
void RawImage::freeData()
{
    for (unsigned i = 0; i < Data.RawPlaneCount; i++)
    {
        if (Data.pPlanes[i].pData)
        {
            Scaleform_Memory_pGlobalHeap->Free(Data.pPlanes[i].pData);
            Data.pPlanes[i].pData = 0;
        }
    }
}

}}
}   // namespace ns_Scaleform_Render_RawImage_freeData

// @f4 0x14213d880  Scaleform/render/Render_Image.cpp:188
namespace ns_Scaleform_Render_ImageData_freePlanes {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct MemoryHeap
{
    virtual void unknown000();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown048();
    virtual void unknown050();
    virtual void Realloc();
    virtual void Free(void* planes);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct ImageData
{
    uint8_t unknown000[8];
    uint8_t flags;
    uint8_t unknown009[7];
    void* planes;
    void freePlanes();
};

void ImageData::freePlanes()
{
    uint8_t value = flags;
    if ((value & 2) != 0)
    {
        void* planes = this->planes;
        flags = value & 0xfd;
        Scaleform_Memory_pGlobalHeap->Free(planes);
        this->planes = &unknown000[0x20];
    }
    else
    {
        this->planes = &unknown000[0x20];
    }
}
}   // namespace ns_Scaleform_Render_ImageData_freePlanes

// @f4 0x14213d8d0  Scaleform/render/Render_Image.cpp:1699
struct Item {
    virtual void unk00();
    virtual int unk08();
};

struct ItemList {
    uint8_t unk00[0x68];
    Item** items;
    uint64_t count;
};

Item* Scaleform_Render_TextureManager_getTextureFormat(ItemList* list, int id)
{
    uint32_t index = 0;
    if (list->count > index)
    {
        do
        {
            Item* item = list->items[index];
            if (item != 0 && item->unk08() == id)
                return list->items[index];
            ++index;
        } while (index < list->count);
    }
    return 0;
}

// @f4 0x14213d950  Scaleform/render/Render_Image.cpp:1146
namespace ns_Scaleform_Render_RawImage_hasData {
struct ImagePlane
{
    uint64_t unk00;
    uint64_t Pitch;
    uint64_t DataSize;
    void* pData;
};

struct RawImage
{
    uint8_t unk00[0x32];
    uint16_t Data_RawPlaneCount;
    uint8_t unk34[4];
    ImagePlane* Data_pPlanes;
    bool hasData() const;
};

bool RawImage::hasData() const
{
    uint16_t count = Data_RawPlaneCount;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (Data_pPlanes[index].pData != 0)
            return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_RawImage_hasData

// @f4 0x14213d980  Scaleform/render/Render_Image.cpp:869
namespace ns_Scaleform_Render_Image_initTexture_NoAddRef {
namespace Scaleform { namespace Render {
class Texture;
class Image { public: unsigned __int64 baseImage[2]; Texture* pTexture; void initTexture_NoAddRef(Texture* ptexture); };
// src: PC_PDB_2019 0x14213d980
void Image::initTexture_NoAddRef(Texture* ptexture) { pTexture = ptexture; }
} }
}   // namespace ns_Scaleform_Render_Image_initTexture_NoAddRef

// @f4 0x14213d990  Scaleform/render/Render_Image.cpp:1709
namespace ns_Scaleform_Render_TextureManager_mapTexture_uint {
extern "C" long _InterlockedCompareExchange(volatile long*, long, long);

namespace Scaleform { namespace Render {

class Texture;

class MappedTextureBase
{
public:
    virtual ~MappedTextureBase();
    virtual bool Map(Texture* ptexture, unsigned mipLevel, unsigned levelCount);

    Texture* pTexture;
    unsigned StartMipLevel;
    long LevelCount;
};

class TextureManager
{
public:
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual MappedTextureBase* getDefaultMappedTexture();   // slot 23
    virtual MappedTextureBase* createMappedTexture();       // slot 24
    virtual MappedTextureBase* mapTexture(Texture* ptexture, unsigned mipLevel, unsigned levelCount);
};

// src: PC_PDB_2019 0x14213d990
MappedTextureBase* TextureManager::mapTexture(Texture* ptexture, unsigned mipLevel, unsigned levelCount)
{
    MappedTextureBase* pdefault = getDefaultMappedTexture();
    MappedTextureBase* pmap;
    _InterlockedCompareExchange(&pdefault->LevelCount, -1, 0);
    if (pdefault->LevelCount == -1)
    {
        pmap = pdefault;
    }
    else
    {
        pmap = createMappedTexture();
        if (!pmap)
            return 0;
    }
    if (pmap->Map(ptexture, mipLevel, levelCount))
        return pmap;
    if (pmap != pdefault)
        delete pmap;
    return 0;
}

}}
}   // namespace ns_Scaleform_Render_TextureManager_mapTexture_uint

// @f4 0x14213dce0  Scaleform/render/Render_Image.cpp:1568
namespace ns_Scaleform_Render_TextureManager_precreateTexture {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Image.cpp, TextureManager::precreateTexture
// src: PC_PDB_2019 0x14213dce0

namespace Scaleform { namespace Render {

enum
{
    ImageFormat_Mask        = 0xFFF,
    ImageUse_GenMipmaps     = 0x02,
    ImageUse_PartialUpdate  = 0x20,
    ImageUse_Update         = 0x10,
    ImageUse_Map_Mask       = 0xC0,
    ImageUse_InitOnly       = 0x100,
    ImageUse_RenderTarget   = 0x400,
    ImageUse_ReadOnly_Mask  = ImageUse_Update | ImageUse_PartialUpdate | ImageUse_Map_Mask,
    Image_Compressed_Start  = 0x32,
    Image_Compressed_End    = 0x41,
    Type_ImageBase_Value    = 0
};

struct TextureFormat
{
    unsigned Format;
};

class ImageBase
{
public:
    virtual ~ImageBase() {}
    virtual int      Reserved1() { return 0; }
    virtual int      Reserved2() { return 0; }
    virtual int      GetImageType() const { return 0; }
    virtual unsigned GetFormatNoConv() const { return 0; }
};

class TextureManager
{
public:
    virtual ~TextureManager() {}
    virtual void Slot1()  {}
    virtual void Slot2()  {}
    virtual void Slot3()  {}
    virtual void Slot4()  {}
    virtual void Slot5()  {}
    virtual void Slot6()  {}
    virtual void Slot7()  {}
    virtual void Slot8()  {}
    virtual void Slot9()  {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual const TextureFormat* getTextureFormat(unsigned format) { return 0; }
    virtual bool isScanlineCompatible(const TextureFormat* p) { return false; }

    const TextureFormat* precreateTexture(unsigned format, unsigned use, ImageBase* pimage);
};

const TextureFormat* TextureManager::precreateTexture(unsigned format, unsigned use, ImageBase* pimage)
{
    if (pimage)
    {
        if ((format & ImageFormat_Mask) != (pimage->GetFormatNoConv() & ImageFormat_Mask))
            return 0;
        if ((pimage->GetImageType() == Type_ImageBase_Value) && !(use & ImageUse_InitOnly))
            return 0;
    }
    else
    {
        if (!(use & (ImageUse_ReadOnly_Mask | ImageUse_RenderTarget)))
            return 0;
    }

    const TextureFormat* ptformat = getTextureFormat(format);
    if (!ptformat)
        return 0;
    unsigned baseFormat = format & ImageFormat_Mask;
    if ((baseFormat >= Image_Compressed_Start && baseFormat <= Image_Compressed_End) &&
        (use & (ImageUse_GenMipmaps | ImageUse_Map_Mask | ImageUse_PartialUpdate | ImageUse_RenderTarget)))
        return 0;
    if (((use & ImageUse_Map_Mask) != 0) && !isScanlineCompatible(ptformat))
        return 0;
    return ptformat;
}

} }
}   // namespace ns_Scaleform_Render_TextureManager_precreateTexture

// @f4 0x14213ddb0  Scaleform/render/Render_Image.h:1208
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_TextureManager_processInitTextures() {
}

// @f4 0x14213ddc0  Scaleform/render/Render_Image.h:1207
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_TextureManager_processTextureKillList() {
}

// @f4 0x14213ddd0  Scaleform/render/Render_Image.cpp:857
namespace ns_Scaleform_Render_Image_releaseTexture {
// src: PC_PDB_2019 0x14213ddd0  Scaleform::Render::Image::releaseTexture

void Scaleform_RefCountImpl_Release(void* pobject);  // Scaleform::RefCountVImpl::Release

namespace Scaleform {

typedef void* volatile* VoidPtrVolatilePtr;

template <class T>
class AtomicPtr
{
public:
    T* Exchange(T* pvalue)
    {
        return reinterpret_cast<T*>(_InterlockedExchangePointer((VoidPtrVolatilePtr)&pObject, pvalue));
    }

    T* pObject;
};

namespace Render {

class Image;

// The texture interface: the virtual slot order below is the interface's own (the
// texture classes of each renderer fill in the slots).
class Texture
{
public:
    virtual ~Texture();
    virtual bool Initialize() = 0;
    virtual bool IsValid() const = 0;
    virtual Image* GetImage() const = 0;
    virtual int GetFormat() const = 0;
    virtual int GetImageFormat() const;
    virtual void GetTextureSize() const = 0;
    virtual void GetUVGenMatrix(void* pmatrix) const;
    virtual void ImageLost();
    virtual void LoseManager();
    virtual void LoseTextureData();
};

class ImageBase
{
public:
    void* pVTable;        // 0x00
    int32_t RefCount;     // 0x08
    int32_t Pad;          // 0x0c
};

class Image : public ImageBase
{
public:
    AtomicPtr<Texture> pTexture;      // 0x10
    void* pUpdateSync;                // 0x18
    void* pInverseMatrix;             // 0x20

protected:
    void releaseTexture();
};

void Image::releaseTexture()
{
    Texture* ptexture = pTexture.Exchange(0);
    if (ptexture)
    {
        ptexture->ImageLost();
        Scaleform_RefCountImpl_Release(ptexture);
    }
}

}}  // namespace Scaleform::Render
}   // namespace ns_Scaleform_Render_Image_releaseTexture

// @f4 0x14213de00  Scaleform/render/Render_Image.cpp:1729
namespace ns_Scaleform_Render_TextureManager_unmapTexture {
struct Texture;
struct MappedTextureBase;
struct TextureManager;

struct Texture
{
    uint8_t pad0[0x48];
    MappedTextureBase* pMap; // +0x48
};

struct MappedTextureBase
{
    virtual void vf0(int);
    virtual void Map();
    virtual void Unmap(int, unsigned char);
};

struct TextureManager
{
    virtual void vf0();
    virtual void CreateTexture();
    virtual void GetTextureFormatSupport();
    virtual void GetTextureUseCaps();
    virtual void IsNonPow2Supported();
    virtual void CreateDepthStencilSurface();
    virtual void CreateDSBuffer();
    virtual void CanCreateTextureCurrentThread();
    virtual void ProcessQueues();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void GetDrawableImageFormat();
    virtual void IsDrawableImageFormat();
    virtual void GetImageSwizzler();
    virtual void processTextureKillList();
    virtual void processInitTextures();
    virtual void getTextureFormat();
    virtual void isScanlineCompatible();
    virtual void vf20();
    virtual void vf21();
    virtual void unmapTexture();
    virtual void* getDefaultMappedTexture();
};


void Scaleform_Render_TextureManager_unmapTexture(TextureManager* apArg1, Texture* ptexture, bool applyUpdate)
{
    MappedTextureBase* value = ptexture->pMap;
    ptexture->pMap->Unmap(applyUpdate, applyUpdate);
    if (value != apArg1->getDefaultMappedTexture())
    {
        value->vf0(1);
    }
}
}   // namespace ns_Scaleform_Render_TextureManager_unmapTexture

// @f4 0x142c016b0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_ImageSwizzler_vftable;
extern void* swizzler;

void atexit_Scaleform_Render_TextureManager_GetImageSwizzler_swizzler()
{
    swizzler = &Scaleform_Render_ImageSwizzler_vftable;
}
