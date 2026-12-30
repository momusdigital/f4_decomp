// Functions of Scaleform/gfx/GFx_DrawingContext in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <float.h>
#include <string.h>
#include "shared/ArrData.h"
#include "shared/ObjectSlot.h"
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"

// @f4 0x1422651d0  Scaleform/kernel/SF_RefCount.h:397
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_ImageCreator_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}

// @f4 0x1422652f0  Scaleform/gfx/GFx_DrawingContext.cpp:33
namespace ns_Scaleform_GFx_DrawingContext_ctor {
extern const void* const Scaleform_GFx_DrawingContext_vftable[];
extern const void* const Scaleform_Render_TreeContainer_NodeData_vftable[];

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
    virtual void* allocate(uint32_t size, uint32_t flags);
};

struct Context
{
    MemoryHeap* allocator;
};

struct Entry
{
    void* pPrev;
    uint64_t refCount;
};

struct AllocatedObject
{
    const void* vtable;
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
    void* unk90;
    void* unk98;
};

struct DrawingContext
{
    const void* vtable;
    uint32_t count;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    Entry* previous;
    Context* source;
    void* third;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    uint32_t unk78;
    uint32_t unk7c;
    uint32_t unk80;
    uint32_t unk84[12];
    float scale;
    uint8_t flagB8;
    uint32_t unkbc;
    uint32_t unkc0;
    uint32_t unkc4;
    uint32_t unkc8;
    uint8_t flagCC;
};

void Scaleform_RefCountImpl_AddRef(void* obj);
void Scaleform_Render_TreeNode_NodeData_ctor_EntryData(AllocatedObject* obj, uint32_t flags);
Entry* Scaleform_Render_ContextImpl_Context_createEntryHelper(Context* source, AllocatedObject* obj);
void Scaleform_Render_ContextImpl_Entry_destroyHelper(Entry* obj);
void Scaleform_GFx_DrawingContext_Clear(DrawingContext* owner);

DrawingContext* Scaleform_GFx_DrawingContext_ctor(DrawingContext* target,
                                      Context* renCtxt, void* imgCreator)
{
    target->vtable = Scaleform_GFx_DrawingContext_vftable;
    target->count = 1;
    (&target->previous)[0] = nullptr;
    target->source = renCtxt;

    if (imgCreator)
        Scaleform_RefCountImpl_AddRef(imgCreator);

    target->third = imgCreator;
    target->unk38 = nullptr;
    target->unk48 = nullptr;
    target->unk68 = nullptr;
    target->unk70 = nullptr;
    uint64_t* qwords = (uint64_t*)target->unk84;
    qwords[0] = 0;
    qwords[1] = 0;
    qwords[2] = 0;
    qwords[3] = 0;
    qwords[4] = 0;
    qwords[5] = 0;
    target->scale = 1.0f;
    (&target->flagB8)[0] = 0;
    Context* wrapper = target->source;
    target->flagCC = 1;
    target->unk10 = nullptr;
    target->unk18 = nullptr;

    AllocatedObject* allocated = (AllocatedObject *)(wrapper->allocator->allocate(0xa0, 0));
    if (allocated) {
        Scaleform_Render_TreeNode_NodeData_ctor_EntryData(allocated, 2);
        allocated->vtable = Scaleform_Render_TreeContainer_NodeData_vftable;
        (&allocated->unk98)[0] = nullptr;
        allocated->unk90 = nullptr;
    }

    Entry* newRef = Scaleform_Render_ContextImpl_Context_createEntryHelper(wrapper, allocated);
    Entry* oldRef = target->previous;
    if (oldRef) {
        if (--oldRef->refCount == 0)
            Scaleform_Render_ContextImpl_Entry_destroyHelper(oldRef);
    }
    target->previous = newRef;
    Scaleform_GFx_DrawingContext_Clear(target);
    return target;
}
}   // namespace ns_Scaleform_GFx_DrawingContext_ctor

// @f4 0x142265540
namespace ns_Scaleform_Render_ShapeDataPacked_dtor_ArrayDH {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    unsigned char m48; // +0x48
};

void Scaleform_ArrayDataBase_dtor_Render_FillStyleType(void*);
void Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(void*);
void Scaleform_RefCountImplCore_dtor(void*);

void Scaleform_Render_ShapeDataPacked_dtor_ArrayDH(Object* apArg1)
{
    Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(&apArg1->m48);
    Scaleform_ArrayDataBase_dtor_Render_FillStyleType(&apArg1->m30);
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_dtor_ArrayDH

// @f4 0x142265570  Scaleform/gfx/GFx_DrawingContext.cpp:41
namespace ns_Scaleform_GFx_DrawingContext_dtor {
struct DrawingContext;
struct Object2;
struct Object3;
struct TreeContainer;

struct DrawingContext
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    Object3* m18; // +0x18
    TreeContainer* m20; // +0x20
    uint8_t pad28[0x8];
    void* m30; // +0x30
    void* Shapes; // +0x38
    uint8_t pad40[0x8];
    void* m48; // +0x48
    uint8_t pad50[0x18];
    void* m68; // +0x68
    void* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct TreeContainer
{
    uint8_t pad0[0x8];
    __int64 m8; // +0x8
};

extern unsigned char Scaleform_GFx_DrawingContext_vftable[];
void Scaleform_RefCountNTSImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_Render_ContextImpl_Entry_destroyHelper(void*);

void Scaleform_GFx_DrawingContext_dtor(DrawingContext* apArg1)
{
    apArg1->m0 = Scaleform_GFx_DrawingContext_vftable;
    if (apArg1->m10 != 0 && (&apArg1->m18)[0] != 0)
    {
        apArg1->m10->m18 = apArg1->m18;
        apArg1->m18->m10 = apArg1->m10;
        (*(__int64*)&apArg1->m10) = -1;
        (*(__int64*)&apArg1->m18) = -1;
    }
    if (apArg1->m70 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m70);
    }
    if (apArg1->m68 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m68);
    }
    if (apArg1->m48 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m48);
    }
    if (apArg1->Shapes != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->Shapes);
    }
    if (apArg1->m30 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m30);
    }
    if (apArg1->m20 != 0)
    {
        void* value8 = apArg1->m20;
        if (--apArg1->m20->m8 == 0)
        {
            Scaleform_Render_ContextImpl_Entry_destroyHelper(value8);
        }
    }
    Scaleform_RefCountNTSImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_DrawingContext_dtor

// @f4 0x142265620
namespace ns_Scaleform_GFx_DrawingContext_PackedShape_dtor {
struct MemoryHeap;
struct PackedShape;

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

struct PackedShape
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    unsigned char m48; // +0x48
    uint8_t pad49[0x17];
    void* m60; // +0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor_Render_FillStyleType(void*);
void Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(void*);
void Scaleform_RefCountImplCore_dtor(void*);

void Scaleform_GFx_DrawingContext_PackedShape_dtor(PackedShape* apArg1)
{
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m60);
    Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(&apArg1->m48);
    Scaleform_ArrayDataBase_dtor_Render_FillStyleType(&apArg1->m30);
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_DrawingContext_PackedShape_dtor

// @f4 0x142265680  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexFill_operator_assign_GFx_DrawingContext {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_ComplexFill_operator_assign_GFx_DrawingContext(Object* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_RefCountImpl_AddRef(psrc, psrc);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexFill_operator_assign_GFx_DrawingContext

// @f4 0x1422656c0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_DrawingContext_PackedShape_operator_assign {
// src: PC_PDB_2019 0x1422656c0
namespace Scaleform
{
	namespace GFx
	{
		namespace DrawingContext
		{
			class PackedShape;
		}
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

