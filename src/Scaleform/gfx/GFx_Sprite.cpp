// Functions of Scaleform/gfx/GFx_Sprite in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <stdarg.h>
#include <string.h>
#include "shared/ObjectSlot.h"
#include "enums/Scaleform_GFx.h"

// @f4 0x14226af00  Scaleform/kernel/SF_RefCount.h:397
void Scaleform_GFx_Resource_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_MovieDef_ctor_GFx_Sprite(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_GFx_Resource_AddRef(replacement);
    slot->object = replacement;
    return slot;
}

// @f4 0x14226af40  Scaleform/kernel/SF_RefCount.h:397
void Scaleform_GFx_Resource_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_TimelineDef_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_GFx_Resource_AddRef(replacement);
    slot->object = replacement;
    return slot;
}

// @f4 0x14226afc0  Scaleform/gfx/GFx_FontManager.h:59
namespace ns_Scaleform_GFx_FontHandle_ctor_Render {
extern uint8_t Scaleform_GFx_FontHandle_vftable;

void Scaleform_Render_Text_FontHandle_ctor_FontManagerBase(void* self, void* a2, void* a3, void* a4, uint32_t a5);
void Scaleform_GFx_Resource_AddRef(void* object);

struct FontHandle
{
    void* vtable;
    uint64_t unk08;
    uint64_t pFontManager;
    uint64_t unk18;
    uint64_t FontName;
    uint64_t unk28;
    uint64_t pFont;
    void* pSourceMovieDef;
};

FontHandle* Scaleform_GFx_FontHandle_ctor_Render(FontHandle* self, void* pmanager, void* pfont, void* pfontName, uint32_t overridenFontFlags, void* pdefImpl)
{
    Scaleform_Render_Text_FontHandle_ctor_FontManagerBase(self, pmanager, pfont, pfontName, overridenFontFlags);

    self->vtable = &Scaleform_GFx_FontHandle_vftable;

    if (pdefImpl != 0)
        Scaleform_GFx_Resource_AddRef(pdefImpl);

    self->pSourceMovieDef = pdefImpl;
    return self;
}
}   // namespace ns_Scaleform_GFx_FontHandle_ctor_Render

// @f4 0x14226b010  Scaleform/render/text/text_fontmanager.h:73
namespace ns_Scaleform_Render_Text_FontHandle_ctor_FontManagerBase {
// src: PC_PDB_2019 0x14226b010 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_RefCountImplCore_vftable[];
extern uint8_t Scaleform_Render_Text_FontHandle_vftable[];
int32_t Scaleform_String_CompareNoCase_SF_String(uint8_t*, uint8_t*);
uint8_t* Scaleform_StringLH_ctor_SF_String(uint8_t*);
void Scaleform_RefCountImpl_AddRef(uint8_t*);
void Scaleform_String_operator_assign_char(uint8_t*, uint8_t*);

struct Vol_0_uint64_t
{
    uint64_t volatile f;
};

uint64_t Scaleform_Render_Text_FontHandle_ctor_FontManagerBase(uint8_t* self, uint64_t pmanager, uint64_t pfont, uint64_t pfontName, uint32_t overridenFontFlags)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t r1;
    uint8_t* t2;
    int32_t string;
    ((Vol_0_uint64_t*)(self))->f = (uint64_t)Scaleform_RefCountImplCore_vftable;
    *(uint64_t*)(self + 0x10) = pmanager;
    *(uint32_t*)(self + 0x8) = 1;
    *(uint64_t*)(self) = (uint64_t)Scaleform_Render_Text_FontHandle_vftable;
    *(uint32_t*)((self + 0x20) - 0x8) = overridenFontFlags;
    Scaleform_StringLH_ctor_SF_String((self + 0x20));
    *(uint32_t*)(self + 0x28) = 0x3f800000;
    if ((pfont != (uint64_t)0)) {
        Scaleform_RefCountImpl_AddRef((uint8_t*)pfont);
        v0 = pfont;
    } else {
        v0 = (uint64_t)0;
    }
    *(uint64_t*)(self + 0x30) = v0;
    if ((pfontName != (uint64_t)0)) {
        t0 = *(uint64_t*)((uint8_t*)(uint8_t*)v0);
        r1 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x8))(v0);
        t2 = *(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x8);
        string = Scaleform_String_CompareNoCase_SF_String((uint8_t*)r1, (uint8_t*)pfontName);
        if (((uint32_t)string != 0)) {
            Scaleform_String_operator_assign_char((self + 0x20), (uint8_t*)pfontName);
        }
        v1 = pfontName;
    } else {
        v1 = (uint64_t)0;
    }
    return (uint64_t)self;
}
}   // namespace ns_Scaleform_Render_Text_FontHandle_ctor_FontManagerBase

// @f4 0x14226b360  Scaleform/kernel/sf_listalloc.h:96
namespace ns_Scaleform_ListAllocBase_dtor_GFx {
struct Node
{
    uint8_t unknown000[0x15e0];
    Node* unknown15e0;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Node* node) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ListAllocBase_dtor_GFx(Node** object)
{
    Node* current = *object;
    if (current == NULL)
        return;
    for (;;)
    {
        MemoryHeap* iface = Scaleform_Memory_pGlobalHeap;
        Node* next = current->unknown15e0;
        iface->unknown060(current);
        current = next;
        if (next == NULL)
            break;
    }
}
}   // namespace ns_Scaleform_ListAllocBase_dtor_GFx

// @f4 0x14226b3a0
namespace ns_Scaleform_ListAllocDH_dtor {
struct Node
{
    uint8_t unknown000[0x15e0];
    Node* unknown15e0;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Node* node) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ListAllocDH_dtor(Node** object)
{
    Node* current = *object;
    if (current == NULL)
        return;
    for (;;)
    {
        MemoryHeap* iface = Scaleform_Memory_pGlobalHeap;
        Node* next = current->unknown15e0;
        iface->unknown060(current);
        current = next;
        if (next == NULL)
            break;
    }
}
}   // namespace ns_Scaleform_ListAllocDH_dtor

// @f4 0x14226b420  Scaleform/gfx/GFx_FontManager.h:260
namespace ns_Scaleform_GFx_FontHandle_dtor {
struct FontHandle;
struct Object2;
struct MemoryHeap;

struct FontHandle
{
    void* __restrict m0; // +0x0
    uint8_t pad8[0x8];
    void* __restrict m10; // +0x10
    uint8_t pad18[0x8];
    void* __restrict m20; // +0x20
    uint8_t pad28[0x8];
    void* pFont; // +0x30
    void* pSourceMovieDef; // +0x38
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct MemoryHeap
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf7();
    virtual void vf6();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(Object2*);
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_Text_FontHandle_vftable[];
extern unsigned char Scaleform_GFx_FontHandle_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);
void* Scaleform_RefCountImpl_Release(void*);
void* Scaleform_GFx_Resource_Release(void*);
void* Scaleform_GFx_FontManager_RemoveFontHandle(void*, void*);

void Scaleform_GFx_FontHandle_dtor(FontHandle* apArg1)
{
    apArg1->m0 = Scaleform_GFx_FontHandle_vftable;
    if (apArg1->m10 != 0)
    {
        Scaleform_GFx_FontManager_RemoveFontHandle((apArg1->m10), apArg1);
    }
    if (apArg1->pFont != 0)
    {
        Scaleform_RefCountImpl_Release((apArg1->pFont));
    }
    (&apArg1->pFont)[0] = 0;
    if (apArg1->pSourceMovieDef != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->pSourceMovieDef);
    }
    apArg1->m0 = Scaleform_Render_Text_FontHandle_vftable;
    if ((&apArg1->pFont)[0] != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pFont);
    }
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m20) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_FontHandle_dtor

// @f4 0x14226b4b0  Scaleform/render/text/text_fontmanager.h:83
namespace ns_Scaleform_Render_Text_FontHandle_dtor {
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

extern void* Scaleform_Memory_pGlobalHeap;
extern uint8_t Scaleform_Render_Text_FontHandle_vftable;

struct RefBlock
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct FontHandle
{
    void* vtable;
    uint8_t unk08[0x18];
    uintptr_t taggedPtr;
    uint8_t unk28[0x08];
    void* pFont;
};

void Scaleform_RefCountImpl_Release(void* resource);
void Scaleform_RefCountImplCore_dtor(void*);

void Scaleform_Render_Text_FontHandle_dtor(FontHandle* object)
{
    object->vtable = &Scaleform_Render_Text_FontHandle_vftable;

    if (object->pFont != 0)
        Scaleform_RefCountImpl_Release(object->pFont);

    RefBlock* block = (RefBlock*)(object->taggedPtr & ~(uintptr_t)3);
    if (_InterlockedDecrement(&block->refCount) == 0)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(block);

    Scaleform_RefCountImplCore_dtor(object);
}
}   // namespace ns_Scaleform_Render_Text_FontHandle_dtor

// @f4 0x14226b510  Scaleform/gfx/GFx_Sprite.cpp:120
namespace ns_Scaleform_GFx_Sprite_dtor {
struct Sprite;
struct CharacterHandle;
struct MemoryHeap;

struct Sprite
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0xb8];
    unsigned char md8; // +0xd8
    uint8_t padd9[0x37];
    void* m110; // +0x110
    uint8_t pad118[0x8];
    void* m120; // +0x120
    CharacterHandle* m128; // +0x128
};

struct CharacterHandle
{
    int m0; // +0x0
};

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
extern unsigned char Scaleform_GFx_Sprite_vftable_RefCountBaseWeakSupport[];
extern unsigned char Scaleform_GFx_Sprite_vftable_LogBase[];
void Scaleform_RefCountNTSImpl_Release(void*);
void Scaleform_GFx_Resource_Release(void*);
void Scaleform_GFx_CharacterHandle_dtor(void*);
void Scaleform_GFx_DisplayObjectBase_SetDirtyFlag(void*);
void Scaleform_GFx_DisplayList_Clear(void*, void*);
void Scaleform_GFx_DisplayObjContainer_dtor(void*);

void Scaleform_GFx_Sprite_dtor(Sprite* apArg1)
{
    apArg1->m0 = Scaleform_GFx_Sprite_vftable_RefCountBaseWeakSupport;
    apArg1->m18 = Scaleform_GFx_Sprite_vftable_LogBase;
    Scaleform_GFx_DisplayList_Clear(&apArg1->md8, apArg1);
    Scaleform_GFx_DisplayObjectBase_SetDirtyFlag(apArg1);
    void* value6 = apArg1->m128;
    if (apArg1->m128 != 0)
    {
        CharacterHandle* value3 = apArg1->m128;
        --apArg1->m128->m0;
        if (value3->m0 <= 0)
        {
            Scaleform_GFx_CharacterHandle_dtor(value3);
            Scaleform_Memory_pGlobalHeap->Free(value3);
        }
        value6 = value3;
    }
    if (apArg1->m120 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m120);
    }
    if (apArg1->m110 != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->m110);
    }
    Scaleform_GFx_DisplayObjContainer_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_Sprite_dtor

// @f4 0x14226b5b0  Scaleform/gfx/GFx_SpriteDef.h:315
namespace ns_Scaleform_GFx_TimelineSnapshot_dtor {
struct ListNode
{
    ListNode* unk00;
    ListNode* next;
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
    virtual void unk60(void* arg);
};

extern void* Scaleform_Memory_pGlobalHeap;

struct ListElement
{
    uint8_t unk00[0x15e0];
    ListElement* next;
};

struct TimelineSnapshot
{
    ListElement* SnapshotHeap_FirstPage;
    uint64_t SnapshotHeap_LastPage;
    uint64_t unk10;
    ListNode* SnapshotHeap_FirstEmptySlot;
    uint64_t SnapshotHeap_pHeapOrPtr;
    void* SnapshotSortedArray_Data_Data;
    uint64_t SnapshotSortedArray_Data_Size;
    uint64_t SnapshotSortedArray_Data_Policy;
    uint64_t SnapshotSortedArray_Data_pHeap;
    ListNode SnapshotList;
};

void Scaleform_GFx_TimelineSnapshot_dtor(TimelineSnapshot* owner)
{
    ListNode* node = owner->SnapshotList.next;
    ListNode* sentinel = &owner->SnapshotList;

    while (node != sentinel)
    {
        ListNode* next = node->next;
        node->unk00 = owner->SnapshotHeap_FirstEmptySlot;
        owner->SnapshotHeap_FirstEmptySlot = node;
        node = next;
    }

    sentinel->unk00 = sentinel;
    sentinel->next = sentinel;

    (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(owner->SnapshotSortedArray_Data_Data);

    ListElement* element = owner->SnapshotHeap_FirstPage;
    while (element != 0)
    {
        ListElement* next = element->next;
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(element);
        element = next;
    }
}
}   // namespace ns_Scaleform_GFx_TimelineSnapshot_dtor

// @f4 0x14226b660  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_FontHandle_operator_assign_GFx_Sprite {
// src: PC_PDB_2019 0x14226b660
namespace Scaleform
{
	namespace GFx
	{
		class FontHandle;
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

	template class Ptr<GFx::FontHandle>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FontHandle_operator_assign_GFx_Sprite

// @f4 0x14226b6d0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_FontHandle {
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

void* Scaleform_RefCountBase_scalar_deleting_dtor_FontHandle(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_FontHandle

// @f4 0x14226b710
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_74 {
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

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_74(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_74

// @f4 0x14226b750
namespace ns_Scaleform_GFx_FontHandle_scalar_deleting_dtor {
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
void Scaleform_GFx_FontHandle_dtor(void*, int);

void* Scaleform_GFx_FontHandle_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_FontHandle_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_FontHandle_scalar_deleting_dtor

// @f4 0x14226b790
namespace ns_Scaleform_Render_Text_FontHandle_scalar_deleting_dtor {
extern uint8_t Scaleform_Render_Text_FontHandle_vftable;
extern void* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void* object);
void Scaleform_RefCountImplCore_dtor(void* object);

struct FontHandle
{
    void* vtable;
    uint64_t unk08;
    uint64_t pFontManager;
    uint64_t unk18;
    uint64_t* FontName;
    uint64_t unk28;
    void* pFont;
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
    virtual void unk60(void* object);
};

FontHandle* Scaleform_Render_Text_FontHandle_scalar_deleting_dtor(FontHandle* self, int deleteFlag)
{
    self->vtable = &Scaleform_Render_Text_FontHandle_vftable;

    if (self->pFont != 0)
        Scaleform_RefCountImpl_Release(self->pFont);

    uint64_t* refBlock = (uint64_t*)((uintptr_t)self->FontName & ~(uintptr_t)3);
    if (_InterlockedDecrement((long*)((char*)refBlock + 8)) == 0)
    {
        MemoryHeap* allocator = *(MemoryHeap**)&Scaleform_Memory_pGlobalHeap;
        allocator->unk60(refBlock);
    }

    Scaleform_RefCountImplCore_dtor(self);

    if (deleteFlag & 1)
    {
        MemoryHeap* allocator = *(MemoryHeap**)&Scaleform_Memory_pGlobalHeap;
        allocator->unk60(self);
    }

    return self;
}
}   // namespace ns_Scaleform_Render_Text_FontHandle_scalar_deleting_dtor

// @f4 0x14226b800
extern void operator_delete_BGSAIWorldLocation(void);

uint64_t Scaleform_GFx_TimelineSnapshot_SnapshotElement_scalar_deleting_dtor(uint64_t argument1,uint8_t argument2)
{
  if ((argument2 & 1) != 0) {
    operator_delete_BGSAIWorldLocation();
  }
  return argument1;
}

// @f4 0x14226b820
namespace ns_Scaleform_GFx_Sprite_scalar_deleting_dtor {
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
void Scaleform_GFx_Sprite_dtor(void*, int);

void* Scaleform_GFx_Sprite_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_Sprite_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_Sprite_scalar_deleting_dtor

// @f4 0x14226b860  Scaleform/gfx/GFx_Sprite.cpp:1402
namespace ns_Scaleform_GFx_Sprite_AddDisplayObject {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int N, class Policy>
class ArrayLH;

namespace GFx {

class DisplayObjectBase;
class CharPosInfo;
class ASString;
class SwfEvent;
struct CharacterCreateInfo;
class InteractiveObject;

} // namespace GFx
} // namespace Scaleform

namespace GFx = Scaleform::GFx;

class AvmSpriteBase;

class AvmDisplayObjBase
{
public:
    virtual void* reserved0();
    virtual void* reserved1();
    virtual AvmSpriteBase* GetTarget();
};

class VTablePrefix
{
public:
    virtual void* v00(); virtual void* v01(); virtual void* v02(); virtual void* v03();
    virtual void* v04(); virtual void* v05(); virtual void* v06(); virtual void* v07();
    virtual void* v08(); virtual void* v09(); virtual void* v10(); virtual void* v11();
    virtual void* v12(); virtual void* v13(); virtual void* v14(); virtual void* v15();
    virtual void* v16(); virtual void* v17(); virtual void* v18(); virtual void* v19();
    virtual void* v20(); virtual void* v21(); virtual void* v22();
};

class AvmSpriteBase : public VTablePrefix
{
public:
    virtual GFx::DisplayObjectBase* AddDisplayObject(
        GFx::CharPosInfo const& pos,
        GFx::ASString const& name,
        Scaleform::ArrayLH<GFx::SwfEvent*, 260, Scaleform::ArrayDefaultPolicy> const* peventHandlers,
        void const* pinitSource,
        unsigned int createFrame,
        unsigned long addFlags,
        GFx::CharacterCreateInfo* pcharCreateOverride,
        GFx::InteractiveObject* origChar);
};

namespace Scaleform { namespace GFx {

class Sprite
{
public:
    virtual DisplayObjectBase* AddDisplayObject(
        CharPosInfo const& pos,
        ASString const& name,
        Scaleform::ArrayLH<SwfEvent*, 260, Scaleform::ArrayDefaultPolicy> const* peventHandlers,
        void const* pinitSource,
        unsigned int createFrame,
        unsigned long addFlags,
        CharacterCreateInfo* pcharCreateOverride,
        InteractiveObject* origChar);
};

// src: PC_PDB_2019 0x14226b860
DisplayObjectBase* Sprite::AddDisplayObject(
    CharPosInfo const& pos,
    ASString const& name,
    Scaleform::ArrayLH<SwfEvent*, 260, Scaleform::ArrayDefaultPolicy> const* peventHandlers,
    void const* pinitSource,
    unsigned int createFrame,
    unsigned long addFlags,
    CharacterCreateInfo* pcharCreateOverride,
    InteractiveObject* origChar)
{
    unsigned char avmOffset = *(unsigned char const*)((char const*)this + 0x6d);
    if (avmOffset)
    {
        unsigned int* table = (unsigned int*)this;
        AvmDisplayObjBase* view = (AvmDisplayObjBase*)(table + avmOffset);
        AvmSpriteBase* target = view->GetTarget();
        return target->AddDisplayObject(pos, name, peventHandlers, pinitSource,
                                        createFrame, addFlags, pcharCreateOverride, origChar);
    }
    return 0;
}

}} // namespace Scaleform::GFx
}   // namespace ns_Scaleform_GFx_Sprite_AddDisplayObject

// @f4 0x14226b8d0  Scaleform/gfx/GFx_Sprite.cpp:994
namespace ns_Scaleform_GFx_Sprite_AdvanceFrame {
// src: PC_PDB_2019 0x14226b8d0
extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);
struct Sprite { char pad[8]; int counter; char pad2[0x20]; int f2c; char pad3[0x3a]; unsigned short f6a; char pad4[1]; unsigned char f6d; char pad5[0x4a]; unsigned char fb8; };
void Scaleform_GFx_Sprite_AdvanceFrame(Sprite* self, bool nextFrame, float framePos) {
    if ((self->fb8 & 0xc) != 0) return;
    if ((self->f6a & 0x1000) != 0) return;
    if (self->f2c < -1) return;
    unsigned char n = self->f6d;
    ++self->counter;
    if (n != 0) {
        void** obj = (void**)((uintptr_t)self + (uintptr_t)n*4);
        void** vt = (void**)obj[0];
        obj = (void**)((void*(*)(void**))vt[2])(obj);
        void** vt2 = (void**)obj[0];
        ((void(*)(void*, bool, float))vt2[0xc0/8])(obj, nextFrame, framePos);
    }
    Scaleform_RefCountNTSImpl_Release(self);
}
}   // namespace ns_Scaleform_GFx_Sprite_AdvanceFrame

// @f4 0x14226b950  Scaleform/gfx/GFx_Sprite.cpp:1317
namespace ns_Scaleform_GFx_Sprite_CheckAdvanceStatus {
// src: PC_PDB_2019 0x14226b950
namespace Scaleform { namespace GFx {

class AvmSpriteBase
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void va0();
    virtual void va8();
    virtual void vb0();
    virtual void vb8();
    virtual void vc0();
    virtual void vc8();
    virtual void vd0();
    virtual void vd8();
    virtual void ve0();
    virtual void ve8();
    virtual void vf0();
    virtual bool LocalVf8(); // slot 31
};

class AvmDisplayObjBase
{
public:
    virtual void v00();
    virtual void v08();
    virtual AvmSpriteBase* ToAvmSpriteBase(); // slot 2
};

class Sprite
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void va0();
    virtual void va8();
    virtual void vb0();
    virtual void vb8();
    virtual void vc0();
    virtual void vc8();
    virtual void vd0();
    virtual void vd8();
    virtual void ve0();
    virtual void ve8();
    virtual void vf0();
    virtual void vf8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual void v118();
    virtual void v120();
    virtual void v128();
    virtual void v130();
    virtual void v138();
    virtual void v140();
    virtual void v148();
    virtual void v150();
    virtual void v158();
    virtual void v160();
    virtual void v168();
    virtual void v170();
    virtual void v178();
    virtual void v180();
    virtual void v188();
    virtual void v190();
    virtual void v198();
    virtual void v1a0();
    virtual void v1a8();
    virtual void v1b0();
    virtual void v1b8();
    virtual void v1c0();
    virtual void v1c8();
    virtual void v1d0();
    virtual void v1d8();
    virtual void v1e0();
    virtual void v1e8();
    virtual void v1f0();
    virtual void v1f8();
    virtual void v200();
    virtual void v208();
    virtual void v210();
    virtual void v218();
    virtual void v220();
    virtual void v228();
    virtual void v230();
    virtual void v238();
    virtual void v240();
    virtual void v248();
    virtual void v250();
    virtual void v258();
    virtual void v260();
    virtual void v268();
    virtual void v270();
    virtual void v278();
    virtual void v280();
    virtual void v288();
    virtual void v290();
    virtual void v298();
    virtual void v2a0();
    virtual void v2a8();
    virtual void v2b0();
    virtual void v2b8();
    virtual void v2c0();
    virtual void v2c8();
    virtual void v2d0();
    virtual void v2d8();
    virtual void v2e0();
    virtual void v2e8();
    virtual void v2f0();
    virtual void v2f8();
    virtual void v300();
    virtual void v308();
    virtual void v310();
    virtual void v318();
    virtual void v320();
    virtual void v328();
    virtual void v330();
    virtual void v338();
    virtual void v340();
    virtual void v348();
    virtual void v350();
    virtual void v358();
    virtual void v360();
    virtual void v368();
    virtual void v370();
    virtual void v378();
    virtual void v380();
    virtual void v388();
    virtual void v390();
    virtual int GetPlayState() const; // slot 115 (+0x398)
    virtual int CheckAdvanceStatus(bool playingNow);

    char pad08[0x62];
    bool bPad6a : 6;
    bool bFlag6a : 1;       // +0x6a bit 6
    bool bPad6a2 : 1;
    char pad6b[2];
    unsigned char AvmObjOffset;      // +0x6d
    char pad6e[0x4a];
    unsigned char Flags;             // +0xb8

    bool IsAdvanceDisabled() const { return (Flags & 0xc) != 0; }
    bool CanAdvanceChar() const { return (bool)(bFlag6a ^ 1); }
    AvmDisplayObjBase* GetAvmObjImpl() const
    {
        return (AvmDisplayObjBase*)((unsigned int*)this + AvmObjOffset);
    }
};

int Sprite::CheckAdvanceStatus(bool playingNow)
{
    int rv = 0;
    bool advanceDisabled = IsAdvanceDisabled() || !CanAdvanceChar();
    if (!advanceDisabled && GetPlayState() == 0)
    {
        rv = !playingNow;
    }
    else if (playingNow)
    {
        if (advanceDisabled || !AvmObjOffset || !GetAvmObjImpl()->ToAvmSpriteBase()->LocalVf8())
            rv = -1;
    }
    else
    {
        if (!advanceDisabled && AvmObjOffset && GetAvmObjImpl()->ToAvmSpriteBase()->LocalVf8())
            rv = 1;
    }
    return rv;
}

} }
}   // namespace ns_Scaleform_GFx_Sprite_CheckAdvanceStatus

// @f4 0x14226ba30  Scaleform/gfx/GFx_Sprite.cpp:1290
namespace ns_Scaleform_GFx_Sprite_CloneInternalData {
namespace Scaleform { namespace GFx {
class InteractiveObject;
class AvmSpriteBase {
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
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void CloneInternalData(const InteractiveObject* src);
};
class AvmDisplayObjBase {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual AvmSpriteBase* ToAvmSpriteBase();
};
class InteractiveObject {
public:
    virtual void CloneInternalData(const InteractiveObject* src);
    bool HasAvmObject() const { return AvmObjOffset != 0; }
    AvmDisplayObjBase* GetAvmObjImpl() const { return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<uint32_t*>(const_cast<InteractiveObject*>(this)) + AvmObjOffset); }
    uint64_t unk08;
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
    uint32_t unk68;
    uint8_t unk6c;
    uint8_t AvmObjOffset;   // 6d
};
class Sprite : public InteractiveObject {
public:
    virtual void CloneInternalData(const InteractiveObject* src);
    AvmSpriteBase* GetAvmSprite() const { return GetAvmObjImpl()->ToAvmSpriteBase(); }
};
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x14226ba30
void Sprite::CloneInternalData(const InteractiveObject* src) {
    InteractiveObject::CloneInternalData(src);
    if (HasAvmObject())
        GetAvmSprite()->CloneInternalData(src);
}
}   // namespace ns_Scaleform_GFx_Sprite_CloneInternalData

// @f4 0x14226ba80  Scaleform/gfx/GFx_Sprite.cpp:1409
namespace ns_Scaleform_GFx_Sprite_CreateAndReplaceDisplayObject {
struct Object;
struct Sprite;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
};

struct Sprite
{
    uint8_t pad0[0x11c];
    int m11c; // +0x11c
};

struct Object3
{
    uint8_t pad0[0x30];
    int m30; // +0x30
};

void Scaleform_GFx_DisplayObjContainer_CreateAndReplaceDisplayObject(void*, void*, void*, Object*);

void Scaleform_GFx_Sprite_CreateAndReplaceDisplayObject(Sprite* apArg1, void* pos, void* name, Object* newChar)
{
    if (newChar != 0)
    {
        newChar->m0 = 0;
    }
    Scaleform_GFx_DisplayObjContainer_CreateAndReplaceDisplayObject(apArg1, pos, name, newChar);
    if (newChar != 0)
    {
        if (newChar->m0 != 0)
        {
            newChar->m0->m30 = apArg1->m11c;
        }
    }
}
}   // namespace ns_Scaleform_GFx_Sprite_CreateAndReplaceDisplayObject

// @f4 0x14226bad0  Scaleform/gfx/GFx_Sprite.cpp:1536
extern void Scaleform_GFx_Sprite_ExecuteFrameTags(uint64_t, uint64_t);

void Scaleform_GFx_Sprite_DefaultOnEventLoad(int64_t self)
{
  Scaleform_GFx_Sprite_ExecuteFrameTags((uint64_t)(self), (uint64_t)(0));
  *(uint16_t *)(self + 0x6a) = *(uint16_t *)(self + 0x6a) | 0x20;
  return;
}

// @f4 0x14226bb10  Scaleform/gfx/GFx_Sprite.cpp:1025
namespace ns_Scaleform_GFx_Sprite_ExecuteFrame0Events {
// src: PC_PDB_2019 0x14226bb10

namespace Scaleform {
namespace GFx {

// Interface for the sub-object reached via the indexed slot. Vtable slots:
//   +0x10 (slot 2)  -> v2
//   +0xc8 (slot 25) -> v25
//   +0xd8 (slot 27) -> v27
struct VObj
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual VObj* v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27(unsigned int arg) = 0;
};

class Sprite
{
    char pad0[0x6d - 8];  // account for the vptr emitted by the virtual method
public:
    unsigned char hitAreaIndex;   // +0x6d
private:
    char pad1[0x138 - 0x6e];
public:
    unsigned char flags;          // +0x138

    void ExecuteFrameTags(unsigned int frame);
    virtual void ExecuteFrame0Events();
};

void Sprite::ExecuteFrame0Events()
{
    unsigned char val = flags;
    if (!(val & 8))
    {
        flags = (val & 8) ? val : val | 8;

        if (hitAreaIndex)
        {
            VObj* obj = (VObj*)((char*)this + (size_t)hitAreaIndex * 4);
            obj->v2()->v27(0);
        }

        ExecuteFrameTags(0);

        if (hitAreaIndex)
        {
            VObj* obj = (VObj*)((char*)this + (size_t)hitAreaIndex * 4);
            obj->v2()->v25();
        }
    }
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Sprite_ExecuteFrame0Events

// @f4 0x14226bb90  Scaleform/gfx/GFx_Sprite.cpp:1052
namespace ns_Scaleform_GFx_Sprite_ExecuteFrameTags {
typedef uint64_t vfunc_t(...);

namespace Scaleform {
class RefCountNTSImpl;
namespace GFx {
class Sprite;
}
}
namespace Scaleform {
namespace GFx {
class Sprite {
public:
    void ExecuteFrameTags(unsigned int frame);
};
}
class RefCountNTSImpl {
public:
    void Release() const;
};
}

inline bool bit_11(uint32_t f) { return (f >> 11) & 1; }

// src: PC_PDB_2019 0x14226bb90
void Scaleform::GFx::Sprite::ExecuteFrameTags(unsigned int frame)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t SVar1;
    uint32_t v2;
    int64_t *v3;
    struct { int64_t f0; uint32_t f1; } playlist;

    if ((bit_11(*(uint16_t *)(self + 0x6a))) || (frame == 0)) {
        *(int *)(self + 8) = *(int *)(self + 8) + 1;
        v2 = (uint32_t)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x378)))(self));
        if (frame < v2) {
            (*(void (**)(int64_t *, int64_t *, uint32_t))(**(int64_t **)(self + 0x110) + 0x58))(*(int64_t **)(self + 0x110),&playlist.f0,frame);
            for (v2 = 0; v2 < playlist.f1; v2 = v2 + 1) {
                v3 = *(int64_t **)(playlist.f0 + (uint64_t)v2 * 8);
                (*(void (**)(int64_t *, uint8_t *, uint64_t))(*v3 + 0x10))(v3,self,4);
            }
            SVar1 = self[0x6d];
            if (SVar1 != (uint8_t)0x0) {
                v3 = (int64_t *)(*(uint64_t (**)(uint8_t *))(*(int64_t *)(self + (uint64_t)(uint8_t)SVar1 * 4) + 0x10))(self + (uint64_t)(uint8_t)SVar1 * 4);
                (*(void (**)(int64_t *, uint32_t))(*v3 + 0xd0))(v3,frame);
            }
        }
        ((Scaleform::RefCountNTSImpl *)(self))->Release();
    }
    return;
}
}   // namespace ns_Scaleform_GFx_Sprite_ExecuteFrameTags

// @f4 0x14226bc50  Scaleform/gfx/GFx_Sprite.cpp:1086
namespace ns_Scaleform_GFx_Sprite_ExecuteImportedInitActions {
typedef __int64 (*Callback)(__int64, __int64, int);
typedef unsigned char (*Callback2)(__int64);
typedef void (*Callback3)(__int64, __int64, int);
void Scaleform_GFx_GFxInitImportActions_ExecuteInContext(__int64, __int64, __int64, unsigned char);
__int64 Scaleform_GFx_MovieDataDef_LoadTaskData_GetInitActionListSize(__int64);

void Scaleform_GFx_Sprite_ExecuteImportedInitActions(__int64 value, __int64 psourceMovie)
{
    struct Locals {
        __int64 first;
        int second;
        int third;
    } actionsList;
    __int64 ptr2;
    __int64 value4;
    unsigned int value5;
    __int64 value6;
    unsigned int index2;
    __int64 ptr3;
    unsigned char flag;
    __int64 value7;
    __int64 ptr = *(__int64*)((char*)*(__int64*)(psourceMovie + 0x38) + 0x18);
    __int64 index = 0;
    __int64 initActionListSize = Scaleform_GFx_MovieDataDef_LoadTaskData_GetInitActionListSize(*(__int64*)(ptr + 0x40));
    __int64 value3 = (unsigned int)initActionListSize;
    if ((unsigned int)initActionListSize != 0) {
        do {
            ptr2 = *(__int64*)ptr;
            value4 = (__int64)&actionsList;
            value5 = (unsigned int)index;
            value6 = ptr;
            actionsList.first = 0;
            actionsList.second = (unsigned int)0;
            if ((unsigned char)((Callback)*(__int64*)(ptr2 + 0x60))(value6, value4, (int)value5) != 0) {
                index2 = 0;
                if ((unsigned int)actionsList.second > index2) {
                    do {
                        ptr3 = *(__int64*)((char*)(__int64)actionsList.first + (__int64)index2 * 8);
                        flag = ((Callback2)*(__int64*)((char*)*(__int64*)ptr3 + 0x28))(ptr3);
                        value7 = ptr3;
                        if (flag != 0) {
                            Scaleform_GFx_GFxInitImportActions_ExecuteInContext(value7, value, psourceMovie, 1);
                        } else {
                            ((Callback3)*(__int64*)((char*)*(__int64*)ptr3 + 0x10))(value7, value, 0);
                        }
                        ++index2;
                    } while (index2 < (unsigned int)actionsList.second);
                }
            }
            ++index;
        } while ((unsigned __int64)index < (unsigned __int64)value3);
    }
}
}   // namespace ns_Scaleform_GFx_Sprite_ExecuteImportedInitActions

// @f4 0x14226bd40  Scaleform/gfx/GFx_Sprite.cpp:191
namespace ns_Scaleform_GFx_Sprite_ForceShutdown {
typedef uint64_t (*Callback1R)(uint64_t);
typedef void (*Callback1V)(uint64_t);
extern void Scaleform_GFx_InteractiveObject_RemoveFromPlayList(uint64_t);
extern void Scaleform_GFx_DisplayObjContainer_ForceShutdown(void);

void Scaleform_GFx_Sprite_ForceShutdown(int64_t self)
{
  uint8_t value1;
  int64_t *value2;

  Scaleform_GFx_DisplayObjContainer_ForceShutdown();
  value1 = *(uint8_t *)(self + 0x6d);
  if (value1 != 0) {
    value2 = (int64_t *)
             ((Callback1R)(*(uint64_t *)(*(int64_t *)(self + (uint64_t)value1 * 4) + 0x10)))((uint64_t)(self + (uint64_t)value1 * 4));
    ((Callback1V)(*(uint64_t *)(*value2 + 0xe0)))((uint64_t)(value2));
  }
  Scaleform_GFx_InteractiveObject_RemoveFromPlayList((uint64_t)(self));
  return;
}
}   // namespace ns_Scaleform_GFx_Sprite_ForceShutdown

// @f4 0x14226bf60  Scaleform/gfx/GFx_Sprite.cpp:224
namespace ns_Scaleform_GFx_Sprite_GetBytesLoaded {
namespace Scaleform
{
namespace GFx
{

class MovieDefRootNode;

// Root-node lookup shared with the display object container.
void* Scaleform_GFx_DisplayObjContainer_FindRootNode(const void* self);

class Sprite
{
public:
    unsigned long GetBytesLoaded() const;
};

// src: PC_PDB_2019 0x14226bf60
unsigned long Sprite::GetBytesLoaded() const
{
    const MovieDefRootNode* proot = static_cast<const MovieDefRootNode*>(Scaleform_GFx_DisplayObjContainer_FindRootNode(this));
    if (proot)
        return *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(proot) + 0x2c);
    return 0;
}

}
}
}   // namespace ns_Scaleform_GFx_Sprite_GetBytesLoaded

// @f4 0x14226bf80  Scaleform/gfx/GFx_Sprite.h:189
namespace ns_Scaleform_GFx_Sprite_GetCharacterDef {
struct Sprite;

struct Sprite
{
    uint8_t pad0[0x110];
    void* m110; // +0x110
};


void* Scaleform_GFx_Sprite_GetCharacterDef(Sprite* apArg1)
{
    return apArg1->m110;
}
}   // namespace ns_Scaleform_GFx_Sprite_GetCharacterDef