	template class Ptr<GFx::DrawingContext::PackedShape>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DrawingContext_PackedShape_operator_assign

// @f4 0x142265740
namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_DrawingContext {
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
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseNTS_scalar_deleting_dtor_DrawingContext(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_DrawingContext

// @f4 0x142265780
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_322 {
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
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_322(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_322

// @f4 0x1422657c0
namespace ns_Scaleform_Render_ShapeDataPacked_scalar_deleting_dtor_ArrayDH {
struct Object;
struct MemoryHeap;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    unsigned char m48; // +0x48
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
void Scaleform_ArrayDataBase_dtor_Render_FillStyleType(void*);
void Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(void*, int);
void Scaleform_RefCountImplCore_dtor(void*);

void* Scaleform_Render_ShapeDataPacked_scalar_deleting_dtor_ArrayDH(Object* apArg1, int apArg2)
{
    Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(&apArg1->m48, apArg2);
    Scaleform_ArrayDataBase_dtor_Render_FillStyleType(&apArg1->m30);
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_scalar_deleting_dtor_ArrayDH

// @f4 0x142265810
namespace ns_Scaleform_GFx_DrawingContext_scalar_deleting_dtor {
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
void Scaleform_GFx_DrawingContext_dtor(void*, int);

void* Scaleform_GFx_DrawingContext_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_DrawingContext_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_DrawingContext_scalar_deleting_dtor

// @f4 0x142265850
namespace ns_Scaleform_GFx_DrawingContext_PackedShape_scalar_deleting_dtor {
struct MemoryHeap;
struct PackedShape;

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

struct PackedShape
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    unsigned char m48; // +0x48
    uint8_t pad49[0x17];
    void* m60; // +0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor_Render_FillStyleType(void*);
void Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(void*);
void Scaleform_RefCountImplCore_dtor(void*);

void* Scaleform_GFx_DrawingContext_PackedShape_scalar_deleting_dtor(PackedShape* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m60);
    Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(&apArg1->m48);
    Scaleform_ArrayDataBase_dtor_Render_FillStyleType(&apArg1->m30);
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_DrawingContext_PackedShape_scalar_deleting_dtor

// @f4 0x1422658b0  Scaleform/gfx/GFx_DrawingContext.cpp:331
namespace ns_Scaleform_GFx_DrawingContext_AcquirePath {
struct Object;

struct PackedShape
{
    virtual bool unk00();
    virtual bool unk08();
    uint64_t field08;
    uint64_t unk10;
    uint8_t unk18[0x14];
    float unk2c;
};

struct DrawingContext
{
    uint8_t unk00[0x38];
    PackedShape* child;
    uint8_t unk40[0x8c];
    uint8_t flags;
    bool AcquirePath(bool flag);
};

struct Temp
{
    uint64_t unk00;
    float field08;
};
void Scaleform_GFx_DrawingContext_FinishPath(Object*);
void Scaleform_Render_PathDataEncoder_WriteEndPath_ArrayDH(Temp* temp);

bool DrawingContext::AcquirePath(bool newShapeFlag)
{
    PackedShape* child = this->child;
    if (child == 0 || child->unk08())
        return false;

    flags |= 0x80;

    if (newShapeFlag && (flags & 0x10) != 0)
        Scaleform_GFx_DrawingContext_FinishPath(reinterpret_cast<Object*>(this));

    if ((flags & 8) != 0)
    {
        PackedShape* __restrict current = this->child;
        Temp temp = { current->unk10, current->unk2c };
        Scaleform_Render_PathDataEncoder_WriteEndPath_ArrayDH(&temp);
        flags &= 0xf7;
    }

    if (newShapeFlag)
        flags |= 1;
    else
        flags &= 0xfe;

    return true;
}
}   // namespace ns_Scaleform_GFx_DrawingContext_AcquirePath

// @f4 0x1422659d0  Scaleform/render/render_shapedatapacked.h:377
extern void Scaleform_Render_StrokeStyleType_ctor(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Render_StrokeStyleType(uint64_t, uint64_t, uint64_t);

uint32_t Scaleform_Render_ShapeDataPacked_AddStrokeStyle(int64_t self,uint64_t stroke)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_Render_StrokeStyleType((uint64_t)(self + 0x48), (uint64_t)(self + 0x48), (uint64_t)(*(int64_t *)(self + 0x50) + 1));
  value1 = *(int64_t *)(self + 0x48) + (*(int64_t *)(self + 0x50) * 5 + -5) * 8;
  if (value1 != 0) {
    Scaleform_Render_StrokeStyleType_ctor((uint64_t)(value1), (uint64_t)(stroke));
  }
  return *(uint32_t *)(self + 0x50);
}

// @f4 0x142265dd0  Scaleform/gfx/GFx_DrawingContext.cpp:193
namespace ns_Scaleform_GFx_DrawingContext_BeginFill {
struct DrawingContext
{
    char unk00[0xcc];
    uint8_t flags;
    void BeginFill();
};

void Scaleform_GFx_DrawingContext_EndFill(DrawingContext* actor);

void DrawingContext::BeginFill()
{
    if ((flags & 0x10) != 0)
        Scaleform_GFx_DrawingContext_EndFill(this);
    flags |= 0x14;
}
}   // namespace ns_Scaleform_GFx_DrawingContext_BeginFill

// @f4 0x142265e10  Scaleform/gfx/GFx_DrawingContext.cpp:200
namespace ns_Scaleform_GFx_DrawingContext_BeginSolidFill {
namespace Scaleform {

class RefCountVImpl;

}

void Scaleform_RefCountImpl_AddRef(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::AddRef
void Scaleform_RefCountImpl_Release(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::Release

namespace Scaleform {

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    size_t Capacity;
};

template <class T, int Stat>
struct AllocatorLH
{
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* heapAddr, size_t newSize) throw();

    T* Data;
    size_t Size;
    Policy policy;
};

template <class C>
class Ptr
{
public:
    Ptr& operator=(C* p)
    {
        if (p)
            Scaleform_RefCountImpl_AddRef(p);
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
        pObject = p;
        return *this;
    }
    C* pObject;
};

namespace Render {

struct FillStyleType
{
    FillStyleType(const FillStyleType& src) throw() : Color(src.Color)
    {
        if (src.pFill.pObject)
            Scaleform_RefCountImpl_AddRef(src.pFill.pObject);
        pFill.pObject = src.pFill.pObject;
    }

    uint32_t Color;
    Ptr<RefCountVImpl> pFill;
};

}

namespace GFx {

struct PackedShape
{
    unsigned AddFillStyle(const Render::FillStyleType& style)
    {
        FillStyles.ResizeNoConstruct(&FillStyles, FillStyles.Size + 1);
        Render::FillStyleType* p = FillStyles.Data + FillStyles.Size - 1;
        if (p)
            new (p) Render::FillStyleType(style);
        return (unsigned)FillStyles.Size;
    }
    char pad00[0x30];
    ArrayDataBase<Render::FillStyleType, AllocatorLH<Render::FillStyleType, 2>, ArrayDefaultPolicy> FillStyles;    // 0x30
};

class DrawingContext
{
public:
    void BeginSolidFill(unsigned int rgba);
    void EndFill() throw();

    char pad00[0x38];
    PackedShape* Shapes;                // 0x38
    Render::FillStyleType mFillStyle;   // 0x40
    char pad50[0x7c - 0x50];
    uint32_t FillStyle0;                // 0x7c
    uint32_t FillStyle1;                // 0x80
    char pad84[0xcc - 0x84];
    uint8_t States;                     // 0xcc
};

// src: PC_PDB_2019 0x142265e10
void DrawingContext::BeginSolidFill(unsigned int rgba)
{
    mFillStyle.Color = rgba;
    mFillStyle.pFill = 0;
    FillStyle0 = Shapes->AddFillStyle(mFillStyle);
    FillStyle1 = 0;
    if (States & 0x10)
        EndFill();
    States |= 0x14;
}

}}
}   // namespace ns_Scaleform_GFx_DrawingContext_BeginSolidFill

// @f4 0x142265ec0  Scaleform/gfx/GFx_DrawingContext.cpp:94
namespace ns_Scaleform_GFx_DrawingContext_ChangeLineStyle {
struct DrawingContext;
struct PackedShape;

struct DrawingContext
{
    uint8_t pad0[0x38];
    PackedShape* m38;
    uint8_t pad40[0x38];
    int32_t m78;
    uint8_t pad7c[0x50];
    unsigned char mcc;
    void ChangeLineStyle(float apArg2, unsigned int apArg3, bool apArg4, unsigned int apArg5, unsigned int apArg6, unsigned int apArg7, float apArg8);
};

struct PackedShape
{
    virtual void vf0();
    virtual unsigned char vf1();
    virtual void vf2();
    virtual int vf3();
    uint8_t pad8[0x8];
    void* m10;
    char pad18[0x14];
    float m2c;
};

struct StackObj40
{
    void* m0;
    float m8;
};

extern float real_3d4ccccd;

extern "C" bool Scaleform_GFx_DrawingContext_SameLineStyle(float, float, int, unsigned char, int, uint32_t, unsigned int, float);
extern "C" void Scaleform_GFx_DrawingContext_SetLineStyle(void*, float, int, unsigned char, int, int, int, float);
extern "C" unsigned int Scaleform_Render_PathDataEncoder_WriteEndPath_ArrayDH(void*);

void DrawingContext::ChangeLineStyle(float apArg2, unsigned int apArg3, bool hinting, unsigned int scaling, unsigned int caps, unsigned int joins, float miterLimit)
{
    StackObj40 tmp;
    unsigned char hinting8 = hinting;
    int rgba = apArg3;
    if ((rgba & 0xff000000) != 0)
    {
        float lineWidth;
        lineWidth = apArg2;
        if (0.0f >= apArg2)
        {
            lineWidth = real_3d4ccccd;
        }
        if (!Scaleform_GFx_DrawingContext_SameLineStyle(0.0f, lineWidth, rgba, hinting8, scaling, caps, joins, miterLimit))
        {
            if (m38 != 0)
            {
                if (!m38->vf1())
                {
                    mcc |= -0x80;
                    if ((mcc & 8) != 0)
                    {
                        PackedShape* __restrict shapes = m38;
                        tmp.m0 = shapes->m10;
                        (&tmp.m8)[0] = shapes->m2c;
                        Scaleform_Render_PathDataEncoder_WriteEndPath_ArrayDH(&tmp);
                        (&mcc)[0] &= -9;
                    }
                    mcc &= -2;
                }
            }
            Scaleform_GFx_DrawingContext_SetLineStyle(this, lineWidth, rgba, hinting8, scaling, caps, joins, miterLimit);
        }
        return;
    }
    if (m38->vf3() != 0 && m78)
    {
        if (0 != (&m38)[0])
        {
            if (!m38->vf1())
            {
                (&mcc)[0] |= -0x80;
                if ((mcc & 8) != 0)
                {
                    PackedShape* __restrict shapes = (&m38)[0];
                    tmp.m0 = shapes->m10;
                    tmp.m8 = shapes->m2c;
                    Scaleform_Render_PathDataEncoder_WriteEndPath_ArrayDH(&tmp);
                    (&mcc)[0] &= -9;
                }
                (&mcc)[0] &= -2;
            }
        }
        mcc &= -3;
        m78 = 0;
    }
}
}   // namespace ns_Scaleform_GFx_DrawingContext_ChangeLineStyle

// @f4 0x142266080  Scaleform/gfx/GFx_DrawingContext.cpp:47
namespace ns_Scaleform_GFx_DrawingContext_Clear {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DrawingContext.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
// src: PC_PDB_2019 0x142266080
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
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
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
    virtual void    Scaleform_RefCountImpl_Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    volatile int    RefCount;
public:
    inline RefCountImplCore() : RefCount(1) { }
     virtual ~RefCountImplCore();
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
public:
     void    Scaleform_RefCountImpl_Release();
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
     void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }            void operator delete(void *p, Scaleform::MemoryHeap*) ;
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Scaleform_RefCountImpl_Release();
        pObject = &src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
};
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
}}
namespace Scaleform { namespace Render {
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};
}}
namespace Scaleform { namespace GFx {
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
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
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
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
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    ArrayDataDH(MemoryHeap* heap)
        : BaseType(), pHeap(heap) { }
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    ArrayBase()
        : Data() {}
    ArrayBase(MemoryHeap* heap)
        : Data(heap) {}
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >     BaseType;
    ArrayDH(MemoryHeap* heap) : BaseType(heap) {}
};
}
namespace Scaleform {
class String
{
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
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
    template <typename T>
    class Matrix3x4Data
    {
    public:
        static const unsigned Rows = 3;
        T   M[Rows][4];
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template<class C> struct NonlocalCloneArg;
}
    using ContextImpl::Context;
    using ContextImpl::ContextData_ImplMixin;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class EntryChange;
class Entry
{
protected:
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
public:
    inline const EntryData* GetReadOnlyDataBase() const;
};
class EntryData
{
public:
    virtual void        Destroy()                            = 0;
protected:
    UInt16      Type;
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryData*       GetData() const;
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
};
struct EntryPage : public EntryPageBase
{
    Entry           Entries[PageEntryCount];
};
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
    EntryData*      pData[PageEntryCount];
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
    MemoryHeap* GetHeap() const { return pHeap; }
private:
    MemoryHeap*       pHeap;
};
const EntryData* Entry::GetReadOnlyDataBase() const
{
    return EntryRef(this).GetData();
}
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
EntryData* EntryRef::GetData() const
{
    return pPage->pSnapshotPage->pData[Index];
}
template <class C, class B>
class ContextData_ImplMixin : public B
{
};
}}}
namespace Scaleform { namespace Render {
class StateData
{
};
class StateBag : private StateData
{
};
}}
namespace Scaleform { namespace Render {
struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};
struct ComplexFill : public RefCountBase<ComplexFill, StatRender_TreeCache_Mem>
{
};
struct FillStyleType
{
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
};
struct DashArray : public RefCountBase<DashArray, StatRender_TreeCache_Mem>
{
};
struct StrokeStyleType
{
    float               Width;
    float               Units;
    unsigned            Flags;
    float               Miter;
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
    Ptr<DashArray>      pDashes;
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    private:
        Matrix3F    M34;
    public:
        StateBag    States;
        Cxform      Cx;
        RectF    AproxLocalBounds;
        RectF    AproxParentBounds;
    };
};
class TreeNodeArray
{
public:
    enum {
        FixedStoreSize = 2,
        FirstNodeSize  = 2,
        RoundMultiple  = 4,
        RoundMask      = RoundMultiple-1
    };
    struct ArrayData
    {
        int    RefCount;
        UPInt           Size;
    };
    union  {
        TreeNode*  pNodes[FixedStoreSize];
        UPInt      pData[FixedStoreSize];
    };
    static bool       hasArrayDataBit(UPInt data)  { return (data & 1) != 0; }
    static ArrayData* toArrayData(UPInt data)      { return (ArrayData*)(data & ~(UPInt)1); }
    bool        hasArrayData() const  { return hasArrayDataBit(pData[0]); }
    ArrayData*  getArrayData() const  { return toArrayData(pData[0]); }
public:
    UPInt GetSize() const
    {
        if (!pNodes[0])
            return 0;
        if (hasArrayData())
            return getArrayData()->Size;
        return pNodes[1] ? 2 : 1;
    }
};
class TreeContainer : public TreeNode
{
public:
    class NodeData : public ContextData_ImplMixin<NodeData, TreeNode::NodeData>
    {
    public:
        TreeNodeArray Children;
    };
     inline const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
    void        Remove(UPInt index, UPInt count);
    UPInt       GetSize() const
    {
        return GetReadOnlyData()->Children.GetSize();
    }
};
}}
namespace Scaleform { namespace Render {
struct PathDataPackerTypes
{
};
template<class ContainerType> class PathDataDecoder : public PathDataPackerTypes
{
public:
    PathDataDecoder(const ContainerType& data);
private:
    const ContainerType*    Data;
};
template<class ContainerType>
PathDataDecoder<ContainerType>::PathDataDecoder(const ContainerType& data) :
    Data(&data)
{
}
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform {
namespace GFx {
class ImageCreator;
}}
namespace Scaleform { namespace Render {
template<class ContainerType> class ShapeDataPackedDecoder
{
public:
    ShapeDataPackedDecoder(const ContainerType* c, float multiplier) :
        Decoder(*c), OneOverMultiplier(1.0f / multiplier) {}
private:
    PathDataDecoder<ContainerType> Decoder;
    float OneOverMultiplier;
};
template<class ContainerType> class ShapeDataPacked : public ShapeDataInterface
{
public:
    ShapeDataPacked(ContainerType* c, unsigned startingPos, float multiplier) :
        pContainer(c), Decoder(c, multiplier), StartingPos(startingPos), Multiplier(multiplier)
    {}
private:
    ContainerType*                          pContainer;
    ShapeDataPackedDecoder<ContainerType>   Decoder;
    unsigned                                StartingPos;
    float                                   Multiplier;
    ArrayLH<FillStyleType>                  FillStyles;
    ArrayLH<StrokeStyleType>                StrokeStyles;
};
}}
namespace Scaleform { namespace GFx {
class DrawingContext : public RefCountBaseNTS<DrawingContext, StatMV_MovieClip_Mem>, public ListNode<DrawingContext>
{
public:
    typedef Render::FillStyleType       FillStyle;
    typedef Render::StrokeStyleType     LineStyle;
    typedef ArrayDH<UByte>              ContainerType;
    typedef Render::ShapeDataPacked<ContainerType> BaseShapeType;
protected:
    class PackedShape : public BaseShapeType
    {
    public:
        PackedShape(MemoryHeap* pHeap)
            : BaseShapeType(getContainerPtr(), 0, 1.0f), Container(pHeap) {}
    private:
        ContainerType* getContainerPtr() { return &Container; }
        ContainerType   Container;
    };
public:
    void    Clear();
protected:
    MemoryHeap*                     GetHeap() const { return RenContext.GetHeap(); }
protected:
    Ptr<TreeContainer>          pTreeContainer;
    Render::Context&            RenContext;
    Ptr<ImageCreator>           ImgCreator;
    Ptr<PackedShape>            Shapes;
    FillStyle                   mFillStyle;
    LineStyle                   mLineStyle;
    unsigned                    StrokeStyle;
    unsigned                    FillStyle0, FillStyle1;
    ShapePosInfo                PosInfo;
    float                       Ex, Ey;
    float                       StX, StY;
    enum
    {
        State_NewShapeFlag   = 0x01,
        State_FreshLineStyle = 0x02,
        State_FreshFillStyle = 0x04,
        State_NeedEndPath    = 0x08,
        State_NeedClosePath  = 0x10,
        State_Dirty          = 0x80
    };
    UByte                       States;
};
}}
namespace Scaleform { namespace GFx {
void DrawingContext::Clear()
{
    Shapes = *new(GetHeap()) PackedShape(GetHeap());
    States = 0;
    States |= State_NewShapeFlag;
    Ex = Ey = 0;
    StX = StY = float(1.175494351e-38F);
    FillStyle0 = FillStyle1 = StrokeStyle = 0;
    pTreeContainer->Remove(0, pTreeContainer->GetSize());
    States |= State_Dirty;
}
}}
}   // namespace ns_Scaleform_GFx_DrawingContext_Clear

// @f4 0x142266710  Scaleform/gfx/GFx_DrawingContext.cpp:292
namespace ns_Scaleform_GFx_DrawingContext_CurveTo {
struct DrawingContext;

struct DrawingContext
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
    uint8_t pad40[0x44];
    unsigned char m84; // +0x84
    uint8_t pad85[0x37];
    float mbc; // +0xbc
    float mc0; // +0xc0
    uint8_t padc4[0x8];
    unsigned char mcc; // +0xcc
    void CurveTo(float apArg2, float apArg3, float apArg4, float apArg5);
};

void Scaleform_GFx_DrawingContext_NewPath(DrawingContext*, float, float);
void Scaleform_Render_ShapeDataPacked_QuadTo_ArrayDH(void*, void*, float, float, float, float);

void DrawingContext::CurveTo(float cx, float cy, float ax, float ay)
{
    if ((mcc & 8) == 0)
    {
        Scaleform_GFx_DrawingContext_NewPath(this, mbc, mc0);
    }
    Scaleform_Render_ShapeDataPacked_QuadTo_ArrayDH(m38, &m84, cx, cy, ax, ay);
    mcc &= -3;
    mbc = ax;
    mc0 = ay;
    mcc |= -0x80;
}
}   // namespace ns_Scaleform_GFx_DrawingContext_CurveTo

// @f4 0x142266990  Scaleform/gfx/GFx_DrawingContext.cpp:256
namespace ns_Scaleform_GFx_DrawingContext_EndFill {
// Minimal stand-in for the DrawingContext layout (pack.json pdb.types).
namespace Scaleform {
namespace Render {
struct TreeContainer {};
struct ContextImpl {
    struct Context {};
};
struct ImageCreator {};
struct FillStyleType { unsigned char reserved[16]; };
struct StrokeStyleType { unsigned char reserved[40]; };
struct ShapePosInfo { unsigned char reserved[56]; };
} // namespace Render

namespace GFx {

class DrawingContext {
    unsigned char base_[32];                       // RefCountBaseNTS + ListNode bases
    Scaleform::Render::TreeContainer* pTreeContainer_;   // +0x20
    Scaleform::Render::ContextImpl::Context& RenContext_; // +0x28
    Scaleform::Render::ImageCreator* ImgCreator_;   // +0x30
    void* Shapes_;                                 // +0x38
    Scaleform::Render::FillStyleType mFillStyle_;   // +0x40
    Scaleform::Render::StrokeStyleType mLineStyle_; // +0x50
    unsigned int StrokeStyle_;                     // +0x78
    unsigned int FillStyle0_;                      // +0x7c
    unsigned int FillStyle1_;                      // +0x80
    Scaleform::Render::ShapePosInfo PosInfo_;      // +0x84

public:
    float Ex;                                      // +0xbc
    float Ey;                                      // +0xc0
    float StX;                                     // +0xc4
    float StY;                                     // +0xc8
    unsigned char States;                          // +0xcc