// @f4 0x14226bf90  Scaleform/gfx/GFx_Sprite.h:284
// Scaleform_GFx_Sprite_GetCurrentFrame: virtual unsigned int Scaleform::GFx::Sprite::GetCurrentFrame() const
// src: PC_PDB_2019 0x14226bf90
struct SpriteStub {
    unsigned __int64 unk000;
    unsigned __int64 unk008;
    unsigned __int64 unk010;
    unsigned __int64 unk018;
    unsigned __int64 unk020;
    unsigned __int64 unk028;
    unsigned __int64 unk030;
    unsigned __int64 unk038;
    unsigned __int64 unk040;
    unsigned __int64 unk048;
    unsigned __int64 unk050;
    unsigned __int64 unk058;
    unsigned __int64 unk060;
    unsigned __int64 unk068;
    unsigned __int64 unk070;
    unsigned __int64 unk078;
    unsigned __int64 unk080;
    unsigned __int64 unk088;
    unsigned __int64 unk090;
    unsigned __int64 unk098;
    unsigned __int64 unk0a0;
    unsigned __int64 unk0a8;
    unsigned __int64 unk0b0;
    unsigned __int64 unk0b8;
    unsigned __int64 unk0c0;
    unsigned __int64 unk0c8;
    unsigned __int64 unk0d0;
    unsigned __int64 unk0d8;
    unsigned __int64 unk0e0;
    unsigned __int64 unk0e8;
    unsigned __int64 unk0f0;
    unsigned __int64 unk0f8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned int unk118;
    unsigned int CurrentFrame; // 0x11c
};

unsigned int Scaleform_GFx_Sprite_GetCurrentFrame(const SpriteStub* self)
{
    return self->CurrentFrame;
}

// @f4 0x14226bfa0  Scaleform/gfx/GFx_Sprite.cpp:1652
namespace ns_Scaleform_GFx_Sprite_GetDrawingContext {
namespace Scaleform {

class RefCountNTSImpl
{
public:
    void Release() const;
    char pad[8];
    int RefCount;       // 0x08
};

namespace Render {
class TreeNode;
class TreeContainer
{
public:
    bool Insert(uint64_t index, TreeNode* node);
};
}

namespace GFx {

class DrawingContext;

class MovieImpl
{
public:
    DrawingContext* CreateDrawingContext();
};

class DisplayObjectBase
{
protected:
    Render::TreeContainer* ConvertToTreeContainer();
};

class DisplayObject;

class DisplayObject : public DisplayObjectBase
{
public:
    void SetMask(DisplayObject* pmask);
};

class DrawingContext : public RefCountNTSImpl
{
public:
    char pad10[0x10];
    Render::TreeNode* pTreeContainer;   // 0x20
};

}
}

using namespace Scaleform;
using namespace Scaleform::GFx;

DisplayObject* Scaleform_GFx_DisplayObject_GetMask(DisplayObject* self);

struct Movie
{
    char pad[0x10];
    MovieImpl* impl;
};

class Sprite : public DisplayObject
{
public:
    DrawingContext* Scaleform_GFx_Sprite_GetDrawingContext();

    char pad00[0x20];
    Movie* movie;             // 0x20
    char pad28[0x120 - 0x28];
    DrawingContext* pDrawingAPI;        // 0x120
};

DrawingContext* Sprite::Scaleform_GFx_Sprite_GetDrawingContext()
{
    if (!pDrawingAPI)
    {
        DisplayObject* maskOwner = Scaleform_GFx_DisplayObject_GetMask(this);
        if (maskOwner)
        {
            ++((RefCountNTSImpl*)maskOwner)->RefCount;
            SetMask(0);
        }
        DrawingContext* ctx = movie->impl->CreateDrawingContext();
        if (pDrawingAPI)
            pDrawingAPI->Release();
        pDrawingAPI = ctx;
        Render::TreeContainer* tree = ConvertToTreeContainer();
        tree->Insert(0, pDrawingAPI->pTreeContainer);
        if (maskOwner)
        {
            SetMask(maskOwner);
            ((RefCountNTSImpl*)maskOwner)->Release();
        }
    }
    return pDrawingAPI;
}
}   // namespace ns_Scaleform_GFx_Sprite_GetDrawingContext

// @f4 0x14226c1b0  Scaleform/gfx/GFx_Sprite.cpp:1708
namespace ns_Scaleform_GFx_Sprite_GetHitArea {
namespace Scaleform { namespace GFx {

class MovieImpl;
class DisplayObject;

class CharacterHandle
{
public:
    DisplayObject* ResolveCharacter(MovieImpl* proot) const;
};

class MovieRoot
{
public:
    char unk00[0x10];
    MovieImpl* pMovieImpl;
};

class DisplayObject
{
public:
    virtual void v0();
    char unk08[0x18];
    MovieRoot* pASRoot;
    char unk28[0x42];
    unsigned short Flags;
    bool IsSprite() const { return (Flags >> 10) & 1; }
};

class Sprite : public DisplayObject
{
public:
    char unk70[0xb8];
    CharacterHandle* pHitAreaHandle;
    virtual Sprite* GetHitArea() const;
};

Sprite* Sprite::GetHitArea() const
{
    if (pHitAreaHandle)
    {
        MovieImpl* root = pASRoot->pMovieImpl;
        DisplayObject* ch = pHitAreaHandle->ResolveCharacter(root);
        if (ch)
            return ch->IsSprite() ? static_cast<Sprite*>(ch) : 0;
    }
    return 0;
}

}}
}   // namespace ns_Scaleform_GFx_Sprite_GetHitArea

// @f4 0x14226c200  Scaleform/gfx/GFx_Sprite.h:288
namespace ns_Scaleform_GFx_Sprite_GetHitAreaHolder {
struct Sprite;

struct Sprite
{
    uint8_t pad0[0x130];
    void* m130; // +0x130
};


void* Scaleform_GFx_Sprite_GetHitAreaHolder(Sprite* apArg1)
{
    return apArg1->m130;
}
}   // namespace ns_Scaleform_GFx_Sprite_GetHitAreaHolder

// @f4 0x14226c210  Scaleform/gfx/GFx_MovieDef.h:924
namespace ns_Scaleform_GFx_MovieDataDef_GetInitActionListSize {
struct MovieDataDef;

struct MovieDataDef
{
    uint8_t pad0[0x40];
    void* pData; // +0x40
    void GetInitActionListSize();
};

void Scaleform_GFx_MovieDataDef_LoadTaskData_GetInitActionListSize(void*);

void MovieDataDef::GetInitActionListSize()
{
    Scaleform_GFx_MovieDataDef_LoadTaskData_GetInitActionListSize(pData);
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetInitActionListSize

// @f4 0x14226c220  Scaleform/gfx/GFx_Sprite.h:298
namespace ns_Scaleform_GFx_Sprite_GetLabeledFrame {
struct Sprite;
struct TimelineDef;

struct Sprite
{
    uint8_t pad0[0x110];
    TimelineDef* m110; // +0x110
};

struct TimelineDef
{
    virtual void vf0();
    virtual void GetKey();
    virtual void GetResourceTypeCode();
    virtual void GetResourceReport();
    virtual void GetType();
    virtual void Display();
    virtual void DefPointTestLocal();
    virtual void GetBoundsLocal();
    virtual void GetRectBoundsLocal();
    virtual void GetVersion();
    virtual void GetFrameCount();
    virtual void GetPlaylist();
    virtual void GetInitActions();
    virtual void GetLabeledFrame();
};


void Scaleform_GFx_Sprite_GetLabeledFrame(Sprite* apArg1)
{
    apArg1->m110->GetLabeledFrame();
}
}   // namespace ns_Scaleform_GFx_Sprite_GetLabeledFrame

// @f4 0x14226c230  Scaleform/gfx/GFx_Sprite.cpp:1429
namespace ns_Scaleform_GFx_Sprite_GetLevel {
// src: PC_PDB_2019 0x14226c230

namespace Scaleform
{
namespace GFx
{
// The level lives on the level source behind the display container.
class LevelSource
{
public:
    virtual void reserved00();
    virtual void reserved01();
    virtual void reserved02();
    virtual void reserved03();
    virtual void reserved04();
    virtual void reserved05();
    virtual void reserved06();
    virtual void reserved07();
    virtual void reserved08();
    virtual void reserved09();
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual void reserved16();
    virtual void reserved17();
    virtual void reserved18();
    virtual void reserved19();
    virtual void reserved20();
    virtual void reserved21();
    virtual void reserved22();
    virtual void reserved23();
    virtual void reserved24();
    virtual void reserved25();
    virtual void reserved26();
    virtual void reserved27();
    virtual void reserved28();

    virtual int GetLevel();
};

class DisplayObjContainer
{
public:
    virtual void reserved0();
    virtual void reserved1();

    virtual LevelSource* GetLevelSource() const;
};

class Sprite
{
public:
    virtual void reserved0();
    virtual int GetLevel() const;

private:
    unsigned char m_state[0x65];
    unsigned char m_dispatchSlot;
};
}
}

int Scaleform::GFx::Sprite::GetLevel() const
{
    const DisplayObjContainer* container =
        (const DisplayObjContainer*)((const char*)this + 4 * (size_t)m_dispatchSlot);
    return container->GetLevelSource()->GetLevel();
}
}   // namespace ns_Scaleform_GFx_Sprite_GetLevel

// @f4 0x14226c260  Scaleform/gfx/GFx_Sprite.cpp:234
namespace ns_Scaleform_GFx_Sprite_GetLoadingFrame {
namespace Scaleform { namespace GFx {
class TimelineDef { public: virtual ~TimelineDef(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual unsigned GetLoadingFrame() const; };
struct MovieDefRootNode { uint8_t pad[0x28]; unsigned LoadingFrame; uint32_t pad2c; bool ImportFlag; };
class Sprite {
public:
    virtual unsigned GetLoadingFrame() const;
    uint64_t unk08;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    MovieDefRootNode* pRootNode;   // 108
    TimelineDef* pDef;             // 110
};
}}

// src: PC_PDB_2019 0x14226c260
unsigned Scaleform::GFx::Sprite::GetLoadingFrame() const {
    return (pRootNode && !pRootNode->ImportFlag) ? pRootNode->LoadingFrame : pDef->GetLoadingFrame();
}
}   // namespace ns_Scaleform_GFx_Sprite_GetLoadingFrame

// @f4 0x14226c290  Scaleform/gfx/GFx_Sprite.cpp:39
namespace ns_Scaleform_GFx_Sprite_GetMovieHeap {
struct Sprite;
struct ASMovieRootBase;
struct MovieImpl;

struct Sprite
{
    uint8_t pad0[0x20];
    ASMovieRootBase* m20; // +0x20
    void* GetMovieHeap();
};

struct ASMovieRootBase
{
    uint8_t pad0[0x10];
    MovieImpl* m10; // +0x10
};

struct MovieImpl
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};


void* Sprite::GetMovieHeap()
{
    return m20->m10->m40;
}
}   // namespace ns_Scaleform_GFx_Sprite_GetMovieHeap

// @f4 0x14226c2a0  Scaleform/kernel/sf_list.h:159
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List_GetNext_GFx_Sprite();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List_GetNext_GFx_Sprite()
{
    return form;
}

// @f4 0x14226c2b0  Scaleform/gfx/GFx_Sprite.h:304
namespace ns_Scaleform_GFx_Sprite_GetPlayState {
struct Sprite
{
    uint8_t unk00[0x6a];
    uint16_t flags;
    uint8_t unk6c[0x118 - 0x6c];
    uint32_t value;
};

uint32_t Scaleform_GFx_Sprite_GetPlayState(const Sprite* object)
{
    uint16_t flags = object->flags;
    if ((uint8_t)((flags >> 0xb) & 1))
        return object->value;
    return Scaleform::GFx::State_Stopped;
}
}   // namespace ns_Scaleform_GFx_Sprite_GetPlayState

// @f4 0x14226c2d0  Scaleform/gfx/GFx_Sprite.cpp:281
namespace ns_Scaleform_GFx_Sprite_GetRectBounds {
struct Sprite;

struct Sprite
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void Scaleform_GFx_DisplayList_GetRectBounds(void*, void*);

void* Scaleform_GFx_Sprite_GetRectBounds(Sprite* apArg1, void* apArg2)
{
    Scaleform_GFx_DisplayList_GetRectBounds(&apArg1->md8, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_Sprite_GetRectBounds

// @f4 0x14226c2f0  Scaleform/gfx/GFx_Sprite.cpp:1676
extern uint64_t Scaleform_GFx_InteractiveObject_GetRenderContainer(void);

uint64_t Scaleform_GFx_Sprite_GetRenderContainer(int64_t self)
{
  uint64_t value1;
  uint64_t *value2;

  value1 = Scaleform_GFx_InteractiveObject_GetRenderContainer();
  if (*(int64_t *)(self + 0x120) != 0) {
    value2 = (uint64_t *)
             (*(int64_t *)
               (*(int64_t *)((value1 & 0xfffffffffffff000) + 0x20) + 0x28 +
               ((int64_t)((value1 - (value1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) * 8
               ) + 0x90);
    if ((*(uint8_t *)value2 & 1) != 0) {
      value2 = (uint64_t *)((*value2 & 0xfffffffffffffffe) + 0x10);
    }
    value1 = value2[1];
  }
  return value1;
}

// @f4 0x14226c3f0  Scaleform/gfx/GFx_Sprite.cpp:312
namespace ns_Scaleform_GFx_Sprite_GetTextSnapshot {
namespace Scaleform {
namespace GFx {

class Resource
{
public:
    virtual ~Resource();
    virtual void r1();
    virtual unsigned GetResourceTypeCode() const;
};

class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual Resource* GetResource() const;
};

class StaticTextCharacter : public DisplayObjectBase {};

class StaticTextSnapshotData
{
public:
    void Add(StaticTextCharacter* pchar);
};

struct DisplayEntry
{
    DisplayObjectBase* pCharacter;
    void* pad;
};

class Sprite
{
public:
    char pad00[0xd8];
    DisplayEntry* DisplayEntries;       // 0xd8
    uint64_t DisplayCount;              // 0xe0
    void GetTextSnapshot(StaticTextSnapshotData* pdata) const;
};

// src: PC_PDB_2019 0x14226c3f0
void Sprite::GetTextSnapshot(StaticTextSnapshotData* pdata) const
{
    for (uint64_t i = 0, n = DisplayCount; i < n; i++)
    {
        DisplayObjectBase* ch = DisplayEntries[i].pCharacter;
        if (ch)
        {
            Resource* res = ch->GetResource();
            if (res && (res->GetResourceTypeCode() & 0xff00) == 0x8200)
                pdata->Add(static_cast<StaticTextCharacter*>(ch));
        }
    }
}

}
}
}   // namespace ns_Scaleform_GFx_Sprite_GetTextSnapshot

// @f4 0x14226c490  Scaleform/gfx/GFx_Sprite.cpp:356
namespace ns_Scaleform_GFx_Sprite_GetTopMostMouseEntity {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Sprite.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on ActsAsButton (GFx/GFx_InteractiveObject.h:471).
// src: PC_PDB_2019 0x14226c490
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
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
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
class   WeakPtrProxy;
class RefCountImplCore
{
protected:
    int    RefCount;
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy*   pWeakProxy;
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class String
{
};
}
namespace Scaleform { namespace GFx {
class EventId;
class InteractiveObject;
}}
namespace Scaleform { namespace GFx {
class   ASString;
}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
using Render::Matrix3F;
using Render::Matrix4F;
enum PlayState
{
    State_Playing,
    State_Stopped
};
enum FocusMovedType
{
    GFx_FocusMovedByMouse     = 1,
    GFx_FocusMovedByKeyboard  = 2,
    GFx_FocusMovedByAS        = 3
};
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
namespace GFx {
    class MovieImpl;
}
}
namespace Scaleform { namespace Render {
class FilterSet;
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid,
};
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
class CharacterDef : public Resource
{
public:
    enum CharacterDefType
    {
        Unknown,
        Shape,
        MovieData,
        Sprite,
        TextField,
        StaticText,
        Button,
        Video,
        Bitmap,
        EmptySprite
    };
};
class TimelineDef : public CharacterDef
{
};
class TimelineIODef : public TimelineDef
{
};
}}
namespace Scaleform {
namespace GFx {
struct  CharacterCreateInfo;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class ASSupport : public State
{
};
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace Render { namespace Text { class Allocator; } }
namespace GFx {
class DisplayObject;
class MovieDefRootNode;
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
protected:
    MovieImpl*          pMovieImpl;
    Ptr<ASSupport>      pASSupport;
    UByte               AVMVersion;
public:
    inline int GetAVMVersion() const           { return AVMVersion; }
    virtual Render::Text::Allocator* GetTextAllocator() = 0;
};
}}
namespace Scaleform {
namespace GFx {
using Render::FilterSet;
class FontManager;
class DrawingContext;
class Sprite;
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase() ;
    virtual class AvmInteractiveObjBase*    ToAvmInteractiveObjBase() =0;
    virtual class AvmSpriteBase*            ToAvmSpriteBase() =0;
    virtual class AvmButtonBase*            ToAvmButttonBase() =0;
    virtual class AvmTextFieldBase*         ToAvmTextFieldBase() =0;
    virtual class AvmDisplayObjContainerBase* ToAvmDispContainerBase() =0;
    virtual const char*                     GetAbsolutePath(String *ppath) const =0;
    virtual bool                            HasEventHandler(const EventId& id) const =0;
    virtual bool                            OnEvent(const EventId& id) =0;
    virtual void                            OnEventLoad()   =0;
    virtual void                            OnEventUnload() =0;
    virtual bool                            OnUnloading(bool mayRemove)   =0;
};
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
    typedef Render::BlendMode           BlendType;
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
protected:
    enum FlagMasks
    {
        Mask_Scale9GridExists   = 0x01,
        Mask_TopmostLevel       = 0x02,
        Mask_HitTestNegative    = 0x04,
        Mask_HitTestPositive    = 0x08,
        Mask_HitTest            = Mask_HitTestNegative | Mask_HitTestPositive,
        Mask_Unloaded           = 0x10,
        Mask_JustLoaded         = 0x20,
        Mask_MarkedForRemove    = 0x40,
        Mask_InteractiveObject  = 0x80,
        Mask_ScriptableObject   = 0x100,
        Mask_DisplayObjContainer= 0x200,
        Mask_Sprite             = 0x400,
        Mask_MovieClip          = 0x800,
        Mask_Unloading          = 0x1000,
        Mask_Loaded             = 0x2000,
        Mask_Visible            = 0x4000,
        Mask_IndirectTransform  = 0x8000
    };
public:
    bool                    HasAvmObject() const { return AvmObjOffset != 0; }
    const AvmDisplayObjBase* GetAvmObjImpl() const;
    InteractiveObject*      GetParent() const                   { return pParent; }
    virtual const Matrix&   GetMatrix() const;
    virtual void            SetMatrix(const Matrix& m);
    virtual const Matrix3F& GetMatrix3D() const;
    virtual void            SetMatrix3D(const Matrix3F& m);
    virtual bool            GetProjectionMatrix3D(Matrix4F *m, bool bInherit=false) const;
    virtual void            SetProjectionMatrix3D(const Matrix4F& m);
    virtual void            ClearProjectionMatrix3D();
    virtual bool            GetViewMatrix3D(Matrix3F *m, bool bInherit=false) const;
    virtual void            SetViewMatrix3D(const Matrix3F& m);
    virtual void            ClearViewMatrix3D();
    virtual void            UpdateViewAndPerspective();
    virtual void            UpdateTransform3D();
    virtual bool            Has3D() ;
	virtual BlendType       GetBlendMode() const;
	virtual void            SetBlendMode(BlendType blend);
    virtual float           GetRatio() const ;
    virtual void            SetRatio(float)  ;
    virtual void            SetX(Double x);
    virtual Double          GetX() const;
    virtual void            SetY(Double y);
    virtual Double          GetY() const;
    virtual void            SetZ(Double yz);
    virtual Double          GetZ() const;
    virtual void            SetXScale(Double xscale);
    virtual Double          GetXScale() const;
    virtual void            SetYScale(Double yscale);
    virtual Double          GetYScale() const;
    virtual void            SetZScale(Double zscale);
    virtual Double          GetZScale() const;
    virtual void            SetRotation(Double rotation);
    virtual Double          GetRotation() const;
    virtual void            SetXRotation(Double xrotation);
    virtual Double          GetXRotation() const;
    virtual void            SetYRotation(Double yrotation);
    virtual Double          GetYRotation() const;
    virtual void            SetFOV(Double fovdeg);
    virtual Double          GetFOV() const;
    virtual void            SetFocalLength(Double focalLength);
    virtual Double          GetFocalLength() const;
    virtual void            SetProjectionCenter(PointF projCenter);
    virtual PointF          GetProjectionCenter() const;
    virtual void            SetWidth(Double width);
    virtual Double          GetWidth() const;
    virtual void            SetHeight(Double height);
    virtual Double          GetHeight() const;
    virtual Double          GetMouseX() const ;
    virtual Double          GetMouseY() const ;
    virtual bool            GetAcceptAnimMoves() const          ;
    virtual bool            GetContinueAnimationFlag() const    ;
    virtual void            SetAcceptAnimMoves(bool accept)     ;
    virtual bool            GetCacheAsBitmap() const;
    virtual void            SetCacheAsBitmap(bool enable);
    virtual void            SetFilters(const FilterSet* filters);
    virtual const FilterSet*GetFilters() const;
    virtual void            SetVisible(bool visible)            ;
    virtual bool            GetVisible() const                  ;
    virtual void            ForceShutdown () ;
    virtual RectF           GetBounds(const Matrix &t) const     ;
    virtual bool            PointTestLocal(const Render::PointF &pt, UInt8 hitTestMask = 0) const;
    struct TopMostDescr
    {
        InteractiveObject*          pResult;
        Render::PointF              LocalPt;
        const InteractiveObject*    pIgnoreMC;
        const DisplayObject*        pHitArea;
        unsigned                    ControllerIdx;
        bool                        TestAll;
    };
    enum TopMostResult
    {
        TopMost_Found           = 1,
        TopMost_FoundNothing    = 2,
        TopMost_Continue        = 3
    };
    virtual TopMostResult       GetTopMostMouseEntity(const Render::PointF &pt, TopMostDescr* pdescr);
    virtual InteractiveObject* GetTopParent(bool ignoreLockRoot = false) const;
    virtual Render::TreeContainer* GetRenderContainer() ;
    virtual void            Restart()                               ;
    virtual void            AdvanceFrame(bool nextFrame, float framePos = 0.0f);
    virtual bool            OnEvent(const EventId& ) ;
    virtual void            OnEventLoad()               ;
    virtual bool            OnUnloading();
protected:
    virtual void            OnEventUnload();
public:
    virtual Log*            GetLog() const;
    virtual bool            IsVerboseAction() const;
    bool                        IsInteractiveObject() const
    {
        return (Flags & Mask_InteractiveObject) != 0;
    }
    virtual bool                IsUsedAsMask() const ;
    virtual UInt8 GetStateChangeFlags() const ;
    virtual CharacterDef::CharacterDefType GetType() const ;
    ASMovieRootBase*  GetASMovieRoot() const  { return pASRoot; }
protected:
    ASMovieRootBase*        pASRoot;
    ResourceId              Id;
    int                     Depth;
    unsigned                CreateFrame;
    union
    {
        InteractiveObject*  pParent;
        DisplayObjectBase*  pParentChar;
    };
    mutable float           LastHitTestX;
    mutable Ptr<Render::TreeNode> pRenNode;
    GeomDataType*           pGeomData;
    PerspectiveDataType*    pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    UInt16                  ClipDepth;
    mutable UInt16          Flags;
    UInt8                   BlendMode;
    UInt8                   AvmObjOffset;
};
class CharacterHandle : public NewOverrideBase<StatMV_MovieClip_Mem>
{
};
class DisplayObject : public DisplayObjectBase
{
protected:
    mutable Ptr<CharacterHandle>    pNameHandle;
    union
    {
        DisplayObject*              pMaskCharacter;
        DisplayObject*              pMaskOwner;
    };
    struct ScrollRectInfo : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    ScrollRectInfo*                 pScrollRect;
    UInt16                          Flags;
    virtual ASString        CreateNewInstanceName() const;
public:
    virtual DrawingContext* GetDrawingContext() ;
};
inline
const AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl() const
{
    return reinterpret_cast<const AvmDisplayObjBase*>(reinterpret_cast<const UInt32*>(this) + AvmObjOffset);
}
}}
namespace Scaleform { namespace GFx {
class CharPosInfo
{
};
}}
namespace Scaleform {
namespace GFx {
class SwfEvent;
class ExecuteTag
{
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
public:
    InteractiveObject*  pPlayNext;
    InteractiveObject*  pPlayPrev;
    union
    {
        InteractiveObject* pPlayNextOpt;
        InteractiveObject* pNextUnloaded;
    };
    InteractiveObject*  pPlayPrevOpt;
protected:
    Ptr<MovieDefImpl>               pDefImpl;
    UInt32      Flags;
    SInt16      TabIndex;
    UInt16      FocusGroupMask;
    UInt8       RollOverCnt;
    virtual Ptr<Render::TreeNode> CreateRenderNode(Render::Context& context) const;
public:
    virtual bool   IsFocusAllowed(MovieImpl* proot, unsigned controllerIdx) const;
    virtual bool   IsFocusAllowed(MovieImpl* proot, unsigned controllerIdx);
public:
    void                    (__cdecl *pDisplayCallback)(void*);
    void*                   DisplayCallbackUserPtr;
public:
    virtual MovieDefImpl*   GetResourceMovieDef() const;
    virtual bool            IsTabable() const;
    virtual bool            IsFocusRectEnabled() const;
    virtual bool            IsFocusEnabled(FocusMovedType = GFx_FocusMovedByKeyboard) const;
    enum FocusEventType
    {
        KillFocus,
        SetFocus
    };
    virtual void            OnFocus(FocusEventType event,
        InteractiveObject* oldOrNewFocusCh, unsigned controllerIdx, FocusMovedType fmt);
    virtual void            OnGettingKeyboardFocus(unsigned controllerIdx, FocusMovedType) ;
    virtual bool            OnLosingKeyboardFocus
        (InteractiveObject* newFocusCh, unsigned controllerIdx, FocusMovedType fmt = GFx_FocusMovedByKeyboard);
    virtual RectF           GetFocusRect() const;
    virtual void            CloneInternalData(const InteractiveObject* src);
    virtual void            SetPause(bool pause)    ;
    virtual bool            OnKeyEvent(const EventId& id, int* pkeyMask);
    virtual bool            OnCharEvent(UInt32 wcharCode, unsigned controllerIdx);
    virtual bool            OnMouseWheelEvent(int mwDelta);
    virtual void            PropagateMouseEvent(const EventId& id);
    virtual bool            OnMouseEvent(const EventId& id)     ;
    virtual void            PropagateKeyEvent(const EventId& id, int* pkeyMask);
    virtual void            SetDisplayCallback(void (__cdecl * callback)(void*), void* userPtr);
    virtual void            DoDisplayCallback();
    virtual int             CheckAdvanceStatus(bool playingNow) ;
    virtual void            PropagateNoAdvanceGlobalFlag() ;
    virtual void            PropagateNoAdvanceLocalFlag() ;
    virtual void            PropagateFocusGroupMask(unsigned mask);
    virtual unsigned        GetCurrentFrame() const;
    virtual bool            GetLabeledFrame(const char* plabel, unsigned* frameNumber, bool translateNumbers = 1);
    virtual const String*   GetFrameLabel(unsigned, unsigned* = 0) ;
    virtual void            GotoFrame(unsigned targetFrameNumber);
    virtual unsigned        GetLoadingFrame() const ;
    virtual void            ExecuteFrame0Events() ;
    virtual bool            HasLooped() const ;
    virtual void            SetPlayState(PlayState) ;
    virtual PlayState       GetPlayState() const    ;
    virtual unsigned        GetCursorType() const;
    virtual void SetStateChangeFlags(UInt8 flags);
    virtual void            RemoveDisplayObject(DisplayObjectBase*) ;
    inline bool ActsAsButton() const;
    const AvmInteractiveObjBase*    GetAvmIntObj() const;
};
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
public:
    virtual bool            ActsAsButton() const =0;
};
inline const AvmInteractiveObjBase* InteractiveObject::GetAvmIntObj() const
{
    return const_cast<const AvmInteractiveObjBase*>(
        const_cast<AvmDisplayObjBase*>(GetAvmObjImpl())->ToAvmInteractiveObjBase());
}
__forceinline
bool InteractiveObject::ActsAsButton() const
{
    if (HasAvmObject())
        return GetAvmIntObj()->ActsAsButton();
    return false;
}
}}
namespace Scaleform { namespace GFx {
class DisplayList : public NewOverrideBase<StatMV_MovieClip_Mem>
{
public:
    class DisplayEntry
    {
    };
private:
    ArrayLH<DisplayEntry>  DisplayObjectArray;
    struct  DepthToIndexContainer : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
	mutable DepthToIndexContainer *DepthToIndexMap;
    mutable DisplayObject*   pCachedChar;
    UInt16                   ModId;
};
}}
namespace Scaleform { namespace GFx {
class DisplayObjContainer : public InteractiveObject
{
protected:
    DisplayList         mDisplayList;
    MovieDefRootNode*   pRootNode;
public:
    virtual CharacterDef*   GetCharacterDef() const ;
    virtual void            PropagateScale9GridExists();
    virtual void            SetScale9Grid(const RectF& rect);
    virtual RectF           GetRectBounds(const Matrix &t) const;
    virtual FontManager*    GetFontManager() const;
    virtual DisplayObjectBase*  AddDisplayObject(
        const CharPosInfo &pos,
        const ASString& name,
        const ArrayLH<SwfEvent*, StatMD_Tags_Mem>* peventHandlers,
        const void *pinitSource,
        unsigned createFrame = unsigned(Scaleform::UInt32(0xffffffff)),
        UInt32 addFlags = 0,
        CharacterCreateInfo* pcharCreateOverride = 0,
        InteractiveObject* origChar = 0);
    virtual void        ExecuteImportedInitActions(MovieDef*) ;
    virtual Sprite*     GetHitArea() const ;
    virtual Sprite*     GetHitAreaHolder() const ;
    virtual TopMostResult GetTopMostMouseEntity(const Render::PointF &pt, TopMostDescr* pdescr);
};
}}
namespace Scaleform { namespace GFx {
class DrawingContext : public RefCountBaseNTS<DrawingContext, StatMV_MovieClip_Mem>, public ListNode<DrawingContext>
{
public:
    bool    DefPointTestLocal(const Render::PointF &pt, bool testShape = 0, const DisplayObjectBase *pinst = 0) const;
};
}}
namespace Scaleform { namespace GFx {
class Sprite : public DisplayObjContainer
{
    Ptr<TimelineDef>    pDef;
    PlayState           PlayStatePriv;
    Ptr<DrawingContext>     pDrawingAPI;
public:
    virtual TopMostResult       GetTopMostMouseEntity(const Render::PointF &pt, TopMostDescr* pdescr);
};
}}
namespace Scaleform { namespace GFx {
DisplayObject::TopMostResult Sprite::GetTopMostMouseEntity(
    const Render::PointF &pt, TopMostDescr* pdescr)
{
    TopMostResult tr = DisplayObjContainer::GetTopMostMouseEntity(pt, pdescr);
    if (tr == TopMost_Continue)
    {
        if (pDrawingAPI)
        {
            Sprite* phitAreaHolder = GetHitAreaHolder();
            if ((GetASMovieRoot()->GetAVMVersion() == 2 && pdescr->TestAll) ||
                ActsAsButton() || (phitAreaHolder && (pdescr->TestAll || phitAreaHolder->ActsAsButton())))
            {
                if (pDrawingAPI->DefPointTestLocal(pdescr->LocalPt, true, this))
                {
                    if (phitAreaHolder && (pdescr->TestAll || phitAreaHolder->ActsAsButton()))
                    {
                        pdescr->pResult = phitAreaHolder;
                        pdescr->pHitArea = this;
                        return TopMost_Found;
                    }
                    else
                    {
                        Sprite* phitArea = GetHitArea();
                        if (GetASMovieRoot()->GetAVMVersion() == 1)
                        {
                            if (phitArea)
                            {
                                InteractiveObject* parent = phitArea;
                                do {
                                    parent = parent->GetParent();
                                } while (parent && parent != this);
                                if (!parent)
                                {
                                    pdescr->pResult = 0;
                                    return TopMost_FoundNothing;
                                }
                                if (phitArea == pdescr->pHitArea)
                                {
                                    pdescr->pResult = this;
                                    return TopMost_Found;
                                }
                                else
                                {
                                    pdescr->pResult = 0;
                                    return TopMost_FoundNothing;
                                }
                            }
                            else
                            {
                                pdescr->pResult = this;
                                return TopMost_Found;
                            }
                        }
                        else
                        {
                            if (phitArea)
                            {
                                if (!pdescr->pResult || pdescr->pResult == this || !pdescr->pResult->IsInteractiveObject())
                                {
                                    if (phitArea == pdescr->pHitArea)
                                    {
                                        pdescr->pResult = this;
                                        return TopMost_Found;
                                    }
                                    else
                                    {
                                        pdescr->pResult = 0;
                                        return TopMost_FoundNothing;
                                    }
                                }
                            }
                            else
                            {
                                pdescr->pResult = this;
                                return TopMost_Found;
                            }
                        }
                    }
                }
            }
        }
    }
    return tr;
}
}}
}   // namespace ns_Scaleform_GFx_Sprite_GetTopMostMouseEntity

// @f4 0x14226c630  Scaleform/gfx/GFx_Sprite.cpp:201
namespace ns_Scaleform_GFx_Sprite_GetTopParent {
// virtual Scaleform::GFx::InteractiveObject* Scaleform::GFx::Sprite::GetTopParent(bool ignoreLockRoot) const
// src: PC_PDB_2019 0x14226c630
namespace Scaleform { namespace GFx {

class InteractiveObject;

class MovieImpl
{
public:
    char pad[0x50];
    InteractiveObject* pMainMovie;
};

class ASMovieRootBase
{
public:
    char pad[0x10];
    MovieImpl* pMovieImpl;
};

class InteractiveObject
{
public:
    virtual void V000();
    char pad[0x18];
    ASMovieRootBase* pASRoot;
    char pad2[0x10];
    InteractiveObject* pParent;
    char pad3[0x6a - 0x40];
    unsigned short Flags;

    bool IsTopLevel() const { return ((Flags >> 4) & 1) != 0; }
    virtual void V001(); virtual void V002(); virtual void V003(); virtual void V004(); virtual void V005(); virtual void V006();
    virtual void V007(); virtual void V008(); virtual void V009(); virtual void V010(); virtual void V011(); virtual void V012();
    virtual void V013(); virtual void V014(); virtual void V015(); virtual void V016(); virtual void V017(); virtual void V018();
    virtual void V019(); virtual void V020(); virtual void V021(); virtual void V022(); virtual void V023(); virtual void V024();
    virtual void V025(); virtual void V026(); virtual void V027(); virtual void V028(); virtual void V029(); virtual void V030();
    virtual void V031(); virtual void V032(); virtual void V033(); virtual void V034(); virtual void V035(); virtual void V036();
    virtual void V037(); virtual void V038(); virtual void V039(); virtual void V040(); virtual void V041(); virtual void V042();
    virtual void V043(); virtual void V044(); virtual void V045(); virtual void V046(); virtual void V047(); virtual void V048();
    virtual void V049(); virtual void V050(); virtual void V051(); virtual void V052(); virtual void V053(); virtual void V054();
    virtual void V055(); virtual void V056(); virtual void V057(); virtual void V058(); virtual void V059(); virtual void V060();
    virtual void V061(); virtual void V062(); virtual void V063(); virtual void V064(); virtual void V065(); virtual void V066();
    virtual void V067();
    virtual InteractiveObject* GetTopParent(bool ignoreLockRoot) const;
};

class Sprite : public InteractiveObject
{
public:
    char pad4[0x138 - 0x70];
    unsigned char SpriteFlags;

    bool IsLockRoot() const { return (SpriteFlags & 0x10) && (SpriteFlags & 0x20); }
    virtual InteractiveObject* GetTopParent(bool ignoreLockRoot) const;
};

// src: PC_PDB_2019 0x14226c630
InteractiveObject* Sprite::GetTopParent(bool ignoreLockRoot) const
{
    if (!pParent || (!ignoreLockRoot && IsLockRoot()))
        return (InteractiveObject*)this;
    if (IsTopLevel())
        return pASRoot->pMovieImpl->pMainMovie;
    return pParent->GetTopParent(ignoreLockRoot);
}

}}
}   // namespace ns_Scaleform_GFx_Sprite_GetTopParent

// @f4 0x14226c680  Scaleform/gfx/GFx_Sprite.h:204
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int Scaleform_GFx_Sprite_GetType()
{
    return 3;
}

// @f4 0x14226c940  Scaleform/gfx/GFx_Sprite.cpp:1262
namespace ns_Scaleform_GFx_Sprite_GotoLabeledFrame {
struct Sprite;
struct TimelineDef;

struct Sprite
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
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110(int);
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf7];
    TimelineDef* m110; // +0x110
    bool GotoLabeledFrame(void* apArg2, int apArg3);
};

struct TimelineDef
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
    virtual unsigned char vf13(void*, void*, int);
};

void Scaleform_GFx_LogBase_Scaleform_GFx_DisplayObjectBase_LogWarning(void*, const char*, void*);

bool Sprite::GotoLabeledFrame(void* label, int offset)
{
    unsigned int targetFrame;
    TimelineDef* value = m110;
    targetFrame = 0xffffffff;
    if ((value->vf13(label, &targetFrame, 0)) != 0)
    {
        vf110(targetFrame + offset);
        return true;
    }
    Scaleform_GFx_LogBase_Scaleform_GFx_DisplayObjectBase_LogWarning(&m18, "MovieImpl::GotoLabeledFrame('%s') unknown label", label);
    return false;
}
}   // namespace ns_Scaleform_GFx_Sprite_GotoLabeledFrame