    void LineTo(float x, float y);                 // 0x142266e00
    void EndFill();
};

// src: PC_PDB_2019 0x142266990
void DrawingContext::EndFill()
{
    if (States & 0x10u)
    {
        States &= (unsigned char)~0x10u;
        if (Ex != StX || Ey != StY)
            LineTo(StX, StY);
    }
    StY = FLT_MIN;
    StX = FLT_MIN;
    FillStyle0_ = 0;
    FillStyle1_ = 0;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DrawingContext_EndFill

// @f4 0x142266a10  Scaleform/render/render_shapedatapacked.h:416
namespace ns_Scaleform_Render_ShapeDataPacked_EndPath_ArrayDH {
namespace Scaleform {

struct ArrayDefaultPolicy {
};

template <class T, int N, class P>
class ArrayDH {
    char mData[8];
};

namespace Render {

struct ShapeDataInterface {
    char mPad[16];
};

template <class C>
struct PathDataEncoder {
    C* pContainer;
    float Multiplier;

    unsigned int WriteEndPath();
};

template <class C>
class ShapeDataPacked : public ShapeDataInterface {
public:
    C* pContainer;
    char Decoder[16];
    unsigned int StartingPos;
    float Multiplier;

    void EndPath();
};

// src: PC_PDB_2019 0x142266a10
template <class C>
void ShapeDataPacked<C>::EndPath()
{
    PathDataEncoder<C> encoder;
    encoder.pContainer = this->pContainer;
    encoder.Multiplier = this->Multiplier;
    encoder.WriteEndPath();
}

template class ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >;

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_ShapeDataPacked_EndPath_ArrayDH

// @f4 0x142266a50  Scaleform/render/render_shapedatapacked.h:422
namespace ns_Scaleform_Render_ShapeDataPacked_EndShape_ArrayDH {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template<class T, int N> struct AllocatorDH {};

template<class T, class A, class P>
class ArrayDataBase
{
public:
    void Reserve(void const* heap, unsigned __int64 capacity);

    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void* Heap;
};

template<class T, int N, class P>
class ArrayDH : public ArrayDataBase<T, AllocatorDH<T, N>, P>
{
};

namespace Render {

template<class ArrayType>
class ShapeDataPacked
{
public:
    void* pad0;
    void* pad8;
    ArrayType* pContainer;
    void EndShape();
};

} // namespace Render
} // namespace Scaleform

template<class ArrayType>
void Scaleform::Render::ShapeDataPacked<ArrayType>::EndShape()
{
    typedef Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy> DataT;
    DataT* data = this->pContainer;
    unsigned __int64 oldSize = data->Size;
    void* heap = data->Heap;
    unsigned __int64 newSize = oldSize + 1;
    if (newSize < oldSize)
    {
        if (newSize < (data->Capacity >> 1))
            data->Reserve(heap, newSize);
    }
    else
    {
        if (newSize > data->Capacity)
            data->Reserve(heap, newSize + (newSize >> 2));
    }
    data->Size = newSize;
    unsigned char* end = data->Data + newSize - 1;
    if (end)
        *end = 0;
}

// src: PC_PDB_2019 0x142266a50
template class Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >;
}   // namespace ns_Scaleform_Render_ShapeDataPacked_EndShape_ArrayDH

// @f4 0x142266ac0  Scaleform/render/render_shapedatapacked.h:255
namespace ns_Scaleform_Render_ShapeDataPackedEncoder_EndShape_ArrayDH {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template<class T, int N> struct AllocatorDH {};

template<class T, class A, class P>
class ArrayDataBase
{
public:
    void Reserve(void const* heap, unsigned __int64 capacity);

    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void* Heap;
};

template<class T, int N, class P> class ArrayDH {};

namespace Render {

struct PathDataEncoder {
    ArrayDataBase<unsigned char, AllocatorDH<unsigned char, 2>, ArrayDefaultPolicy>* Data;
};

template<class ArrayType>
class ShapeDataPackedEncoder
{
public:
    PathDataEncoder Encoder;
    float Multiplier;
    void EndShape();
};

} // namespace Render
} // namespace Scaleform

template<class ArrayType>
void Scaleform::Render::ShapeDataPackedEncoder<ArrayType>::EndShape()
{
    typedef Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy> DataT;
    unsigned __int64 size = this->Encoder.Data->Size;
    DataT* data = this->Encoder.Data;
    void* heap = data->Heap;
    size = size + 1;
    if (size < data->Size)
    {
        if (size < (data->Capacity >> 1))
            data->Reserve(heap, size);
    }
    else
    {
        if (size > data->Capacity)
            data->Reserve(heap, size + (size >> 2));
    }
    data->Size = size;
    unsigned char* end = data->Data + size - 1;
    if (end)
        *end = 0;
}

// src: PC_PDB_2019 0x142266ac0
template class Scaleform::Render::ShapeDataPackedEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >;
}   // namespace ns_Scaleform_Render_ShapeDataPackedEncoder_EndShape_ArrayDH

// @f4 0x142266b30  Scaleform/gfx/GFx_DrawingContext.cpp:319
namespace ns_Scaleform_GFx_DrawingContext_FinishPath {
struct DrawingContext {
    uint8_t unk00[0xbc];
    float x0;
    float y0;
    float x1;
    float y1;
    uint8_t unkcc;
    void FinishPath();
};

void Scaleform_GFx_DrawingContext_LineTo(DrawingContext* object, float x1, float y1);

void DrawingContext::FinishPath()
{
    if ((unkcc & 0x10) != 0)
    {
        float x0 = this->x0;
        float x1 = this->x1;
        unkcc &= 0xef;
        if (x0 != x1 || y0 != y1)
        {
            Scaleform_GFx_DrawingContext_LineTo(this, this->x1, y1);
        }
    }
}
}   // namespace ns_Scaleform_GFx_DrawingContext_FinishPath

// @f4 0x142266b80  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_uchar(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x142266b90  Scaleform/render/render_shapedatapacked.h:443
namespace ns_Scaleform_Render_ShapeDataPacked_GetFillStyle_ArrayDH {
// src: PC_PDB_2019 0x142266b90
extern "C" void Scaleform_RefCountImpl_AddRef(void* p);
extern "C" void Scaleform_RefCountImpl_Release(void* p);

struct FillStyleType {
    unsigned int type;
    unsigned char pad[4];
    void* ptr;
};

struct ShapeDataPacked {
    unsigned char pad[0x30];
    FillStyleType* fillStyles;
    void GetFillStyle(unsigned int idx, FillStyleType* out) const;
};

void ShapeDataPacked::GetFillStyle(unsigned int idx, FillStyleType* p) const
{
    FillStyleType* src = fillStyles + (idx - 1);
    p->type = src->type;
    if (src->ptr != nullptr) {
        Scaleform_RefCountImpl_AddRef(src->ptr);
    }
    if (p->ptr != nullptr) {
        Scaleform_RefCountImpl_Release(p->ptr);
    }
    p->ptr = src->ptr;
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_GetFillStyle_ArrayDH

// @f4 0x142266be0  Scaleform/render/render_shapedatapacked.h:432
namespace ns_Scaleform_Render_ShapeDataPacked_GetFillStyleCount_ArrayDH {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    int value;
};
int Scaleform_Render_ShapeDataPacked_GetFillStyleCount_ArrayDH(const Record* record)
{
    return record->value;
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_GetFillStyleCount_ArrayDH

// @f4 0x142266bf0  Scaleform/gfx/GFx_DrawingContext.h:160
namespace ns_Scaleform_GFx_DrawingContext_GetHeap {
struct DrawingContext;
struct Context;

struct DrawingContext
{
    uint8_t pad0[0x28];
    Context* m28; // +0x28
    void* GetHeap();
};

struct Context
{
    void* pHeap; // +0x0
};


void* DrawingContext::GetHeap()
{
    return m28->pHeap;
}
}   // namespace ns_Scaleform_GFx_DrawingContext_GetHeap

// @f4 0x142266c00  Scaleform/render/Render_TreeShape.h:70
namespace ns_Scaleform_Render_TreeShape_GetShape {
namespace Scaleform
{
	namespace Render
	{
		class ShapeMeshProvider;

		namespace ContextImpl
		{
			struct EntryData
			{
				uint8_t unk00[0x90];
				ShapeMeshProvider* pShape;  // 90
			};

			struct SnapshotPage
			{
				uint8_t unk00[0x28];
				EntryData* pData[1];  // 28
			};

			class Entry;

			struct EntryPage
			{
				uint8_t unk00[0x20];
				SnapshotPage* pSnapshotPage;  // 20
				uint8_t unk28[0x10];
				// Entry entries[] follow at 38
			};

			class Entry
			{
			public:
				EntryPage* getEntryPage() const { return reinterpret_cast<EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~static_cast<uintptr_t>(0xFFF)); }
				unsigned getEntryIndex() const
				{
					const Entry* first = reinterpret_cast<const Entry*>(reinterpret_cast<const char*>(getEntryPage()) + 0x38);
					return static_cast<unsigned>(this - first);
				}
				EntryData* getDisplayData() const { return getEntryPage()->pSnapshotPage->pData[getEntryIndex()]; }

				uint8_t unk00[0x38];
			};
		}

		class TreeShape : public ContextImpl::Entry
		{
		public:
			ShapeMeshProvider* GetShape() const;
		};

		// src: PC_PDB_2019 0x142266c00
		ShapeMeshProvider* TreeShape::GetShape() const
		{
			return getDisplayData()->pShape;
		}
	}
}
}   // namespace ns_Scaleform_Render_TreeShape_GetShape

// @f4 0x142266c40  Scaleform/render/Render_ShapeMeshProvider.h:161
namespace ns_Scaleform_Render_ShapeMeshProvider_GetShapeData {
struct ShapeMeshProvider
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 hKeySet_pManager;
    unsigned __int64 hKeySet_pKeySet;
    unsigned __int64 DrawLayers_Data_Data;
    unsigned __int64 DrawLayers_Data_Size;
    unsigned __int64 DrawLayers_Data_Policy;
    unsigned __int64 FillToStyleTable_Data_Data;
    unsigned __int64 FillToStyleTable_Data_Size;
    unsigned __int64 FillToStyleTable_Data_Policy;
    unsigned __int64 pShapeData;
    unsigned __int64 GetShapeData() const;
};
unsigned __int64 ShapeMeshProvider::GetShapeData() const
{
    return pShapeData;
}
}   // namespace ns_Scaleform_Render_ShapeMeshProvider_GetShapeData

// @f4 0x142266c50  Scaleform/kernel/sf_array.h:451
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_uchar_AllocatorDH();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_uchar_AllocatorDH()
{
    return form;
}

// @f4 0x142266c60  Scaleform/render/render_shapedatapacked.h:457
namespace ns_Scaleform_Render_ShapeDataPacked_GetStartingPos_ArrayDH {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    int value;
};
int Scaleform_Render_ShapeDataPacked_GetStartingPos_ArrayDH(const Record* record)
{
    return record->value;
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_GetStartingPos_ArrayDH

// @f4 0x142266c70  Scaleform/render/render_shapedatapacked.h:449
namespace ns_Scaleform_Render_ShapeDataPacked_GetStrokeStyle_ArrayDH {
// src: PC_PDB_2019 0x142266c70
// Scaleform::Render::ShapeDataPacked<
//     Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyle
// Copies the indexed stroke style into the caller's slot.

namespace Scaleform
{

struct ArrayDefaultPolicy
{
};

template <class T, int N, class Policy>
class ArrayDH
{
};

template <class T, int N, class Policy>
class ArrayLH
{
public:
	T* m_pData;        // 0x0
	int m_size;        // 0x8
	int m_capacity;    // 0xc
	int m_allocFlags;  // 0x10
};

namespace Render
{

class FillStyleType
{
};

struct StrokeStyleType
{
public:
	StrokeStyleType& operator=(StrokeStyleType const& other);

	char m_data[40];
};

// Shared state of a shape data object.
class ShapeDataInterface
{
public:
	virtual ~ShapeDataInterface();

	int m_refCount;   // 0x8
	int m_flags;      // 0xc
};

template <class T>
class ShapeDataPackedDecoder
{
public:
	char m_state[16];
};

template <class T>
class ShapeDataPacked : public ShapeDataInterface
{
public:
	virtual void GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const;

	Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>* pContainer;   // 0x10
	ShapeDataPackedDecoder<T> Decoder;                                                 // 0x18
	unsigned int StartingPos;                                                          // 0x28
	float Multiplier;                                                                  // 0x2c
	Scaleform::ArrayLH<FillStyleType, 2, Scaleform::ArrayDefaultPolicy> FillStyles;    // 0x30
	Scaleform::ArrayLH<StrokeStyleType, 2, Scaleform::ArrayDefaultPolicy> StrokeStyles;  // 0x48
};

template <class T>
void ShapeDataPacked<T>::GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const
{
	*p = StrokeStyles.m_pData[idx - 1];
}

}   // namespace Render
}   // namespace Scaleform

template void Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyle(unsigned int idx, Scaleform::Render::StrokeStyleType* p) const;
}   // namespace ns_Scaleform_Render_ShapeDataPacked_GetStrokeStyle_ArrayDH

// @f4 0x142266c90  Scaleform/render/render_shapedatapacked.h:437
namespace ns_Scaleform_Render_ShapeDataPacked_GetStrokeStyleCount_ArrayDH {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    int value;
};
int Scaleform_Render_ShapeDataPacked_GetStrokeStyleCount_ArrayDH(const Record* record)
{
    return record->value;
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_GetStrokeStyleCount_ArrayDH

// @f4 0x142266ca0  Scaleform/render/render_shapedatapacked.h:426
namespace ns_Scaleform_Render_ShapeDataPacked_IsEmpty_ArrayDH {
namespace Scaleform
{
	struct ArrayDefaultPolicy {};

	template <class T, int SID, class SizePolicy>
	class ArrayDH
	{
	public:
		size_t GetSize() const { return Size; }
		T* Data;
		size_t Size;
		size_t Policy;
		void* pHeap;
	};

	namespace Render
	{
		template <class Container>
		class ShapeDataPacked
		{
		public:
			virtual bool IsEmpty() const;

			uint64_t unk08;          // 08
			Container* pContainer;   // 10
			uint64_t unk18;          // 18
			uint64_t unk20;          // 20
			unsigned StartPos;       // 28
		};

		// src: PC_PDB_2019 0x142266ca0
		template <>
		bool ShapeDataPacked<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::IsEmpty() const
		{
			return pContainer == 0 || pContainer->GetSize() <= StartPos;
		}
	}
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_IsEmpty_ArrayDH

// @f4 0x142266cc0  Scaleform/gfx/GFx_DrawingContext.h:123
namespace ns_Scaleform_GFx_DrawingContext_IsEmpty {
struct PackedShape
{
    virtual void unknown000() = 0;
    virtual bool unknown008() = 0;
};

struct DrawingContext
{
    uint8_t unknown000[0x38];
    PackedShape* unknown038;
    bool IsEmpty() const;
};

bool DrawingContext::IsEmpty() const
{
    PackedShape* iface = unknown038;
    if (iface != NULL)
    {
        if (!iface->unknown008())
            return false;
    }
    return true;
}
}   // namespace ns_Scaleform_GFx_DrawingContext_IsEmpty

// @f4 0x142266d10  Scaleform/render/render_shapedatapacked.h:398
namespace ns_Scaleform_Render_ShapeDataPacked_LineTo_ArrayDH {
// src: PC_PDB_2019 0x142266d10
// ShapeDataPacked::LineTo: encode a line relative to the last shape position.

extern "C" unsigned int Scaleform_Render_PathDataEncoder_WriteHLine_ArrayDH(void* encoder, unsigned int dx);
extern "C" unsigned int Scaleform_Render_PathDataEncoder_WriteVLine_ArrayDH(void* encoder, unsigned int dy);
extern "C" unsigned int Scaleform_Render_PathDataEncoder_WriteLine_ArrayDH(void* encoder, unsigned int dx, unsigned int dy);

struct Encoder
{
    void* container;
    float multiplier;
};

struct ShapePosInfo
{
    char before[0xc];
    int x;
    int y;
};

struct Shape
{
    char before[0x10];
    void* container;
    char between[0x14];
    float multiplier;
};

void Scaleform_Render_ShapeDataPacked_LineTo(Shape* self, ShapePosInfo* pos, float x, float y)
{
    Shape* shape = self;
    Encoder encoder;
    encoder.container = shape->container;
    encoder.multiplier = shape->multiplier;
    int dx = (int)(encoder.multiplier * x) - pos->x;
    int dy = (int)(encoder.multiplier * y) - pos->y;
    if (dy == 0)
        Scaleform_Render_PathDataEncoder_WriteHLine_ArrayDH(&encoder, (unsigned int)dx);
    else if (dx == 0)
        Scaleform_Render_PathDataEncoder_WriteVLine_ArrayDH(&encoder, (unsigned int)dy);
    else
        Scaleform_Render_PathDataEncoder_WriteLine_ArrayDH(&encoder, (unsigned int)dx, (unsigned int)dy);
    pos->x += dx;
    pos->y += dy;
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_LineTo_ArrayDH

// @f4 0x142266d90  Scaleform/render/render_shapedatapacked.h:210
namespace ns_Scaleform_Render_ShapeDataPackedEncoder_LineTo_ArrayDH {
// src: PC_PDB_2019 0x142266d90 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts, base classes, template arguments)
namespace Scaleform
{
    struct ArrayDefaultPolicy;

    template <class, int, class> class ArrayDH;

    namespace Render
    {
        struct ShapePosInfo
        {
            uint8_t unknown000[0x4];
            int StartX;
            int StartY;
            int LastX;
            int LastY;
        };

        enum ShapePathType
        {
        };

        struct PathDataPackerTypes
        {
        };

        template <class> class PathDataEncoder;
        template <class> class ShapeDataPackedEncoder;

        template <>
        class PathDataEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> > : public PathDataPackerTypes
        {
        public:
            // src: PC_PDB_2019 0x142268790
            unsigned WriteHLine(int x);
            // src: PC_PDB_2019 0x14226aac0
            unsigned WriteVLine(int y);
            // src: PC_PDB_2019 0x1422689e0
            unsigned WriteLine(int x, int y);

            ArrayDH<unsigned char, 2, ArrayDefaultPolicy>* Data;
        };

        template <>
        class ShapeDataPackedEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >
        {
        public:
            void LineTo(ShapePosInfo* pos, float x, float y);

            PathDataEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> > Encoder;
            float Multiplier;
        };

        void ShapeDataPackedEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::LineTo(ShapePosInfo* pos, float x,
                                                                                           float y)
        {
            int dx = int(x * Multiplier) - pos->LastX;
            int dy = int(y * Multiplier) - pos->LastY;
            if (dy == 0)
            {
                Encoder.WriteHLine(dx);
            }
            else if (dx == 0)
            {
                Encoder.WriteVLine(dy);
            }
            else
            {
                Encoder.WriteLine(dx, dy);
            }
            pos->LastX += dx;
            pos->LastY += dy;
        }
    }
}
}   // namespace ns_Scaleform_Render_ShapeDataPackedEncoder_LineTo_ArrayDH

// @f4 0x142266e00  Scaleform/gfx/GFx_DrawingContext.cpp:279
namespace ns_Scaleform_GFx_DrawingContext_LineTo {
struct DrawingContext;

struct DrawingContext
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
    uint8_t pad40[0x44];
    unsigned char m84; // +0x84
    uint8_t pad85[0x37];
    float mbc; // +0xbc
    float mc0; // +0xc0
    uint8_t padc4[0x8];
    unsigned char mcc; // +0xcc
    void LineTo(float apArg2, float apArg3);
};

void Scaleform_Render_ShapeDataPacked_LineTo(void*, void*, float, float);
void Scaleform_GFx_DrawingContext_NewPath(DrawingContext*, float, float);

void DrawingContext::LineTo(float x, float y)
{
    if ((mcc & 8) == 0)
    {
        Scaleform_GFx_DrawingContext_NewPath(this, mbc, mc0);
    }
    Scaleform_Render_ShapeDataPacked_LineTo(m38, &m84, x, y);
    mcc &= -3;
    mbc = x;
    mc0 = y;
    mcc |= -0x80;
}
}   // namespace ns_Scaleform_GFx_DrawingContext_LineTo

// @f4 0x142266e80  Scaleform/gfx/GFx_DrawingContext.cpp:263
namespace ns_Scaleform_GFx_DrawingContext_MoveTo {
// src: PC_PDB_2019 0x142266e80 (function name, class names)
// src: PDB 1.10.155 (members, helper names, layouts)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (members, constructor)
        struct ShapePosInfo
        {
            ShapePosInfo()
                : Pos(0), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
                  Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            unsigned int Pos;
            int StartX;
            int StartY;
            int LastX;
            int LastY;
            unsigned int FillBase;
            unsigned int StrokeBase;
            unsigned int NumFillBits;
            unsigned int NumStrokeBits;
            unsigned int Fill0;
            unsigned int Fill1;
            unsigned int Stroke;
            float Sfactor;
            bool Initialized;
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, MoveTo, LineTo, NewPath)
        class DrawingContext
        {
        public:
            void MoveTo(float x, float y);
            void LineTo(float x, float y);

            uint8_t unknown000[0x84];
            Render::ShapePosInfo PosInfo;
            float Ex;
            float Ey;
            float StX;
            float StY;
            unsigned char States;

        protected:
            void NewPath(float x, float y);
        };

        void DrawingContext::MoveTo(float x, float y)
        {
            Render::ShapePosInfo pos;
            PosInfo = pos;

            // 4: a fill style was just begun; 0x10: the open path still needs closing
            if (!(States & 4) && (States & 0x10) != 0 && (Ex != StX || Ey != StY))
            {
                // close the path back to its start before moving
                LineTo(StX, StY);
            }
            NewPath(x, y);
            StX = x;
            StY = y;
            States &= ~4;
        }
    }
}
}   // namespace ns_Scaleform_GFx_DrawingContext_MoveTo

// @f4 0x142267000  Scaleform/gfx/GFx_DrawingContext.cpp:305
namespace ns_Scaleform_GFx_DrawingContext_NewPath {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DrawingContext.cpp, DrawingContext::NewPath
// src: PC_PDB_2019 0x142267000

namespace Scaleform { namespace GFx {

enum
{
    State_NewShapeFlag = 0x01,
    State_NeedEndPath  = 0x08,
    State_Dirty        = 0x80
};

enum ShapePathType
{
    Shape_NewLayer = 2,
    Shape_NewPath  = 1
};

struct ShapePosInfo
{
    unsigned char Bytes[56];
};

struct PackedShape
{
    void Scaleform_Render_ShapeDataPacked_StartPath_ArrayDH(ShapePosInfo* pos, ShapePathType pathType, unsigned fillStyle0,
                       unsigned fillStyle1, unsigned strokeStyle, float x, float y);
};

class DrawingContext
{
public:
    unsigned char  Head[56];
    PackedShape*   Shapes;
    unsigned char  Mid[56];
    unsigned       StrokeStyle;
    unsigned       FillStyle0;
    unsigned       FillStyle1;
    ShapePosInfo   PosInfo;
    float          Ex;
    float          Ey;
    float          StX;
    float          StY;
    unsigned char  States;

    bool AcquirePath(bool newShapeFlag);
    void NewPath(float x, float y);
};

void DrawingContext::NewPath(float x, float y)
{
    AcquirePath((States & State_NewShapeFlag) != 0);
    if (States & State_NewShapeFlag)
        Shapes->Scaleform_Render_ShapeDataPacked_StartPath_ArrayDH(&PosInfo, Shape_NewLayer, FillStyle0, FillStyle1, StrokeStyle, x, y);
    else
        Shapes->Scaleform_Render_ShapeDataPacked_StartPath_ArrayDH(&PosInfo, Shape_NewPath, FillStyle0, FillStyle1, StrokeStyle, x, y);
    States &= ~State_NewShapeFlag;
    States |= State_NeedEndPath;
    Ex = x;
    Ey = y;
    States |= State_Dirty;
}

} }
}   // namespace ns_Scaleform_GFx_DrawingContext_NewPath

// @f4 0x1422670a0  Scaleform/gfx/GFx_DrawingContext.cpp:145
struct Inner
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual int unk18();
};

struct Outer
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Inner* inner;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    int unk78;
};

bool Scaleform_GFx_DrawingContext_NoLine(Outer* outer)
{
    if (outer->inner->unk18() && outer->unk78 != 0)
        return false;
    return true;
}

// @f4 0x1422670d0  Scaleform/kernel/sf_array.h:503
extern void Scaleform_Render_StrokeStyleType_ctor(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Render_StrokeStyleType(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_StrokeStyleType(int64_t *self,uint64_t val)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_Render_StrokeStyleType((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = *self + (self[1] * 5 + -5) * 8;
  if (value1 != 0) {
    Scaleform_Render_StrokeStyleType_ctor((uint64_t)(value1), (uint64_t)(val));
  }
  return;
}

// @f4 0x142267130  Scaleform/kernel/sf_array.h:242
extern void Scaleform_Render_StrokeStyleType_ctor(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Render_StrokeStyleType(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_StrokeStyleType(int64_t *self,uint64_t val)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_Render_StrokeStyleType((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = *self + (self[1] * 5 + -5) * 8;
  if (value1 != 0) {
    Scaleform_Render_StrokeStyleType_ctor((uint64_t)(value1), (uint64_t)(val));
  }
  return;
}

// @f4 0x142267180  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_uchar {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    template<class T, int SID>
    struct AllocatorDH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = p;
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
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x142267180
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<unsigned char, AllocatorDH<unsigned char, 2>, ArrayDefaultPolicy>::PushBack(const unsigned char& val);
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_uchar

// @f4 0x1422671f0  Scaleform/render/render_shapedatapacked.h:404
namespace ns_Scaleform_Render_ShapeDataPacked_QuadTo_ArrayDH {
struct Source {
    uint8_t unk00[0x10];
    uint64_t unk10;
    uint8_t unk18[0x14];
    float scale;
};

struct ShapePosInfo {
    uint8_t unk00[0x0c];
    int32_t x;
    int32_t y;
};

struct Local {
    uint64_t unk00;
    float scale;
};

void Scaleform_Render_PathDataEncoder_WriteQuad_ArrayDH(Local* arg, int left, int top, int right, int bottom);

void Scaleform_Render_ShapeDataPacked_QuadTo_ArrayDH(Source* source, ShapePosInfo* pos,
                   float cx, float cy, float ax, float ay)
{
    float scale = source->scale;
    Local encoder;
    encoder.scale = scale;
    encoder.unk00 = source->unk10;

    int rightDelta = (int)(scale * ax) - pos->x;
    int bottomDelta = (int)(scale * ay) - pos->y;
    int leftDelta = (int)(scale * cx) - pos->x;
    int topDelta = (int)(scale * cy) - pos->y;

    Scaleform_Render_PathDataEncoder_WriteQuad_ArrayDH(&encoder, leftDelta, topDelta, rightDelta, bottomDelta);

    pos->x += rightDelta;
    pos->y += bottomDelta;
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_QuadTo_ArrayDH

// @f4 0x142267280  Scaleform/render/render_shapedatapacked.h:222
namespace ns_Scaleform_Render_ShapeDataPackedEncoder_QuadTo_ArrayDH {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID, class SizePolicy>
class ArrayDH
{
public:
    T* Data;
    uint64_t Size;
    uint64_t Capacity;
};

namespace Render {

struct ShapePosInfo
{
    unsigned int Pos;           // 0x00
    int StartX;                 // 0x04
    int StartY;                 // 0x08
    int LastX;                  // 0x0c
    int LastY;                  // 0x10
    unsigned int FillBase;
    unsigned int StrokeBase;
    unsigned int NumFillBits;
    unsigned int NumStrokeBits;
    unsigned int Fill0;
    unsigned int Fill1;
    unsigned int Stroke;
    float Sfactor;              // 0x30
    bool Initialized;           // 0x34
};

template <class ContainerType>
class PathDataEncoder
{
public:
    unsigned int WriteQuad(int dcx, int dcy, int dax, int day);
    ContainerType* pData;
};

template <class ContainerType>
class ShapeDataPackedEncoder
{
public:
    void QuadTo(ShapePosInfo* pos, float cx, float cy, float ax, float ay);
    PathDataEncoder<ContainerType> Encoder;
    float Multiplier;
};

// src: PC_PDB_2019 0x142267280
template <>
void ShapeDataPackedEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::QuadTo(ShapePosInfo* pos, float cx, float cy, float ax, float ay)
{
    int iax = (int)(ax * Multiplier);
    int iay = (int)(ay * Multiplier);
    iax -= pos->LastX;
    iay -= pos->LastY;
    int icx = (int)(cx * Multiplier) - pos->LastX;
    int icy = (int)(cy * Multiplier) - pos->LastY;
    Encoder.WriteQuad(icx, icy, iax, iay);
    pos->LastX += iax;
    pos->LastY += iay;
}

}
}
}   // namespace ns_Scaleform_Render_ShapeDataPackedEncoder_QuadTo_ArrayDH

// @f4 0x142267930  Scaleform/render/render_shapedatapacked.h:475
namespace ns_Scaleform_Render_ShapeDataPacked_ReadEdge_ArrayDH {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void Scaleform_Render_ShapeDataPackedDecoder_ReadEdge_ArrayDH(void*);

void Scaleform_Render_ShapeDataPacked_ReadEdge_ArrayDH(Object* apArg1)
{
    Scaleform_Render_ShapeDataPackedDecoder_ReadEdge_ArrayDH(&apArg1->m18);
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_ReadEdge_ArrayDH

// @f4 0x142267940  Scaleform/render/render_shapedatapacked.h:114
namespace ns_Scaleform_Render_ShapeDataPackedDecoder_ReadEdge_ArrayDH {
namespace Scaleform {
struct ArrayDefaultPolicy;
template <class T, int Stat, class Policy> class ArrayDH;

namespace Render {
enum PathEdgeType { Edge_EndPath, Edge_LineTo, Edge_QuadTo, Edge_CubicTo };

struct ShapePosInfo {
    unsigned int Pos;
    int StartX;
    int StartY;
    int LastX;
    int LastY;
    unsigned int FillBase;
    unsigned int StrokeBase;
    unsigned int NumFillBits;
    unsigned int NumStrokeBits;
    unsigned int Fill0;
    unsigned int Fill1;
    unsigned int Stroke;
    float Sfactor;
    bool Initialized;
};

template <class Container> class PathDataDecoder {
public:
    unsigned int ReadEdge(unsigned int pos, int* edge) const;

private:
    const Container* Data;
};

template <class Container> class ShapeDataPackedDecoder {
public:
    PathEdgeType ReadEdge(ShapePosInfo* pos, float* coordinates) const;

private:
    enum PackedEdgeType { Edge_HLine, Edge_VLine, Edge_Line, Edge_Quad };

    PathDataDecoder<Container> Decoder;
    float Scale;
};

// src: PC_PDB_2019 0x142267940
template <>
PathEdgeType ShapeDataPackedDecoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::ReadEdge(
    ShapePosInfo* pos, float* coord) const {
    int tmp[5];
    pos->Pos += Decoder.ReadEdge(pos->Pos, tmp);
    switch (tmp[0]) {
    case Edge_HLine:
        pos->LastX += tmp[1];
        break;
    case Edge_VLine:
        pos->LastY += tmp[1];
        break;
    case Edge_Line:
        pos->LastX += tmp[1];
        pos->LastY += tmp[2];
        break;
    case Edge_Quad: {
        tmp[1] += pos->LastX;
        tmp[3] += pos->LastX;
        tmp[2] += pos->LastY;
        tmp[4] += pos->LastY;
        coord[0] = float(tmp[1]) * Scale;
        coord[1] = float(tmp[2]) * Scale;
        coord[2] = float(tmp[3]) * Scale;
        coord[3] = float(tmp[4]) * Scale;
        pos->LastX = tmp[3];
        pos->LastY = tmp[4];
        return Edge_QuadTo;
    }
    default:
        return Edge_EndPath;
    }
    coord[0] = float(pos->LastX) * Scale;
    coord[1] = float(pos->LastY) * Scale;
    return Edge_LineTo;
}
}
}
}   // namespace ns_Scaleform_Render_ShapeDataPackedDecoder_ReadEdge_ArrayDH

// @f4 0x142267a80  Scaleform/render/render_shapedatapacked.h:467
namespace ns_Scaleform_Render_ShapeDataPacked_ReadPathInfo_ArrayDH {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void Scaleform_Render_ShapeDataPackedDecoder_ReadPathInfo_ArrayDH(void*);

void Scaleform_Render_ShapeDataPacked_ReadPathInfo_ArrayDH(Object* apArg1)
{
    Scaleform_Render_ShapeDataPackedDecoder_ReadPathInfo_ArrayDH(&apArg1->m18);
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_ReadPathInfo_ArrayDH

// @f4 0x142267a90  Scaleform/render/render_shapedatapacked.h:93
namespace ns_Scaleform_Render_ShapeDataPackedDecoder_ReadPathInfo_ArrayDH {
// src: PC_PDB_2019 0x142267a90
// Scaleform::Render::ShapeDataPackedDecoder<Scaleform::ArrayDH<unsigned char, 2,
// Scaleform::ArrayDefaultPolicy> >::ReadPathInfo(ShapePosInfo*, float*, unsigned*)
// const, from Scaleform/GFx/GFx_DrawingContext.cpp.

namespace Scaleform {

typedef size_t        UPInt;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned      UInt32;

// Resize policy of the shape arrays. Only the capacity field is stored.
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// Array of plain data with a heap-allocated buffer.
template<class T, int SID = 0, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH
{
public:
    typedef T ValueType;

    UPInt GetSize() const { return Size; }
    T     ValueAt(UPInt index) const { return pData[index]; }

    T*         pData;
    UPInt      Size;
    SizePolicy Policy;
};

namespace Render {

enum ShapePathType
{
    Shape_EndShape = 0,
    Shape_NewPath  = 1,
    Shape_NewLayer = 2
};

struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};

struct FillStyleType;
struct StrokeStyleType;

struct PathDataPackerTypes
{
};

// Reads the packed path records out of the shape byte container.
template<class ContainerType>
class PathDataDecoder : public PathDataPackerTypes
{
public:
    PathDataDecoder(const ContainerType& data) : pData(&data) {}

    char ReadChar(unsigned pos) const
    {
        return (char)pData->ValueAt(pos);
    }

    float ReadFloat(unsigned pos) const
    {
        float v = 0;
        UInt8* p = (UInt8*)&v;
        p[0] = pData->ValueAt(pos+0);
        p[1] = pData->ValueAt(pos+1);
        p[2] = pData->ValueAt(pos+2);
        p[3] = pData->ValueAt(pos+3);
        return v;
    }

    unsigned ReadUInt15(unsigned pos, unsigned* v) const
    {
        unsigned t = UInt8(pData->ValueAt(pos));
        if (!(t & 1))
        {
            *v = t >> 1;
            return 1;
        }
        *v = (t >> 1) | (pData->ValueAt(pos+1) << 7);
        return 2;
    }

    unsigned ReadUInt30(unsigned pos, unsigned* v) const
    {
        unsigned t = UInt8(pData->ValueAt(pos));
        switch(t & 3)
        {
        case 0:
            *v = t >> 2;
            return 1;

        case 1:
            t  = t >> 2;
            *v = t | (pData->ValueAt(pos+1) << 6);
            return 2;

        case 2:
            t  = t >> 2;
            t  = t | (pData->ValueAt(pos+1) << 6);
            *v = t | (pData->ValueAt(pos+2) << 14);
            return 3;
        }
        t  = t >> 2;
        t  = t | (pData->ValueAt(pos+1) << 6);
        t  = t | (pData->ValueAt(pos+2) << 14);
        *v = t | (pData->ValueAt(pos+3) << 22);
        return 4;
    }

    unsigned ReadSInt30(unsigned pos, int* v) const;

private:
    const ContainerType* pData;
};

// Packed shape data: a byte container plus the multiplier that turns the
// stored integer coordinates into floats.
template<class ContainerType>
class ShapeDataPackedDecoder
{
    enum DataTags
    {
        Tag_EndShape = 0,
        Tag_NewPath  = 1,
        Tag_NewLayer = 2
    };

public:
    ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord,
                               unsigned* styles) const;

private:
    PathDataDecoder<ContainerType> Decoder;
    float                          OneOverMultiplier;
};

//------------------------------------------------------------------------
template<class ContainerType>
ShapePathType ShapeDataPackedDecoder<ContainerType>::ReadPathInfo(
    ShapePosInfo* pos, float* coord, unsigned* styles) const
{
    unsigned tag;
    pos->Pos += Decoder.ReadUInt15(pos->Pos, &tag);
    if (tag != Tag_EndShape)
    {
        pos->Pos += Decoder.ReadUInt30(pos->Pos, &styles[0]);
        pos->Pos += Decoder.ReadUInt30(pos->Pos, &styles[1]);
        pos->Pos += Decoder.ReadUInt30(pos->Pos, &styles[2]);
        pos->Pos += Decoder.ReadSInt30(pos->Pos, &pos->StartX);
        pos->Pos += Decoder.ReadSInt30(pos->Pos, &pos->StartY);

        pos->LastX = pos->StartX;
        pos->LastY = pos->StartY;
        coord[0] = pos->StartX * OneOverMultiplier;
        coord[1] = pos->StartY * OneOverMultiplier;
    }
    return (ShapePathType)tag;
}

template class ShapeDataPackedDecoder<
    ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >;

}} // Scaleform::Render
}   // namespace ns_Scaleform_Render_ShapeDataPackedDecoder_ReadPathInfo_ArrayDH

// @f4 0x142267d50  Scaleform/render/render_pathdatapacker.h:763
namespace ns_Scaleform_Render_PathDataDecoder_ReadRawEdge_ArrayDH {
extern "C" const unsigned char Scaleform_Render_PathDataDecoder_Sizes_ArrayDH[16];

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID, class SizePolicy>
class ArrayDH {
public:
    const T& operator[](size_t index) const { return Data[index]; }
    T* Data;
    size_t Size;
};

namespace Render {
class PathDataPackerTypes {};

template <class ContainerType>
class PathDataDecoder : public PathDataPackerTypes {
public:
    unsigned ReadRawEdge(unsigned pos, unsigned char* data) const;
    const ContainerType* Data;
};

// src: PC_PDB_2019 0x142267d50
template <>
unsigned PathDataDecoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::ReadRawEdge(unsigned pos, unsigned char* data) const
{
    unsigned i;
    data[0] = (*Data)[pos++];
    unsigned nb = Scaleform_Render_PathDataDecoder_Sizes_ArrayDH[data[0] & 0xF];
    ++data;
    for (i = 0; i < nb; ++i) {
        *data++ = (*Data)[pos++];
    }
    return nb + 1;
}
}
}
}   // namespace ns_Scaleform_Render_PathDataDecoder_ReadRawEdge_ArrayDH

// @f4 0x142267dc0  Scaleform/render/render_pathdatapacker.h:808
namespace ns_Scaleform_Render_PathDataDecoder_ReadSInt30_ArrayDH {
namespace Scaleform
{
    struct ArrayDefaultPolicy {};

    template <class T, int SID, class Policy>
    class ArrayDH
    {
    public:
        const T& operator[](unsigned int i) const { return Data[i]; }
        T* Data;
    };

    namespace Render
    {
        struct PathDataPackerTypes {};

        template <class ArrayType>
        class PathDataDecoder : public PathDataPackerTypes
        {
        public:
            unsigned int ReadSInt30(unsigned int pos, int* v) const;
            const ArrayType* Data;
        };

        // src: PC_PDB_2019 0x142267dc0
        template <class ArrayType>
        unsigned int PathDataDecoder<ArrayType>::ReadSInt30(unsigned int pos, int* v) const
        {
            const unsigned char* d = &(*Data)[0];
            int b = (signed char)d[pos];
            switch (b & 3)
            {
            case 0:
                *v = (b >> 2);
                return 1;
            case 1:
                *v = ((signed char)d[pos + 1] << 6) | ((b >> 2) & 0x3f);
                return 2;
            case 2:
                *v = ((((signed char)d[pos + 2] << 8) | d[pos + 1]) << 6) | ((b >> 2) & 0x3f);
                return 3;
            default:
                *v = (((((signed char)d[pos + 3] << 8) | d[pos + 2]) << 8 | d[pos + 1]) << 6) | ((b >> 2) & 0x3f);
                return 4;
            }
        }
    }
}

template unsigned int Scaleform::Render::PathDataDecoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::ReadSInt30(unsigned int, int*) const;
}   // namespace ns_Scaleform_Render_PathDataDecoder_ReadSInt30_ArrayDH

// @f4 0x142267e70  Scaleform/render/render_pathdatapacker.h:733
namespace ns_Scaleform_Render_PathDataDecoder_ReadUInt15_ArrayDH {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef size_t UPInt;

    class MemoryHeap;
    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH
    {
    public:
        const T& operator[](UPInt index) const { return Data.Data[index]; }

        struct
        {
            T* Data;
            UPInt Size;
            SizePolicy Policy;
            MemoryHeap* pHeap;
        } Data;
    };

    namespace Render
    {
        class PathDataPackerTypes
        {
        };

        template<class ContainerType>
        class PathDataDecoder : public PathDataPackerTypes
        {
        public:
            unsigned ReadUInt15(unsigned pos, unsigned* v) const;

            const ContainerType* Data;
        };
    }
}

// Decodes an unsigned value stored in 1-2 bytes: bit 0 of the first byte says whether a second byte follows.
// src: PC_PDB_2019 0x142267e70
template<class ContainerType>
unsigned Scaleform::Render::PathDataDecoder<ContainerType>::ReadUInt15(unsigned pos, unsigned* v) const
{
    const ContainerType& data = *Data;
    unsigned t = data[pos];
    if ((t & 1) == 0)
    {
        *v = t >> 1;
        return 1;
    }
    *v = (t >> 1) | (data[pos + 1] << 7);
    return 2;
}

template unsigned Scaleform::Render::PathDataDecoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::ReadUInt15(unsigned pos, unsigned* v) const;
}   // namespace ns_Scaleform_Render_PathDataDecoder_ReadUInt15_ArrayDH

// @f4 0x142267eb0  Scaleform/render/render_pathdatapacker.h:778
namespace ns_Scaleform_Render_PathDataDecoder_ReadUInt30 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef size_t UPInt;

    class MemoryHeap;
    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH
    {
    public:
        const T& operator[](UPInt index) const { return Data.Data[index]; }

        struct
        {
            T* Data;
            UPInt Size;
            SizePolicy Policy;
            MemoryHeap* pHeap;
        } Data;
    };

    namespace Render
    {
        class PathDataPackerTypes
        {
        };

        template<class ContainerType>
        class PathDataDecoder : public PathDataPackerTypes
        {
        public:
            unsigned ReadUInt30(unsigned pos, unsigned* v) const;

            const ContainerType* Data;
        };
    }
}

// Decodes an unsigned value stored in 1-4 bytes: the low two bits of the first byte give the extra byte count.
// src: PC_PDB_2019 0x142267eb0
template<class ContainerType>
unsigned Scaleform::Render::PathDataDecoder<ContainerType>::ReadUInt30(unsigned pos, unsigned* v) const
{
    const ContainerType& data = *Data;
    unsigned t = data[pos];
    switch (t & 3)
    {
    case 0:
        *v = t >> 2;
        return 1;
    case 1:
        *v = (t >> 2) | (data[pos + 1] << 6);
        return 2;
    case 2:
        *v = (t >> 2) | (data[pos + 1] << 6) | (data[pos + 2] << 14);
        return 3;
    }
    *v = (t >> 2) | (data[pos + 1] << 6) | (data[pos + 2] << 14) | (data[pos + 3] << 22);
    return 4;
}

template unsigned Scaleform::Render::PathDataDecoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::ReadUInt30(unsigned pos, unsigned* v) const;
}   // namespace ns_Scaleform_Render_PathDataDecoder_ReadUInt30

// @f4 0x142267f50  Scaleform/kernel/sf_list.h:49
void Scaleform_ListNode_Scaleform_GFx_DrawingContext_RemoveNode(int64_t *self)
{
  *(int64_t *)(*self + 0x18) = self[1];
  *(int64_t *)(self[1] + 0x10) = *self;
  *self = -1;
  self[1] = -1;
  return;
}

// @f4 0x142267f80  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_uchar_AllocatorDH {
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
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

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
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x142267f80
template <>
void ArrayDataBase<unsigned char, AllocatorDH<unsigned char, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<unsigned char, 2> Allocator;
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
            Data = (unsigned char*)Allocator::Realloc(Data, sizeof(unsigned char) * newCapacity);
        } else {
            Data = (unsigned char*)Allocator::Alloc(pheapAddr, sizeof(unsigned char) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_uchar_AllocatorDH

// @f4 0x142268020  Scaleform/kernel/sf_array.h:176
extern "C" void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorDH(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorDH(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_uchar_AllocatorDH(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}

// @f4 0x142268250  Scaleform/gfx/GFx_DrawingContext.cpp:153
namespace ns_Scaleform_GFx_DrawingContext_SetNewFill {
namespace Scaleform {

class RefCountVImpl;

}

void Scaleform_RefCountImpl_AddRef(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::AddRef
void Scaleform_RefCountImpl_Release(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::Release

namespace Scaleform {

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    size_t Capacity;
};

template <class T, int Stat>
struct AllocatorLH
{
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* heapAddr, size_t newSize) throw();

    T* Data;
    size_t Size;
    Policy policy;
};

template <class C>
class Ptr
{
public:
    Ptr& operator=(C* p)
    {
        if (p)
            Scaleform_RefCountImpl_AddRef(p);
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
        pObject = p;
        return *this;
    }
    C* pObject;
};

namespace Render {

struct FillStyleType
{
    FillStyleType(const FillStyleType& src) throw() : Color(src.Color)
    {
        if (src.pFill.pObject)
            Scaleform_RefCountImpl_AddRef(src.pFill.pObject);
        pFill.pObject = src.pFill.pObject;
    }

    uint32_t Color;
    Ptr<RefCountVImpl> pFill;
};

}

namespace GFx {

struct PackedShape
{
    unsigned AddFillStyle(const Render::FillStyleType& style)
    {
        FillStyles.ResizeNoConstruct(&FillStyles, FillStyles.Size + 1);
        Render::FillStyleType* p = FillStyles.Data + FillStyles.Size - 1;
        if (p)
            new (p) Render::FillStyleType(style);
        return (unsigned)FillStyles.Size;
    }
    char pad00[0x30];
    ArrayDataBase<Render::FillStyleType, AllocatorLH<Render::FillStyleType, 2>, ArrayDefaultPolicy> FillStyles;    // 0x30
};

class DrawingContext
{
public:
    unsigned int SetNewFill();

    char pad00[0x38];
    PackedShape* Shapes;                // 0x38
    Render::FillStyleType mFillStyle;   // 0x40
    char pad50[0x7c - 0x50];
    uint32_t FillStyle0;                // 0x7c
    uint32_t FillStyle1;                // 0x80
};

// src: PC_PDB_2019 0x142268250
unsigned int DrawingContext::SetNewFill()
{
    mFillStyle.Color = 0;
    mFillStyle.pFill = 0;
    FillStyle0 = Shapes->AddFillStyle(mFillStyle);
    FillStyle1 = 0;
    return FillStyle0;
}

}}
}   // namespace ns_Scaleform_GFx_DrawingContext_SetNewFill

// @f4 0x142268320  Scaleform/render/render_shapedatapacked.h:392
namespace ns_Scaleform_Render_ShapeDataPacked_StartPath_ArrayDH {
struct Object
{
    uint8_t pad0[0x10];
    void* m10;
    uint8_t pad18[0x14];
    float m2c;
};

struct ShapePosInfo
{
    uint8_t pad0[0x4];
    int m4;
    int m8;
    int mc;
    int m10;
};

struct StackObj20
{
    void* m0;
    float m8;
};

void Scaleform_Render_PathDataEncoder_WriteUInt15_ArrayDH(void*, int, int, int);
void Scaleform_Render_PathDataEncoder_WriteUInt30_ArrayDH(void*, int);
void Scaleform_Render_PathDataEncoder_WriteSInt30_ArrayDH(void*, int);

void Scaleform_Render_ShapeDataPacked_StartPath_ArrayDH(Object* apArg1, ShapePosInfo* pos, int type, int leftStyle, int rightStyle, int strokeStyle, float startX, float startY)
{
    StackObj20 encoder;
    void* value = apArg1->m10;
    encoder.m8 = apArg1->m2c;
    float value2 = apArg1->m2c;
    encoder.m0 = value;
    Scaleform_Render_PathDataEncoder_WriteUInt15_ArrayDH(&encoder, type, type, leftStyle);
    Scaleform_Render_PathDataEncoder_WriteUInt30_ArrayDH(&encoder, leftStyle);
    Scaleform_Render_PathDataEncoder_WriteUInt30_ArrayDH(&encoder, rightStyle);
    Scaleform_Render_PathDataEncoder_WriteUInt30_ArrayDH(&encoder, strokeStyle);
    int x = (int)(value2 * startX);
    pos->mc = x;
    pos->m4 = x;
    Scaleform_Render_PathDataEncoder_WriteSInt30_ArrayDH(&encoder, x);
    int y = (int)(value2 * startY);
    pos->m10 = y;
    pos->m8 = y;
    Scaleform_Render_PathDataEncoder_WriteSInt30_ArrayDH(&encoder, y);
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_StartPath_ArrayDH

// @f4 0x1422683d0  Scaleform/render/render_shapedatapacked.h:199
namespace ns_Scaleform_Render_ShapeDataPackedEncoder_StartPath_ArrayDH {
// src: PC_PDB_2019 0x1422683d0 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts, base classes, template arguments)
namespace Scaleform
{
    struct ArrayDefaultPolicy;

    template <class, int, class> class ArrayDH;

    namespace Render
    {
        struct ShapePosInfo
        {
            uint8_t unknown000[0x4];
            int StartX;
            int StartY;
            int LastX;
            int LastY;
        };

        enum ShapePathType
        {
        };

        struct PathDataPackerTypes
        {
        };

        template <class> class PathDataEncoder;
        template <class> class ShapeDataPackedEncoder;

        template <>
        class PathDataEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> > : public PathDataPackerTypes
        {
        public:
            // src: PC_PDB_2019 0x14226a5d0
            unsigned WriteUInt15(unsigned v);
            // src: PC_PDB_2019 0x14226a720
            unsigned WriteUInt30(unsigned v);
            // src: PC_PDB_2019 0x14226a220
            unsigned WriteSInt30(int v);

            ArrayDH<unsigned char, 2, ArrayDefaultPolicy>* Data;
        };

        template <>
        class ShapeDataPackedEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >
        {
        public:
            void StartPath(ShapePosInfo* pos, ShapePathType type, unsigned leftStyle, unsigned rightStyle,
                           unsigned strokeStyle, float startX, float startY);

            PathDataEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> > Encoder;
            float Multiplier;
        };

        void ShapeDataPackedEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::StartPath(
            ShapePosInfo* pos, ShapePathType type, unsigned leftStyle, unsigned rightStyle, unsigned strokeStyle,
            float startX, float startY)
        {
            Encoder.WriteUInt15(type);
            Encoder.WriteUInt30(leftStyle);
            Encoder.WriteUInt30(rightStyle);
            Encoder.WriteUInt30(strokeStyle);
            pos->StartX = pos->LastX = int(startX * Multiplier);
            Encoder.WriteSInt30(pos->StartX);
            pos->StartY = pos->LastY = int(startY * Multiplier);
            Encoder.WriteSInt30(pos->StartY);
        }
    }
}
}   // namespace ns_Scaleform_Render_ShapeDataPackedEncoder_StartPath_ArrayDH

// @f4 0x142268460  Scaleform/render/render_shapedatapacked.h:381
namespace ns_Scaleform_Render_ShapeDataPacked_UpdateFillStyle {
struct FillStyleType
{
    uint32_t Color;
    uint32_t unk04;
    void* pFill;
};

struct Container
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    FillStyleType* elements;
};

void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

void Scaleform_Render_ShapeDataPacked_UpdateFillStyle(Container* container, uint32_t index, FillStyleType* fill)
{
    uint32_t value = fill->Color;
    size_t slot = (size_t)(index - 1) * 16;
    FillStyleType* dest = (FillStyleType*)((char*)container->elements + slot);
    dest->Color = value;

    void* old = fill->pFill;
    if (old != 0)
        Scaleform_RefCountImpl_AddRef(old);

    void* replaced = dest->pFill;
    if (replaced != 0)
        Scaleform_RefCountImpl_Release(replaced);

    dest->pFill = fill->pFill;
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_UpdateFillStyle

// @f4 0x142268720  Scaleform/render/render_pathdatapacker.h:642
namespace ns_Scaleform_Render_PathDataEncoder_WriteEndPath_ArrayDH {
struct Object
{
    uint8_t* data;
    uint64_t count;
    uint64_t capacity;
    uint64_t unk18;
};

struct Holder
{
    Object* buffer;
};

void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorDH(Object* buffer, uint64_t tag, uint64_t newCapacity);

int Scaleform_Render_PathDataEncoder_WriteEndPath_ArrayDH(Holder* holder)
{
    uint64_t newCount = holder->buffer->count;
    ++newCount;
    uint64_t tag = holder->buffer->unk18;
    Object* buffer = holder->buffer;

    if (newCount < buffer->count)
    {
        if (newCount < (buffer->capacity >> 1))
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorDH(buffer, tag, newCount);
    }
    else
    {
        if (newCount > buffer->capacity)
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorDH(buffer, tag, newCount + (newCount >> 2));
    }

    uint8_t* marker = buffer->data;
    buffer->count = newCount;
    int result = 1;
    --marker;
    marker += newCount;
    if (marker)
        *marker = 0xf;
    return result;
}
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteEndPath_ArrayDH

// @f4 0x142268790  Scaleform/render/render_pathdatapacker.h:478
namespace ns_Scaleform_Render_PathDataEncoder_WriteHLine_ArrayDH {
namespace Scaleform {
    struct ArrayDefaultPolicy {
        size_t Capacity;
    };

    template <typename T, int SID>
    struct AllocatorDH {};

    template <typename T, typename Allocator, typename SizePolicy>
    struct ArrayDataBase {
        T* Data;
        size_t Size;
        SizePolicy Policy;

        void Reserve(const void* pheapAddr, size_t newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
            size_t oldSize = Size;
            if (newSize < oldSize) {
                if (newSize < Policy.Capacity / 2) {
                    Reserve(pheapAddr, newSize);
                }
            } else if (newSize > Policy.Capacity) {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }
    };

    template <typename T, typename Allocator, typename SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
        const void* pHeap;

        void PushBack(const T& val) {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            ::new (this->Data + this->Size - 1) T(val);
        }
    };

    template <typename T, int SID, typename SizePolicy>
    class ArrayDH : public ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> {};

    namespace Render {
        template <typename Container>
        class PathDataEncoder {
        public:
            Container* Data;
            unsigned int WriteHLine(int x);
            unsigned int WriteVLine(int y);
            unsigned int WriteSInt30(int v);
            unsigned int WriteUInt30(unsigned int v);
        };
    }
}

// src: PC_PDB_2019 0x142268790
template <>
unsigned int Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::WriteHLine(int x) {
    if (x >= -2048 && x <= 2047) {
        Data->PushBack(static_cast<uint8_t>(x << 4));
        Data->PushBack(static_cast<uint8_t>(x >> 4));
        return 2;
    }
    Data->PushBack(static_cast<uint8_t>((x << 4) | 1));
    Data->PushBack(static_cast<uint8_t>(x >> 4));
    Data->PushBack(static_cast<uint8_t>(x >> 12));
    Data->PushBack(static_cast<uint8_t>(x >> 20));
    return 3;
}
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteHLine_ArrayDH

// @f4 0x1422689e0  Scaleform/render/render_pathdatapacker.h:512
namespace ns_Scaleform_Render_PathDataEncoder_WriteLine_ArrayDH {
// src: PC_PDB_2019 0x1422689e0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseDH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray)
    template <class T>
    class ConstructorMov
    {
    public:
        static void Construct(void* place, const T& source) { ::new (place) T(source); }

        // destroys count elements, the last one first
        static void DestructArray(T* first, unsigned __int64 count)
        {
            T* last = first + (count - 1);
            for (unsigned __int64 done = 0; done < count; ++done)
            {
                last->~T();
                --last;
            }
        }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorDH : AllocatorBaseDH<Id>, ConstructorMov<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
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

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, member, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataDH : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }

        const MemoryHeap* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayDataDH<T, Allocation, Sizing> >
    {
    public:
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayDataDH<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        struct PathDataPackerTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteLine)
        template <>
        class PathDataEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> > : public PathDataPackerTypes
        {
        public:
            unsigned int WriteLine(int x, int y);

            ArrayDH<unsigned char, 2, ArrayDefaultPolicy>* Data;
        };


        // Appends one straight edge: a 4-bit edge code, then the two coordinates as signed values of the smallest
        // width that holds both (6, 10, 14 or 30 bits each), packed from the low bits up. Returns the number of
        // bytes written.
        unsigned int PathDataEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::WriteLine(int x, int y)
        {
            // src: PDB 1.10.155 (enumerators): masks of 2 and 6 bits
            enum
            {
                m2 = 3,
                m6 = 0x3F
            };

            // 6 bits each: edge code 4, two bytes
            if (x >= -32 && x <= 31 && y >= -32 && y <= 31)
            {
                Data->PushBack((unsigned char)((x << 4) | 4));
                Data->PushBack((unsigned char)(((x >> 4) & m2) | (y << 2)));
                return 2;
            }
            // 10 bits each: edge code 5, three bytes
            if (x >= -512 && x <= 511 && y >= -512 && y <= 511)
            {
                Data->PushBack((unsigned char)((x << 4) | 5));
                Data->PushBack((unsigned char)(((x >> 4) & m6) | (y << 6)));
                Data->PushBack((unsigned char)(y >> 2));
                return 3;
            }
            // 14 bits each: edge code 6, four bytes
            if (x >= -8192 && x <= 8191 && y >= -8192 && y <= 8191)
            {
                Data->PushBack((unsigned char)((x << 4) | 6));
                Data->PushBack((unsigned char)(x >> 4));
                Data->PushBack((unsigned char)(((x >> 12) & m2) | (y << 2)));
                Data->PushBack((unsigned char)(y >> 6));
                return 4;
            }

            // 30 bits each: edge code 7, eight bytes
            Data->PushBack((unsigned char)((x << 4) | 7));
            Data->PushBack((unsigned char)(x >> 4));
            Data->PushBack((unsigned char)(x >> 12));
            Data->PushBack((unsigned char)(x >> 20));
            Data->PushBack((unsigned char)(((x >> 28) & m2) | (y << 2)));
            Data->PushBack((unsigned char)(y >> 6));
            Data->PushBack((unsigned char)(y >> 14));
            Data->PushBack((unsigned char)(y >> 22));
            return 8;
        }
    }
}
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteLine_ArrayDH

// @f4 0x142269070  Scaleform/render/render_pathdatapacker.h:550
namespace ns_Scaleform_Render_PathDataEncoder_WriteQuad_ArrayDH {
// src: PC_PDB_2019 0x142269070 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseDH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray)
    template <class T>
    class ConstructorMov
    {
    public:
        static void Construct(void* place, const T& source) { ::new (place) T(source); }

        // destroys count elements, the last one first
        static void DestructArray(T* first, unsigned __int64 count)
        {
            T* last = first + (count - 1);
            for (unsigned __int64 done = 0; done < count; ++done)
            {
                last->~T();
                --last;
            }
        }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorDH : AllocatorBaseDH<Id>, ConstructorMov<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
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

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, member, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataDH : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }

        const MemoryHeap* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayDataDH<T, Allocation, Sizing> >
    {
    public:
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayDataDH<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        struct PathDataPackerTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteQuad)
        template <>
        class PathDataEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> > : public PathDataPackerTypes
        {
        public:
            unsigned int WriteQuad(int cx, int cy, int ax, int ay);

            ArrayDH<unsigned char, 2, ArrayDefaultPolicy>* Data;
        };

        // Appends one quadratic curve edge: a 4-bit edge code, then the control point and the anchor point as four
        // signed values of the smallest width that holds all of them (5, 7, 9, 11, 13, 15 or 31 bits each), packed
        // from the low bits up. Returns the number of bytes written.
        unsigned int PathDataEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::WriteQuad(int cx, int cy, int ax,
                                                                                               int ay)
        {
            int lowest = cx;
            int highest = cx;
            if (cy < lowest)
                lowest = cy;
            if (cy > highest)
                highest = cy;
            if (ax < lowest)
                lowest = ax;
            if (ax > highest)
                highest = ax;
            if (ay < lowest)
                lowest = ay;
            if (ay > highest)
                highest = ay;

            // src: PDB 1.10.155 (enumerators): masks of 1, 2, 3, 5, 6 and 7 bits
            enum
            {
                m1 = 1,
                m2 = 3,
                m3 = 7,
                m5 = 0x1F,
                m6 = 0x3F,
                m7 = 0x7F
            };

            // 5 bits each: edge code 8, three bytes
            if (lowest >= -16 && highest <= 15)
            {
                Data->PushBack((unsigned char)((cx << 4) | 8));
                Data->PushBack((unsigned char)(((cx >> 4) & m1) | ((cy << 1) & m6) | (ax << 6)));
                Data->PushBack((unsigned char)(((ax >> 2) & m3) | (ay << 3)));
                return 3;
            }
            // 7 bits each: edge code 9, four bytes
            if (lowest >= -64 && highest <= 63)
            {
                Data->PushBack((unsigned char)((cx << 4) | 9));
                Data->PushBack((unsigned char)(((cx >> 4) & m3) | (cy << 3)));
                Data->PushBack((unsigned char)(((cy >> 5) & m2) | (ax << 2)));
                Data->PushBack((unsigned char)(((ax >> 6) & m1) | (ay << 1)));
                return 4;
            }
            // 9 bits each: edge code 10, five bytes
            if (lowest >= -256 && highest <= 255)
            {
                Data->PushBack((unsigned char)((cx << 4) | 10));
                Data->PushBack((unsigned char)(((cx >> 4) & m5) | (cy << 5)));
                Data->PushBack((unsigned char)(((cy >> 3) & m6) | (ax << 6)));
                Data->PushBack((unsigned char)(((ax >> 2) & m7) | (ay << 7)));
                Data->PushBack((unsigned char)(ay >> 1));
                return 5;
            }
            // 11 bits each: edge code 11, six bytes
            if (lowest >= -1024 && highest <= 1023)
            {
                Data->PushBack((unsigned char)((cx << 4) | 11));
                Data->PushBack((unsigned char)(((cx >> 4) & m7) | (cy << 7)));
                Data->PushBack((unsigned char)(cy >> 1));
                Data->PushBack((unsigned char)(((cy >> 9) & m2) | (ax << 2)));
                Data->PushBack((unsigned char)(((ax >> 6) & m5) | (ay << 5)));
                Data->PushBack((unsigned char)(ay >> 3));
                return 6;
            }
            // 13 bits each: edge code 12, seven bytes
            if (lowest >= -4096 && highest <= 4095)
            {
                Data->PushBack((unsigned char)((cx << 4) | 12));
                Data->PushBack((unsigned char)(cx >> 4));
                Data->PushBack((unsigned char)(((cx >> 12) & m1) | (cy << 1)));
                Data->PushBack((unsigned char)(((cy >> 7) & m6) | (ax << 6)));
                Data->PushBack((unsigned char)(ax >> 2));
                Data->PushBack((unsigned char)(((ax >> 10) & m3) | (ay << 3)));
                Data->PushBack((unsigned char)(ay >> 5));
                return 7;
            }
            // 15 bits each: edge code 13, eight bytes
            if (lowest >= -16384 && highest <= 16383)
            {
                Data->PushBack((unsigned char)((cx << 4) | 13));
                Data->PushBack((unsigned char)(cx >> 4));
                Data->PushBack((unsigned char)(((cx >> 12) & m3) | (cy << 3)));
                Data->PushBack((unsigned char)(cy >> 5));
                Data->PushBack((unsigned char)(((cy >> 13) & m2) | (ax << 2)));
                Data->PushBack((unsigned char)(ax >> 6));
                Data->PushBack((unsigned char)(((ax >> 14) & m1) | (ay << 1)));
                Data->PushBack((unsigned char)(ay >> 7));
                return 8;
            }

            // 31 bits each: edge code 14, sixteen bytes
            Data->PushBack((unsigned char)((cx << 4) | 14));
            Data->PushBack((unsigned char)(cx >> 4));
            Data->PushBack((unsigned char)(cx >> 12));
            Data->PushBack((unsigned char)(cx >> 20));
            Data->PushBack((unsigned char)(((cx >> 28) & m3) | (cy << 3)));
            Data->PushBack((unsigned char)(cy >> 5));
            Data->PushBack((unsigned char)(cy >> 13));
            Data->PushBack((unsigned char)(cy >> 21));
            Data->PushBack((unsigned char)(((cy >> 29) & m2) | (ax << 2)));
            Data->PushBack((unsigned char)(ax >> 6));
            Data->PushBack((unsigned char)(ax >> 14));
            Data->PushBack((unsigned char)(ax >> 22));
            Data->PushBack((unsigned char)(((ax >> 30) & m1) | (ay << 1)));
            Data->PushBack((unsigned char)(ay >> 7));
            Data->PushBack((unsigned char)(ay >> 15));
            Data->PushBack((unsigned char)(ay >> 23));
            return 16;
        }
    }
}
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteQuad_ArrayDH

// @f4 0x14226a220  Scaleform/render/render_pathdatapacker.h:449
namespace ns_Scaleform_Render_PathDataEncoder_WriteSInt30_ArrayDH {
namespace Scaleform {
    struct ArrayDefaultPolicy {
        size_t Capacity;
    };

    template <typename T, int SID>
    struct AllocatorDH {};

    template <typename T, typename Allocator, typename SizePolicy>
    struct ArrayDataBase {
        T* Data;
        size_t Size;
        SizePolicy Policy;

        void Reserve(const void* pheapAddr, size_t newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
            size_t oldSize = Size;
            if (newSize < oldSize) {
                if (newSize < Policy.Capacity / 2) {
                    Reserve(pheapAddr, newSize);
                }
            } else if (newSize > Policy.Capacity) {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }
    };

    template <typename T, typename Allocator, typename SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
        const void* pHeap;

        void PushBack(const T& val) {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            ::new (this->Data + this->Size - 1) T(val);
        }
    };

    template <typename T, int SID, typename SizePolicy>
    class ArrayDH : public ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> {};

    namespace Render {
        template <typename Container>
        class PathDataEncoder {
        public:
            Container* Data;
            unsigned int WriteHLine(int x);
            unsigned int WriteVLine(int y);
            unsigned int WriteSInt30(int v);
            unsigned int WriteUInt30(unsigned int v);
        };
    }
}

// src: PC_PDB_2019 0x14226a220
template <>
unsigned int Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::WriteSInt30(int v) {
    if (v >= -32 && v <= 31) {
        Data->PushBack(static_cast<uint8_t>(v << 2));
        return 1;
    }
    if (v >= -8192 && v <= 8191) {
        Data->PushBack(static_cast<uint8_t>((v << 2) | 1));
        Data->PushBack(static_cast<uint8_t>(v >> 6));
        return 2;
    }
    if (v >= -2097152 && v <= 2097151) {
        Data->PushBack(static_cast<uint8_t>((v << 2) | 2));
        Data->PushBack(static_cast<uint8_t>(v >> 6));
        Data->PushBack(static_cast<uint8_t>(v >> 14));
        return 3;
    }
    Data->PushBack(static_cast<uint8_t>((v << 2) | 3));
    Data->PushBack(static_cast<uint8_t>(v >> 6));
    Data->PushBack(static_cast<uint8_t>(v >> 14));
    Data->PushBack(static_cast<uint8_t>(v >> 22));
    return 4;
}
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteSInt30_ArrayDH

// @f4 0x14226a5d0  Scaleform/render/render_pathdatapacker.h:391
namespace ns_Scaleform_Render_PathDataEncoder_WriteUInt15_ArrayDH {
struct ScaleformArrayData
{
    unsigned char* Data;       // 0x00
    unsigned __int64 Size;      // 0x08
    unsigned __int64 Capacity;  // 0x10
    void* Heap;                 // 0x18
};

struct PathDataEncoder
{
    ScaleformArrayData* Data;  // 0x00
};

extern "C" void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorDH(ScaleformArrayData* self, void* heap, unsigned __int64 capacity);

unsigned int Scaleform_Render_PathDataEncoder_WriteUInt15_ArrayDH(PathDataEncoder* encoder, unsigned int v)
{
    unsigned __int64 newSize = encoder->Data->Size + 1;
    ScaleformArrayData* data = encoder->Data;
    if (v <= 0x7F)
    {
        unsigned char byte = (unsigned char)(v * 2);
        void* heap = data->Heap;
        if (newSize < data->Size)
        {
            if (newSize < (data->Capacity >> 1))
                Scaleform_ArrayDataBase_Reserve_uchar_AllocatorDH(data, heap, newSize);
        }
        else
        {
            if (newSize > data->Capacity)
                Scaleform_ArrayDataBase_Reserve_uchar_AllocatorDH(data, heap, newSize + (newSize >> 2));
        }
        unsigned char* buffer = data->Data;
        data->Size = newSize;
        unsigned char* dest = &buffer[newSize - 1];
        if (dest != nullptr)
            *dest = byte;
        return 1;
    }
    unsigned char firstByte = (unsigned char)((v * 2) | 1);
    void* firstHeap = data->Heap;
    if (newSize < data->Size)
    {
        if (newSize < (data->Capacity >> 1))
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorDH(data, firstHeap, newSize);
    }
    else
    {
        if (newSize > data->Capacity)
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorDH(data, firstHeap, newSize + (newSize >> 2));
    }
    unsigned char* firstBuffer = data->Data;
    data->Size = newSize;
    unsigned char* firstDest = &firstBuffer[newSize - 1];
    if (firstDest != nullptr)
        *firstDest = firstByte;

    unsigned __int64 secondSize = encoder->Data->Size + 1;
    ScaleformArrayData* nextData = encoder->Data;
    unsigned char secondByte = (unsigned char)(v >> 7);
    void* secondHeap = nextData->Heap;
    if (secondSize < nextData->Size)
    {
        if (secondSize < (nextData->Capacity >> 1))
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorDH(nextData, secondHeap, secondSize);
    }
    else
    {
        if (secondSize > nextData->Capacity)
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorDH(nextData, secondHeap, secondSize + (secondSize >> 2));
    }
    unsigned char* secondBuffer = nextData->Data;
    nextData->Size = secondSize;
    unsigned char* secondDest = &secondBuffer[secondSize - 1];
    if (secondDest != nullptr)
        *secondDest = secondByte;
    return 2;
}
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteUInt15_ArrayDH

// @f4 0x14226a720  Scaleform/render/render_pathdatapacker.h:419
namespace ns_Scaleform_Render_PathDataEncoder_WriteUInt30_ArrayDH {
namespace Scaleform {
    struct ArrayDefaultPolicy {
        size_t Capacity;
    };

    template <typename T, int SID>
    struct AllocatorDH {};

    template <typename T, typename Allocator, typename SizePolicy>
    struct ArrayDataBase {
        T* Data;
        size_t Size;
        SizePolicy Policy;

        void Reserve(const void* pheapAddr, size_t newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
            size_t oldSize = Size;
            if (newSize < oldSize) {
                if (newSize < Policy.Capacity / 2) {
                    Reserve(pheapAddr, newSize);
                }
            } else if (newSize > Policy.Capacity) {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }
    };

    template <typename T, typename Allocator, typename SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
        const void* pHeap;

        void PushBack(const T& val) {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            ::new (this->Data + this->Size - 1) T(val);
        }
    };

    template <typename T, int SID, typename SizePolicy>
    class ArrayDH : public ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> {};

    namespace Render {
        template <typename Container>
        class PathDataEncoder {
        public:
            Container* Data;
            unsigned int WriteHLine(int x);
            unsigned int WriteVLine(int y);
            unsigned int WriteSInt30(int v);
            unsigned int WriteUInt30(unsigned int v);
        };
    }
}

// src: PC_PDB_2019 0x14226a720
template <>
unsigned int Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::WriteUInt30(unsigned int v) {
    if (v <= 63) {
        Data->PushBack(static_cast<uint8_t>(v << 2));
        return 1;
    }
    if (v <= 16383) {
        Data->PushBack(static_cast<uint8_t>((v << 2) | 1));
        Data->PushBack(static_cast<uint8_t>(v >> 6));
        return 2;
    }
    if (v <= 4194303) {
        Data->PushBack(static_cast<uint8_t>((v << 2) | 2));
        Data->PushBack(static_cast<uint8_t>(v >> 6));
        Data->PushBack(static_cast<uint8_t>(v >> 14));
        return 3;
    }
    Data->PushBack(static_cast<uint8_t>((v << 2) | 3));
    Data->PushBack(static_cast<uint8_t>(v >> 6));
    Data->PushBack(static_cast<uint8_t>(v >> 14));
    Data->PushBack(static_cast<uint8_t>(v >> 22));
    return 4;
}
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteUInt30_ArrayDH

// @f4 0x14226aac0  Scaleform/render/render_pathdatapacker.h:495
namespace ns_Scaleform_Render_PathDataEncoder_WriteVLine_ArrayDH {
namespace Scaleform {
    struct ArrayDefaultPolicy {
        size_t Capacity;
    };

    template <typename T, int SID>
    struct AllocatorDH {};

    template <typename T, typename Allocator, typename SizePolicy>
    struct ArrayDataBase {
        T* Data;
        size_t Size;
        SizePolicy Policy;

        void Reserve(const void* pheapAddr, size_t newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
            size_t oldSize = Size;
            if (newSize < oldSize) {
                if (newSize < Policy.Capacity / 2) {
                    Reserve(pheapAddr, newSize);
                }
            } else if (newSize > Policy.Capacity) {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }
    };

    template <typename T, typename Allocator, typename SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
        const void* pHeap;

        void PushBack(const T& val) {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            ::new (this->Data + this->Size - 1) T(val);
        }
    };

    template <typename T, int SID, typename SizePolicy>
    class ArrayDH : public ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> {};

    namespace Render {
        template <typename Container>
        class PathDataEncoder {
        public:
            Container* Data;
            unsigned int WriteHLine(int x);
            unsigned int WriteVLine(int y);
            unsigned int WriteSInt30(int v);
            unsigned int WriteUInt30(unsigned int v);
        };
    }
}

// src: PC_PDB_2019 0x14226aac0
template <>
unsigned int Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::WriteVLine(int y) {
    if (y >= -2048 && y <= 2047) {
        Data->PushBack(static_cast<uint8_t>((y << 4) | 2));
        Data->PushBack(static_cast<uint8_t>(y >> 4));
        return 2;
    }
    Data->PushBack(static_cast<uint8_t>((y << 4) | 3));
    Data->PushBack(static_cast<uint8_t>(y >> 4));
    Data->PushBack(static_cast<uint8_t>(y >> 12));
    Data->PushBack(static_cast<uint8_t>(y >> 20));
    return 3;
}
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteVLine_ArrayDH

// @f4 0x142b21250  Scaleform/kernel/sf_array.h:100
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_DrawingContext()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