// @f4 0x14226c9d0  Scaleform/gfx/GFx_Sprite.h:213
struct UnkObject {
    uint8_t unk00[0x138];
    uint8_t flags;
};

uint32_t Scaleform_GFx_Sprite_HasLooped(const UnkObject* obj)
{
    return (obj->flags >> 1) & 1;
}

// @f4 0x14226c9e0  Scaleform/gfx/GFx_Sprite.cpp:964
namespace ns_Scaleform_GFx_Sprite_IncrementFrameAndCheckForLoop {
namespace Scaleform { namespace GFx {

class TimelineDef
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
    virtual unsigned int GetFrameCount() const;
};

class DisplayObjectBase;

class DisplayList
{
public:
    void MarkAllEntriesForRemoval(DisplayObjectBase* pParent, unsigned int flags);
    char pad[0x38];
};

class Sprite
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual unsigned int GetLoopingFrame();
    virtual void v112();
    virtual void v113();
    virtual void OnEndOfTimeline(unsigned int val);
    void IncrementFrameAndCheckForLoop();

    char pad08[0xd0];
    DisplayList mDisplayList;       // 0xd8
    TimelineDef* pDef;              // 0x110
    int PlayStatePriv;              // 0x118
    unsigned int CurrentFrame;      // 0x11c
    char pad120[0x18];
    unsigned char Flags;            // 0x138
};

// src: PC_PDB_2019 0x14226c9e0
void Sprite::IncrementFrameAndCheckForLoop()
{
    ++CurrentFrame;
    unsigned int loopFrame = GetLoopingFrame();
    unsigned int frameCount = pDef->GetFrameCount();
    if (loopFrame < frameCount && CurrentFrame >= loopFrame)
    {
        CurrentFrame = loopFrame ? loopFrame - 1 : 0;
        return;
    }
    if (CurrentFrame >= frameCount)
    {
        Flags |= 2;
        CurrentFrame = 0;
        if (frameCount > 1)
            mDisplayList.MarkAllEntriesForRemoval((DisplayObjectBase*)this, 0);
        else
            OnEndOfTimeline(1);
    }
}

} }
}   // namespace ns_Scaleform_GFx_Sprite_IncrementFrameAndCheckForLoop

// @f4 0x14226cb00  Scaleform/gfx/GFx_Sprite.cpp:1726
namespace ns_Scaleform_GFx_Sprite_IsFocusEnabled {
struct AvmInteractiveObjBase {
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
    virtual bool unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual bool unka0(int action) = 0;
};

struct AvmDisplayObjBase {
    virtual void unk00() = 0;
    virtual AvmInteractiveObjBase* unk08() = 0;
    virtual AvmInteractiveObjBase* unk10() = 0;
};

struct Sprite {
    uint32_t slots[0x1b];
    uint8_t unk6c;
    uint8_t index6d;
    uint8_t unk6e[0xcb];
    uint8_t mode;
};

bool Scaleform_GFx_InteractiveObject_IsFocusEnabled(Sprite* state, int action);

bool Scaleform_GFx_Sprite_IsFocusEnabled(Sprite* state, int fmt)
{
    if (fmt == Scaleform::GFx::GFx_FocusMovedByMouse)
        return Scaleform_GFx_InteractiveObject_IsFocusEnabled(state, fmt);

    if (state->mode == 0)
    {
        uint8_t index = state->index6d;
        if (index != 0)
        {
            AvmDisplayObjBase* handler = reinterpret_cast<AvmDisplayObjBase*>(&state->slots[index]);
            AvmInteractiveObjBase* result = handler->unk10();
            return result->unka0(fmt);
        }
    }
    if (state->mode == 2)
    {
        uint8_t index = state->index6d;
        if (index != 0)
        {
            AvmDisplayObjBase* handler = reinterpret_cast<AvmDisplayObjBase*>(&state->slots[index]);
            AvmInteractiveObjBase* result = handler->unk08();
            return result->unk60();
        }
        return false;
    }
    return state->mode == 1;
}
}   // namespace ns_Scaleform_GFx_Sprite_IsFocusEnabled

// @f4 0x14226cbc0  Scaleform/gfx/GFx_PlayerImpl.h:1083
namespace ns_Scaleform_GFx_MovieImpl_IsKeyboardFocused {
namespace Scaleform {
namespace GFx {

class InteractiveObject;

class FocusGroupDescr
{
public:
    bool IsFocused(const InteractiveObject* ch) const;

    char pad00[0x50];
    bool bFlag50;                   // 0x50
    char pad51[0x60 - 0x51];
};

class MovieImpl
{
public:
    bool IsKeyboardFocused(const InteractiveObject* ch, unsigned int controllerIdx) const;

    char pad00[10576];
    FocusGroupDescr FocusGroups[16];            // 10576
    unsigned int FocusGroupsCnt_pad;            // 12112
    unsigned char FocusGroupIndexes[16];        // 12116
};

// src: PC_PDB_2019 0x14226cbc0
bool MovieImpl::IsKeyboardFocused(const InteractiveObject* ch, unsigned int controllerIdx) const
{
    if (FocusGroups[FocusGroupIndexes[controllerIdx]].IsFocused(ch)
        && FocusGroups[FocusGroupIndexes[controllerIdx]].bFlag50)
        return true;
    return false;
}
}
}
}   // namespace ns_Scaleform_GFx_MovieImpl_IsKeyboardFocused

// @f4 0x14226cc30  Scaleform/gfx/GFx_Sprite.cpp:1422
namespace ns_Scaleform_GFx_Sprite_IsLevelMovie {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
namespace GFx
{

struct DisplayObjectBase
{
    virtual void unknown000();
    virtual void unknown008();
    virtual const void* unknown010() const;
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
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual bool unknown0f0() const;
};

struct Sprite
{
    uint32_t unknown000[0x1b];
    uint8_t unknown06c;
    uint8_t unknown06d;
    uint8_t unknown06e[0xd2];
};

}
}

bool Scaleform_GFx_Sprite_IsLevelMovie(const Scaleform::GFx::Sprite* object)
{
    uint8_t index = object->unknown06d;
    if (index != 0)
    {
        uint64_t wideIndex = index;
        const uint32_t* slot = &object->unknown000[wideIndex];
        const Scaleform::GFx::DisplayObjectBase* child = (const Scaleform::GFx::DisplayObjectBase*)slot;
        const void* render = child->unknown010();
        const Scaleform::GFx::DisplayObjectBase* result = (const Scaleform::GFx::DisplayObjectBase*)render;
        return result->unknown0f0();
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_Sprite_IsLevelMovie

// @f4 0x14226ccd0  Scaleform/gfx/GFx_Log.h:245
namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_DisplayObjectBase_LogWarning {
namespace Scaleform
{
    class WeakProxy;

    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

        mutable int RefCount;
    };

    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    public:
        mutable WeakProxy* pWeakProxy;
    };

    class LogMessageId
    {
    public:
        LogMessageId(int id) : Id(id) {}
        LogMessageId(const LogMessageId& other) : Id(other.Id) {}

        int Id;
    };

    enum LogMessageType
    {
        Log_Warning = 0x21000
    };

    class Log
    {
    public:
        virtual ~Log();
        virtual void LogMessageVarg(LogMessageId messageId, const char* pfmt, va_list argList);
    };

    namespace GFx
    {
        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}

            // src: PC_PDB_2019 0x14226ccd0
            void LogWarning(const char* pfmt, ...) const
            {
                va_list argList;
                va_start(argList, pfmt);
                Log* plog = static_cast<const Derived*>(this)->GetLog();
                if (plog)
                    plog->LogMessageVarg(Log_Warning, pfmt, argList);
                va_end(argList);
            }
        };

        class DisplayObjectBase : public RefCountWeakSupportImpl, public LogBase<DisplayObjectBase>
        {
        public:
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual void VirtualSlot11();
            virtual void VirtualSlot12();
            virtual void VirtualSlot13();
            virtual void VirtualSlot14();
            virtual void VirtualSlot15();
            virtual void VirtualSlot16();
            virtual void VirtualSlot17();
            virtual void VirtualSlot18();
            virtual void VirtualSlot19();
            virtual void VirtualSlot20();
            virtual void VirtualSlot21();
            virtual void VirtualSlot22();
            virtual void VirtualSlot23();
            virtual void VirtualSlot24();
            virtual void VirtualSlot25();
            virtual void VirtualSlot26();
            virtual void VirtualSlot27();
            virtual void VirtualSlot28();
            virtual void VirtualSlot29();
            virtual void VirtualSlot30();
            virtual void VirtualSlot31();
            virtual void VirtualSlot32();
            virtual void VirtualSlot33();
            virtual void VirtualSlot34();
            virtual void VirtualSlot35();
            virtual void VirtualSlot36();
            virtual void VirtualSlot37();
            virtual void VirtualSlot38();
            virtual void VirtualSlot39();
            virtual void VirtualSlot40();
            virtual void VirtualSlot41();
            virtual void VirtualSlot42();
            virtual void VirtualSlot43();
            virtual void VirtualSlot44();
            virtual void VirtualSlot45();
            virtual void VirtualSlot46();
            virtual void VirtualSlot47();
            virtual void VirtualSlot48();
            virtual void VirtualSlot49();
            virtual void VirtualSlot50();
            virtual void VirtualSlot51();
            virtual void VirtualSlot52();
            virtual void VirtualSlot53();
            virtual void VirtualSlot54();
            virtual void VirtualSlot55();
            virtual void VirtualSlot56();
            virtual void VirtualSlot57();
            virtual void VirtualSlot58();
            virtual void VirtualSlot59();
            virtual void VirtualSlot60();
            virtual void VirtualSlot61();
            virtual void VirtualSlot62();
            virtual void VirtualSlot63();
            virtual void VirtualSlot64();
            virtual void VirtualSlot65();
            virtual void VirtualSlot66();
            virtual void VirtualSlot67();
            virtual void VirtualSlot68();
            virtual void VirtualSlot69();
            virtual void VirtualSlot70();
            virtual void VirtualSlot71();
            virtual void VirtualSlot72();
            virtual void VirtualSlot73();
            virtual void VirtualSlot74();
            virtual void VirtualSlot75();
            virtual Log* GetLog() const;
        };

        template void LogBase<DisplayObjectBase>::LogWarning(const char* pfmt, ...) const;
    }
}
}   // namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_DisplayObjectBase_LogWarning

// @f4 0x14226cd30  Scaleform/gfx/GFx_Sprite.cpp:1306
namespace ns_Scaleform_GFx_Sprite_MustBeInPlaylist {
struct Sprite
{
    uint8_t unk00[0x6d];
    uint8_t index;
    bool MustBeInPlaylist();
};

struct AvmDisplayObjBase
{
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
};

struct AvmSpriteBase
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
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual bool unkf8();
};

bool Sprite::MustBeInPlaylist()
{
    uint8_t index = this->index;
    if (index != 0)
    {
        AvmDisplayObjBase* base = (AvmDisplayObjBase*)((uint32_t*)this + (uint32_t)index);
        AvmSpriteBase* result = (AvmSpriteBase*)base->unk10();
        return result->unkf8();
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_Sprite_MustBeInPlaylist

// @f4 0x14226cd70  Scaleform/gfx/GFx_Sprite.cpp:1434
namespace ns_Scaleform_GFx_Sprite_OnEvent {
namespace Scaleform { namespace GFx {
struct EventId;
class AvmSpriteBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual bool OnEvent(const EventId& id);   // 40
};
class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
    virtual void v1();
    virtual AvmSpriteBase* ToAvmSpriteBase();   // 10
};
class DisplayObjectBase {
public:
    virtual ~DisplayObjectBase();
    bool HasAvmObject() const { return AvmObjOffset != 0; }
    AvmDisplayObjBase* GetAvmObjImpl() const { return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<size_t>(this) + static_cast<size_t>(AvmObjOffset) * 4); }
    uint64_t unk08;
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
    uint32_t unk68;
    uint8_t unk6c;
    uint8_t AvmObjOffset;   // 6d
};
class Sprite : public DisplayObjectBase {
public:
    virtual bool OnEvent(const EventId& id);
    AvmSpriteBase* GetAvmSprite() const { return GetAvmObjImpl()->ToAvmSpriteBase(); }
};
}}

// src: PC_PDB_2019 0x14226cd70
bool Scaleform::GFx::Sprite::OnEvent(const EventId& id) {
    if (HasAvmObject())
        return GetAvmSprite()->OnEvent(id);
    return false;
}
}   // namespace ns_Scaleform_GFx_Sprite_OnEvent

// @f4 0x14226cdb0  Scaleform/gfx/GFx_Sprite.cpp:1552
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_Sprite_OnEventIntervalTimer() {
}

// @f4 0x14226cdc0  Scaleform/gfx/GFx_Sprite.cpp:1559
namespace ns_Scaleform_GFx_Sprite_OnEventLoadProgress {
namespace Scaleform {
namespace GFx {
class EventId {
public:
    enum Type { Event_LoadProgress = 0x1000002 };

    explicit EventId(Type type)
        : id(type), wcharCode(0), keyCode(0), asciiCode(0), mouseAndKeyState(NoMouse << 8) {}

private:
    enum { NoMouse = 0xff };
    Type id;
    uint32_t wcharCode;
    uint32_t keyCode;
    uint8_t asciiCode;
    uint32_t mouseAndKeyState;
};

class AvmSpriteBase;
class AvmInteractiveObjBase;

struct AvmSpriteVTable {
    void (*precedingSlots[8])();
    bool (*onEvent)(AvmSpriteBase* sprite, const EventId& event);
};

class AvmSpriteBase {
public:
    bool OnEvent(const EventId& event) {
        return vtable->onEvent(this, event);
    }

private:
    const AvmSpriteVTable* vtable;
};

class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
    virtual AvmSpriteBase* ToAvmSpriteBase();
};

class Sprite {
public:
    virtual void OnEventLoadProgress();

private:
    unsigned char displayObjectState[0x6d - sizeof(void*)];
    unsigned char avmObjectOffsetInWords;
};

// src: PC_PDB_2019 0x14226cdc0
void Sprite::OnEventLoadProgress() {
    if (avmObjectOffsetInWords) {
        EventId event(EventId::Event_LoadProgress);
        AvmDisplayObjBase* avm = reinterpret_cast<AvmDisplayObjBase*>(
            reinterpret_cast<unsigned char*>(this) + sizeof(uint32_t) * avmObjectOffsetInWords);
        avm->ToAvmSpriteBase()->OnEvent(event);
    }
}
}
}
}   // namespace ns_Scaleform_GFx_Sprite_OnEventLoadProgress

// @f4 0x14226ce10  Scaleform/gfx/GFx_Sprite.cpp:1463
namespace ns_Scaleform_GFx_Sprite_OnEventUnload {
namespace Scaleform {
class MemoryHeap {
    struct VTable {
        void* beforeFree[12];
        void (*Free)(MemoryHeap*, void*);
    };
    const VTable* methods;

public:
    void Free(void* allocation) { methods->Free(this, allocation); }
};
}
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace GFx {
class CharacterHandle {
    int RefCount;

public:
    ~CharacterHandle();
    static void operator delete(void* allocation) { Scaleform_Memory_pGlobalHeap->Free(allocation); }
    void Release()
    {
        --RefCount;
        if (RefCount <= 0)
            delete this;
    }
};

class CharacterHandlePtr {
    CharacterHandle* pHandle;

public:
    operator bool() const { return pHandle != nullptr; }
    void Clear()
    {
        if (pHandle)
            pHandle->Release();
        pHandle = nullptr;
    }
};

class Sprite;
class AvmSpriteBase {
    struct VTable {
        void* beforeSetHitAreaNotify[32];
        void (*SetHitAreaNotify)(AvmSpriteBase*, Sprite*);
    };
    const VTable* methods;

public:
    void SetHitAreaNotify(Sprite* hitArea) { methods->SetHitAreaNotify(this, hitArea); }
};

class AvmDisplayObjBase {
    struct VTable {
        void* beforeToAvmSpriteBase[2];
        AvmSpriteBase* (*ToAvmSpriteBase)(AvmDisplayObjBase*);
    };
    const VTable* methods;

public:
    AvmSpriteBase* ToAvmSpriteBase() { return methods->ToAvmSpriteBase(this); }
};

class DisplayObjectBase {
protected:
    enum { Flag_Unloaded = 0x1000 };
    unsigned char characterState[0x62];
    unsigned short Flags;
    unsigned char depthState;
    unsigned char AvmObjOffset;

    AvmDisplayObjBase* GetAvmObj()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<char*>(this) + static_cast<size_t>(AvmObjOffset) * 4);
    }

public:
    virtual void OnEventUnload();
};

class InteractiveObject : public DisplayObjectBase {
public:
    virtual void OnEventUnload();
};

class DisplayList {
    unsigned char listState[0x50];

public:
    void Clear(DisplayObjectBase* owner);
};

class DisplayObjContainer : public InteractiveObject {
    unsigned char interactiveState[0x68];

protected:
    DisplayList mDisplayList;
};

class Sprite : public DisplayObjContainer {
    CharacterHandlePtr pHitAreaHandle;
    Sprite* pHitAreaHolder;

public:
    virtual void OnEventUnload();
    Sprite* GetHitArea() const
    {
        struct VTable {
            void* beforeGetHitArea[120];
            Sprite* (*GetHitArea)(const Sprite*);
        };
        const VTable* const* methods = reinterpret_cast<const VTable* const*>(this);
        return (*methods)->GetHitArea(this);
    }
};

// src: PC_PDB_2019 0x14226ce10
void Sprite::OnEventUnload()
{
    Flags |= Flag_Unloaded;
    if (pHitAreaHandle) {
        Sprite* hitArea = GetHitArea();
        if (hitArea)
            hitArea->pHitAreaHolder = nullptr;
        pHitAreaHandle.Clear();
        if (AvmObjOffset)
            GetAvmObj()->ToAvmSpriteBase()->SetHitAreaNotify(nullptr);
    }
    mDisplayList.Clear(this);
    InteractiveObject::OnEventUnload();
}
}}
}   // namespace ns_Scaleform_GFx_Sprite_OnEventUnload

// @f4 0x14226ced0  Scaleform/gfx/GFx_Sprite.cpp:1544
namespace ns_Scaleform_GFx_Sprite_OnEventXmlsocketOnxml {
namespace Scaleform {
namespace GFx {

struct EventId {
    uint32_t Id;
    uint32_t WcharCode;
    uint32_t KeyCode;
    uint8_t AsciiCode;
    uint8_t pad0D;
    uint16_t pad0E;
    uint32_t SpecialKeysState;

    EventId(uint32_t id)
        : Id(id)
        , WcharCode(0)
        , KeyCode(0)
        , AsciiCode(0)
        , SpecialKeysState(0xff00) {}
};

class AvmSpriteBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual bool OnEvent(const EventId& id);
};

class AvmDisplayObjBase {
public:
    virtual void v0();
    virtual void v1();
    virtual AvmSpriteBase* ToAvmSprite();
};

class Sprite {
public:
    virtual void OnEventXmlsocketOnxml();

    bool OnEvent(const EventId& id) {
        if (AvmObjOffset != 0) {
            AvmDisplayObjBase* pAvm = reinterpret_cast<AvmDisplayObjBase*>(
                this + static_cast<size_t>(AvmObjOffset) * 4);
            return pAvm->ToAvmSprite()->OnEvent(id);
        }
        return false;
    }

    uint64_t unk08[12];
    uint32_t unk68;
    uint8_t unk6C;
    uint8_t AvmObjOffset;
};

// src: PC_PDB_2019 0x14226ced0
void Sprite::OnEventXmlsocketOnxml() {
    if (AvmObjOffset != 0) {
        EventId ev(0x01000007);
        AvmDisplayObjBase* pAvm = reinterpret_cast<AvmDisplayObjBase*>(
            reinterpret_cast<char*>(this) + static_cast<size_t>(AvmObjOffset) * 4);
        pAvm->ToAvmSprite()->OnEvent(ev);
    }
}

}
}
}   // namespace ns_Scaleform_GFx_Sprite_OnEventXmlsocketOnxml

// @f4 0x14226cf20  Scaleform/gfx/GFx_Sprite.cpp:1588
namespace ns_Scaleform_GFx_Sprite_OnGettingKeyboardFocus {
// src: PC_PDB_2019 0x14226cf20
namespace Scaleform { namespace GFx {

enum FocusMovedType { GFx_FocusMovedByMouse = 1, GFx_FocusMovedByKeyboard = 2 };

class EventId
{
public:
    enum IdCode { Event_SetFocus = 0x2000 };
    unsigned int Id;
    unsigned int WcharCode;
    unsigned int KeyCode;
    unsigned char AsciiCode;
    char pad0d[3];
    unsigned char KeysState;
    unsigned char ControllerIndex;
    unsigned short RollOverCnt;
    EventId(unsigned int id) : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0), KeysState(0), ControllerIndex(0), RollOverCnt(0) {}
};

class AvmInteractiveObjBase
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual bool IsTabable() const; // slot 12 (+0x60)
};

class AvmDisplayObjBase
{
public:
    virtual void V0();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase(); // slot 1 (+0x08)
};

struct MovieImpl
{
    char pad[0x2f80];
    unsigned int Flags; // +0x2f80
    int GetFocusRectMode() const
    {
        unsigned int v = (Flags >> 28) & 3;
        return (v == 3) ? -1 : (int)v;
    }
};

struct ASMovieRoot
{
    char pad[0x10];
    MovieImpl* pMovieImpl;
};

class Sprite
{
public:
    char pad08[0x18];
    ASMovieRoot* pASRoot;   // +0x20
    char pad28[0x45];
    unsigned char AvmObjOffset;       // +0x6d

    bool HasAvmObject() const { return AvmObjOffset != 0; }
    AvmDisplayObjBase* GetAvmObjImpl() { return (AvmDisplayObjBase*)((char*)this + (unsigned __int64)AvmObjOffset * 4); }
    void OnEvent(const EventId& id);
    void CallOnEvent(const EventId& id);
    virtual void OnGettingKeyboardFocus(unsigned int controllerIdx, FocusMovedType fmt);
};

struct SpriteVTable
{
    void* slots[100];
    bool (*OnEvent)(Sprite* self, const EventId& id); // +0x320
};

void Sprite::OnGettingKeyboardFocus(unsigned int controllerIdx, FocusMovedType fmt)
{
    if (fmt == GFx_FocusMovedByKeyboard)
    {
        if (HasAvmObject() && GetAvmObjImpl()->ToAvmInteractiveObjBase()->IsTabable())
        {
            if (pASRoot->pMovieImpl->GetFocusRectMode() != 1)
            {
                EventId ev(EventId::Event_SetFocus);
                ev.ControllerIndex = (unsigned char)controllerIdx;
                (*(SpriteVTable**)this)->OnEvent(this, ev);
            }
        }
    }
}

} }
}   // namespace ns_Scaleform_GFx_Sprite_OnGettingKeyboardFocus

// @f4 0x14226cfc0  Scaleform/gfx/GFx_Sprite.cpp:240
namespace ns_Scaleform_GFx_Sprite_OnIntervalTimer {
namespace Scaleform
{
namespace GFx
{

class Sprite
{
public:
    virtual void OnIntervalTimer(void* timer);
};

// src: PC_PDB_2019 0x14226cfc0
void Sprite::OnIntervalTimer(void* timer)
{
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Sprite_OnIntervalTimer

// @f4 0x14226cfd0  Scaleform/gfx/GFx_Sprite.cpp:1493
namespace ns_Scaleform_GFx_Sprite_OnKeyEvent {
// src: PC_PDB_2019 0x14226cfd0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, constructor)
    class KeyModifiers
    {
    public:
        KeyModifiers() : States(0) {}

        unsigned char States;
    };

    namespace GFx
    {
        class MovieImpl;
        class InteractiveObject;

        // src: PDB 1.10.155 (enum values)
        namespace Key
        {
            enum Code
            {
                Return = 13,
                Space = 0x20
            };
        }

        // src: PDB 1.10.155 (header helpers G_Get3WayFlag, G_Is3WayFlagTrue)
        template <unsigned int N>
        int G_Get3WayFlag(unsigned int value)
        {
            unsigned int v = (value >> N) & 3;
            return (v == 3) ? -1 : int(v);
        }

        template <unsigned int N>
        bool G_Is3WayFlagTrue(unsigned int value)
        {
            return G_Get3WayFlag<N>(value) == 1;
        }

        // src: PDB 1.10.155 (members, IdCode, constructor, ConvertToButtonKeyCode)
        class EventId
        {
        public:
            enum IdCode
            {
                Event_KeyDown = 0x40,
                Event_Press = 0x400,
                Event_Release = 0x800,
                Event_KeyPress = 0x20000
            };

            EventId(unsigned long id, unsigned long c, unsigned char ascii, unsigned long wcharCode = 0,
                    unsigned char keyboardIndex = 0)
                : Id(id), WcharCode(wcharCode), KeyCode(c), AsciiCode(ascii), RollOverCnt(0), MouseWheelDelta(0)
            {
                KeyboardIndex = keyboardIndex;
            }

            int ConvertToButtonKeyCode() const;

            unsigned long Id;
            unsigned long WcharCode;
            unsigned long KeyCode;
            union
            {
                unsigned char AsciiCode;
                uint8_t unknown00c[0x4];
            };
            unsigned char RollOverCnt;
            union
            {
                char KeyboardIndex;
                uint8_t unknown011[0x1];
            };
            KeyModifiers KeysState;
            char MouseWheelDelta;
        };

        // src: PDB 1.10.155 (members, IsKeyboardFocused, IsAlwaysEnableKeyboardPress)
        class MovieImpl
        {
        public:
            bool IsKeyboardFocused(const InteractiveObject* ch, unsigned int controllerIdx) const;

            bool IsAlwaysEnableKeyboardPress() const { return G_Is3WayFlagTrue<26>(Flags); }

            uint8_t unknown0000[0x2f80];
            unsigned long Flags;
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        class AvmSpriteBase;

        // src: PDB 1.10.155 (slots)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual void unknown008();
            virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual bool OnEvent(const EventId& id) = 0;
        };

        class AvmInteractiveObjBase : public AvmDisplayObjBase
        {
        };

        class AvmDisplayObjContainerBase : public AvmInteractiveObjBase
        {
        };

        class AvmSpriteBase : public AvmDisplayObjContainerBase
        {
        };

        // src: PDB 1.10.155 (slots, members, HasAvmObject, GetAvmObjImpl, GetMovieImpl)
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknownVirtual028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();

            bool HasAvmObject() const { return AvmObjOffset != 0; }

            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
            }

            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

            uint8_t unknown008[0x18];
            ASMovieRootBase* pASRoot;
            uint8_t unknown028[0x45];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (slots)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
        };

        // src: PDB 1.10.155 (slots, KeyMask)
        class InteractiveObject : public DisplayObject
        {
        public:
            enum KeyMask
            {
                KeyMask_KeyPress = 0x10000
            };

            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual bool IsFocusRectEnabled() const;
            virtual void unknown2c8();
            virtual void unknown2d0();
            virtual void unknown2d8();
            virtual void unknown2e0();
            virtual void unknown2e8();
            virtual void unknown2f0();
            virtual void unknown2f8();
            virtual bool OnKeyEvent(const EventId& id, int* pkeyMask);
        };

        class DisplayObjContainer : public InteractiveObject
        {
        };

        // src: PDB 1.10.155 (OnKeyEvent, GetAvmSprite)
        class Sprite : public DisplayObjContainer
        {
        public:
            virtual bool OnKeyEvent(const EventId& id, int* pkeyMask);

            AvmSpriteBase* GetAvmSprite() { return GetAvmObjImpl()->ToAvmSpriteBase(); }
        };

        bool Sprite::OnKeyEvent(const EventId& id, int* pkeyMask)
        {
            if (!HasAvmObject())
            {
                return false;
            }

            bool handled = false;
            if (id.Id == EventId::Event_KeyDown)
            {
                handled = GetAvmSprite()->OnEvent(id);

                // a key press that was already handled is not handled again
                if (!(*pkeyMask & InteractiveObject::KeyMask_KeyPress))
                {
                    int keyCode = id.ConvertToButtonKeyCode();
                    if (keyCode && (handled = GetAvmSprite()->OnEvent(EventId(EventId::Event_KeyPress, short(keyCode), 0))) != 0)
                    {
                        *pkeyMask |= InteractiveObject::KeyMask_KeyPress;
                    }
                }

                MovieImpl* movie = GetMovieImpl();
                if (movie->IsKeyboardFocused(this, id.KeyboardIndex) &&
                    (id.KeyCode == Key::Return || id.KeyCode == Key::Space))
                {
                    if (IsFocusRectEnabled() || movie->IsAlwaysEnableKeyboardPress())
                    {
                        // a focused sprite takes Enter and Space as a press and a release
                        EventId e(id);
                        e.Id = EventId::Event_Press;
                        GetAvmSprite()->OnEvent(e);
                        e.Id = EventId::Event_Release;
                        GetAvmSprite()->OnEvent(e);
                    }
                }
                return handled;
            }
            else
            {
                return GetAvmSprite()->OnEvent(id);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_Sprite_OnKeyEvent

// @f4 0x14226d1a0  Scaleform/gfx/GFx_Sprite.cpp:1596
namespace ns_Scaleform_GFx_Sprite_OnLosingKeyboardFocus {
namespace Scaleform {
namespace GFx {

enum FocusMovedType { FMT_Unknown = 0, FMT_Keyboard = 1, FMT_Mouse = 2 };
class InteractiveObject;

class Sprite {
public:
    uint8_t unk00[0x18];
    void* pDef;
    uint8_t unk28[0x45];
    uint8_t FocusFlag;
    virtual bool OnLosingKeyboardFocus(InteractiveObject* __formal, unsigned int controllerIdx, FocusMovedType fmt);
};

}
}

struct FocusController140226d1a0 {
    uint8_t unk00[0x2f54];
    uint8_t table[0x2c];
    uint32_t flags;
};

struct FocusEvent140226d1a0 {
    uint64_t value;
    uint32_t f08;
    uint8_t f0c;
    uint8_t pad0d;
    uint8_t pad0e;
    uint8_t pad0f;
    uint8_t f10;
    uint8_t f11;
    uint16_t f12;
    uint8_t f14[0xc];
};

// src: PC_PDB_2019 0x14226d1a0
bool Scaleform::GFx::Sprite::OnLosingKeyboardFocus(Scaleform::GFx::InteractiveObject* __formal,
    unsigned int controllerIdx, Scaleform::GFx::FocusMovedType fmt)
{
    if (fmt != Scaleform::GFx::FMT_Mouse)
        return true;
    if (!FocusFlag)
        return true;

    void* focusObj = (uint8_t*)this + (unsigned __int64)FocusFlag * 4;
    void* focusNode = ((void* (*)(void*))((void**)*(void**)focusObj)[1])(focusObj);
    if (!((bool (*)(void*))((void**)*(void**)focusNode)[12])(focusNode))
        return true;

    FocusController140226d1a0* controller = *(FocusController140226d1a0**)((uint8_t*)pDef + 0x10);
    uint64_t index = (uint64_t)controller->table[controllerIdx] + 0x6f;
    uint64_t tableIndex = (index + index * 2) * 32;
    if (!*(uint8_t*)((uint8_t*)controller + tableIndex))
        return true;

    unsigned int state = (controller->flags >> 28) & 3;
    state = (state == 3) ? 0xffffffffu : state;
    if (state == 1)
        return true;

    FocusEvent140226d1a0 event;
    event.f08 = 0;
    event.f0c = 0;
    event.f10 = 0;
    event.f12 = 0;
    event.value = 0x4000;
    event.f11 = (uint8_t)controllerIdx;
    ((void (__fastcall*)(void*, void*))(*(void***)this)[100])(this, &event);
    return true;
}
}   // namespace ns_Scaleform_GFx_Sprite_OnLosingKeyboardFocus

// @f4 0x14226d260  Scaleform/gfx/GFx_Sprite.cpp:1442
namespace ns_Scaleform_GFx_Sprite_OnMouseEvent {
// src: PC_PDB_2019 0x14226d260
namespace Scaleform
{
namespace GFx
{

class String;

class EventId
{
public:
    unsigned long Id;
    unsigned long WcharCode;
    unsigned long KeyCode;
    unsigned char AsciiCode;
    unsigned int  TouchID;
    unsigned char RollOverCnt;
    char          MouseIndex;
    char          KeysState;
    char          MouseWheelDelta;
};

class InteractiveObject;

// VM-specific part of a display object, reached through DisplayObjectBase::AvmObjOffset.
class AvmInteractiveObjBase;
class AvmSpriteBase;
class AvmButtonBase;
class AvmTextFieldBase;
class AvmDisplayObjContainerBase;

class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase() { }
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() { return 0; }
    virtual AvmSpriteBase* ToAvmSpriteBase() { return 0; }
    virtual AvmButtonBase* ToAvmButttonBase() { return 0; }
    virtual AvmTextFieldBase* ToAvmTextFieldBase() { return 0; }
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() { return 0; }
    virtual const char* GetAbsolutePath(String* ppath) const { (void)ppath; return 0; }
    virtual bool HasEventHandler(const EventId& id) const { (void)id; return false; }
    virtual bool OnEvent(const EventId& id) { (void)id; return false; }
    virtual void OnEventLoad() { }
    virtual void OnEventUnload() { }
    virtual bool OnUnloading(bool mayRemove) { (void)mayRemove; return false; }
};

class AvmInteractiveObjBase : public AvmDisplayObjBase
{
public:
    virtual bool ActsAsButton() const { return false; }
    virtual unsigned GetCursorType() const { return 0; }
    virtual void CloneInternalData(const InteractiveObject* src) { (void)src; }
    virtual void CopyPhysicalProperties(const InteractiveObject* poldChar) { (void)poldChar; }
    virtual void OnFocus(void* event, InteractiveObject* oldOrNewFocusCh, unsigned controllerIdx, void* fmt)
    { (void)event; (void)oldOrNewFocusCh; (void)controllerIdx; (void)fmt; }
    virtual void OnGettingKeyboardFocus(unsigned controllerIdx, void* fmt) { (void)controllerIdx; (void)fmt; }
    virtual bool OnKeyEvent(const EventId& id, int* pkeyMask) { (void)id; (void)pkeyMask; return false; }
    virtual bool OnLosingKeyboardFocus(InteractiveObject* newFocusCh, unsigned controllerIdx, void* fmt)
    { (void)newFocusCh; (void)controllerIdx; (void)fmt; return false; }
    virtual bool IsFocusEnabled(void* fmt) const { (void)fmt; return false; }
    virtual bool IsTabable() const { return false; }
};

class AvmDisplayObjContainerBase : public AvmInteractiveObjBase
{
public:
    virtual void FillTabableArray(void* params) { (void)params; }
};

class AvmSpriteBase : public AvmDisplayObjContainerBase
{
public:
    virtual void* AddDisplayObject() { return 0; }
    virtual void AdvanceFrame(bool nextFrame, float framePos) { (void)nextFrame; (void)framePos; }
    virtual void CloneInternalData(const InteractiveObject* src) { (void)src; }
    virtual void ExecuteFrame0Events() { }
    virtual void ExecuteFrameTags(unsigned frame) { (void)frame; }
    virtual void ExecuteInitActionFrameTags(unsigned frame) { (void)frame; }
    virtual void ForceShutdown() { }
    virtual int GetLevel() const { return -1; }
    virtual bool IsLevelMovie() const { return false; }
    virtual bool MustBeInPlaylist() const { return false; }
    virtual void SetHitAreaNotify(void* phitArea) { (void)phitArea; }
};

// Display-list object; only the virtual slots the sprite's event path uses are declared.
class InteractiveObject
{
public:
    virtual void CreateRenderNode() { }
    virtual void GetMatrix() { }
    virtual void SetMatrix() { }
    virtual void GetMatrix3D() { }
    virtual void SetMatrix3D() { }
    virtual void GetProjectionMatrix3D() { }
    virtual void SetProjectionMatrix3D() { }
    virtual void GetViewMatrix3D() { }
    virtual void SetViewMatrix3D() { }
    virtual void UpdateViewAndPerspective() { }
    virtual void UpdateTransform3D() { }
    virtual void Has3D() { }
    virtual void GetBlendMode() { }
    virtual void SetBlendMode() { }
    virtual void GetRatio() { }
    virtual void SetRatio() { }
    virtual void SetScale9Grid() { }
    virtual void PropagateScale9GridExists() { }
    virtual void SetX() { }
    virtual void GetX() { }
    virtual void SetY() { }
    virtual void GetY() { }
    virtual void SetZ() { }
    virtual void GetZ() { }
    virtual void SetXScale() { }
    virtual void GetXScale() { }
    virtual void SetYScale() { }
    virtual void GetYScale() { }
    virtual void SetZScale() { }
    virtual void GetZScale() { }
    virtual void SetRotation() { }
    virtual void GetRotation() { }
    virtual void SetXRotation() { }
    virtual void GetXRotation() { }
    virtual void SetYRotation() { }
    virtual void GetYRotation() { }
    virtual void SetFOV() { }
    virtual void GetFOV() { }
    virtual void SetFocalLength() { }
    virtual void GetFocalLength() { }
    virtual void SetProjectionCenter() { }
    virtual void GetProjectionCenter() { }
    virtual void SetWidth() { }
    virtual void GetWidth() { }
    virtual void SetHeight() { }
    virtual void GetHeight() { }
    virtual void GetMouseX() { }
    virtual void GetMouseY() { }
    virtual void GetName() { }
    virtual void GetOriginalName() { }
    virtual void GetAcceptAnimMoves() { }
    virtual void GetContinueAnimationFlag() { }
    virtual void SetAcceptAnimMoves() { }
    virtual void GetCacheAsBitmap() { }
    virtual void SetCacheAsBitmap() { }
    virtual void SetFilters() { }
    virtual void GetFilters() { }
    virtual void SetVisible() { }
    virtual void GetVisible() { }
    virtual void ForceShutdown() { }
    virtual void SetName() { }
    virtual void SetOriginalName() { }
    virtual void GetBounds() { }
    virtual void GetRectBounds() { }
    virtual void PointTestLocal() { }
    virtual void GetTopMostMouseEntity() { }
    virtual void GetCharacterDef() { }
    virtual void GetResourceMovieDef() { }
    virtual void GetFontManager() { }
    virtual void GetLevelMovie() { }
    virtual void GetTopParent() { }
    virtual void GetRenderContainer() { }
    virtual void Restart() { }
    virtual void AdvanceFrame() { }
    virtual void OnEvent(const EventId& id) { (void)id; }
    virtual void OnEventLoad() { }
    virtual void OnUnloading() { }
    virtual void OnEventUnload() { }
    virtual void GetLog() { }
    virtual void IsVerboseAction() { }
    virtual void IsVerboseActionErrors() { }
    virtual void GetObjectType() { }
    virtual void IsInteractiveObject() { }
    virtual void IsUsedAsMask() { }
    virtual void SetStateChangeFlags() { }
    virtual void GetStateChangeFlags() { }
    virtual void GetType() { }
    virtual void CreateNewInstanceName() { }
    virtual void GetDrawingContext() { }
    virtual void DoDisplayCallback() { }
    virtual void IsFocusAllowed() { }
    virtual void IsTabable() { }
    virtual void IsFocusRectEnabled() { }
    virtual void IsFocusEnabled() { }
    virtual void OnFocus() { }
    virtual void OnGettingKeyboardFocus() { }
    virtual void OnLosingKeyboardFocus() { }
    virtual void GetFocusRect() { }
    virtual void CloneInternalData() { }
    virtual void SetPause() { }
    virtual bool OnMouseEvent(const EventId& id) { (void)id; return false; }
};

// Sprite: a display-list container that can handle its own mouse events.
class Sprite : public InteractiveObject
{
public:
    virtual bool OnMouseEvent(const EventId& id);

    bool HasAvmObject() const { return AvmObjOffset != 0; }

    AvmDisplayObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<uint32_t*>(this) + AvmObjOffset);
    }
    const AvmDisplayObjBase* GetAvmObjImpl() const
    {
        return reinterpret_cast<const AvmDisplayObjBase*>(reinterpret_cast<const uint32_t*>(this) + AvmObjOffset);
    }
    AvmSpriteBase* GetAvmSprite() { return GetAvmObjImpl()->ToAvmSpriteBase(); }
    const AvmSpriteBase* GetAvmSprite() const
    {
        return const_cast<const AvmSpriteBase*>(
            const_cast<AvmDisplayObjBase*>(GetAvmObjImpl())->ToAvmSpriteBase());
    }

    InteractiveObject* GetParent() const { return pParent; }

    // Level movies (loaded with loadMovie) do not handle button events.
    bool IsLevelMovie() const
    {
        if (HasAvmObject())
            return GetAvmSprite()->IsLevelMovie();
        return false;
    }

private:
    void*             unk08;
    void*             unk10;
    void*             unk18;
    void*             unk20;
    void*             unk28;
    void*             unk30;
    InteractiveObject* pParent;      // 0x38
    void*             unk40;
    void*             unk48;
    void*             unk50;
    void*             unk58;
    void*             unk60;
    unsigned int      unk68;
    unsigned char     unk6c;
    unsigned char     AvmObjOffset;  // 0x6d: offset * 4 from the object start to the AVM part
};

bool Sprite::OnMouseEvent(const EventId& id)
{
    if (IsLevelMovie()) // level movies should not handle button events
        return false;

    // Handle it ourself?
    bool handled = false;
    if (HasAvmObject())
        handled = GetAvmSprite()->OnEvent(id);
    InteractiveObject* pparent;

    if (!handled && ((pparent = GetParent()) != 0))
    {
        // We could not handle it ourself, so pass it up to our parent.
        return pparent->OnMouseEvent(id);
    }
    return false;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Sprite_OnMouseEvent

// @f4 0x14226d2f0  Scaleform/gfx/GFx_Sprite.cpp:1482
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint64_t Scaleform_GFx_DisplayList_UnloadAll(uint64_t, uint64_t);

void Scaleform_GFx_Sprite_OnUnloading(int64_t self)
{
  int64_t *value1;
  uint8_t unloadAll;

  unloadAll = (uint8_t)Scaleform_GFx_DisplayList_UnloadAll((uint64_t)(self + 0xd8), (uint64_t)(self));
  if (*(uint8_t *)(self + 0x6d) == 0) {
    return;
  }
  value1 = (int64_t *)(self + (uint64_t)*(uint8_t *)(self + 0x6d) * 4);
                     ((Callback2V)(*(uint64_t *)(*value1 + 0x58)))((uint64_t)(value1), (uint64_t)(unloadAll));
  return;
}

// @f4 0x14226d430  Scaleform/gfx/GFx_Sprite.cpp:1606
namespace ns_Scaleform_GFx_Sprite_PropagateNoAdvanceGlobalFlag {
namespace Scaleform {
namespace GFx {
class InteractiveObject;

class DisplayObjectBase {
    unsigned char characterState[0x62];
    signed char characterFlags;

public:
    virtual ~DisplayObjectBase();
    bool IsInteractiveObject() const
    {
        return (static_cast<unsigned char>(static_cast<unsigned short>(characterFlags) >> 7) & 1) != 0;
    }
    InteractiveObject* CharToInteractiveObject();
};

class InteractiveObject : public DisplayObjectBase {
    struct VTable {
        void* inheritedSlots[0x67];
        int (*CheckAdvanceStatus)(InteractiveObject*, bool);
        void (*PropagateNoAdvanceGlobalFlag)(InteractiveObject*);
    };

    const VTable& Dispatch() const { return **reinterpret_cast<const VTable* const*>(this); }

    unsigned char playListState[0x48];
    unsigned flags;
    enum Flag {
        NoAdvanceGlobal = 1 << 3,
        InOptimizedPlayListBit = 21,
        MarkedForRemovalBit = 22,
        MarkedForRemoval = 1 << MarkedForRemovalBit
    };

public:
    void SetNoAdvanceGlobalFlag(bool value)
    {
        if (value)
            flags |= NoAdvanceGlobal;
        else
            flags &= ~NoAdvanceGlobal;
    }
    bool GetNoAdvanceGlobalFlag() const { return (flags & NoAdvanceGlobal) != 0; }

    void PropagateChildNoAdvanceGlobalFlag() { Dispatch().PropagateNoAdvanceGlobalFlag(this); }
    void AddToOptimizedPlayList();

    void ModifyOptimizedPlayList()
    {
        const bool listed = (static_cast<unsigned char>(flags >> InOptimizedPlayListBit) & 1) != 0;
        const bool removing = (static_cast<unsigned char>(flags >> MarkedForRemovalBit) & 1) != 0;
        switch (Dispatch().CheckAdvanceStatus(this, listed && !removing)) {
        case -1: flags |= MarkedForRemoval; break;
        case 1: AddToOptimizedPlayList(); break;
        }
    }
};

inline InteractiveObject* DisplayObjectBase::CharToInteractiveObject()
{
    return IsInteractiveObject() ? static_cast<InteractiveObject*>(this) : 0;
}

class Sprite : public InteractiveObject {
    struct DisplayEntry {
        DisplayObjectBase* character;
        unsigned entryState[2];
    };

    unsigned char spriteState[0x18];
    DisplayEntry* displayEntries;
    size_t displayCount;

public:
    virtual void PropagateNoAdvanceGlobalFlag();
};

// src: reasoned; propagates the inherited no-advance flag and updates the optimized playlist.
void Sprite::PropagateNoAdvanceGlobalFlag()
{
    const bool noAdvance = GetNoAdvanceGlobalFlag();
    size_t count = displayCount;
    for (size_t i = 0; count; ++i, --count) {
        InteractiveObject* child = displayEntries[i].character->CharToInteractiveObject();
        if (child) {
            child->SetNoAdvanceGlobalFlag(GetNoAdvanceGlobalFlag() || noAdvance);
            child->PropagateChildNoAdvanceGlobalFlag();
            child->ModifyOptimizedPlayList();
        }
    }
}
}
}
}   // namespace ns_Scaleform_GFx_Sprite_PropagateNoAdvanceGlobalFlag

// @f4 0x14226d530  Scaleform/gfx/GFx_Sprite.cpp:1621
namespace ns_Scaleform_GFx_Sprite_PropagateNoAdvanceLocalFlag {
// src: PC_PDB_2019 0x14226d530 (function name, class names)
// src: PDB 1.10.155 (members, helper names, layouts, base classes, enum values, virtual slots, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class T, int Id, class Policy>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (class)
    struct ArrayDefaultPolicy
    {
    };

    namespace GFx
    {
        class InteractiveObject;

        // src: PDB 1.10.155 (members, Mask_InteractiveObject, IsInteractiveObject, CharToInteractiveObject)
        class DisplayObjectBase
        {
        public:
            enum FlagMasks
            {
                Mask_InteractiveObject = 0x80
            };

            virtual ~DisplayObjectBase();

            bool IsInteractiveObject() const { return (Flags & Mask_InteractiveObject) != 0; }
            inline InteractiveObject* CharToInteractiveObject();

            uint8_t unknown008[0x62];
            unsigned short Flags;
            uint8_t unknown06c[0x4];
        };

        // src: PDB 1.10.155 (base, layout)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            uint8_t unknown070[0x20];
        };

        // src: PDB 1.10.155 (base, slots, members, flag masks and their helpers, ModifyOptimizedPlayList)
        class InteractiveObject : public DisplayObject
        {
        public:
            enum FlagMasks
            {
                Mask_NoAdvanceLocal = 0x4,
                Mask_OptAdvList = 0x200000,
                Mask_MarkedToRemoveFromOptAdvList = 0x400000
            };

            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void unknownVirtual080();
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();
            virtual void unknownVirtual0c0();
            virtual void unknownVirtual0c8();
            virtual void unknownVirtual0d0();
            virtual void unknownVirtual0d8();
            virtual void unknownVirtual0e0();
            virtual void unknownVirtual0e8();
            virtual void unknownVirtual0f0();
            virtual void unknownVirtual0f8();
            virtual void unknownVirtual100();
            virtual void unknownVirtual108();
            virtual void unknownVirtual110();
            virtual void unknownVirtual118();
            virtual void unknownVirtual120();
            virtual void unknownVirtual128();
            virtual void unknownVirtual130();
            virtual void unknownVirtual138();
            virtual void unknownVirtual140();
            virtual void unknownVirtual148();
            virtual void unknownVirtual150();
            virtual void unknownVirtual158();
            virtual void unknownVirtual160();
            virtual void unknownVirtual168();
            virtual void unknownVirtual170();
            virtual void unknownVirtual178();
            virtual void unknownVirtual180();
            virtual void unknownVirtual188();
            virtual void unknownVirtual190();
            virtual void unknownVirtual198();
            virtual void unknownVirtual1a0();
            virtual void unknownVirtual1a8();
            virtual void unknownVirtual1b0();
            virtual void unknownVirtual1b8();
            virtual void unknownVirtual1c0();
            virtual void unknownVirtual1c8();
            virtual void unknownVirtual1d0();
            virtual void unknownVirtual1d8();
            virtual void unknownVirtual1e0();
            virtual void unknownVirtual1e8();
            virtual void unknownVirtual1f0();
            virtual void unknownVirtual1f8();
            virtual void unknownVirtual200();
            virtual void unknownVirtual208();
            virtual void unknownVirtual210();
            virtual void unknownVirtual218();
            virtual void unknownVirtual220();
            virtual void unknownVirtual228();
            virtual void unknownVirtual230();
            virtual void unknownVirtual238();
            virtual void unknownVirtual240();
            virtual void unknownVirtual248();
            virtual void unknownVirtual250();
            virtual void unknownVirtual258();
            virtual void unknownVirtual260();
            virtual void unknownVirtual268();
            virtual void unknownVirtual270();
            virtual void unknownVirtual278();
            virtual void unknownVirtual280();
            virtual void unknownVirtual288();
            virtual void unknownVirtual290();
            virtual void unknownVirtual298();
            virtual void unknownVirtual2a0();
            virtual void unknownVirtual2a8();
            virtual void unknownVirtual2b0();
            virtual void unknownVirtual2b8();
            virtual void unknownVirtual2c0();
            virtual void unknownVirtual2c8();
            virtual void unknownVirtual2d0();
            virtual void unknownVirtual2d8();
            virtual void unknownVirtual2e0();
            virtual void unknownVirtual2e8();
            virtual void unknownVirtual2f0();
            virtual void unknownVirtual2f8();
            virtual void unknownVirtual300();
            virtual void unknownVirtual308();
            virtual void unknownVirtual310();
            virtual void unknownVirtual318();
            virtual void unknownVirtual320();
            virtual void unknownVirtual328();
            virtual void unknownVirtual330();
            virtual int CheckAdvanceStatus(bool);
            virtual void PropagateNoAdvanceGlobalFlag();
            virtual void PropagateNoAdvanceLocalFlag();

            void SetNoAdvanceLocalFlag(bool value)
            {
                if (value)
                {
                    Flags |= Mask_NoAdvanceLocal;
                }
                else
                {
                    Flags &= ~Mask_NoAdvanceLocal;
                }
            }
            bool IsNoAdvanceLocalFlagSet() const { return (Flags & Mask_NoAdvanceLocal) != 0; }
            bool IsOptAdvListFlagSet() const { return (Flags & Mask_OptAdvList) != 0; }
            void MarkToRemoveFromOptimizedPlayList() { Flags |= Mask_MarkedToRemoveFromOptAdvList; }
            bool IsMarkedToRemoveFromOptimizedPlayList() const { return (Flags & Mask_MarkedToRemoveFromOptAdvList) != 0; }

            void AddToOptimizedPlayList();

            // the node joins the optimized list (1) or is marked to leave it (-1)
            void ModifyOptimizedPlayList()
            {
                switch (CheckAdvanceStatus(IsOptAdvListFlagSet() && !IsMarkedToRemoveFromOptimizedPlayList()))
                {
                case 1:
                    AddToOptimizedPlayList();
                    break;
                case -1:
                    MarkToRemoveFromOptimizedPlayList();
                    break;
                }
            }

            uint8_t unknown090[0x28];
            unsigned long Flags;
            uint8_t unknown0bc[0x1c];
        };

        InteractiveObject* DisplayObjectBase::CharToInteractiveObject()
        {
            return IsInteractiveObject() ? static_cast<InteractiveObject*>(this) : 0;
        }

        // src: PDB 1.10.155 (DisplayEntry, members, GetCount, GetDisplayObject)
        class DisplayList
        {
        public:
            class DisplayEntry
            {
            public:
                DisplayObjectBase* GetDisplayObject() const { return pCharacter; }

                DisplayObjectBase* pCharacter;
                unsigned int TreeIndex;
                unsigned int MaskTreeIndex;
            };

            unsigned __int64 GetCount() const { return DisplayObjectArray.GetSize(); }
            DisplayObjectBase* GetDisplayObject(unsigned __int64 index) const { return DisplayObjectArray[index].GetDisplayObject(); }

            ArrayLH<DisplayEntry, 2, ArrayDefaultPolicy> DisplayObjectArray;
            uint8_t unknown018[0x18];
        };

        // src: PDB 1.10.155 (base, member)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            DisplayList mDisplayList;
            uint8_t unknown108[0x8];
        };

        // src: PDB 1.10.155 (base, PropagateNoAdvanceLocalFlag)
        class Sprite : public DisplayObjContainer
        {
        public:
            virtual void PropagateNoAdvanceLocalFlag();
        };

        void Sprite::PropagateNoAdvanceLocalFlag()
        {
            // the children inherit this sprite's local no-advance state
            bool localValue = IsNoAdvanceLocalFlagSet();
            const unsigned __int64 count = mDisplayList.GetCount();
            for (unsigned __int64 i = 0; i < count; ++i)
            {
                InteractiveObject* child = mDisplayList.GetDisplayObject(i)->CharToInteractiveObject();
                if (child)
                {
                    child->SetNoAdvanceLocalFlag(IsNoAdvanceLocalFlagSet() || localValue);
                    child->PropagateNoAdvanceLocalFlag();
                    child->ModifyOptimizedPlayList();
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_Sprite_PropagateNoAdvanceLocalFlag

// @f4 0x14226d640  Scaleform/gfx/GFx_Sprite.cpp:335
namespace ns_Scaleform_GFx_Sprite_Restart {
// src: PC_PDB_2019 0x14226d640
// Scaleform::GFx::Sprite::Restart (Scaleform/GFx/GFx_Sprite.cpp): marks every child for removal, rewinds to the
// first frame in the playing state, lets the AVM side react to the frame, re-runs the frame tags and unloads
// the children the first frame no longer places.

namespace Scaleform { namespace GFx {

    class DisplayObjectBase;

    // src: PC_PDB_2019 (Scaleform::GFx::DisplayList)
    class DisplayList
    {
    public:
        void MarkAllEntriesForRemoval(DisplayObjectBase* powner, unsigned int ignoreDepth);
        void UnloadMarkedObjects(DisplayObjectBase* powner);
    };

    // src: Scaleform GFx 4 (AvmSpriteBase, AVM-specific half of a sprite)
    class AvmSpriteBase
    {
    public:
        virtual ~AvmSpriteBase();
        virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
        virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08();
        virtual void Unk09(); virtual void Unk10(); virtual void Unk11(); virtual void Unk12();
        virtual void Unk13(); virtual void Unk14(); virtual void Unk15(); virtual void Unk16();
        virtual void Unk17(); virtual void Unk18(); virtual void Unk19(); virtual void Unk20();
        virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24();
        virtual void Unk25(); virtual void Unk26();
        virtual void ExecuteInitActionFor(unsigned int frame);    // slot 27
    };

    // src: Scaleform GFx 4 (AvmDisplayObjBase)
    class AvmDisplayObjBase
    {
    public:
        virtual ~AvmDisplayObjBase();
        virtual void* ToAvmInteractiveObjBase();
        virtual AvmSpriteBase* ToAvmSpriteBase();
    };

    enum PlayState
    {
        State_Playing,
        State_Stopped
    };

    // src: PC_PDB_2019 (Scaleform::GFx::DisplayObjectBase, reduced)
    class DisplayObjectBase
    {
    public:
        AvmDisplayObjBase* GetAvmObjImpl() const { return (AvmDisplayObjBase*)((const unsigned int*)this + AvmObjOffset); }
        bool HasAvmObject() const { return AvmObjOffset != 0; }

        virtual ~DisplayObjectBase();

        char unk08[0x6d - 0x08];
        unsigned char AvmObjOffset;    // 6d
        char unk6e[0xc0 - 0x6e];
        unsigned char RollOverCnt;     // c0
        char unkc1[0xd8 - 0xc1];
        DisplayList mDisplayList;      // d8
    };

    // src: PC_PDB_2019 (Scaleform::GFx::Sprite, reduced)
    class Sprite : public DisplayObjectBase
    {
    public:
        enum
        {
            Flags_UpdateFrame = 0x1,
            Flags_JustLoaded = 0x2
        };

        AvmSpriteBase* GetAvmSprite() const { return GetAvmObjImpl()->ToAvmSpriteBase(); }

        void SetUpdateFrame(bool v = true) { Flags = (unsigned char)(v ? (Flags | Flags_UpdateFrame) : (Flags & ~Flags_UpdateFrame)); }
        void SetJustLoaded(bool v) { Flags = (unsigned char)(v ? (Flags | Flags_JustLoaded) : (Flags & ~Flags_JustLoaded)); }
        void ExecuteFrameTags(unsigned int frame);
        virtual void Restart();

        char unke0[0x118 - 0xe0];
        PlayState PlayStatePriv;       // 118
        unsigned int CurrentFrame;     // 11c
        char unk120[0x138 - 0x120];
        unsigned char Flags;           // 138
    };

    void Sprite::Restart()
    {
        mDisplayList.MarkAllEntriesForRemoval(this, 0);
        CurrentFrame = 0;
        RollOverCnt = 0;
        SetUpdateFrame();
        SetJustLoaded(false);
        PlayStatePriv = State_Playing;
        if (HasAvmObject())
            GetAvmSprite()->ExecuteInitActionFor(CurrentFrame);
        ExecuteFrameTags(CurrentFrame);
        mDisplayList.UnloadMarkedObjects(this);
    }

} }
}   // namespace ns_Scaleform_GFx_Sprite_Restart

// @f4 0x14226d6e0  Scaleform/gfx/GFx_Sprite.cpp:141
namespace ns_Scaleform_GFx_Sprite_SetDirtyFlag {
namespace Scaleform
{
namespace GFx
{

class Sprite
{
public:
    void SetDirtyFlag();
};

// src: PC_PDB_2019 0x14226d6e0
void Sprite::SetDirtyFlag()
{
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Sprite_SetDirtyFlag

// @f4 0x14226d6f0  Scaleform/gfx/GFx_Sprite.h:151
namespace ns_Scaleform_GFx_Sprite_SetHasLoopedPriv {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
namespace GFx
{

class Sprite
{
public:
    uint8_t unknown000[0x138];
    uint8_t Flags;
};

}
}

void Scaleform_GFx_Sprite_SetHasLoopedPriv(Scaleform::GFx::Sprite* object, bool v)
{
    if (v)
        object->Flags |= 2;
    else
        object->Flags &= 0xfd;
}
}   // namespace ns_Scaleform_GFx_Sprite_SetHasLoopedPriv

// @f4 0x14226d710  Scaleform/gfx/GFx_Sprite.cpp:1689
namespace ns_Scaleform_GFx_Sprite_SetHitArea {
namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace GFx {

class Sprite;

// src: Scaleform SDK (CharacterHandle: plain reference count first, freed from the global heap)
class CharacterHandle
{
public:
    ~CharacterHandle();

    void AddRef() { RefCount++; }
    __forceinline void Release()   // SF_INLINE
    {
        if (--RefCount <= 0)
        {
            this->~CharacterHandle();
            Scaleform_Memory_pGlobalHeap->Free(this);
        }
    }

    int RefCount;   // 00
};

// src: Scaleform SDK (Ptr<T>)
template <class C>
class Ptr
{
public:
    __forceinline Ptr& operator=(C* p)   // SF_INLINE
    {
        if (p)
            p->AddRef();
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }

    C* pObject;
};

// src: Scaleform SDK (AvmSpriteBase: the AVM side of a sprite)
class AvmSpriteBase
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void SetHitArea(Sprite* phitArea);   // slot 32
};

// src: Scaleform SDK (AvmDisplayObjBase)
class AvmDisplayObjBase
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual AvmSpriteBase* ToAvmSpriteBase();   // slot 2
};

// src: Scaleform SDK (DisplayObjectBase / DisplayObject, reduced to what SetHitArea needs)
class DisplayObject
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();

    bool HasAvmObject() const { return AvmObjOffset != 0; }
    AvmDisplayObjBase* GetAvmObjImpl() const { return (AvmDisplayObjBase*)((const unsigned int*)this + AvmObjOffset); }

    CharacterHandle* GetCharacterHandle() const
    {
        if (!pNameHandle)
            return CreateCharacterHandle();
        return pNameHandle;
    }

protected:
    CharacterHandle* CreateCharacterHandle() const;

public:
    char unk08[0x6d - 0x08];
    unsigned char AvmObjOffset;          // 6d
    char unk6e[0x70 - 0x6e];
    CharacterHandle* pNameHandle;        // 70
};

// src: PC_PDB_2019 (Scaleform::GFx::Sprite, reduced; the DisplayObjContainer part is not needed here)
class Sprite : public DisplayObject
{
public:
    virtual Sprite* GetHitArea() const;   // slot 120

    void SetHitAreaHolder(Sprite* pholder) { pHitAreaHolder = pholder; }
    AvmSpriteBase* GetAvmSprite() const { return GetAvmObjImpl()->ToAvmSpriteBase(); }

    void SetHitArea(Sprite* phitArea);

    char unk78[0x128 - 0x78];
    Ptr<CharacterHandle> pHitAreaHandle;   // 128
    Sprite* pHitAreaHolder;                // 130
};

// src: PC_PDB_2019 0x14226d710
void Sprite::SetHitArea(Sprite* phitArea)
{
    Sprite* oldHitArea = GetHitArea();
    if (oldHitArea)
        oldHitArea->SetHitAreaHolder(0);
    if (phitArea)
    {
        pHitAreaHandle = phitArea->GetCharacterHandle();
        phitArea->SetHitAreaHolder(this);
    }
    else
        pHitAreaHandle = 0;
    if (HasAvmObject())
        GetAvmSprite()->SetHitArea(phitArea);
}

} }
}   // namespace ns_Scaleform_GFx_Sprite_SetHitArea

// @f4 0x14226d820  Scaleform/gfx/GFx_Sprite.cpp:157
namespace ns_Scaleform_GFx_Sprite_SetIMECandidateListFont_FontHandle {
namespace Scaleform { namespace GFx {
class FontHandle;
class FontManager { public: void SetIMECandidateFont(FontHandle* pfont); };
class MovieDefRootNode {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    FontManager* pFontManager;   // 38
};
class Sprite {
public:
    void SetIMECandidateListFont(FontHandle* pfontHandle);
    uint64_t unk00;
    uint64_t unk08;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    MovieDefRootNode* pRootNode;   // 108
};
}}

// src: PC_PDB_2019 0x14226d820
void Scaleform::GFx::Sprite::SetIMECandidateListFont(FontHandle* pfontHandle) {
    if (pfontHandle)
        pRootNode->pFontManager->SetIMECandidateFont(pfontHandle);
}
}   // namespace ns_Scaleform_GFx_Sprite_SetIMECandidateListFont_FontHandle

// @f4 0x14226da00  Scaleform/gfx/GFx_Sprite.cpp:134
namespace ns_Scaleform_GFx_Sprite_SetLoadedSeparately {
struct Sprite
{
    uint8_t unk00[0x138];
    uint8_t flags;
    void SetLoadedSeparately(bool enable);
};

void Scaleform_GFx_DisplayObjContainer_AssignRootNode(Sprite* object, uint8_t value);

void Sprite::SetLoadedSeparately(bool v)
{
    uint32_t flags = this->flags;
    if (v)
        flags |= 0x10;
    else
        flags &= 0xffffffef;
    this->flags = (uint8_t)flags;

    if (v)
        Scaleform_GFx_DisplayObjContainer_AssignRootNode(this, 0);
}
}   // namespace ns_Scaleform_GFx_Sprite_SetLoadedSeparately

// @f4 0x14226da30  Scaleform/gfx/GFx_Sprite.h:147
namespace ns_Scaleform_GFx_Sprite_SetLoadedSeparatelyFlag {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class Sprite
{
public:
    uint8_t unknown000[0x138];
    uint8_t Flags;
    uint8_t unknown139[0x7];
};

}
}

void Scaleform_GFx_Sprite_SetLoadedSeparatelyFlag(Scaleform::GFx::Sprite* object, bool v)
{
    if (v)
        object->Flags |= 0x10;
    else
        object->Flags &= 0xef;
}
}   // namespace ns_Scaleform_GFx_Sprite_SetLoadedSeparatelyFlag

// @f4 0x14226da50  Scaleform/gfx/GFx_Sprite.cpp:1719
namespace ns_Scaleform_GFx_Sprite_SetName {
struct Sprite;

struct Sprite
{
    uint8_t pad0[0xf8];
    void* mf8; // +0xf8
};

void Scaleform_GFx_DisplayObject_SetName(void*);

void Scaleform_GFx_Sprite_SetName(Sprite* apArg1)
{
    Scaleform_GFx_DisplayObject_SetName(apArg1);
    apArg1->mf8 = 0;
}
}   // namespace ns_Scaleform_GFx_Sprite_SetName

// @f4 0x14226dab0  Scaleform/gfx/GFx_Sprite.cpp:933
namespace ns_Scaleform_GFx_Sprite_SetPause {
namespace Scaleform { namespace GFx {

class Sprite
{
public:
    virtual void SetPause(bool pause);
};

// src: PC_PDB_2019 0x14226dab0
void Sprite::SetPause(bool pause)
{
}

}}
}   // namespace ns_Scaleform_GFx_Sprite_SetPause

// @f4 0x14226dac0  Scaleform/gfx/GFx_Sprite.cpp:1277
namespace ns_Scaleform_GFx_Sprite_SetPlayState {
struct Sprite
{
    char pad00[0x2c];
    int32_t unk2c;
    char pad30[0x6a - 0x30];
    uint16_t flags6a;
    char pad6c[0x118 - 0x6c];
    uint32_t unk118;
};

void Scaleform_GFx_InteractiveObject_ModifyOptimizedPlayListLocal_Sprite(Sprite* object);

void Scaleform_GFx_Sprite_SetPlayState(Sprite* object, uint32_t s)
{
    uint16_t flags = object->flags6a;
    object->unk118 = s;

    if ((flags & 0x1000) != 0)
        return;
    if (object->unk2c < -1)
        return;
    if (((uint8_t)(flags >> 4) & 1) == 0)
        Scaleform_GFx_InteractiveObject_ModifyOptimizedPlayListLocal_Sprite(object);
}
}   // namespace ns_Scaleform_GFx_Sprite_SetPlayState

// @f4 0x14226daf0  Scaleform/gfx/GFx_Sprite.cpp:146
void Scaleform_GFx_Sprite_SetRootNodeLoadingStat(int64_t self,uint32_t bytesLoaded,uint32_t loadingFrame)
{
  if (*(int64_t *)(self + 0x108) != 0) {
    *(uint32_t *)(*(int64_t *)(self + 0x108) + 0x2c) = bytesLoaded;
    if (*(char *)(*(int64_t *)(self + 0x108) + 0x30) != '\0') {
      loadingFrame = 0;
    }
    *(uint32_t *)(*(int64_t *)(self + 0x108) + 0x28) = loadingFrame;
  }
  return;
}

// @f4 0x14226db20  Scaleform/gfx/GFx_DisplayObject.h:229
struct FlagsObject
{
    uint8_t unk00[0x6a];
    uint16_t flags;
};

void Scaleform_GFx_DisplayObjectBase_SetSpriteFlag(FlagsObject* object)
{
    object->flags |= 0x400;
}

// @f4 0x14226db30  Scaleform/gfx/GFx_Sprite.h:150
namespace ns_Scaleform_GFx_Sprite_SetUpdateFrame {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

struct SpriteMember
{
    uint8_t unknown000[0x138];
    uint8_t Flags;
};

}

void Scaleform_GFx_Sprite_SetUpdateFrame(GFx::SpriteMember* object, bool v)
{
    if (v)
        object->Flags |= 1;
    else
        object->Flags &= 0xfe;
}

}
}   // namespace ns_Scaleform_GFx_Sprite_SetUpdateFrame

// @f4 0x14226db50  Scaleform/gfx/GFx_Sprite.cpp:1636
namespace ns_Scaleform_GFx_Sprite_SetVisible {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    char pad00[0x2f80];
    unsigned long Flags;        // 0x2f80
    bool IsAdvanceAllowedFlag() const { return (Flags >> 11) & 1; }
};

struct MovieRoot
{
    char pad00[0x10];
    MovieImpl* pMovie;          // 0x10
};

class DisplayObjectBase
{
public:
    virtual void v000();
protected:
    void SetVisibleFlag(bool visible);
};

class InteractiveObject : public DisplayObjectBase
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual void v02e();
    virtual void v02f();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v03a();
    virtual void v03b();
    virtual void v03c();
    virtual void v03d();
    virtual void v03e();
    virtual void v03f();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v04a();
    virtual void v04b();
    virtual void v04c();
    virtual void v04d();
    virtual void v04e();
    virtual void v04f();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v05a();
    virtual void v05b();
    virtual void v05c();
    virtual void v05d();
    virtual void v05e();
    virtual void v05f();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void ParentVisibilityChanged();   // 0x340
    void AddToOptimizedPlayList();

    bool IsNoAdvanceLocal() const { return (Flags >> 3) & 1; }
    void SetNoAdvanceLocal(bool b)
    {
        if (b)
            Flags |= 0x8;
        else
            Flags &= ~0x8u;
    }
    bool IsOptAdvanceListFlagSet() const { return (Flags >> 21) & 1; }
    bool IsAdvanceDisabled() const { return (Flags >> 22) & 1; }

    char pad08[0x20 - 0x08];
    MovieRoot* pRoot;           // 0x20
    char pad28[0xb8 - 0x28];
    unsigned long Flags;        // 0xb8
};

class Sprite : public InteractiveObject
{
public:
    virtual void SetVisible(bool visible);
    virtual int CheckAdvanceStatus(bool abPlaylistContainsMe);
};

// src: PC_PDB_2019 0x14226db50
void Sprite::SetVisible(bool visible)
{
    SetVisibleFlag(visible);
    MovieImpl* pMovie = pRoot->pMovie;
    bool noAdvance = !visible && pMovie->IsAdvanceAllowedFlag();
    if (noAdvance != IsNoAdvanceLocal())
    {
        SetNoAdvanceLocal(noAdvance);
        int status = Sprite::CheckAdvanceStatus(IsOptAdvanceListFlagSet() && !IsAdvanceDisabled());
        switch (status)
        {
        case -1:
            Flags |= 0x400000;
            break;
        case 1:
            AddToOptimizedPlayList();
            break;
        }
        ParentVisibilityChanged();
    }
}

}}
}   // namespace ns_Scaleform_GFx_Sprite_SetVisible

// @f4 0x14226dc00  Scaleform/kernel/sf_listalloc.h:180
namespace ns_Scaleform_ListAllocBase_freeMem_GFx {
struct Node
{
    uint8_t unknown000[0x15e0];
    Node* unknown15e0;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void CreateArena() = 0;
    virtual void DestroyArena() = 0;
    virtual void ArenaIsEmpty() = 0;
    virtual void CreateHeap() = 0;
    virtual void SetLimitHandler() = 0;
    virtual void SetLimit() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void Realloc() = 0;
    virtual void Free(Node* node) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ListAllocBase_freeMem_GFx(Node** object)
{
    Node* current = *object;
    if (current == NULL)
        return;
    for (;;)
    {
        MemoryHeap* iface = Scaleform_Memory_pGlobalHeap;
        Node* next = current->unknown15e0;
        iface->Free(current);
        current = next;
        if (next == NULL)
            break;
    }
}
}   // namespace ns_Scaleform_ListAllocBase_freeMem_GFx

// @f4 0x142b21290  Scaleform/kernel/sf_array.h:100
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_Sprite()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
