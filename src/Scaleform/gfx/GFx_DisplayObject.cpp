// Functions of Scaleform/gfx/GFx_DisplayObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include <atomic>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <wctype.h>
#include <string.h>
#include <new>
#include "shared/ASStringNode.h"
#include "shared/RefCounted.h"
#include "shared/AllocInfo.h"
#include "enums/Scaleform_Render.h"

// @f4 0x1421e3860  Scaleform/kernel/SF_RefCount.h:438
namespace ns_Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_TreeContainer {
struct TreeNodeStub { void* unk00; long long refCount; };
struct TreeContainerStub { void* unk00; long long refCount; };
struct TreeContainerPtrStub {
    TreeContainerStub* pObject;
};

void Scaleform_Render_ContextImpl_Entry_destroyHelper(TreeNodeStub* self);

struct NodePtrStub {
    TreeNodeStub* pObject;

    // src: PC_PDB_2019 0x1421e3860
    NodePtrStub& Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_TreeContainer(const TreeContainerPtrStub& src);
};

NodePtrStub& NodePtrStub::Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_TreeContainer(const TreeContainerPtrStub& src)
{
    if (src.pObject)
        ++src.pObject->refCount;
    TreeNodeStub* old = pObject;
    if (old && --old->refCount == 0)
        Scaleform_Render_ContextImpl_Entry_destroyHelper(old);
    pObject = (TreeNodeStub*)src.pObject;
    return *this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_TreeContainer

// @f4 0x1421e38b0  Scaleform/render/Render_Matrix4x4.h:671
void Scaleform_Render_Matrix4x4_float_MultiplyMatrix_Matrix3x4(void*);

void* Scaleform_Render_operator_mul_Matrix4x4_Matrix3x4(void* apArg1)
{
    Scaleform_Render_Matrix4x4_float_MultiplyMatrix_Matrix3x4(apArg1);
    return apArg1;
}

// @f4 0x1421e3920  Scaleform/render/Render_Matrix3x4.h:122
void Scaleform_Render_Matrix3x4_float_MultiplyMatrix(void*);

void* Scaleform_Render_Matrix3x4_float_ctor_GFx_DisplayObject(void* apArg1)
{
    Scaleform_Render_Matrix3x4_float_MultiplyMatrix(apArg1);
    return apArg1;
}

// @f4 0x1421e3ba0  Scaleform/gfx/GFx_DisplayObject.cpp:1621
namespace ns_Scaleform_GFx_DisplayObject_ctor {
// GFx::DisplayObjectBase vftables (RefCountBaseWeakSupport part, LogBase part)
extern const void* const Scaleform_GFx_DisplayObjectBase_vftable_RefCountBaseWeakSupport[];
extern const void* const Scaleform_GFx_DisplayObjectBase_vftable_LogBase[];
// GFx::DisplayObject vftables
extern const void* const Scaleform_GFx_DisplayObject_vftable_RefCountBaseWeakSupport[];
extern const void* const Scaleform_GFx_DisplayObject_vftable_LogBase[];

namespace Scaleform
{
    namespace Render
    {
        class TreeNode
        {
        public:
            void SetVisible(bool visible);
        };
    }

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    class WeakPtrProxy;

    // stand-ins without virtuals: the game's vftables here have no symbol-map names,
    // so the ctors store them by hand.
    class RefCountWeakSupportImpl
    {
    public:
        RefCountWeakSupportImpl() : RefCount(1), pWeakProxy(0) {}

        const void* const* vfptr;
        int RefCount;
        WeakPtrProxy* pWeakProxy;
    };

    namespace GFx
    {
        class ASMovieRootBase;
        class InteractiveObject;
        class CharacterHandle;

        class ResourceId
        {
        public:
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            unsigned long Id;
        };

        class LogBase
        {
        public:
            const void* const* vfptr;
        };

        class DisplayObjectBase : public RefCountWeakSupportImpl, public LogBase
        {
        public:
            enum
            {
                Mask_Visible = 0x4000,
                Mask_DisplayObject = 0x100
            };
            struct GeomDataType;
            struct PerspectiveDataType;
            struct IndirectTransformDataType;

            DisplayObjectBase(ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id)
                : pASRoot((RefCountWeakSupportImpl::vfptr = Scaleform_GFx_DisplayObjectBase_vftable_RefCountBaseWeakSupport, LogBase::vfptr = Scaleform_GFx_DisplayObjectBase_vftable_LogBase, pasRoot)), Id(id), Depth(-1), CreateFrame(0), pParent(pparent),
                  pGeomData(0), pPerspectiveData(0), pIndXFormData(0), ClipDepth(0), Flags(Mask_Visible), BlendMode(0), AvmObjOffset(0)
            {
                if (pRenNode)
                    pRenNode->SetVisible(true);
            }

            DisplayObjectBase(ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id, const void* const* vt0, const void* const* vt1)
                : pASRoot((RefCountWeakSupportImpl::vfptr = Scaleform_GFx_DisplayObjectBase_vftable_RefCountBaseWeakSupport, LogBase::vfptr = Scaleform_GFx_DisplayObjectBase_vftable_LogBase, pasRoot)), Id(id), Depth(-1), CreateFrame(0), pParent(pparent),
                  pGeomData(0), pPerspectiveData(0), pIndXFormData(0), ClipDepth(0), Flags(Mask_Visible), BlendMode(0), AvmObjOffset(0)
            {
                if (pRenNode)
                    pRenNode->SetVisible(true);
                RefCountWeakSupportImpl::vfptr = vt0;
                LogBase::vfptr = vt1;
            }

            ASMovieRootBase* pASRoot;
            ResourceId Id;
            int Depth;
            unsigned CreateFrame;
            InteractiveObject* pParent;
            float LastHitTestX;
            float LastHitTestY;
            Ptr<Render::TreeNode> pRenNode;
            GeomDataType* pGeomData;
            PerspectiveDataType* pPerspectiveData;
            IndirectTransformDataType* pIndXFormData;
            unsigned short ClipDepth;
            unsigned short Flags;
            unsigned char BlendMode;
            unsigned char AvmObjOffset;
        };

        class DisplayObject : public DisplayObjectBase
        {
        public:
            struct ScrollRectInfo;

            DisplayObject(ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id);

            Ptr<CharacterHandle> pNameHandle;
            DisplayObject* pMaskCharacter;
            ScrollRectInfo* pScrollRect;
            unsigned short Flags;
        };

        // src: PC_PDB_2019 0x1421e3ba0
        DisplayObject::DisplayObject(ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id)
            : DisplayObjectBase(pasRoot, pparent, id, Scaleform_GFx_DisplayObject_vftable_RefCountBaseWeakSupport, Scaleform_GFx_DisplayObject_vftable_LogBase)
        {
            DisplayObjectBase::Flags |= Mask_DisplayObject;
            pScrollRect = 0;
            Flags = 0xa;
            pMaskCharacter = 0;
        }
    }
}
}   // namespace ns_Scaleform_GFx_DisplayObject_ctor

// @f4 0x1421e3c60  Scaleform/gfx/GFx_DisplayObject.cpp:41
namespace ns_Scaleform_GFx_DisplayObjectBase_ctor {
extern uint8_t Scaleform_GFx_DisplayObjectBase_vftable_RefCountBaseWeakSupport;
extern uint8_t Scaleform_GFx_DisplayObjectBase_vftable_LogBase;

void Scaleform_Render_TreeNode_SetVisible(void* target, bool notify);

struct DisplayObjectBase
{
    const void* vtable;
    uint32_t type;
    uint32_t unk0c;
    void* link;
    const void* handler;
    void* owner;
    uint32_t priority;
    uint32_t index;
    uint32_t state;
    uint32_t unk34;
    void* context;
    uint64_t unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    uint32_t flags;
    uint16_t unk6c;
};

DisplayObjectBase* Scaleform_GFx_DisplayObjectBase_ctor(DisplayObjectBase* object, void* pasRoot, void* parent, const uint32_t* id)
{
    object->type = 1;
    object->link = 0;
    object->owner = pasRoot;
    object->vtable = &Scaleform_GFx_DisplayObjectBase_vftable_RefCountBaseWeakSupport;
    object->handler = &Scaleform_GFx_DisplayObjectBase_vftable_LogBase;
    object->priority = *id;
    (&object->index)[0] = 0xffffffffu;
    object->state = 0;
    object->context = parent;
    object->unk48 = 0;
    object->unk50 = 0;
    object->unk58 = 0;
    object->unk60 = 0;
    (&object->flags)[0] = 0x40000000u;
    object->unk6c = 0;
    if (object->link)
        Scaleform_Render_TreeNode_SetVisible(object->link, true);
    return object;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_ctor

// @f4 0x1421e3d50
namespace ns_Scaleform_GFx_DisplayObjectBase_IndirectTransformDataType_ctor {
struct IndirectTransformDataType
{
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
};

IndirectTransformDataType* Scaleform_GFx_DisplayObjectBase_IndirectTransformDataType_ctor(IndirectTransformDataType* matrix)
{
    memset(matrix, 0, 0x30);
    matrix->m00 = 1.0f;
    matrix->m11 = 1.0f;
    matrix->m22 = 1.0f;
    return matrix;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_IndirectTransformDataType_ctor

// @f4 0x1421e3d90  Scaleform/gfx/GFx_DisplayObject.h:191
namespace ns_Scaleform_GFx_DisplayObjectBase_PerspectiveDataType_ctor {
struct PerspectiveDataType
{
    uint64_t unk00;
    uint64_t unk08;
    float unk10;
    float unk14;
    uint64_t unk18;
    float f20;
    uint32_t pad24;
    uint32_t pad28;
    uint32_t pad2c;
    uint32_t pad30;
    float f34;
    uint32_t pad38;
    uint32_t pad3c;
    uint32_t pad40;
    uint32_t pad44;
    float f48;
};

double Scaleform_GFx_NumberUtil_NaN();

PerspectiveDataType* Scaleform_GFx_DisplayObjectBase_PerspectiveDataType_ctor(PerspectiveDataType* transform)
{
    transform->unk00 = 0;
    transform->unk08 = 0;
    memset(&transform->f20, 0, 0x30);
    transform->f20 = 1.0f;
    transform->f34 = 1.0f;
    transform->f48 = 1.0f;
    float x = (float)Scaleform_GFx_NumberUtil_NaN();
    transform->unk10 = x;
    float y = (float)Scaleform_GFx_NumberUtil_NaN();
    transform->unk14 = y;
    return transform;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_PerspectiveDataType_ctor

// @f4 0x1421e3e20
struct TransformState
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint64_t unk28;
    float values[12];
};

TransformState* Scaleform_GFx_DisplayObject_ScrollRectInfo_ctor(TransformState* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk20 = 0;
    memset(self->values, 0, sizeof(self->values));
    self->values[0] = 1.0f;
    self->values[5] = 1.0f;
    self->values[10] = 1.0f;
    return self;
}

// @f4 0x1421e3eb0  Scaleform/gfx/GFx_DisplayObject.cpp:2085
namespace ns_Scaleform_GFx_CharacterHandle_dtor {
struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct CharacterHandle
{
    uint64_t unk00;
    uint64_t unk08;
    ASStringNode* first;
    ASStringNode* second;
    ASStringNode* third;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);

void Scaleform_GFx_CharacterHandle_dtor(CharacterHandle* holder)
{
    ASStringNode* first = holder->third;
    if (--first->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(first);

    ASStringNode* second = holder->second;
    if (--second->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(second);

    ASStringNode* third = holder->first;
    if (--third->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(third);
}
}   // namespace ns_Scaleform_GFx_CharacterHandle_dtor

// @f4 0x1421e3ef0  Scaleform/gfx/GFx_DisplayObject.cpp:1630
namespace ns_Scaleform_GFx_DisplayObject_dtor {
// src: PC_PDB_2019 0x1421e3ef0

typedef unsigned __int64 UPInt;

namespace Scaleform
{
    // The interface of the process-wide heap every block is handed back to;
    // its twelfth entry (offset 0x60) is Free.
    struct HeapInterface
    {
        void* (*Entries[12])(void);
        void  (*Free)(void* self, void* p);   // +0x60
    };

    class Heap
    {
    public:
        HeapInterface* pVtbl;   // +0x00

        void Free(void* p)
        {
            pVtbl->Free(this, p);
        }
    };

    extern Heap* Scaleform_Memory_pGlobalHeap;

    inline void MemFree(void* p)
    {
        Scaleform_Memory_pGlobalHeap->Free(p);
    }

    // The reference count at the front of a Scaleform object.
    class RefCountNTSImpl
    {
    public:
        void Release() const;
    };
}

namespace Scaleform { namespace GFx {

    extern unsigned char Scaleform_GFx_DisplayObject_vftable_RefCountBaseWeakSupport[];
    extern unsigned char Scaleform_GFx_DisplayObject_vftable_LogBase[];

    // The heap block behind a Scaleform string: the text and the number of
    // strings that still point at it.
    class ASStringNode
    {
    public:
        void*    pHeap;      // +0x00
        char*    pData;      // +0x08
        UPInt    Size;       // +0x10
        unsigned RefCount;   // +0x18

        void ReleaseNode() throw();
    };

    // A string: one reference to a shared node.
    class ASString
    {
    public:
        ASStringNode* pNode;   // +0x00

        ~ASString() throw()
        {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0)
                p->ReleaseNode();
        }
    };

    class DisplayObject;

    // The record a display object shares with every other object that names
    // it: a count, the object, the name and the paths built from the name.
    class CharacterHandle
    {
    public:
        long           RefCount;       // +0x00
        DisplayObject* pCharacter;     // +0x08
        ASString       Name;           // +0x10
        ASString       OriginalName;   // +0x18
        ASString       NamePath;       // +0x20

        void Release() const throw()
        {
            CharacterHandle* self = const_cast<CharacterHandle*>(this);
            if (--self->RefCount <= 0)
            {
                self->~CharacterHandle();
                operator delete(self);
            }
        }

        static void operator delete(void* p)
        {
            MemFree(p);
        }

        ~CharacterHandle() throw()
        {
        }
    };

    // The scroll rectangle a display object clips itself to.
    class ScrollRectInfo
    {
    public:
        unsigned char    m_reserved[0x20];
        RefCountNTSImpl* pScrollRect;   // +0x20
    };

    // A counted reference to a Scaleform object.
    template <class T>
    class Ptr
    {
    public:
        T* pObject;   // +0x00

        ~Ptr() throw()
        {
            T* p = pObject;
            if (p)
                p->Release();
        }

        operator T*() const { return pObject; }
        T* operator->() const { return pObject; }
    };

    // The two polymorphic interfaces a display object begins with.
    class RefCountHelper
    {
    public:
        virtual ~RefCountHelper();

    private:
        long  RefCount;        // +0x08
        long  RefCountFlags;   // +0x0c
        void* pWeakRefSupport; // +0x10
    };

    class RefCountWeakSupport
    {
    public:
        virtual ~RefCountWeakSupport();
    };

    class ASMovieRootBase;
    class InteractiveObject;

    class __declspec(novtable) DisplayObjectBase : public RefCountHelper, public RefCountWeakSupport
    {
    public:
        DisplayObjectBase(ASMovieRootBase* pmovieRoot, InteractiveObject* piobj, int resourceId);
        virtual ~DisplayObjectBase();
        virtual void Vtbl01() = 0;
        virtual void Vtbl02() = 0;
        virtual void Vtbl03() = 0;
        virtual void Vtbl04() = 0;
        virtual void Vtbl05() = 0;
        virtual void Vtbl06() = 0;
        virtual void Vtbl07() = 0;
        virtual void Vtbl08() = 0;
        virtual void Vtbl09() = 0;
        virtual void Vtbl10() = 0;
        virtual void Vtbl11() = 0;
        virtual void Vtbl12() = 0;
        virtual void Vtbl13() = 0;
        virtual void Vtbl14() = 0;
        virtual void Vtbl15() = 0;
        virtual void Vtbl16() = 0;
        virtual void Vtbl17() = 0;
        virtual void Vtbl18() = 0;
        virtual void Vtbl19() = 0;
        virtual void Vtbl20() = 0;
        virtual void Vtbl21() = 0;
        virtual void Vtbl22() = 0;
        virtual void Vtbl23() = 0;
        virtual void Vtbl24() = 0;
        virtual void Vtbl25() = 0;
        virtual void Vtbl26() = 0;
        virtual void Vtbl27() = 0;
        virtual void Vtbl28() = 0;
        virtual void Vtbl29() = 0;
        virtual void Vtbl30() = 0;
        virtual void Vtbl31() = 0;
        virtual void Vtbl32() = 0;
        virtual void Vtbl33() = 0;
        virtual void Vtbl34() = 0;
        virtual void Vtbl35() = 0;
        virtual void Vtbl36() = 0;
        virtual void Vtbl37() = 0;
        virtual void Vtbl38() = 0;
        virtual void Vtbl39() = 0;
        virtual void Vtbl40() = 0;
        virtual void Vtbl41() = 0;
        virtual void Vtbl42() = 0;
        virtual void Vtbl43() = 0;
        virtual void Vtbl44() = 0;
        virtual void Vtbl45() = 0;
        virtual void Vtbl46() = 0;
        virtual void Vtbl47() = 0;
        virtual void Vtbl48() = 0;
        virtual void Vtbl49() = 0;
        virtual void Vtbl50() = 0;
        virtual void Vtbl51() = 0;
        virtual void Vtbl52() = 0;
        virtual void Vtbl53() = 0;
        virtual void Vtbl54() = 0;
        virtual void Vtbl55() = 0;
        virtual void Vtbl56() = 0;
        virtual void Vtbl57() = 0;
        virtual void Vtbl58() = 0;
        virtual void Vtbl59() = 0;
        virtual void Vtbl60() = 0;
        virtual void Vtbl61() = 0;
        virtual void Vtbl62() = 0;
        virtual void Vtbl63() = 0;
        virtual void Vtbl64() = 0;
        virtual void Vtbl65() = 0;
        virtual void Vtbl66() = 0;
        virtual void Vtbl67() = 0;
        virtual void Vtbl68() = 0;
        virtual void Vtbl69() = 0;
        virtual void Vtbl70() = 0;
        virtual void Vtbl71() = 0;
        virtual void Vtbl72() = 0;
        virtual void Vtbl73() = 0;
        virtual void Vtbl74() = 0;
        virtual void Vtbl75() = 0;
        virtual void Vtbl76() = 0;
        virtual void Vtbl77() = 0;
        virtual bool IsUsedAsMask() const;

    private:
        ASMovieRootBase*   pMovieRoot;         // +0x20
        int                ResourceId;         // +0x28
        int                Depth;              // +0x2c
        int                StageObjectId;      // +0x30
        InteractiveObject* pInteractiveObject; // +0x38
        void*              pGeomData;          // +0x40
        void*              pCxformData;        // +0x48
        void*              pMatrixData;        // +0x50
        void*              pIndirectData;      // +0x58
        void*              pPerspectiveData;   // +0x60
        unsigned int       Flags;              // +0x68
        unsigned char      AVMFlags;           // +0x6c
        unsigned char      AvmObjOffset;       // +0x6d
    };

    class __declspec(novtable) DisplayObject : public DisplayObjectBase
    {
    public:
        virtual ~DisplayObject() throw();

        void SetMask(DisplayObject* pmask);

    private:
        Ptr<CharacterHandle> pNameHandle;    // +0x70
        DisplayObject*       pMaskCharacter; // +0x78
        ScrollRectInfo*      pScrollRect;    // +0x80
        unsigned short       Flags;          // +0x88
    };

    // src: PC_PDB_2019 0x1421e3ef0
    DisplayObject::~DisplayObject() throw()
    {
        *(void**)this = Scaleform_GFx_DisplayObject_vftable_RefCountBaseWeakSupport;
        *(void**)((char*)this + 0x18) = Scaleform_GFx_DisplayObject_vftable_LogBase;

        if (ScrollRectInfo* pscroll = pScrollRect)
        {
            if (pscroll->pScrollRect)
                pscroll->pScrollRect->Release();
            MemFree(pscroll);
        }

        if (pMaskCharacter)
        {
            DisplayObjectBase* pbase = this;
            if (!pbase->IsUsedAsMask())
            {
                if (pMaskCharacter)
                    SetMask(0);
            }
            if (pMaskCharacter && pbase->IsUsedAsMask())
            {
                if (pMaskCharacter)
                    pMaskCharacter->SetMask(0);
            }
        }

        if (pNameHandle)
            pNameHandle->pCharacter = 0;
    }

}} // namespace Scaleform::GFx
}   // namespace ns_Scaleform_GFx_DisplayObject_dtor

// @f4 0x1421e4000  Scaleform/gfx/GFx_DisplayObject.cpp:49
namespace ns_Scaleform_GFx_DisplayObjectBase_dtor {
class Manager;
struct LocalRefCounted;

struct AvmDisplayObjBase {
    virtual void unk00(uint32_t arg) = 0;
};

struct MemoryHeap {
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
    virtual void unk60(void* arg) = 0;
};

struct TreeNode {
    uint64_t unk00;
    uint64_t refCount;
};

struct DisplayObjectBase {
    void* unk00;
    uint8_t unk08[0x10];
    void* unk18;
    uint8_t unk20[0x28];
    TreeNode* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    uint8_t unk68[5];
    uint8_t selector;
};

extern uint8_t Scaleform_GFx_DisplayObjectBase_vftable_RefCountBaseWeakSupport;
extern uint8_t Scaleform_GFx_DisplayObjectBase_vftable_LogBase;
extern void* Scaleform_GFx_LogBase_Scaleform_GFx_DisplayObjectBase_vftable;
extern Manager* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_ContextImpl_Entry_destroyHelper(LocalRefCounted*);
void Scaleform_RefCountWeakSupportImpl_dtor(DisplayObjectBase* obj);

void Scaleform_GFx_DisplayObjectBase_dtor(DisplayObjectBase* obj)
{
    void* first = obj->unk50;
    obj->unk00 = &Scaleform_GFx_DisplayObjectBase_vftable_RefCountBaseWeakSupport;
    obj->unk18 = &Scaleform_GFx_DisplayObjectBase_vftable_LogBase;

    if (first)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(first);

    if (obj->unk58)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(obj->unk58);

    if (obj->unk60)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(obj->unk60);

    uint8_t index = obj->selector;
    if (index)
    {
        uint32_t* slot = reinterpret_cast<uint32_t*>(obj) + index;
        reinterpret_cast<AvmDisplayObjBase*>(slot)->unk00(0);
    }

    TreeNode* ref = obj->unk48;
    if (ref)
    {
        if (--ref->refCount == 0)
            Scaleform_Render_ContextImpl_Entry_destroyHelper(reinterpret_cast<LocalRefCounted*>(ref));
    }

    obj->unk18 = &Scaleform_GFx_LogBase_Scaleform_GFx_DisplayObjectBase_vftable;
    Scaleform_RefCountWeakSupportImpl_dtor(obj);
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_dtor

// @f4 0x1421e40c0  Scaleform/kernel/sf_memory.h:238
namespace ns_Scaleform_NewOverrideBase_322_operator_new {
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

void Scaleform_NewOverrideBase_322_operator_new(void* sz, void* adr)
{
    int tmp;
    tmp = 0x142;
    Scaleform_Memory_pGlobalHeap->vf14(adr, sz, &tmp);
}
}   // namespace ns_Scaleform_NewOverrideBase_322_operator_new

// @f4 0x1421e4130  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_CharacterHandle_operator_assign_GFx_DisplayObject {
namespace Scaleform
{
namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int32_t RefCount;
    uint32_t HashFlags;
};
}
}

void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform::GFx::ASStringNode* node);

namespace Scaleform
{
struct MemoryHeap
{
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused0A();
    virtual void Unused0B();
    virtual void Free(void* memory);
};

namespace GFx
{
struct ASString
{
    ASStringNode* pNode;

    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
};

struct CharacterHandle
{
    int32_t RefCount;
    uint32_t Flags;
    void* pCharacter;
    ASString Name;
    ASString NamePath;
    ASString OriginalName;

    void Release();
};
}

template <class T>
class Ptr
{
public:
    T* pObject;
    const Ptr<T>& operator=(T& src);
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

inline void Scaleform::GFx::CharacterHandle::Release()
{
    if (--RefCount <= 0)
    {
        OriginalName.Release();
        NamePath.Release();
        Name.Release();
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
}

const Scaleform::Ptr<Scaleform::GFx::CharacterHandle>& Scaleform::Ptr<Scaleform::GFx::CharacterHandle>::operator=(
    Scaleform::GFx::CharacterHandle& src)
{
    if (pObject)
        pObject->Release();
    pObject = &src;
    return *this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_CharacterHandle_operator_assign_GFx_DisplayObject

// @f4 0x1421e4360
namespace ns_Scaleform_GFx_LogBase_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_GFx_LogBase_Scaleform_GFx_DisplayObjectBase_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Scaleform_GFx_LogBase_scalar_deleting_dtor(UnkObject *object, unsigned char flags)
{
    object->vftable = &Scaleform_GFx_LogBase_Scaleform_GFx_DisplayObjectBase_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_LogBase_scalar_deleting_dtor

// @f4 0x1421e4390
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountWeakSupportImpl {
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
void Scaleform_RefCountWeakSupportImpl_dtor(void*, int);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountWeakSupportImpl(void* apArg1, int apArg2)
{
    Scaleform_RefCountWeakSupportImpl_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountWeakSupportImpl

// @f4 0x1421e43d0
namespace ns_Scaleform_RefCountBaseWeakSupport_scalar_deleting_dtor {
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
void Scaleform_RefCountWeakSupportImpl_dtor(void*, int);

void* Scaleform_RefCountBaseWeakSupport_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountWeakSupportImpl_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseWeakSupport_scalar_deleting_dtor

// @f4 0x1421e4410
namespace ns_Scaleform_GFx_DisplayObject_scalar_deleting_dtor {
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
void Scaleform_GFx_DisplayObject_dtor(void*, int);

void* Scaleform_GFx_DisplayObject_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_DisplayObject_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_scalar_deleting_dtor

// @f4 0x1421e4450
namespace ns_Scaleform_GFx_DisplayObjectBase_scalar_deleting_dtor {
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
void Scaleform_GFx_DisplayObjectBase_dtor(void*, int);

void* Scaleform_GFx_DisplayObjectBase_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_DisplayObjectBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_scalar_deleting_dtor

// @f4 0x1421e4490
namespace ns_Scaleform_GFx_DisplayObject_ScrollRectInfo_scalar_deleting_dtor {
struct ScrollRectInfo;
struct MemoryHeap;

struct ScrollRectInfo
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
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
void Scaleform_RefCountNTSImpl_Release(void*, int);

void* Scaleform_GFx_DisplayObject_ScrollRectInfo_scalar_deleting_dtor(ScrollRectInfo* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m20, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_ScrollRectInfo_scalar_deleting_dtor

// @f4 0x1421e44e0  Scaleform/gfx/GFx_DisplayObject.cpp:905
namespace ns_Scaleform_GFx_ASCharacter_MatrixScaleAndRotate2x2 {
namespace Scaleform { namespace Render {

template <class T>
class Matrix2x4
{
public:
    T M[2][4];
};

}}

namespace Scaleform { namespace GFx {

// src: PC_PDB_2019 0x1421e44e0
void ASCharacter_MatrixScaleAndRotate2x2(Render::Matrix2x4<float>& m, float sx, float sy, float radians)
{
    float cosVal = cosf(radians);
    float sinVal = sinf(radians);
    float a = m.M[0][0], b = m.M[0][1], c = m.M[1][0], d = m.M[1][1];
    m.M[0][0] = sx * (a * cosVal - c * sinVal);
    m.M[0][1] = sy * (b * cosVal - d * sinVal);
    m.M[1][0] = sx * (a * sinVal + c * cosVal);
    m.M[1][1] = sy * (b * sinVal + d * cosVal);
}

}}
}   // namespace ns_Scaleform_GFx_ASCharacter_MatrixScaleAndRotate2x2

// @f4 0x1421e4670  Scaleform/gfx/GFx_DisplayObject.cpp:578
namespace ns_Scaleform_GFx_DisplayObjectBase_BindAvmObj {
struct DisplayObjectBase
{
    uint8_t unk00[0x6d];
    uint8_t count;
    void BindAvmObj(uint8_t* end);
};

void DisplayObjectBase::BindAvmObj(uint8_t* p)
{
    uint8_t* start = (uint8_t*)this;
    uint64_t diff = (uint64_t)(p - start) + 3;
    count = (uint8_t)(diff >> 2);
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_BindAvmObj

// @f4 0x1421e4680  Scaleform/gfx/GFx_DisplayObject.cpp:2097
namespace ns_Scaleform_GFx_CharacterHandle_ChangeName {
struct HeapObj {
    void** vtbl;
    void Free(void* p) {
        typedef void (*Fn)(HeapObj*, void*);
        ((Fn)vtbl[0x60 / 8])(this, p);
    }
};

struct ASStringNode {
    const char* data;
    void* mgr;
    uint64_t pad10;
    int32_t refCount;
};

struct ASString {
    ASStringNode* node;
    void* GetMgr() const { return node->mgr; }
};

struct SFStringData {
    uint64_t size;
    std::atomic<long> refCount;
    char data[1];
};

struct SFString {
    uintptr_t heapBits;
    SFStringData* GetData() const { return (SFStringData*)(heapBits & ~3ull); }
};

struct ASMovieRootBase {
    uint8_t pad0[0x20];
    uint8_t flag20;
};

struct DisplayObject {
    uint8_t pad0[0x20];
    ASMovieRootBase* info20;
    uint8_t pad28[0x45];
    uint8_t off6D;
};

struct VObj {
    void** vtbl;
    void GetPath(SFString* out) {
        typedef void (*Fn)(VObj*, SFString*);
        ((Fn)vtbl[0x30 / 8])(this, out);
    }
};

struct CharacterHandle {
    uint8_t pad0[0x10];
    ASStringNode* str10;
    ASStringNode* str18;
};

extern "C" {
extern char str_empty_2[];
extern HeapObj* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode*);
void Scaleform_String_ctor_SF_String_2(SFString*);
void Scaleform_String_AppendString_char(SFString*, const char*, int64_t);
ASStringNode* Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(void*, const char*, size_t);
}

extern "C" void Scaleform_GFx_CharacterHandle_ChangeName(CharacterHandle* self, ASString* name, DisplayObject* pparent) {
    ASStringNode* newNode = name->node;
    ++newNode->refCount;
    ASStringNode* oldNode = self->str10;
    if (--oldNode->refCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(oldNode);
    }
    self->str10 = newNode;

    if (pparent && pparent->info20->flag20 == 1) {
        SFString tmp;
        Scaleform_String_ctor_SF_String_2(&tmp);
        uint8_t off = pparent->off6D;
        if (off != 0) {
            VObj* v = (VObj*)((uint32_t*)pparent + off);
            v->GetPath(&tmp);
        }
        Scaleform_String_AppendString_char(&tmp, str_empty_2, -1);
        Scaleform_String_AppendString_char(&tmp, self->str10->data, -1);

        SFStringData* d = tmp.GetData();
        ASStringNode* created = Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(name->GetMgr(), d->data, d->size & 0x7fffffffffffffffull);
        created->refCount += 2;
        ASStringNode* old18 = self->str18;
        if (--old18->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old18);
        }
        self->str18 = created;
        if (--created->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(created);
        }

        SFStringData* d2 = tmp.GetData();
        if (d2->refCount.fetch_sub(1) - 1 == 0) {
            Scaleform_Memory_pGlobalHeap->Free(d2);
        }
    }
}
}   // namespace ns_Scaleform_GFx_CharacterHandle_ChangeName

// @f4 0x1421e47e0  Scaleform/gfx/GFx_DisplayObject.cpp:615
namespace ns_Scaleform_GFx_DisplayObjectBase_Clear3D {
// src: PC_PDB_2019 0x1421e47e0
extern __m128 xmm_0000000000000000000000003f800000; // identity row 0
extern __m128 xmm_00000000000000003f80000000000000; // identity row 1

namespace Scaleform {
namespace Render {
template <class T> class Matrix2x4
{
public:
    __m128 M0;
    __m128 M1;
    Matrix2x4() : M0(xmm_0000000000000000000000003f800000), M1(xmm_00000000000000003f80000000000000) {}
};
class TreeNode
{
public:
    void Clear3D();
};
}
namespace GFx {

class DisplayObjectBase
{
public:
    struct GeomDataType
    {
        int X, Y;
        double XScale, YScale;
        double Rotation;
        Render::Matrix2x4<float> OrigMatrix;
        double Z;
        double ZScale;
        double XRotation;
        double YRotation;
        GeomDataType()
        {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0;
            Z = 0;
            ZScale = 100.0;
            XRotation = YRotation = 0;
        }
    };

    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void SetDirtyFlag3D(); // slot 12 (+0x60)

    char pad08[0x30];
    DisplayObjectBase* pParent;      // +0x38
    char pad40[8];
    Render::TreeNode* pRenNode;      // +0x48

    void SetGeomData(const GeomDataType& gd);
    void Clear3D(bool bInherit);
};

void DisplayObjectBase::Clear3D(bool bInherit)
{
    if (bInherit && pParent)
        pParent->Clear3D(bInherit);
    {
        GeomDataType geomData;
        SetGeomData(geomData);
    }
    if (pRenNode)
        pRenNode->Clear3D();
    SetDirtyFlag3D();
}

}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_Clear3D

// @f4 0x1421e4890  Scaleform/gfx/GFx_DisplayObject.cpp:327
extern void Scaleform_Render_TreeNode_ClearProjectionMatrix3D(uint64_t);
extern uint64_t Scaleform_GFx_DisplayObjectBase_GetRenderNode(void);

void Scaleform_GFx_DisplayObjectBase_ClearProjectionMatrix3D(void)
{
  uint64_t renderNode;

  renderNode = Scaleform_GFx_DisplayObjectBase_GetRenderNode();
  Scaleform_Render_TreeNode_ClearProjectionMatrix3D((uint64_t)(renderNode));
  return;
}

// @f4 0x1421e48b0  Scaleform/gfx/GFx_DisplayObject.cpp:285
extern void Scaleform_Render_TreeNode_ClearViewMatrix3D(uint64_t);
extern uint64_t Scaleform_GFx_DisplayObjectBase_GetRenderNode(void);

void Scaleform_GFx_DisplayObjectBase_ClearViewMatrix3D(void)
{
  uint64_t renderNode;

  renderNode = Scaleform_GFx_DisplayObjectBase_GetRenderNode();
  Scaleform_Render_TreeNode_ClearViewMatrix3D((uint64_t)(renderNode));
  return;
}

// @f4 0x1421e5320  Scaleform/gfx/GFx_DisplayObject.cpp:1661
namespace ns_Scaleform_GFx_DisplayObject_CreateNewInstanceName {

void __fastcall Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* pNode);  // ASStringNode::ReleaseNode // src: PDB 1.10.155

// Reference counted handle on a string node. // src: PDB 1.10.155
struct ASString {
    ASStringNode* pNode;  // 0x00
};

struct MovieImpl;

// Builds a fresh instance name into the string and returns it. // src: PDB 1.10.155
ASString* __fastcall Scaleform_GFx_MovieImpl_CreateNewInstanceName(MovieImpl* pMovieImpl, ASString* result);

// ActionScript side of the player; carries the movie it serves at 0x10. // src: PDB 1.10.155
struct ASMovieRootBase {
    void* __vftable;         // 0x00
    void* pUnk08;            // 0x08
    MovieImpl* pMovieImpl;   // 0x10
};

// Character base; pASRoot lives at 0x20. // src: PDB 1.10.155
struct DisplayObjectBase {
    void* __vftable;          // 0x00
    void* pUnk08;             // 0x08
    void* pUnk10;             // 0x10
    void* pUnk18;             // 0x18
    ASMovieRootBase* pASRoot; // 0x20
};

struct DisplayObject : DisplayObjectBase {
    // src: PC_PDB_2019 0x1421e5320
    ASString* __fastcall CreateNewInstanceName(ASString* result) const;
};

ASString* __fastcall DisplayObject::CreateNewInstanceName(ASString* result) const
{
    ASString tempName;
    ASMovieRootBase* pRoot = pASRoot;
    MovieImpl* pMovieImpl = pRoot->pMovieImpl;
    ASString* pName = Scaleform_GFx_MovieImpl_CreateNewInstanceName(pMovieImpl, &tempName);

    ASStringNode* pNode = pName->pNode;
    result->pNode = pNode;
    ++pNode->RefCount;

    ASStringNode* pTemp = tempName.pNode;
    if (--pTemp->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(pTemp);

    return result;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_CreateNewInstanceName

// @f4 0x1421e5530  Scaleform/gfx/GFx_DisplayObject.cpp:1603
extern void Scaleform_Render_ContextImpl_Entry_destroyHelper(uint64_t);
extern void Scaleform_Render_TreeNode_DisableBatching(uint64_t, uint64_t);
extern uint64_t Scaleform_GFx_DisplayObjectBase_GetRenderNode(void);

void Scaleform_GFx_DisplayObjectBase_DisableBatching(uint64_t self,uint8_t b)
{
  int64_t *value1;
  int64_t renderNode;

  renderNode = Scaleform_GFx_DisplayObjectBase_GetRenderNode();
  if (renderNode != 0) {
    *(int64_t *)(renderNode + 8) = *(int64_t *)(renderNode + 8) + 1;
  }
  Scaleform_Render_TreeNode_DisableBatching((uint64_t)(renderNode), (uint64_t)(b));
  if (renderNode != 0) {
    value1 = (int64_t *)(renderNode + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_ContextImpl_Entry_destroyHelper((uint64_t)(renderNode));
    }
  }
  return;
}

// @f4 0x1421e55e0  Scaleform/gfx/GFx_DisplayObject.cpp:896
namespace ns_Scaleform_GFx_DisplayObjectBase_EnsureGeomDataCreated {
namespace Scaleform {
namespace Render { class TreeNode; }
namespace GFx {
class ASMovieRootBase;
class InteractiveObject;
class DisplayObjectBase {
public:
    struct GeomDataType {
        int X, Y;
        double XScale, YScale, Rotation;
        __m128 matrixRow0, matrixRow1;
        double Z, ZScale, XRotation, YRotation;

        GeomDataType()
            : matrixRow0(_mm_setr_ps(1, 0, 0, 0)), matrixRow1(_mm_setr_ps(0, 1, 0, 0))
        {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0;
            Z = 0;
            ZScale = 100.0;
            XRotation = YRotation = 0;
        }
    };

    GeomDataType& GetGeomData(GeomDataType& data) const;
    void* weakSupportVTable;
    int refCount;
    void* weakProxy;
    void* logVTable;
    ASMovieRootBase* pASRoot;
    unsigned Id;
    int Depth;
    unsigned CreateFrame;
    InteractiveObject* pParent;
    float LastHitTestX, LastHitTestY;
    Render::TreeNode* pRenNode;
    GeomDataType* pGeomData;

    void SetGeomData(const GeomDataType& data);
    void EnsureGeomDataCreated();
};

// src: PC_PDB_2019 0x1421e55e0
void DisplayObjectBase::EnsureGeomDataCreated()
{
    if (!pGeomData) {
        GeomDataType geomData;
        SetGeomData(GetGeomData(geomData));
    }
}
}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_EnsureGeomDataCreated

// @f4 0x1421e5660  Scaleform/gfx/GFx_DisplayObject.cpp:1382
namespace ns_Scaleform_GFx_DisplayObjectBase_FindMovieImpl {
namespace Scaleform
{
namespace GFx
{
class MovieImpl;

class ASMovieRootBase
{
public:
    void* m_vtable;          // +0x00
    unsigned long m_refCount; // +0x08
    MovieImpl* pMovieImpl;   // +0x10
};

class DisplayObjectBase
{
public:
    MovieImpl* FindMovieImpl() const;

    unsigned char m_base_0000[0x20];    // engine base classes
    ASMovieRootBase* pASRoot;           // +0x20
    unsigned char m_identity[0x10];     // +0x28: ResourceId, Depth, CreateFrame
    DisplayObjectBase* pParentChar;     // +0x38
    float LastHitTestX;                 // +0x40
    float LastHitTestY;                 // +0x44
    void* pRenNode;                     // +0x48
    void* pGeomData;                    // +0x50
    void* pPerspectiveData;             // +0x58
    void* pIndXFormData;                // +0x60
    unsigned short ClipDepth;           // +0x68
    unsigned short Flags;               // +0x6a
};

// src: PC_PDB_2019 0x1421e5660
MovieImpl* DisplayObjectBase::FindMovieImpl() const
{
    const DisplayObjectBase* pObject = this;
    while (pObject)
    {
        const bool bHasMovie = ((pObject->Flags >> 7) & 1) != 0;
        if (bHasMovie)
            return pObject->pASRoot->pMovieImpl;
        pObject = pObject->pParentChar;
    }
    return nullptr;
}
}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_FindMovieImpl

// @f4 0x1421e5690  Scaleform/gfx/GFx_PlayerImpl.h:1596
namespace ns_Scaleform_GFx_MovieImpl_FindTarget {
struct MovieImpl;
struct ASMovieRootBase;

struct MovieImpl
{
    uint8_t pad0[0x18];
    ASMovieRootBase* m18; // +0x18
    void FindTarget();
};

struct ASMovieRootBase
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


void MovieImpl::FindTarget()
{
    m18->vf8();
}
}   // namespace ns_Scaleform_GFx_MovieImpl_FindTarget

// @f4 0x1421e56a0  Scaleform/gfx/GFx_DisplayObject.cpp:2125
namespace ns_Scaleform_GFx_CharacterHandle_ForceResolveCharacter {
struct MovieImpl;
struct ASMovieRootBase;
struct CharacterHandle;

struct MovieImpl
{
    uint8_t pad0[0x18];
    ASMovieRootBase* m18; // +0x18
};

struct ASMovieRootBase
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8(void*, void*);
};

struct CharacterHandle
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void ForceResolveCharacter(MovieImpl* apArg2);
};


void CharacterHandle::ForceResolveCharacter(MovieImpl* proot)
{
    proot->m18->vf8(&m18, this);
}
}   // namespace ns_Scaleform_GFx_CharacterHandle_ForceResolveCharacter

// @f4 0x1421e56c0  Scaleform/gfx/GFx_DisplayObject.h:880
namespace ns_Scaleform_GFx_DisplayObject_GetAVMVersion {
// src: PC_PDB_2019 0x1421e56c0

namespace Scaleform
{
    namespace GFx
    {
        // The AVM object of a display object: its AVM version byte sits at 0x20.
        class AvmObj
        {
        public:
            uint8_t m_reserved[0x20];
            uint8_t AVMVersion;
        };

        // A display object; the AVM object pointer sits at 0x20.
        class DisplayObject
        {
        public:
            int GetAVMVersion() const;

        private:
            uint8_t m_reserved[0x20];
            AvmObj* pAvmObj;
        };

        // src: PC_PDB_2019 0x1421e56c0
        int DisplayObject::GetAVMVersion() const
        {
            return pAvmObj->AVMVersion;
        }
    }
}
}   // namespace ns_Scaleform_GFx_DisplayObject_GetAVMVersion

// @f4 0x1421e56d0  Scaleform/gfx/GFx_DisplayObject.cpp:1754
namespace ns_Scaleform_GFx_DisplayObject_GetAbsolutePath {
// src: PC_PDB_2019 0x1421e56d0

namespace Scaleform {

class String;

namespace GFx {

class ASMovieRootBase;
class InteractiveObject;

// Interface of the AVM (ActionScript) implementation a display object carries.
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual void Destroy();
    virtual void SetVisible(bool visible);
    virtual void SetX(double x);
    virtual void SetY(double y);
    virtual void SetAlpha(double alpha);
    virtual char const* GetAbsolutePath(String* ppath) const;
};

// Reference counting shared by display objects.
class RefCountHelper
{
public:
    virtual ~RefCountHelper();

private:
    long  RefCount;        // 0x08
    long  RefCountFlags;   // 0x0c
    void* pWeakRefSupport; // 0x10
};

// Support for weak references to display objects.
class RefCountWeakSupport
{
public:
    virtual ~RefCountWeakSupport();
};

class DisplayObjectBase : public RefCountHelper, public RefCountWeakSupport
{
public:
    DisplayObjectBase(ASMovieRootBase* pmovieRoot, InteractiveObject* piobj, int resourceId);
    virtual ~DisplayObjectBase();

    // The AVM implementation this object carries: BindAvmObj() stores its
    // distance from the start of the object in AvmObjOffset, in units of
    // four bytes.
    AvmDisplayObjBase* GetAvmObj() const
    {
        return (AvmDisplayObjBase*)((unsigned int*)this + AvmObjOffset);
    }
    bool HasAvmObj() const
    {
        return AvmObjOffset != 0;
    }

private:
    ASMovieRootBase*   pMovieRoot;         // 0x20
    int                ResourceId;         // 0x28
    int                Depth;              // 0x2c
    int                StageObjectId;      // 0x30
    InteractiveObject* pInteractiveObject; // 0x38
    void*              pGeomData;          // 0x40
    void*              pCxformData;        // 0x48
    void*              pMatrixData;        // 0x50
    void*              pIndirectData;      // 0x58
    void*              pPerspectiveData;   // 0x60
    unsigned int       Flags;              // 0x68
    unsigned char      AVMFlags;           // 0x6c
    unsigned char      AvmObjOffset;       // 0x6d
};

class CharacterHandle;

class DisplayObject : public DisplayObjectBase
{
public:
    char const* GetAbsolutePath(String* ppath) const;

private:
    CharacterHandle* pNameHandle;    // 0x70
    DisplayObject*   pMaskCharacter; // 0x78
    void*            pScrollRect;    // 0x80
    unsigned short   Flags;          // 0x88
};

// src: PC_PDB_2019 0x1421e56d0
char const* DisplayObject::GetAbsolutePath(String* ppath) const
{
    if (HasAvmObj())
        return GetAvmObj()->GetAbsolutePath(ppath);
    return "";
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayObject_GetAbsolutePath

// @f4 0x1421e56f0  Scaleform/gfx/GFx_DisplayObject.h:370
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_DisplayObjectBase_GetAcceptAnimMoves()
{
    return true;
}

// @f4 0x1421e5700  Scaleform/gfx/GFx_DisplayObject.cpp:783
namespace ns_Scaleform_GFx_DisplayObjectBase_GetActiveBlendMode {
// src: PC_PDB_2019 0x1421e5700

namespace Scaleform {
namespace Render {

// The blend modes a display object can be given.
enum BlendMode
{
    BlendMode_None = 0,
    BlendMode_Normal,
    BlendMode_Add
};

} // namespace Render

namespace GFx {

class ASMovieRootBase;

// Display-list object base; only the slots and fields this accessor needs are
// described here.
class DisplayObjectBase
{
public:
    // Virtual slots in front of the blend mode accessor, kept in order so the
    // accessor keeps its place in the object's virtual table.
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

    virtual Render::BlendMode GetBlendMode() const; // 0x78

    unsigned int   RefCount;        // 0x08
    unsigned int   RefCountFlags;   // 0x0c
    void*          pWeakRefSupport; // 0x10
    void*          pLog;            // 0x18
    ASMovieRootBase* pASRoot;       // 0x20
    int            ResourceId;      // 0x28
    int            Depth;           // 0x2c
    unsigned int   CreateFrame;     // 0x30
    unsigned int   f34;             // 0x34
    DisplayObjectBase* pParent;     // 0x38
    float          LastHitTestX;    // 0x40
    float          LastHitTestY;    // 0x44
    void*          pRenNode;        // 0x48
    void*          pGeomData;       // 0x50
    void*          pPerspectiveData; // 0x58
    void*          pIndXFormData;   // 0x60
    unsigned short ClipDepth;       // 0x68
    unsigned short Flags;           // 0x6a
    unsigned char  BlendMode;       // 0x6c
    unsigned char  AvmObjOffset;    // 0x6d

    Render::BlendMode GetActiveBlendMode() const;
};

// Walks up the parent chain until an object reports an advanced blend mode;
// simple modes are inherited from the nearest ancestor that has one.
Render::BlendMode DisplayObjectBase::GetActiveBlendMode() const
{
    Render::BlendMode mode = Render::BlendMode_None;
    const DisplayObjectBase* pobj = this;
    while (pobj)
    {
        mode = pobj->GetBlendMode();
        if (mode > Render::BlendMode_Add)
            return mode;
        pobj = pobj->pParent;
    }
    return mode;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetActiveBlendMode

// @f4 0x1421e5730  Scaleform/gfx/GFx_DisplayObject.cpp:1377
namespace ns_Scaleform_GFx_DisplayObjectBase_GetAlpha {
namespace Scaleform {

template <class T>
class Ptr {
public:
    T* pObject;
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

namespace Render {

class Cxform {
public:
    float M[2][4];
};

struct NodeData {
    char pad[0x50];
    Cxform Cx;
};

struct SnapshotPage {
    char pad[0x28];
    NodeData* pData[1];
};

struct EntryPage {
    char pad[0x20];
    SnapshotPage* pSnapshot;
    char pad2[56 - 0x28];
};

class Entry {
public:
    char pad[56];
};

class TreeNode : public Entry {
public:
    const Cxform& GetCxform() const {
        EntryPage* page = (EntryPage*)((uintptr_t)this & ~(uintptr_t)0xFFF);
        unsigned int index = (unsigned int)((const Entry*)this - (const Entry*)(page + 1));
        return page->pSnapshot->pData[index]->Cx;
    }
};

} // namespace Render

extern "C" const Render::Cxform Scaleform_Render_Cxform_Identity;

namespace GFx {

class DisplayObjectBase {
public:
    char pad[0x48];
    Ptr<Render::TreeNode> pRenNode;

    const Render::Cxform& GetCxform() const {
        if (pRenNode)
            return pRenNode->GetCxform();
        return Scaleform_Render_Cxform_Identity;
    }

    // src: PC_PDB_2019 0x1421e5730
    double GetAlpha() const;
};

double DisplayObjectBase::GetAlpha() const {
    return (double)(GetCxform().M[0][3] * 100.0f);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetAlpha

// @f4 0x1421e57a0  Scaleform/gfx/GFx_DisplayObject.cpp:505
// src: PC_PDB_2019 0x1421e57a0 (declaration types; members are read and written at byte offsets)

uint8_t* Scaleform_Render_TreeNode_GetState(uint8_t*, int32_t);
uint8_t* Scaleform_GFx_DisplayObjectBase_GetRenderNode(uint8_t*);

int32_t Scaleform_GFx_DisplayObjectBase_GetBlendMode(uint8_t* self)
{
    uint8_t* renderNode = Scaleform_GFx_DisplayObjectBase_GetRenderNode(self);
    if (((uint64_t)renderNode != (uint64_t)0)) {
        uint8_t* renderNode2 = Scaleform_GFx_DisplayObjectBase_GetRenderNode(self);
        uint8_t* state = Scaleform_Render_TreeNode_GetState(renderNode2, ::Scaleform::Render::State_BlendMode);
        if (((uint64_t)state != (uint64_t)0)) {
            return (int32_t)*(uint32_t*)(state + 0x8);
        } else {
            return (int32_t)state;
        }
    } else {
        return (int32_t)(uint32_t)*(uint8_t*)(self + 0x6c);
    }
}

// @f4 0x1421e5940  Scaleform/gfx/GFx_DisplayObject.cpp:512
namespace ns_Scaleform_GFx_DisplayObjectBase_GetCacheAsBitmap {
namespace Scaleform {
namespace Render {

enum StateType
{
    State_None,
    State_Filter = 3
};

class State {};

class FilterSet
{
public:
    bool GetCacheAsBitmap() const;
};

class FilterState : public State
{
public:
    const FilterSet* GetFilters() const;
};

class TreeNode
{
public:
    const State* GetState(StateType type) const;
};

}

namespace GFx {

class DisplayObjectBase
{
public:
    virtual bool GetCacheAsBitmap() const;
    Render::TreeNode* GetRenderNode() const;
};

// src: PC_PDB_2019 0x1421e5940
bool DisplayObjectBase::GetCacheAsBitmap() const
{
    if (GetRenderNode())
    {
        const Render::FilterState* fs = static_cast<const Render::FilterState*>(GetRenderNode()->GetState(Render::State_Filter));
        if (fs)
        {
            const Render::FilterSet* filters = fs->GetFilters();
            if (filters)
                return filters->GetCacheAsBitmap();
        }
    }
    return false;
}

}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetCacheAsBitmap

// @f4 0x1421e5990  Scaleform/gfx/GFx_DisplayObject.h:371
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_DisplayObjectBase_GetContinueAnimationFlag()
{
    return false;
}

// @f4 0x1421e59a0  Scaleform/gfx/GFx_DisplayObject.cpp:461
namespace ns_Scaleform_GFx_DisplayObjectBase_GetCxform {
struct HeapPageLookup;

struct HeapRegion {
    uint8_t unk00[0x20];
    HeapPageLookup* lookup;
};

struct HeapPageLookup {
    uint8_t unk00[0x28];
    void* slots[1];
};

struct DisplayObjectBase {
    uint8_t unk00[0x48];
    void* block;
    void* GetCxform();
};

extern uint8_t Scaleform_Render_Cxform_Identity;

void* DisplayObjectBase::GetCxform()
{
    void* block = this->block;
    if (block != 0)
    {
        uintptr_t address = (uintptr_t)block;
        HeapRegion* region = (HeapRegion*)(address & 0xfffffffffffff000ULL);
        int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
        int64_t index = offset / 56;
        uint8_t* owner = (uint8_t*)region->lookup->slots[(uint32_t)index];
        return owner + 0x50;
    }
    return &Scaleform_Render_Cxform_Identity;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetCxform

// @f4 0x1421e59f0  Scaleform/render/Render_TreeNode.h:217
namespace ns_Scaleform_Render_TreeNode_GetCxform {
struct HeapPageLookup;

struct HeapRegion {
    uint8_t unk00[0x20];
    HeapPageLookup* lookup;
};

struct HeapPageLookup {
    uint8_t unk00[0x28];
    void* slots[1];
};

struct HeapSlotOwner {
    uint8_t unk00[0x50];
    uint8_t data50;
};

uint8_t* Scaleform_Render_TreeNode_GetCxform(void* block)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion* region = (HeapRegion*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner* owner = (HeapSlotOwner*)region->lookup->slots[(uint32_t)index];
    return &owner->data50;
}
}   // namespace ns_Scaleform_Render_TreeNode_GetCxform

// @f4 0x1421e5a30  Scaleform/gfx/GFx_DisplayObject.cpp:406
namespace ns_Scaleform_GFx_DisplayObjectBase_GetFOV {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    uint8_t unknown000[0x58];
    struct PerspectiveDataType
    {
        double fov;
    };
    PerspectiveDataType* pPerspectiveData;
};

} }

double Scaleform_GFx_DisplayObjectBase_GetFOV(const Scaleform::GFx::DisplayObjectBase* object)
{
    Scaleform::GFx::DisplayObjectBase::PerspectiveDataType* perspectiveData = object->pPerspectiveData;
    if (perspectiveData != nullptr)
        return perspectiveData->fov;
    return 0.0;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetFOV

// @f4 0x1421e5a50  Scaleform/gfx/GFx_DisplayObject.cpp:554
extern "C" void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(void* object);
extern "C" void* Scaleform_Render_TreeNode_GetState(void* object, uint32_t kind);
extern "C" void* Scaleform_Render_FilterState_GetFilters(void* result);

void* Scaleform_GFx_DisplayObjectBase_GetFilters(void* object)
{
    if (Scaleform_GFx_DisplayObjectBase_GetRenderNode(object) != 0)
    {
        void* value = Scaleform_GFx_DisplayObjectBase_GetRenderNode(object);
        void* result = Scaleform_Render_TreeNode_GetState(value, ::Scaleform::Render::State_Filter);
        if (result != 0)
            return Scaleform_Render_FilterState_GetFilters(result);
    }
    return 0;
}

// @f4 0x1421e5aa0  Scaleform/render/Render_TreeNode.h:270
extern uint64_t Scaleform_Render_TreeNode_GetState(uint64_t, uint64_t);
extern void Scaleform_Render_FilterState_GetFilters(uint64_t);

void Scaleform_Render_TreeNode_GetFilters(uint64_t self)
{
  int64_t state;

  state = Scaleform_Render_TreeNode_GetState((uint64_t)(self), (uint64_t)(3));
  if (state == 0) {
    return;
  }
  Scaleform_Render_FilterState_GetFilters((uint64_t)(state));
  return;
}

// @f4 0x1421e5ad0  Scaleform/gfx/GFx_DisplayObject.cpp:430
namespace ns_Scaleform_GFx_DisplayObjectBase_GetFocalLength {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    uint8_t unknown000[0x50];
    struct PerspectiveDataType
    {
        uint8_t unknown000[8];
        double unknown008;
    };
    PerspectiveDataType* pPerspectiveData;
    uint8_t unknown060[0x10];

    virtual double GetFocalLength(void) const;
};

}}

double Scaleform_GFx_DisplayObjectBase_GetFocalLength(const Scaleform::GFx::DisplayObjectBase* const object)
{
    Scaleform::GFx::DisplayObjectBase::PerspectiveDataType* data = object->pPerspectiveData;
    if (data != NULL)
        return data->unknown008;
    return 0.0;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetFocalLength

// @f4 0x1421e5d50  Scaleform/gfx/GFx_DisplayObject.cpp:647
namespace ns_Scaleform_GFx_DisplayObjectBase_GetLevelMatrix_Render {
struct Transform
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

struct DisplayObjectBase
{
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
    void GetLevelMatrix(Transform* out);
};

void Scaleform_Render_Matrix2x4_float_Prepend(void* destination, void* source);

void DisplayObjectBase::GetLevelMatrix(Transform* pmat)
{
    void* child = *(void**)((uint8_t*)this + 0x38);

    if (child != nullptr)
    {
        ((DisplayObjectBase*)child)->GetLevelMatrix(pmat);

        void* result = unk10();
        Scaleform_Render_Matrix2x4_float_Prepend(pmat, result);
        return;
    }

    uint32_t zero = 0;
    *(uint64_t*)(pmat + 0x00) = 0x3f800000;
    *(uint64_t*)((uint8_t*)pmat + 0x08) = zero;
    *(uint32_t*)((uint8_t*)pmat + 0x10) = zero;
    *(uint32_t*)((uint8_t*)pmat + 0x1c) = zero;
    *(uint64_t*)((uint8_t*)pmat + 0x14) = 0x3f800000;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetLevelMatrix_Render

// @f4 0x1421e5dc0  Scaleform/gfx/GFx_DisplayObject.cpp:807
namespace ns_Scaleform_GFx_DisplayObjectBase_GetLog {
namespace Scaleform {

class Log;

namespace GFx {

class MovieImpl
{
public:
    Log* GetCachedLog() const;
};

class ASMovieRootBase
{
public:
    uint8_t pad00[0x10];
    MovieImpl* pMovieImpl;
};

class DisplayObjectBase
{
public:
    virtual void vf00();
    uint8_t pad08[0x18];
    ASMovieRootBase* pASRoot;
    uint8_t pad28[0x10];
    DisplayObjectBase* pParentChar;
    uint8_t pad40[0x2a];
    uint16_t Flags;

    virtual Log* GetLog() const;
};

extern "C" Log* Scaleform_GFx_MovieImpl_GetCachedLog(const MovieImpl* movie);

// src: PC_PDB_2019 0x1421e5dc0
Log* DisplayObjectBase::GetLog() const
{
    const DisplayObjectBase* obj = this;
    while (obj)
    {
        uint16_t flags = obj->Flags;
        uint8_t flag = static_cast<uint8_t>(flags >> 7);
        if ((flag & 1U) != 0U)
        {
            ASMovieRootBase* root = obj->pASRoot;
            MovieImpl* movie = root->pMovieImpl;
            return Scaleform_GFx_MovieImpl_GetCachedLog(movie);
        }
        obj = obj->pParentChar;
    }
    return Scaleform_GFx_MovieImpl_GetCachedLog(0);
}

}

}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetLog

// @f4 0x1421e5df0  Scaleform/gfx/GFx_DisplayObject.cpp:1873
namespace ns_Scaleform_GFx_DisplayObject_GetMask {
struct DisplayObject;

struct DisplayObject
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
    virtual unsigned char vf78();
    uint8_t pad8[0x70];
    void* m78; // +0x78
    void* GetMask();
};


void* DisplayObject::GetMask()
{
    if (m78 != 0)
    {
        if (vf78() == 0)
        {
            return m78;
        }
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_GetMask

// @f4 0x1421e5e20  Scaleform/gfx/GFx_DisplayObject.cpp:1892
namespace ns_Scaleform_GFx_DisplayObject_GetMaskOwner {
struct DisplayObject;

struct DisplayObject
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
    virtual unsigned char vf78();
    uint8_t pad8[0x70];
    void* m78; // +0x78
    void* GetMaskOwner();
};


void* DisplayObject::GetMaskOwner()
{
    if (m78 != 0)
    {
        if (vf78() != 0)
        {
            return m78;
        }
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_GetMaskOwner

// @f4 0x1421e5e50  Scaleform/gfx/GFx_DisplayObject.cpp:1929
namespace ns_Scaleform_GFx_DisplayObject_GetMatrix3D {
// src: PC_PDB_2019 0x1421e5e50
// Returns the overridden matrix, else the render tree node's matrix, else identity.
namespace Scaleform {
namespace Render {
template <class T> class Matrix3x4
{
public:
    T M[0x30 / sizeof(T)];
};

// Render tree node: nodes live in 4 KB pages of 0x38-byte slots after a 0x38-byte page header; the page's
// data table (at header +0x20) holds a pointer per slot to the node's read-only data (matrix at +0x10).
class TreeNode
{
public:
    const char* GetReadOnlyData() const
    {
        const char* page = (const char*)((unsigned __int64)this & ~(unsigned __int64)0xfff);
        unsigned int index = (unsigned int)(((const char*)this - page - 0x38) / 0x38);
        const char* const* table = (const char* const*)(*(const char* const*)(page + 0x20) + 0x28);
        return table[index];
    }
};
}

extern Render::Matrix3x4<float> Scaleform_Render_Matrix3x4_float_Identity; // identity

namespace GFx {
struct OverrideData_0x { char pad[0x30]; Render::Matrix3x4<float> Matrix; };

class DisplayObject
{
public:
    virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
    char pad[0x40];
    Render::TreeNode* pRenNode;          // 0x48
    char pad50[0x10];
    const Render::Matrix3x4<float>* pMatrix;    // 0x60
    char pad68[0x18];
    const OverrideData_0x* pOverride;    // 0x80
};

const Render::Matrix3x4<float>& DisplayObject::GetMatrix3D() const
{
    if (!pOverride)
    {
        if (pMatrix)
            return *pMatrix;
        if (pRenNode)
            return *(const Render::Matrix3x4<float>*)(pRenNode->GetReadOnlyData() + 0x10);
        return Scaleform_Render_Matrix3x4_float_Identity;
    }
    return pOverride->Matrix;
}
}
}
}   // namespace ns_Scaleform_GFx_DisplayObject_GetMatrix3D

// @f4 0x1421e5ec0  Scaleform/gfx/GFx_DisplayObject.cpp:194
extern uint8_t Scaleform_Render_Matrix3x4_float_Identity[];

uint32_t * Scaleform_GFx_DisplayObjectBase_GetMatrix3D(int64_t self)
{
  uint64_t value1;
  uint32_t *value2;

  value2 = *(uint32_t **)(self + 0x60);
  if (value2 == (uint32_t *)0x0) {
    value1 = *(uint64_t *)(self + 0x48);
    if (value1 != 0) {
      return (uint32_t *)
             (*(int64_t *)
               (*(int64_t *)((value1 & 0xfffffffffffff000) + 0x20) + 0x28 +
               ((int64_t)((value1 - (value1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) * 8
               ) + 0x10);
    }
    value2 = (uint32_t *)Scaleform_Render_Matrix3x4_float_Identity;
  }
  return value2;
}

// @f4 0x1421e5f20  Scaleform/gfx/GFx_DisplayObject.cpp:1902
namespace ns_Scaleform_GFx_DisplayObject_GetMatrix {
// src: PC_PDB_2019 0x1421e5f20
// Returns the overridden matrix, else the render tree node's matrix, else identity.
namespace Scaleform {
namespace Render {
template <class T> class Matrix2x4
{
public:
    T M[0x20 / sizeof(T)];
};

// Render tree node: nodes live in 4 KB pages of 0x38-byte slots after a 0x38-byte page header; the page's
// data table (at header +0x20) holds a pointer per slot to the node's read-only data (matrix at +0x10).
class TreeNode
{
public:
    const char* GetReadOnlyData() const
    {
        const char* page = (const char*)((unsigned __int64)this & ~(unsigned __int64)0xfff);
        unsigned int index = (unsigned int)(((const char*)this - page - 0x38) / 0x38);
        const char* const* table = (const char* const*)(*(const char* const*)(page + 0x20) + 0x28);
        return table[index];
    }
};
}

extern Render::Matrix2x4<float> Scaleform_Render_Matrix2x4_float_Identity; // identity

namespace GFx {
struct OverrideData_0x { char pad[0x30]; Render::Matrix2x4<float> Matrix; };

class DisplayObject
{
public:
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
    char pad[0x40];
    Render::TreeNode* pRenNode;          // 0x48
    char pad50[0x10];
    const Render::Matrix2x4<float>* pMatrix;    // 0x60
    char pad68[0x18];
    const OverrideData_0x* pOverride;    // 0x80
};

const Render::Matrix2x4<float>& DisplayObject::GetMatrix() const
{
    if (!pOverride)
    {
        if (pMatrix)
            return *pMatrix;
        if (pRenNode)
            return *(const Render::Matrix2x4<float>*)(pRenNode->GetReadOnlyData() + 0x10);
        return Scaleform_Render_Matrix2x4_float_Identity;
    }
    return pOverride->Matrix;
}
}
}
}   // namespace ns_Scaleform_GFx_DisplayObject_GetMatrix

// @f4 0x1421e5f90  Scaleform/gfx/GFx_DisplayObject.cpp:165
extern uint8_t Scaleform_Render_Matrix2x4_float_Identity[];

uint32_t * Scaleform_GFx_DisplayObjectBase_GetMatrix(int64_t self)
{
  uint64_t value1;
  uint32_t *value2;

  value2 = *(uint32_t **)(self + 0x60);
  if (value2 == (uint32_t *)0x0) {
    value1 = *(uint64_t *)(self + 0x48);
    if (value1 != 0) {
      return (uint32_t *)
             (*(int64_t *)
               (*(int64_t *)((value1 & 0xfffffffffffff000) + 0x20) + 0x28 +
               ((int64_t)((value1 - (value1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) * 8
               ) + 0x10);
    }
    value2 = (uint32_t *)Scaleform_Render_Matrix2x4_float_Identity;
  }
  return value2;
}

// @f4 0x1421e5ff0  Scaleform/gfx/GFx_DisplayObject.cpp:1694
namespace ns_Scaleform_GFx_DisplayObject_GetMouseX {
namespace Scaleform
{
    typedef double Double;

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(T x_, T y_) : x(x_), y(y_) {}
            Point(const Point& p) : x(p.x), y(p.y) {}

            T x, y;
        };
        typedef Point<float> PointF;

        template <class T>
        class Rect
        {
        public:
            T Width() const { return x2 - x1; }
            T Height() const { return y2 - y1; }

            T x1, y1, x2, y2;
        };

        template <class T>
        class Matrix2x4;

        class ScreenToWorld
        {
        public:
            void SetNormalizedScreenCoords(float nx, float ny) { Sx = nx; Sy = ny; }

            float Sx, Sy;
        };
    }

    namespace GFx
    {
        template <class T>
        inline T PixelsToTwips(T x) { return x * 20.0f; }
        inline Double TwipsToPixels(Double x) { return x * 0.05; }

        class MouseState
        {
        public:
            Render::PointF GetLastPosition() const { return Render::PointF(LastPosition.x, LastPosition.y); }

            Render::PointF LastPosition;
        };

        class MovieImpl
        {
        public:
            const MouseState* GetMouseState(unsigned) const { return &mMouseState; }
            void SetNormalizedScreenCoords(const Render::PointF& pt)
            {
                const float w = VisibleFrameRect.Width();
                const float h = VisibleFrameRect.Height();
                // Q14: the conversion is written as one in-place step per statement to get the x/y register choice.
                float nx = pt.x - PixelsToTwips(mViewport.x1); // Q14: step order
                float ny = pt.y - PixelsToTwips(mViewport.y1); // Q14: step order
                nx /= w; // Q14
                ny /= h; // Q14
                nx *= 2.0f; // Q14
                ny *= 2.0f; // Q14
                nx -= 1.0f; // Q14
                ny -= 1.0f; // Q14
                ScreenToWorld.SetNormalizedScreenCoords(nx, -ny);
            }

            char pad00[0xe0];
            Render::Rect<float> mViewport;
            Render::Rect<float> VisibleFrameRect;
            char pad100[0x130 - 0x100];
            Render::ScreenToWorld ScreenToWorld;
            char pad138[0x2208 - 0x138];
            MouseState mMouseState;
        };

        class ASMovieRootBase
        {
        public:
            void* unk00[2];
            MovieImpl* pMovieImpl;
        };

        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();

            MovieImpl* GetMovieImpl() const { return pASRoot->pMovieImpl; }
            void TransformPointToLocal(Render::PointF* p, const Render::PointF& pt, bool ptInParentSpace = false, const Render::Matrix2x4<float>* pmat = 0) const;

            void* unk08[3];
            ASMovieRootBase* pASRoot;
        };

        class DisplayObject : public DisplayObjectBase
        {
        public:
            virtual Double GetMouseX() const;
        };

        // src: PC_PDB_2019 0x1421e5ff0
        Double DisplayObject::GetMouseX() const
        {
            MovieImpl* proot = GetMovieImpl();
            {
                Render::PointF a = proot->GetMouseState(0)->GetLastPosition();
                proot->SetNormalizedScreenCoords(a);
                Render::PointF b;
                TransformPointToLocal(&b, a);
                return TwipsToPixels(floor(b.x + 0.5));
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_DisplayObject_GetMouseX

// @f4 0x1421e60e0  Scaleform/gfx/GFx_DisplayObject.h:363
void Scaleform_GFx_NumberUtil_NaN();

void Scaleform_GFx_DisplayObjectBase_GetMouseX(void)
{
    Scaleform_GFx_NumberUtil_NaN();
    return;
}

// @f4 0x1421e61e0  Scaleform/gfx/GFx_DisplayObject.h:365
void Scaleform_GFx_NumberUtil_NaN();

void Scaleform_GFx_DisplayObjectBase_GetMouseY(void)
{
    Scaleform_GFx_NumberUtil_NaN();
    return;
}

// @f4 0x1421e61f0  Scaleform/gfx/GFx_DisplayObject.h:688
namespace ns_Scaleform_GFx_DisplayObjectBase_GetMovieImpl {
struct DisplayObjectBase;
struct ASMovieRootBase;

struct DisplayObjectBase
{
    uint8_t pad0[0x20];
    ASMovieRootBase* m20; // +0x20
    void* GetMovieImpl();
};

struct ASMovieRootBase
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* DisplayObjectBase::GetMovieImpl()
{
    return m20->m10;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetMovieImpl

// @f4 0x1421e6200  Scaleform/gfx/GFx_DisplayObject.h:761
namespace ns_Scaleform_GFx_CharacterHandle_GetName {
// src: PC_PDB_2019 0x1421e6200

namespace Scaleform {

template <int Tag>
class NewOverrideBase {};

namespace GFx {

class DisplayObject;

class ASString {
    const char* Data;
};

class CharacterHandle : public NewOverrideBase<322> {
    int RefCount;
    DisplayObject* pCharacter;
    ASString Name;
    ASString NamePath;
    ASString OriginalName;

public:
    ASString const& GetName() const;
};

ASString const& CharacterHandle::GetName() const {
    return Name;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_CharacterHandle_GetName

// @f4 0x1421e6210  Scaleform/gfx/GFx_DisplayObject.cpp:1745
namespace ns_Scaleform_GFx_DisplayObject_GetName {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObject.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421e6210
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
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
struct AllocInfo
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH_POD : AllocatorBaseGH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayPOD : public ArrayBase<ArrayData<T, AllocatorGH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class   WeakPtrProxy;
class RefCountImplCore
{
protected:
    int    RefCount;
public:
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
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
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
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
};
class Event : public Waitable, public AcquireInterface
{
};
}
namespace Scaleform {
class String
{
};
}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
class AmpMovieObjectDesc : public RefCountBase<AmpMovieObjectDesc, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point3
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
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
template<class C, class HashF = FixedSizeHash<C>,
                  class AltHashF = HashF,
                  int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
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
namespace Scaleform { namespace GFx {
class EventId;
class AccelerometerEvent;
class GeolocationEvent;
class InteractiveObject;
class OrientationEvent : public Event
{
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    void    AddRef()
    {
        RefCount++;
    }
};
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0): pNode(pnode) {}
    ASStringNode*  pNode;
};
class ASString;
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode *pnode)
    : ASStringNodeHolder(pnode)
    {
    }
    explicit ASConstString(const ASString& other);
public:
    ASStringNode*       GetNode() const    { return pNode; }
};
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode *pnode)
    : ASConstString(pnode)
    {
        pNode->AddRef();
    }
    ASString(const ASString& src)
    : ASConstString(src)
    {
        pNode->AddRef();
    }
};
inline
ASConstString::ASConstString(const ASString& other)
: ASStringNodeHolder(other.GetNode())
{
}
template<class C>
class ASStringNodeHashFunc
{
};
typedef HashSetUncachedLH<ASStringNode*,
                           ASStringNodeHashFunc<ASStringNode*>,
                           ASStringNodeHashFunc<ASStringNode*>,
                           StatMV_ASString_Mem> ASStringNodeHash;
class ASStringManager : public RefCountBase<ASStringManager, StatMV_ASString_Mem>
{
    ASStringNodeHash StringSet;
    MemoryHeap*      pHeap;
    struct StringNodePage
    {
    };
    struct TextPage
    {
        struct Entry
        {
        };
    };
    ASStringNode*   pFreeStringNodes;
    StringNodePage* pStringNodePages;
    TextPage::Entry* pFreeTextBuffers;
    TextPage*       pTextBufferPages;
    ASStringNode    EmptyStringNode;
public:
    ASString   CreateEmptyString()
    {
        return ASString(GetEmptyStringNode());
    }
    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode;  }
};
}}
namespace Scaleform {
namespace GFx {
using Render::PointF;
enum FocusMovedType
{
    GFx_FocusMovedByMouse     = 1,
    GFx_FocusMovedByKeyboard  = 2,
    GFx_FocusMovedByAS        = 3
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
}}
namespace Scaleform {
namespace GFx {
struct  TagInfo;
class   MemoryContext;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class URLBuilder : public State
{
public:
    friend class LoadStates;
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class Viewport
{
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform {
namespace GFx {
class InputEventsQueueEntry;
class MouseState;
class ASMovieRootBase;
class Value : public ListNode<Value>
{
    friend class MovieImpl;
};
class FunctionHandler : public RefCountBase<FunctionHandler, Stat_Default_Mem>
{
};
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
    enum SetVarType
    {
        SV_Normal,
        SV_Sticky,
        SV_Permanent
    };
    enum SetArrayType
    {
        SA_Int,
        SA_Double,
        SA_Float,
        SA_String,
        SA_StringW,
        SA_Value
    };
};
}}
namespace Scaleform {
namespace GFx {
class LoadQueueEntry;
class DisplayObject;
class DisplayObjContainer;
struct ProcessFocusKeyInfo;
class AppLifecycleEvent;
class MovieDefRootNode;
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
protected:
    MovieImpl*          pMovieImpl;
public:
    inline MovieImpl* GetMovieImpl() const  { return pMovieImpl; }
    virtual void SetMovie(MovieImpl* pmovie);
    virtual void        AdvanceFrame(bool nextFrame) =0;
    virtual void        ChangeMouseCursorType(unsigned mouseIdx, unsigned newCursorType) =0;
    virtual bool        CheckAvm() =0;
    virtual void        ClearDisplayList() =0;
    virtual MovieDefRootNode* CreateMovieDefRootNode(MemoryHeap* pheap, MovieDefImpl *pdefImpl, bool importFlag = false) =0;
    virtual void        DoActions() =0;
    virtual InteractiveObject* FindTarget(const ASString& path) const =0;
    virtual void        ForceCollect(unsigned gcFlags) =0;
    virtual void        ForceEmergencyCollect() =0;
    virtual void        SuspendGC(bool suspend) = 0;
    virtual void        ScheduleGC(unsigned gcFlags) = 0;
    virtual void        GenerateMouseEvents(unsigned mouseIndex) =0;
    virtual void        GenerateTouchEvents(unsigned ) ;
    virtual void        GenerateGestureEvents(InteractiveObject* ,
                                              unsigned ,
                                              const PointF& ,
                                              const PointF& ,
                                              const PointF& ,
                                              float ,
                                              unsigned ) ;
    virtual DisplayObjContainer* GetRootMovie(DisplayObject* dobj = 0) const =0;
    virtual bool        Init(MovieDefImpl* pmovieDef) =0;
    virtual void        NotifyMouseEvent(const InputEventsQueueEntry* qe,
                                         const MouseState& ms, int mi) =0;
    virtual void        NotifyOnResize() =0;
    virtual void        NotifyQueueSetFocus(InteractiveObject* ch, unsigned controllerIdx, FocusMovedType fmt) =0;
    virtual void        NotifyTransferFocus(InteractiveObject* curFocused,
                                            InteractiveObject* pNewFocus,
                                            unsigned controllerIdx) =0;
    virtual bool        NotifyOnFocusChange(InteractiveObject* curFocused,
                                            InteractiveObject* toBeFocused,
                                            unsigned controllerIdx,
                                            FocusMovedType fmt,
                                            ProcessFocusKeyInfo* pfocusKeyInfo = 0) =0;
    virtual void        NotifyGamePadAnalogEvent(const EventId* id) ;
	virtual void        NotifyStatusEvent(const EventId* id) ;
	virtual void        NotifyAccelerometerEvent(const EventId* id, int evtIdAvv) ;
	virtual void        NotifyGeolocationEvent(const EventId* id, int evtIdAvv) ;
    virtual void        OnMovieFocus(bool set) =0;
    virtual void        OnNextFrame() =0;
    virtual void        OnDeviceOrientationChanged(const OrientationEvent&) ;
    virtual void        OnAppLifecycleEvent(const AppLifecycleEvent&) ;
	virtual void		OnAccelerometerEvent(const AccelerometerEvent&) ;
	virtual void		OnGeolocationEvent(const GeolocationEvent&) ;
    virtual void        PrintObjectsReport(UInt32 flags = 0,
                                           Log* log = 0,
                                           const char* swfName = 0) ;
    virtual void        GetObjectsTree(Array<Ptr<AmpMovieObjectDesc> >* rootObjects, MemoryHeap* heap) ;
    virtual AmpMovieObjectDesc* GetDisplayObjectsTree(MemoryHeap* heap) const ;
    virtual void        ProcessLoadQueueEntry(GFx::LoadQueueEntry *pentry, LoadStates* pls) =0;
    virtual void        ProcessLoadVarsMT
        (GFx::LoadQueueEntry *pentry, LoadStates* pls,
        const String& data, UPInt fileLen, bool succeeded) =0;
    virtual void        ProcessLoadBinaryMT
        (GFx::LoadQueueEntry *pentry, LoadStates* pls,
        const ArrayPOD<UByte>& data, UPInt fileLen, bool succeeded) ;
    virtual void        RegisterAuxASClasses() =0;
    virtual void        ResolveStickyVariables(InteractiveObject *pcharacter) =0;
    virtual void        SetExternalInterfaceRetVal(const GFx::Value&) =0;
    virtual void        SetMemoryParams(unsigned frameBetweenCollections, unsigned maxRootCount) =0;
    virtual void        Shutdown() =0;
    virtual void        CreateString(GFx::Value* pvalue, const char* pstring) = 0;
    virtual void        CreateStringW(GFx::Value* pvalue, const wchar_t* pstring) = 0;
    virtual void        CreateObject(GFx::Value* pvalue, const char* className = 0,
                                     const GFx::Value* pargs = 0, unsigned nargs = 0) = 0;
    virtual void        CreateArray(GFx::Value* pvalue) = 0;
    virtual void        CreateFunction(GFx::Value* pvalue, GFx::FunctionHandler* pfc,
                                     void* puserData = 0) = 0;
    virtual bool        SetVariable(const char* ppathToVar, const GFx::Value& value, Movie::SetVarType setType = Movie::SV_Sticky) =0;
    virtual bool        GetVariable(GFx::Value *pval, const char* ppathToVar) const =0;
    virtual bool        SetVariableArray(Movie::SetArrayType type, const char* ppathToVar,
                                         unsigned index, const void* pdata, unsigned count, Movie::SetVarType setType = Movie::SV_Sticky) =0;
    virtual bool        SetVariableArraySize(const char* ppathToVar, unsigned count, Movie::SetVarType setType = Movie::SV_Sticky) =0;
    virtual unsigned    GetVariableArraySize(const char* ppathToVar) =0;
    virtual bool        GetVariableArray(Movie::SetArrayType type, const char* ppathToVar,
                                         unsigned index, void* pdata, unsigned count) =0;
    virtual bool        IsAvailable(const char* ppathToVar) const =0;
    virtual bool        Invoke(const char* ppathToMethod, GFx::Value *presult, const GFx::Value* pargs, unsigned numArgs) =0;
    virtual bool        Invoke(const char* ppathToMethod, GFx::Value *presult, const char* pargFmt, ...) =0;
    virtual bool        InvokeArgs(const char* ppathToMethod, GFx::Value *presult, const char* pargFmt, va_list args) =0;
    virtual MemoryContext* GetMemoryContext() const = 0;
    virtual ASStringManager* GetStringManager() const = 0;
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
public:
    MovieImpl*        GetMovieImpl() const    { return pASRoot->GetMovieImpl(); }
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
};
class CharacterHandle : public NewOverrideBase<StatMV_MovieClip_Mem>
{
    int                         RefCount;
    DisplayObject*              pCharacter;
    ASString                    Name;
public:
    const ASString&             GetName() const         { return Name; }
};
class DisplayObject : public DisplayObjectBase
{
protected:
    mutable Ptr<CharacterHandle>    pNameHandle;
    CharacterHandle*        CreateCharacterHandle() const;
public:
    inline CharacterHandle* GetCharacterHandle() const
    {
        if (!pNameHandle)
            return CreateCharacterHandle();
        return pNameHandle;
    }
    ASString                GetName() const;
};
}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    ASStringManager*        GetStringManager() { return pASMovieRoot->GetStringManager(); }
};
}}
namespace Scaleform { namespace GFx {
ASString DisplayObject::GetName() const
{
    CharacterHandle* pnameHandle = GetCharacterHandle();
    if (pnameHandle)
        return pnameHandle->GetName();
    return GetMovieImpl()->GetStringManager()->CreateEmptyString();
}
}}
}   // namespace ns_Scaleform_GFx_DisplayObject_GetName

// @f4 0x1421e6280  Scaleform/gfx/GFx_DisplayObject.cpp:1737
namespace ns_Scaleform_GFx_DisplayObject_GetOriginalName {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    long RefCount;              // 0x18
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->RefCount; }
    ASString(const ASString& src) throw() : pNode(src.pNode) { ++pNode->RefCount; }
    ASStringNode* pNode;
};

struct StringManager
{
    char pad00[0x40];
    ASStringNode EmptyStringNode;   // 0x40
};

class MovieImpl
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
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual StringManager* GetStringManager();
};

struct ASRootImpl
{
    char pad00[0x18];
    MovieImpl* pMovie;          // 0x18
};

struct ASRoot
{
    char pad00[0x10];
    ASRootImpl* pImpl;          // 0x10
};

class CharacterHandle
{
public:
    char pad00[0x10];
    ASString Name;              // 0x10
    char pad18[8];
    ASString OriginalName;      // 0x20
};

class DisplayObjectBase
{
public:
    virtual void Slot0();
    char pad08[0x20 - 8];
    ASRoot* pRoot;              // 0x20
};

class DisplayObject : public DisplayObjectBase
{
public:
    ASString GetOriginalName() const;
protected:
    CharacterHandle* CreateCharacterHandle() const;
    char pad28[0x70 - 0x28];
    CharacterHandle* pNameHandle;   // 0x70
};

// src: PC_PDB_2019 0x1421e6280
ASString DisplayObject::GetOriginalName() const
{
    CharacterHandle* h = pNameHandle ? pNameHandle : CreateCharacterHandle();
    if (h)
        return h->OriginalName;
    h = pNameHandle ? pNameHandle : CreateCharacterHandle();
    if (h)
        return h->Name;
    return ASString(&pRoot->pImpl->pMovie->GetStringManager()->EmptyStringNode);
}

}}
}   // namespace ns_Scaleform_GFx_DisplayObject_GetOriginalName

// @f4 0x1421e6310  Scaleform/gfx/GFx_DisplayObject.cpp:456
namespace ns_Scaleform_GFx_DisplayObjectBase_GetProjectionCenter {
namespace Scaleform {
namespace Render {
template <class T>
class Point {
public:
    Point() : x(0), y(0) {}
    Point(T x, T y) : x(x), y(y) {}
    Point(const Point& other) : x(other.x), y(other.y) {}

    T x;
    T y;
};
}

namespace GFx {
class DisplayObjectBase {
public:
    virtual Render::Point<float> GetProjectionCenter() const;

private:
    struct PerspectiveData {
        double FieldOfView;
        double FocalLength;
        Render::Point<float> ProjectionCenter;
    };

    unsigned char displayObjectData[0x50];
    PerspectiveData* pPerspectiveData;
};

// src: PC_PDB_2019 0x1421e6310
Render::Point<float> DisplayObjectBase::GetProjectionCenter() const
{
    return pPerspectiveData ? pPerspectiveData->ProjectionCenter : Render::Point<float>();
}
}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetProjectionCenter

// @f4 0x1421e6360  Scaleform/gfx/GFx_DisplayObject.cpp:290
namespace ns_Scaleform_GFx_DisplayObjectBase_GetProjectionMatrix3D {
namespace Scaleform {
namespace Render {

template <class T> class Matrix4x4;

class TreeNode
{
public:
    bool GetProjectionMatrix3D(Matrix4x4<float>* m) const;
};

}

namespace GFx {

class DisplayObjectBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool GetProjectionMatrix3D(Render::Matrix4x4<float>* m, bool bInherit) const;

    char pad08[0x38 - 8];
    DisplayObjectBase* pParentChar;     // 0x38
    char pad40[0x48 - 0x40];
    Render::TreeNode* pRenNode;         // 0x48
};

// src: PC_PDB_2019 0x1421e6360
bool DisplayObjectBase::GetProjectionMatrix3D(Render::Matrix4x4<float>* m, bool bInherit) const
{
    if (pRenNode && pRenNode->GetProjectionMatrix3D(m))
        return true;
    if (!bInherit)
        return false;
    DisplayObjectBase* parent = pParentChar;
    if (!parent)
        return false;
    return parent->GetProjectionMatrix3D(m, bInherit);
}

}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetProjectionMatrix3D

// @f4 0x1421e63f0  Scaleform/gfx/GFx_DisplayObject.cpp:61
namespace ns_Scaleform_GFx_DisplayObjectBase_GetRenderContext {
struct DisplayObjectBase;
struct ASMovieRootBase;
struct MovieImpl;

struct DisplayObjectBase
{
    uint8_t pad0[0x20];
    ASMovieRootBase* m20; // +0x20
    void* GetRenderContext();
};

struct ASMovieRootBase
{
    uint8_t pad0[0x10];
    MovieImpl* m10; // +0x10
};

struct MovieImpl
{
    uint8_t pad0[0x2fe0];
    unsigned char m2fe0; // +0x2fe0
};


void* DisplayObjectBase::GetRenderContext()
{
    return &m20->m10->m2fe0;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetRenderContext

// @f4 0x1421e6400  Scaleform/gfx/GFx_DisplayObject.cpp:66
namespace ns_Scaleform_GFx_DisplayObjectBase_GetRenderNode {
namespace Scaleform {
namespace Render {

struct ContextImplEntry {
    void* entryVtable;
    uint64_t refCount;
};

struct TreeNode : ContextImplEntry {
    void SetVisible(bool visible);
};

}

namespace GFx {

struct ResourceId {
    uint64_t value;
};

struct ASMovieRootBase {
    char pad00[0x10];
    uint8_t* renderData;
};

struct DisplayObjectBase {
    char pad00[0x20];
    ASMovieRootBase* pASRoot;
    ResourceId Id;
    int Depth;
    uint32_t CreateFrame;
    char pad38[0x10];
    Render::TreeNode* pRenNode;
    char pad50[0x18];
    uint16_t ClipDepth;
    uint16_t Flags;

    Render::TreeNode* GetRenderNode() const;
};

}
}

extern "C" void Scaleform_Render_ContextImpl_Entry_destroyHelper(Scaleform::Render::ContextImplEntry* entry);
extern "C" void Scaleform_Render_TreeNode_SetVisible(Scaleform::Render::TreeNode* node, bool visible);

// src: PC_PDB_2019 0x1421e6400
Scaleform::Render::TreeNode* Scaleform::GFx::DisplayObjectBase::GetRenderNode() const
{
    DisplayObjectBase* self = const_cast<DisplayObjectBase*>(this);

    if (self->pRenNode == 0) {
        Scaleform::Render::TreeNode* temporary;
        uint8_t* argument = self->pASRoot->renderData + 0x2fe0;
        Scaleform::Render::TreeNode** holder =
            ((Scaleform::Render::TreeNode** (__cdecl *)(const Scaleform::GFx::DisplayObjectBase*, Scaleform::Render::TreeNode**, uint8_t*))(*(void***)this)[1])(
                this, &temporary, argument);

        Scaleform::Render::TreeNode* incoming = holder[0];
        if (incoming)
            ++incoming->refCount;

        Scaleform::Render::ContextImplEntry* oldNode = self->pRenNode;
        if (oldNode) {
            if (--oldNode->refCount == 0)
                Scaleform_Render_ContextImpl_Entry_destroyHelper(oldNode);
        }

        self->pRenNode = holder[0];

        Scaleform::Render::ContextImplEntry* tempNode = temporary;
        if (tempNode) {
            if (--tempNode->refCount == 0)
                Scaleform_Render_ContextImpl_Entry_destroyHelper(tempNode);
        }

        Scaleform_Render_TreeNode_SetVisible(self->pRenNode, ((self->Flags >> 14) & 1) != 0);
    }

    return self->pRenNode;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetRenderNode

// @f4 0x1421e64f0  Scaleform/gfx/GFx_DisplayObject.cpp:1591
extern void Scaleform_Render_ContextImpl_Entry_destroyHelper(uint64_t);
extern uint64_t Scaleform_Render_TreeNode_GetRendererString(uint64_t);
extern uint64_t Scaleform_GFx_DisplayObjectBase_GetRenderNode(void);

uint64_t Scaleform_GFx_DisplayObjectBase_GetRendererString(void)
{
  int64_t *value1;
  int64_t renderNode;
  uint64_t rendererString;

  renderNode = Scaleform_GFx_DisplayObjectBase_GetRenderNode();
  if (renderNode != 0) {
    *(int64_t *)(renderNode + 8) = *(int64_t *)(renderNode + 8) + 1;
  }
  rendererString = Scaleform_Render_TreeNode_GetRendererString((uint64_t)(renderNode));
  if (renderNode != 0) {
    value1 = (int64_t *)(renderNode + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_ContextImpl_Entry_destroyHelper((uint64_t)(renderNode));
    }
  }
  return rendererString;
}

// @f4 0x1421e6540  Scaleform/gfx/GFx_DisplayObject.cpp:1314
namespace ns_Scaleform_GFx_DisplayObjectBase_GetRotation {
namespace Scaleform {
namespace GFx {
class DisplayObjectBase {
public:
    struct GeomDataType {
        int X, Y;
        double XScale, YScale, Rotation;
        __m128 matrixRow0, matrixRow1;
        double Z, ZScale, XRotation, YRotation;

        GeomDataType()
            : matrixRow0(_mm_setr_ps(1, 0, 0, 0)), matrixRow1(_mm_setr_ps(0, 1, 0, 0))
        {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0;
            Z = 0;
            ZScale = 100.0;
            XRotation = YRotation = 0;
        }
    };

    GeomDataType& GetGeomData(GeomDataType& data) const;
    virtual double GetRotation() const;
};

// src: PC_PDB_2019 0x1421e6540
double DisplayObjectBase::GetRotation() const
{
    GeomDataType geomData;
    return GetGeomData(geomData).Rotation;
}
}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetRotation

// @f4 0x1421e65b0  Scaleform/gfx/GFx_DisplayObject.cpp:1555
extern void Scaleform_Render_TreeNode_GetScale9Grid(uint64_t, uint64_t);
extern uint64_t Scaleform_GFx_DisplayObjectBase_GetRenderNode(void);

uint64_t Scaleform_GFx_DisplayObjectBase_GetScale9Grid(uint64_t argument1,uint64_t argument2)
{
  uint64_t renderNode;

  renderNode = Scaleform_GFx_DisplayObjectBase_GetRenderNode();
  Scaleform_Render_TreeNode_GetScale9Grid((uint64_t)(renderNode), (uint64_t)(argument2));
  return argument2;
}

// @f4 0x1421e65e0  Scaleform/gfx/GFx_DisplayObject.cpp:1395
namespace ns_Scaleform_GFx_DisplayObjectBase_GetTopMostMouseEntityDef {
// src: PC_PDB_2019 0x1421e65e0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, layouts, base classes, virtual slots, flag values)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (members)
        template <class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        template <class T>
        class Matrix2x4;
    }

    namespace GFx
    {
        class AvmInteractiveObjBase;

        // src: PDB 1.10.155 (slots 0-1)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
        };

        // src: PDB 1.10.155 (base, slot ActsAsButton)
        class AvmInteractiveObjBase : public AvmDisplayObjBase
        {
        public:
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
            virtual bool ActsAsButton() const = 0;
        };

        class DisplayObjectBase;
        class InteractiveObject;
        class Sprite;

        // src: PDB 1.10.155 (slot DefPointTestLocal)
        class CharacterDef
        {
        public:
            virtual ~CharacterDef();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual bool DefPointTestLocal(const Render::Point<float>& point, bool useShape,
                                           const DisplayObjectBase* instance) const;
        };

        // src: PDB 1.10.155 (members, Mask_Sprite, slots, GetVisible, TransformPointToLocal, GetParent, IsSprite,
        // HasAvmObject, GetAvmObjImpl, CharToSprite_Unsafe, GetTopMostMouseEntityDef)
        class DisplayObjectBase
        {
        public:
            enum FlagMasks
            {
                Mask_Sprite = 0x400
            };

            virtual ~DisplayObjectBase();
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
            virtual bool GetVisible() const;

            void TransformPointToLocal(Render::Point<float>* local, const Render::Point<float>& global, bool flag = true,
                                       const Render::Matrix2x4<float>* matrix = 0) const;

            InteractiveObject* GetParent() const { return pParent; }
            bool IsSprite() const { return (Flags & Mask_Sprite) != 0; }
            bool HasAvmObject() const { return AvmObjOffset != 0; }

            // the AVM part lives AvmObjOffset four-byte words into the object
            // forced inline, as the library declares it
            __forceinline const AvmDisplayObjBase* GetAvmObjImpl() const
            {
                return reinterpret_cast<const AvmDisplayObjBase*>(reinterpret_cast<const unsigned int*>(this) +
                                                                  AvmObjOffset);
            }

            Sprite* CharToSprite_Unsafe();

            InteractiveObject* GetTopMostMouseEntityDef(CharacterDef* pdef, const Render::Point<float>& pt, bool testAll,
                                                        const InteractiveObject* ignoreMC);

            uint8_t unknown008[0x30];
            union
            {
                InteractiveObject* pParent;
                uint8_t unknown038[0x8];
            };
            uint8_t unknown040[0x28];
            unsigned short ClipDepth;
            unsigned short Flags;
            unsigned char BlendMode;
            unsigned char AvmObjOffset;
            uint8_t unknown06e[0x2];
        };

        // src: PDB 1.10.155 (base, GetAvmIntObj, ActsAsButton)
        class InteractiveObject : public DisplayObjectBase
        {
        public:
            // GetAvmIntObj and ActsAsButton: forced inline, as the library declares them
            __forceinline const AvmInteractiveObjBase* GetAvmIntObj() const
            {
                return const_cast<AvmDisplayObjBase*>(GetAvmObjImpl())->ToAvmInteractiveObjBase();
            }

            __forceinline bool ActsAsButton() const
            {
                if (HasAvmObject())
                {
                    return GetAvmIntObj()->ActsAsButton();
                }
                return false;
            }

        };

        // src: PDB 1.10.155 (base, slot GetHitAreaHolder)
        class Sprite : public InteractiveObject
        {
        public:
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
            virtual void unknownVirtual338();
            virtual void unknownVirtual340();
            virtual void unknownVirtual348();
            virtual void unknownVirtual350();
            virtual void unknownVirtual358();
            virtual void unknownVirtual360();
            virtual void unknownVirtual368();
            virtual void unknownVirtual370();
            virtual void unknownVirtual378();
            virtual void unknownVirtual380();
            virtual void unknownVirtual388();
            virtual void unknownVirtual390();
            virtual void unknownVirtual398();
            virtual void unknownVirtual3a0();
            virtual void unknownVirtual3a8();
            virtual void unknownVirtual3b0();
            virtual void unknownVirtual3b8();
            virtual void unknownVirtual3c0();
            virtual Sprite* GetHitAreaHolder() const;
        };

        // forced inline, as the library declares it
        __forceinline Sprite* DisplayObjectBase::CharToSprite_Unsafe()
        {
            return static_cast<Sprite*>(this);
        }

        // the innermost parent sprite under the point that takes mouse input, skipping ignoreMC
        InteractiveObject* DisplayObjectBase::GetTopMostMouseEntityDef(CharacterDef* pdef, const Render::Point<float>& pt,
                                                                       bool testAll, const InteractiveObject* ignoreMC)
        {
            if (!GetVisible())
            {
                return 0;
            }

            Render::Point<float> p;
            TransformPointToLocal(&p, pt);

            if (ClipDepth == 0 && pdef->DefPointTestLocal(p, true, this))
            {
                InteractiveObject* parent = GetParent();
                while (parent && parent->IsSprite())
                {
                    Sprite* sprite = parent->CharToSprite_Unsafe();
                    if (testAll || parent->ActsAsButton() ||
                        (sprite->GetHitAreaHolder() && sprite->GetHitAreaHolder()->ActsAsButton()))
                    {
                        if (!ignoreMC || ignoreMC != parent)
                        {
                            return parent;
                        }
                    }
                    parent = parent->GetParent();
                }
            }
            return 0;
        }
    }
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetTopMostMouseEntityDef

// @f4 0x1421e6720  Scaleform/gfx/GFx_DisplayObject.cpp:801
namespace ns_Scaleform_GFx_DisplayObjectBase_GetVersion {
namespace Scaleform
{
namespace GFx
{
class MovieDefImpl
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual unsigned int GetVersion() const;
};

class DisplayObjectBase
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
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual void Unknown58();
    virtual void Unknown59();
    virtual void Unknown60();
    virtual void Unknown61();
    virtual void Unknown62();
    virtual void Unknown63();
    virtual void Unknown64();
    virtual void Unknown65();
    virtual MovieDefImpl* GetResourceMovieDef() const;

    unsigned int GetVersion() const;
};

// src: PC_PDB_2019 0x1421e6720
unsigned int DisplayObjectBase::GetVersion() const
{
    return GetResourceMovieDef()->GetVersion();
}
}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetVersion

// @f4 0x1421e6740  Scaleform/gfx/GFx_DisplayObject.cpp:225
namespace ns_Scaleform_GFx_DisplayObjectBase_GetViewMatrix3D {
// src: PC_PDB_2019 0x1421e6740

namespace Scaleform {
namespace Render {

template <class T>
struct Matrix3x4 {
    T e[12];
};

} // namespace Render

namespace GFx {

struct PerspectiveDataType {
    unsigned char reserved[0x20];
    unsigned int matrix[12];
};

struct OwnerRecord {
    unsigned char reserved[0x0a];
    unsigned short Word;
};

struct OwnerTable {
    unsigned char reserved[0x28];
    OwnerRecord* owners[1];
};

struct RenderNodePage {
    unsigned char reserved0[0x20];
    OwnerTable* table;
    unsigned char reserved1[0x18];
    unsigned char nodes[1];
};

struct DisplayObjectBase {
    virtual void reservedSlot0() = 0;
    virtual void reservedSlot1() = 0;
    virtual void reservedSlot2() = 0;
    virtual void reservedSlot3() = 0;
    virtual void reservedSlot4() = 0;
    virtual void reservedSlot5() = 0;
    virtual void reservedSlot6() = 0;
    virtual void reservedSlot7() = 0;
    virtual void reservedSlot8() = 0;

    virtual bool GetViewMatrix3D(Render::Matrix3x4<float>* m, bool bInherit) const;

    unsigned char reservedVptr[0x30];
    DisplayObjectBase* pParentChar;
    unsigned char reservedAfterParent[8];
    void* pRenNode;
    unsigned char reservedAfterNode[8];
    PerspectiveDataType* pPerspectiveData;
    unsigned char tail[0x10];
};

static inline OwnerRecord* FindOwner(void* node)
{
    RenderNodePage* page = (RenderNodePage*)((uintptr_t)node & ~(uintptr_t)0xfff);
    intptr_t offset = (intptr_t)node - (intptr_t)page - 0x38;
    return page->table->owners[(unsigned int)(offset / 56)];
}

bool DisplayObjectBase::GetViewMatrix3D(Render::Matrix3x4<float>* m, bool bInherit) const
{
    if (pRenNode)
    {
        OwnerRecord* owner = FindOwner(pRenNode);
        unsigned char kind = (unsigned char)(owner->Word >> 11);
        if (kind & 1u)
        {
            unsigned int* dst = (unsigned int*)m;
            const unsigned int* src = pPerspectiveData->matrix;
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            dst[3] = src[3];
            dst[4] = src[4];
            dst[5] = src[5];
            dst[6] = src[6];
            dst[7] = src[7];
            dst[8] = src[8];
            dst[9] = src[9];
            dst[10] = src[10];
            dst[11] = src[11];
            return true;
        }
    }
    if (!bInherit)
        return false;
    if (!pParentChar)
        return false;
    return pParentChar->GetViewMatrix3D(m, bInherit);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetViewMatrix3D

// @f4 0x1421e6810  Scaleform/gfx/GFx_PlayerImpl.h:757
namespace ns_Scaleform_GFx_MovieImpl_GetVisibleFrameRectInTwips {
struct MovieImpl;

struct MovieImpl
{
    uint8_t pad0[0xf0];
    unsigned char mf0; // +0xf0
    void* GetVisibleFrameRectInTwips();
};


void* MovieImpl::GetVisibleFrameRectInTwips()
{
    return &mf0;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetVisibleFrameRectInTwips

// @f4 0x1421e68f0  Scaleform/gfx/GFx_DisplayObject.cpp:661
namespace ns_Scaleform_GFx_DisplayObjectBase_GetWorldCxform {
namespace Scaleform {
namespace GFx {

class InteractiveObject; // forward

// src: PC_PDB_2019 0x1421e68f0
class DisplayObjectBase {
public:
    char pad00[0x38];
    InteractiveObject* pParent; // 0x38
    char pad40[8];
    void* pRenNode; // 0x48: Scaleform::Ptr<Scaleform::Render::TreeNode>
};

} // namespace GFx

namespace Render {

class TreeNode; // forward

class Cxform {
public:
    float M[2][4]; // 32 bytes
};

} // namespace Render
} // namespace Scaleform

extern "C" unsigned char Scaleform_Render_Cxform_Identity[]; // Scaleform::Render::Cxform::Identity (32 bytes)

// Scaleform::Render::Cxform::Prepend
void Scaleform_Render_Cxform_Prepend(Scaleform::Render::Cxform* thisptr, const Scaleform::Render::Cxform* other);

// The transform stored for a render tree node, found through its page table. // src: reasoned
inline const Scaleform::Render::Cxform* GetNodeCxform(Scaleform::Render::TreeNode* pNode) {
    uintptr_t pageBase = reinterpret_cast<uintptr_t>(pNode) & 0xFFFFFFFFFFFFF000ULL;
    void** pages = *reinterpret_cast<void***>(pageBase + 0x20);
    __int64 offset = reinterpret_cast<__int64>(pNode) - static_cast<__int64>(pageBase) - 0x38;
    unsigned int index = static_cast<unsigned int>(offset / 0x38);
    return reinterpret_cast<const Scaleform::Render::Cxform*>(
        reinterpret_cast<uintptr_t*>(reinterpret_cast<uintptr_t>(pages) + 0x28)[index] + 0x50);
}

// Scaleform::GFx::DisplayObjectBase::GetWorldCxform // src: PC_PDB_2019 0x1421e68f0
void GetWorldCxform(Scaleform::GFx::DisplayObjectBase* thisptr, Scaleform::Render::Cxform* pcxform) {
    Scaleform::GFx::InteractiveObject* pParent = thisptr->pParent;
    Scaleform::Render::TreeNode* pRenNode;
    const Scaleform::Render::Cxform* pCxform;
    if (pParent != nullptr) {
        GetWorldCxform(reinterpret_cast<Scaleform::GFx::DisplayObjectBase*>(pParent), pcxform);
        pRenNode = static_cast<Scaleform::Render::TreeNode*>(thisptr->pRenNode);
        if (pRenNode != nullptr)
            pCxform = GetNodeCxform(pRenNode);
        else
            pCxform = reinterpret_cast<const Scaleform::Render::Cxform*>(Scaleform_Render_Cxform_Identity);
        Scaleform_Render_Cxform_Prepend(pcxform, pCxform);
    } else {
        pRenNode = static_cast<Scaleform::Render::TreeNode*>(thisptr->pRenNode);
        if (pRenNode != nullptr)
            pCxform = GetNodeCxform(pRenNode);
        else
            pCxform = reinterpret_cast<const Scaleform::Render::Cxform*>(Scaleform_Render_Cxform_Identity);
        *reinterpret_cast<__m128*>(&pcxform->M[0][0]) = *reinterpret_cast<const __m128*>(&pCxform->M[0][0]);
        *reinterpret_cast<__m128*>(&pcxform->M[1][0]) = *reinterpret_cast<const __m128*>(&pCxform->M[1][0]);
    }
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetWorldCxform

// @f4 0x1421e69f0  Scaleform/gfx/GFx_DisplayObject.cpp:602
namespace ns_Scaleform_GFx_DisplayObjectBase_GetWorldMatrix3D_Render {
// src: PC_PDB_2019 0x1421e69f0
namespace Scaleform {
namespace Render {
template <class T> class Matrix3x4Data { public: T M[3][4]; };
template <class T> class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    void Prepend(const Matrix3x4& m);
};
}
namespace GFx {

class DisplayObjectBase
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual const Render::Matrix3x4<float>& GetMatrix3D() const; // slot 4 (+0x20)
    char pad08[0x30];
    DisplayObjectBase* pParent; // +0x38

    void GetWorldMatrix3D(Render::Matrix3x4<float>* pmat) const;
};

void DisplayObjectBase::GetWorldMatrix3D(Render::Matrix3x4<float>* pmat) const
{
    if (pParent)
    {
        pParent->GetWorldMatrix3D(pmat);
        pmat->Prepend(GetMatrix3D());
    }
    else
    {
        *pmat = GetMatrix3D();
    }
}

}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetWorldMatrix3D_Render

// @f4 0x1421e6a90  Scaleform/gfx/GFx_DisplayObject.cpp:589
namespace ns_Scaleform_GFx_DisplayObjectBase_GetWorldMatrix_Render {
// src: PC_PDB_2019 0x1421e6a90
// Scaleform/GFx/GFx_DisplayObject.cpp: the world matrix is the parent's world matrix with
// this object's local matrix prepended.

namespace Scaleform
{
namespace Render
{
    template <typename T>
    class Matrix2x4Data
    {
    public:
        T M[2][4];
    };

    template <typename T>
    class Matrix2x4 : public Matrix2x4Data<T>
    {
    public:
        Matrix2x4& operator=(const Matrix2x4& m)
        {
            this->M[0][0] = m.M[0][0]; this->M[0][1] = m.M[0][1]; this->M[0][2] = m.M[0][2]; this->M[0][3] = m.M[0][3];
            this->M[1][0] = m.M[1][0]; this->M[1][1] = m.M[1][1]; this->M[1][2] = m.M[1][2]; this->M[1][3] = m.M[1][3];
            return *this;
        }

        Matrix2x4& Prepend(const Matrix2x4& m);
    };
}

namespace GFx
{
    typedef Render::Matrix2x4<float> Matrix;

    class InteractiveObject;

    class DisplayObjectBase
    {
    public:
        virtual ~DisplayObjectBase();
        virtual void SetMatrix(const Matrix& m);
        virtual const Matrix& GetMatrix() const;

        InteractiveObject* GetParent() const { return pParent; }
        void GetWorldMatrix(Matrix* pmat) const;

        void* pWeakProxy;                // 0x08
        int RefCount;                    // 0x10
        void* pLog;                      // 0x18
        void* pASRoot;                   // 0x20
        unsigned int Id;                 // 0x28
        int Depth;                       // 0x2c
        unsigned int CreateFrame;        // 0x30
        InteractiveObject* pParent;      // 0x38
    };

    class InteractiveObject : public DisplayObjectBase
    {
    };

    void DisplayObjectBase::GetWorldMatrix(Matrix* pmat) const
    {
        InteractiveObject* pparent = GetParent();
        if (pparent)
        {
            pparent->GetWorldMatrix(pmat);
            pmat->Prepend(GetMatrix());
        }
        else
        {
            *pmat = GetMatrix();
        }
    }
}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetWorldMatrix_Render

// @f4 0x1421e6b10  Scaleform/gfx/GFx_DisplayObject.cpp:1278
namespace ns_Scaleform_GFx_DisplayObjectBase_GetX {
namespace Scaleform { namespace GFx {

struct Matrix2F
{
    float Mat[2][4];
    Matrix2F()
    {
        Mat[0][0] = 1.0f; Mat[0][1] = 0.0f; Mat[0][2] = 0.0f; Mat[0][3] = 0.0f;
        Mat[1][0] = 0.0f; Mat[1][1] = 1.0f; Mat[1][2] = 0.0f; Mat[1][3] = 0.0f;
    }
};

class DisplayObjectBase
{
public:
    struct GeomDataType
    {
        int X, Y;                   // 0x00 (twips)
        double XScale, YScale;      // 0x08
        double Rotation;            // 0x18
        Matrix2F OrigMatrix;        // 0x20
        double Z;                   // 0x40
        double ZScale;              // 0x48
        double XRotation;           // 0x50
        double YRotation;           // 0x58

        GeomDataType()
        {
            X = 0; Y = 0;
            XScale = YScale = 100.0;
            Rotation = XRotation = YRotation = 0.0;
            Z = 0.0;
            ZScale = 100.0;
        }
    };

    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void Dummy53();
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void Dummy66();
    virtual void Dummy67();
    virtual void Dummy68();
    virtual void Dummy69();
    virtual double GetX() const;

    GeomDataType& GetGeomData(GeomDataType& geomData) const;
};

// src: PC_PDB_2019 0x1421e6b10
double DisplayObjectBase::GetX() const
{
    GeomDataType geomData;
    return GetGeomData(geomData).X * (1.0 / 20.0);
}

}}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetX

// @f4 0x1421e6b90  Scaleform/gfx/GFx_DisplayObject.cpp:1320
namespace ns_Scaleform_GFx_DisplayObjectBase_GetXRotation {
namespace Scaleform {
namespace Render {

template <class T>
class Matrix2x4 {
public:
    T Rows[2][4];

    Matrix2x4() {
        SetIdentity();
    }

    void SetIdentity() {
        Rows[0][0] = 1.0f; Rows[0][1] = 0.0f; Rows[0][2] = 0.0f; Rows[0][3] = 0.0f;
        Rows[1][0] = 0.0f; Rows[1][1] = 1.0f; Rows[1][2] = 0.0f; Rows[1][3] = 0.0f;
    }
};

} // namespace Render

namespace GFx {

class DisplayObjectBase {
public:
    struct GeomDataType {
        int X;
        int Y;
        double XScale;
        double YScale;
        double Rotation;
        Render::Matrix2x4<float> OrigMatrix;
        double Z;
        double ZScale;
        double XRotation;
        double YRotation;

        GeomDataType() {
            X = 0;
            Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0.0;
            Z = 0.0;
            ZScale = 100.0;
            XRotation = YRotation = 0.0;
        }
    };

    virtual ~DisplayObjectBase();
    virtual double GetXRotation() const;

    GeomDataType& GetGeomData(GeomDataType& geomData) const;
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421e6b90
double Scaleform::GFx::DisplayObjectBase::GetXRotation() const
{
    GeomDataType geomData;
    return GetGeomData(geomData).XRotation;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetXRotation

// @f4 0x1421e6c00  Scaleform/gfx/GFx_DisplayObject.cpp:1296
namespace ns_Scaleform_GFx_DisplayObjectBase_GetXScale {
namespace Scaleform {
namespace GFx {
class DisplayObjectBase {
public:
    struct GeomDataType {
        int X, Y;
        double XScale, YScale, Rotation;
        __m128 matrixRow0, matrixRow1;
        double Z, ZScale, XRotation, YRotation;

        GeomDataType()
            : matrixRow0(_mm_setr_ps(1, 0, 0, 0)), matrixRow1(_mm_setr_ps(0, 1, 0, 0))
        {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0;
            Z = 0;
            ZScale = 100.0;
            XRotation = YRotation = 0;
        }
    };

    GeomDataType& GetGeomData(GeomDataType& data) const;
    virtual double GetXScale() const;
};

// src: PC_PDB_2019 0x1421e6c00
double DisplayObjectBase::GetXScale() const
{
    GeomDataType geomData;
    return GetGeomData(geomData).XScale;
}
}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetXScale

// @f4 0x1421e6c70  Scaleform/gfx/GFx_DisplayObject.cpp:1284
namespace ns_Scaleform_GFx_DisplayObjectBase_GetY {
namespace Scaleform {
namespace GFx {

extern __declspec(align(16)) const float xmm_0000000000000000000000003f800000[4];
extern __declspec(align(16)) const float xmm_00000000000000003f80000000000000[4];
extern const double real_4059000000000000;
extern __declspec(align(16)) const double xmm_40590000000000000000000000000000[2];
extern const double real_3fa999999999999a;

class DisplayObjectBase {
public:
    struct GeomDataType {
        int x;
        int y;
        double left;
        double top;
        double depth;
        __m128 matrix;
        __m128 color;
        __m128d bounds;
        __m128 padding;
    };

    GeomDataType& GetGeomData(GeomDataType& data) const;
    // real name: Scaleform::GFx::DisplayObjectBase::GetY
    // src: PC_PDB_2019 0x1421e6c70
    virtual double GetY() const;
};

double DisplayObjectBase::GetY() const
{
    __m128 m = _mm_load_ps(xmm_0000000000000000000000003f800000);
    __m128 c = _mm_load_ps(xmm_00000000000000003f80000000000000);
    GeomDataType geomData;
    geomData.x = 0;
    geomData.y = 0;
    geomData.matrix = m;
    geomData.color = c;
    double v = real_4059000000000000;
    geomData.top = v;
    geomData.left = v;
    __m128 z = _mm_setzero_ps();
    _mm_store_sd(&geomData.depth, _mm_castps_pd(z));
    __m128d b = _mm_load_pd(xmm_40590000000000000000000000000000);
    geomData.padding = z;
    geomData.bounds = b;
    return (double)GetGeomData(geomData).y * real_3fa999999999999a;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetY

// @f4 0x1421e6cf0  Scaleform/gfx/GFx_DisplayObject.cpp:1326
namespace ns_Scaleform_GFx_DisplayObjectBase_GetYRotation {
namespace Scaleform { namespace GFx {

struct Matrix2F
{
    float Mat[2][4];
    Matrix2F()
    {
        Mat[0][0] = 1.0f; Mat[0][1] = 0.0f; Mat[0][2] = 0.0f; Mat[0][3] = 0.0f;
        Mat[1][0] = 0.0f; Mat[1][1] = 1.0f; Mat[1][2] = 0.0f; Mat[1][3] = 0.0f;
    }
};

class DisplayObjectBase
{
public:
    struct GeomDataType
    {
        int X, Y;                   // 0x00 (twips)
        double XScale, YScale;      // 0x08
        double Rotation;            // 0x18
        Matrix2F OrigMatrix;        // 0x20
        double Z;                   // 0x40
        double ZScale;              // 0x48
        double XRotation;           // 0x50
        double YRotation;           // 0x58

        GeomDataType()
        {
            X = 0; Y = 0;
            XScale = YScale = 100.0;
            Rotation = XRotation = YRotation = 0.0;
            Z = 0.0;
            ZScale = 100.0;
        }
    };

    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void Dummy53();
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void Dummy66();
    virtual void Dummy67();
    virtual void Dummy68();
    virtual void Dummy69();
    virtual double GetYRotation() const;

    GeomDataType& GetGeomData(GeomDataType& geomData) const;
};

// src: PC_PDB_2019 0x1421e6cf0
double DisplayObjectBase::GetYRotation() const
{
    GeomDataType geomData;
    return GetGeomData(geomData).YRotation;
}

}}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetYRotation

// @f4 0x1421e6d60  Scaleform/gfx/GFx_DisplayObject.cpp:1302
namespace ns_Scaleform_GFx_DisplayObjectBase_GetYScale {
namespace Scaleform {
namespace GFx {
class DisplayObjectBase {
public:
    struct GeomDataType {
        int X, Y;
        double XScale, YScale, Rotation;
        __m128 matrixRow0, matrixRow1;
        double Z, ZScale, XRotation, YRotation;

        GeomDataType()
            : matrixRow0(_mm_setr_ps(1, 0, 0, 0)), matrixRow1(_mm_setr_ps(0, 1, 0, 0))
        {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0;
            Z = 0;
            ZScale = 100.0;
            XRotation = YRotation = 0;
        }
    };

    GeomDataType& GetGeomData(GeomDataType& data) const;
    virtual double GetYScale() const;
};

// src: PC_PDB_2019 0x1421e6d60
double DisplayObjectBase::GetYScale() const
{
    GeomDataType geomData;
    return GetGeomData(geomData).YScale;
}
}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetYScale

// @f4 0x1421e6dd0  Scaleform/gfx/GFx_DisplayObject.cpp:1290
namespace ns_Scaleform_GFx_DisplayObjectBase_GetZ {
namespace Scaleform {
namespace GFx {
class DisplayObjectBase {
public:
    struct GeomDataType {
        int X, Y;
        double XScale, YScale, Rotation;
        __m128 matrixRow0, matrixRow1;
        double Z, ZScale, XRotation, YRotation;

        GeomDataType()
            : matrixRow0(_mm_setr_ps(1, 0, 0, 0)), matrixRow1(_mm_setr_ps(0, 1, 0, 0))
        {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0;
            Z = 0;
            ZScale = 100.0;
            XRotation = YRotation = 0;
        }
    };

    GeomDataType& GetGeomData(GeomDataType& data) const;
    virtual double GetZ() const;
};

// src: PC_PDB_2019 0x1421e6dd0
double DisplayObjectBase::GetZ() const
{
    GeomDataType geomData;
    return GetGeomData(geomData).Z;
}
}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetZ

// @f4 0x1421e6e40  Scaleform/gfx/GFx_DisplayObject.cpp:1308
namespace ns_Scaleform_GFx_DisplayObjectBase_GetZScale {
namespace Scaleform {
namespace Render {

template <class T>
class Matrix2x4 {
public:
    T Rows[2][4];

    Matrix2x4() {
        SetIdentity();
    }

    void SetIdentity() {
        Rows[0][0] = 1.0f; Rows[0][1] = 0.0f; Rows[0][2] = 0.0f; Rows[0][3] = 0.0f;
        Rows[1][0] = 0.0f; Rows[1][1] = 1.0f; Rows[1][2] = 0.0f; Rows[1][3] = 0.0f;
    }
};

} // namespace Render

namespace GFx {

class DisplayObjectBase {
public:
    struct GeomDataType {
        int X;
        int Y;
        double XScale;
        double YScale;
        double Rotation;
        Render::Matrix2x4<float> OrigMatrix;
        double Z;
        double ZScale;
        double XRotation;
        double YRotation;

        GeomDataType() {
            X = 0;
            Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0.0;
            Z = 0.0;
            ZScale = 100.0;
            XRotation = YRotation = 0.0;
        }
    };

    virtual ~DisplayObjectBase();
    virtual double GetZScale() const;

    GeomDataType& GetGeomData(GeomDataType& geomData) const;
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421e6e40
double Scaleform::GFx::DisplayObjectBase::GetZScale() const
{
    GeomDataType geomData;
    return GetGeomData(geomData).ZScale;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetZScale

// @f4 0x1421e6eb0  Scaleform/gfx/GFx_DisplayObject.cpp:736
namespace ns_Scaleform_GFx_DisplayObjectBase_GlobalToLocal3D {
struct Vec2 {
    float x;
    float y;
    uint32_t unk08;
};

void Scaleform_GFx_DisplayObjectBase_GlobalToLocal(void* self, float* out);

Vec2* Scaleform_GFx_DisplayObjectBase_GlobalToLocal3D(void* self, Vec2* result)
{
    float tmp[2];
    Scaleform_GFx_DisplayObjectBase_GlobalToLocal(self, tmp);
    result->unk08 = 0;
    result->x = tmp[0];
    result->y = tmp[1];
    return result;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GlobalToLocal3D

// @f4 0x1421e6ef0  Scaleform/gfx/GFx_DisplayObject.cpp:717
namespace ns_Scaleform_GFx_DisplayObjectBase_GlobalToLocal {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObject.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421e6ef0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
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
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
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
class   WeakPtrProxy;
class RefCountImplCore
{
protected:
    int    RefCount;
public:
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
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point()                     { }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
};
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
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
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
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
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
};
class Event : public Waitable, public AcquireInterface
{
};
}
namespace Scaleform {
class AmpStats : public RefCountBase<AmpStats, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point3
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
class FilterSet;
}}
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
namespace Scaleform { namespace GFx {
class InteractiveObject;
}}
namespace Scaleform { namespace Render {
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
}}
namespace Scaleform {
namespace GFx {
using Render::Matrix2F;
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
}}
namespace Scaleform {
namespace GFx {
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class RTHandle
{
};
template<class C>
class DisplayHandle : public RTHandle
{
};
class Entry
{
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft,  ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase;
class Viewport : public Render::Viewport
{
public:
    float Scale;
    float AspectRatio;
};
class Value : public ListNode<Value>
{
    friend class MovieImpl;
protected:
    class ObjectInterface : public NewOverrideBase<StatMV_Other_Mem>
    {
    };
};
typedef Render::DisplayHandle<Render::TreeRoot> MovieDisplayHandle;
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
    enum ScaleModeType
    {
        SM_NoScale,
        SM_ShowAll,
        SM_ExactFit,
        SM_NoBorder
    };
    enum AlignType
    {
        Align_Center,
        Align_TopCenter,
        Align_BottomCenter,
        Align_CenterLeft,
        Align_CenterRight,
        Align_TopLeft,
        Align_TopRight,
        Align_BottomLeft,
        Align_BottomRight
    };
};
}}
namespace Scaleform {
namespace GFx {
class LoadQueueEntry;
class MovieDefRootNode;
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
protected:
    MovieImpl*          pMovieImpl;
public:
    inline MovieImpl* GetMovieImpl() const  { return pMovieImpl; }
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
	Render::PointF GlobalToLocal(const Render::PointF &ptIn) const;
    void                        TransformPointToLocal(Render::PointF *p, const Render::PointF & pt,
                                                      bool bPtInParentSpace = true, const Matrix2F *mat = 0) const;
public:
    MovieImpl*        GetMovieImpl() const    { return pASRoot->GetMovieImpl(); }
protected:
    ASMovieRootBase*        pASRoot;
};
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform { namespace GFx {
class MouseState
{
};
}}
namespace Scaleform { namespace Render {
class ScreenToWorld
{
public:
    void SetNormalizedScreenCoords(float nsx, float nsy) { Sx=nsx; Sy=-nsy; }
private:
    float Sx, Sy;
};
}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    struct LevelInfo
    {
    };
    LoadQueueEntry*     pLoadQueueHead;
    UInt32              LastLoadQueueEntryCnt;
    Ptr<AmpStats> AdvanceStats;
public:
    void                        SetNormalizedScreenCoords(const Render::PointF &pt);
public:
    Value::ObjectInterface*     pObjectInterface;
    MemoryHeap*                 pHeap;
    Ptr<MovieDefImpl>           pMainMovieDef;
    InteractiveObject*          pMainMovie;
    ArrayLH<LevelInfo, StatMV_Other_Mem>  MovieLevels;
    List<MovieDefRootNode>      RootMovieDefNodes;
    Ptr<StateBagImpl>           pStateBag;
    Ptr<Render::TreeRoot>       pRenderRoot;
    MovieDisplayHandle          hDisplayRoot;
    Ptr<Render::TreeContainer>  pTopMostRoot;
    GFx::Viewport               mViewport;
    float                       PixelScale;
    float                       ViewScaleX, ViewScaleY;
    float                       ViewOffsetX, ViewOffsetY;
    ScaleModeType               ViewScaleMode;
    AlignType                   ViewAlignment;
    RectF                       VisibleFrameRect;
    RectF                       SafeRect;
    Matrix                      ViewportMatrix;
    Render::ScreenToWorld       ScreenToWorld;
};
inline     void MovieImpl::SetNormalizedScreenCoords(const Render::PointF &mousePos)
{
    float nsx = 2.f * ((mousePos.x - PixelsToTwips(ViewOffsetX)) / VisibleFrameRect.Width()) - 1.0f;
    float nsy = 2.f * ((mousePos.y - PixelsToTwips(ViewOffsetY)) / VisibleFrameRect.Height()) - 1.0f;
    ScreenToWorld.SetNormalizedScreenCoords(nsx, nsy);
}
}}
namespace Scaleform { namespace GFx {
Render::PointF DisplayObjectBase::GlobalToLocal(const Render::PointF &ptIn) const
{
    Render::PointF ptOut;
    MovieImpl *proot = GetMovieImpl();
    if (proot)
    {
        float wx = (ptIn.x - proot->ViewOffsetX) / proot->ViewScaleX;
        float wy = (ptIn.y - proot->ViewOffsetY) / proot->ViewScaleY;
        proot->SetNormalizedScreenCoords(Render::PointF(wx, wy));
        TransformPointToLocal(&ptOut, ptIn, false);
    }
    return ptOut;
}
}}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GlobalToLocal

// @f4 0x1421e71b0  Scaleform/gfx/GFx_DisplayObject.cpp:858
namespace ns_Scaleform_GFx_DisplayObjectBase_InvalidateHitResult {
struct DisplayObjectBase {
    uint8_t unk00[0x6a];
    uint16_t flags;
    void InvalidateHitResult();
};

void DisplayObjectBase::InvalidateHitResult()
{
    flags &= 0xfff3;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_InvalidateHitResult

// @f4 0x1421e71c0  Scaleform/gfx/GFx_DisplayObject.cpp:631
namespace ns_Scaleform_GFx_DisplayObjectBase_Is3D_bool {
namespace Scaleform {
class WeakPtrProxy;
template<class T, int Stat> class RefCountBaseWeakSupport {
    int RefCount;
    WeakPtrProxy* pWeakProxy;
public:
    virtual ~RefCountBaseWeakSupport();
};
template<class T> class Ptr {
    T* pObject;
public:
    T* GetPtr() const { return pObject; }
};

namespace Render {
class TreeCacheNode;
namespace ContextImpl {
class Context;
class EntryChange;
class EntryData {
protected:
    unsigned short Type;
    unsigned short Flags;
public:
    virtual ~EntryData();
};

class Entry {
    EntryChange* pChange;
    size_t RefCount;
    uintptr_t NativeAndFlags;
    TreeCacheNode* pRenderData;
    Entry* pParent;
    struct PropagateNode {
        PropagateNode* pPrev;
        PropagateNode* pNext;
    } Propagate;
protected:
    const EntryData* GetReadOnlyData() const;
};

struct EntryPage;
enum { EntryPageAlignment = 4096, EntriesPerPage = 72 };
struct SnapshotPage {
    SnapshotPage* pPrev;
    SnapshotPage* pNext;
    EntryPage* pEntryPage;
    SnapshotPage* pOlder;
    SnapshotPage* pNewer;
    EntryData* Data[EntriesPerPage];
};
struct EntryPage {
    EntryPage* pPrev;
    EntryPage* pNext;
    unsigned UseCount;
    Context* pContext;
    SnapshotPage* pActivePage;
    SnapshotPage* pDisplayPage;
    SnapshotPage* pCapturedPage;
    Entry Entries[EntriesPerPage];
};

inline const EntryData* Entry::GetReadOnlyData() const
{
    const EntryPage* page = reinterpret_cast<const EntryPage*>(
        reinterpret_cast<uintptr_t>(this) & ~uintptr_t(EntryPageAlignment - 1));
    unsigned index = static_cast<unsigned>(this - page->Entries);
    return page->pActivePage->Data[index];
}
}

class TreeNode : public ContextImpl::Entry {
public:
    class NodeData : public ContextImpl::EntryData {
        enum { Has3D = 0x200 };
    public:
        bool Is3D() const { return (Flags & Has3D) != 0; }
    };
    bool Is3D() const { return static_cast<const NodeData*>(GetReadOnlyData())->Is3D(); }
};
}

namespace GFx {
class ASMovieRootBase;
class InteractiveObject;
class ResourceId { unsigned Id; };
template<class T> class LogBase {
public:
    virtual ~LogBase();
};
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>,
                          public LogBase<DisplayObjectBase> {
    ASMovieRootBase* pASRoot;
    ResourceId Id;
    int Depth;
    unsigned CreateFrame;
    union {
        InteractiveObject* pParent;
        DisplayObjectBase* pParentChar;
    };
    float LastHitTestX, LastHitTestY;
    Ptr<Render::TreeNode> pRenNode;
public:
    bool Is3D(bool inherit) const;
};

// src: PC_PDB_2019 0x1421e71c0
bool DisplayObjectBase::Is3D(bool inherit) const
{
    bool is3D = pRenNode.GetPtr() && pRenNode.GetPtr()->Is3D();
    if (inherit) {
        if (is3D)
            return true;
        if (pParentChar)
            return pParentChar->Is3D(inherit);
    }
    return is3D;
}
}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_Is3D_bool

// @f4 0x1421e7240  Scaleform/gfx/GFx_DisplayObject.h:881
namespace ns_Scaleform_GFx_DisplayObject_IsAVM1 {
struct DisplayObject;
struct ASMovieRootBase;

struct DisplayObject
{
    uint8_t pad0[0x20];
    ASMovieRootBase* m20; // +0x20
    bool IsAVM1();
};

struct ASMovieRootBase
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};


bool DisplayObject::IsAVM1()
{
    return (m20->m20 == 1);
}
}   // namespace ns_Scaleform_GFx_DisplayObject_IsAVM1

// @f4 0x1421e7250  Scaleform/gfx/GFx_DisplayObject.cpp:1424
bool Scaleform_GFx_DisplayObjectBase_IsAncestor(int64_t self,int64_t ch)
{
  int64_t value1;

  value1 = *(int64_t *)(ch + 0x38);
  while( true ) {
    if (value1 == 0) {
      return 0;
    }
    if (value1 == self) break;
    value1 = *(int64_t *)(value1 + 0x38);
  }
  return 1;
}

// @f4 0x1421e7280  Scaleform/gfx/GFx_DisplayObject.cpp:1609
namespace ns_Scaleform_GFx_DisplayObjectBase_IsBatchingDisabled {
struct TreeNode
{
    uint64_t unk00;
    uint64_t refCount;
};

TreeNode* Scaleform_GFx_DisplayObjectBase_GetRenderNode();
bool Scaleform_Render_TreeNode_IsBatchingDisabled(TreeNode* object);
void Scaleform_Render_ContextImpl_Entry_destroyHelper(TreeNode* object);

bool Scaleform_GFx_DisplayObjectBase_IsBatchingDisabled()
{
    TreeNode* object = Scaleform_GFx_DisplayObjectBase_GetRenderNode();
    if (object != 0)
        ++object->refCount;

    bool result = Scaleform_Render_TreeNode_IsBatchingDisabled(object);

    if (object != 0 && --object->refCount == 0)
        Scaleform_Render_ContextImpl_Entry_destroyHelper(object);

    return result;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_IsBatchingDisabled

// @f4 0x1421e7300  Scaleform/gfx/GFx_DisplayObject.h:643
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_DisplayObjectBase_IsUsedAsMask()
{
    return false;
}

// @f4 0x1421e7310  Scaleform/gfx/GFx_DisplayObject.cpp:813
namespace ns_Scaleform_GFx_DisplayObjectBase_IsVerboseAction {
// virtual bool Scaleform::GFx::DisplayObjectBase::IsVerboseAction() const
// src: PC_PDB_2019 0x1421e7310
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    char pad[0x2f80];
    unsigned int Flag0 : 2;
    unsigned int VerboseAction : 1;
    bool IsVerboseAction() const { return VerboseAction; }
};

struct MovieDefRootNode;
class ASMovieRootBase
{
public:
    char pad[0x10];
    MovieImpl* pMovieImpl;
};

class DisplayObjectBase
{
public:
    virtual bool IsVerboseAction() const;
    char pad[0x18];
    ASMovieRootBase* pASRoot;
    char pad2[0x10];
    DisplayObjectBase* pParent;
    char pad3[0x6a - 0x40];
    unsigned short Flags2;
    bool IsTopLevel() const { return ((Flags2 >> 7) & 1) != 0; }

    MovieImpl* GetMovieImpl() const
    {
        const DisplayObjectBase* p = this;
        while (p)
        {
            if (p->IsTopLevel())
                return p->pASRoot->pMovieImpl;
            p = p->pParent;
        }
        return 0;
    }
};

// src: PC_PDB_2019 0x1421e7310
bool DisplayObjectBase::IsVerboseAction() const
{
    return GetMovieImpl()->IsVerboseAction();
}

}}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_IsVerboseAction

// @f4 0x1421e7350  Scaleform/gfx/GFx_PlayerImpl.h:972
namespace ns_Scaleform_GFx_MovieImpl_IsVerboseAction {
// src: PC_PDB_2019 0x1421e7350

namespace Scaleform
{
namespace GFx
{

class MovieImpl
{
public:
    bool IsVerboseAction() const;

    unsigned char m_unk0000[0x2f80];  // 0x0000
    unsigned long Flags;              // 0x2f80
};

}  // namespace GFx
}  // namespace Scaleform

bool Scaleform::GFx::MovieImpl::IsVerboseAction() const
{
    return (Flags >> 2) & 1;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_IsVerboseAction

// @f4 0x1421e7360  Scaleform/gfx/GFx_Log.h:183
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_LogBase_IsVerboseActionErrors()
{
    return true;
}

// @f4 0x1421e7370  Scaleform/gfx/GFx_DisplayObject.cpp:818
namespace ns_Scaleform_GFx_DisplayObjectBase_IsVerboseActionErrors {
namespace Scaleform {
class WeakPtrProxy;
class RefCountWeakSupportImpl {
    int refCount;
    WeakPtrProxy* weakProxy;
public:
    virtual ~RefCountWeakSupportImpl();
};
namespace GFx {
template<class T> class LogBase {
public:
    virtual ~LogBase();
    virtual bool IsVerboseActionErrors() const;
};
class MovieImpl {
public:
    bool SuppressesActionErrors() const {
        const unsigned flags = *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0x2f80);
        return (flags & 0x40) != 0;
    }
};
class ASMovieRootBase {
public:
    MovieImpl* GetMovieImpl() const {
        return *reinterpret_cast<MovieImpl* const*>(reinterpret_cast<const char*>(this) + 0x10);
    }
};
class InteractiveObject;
class DisplayObjectBase : public RefCountWeakSupportImpl, public LogBase<DisplayObjectBase> {
    ASMovieRootBase* movieRoot;
    InteractiveObject* GetParent() const {
        return *reinterpret_cast<InteractiveObject* const*>(reinterpret_cast<const char*>(this) + 0x38);
    }
    bool IsInteractiveObject() const {
        return (*reinterpret_cast<const uint16_t*>(reinterpret_cast<const char*>(this) + 0x6a) & 0x80) != 0;
    }
    MovieImpl* FindMovie() const;
public:
    virtual bool IsVerboseActionErrors() const;
};
class InteractiveObject : public DisplayObjectBase {};

inline MovieImpl* DisplayObjectBase::FindMovie() const
{
    const DisplayObjectBase* object = this;
    while (object) {
        if (object->IsInteractiveObject())
            return object->movieRoot->GetMovieImpl();
        object = object->GetParent();
    }
    return 0;
}

// src: PC_PDB_2019 0x1421e7370
bool DisplayObjectBase::IsVerboseActionErrors() const
{
    return !FindMovie()->SuppressesActionErrors();
}
}}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_IsVerboseActionErrors

// @f4 0x1421e7970  Scaleform/gfx/GFx_DisplayObject.h:448
namespace ns_Scaleform_GFx_DisplayObjectBase_LocalToGlobal {
struct Vec2 {
    float x;
    float y;
};

struct Vec3 {
    float x;
    float y;
    float z;
};

void Scaleform_GFx_DisplayObjectBase_Local3DToGlobal(void* self, void* out, Vec3* vec);

void* Scaleform_GFx_DisplayObjectBase_LocalToGlobal(void* self, void* out, const Vec2* ptIn)
{
    Vec3 vec;
    vec.x = ptIn->x;
    vec.y = ptIn->y;
    vec.z = 0.0f;
    Scaleform_GFx_DisplayObjectBase_Local3DToGlobal(self, out, &vec);
    return out;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_LocalToGlobal

// @f4 0x1421e79f0  Scaleform/gfx/GFx_DisplayObject.cpp:2035
namespace ns_Scaleform_GFx_DisplayObject_OnEvent {
// src: PC_PDB_2019 0x1421e79f0

namespace Scaleform
{
namespace GFx
{
class EventId;

class DisplayObject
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

    virtual bool OnEvent(const EventId& id);

private:
    // The object's state block is not described by the shared headers; the slot
    // number below selects where the event is handled.
    unsigned char m_state[0x65];
    unsigned char m_dispatchSlot;
};
}
}

bool Scaleform::GFx::DisplayObject::OnEvent(const EventId& id)
{
    if (m_dispatchSlot)
    {
        DisplayObject* target = (DisplayObject*)((char*)this + (size_t)m_dispatchSlot * 4);
        return target->OnEvent(id);
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_OnEvent

// @f4 0x1421e7a10  Scaleform/gfx/GFx_DisplayObject.h:567
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_DisplayObjectBase_OnEvent()
{
    return false;
}

// @f4 0x1421e7a20  Scaleform/gfx/GFx_DisplayObject.cpp:1644
namespace ns_Scaleform_GFx_DisplayObject_OnEventLoad {
// src: PC_PDB_2019 0x1421e7a20

namespace Scaleform
{
namespace GFx
{
class DisplayObject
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

    virtual void OnEventLoad();

private:
    unsigned char m_state[0x62];
    unsigned short m_flags;
    unsigned char m_gap;
    unsigned char m_dispatchSlot;
};
}
}

void Scaleform::GFx::DisplayObject::OnEventLoad()
{
    m_flags = (unsigned short)(m_flags | 0x2000);
    if (m_dispatchSlot)
    {
        DisplayObject* target = (DisplayObject*)((char*)this + 4 * (size_t)m_dispatchSlot);
        target->OnEventLoad();
    }
}
}   // namespace ns_Scaleform_GFx_DisplayObject_OnEventLoad

// @f4 0x1421e7a50  Scaleform/gfx/GFx_DisplayObject.h:569
struct FlagsObject
{
    uint8_t unk00[0x6a];
    uint16_t flags;
};

void Scaleform_GFx_DisplayObjectBase_OnEventLoad(FlagsObject* object)
{
    object->flags |= 0x2000;
}

// @f4 0x1421e7a60  Scaleform/gfx/GFx_DisplayObject.cpp:1651
typedef void (*Callback1V)(uint64_t);
extern void Scaleform_GFx_DisplayObjectBase_OnEventUnload(void);

void Scaleform_GFx_DisplayObject_OnEventUnload(int64_t self)
{
  uint8_t value1;

  Scaleform_GFx_DisplayObjectBase_OnEventUnload();
  if (*(int64_t *)(self + 0x70) != 0) {
    *(uint64_t *)(*(int64_t *)(self + 0x70) + 8) = 0;
  }
  value1 = *(uint8_t *)(self + 0x6d);
  if (value1 == 0) {
    return;
  }
                     ((Callback1V)(*(uint64_t *)(*(int64_t *)(self + (uint64_t)value1 * 4) + 0x50)))((uint64_t)(self + (uint64_t)value1 * 4));
  return;
}

// @f4 0x1421e7ab0  Scaleform/gfx/GFx_DisplayObject.cpp:823
namespace ns_Scaleform_GFx_DisplayObjectBase_OnEventUnload {
namespace Scaleform {
namespace Render {
class TreeNode;
class TreeContainer;
class FilterSet;
class Context;
template <class T> class Matrix2x4;
template <class T> class Matrix3x4;
template <class T> class Matrix4x4;
template <class T> class Point;
template <class T> class Rect;
enum BlendMode : int;
} // namespace Render
template <class T> class Ptr;
namespace GFx {
class DisplayObjectBase;
class InteractiveObject;
class FontManager;
class MovieDefImpl;
class CharacterDef;
class MovieImpl {
  public:
    void RemoveTopmostLevelCharacter(DisplayObjectBase* character);
};
class ASMovieRootBase {
  public:
    void* vtable;
    int refCount;
    MovieImpl* movieImpl;
    MovieImpl* GetMovieImpl() const { return movieImpl; }
};
class EventId {
  public:
    enum { Event_Unload = 4 };
    unsigned Id, WcharCode, KeyCode;
    union {
        unsigned char AsciiCode, ButtonId;
        unsigned TouchID;
    };
    unsigned char RollOverCnt;
    signed char ControllerIndex;
    unsigned char KeysState;
    signed char MouseWheelDelta;
    EventId(unsigned id)
        : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0), RollOverCnt(0), KeysState(0),
          MouseWheelDelta(0) {
        ControllerIndex = -1;
    }
};
class DisplayObjectBase {
    typedef Render::Matrix2x4<float> Matrix;
    typedef Render::Matrix3x4<float> Matrix3F;
    typedef Render::Matrix4x4<float> Matrix4F;
    typedef Render::Point<float> PointF;
    typedef Render::Rect<float> RectF;
    enum TopMostResult : int;
    struct TopMostDescr;
    virtual ~DisplayObjectBase();
    virtual Ptr<Render::TreeNode> CreateRenderNode(Render::Context&) const = 0;
    virtual const Matrix& GetMatrix() const;
    virtual void SetMatrix(const Matrix&);
    virtual const Matrix3F& GetMatrix3D() const;
    virtual void SetMatrix3D(const Matrix3F&);
    virtual bool GetProjectionMatrix3D(Matrix4F*, bool) const;
    virtual void SetProjectionMatrix3D(const Matrix4F&);
    virtual void ClearProjectionMatrix3D();
    virtual bool GetViewMatrix3D(Matrix3F*, bool) const;
    virtual void SetViewMatrix3D(const Matrix3F&);
    virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective();
    virtual void UpdateTransform3D();
    virtual bool Has3D();
    virtual Render::BlendMode GetBlendMode() const;
    virtual void SetBlendMode(Render::BlendMode);
    virtual float GetRatio() const;
    virtual void SetRatio(float);
    virtual void SetScale9Grid(const RectF&);
    virtual void PropagateScale9GridExists();
    virtual void SetX(double);
    virtual double GetX() const;
    virtual void SetY(double);
    virtual double GetY() const;
    virtual void SetZ(double);
    virtual double GetZ() const;
    virtual void SetXScale(double);
    virtual double GetXScale() const;
    virtual void SetYScale(double);
    virtual double GetYScale() const;
    virtual void SetZScale(double);
    virtual double GetZScale() const;
    virtual void SetRotation(double);
    virtual double GetRotation() const;
    virtual void SetXRotation(double);
    virtual double GetXRotation() const;
    virtual void SetYRotation(double);
    virtual double GetYRotation() const;
    virtual void SetFOV(double);
    virtual double GetFOV() const;
    virtual void SetFocalLength(double);
    virtual double GetFocalLength() const;
    virtual void SetProjectionCenter(PointF);
    virtual PointF GetProjectionCenter() const;
    virtual void SetWidth(double);
    virtual double GetWidth() const;
    virtual void SetHeight(double);
    virtual double GetHeight() const;
    virtual double GetMouseX() const;
    virtual double GetMouseY() const;
    virtual bool GetAcceptAnimMoves() const;
    virtual bool GetContinueAnimationFlag() const;
    virtual void SetAcceptAnimMoves(bool);
    virtual bool GetCacheAsBitmap() const;
    virtual void SetCacheAsBitmap(bool);
    virtual void SetFilters(const Render::FilterSet*);
    virtual const Render::FilterSet* GetFilters() const;
    virtual void SetVisible(bool);
    virtual bool GetVisible() const;
    virtual void ForceShutdown();
    virtual RectF GetBounds(const Matrix&) const;
    virtual RectF GetRectBounds(const Matrix&) const;
    virtual bool PointTestLocal(const PointF&, unsigned char) const;
    virtual TopMostResult GetTopMostMouseEntity(const PointF&, TopMostDescr*);
    virtual CharacterDef* GetCharacterDef() const = 0;
    virtual MovieDefImpl* GetResourceMovieDef() const;
    virtual FontManager* GetFontManager() const;
    virtual InteractiveObject* GetTopParent(bool) const;
    virtual Render::TreeContainer* GetRenderContainer();
    virtual void Restart();
    virtual void AdvanceFrame(bool, float);
    virtual bool OnEvent(const EventId&);
    virtual void OnEventLoad();
    virtual bool OnUnloading();
    int refCount;
    void* weakProxy;
    void* logVTable;
    ASMovieRootBase* pASRoot;
    unsigned Id;
    int Depth;
    unsigned CreateFrame;
    union {
        InteractiveObject* pParent;
        DisplayObjectBase* pParentChar;
    };
    float LastHitTestX, LastHitTestY;
    Render::TreeNode* pRenNode;
    void* pGeomData;
    void* pPerspectiveData;
    void* pIndXFormData;
    unsigned short ClipDepth, Flags;
    void SetUnloading(bool value = true) { value ? (Flags |= 0x1000) : (Flags &= ~0x1000); }
    bool IsTopmostLevelFlagSet() const { return (Flags & 2) != 0; }
    bool IsUnloaded() const { return (Flags & 16) != 0; }
    bool IsInteractiveObject() const { return (Flags & 128) != 0; }
    InteractiveObject* GetParent() const { return pParent; }
    const InteractiveObject* CharToInteractiveObject_Unsafe() const;
    MovieImpl* FindMovieImpl() const;
    friend class InteractiveObject;

  protected:
    virtual void OnEventUnload();
};
class InteractiveObject : public DisplayObjectBase {
  public:
    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }
};
inline const InteractiveObject* DisplayObjectBase::CharToInteractiveObject_Unsafe() const {
    return static_cast<const InteractiveObject*>(this);
}
inline MovieImpl* DisplayObjectBase::FindMovieImpl() const {
    const DisplayObjectBase* node = this;
    while (node && !node->IsInteractiveObject())
        node = node->GetParent();
    if (node)
        return node->CharToInteractiveObject_Unsafe()->GetMovieImpl();
    return nullptr;
}
// src: PC_PDB_2019 0x1421e7ab0
void DisplayObjectBase::OnEventUnload() {
    SetUnloading();
    if (IsTopmostLevelFlagSet())
        FindMovieImpl()->RemoveTopmostLevelCharacter(this);
    if (!IsUnloaded()) {
        OnEvent(EventId::Event_Unload);
        Flags |= 0x10;
    }
}
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_OnEventUnload

// @f4 0x1421e7b40  Scaleform/gfx/GFx_DisplayObject.cpp:838
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_DisplayObjectBase_OnUnloading()
{
    return true;
}

// @f4 0x1421e7d20  Scaleform/gfx/GFx_DisplayObject.cpp:1787
struct ChildList;
struct Group;
struct Child;
struct Item;

Item* Scaleform_GFx_DisplayList_FindDisplayIndex_DisplayObjectBase(ChildList* list, Child* child);
void Scaleform_GFx_DisplayList_RemoveFromRenderTree(ChildList* list, Group* group, Item* item);
void Scaleform_GFx_DisplayList_InsertIntoRenderTree(ChildList* list, Group* group, Item* item);

// src: reasoned name
struct ChildList {
    char unknown000[8];
};

// src: reasoned name
struct Group {
    char unknown000[0x6a];
    uint16_t flags;
    char unknown06c[0xd8 - 0x6c];
    ChildList children;

    bool IsGroup() const { return (flags >> 9) & 1; }
    Group* AsGroup() { return IsGroup() ? this : 0; }
};

// src: reasoned name
struct Child {
    char unknown000[0x38];
    Group* parent;
    char unknown040[0x28];
    uint16_t pending;
};

// Flushes a child's pending change into its parent group.  src: reasoned name
void Scaleform_GFx_DisplayObject_ResetClipDepth(Child* child)
{
    if (!child->pending)
        return;
    Group* group = child->parent ? child->parent->AsGroup() : 0;
    if (group) {
        Item* item = Scaleform_GFx_DisplayList_FindDisplayIndex_DisplayObjectBase(&group->children, child);
        Scaleform_GFx_DisplayList_RemoveFromRenderTree(&group->children, group, item);
        child->pending = 0;
        Scaleform_GFx_DisplayList_InsertIntoRenderTree(&group->children, group, item);
        return;
    }
    child->pending = 0;
}

// @f4 0x1421e7de0  Scaleform/gfx/GFx_DisplayObject.cpp:2131
namespace ns_Scaleform_GFx_CharacterHandle_ResetName {

struct ASStringNode
{
    void* unk00;
    void* unk08;
    void* unk10;
    int32_t refCount;
};

struct ASStringManager
{
    void* unk00;
    void* unk08;
    void* StringSet;
    void* pHeap;
    void* pFreeStringNodes;
    void* pStringNodePages;
    void* pFreeTextBuffers;
    void* pTextBufferPages;
    ASStringNode EmptyStringNode;
};

struct CharacterHandle
{
    void* unk00;
    void* unk08;
    ASStringNode* first;
    ASStringNode* second;
    void ResetName(ASStringManager* source);
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);

void CharacterHandle::ResetName(ASStringManager* psm)
{
    ASStringNode* object = &psm->EmptyStringNode;
    object->refCount += 2;
    ASStringNode* oldFirst = first;
    if (--oldFirst->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)oldFirst);
    first = object;
    if (--object->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)object);
    object = first;
    ++object->refCount;
    ASStringNode* oldSecond = second;
    if (--oldSecond->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)oldSecond);
    second = object;
}
}   // namespace ns_Scaleform_GFx_CharacterHandle_ResetName

// @f4 0x1421e7e40  Scaleform/gfx/GFx_DisplayObject.cpp:2117
namespace ns_Scaleform_GFx_CharacterHandle_ResolveCharacter {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {

class DisplayObject;

struct Resolver
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual DisplayObject* unknown040(const void* handle);
};

struct MovieImpl
{
    uint8_t unknown000[0x18];
    Resolver* resolver;
};

struct CharacterHandle
{
    uint8_t unknown000[8];
    DisplayObject* character;
    uint8_t unknown010[8];
    uint8_t unknown018[8];
};

}
}

Scaleform::GFx::DisplayObject* Scaleform_GFx_CharacterHandle_ResolveCharacter(
    Scaleform::GFx::CharacterHandle const* handle,
    Scaleform::GFx::MovieImpl* proot)
{
    if (handle->character != nullptr)
        return handle->character;
    return proot->resolver->unknown040(&handle->unknown018);
}
}   // namespace ns_Scaleform_GFx_CharacterHandle_ResolveCharacter

// @f4 0x1421e7e60  Scaleform/render/Render_Matrix2x4.h:617
namespace ns_Scaleform_Render_Matrix2x4_float_Rotation {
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

    Matrix2x4& PrependScaling(T sx, T sy)
    {
        return Prepend(Scaling(sx, sy));
    }

    void SetIdentity()
    {
        M[0][0] = 1;
        M[0][1] = 0;
        M[0][2] = 0;
        M[0][3] = 0;
        M[1][0] = 0;
        M[1][1] = 1;
        M[1][2] = 0;
        M[1][3] = 0;
    }

    void SetInverse(const Matrix2x4& m);

    void Invert()
    {
        Matrix2x4 m(*this);
        SetInverse(m);
    }

    Matrix2x4 GetInverse() const
    {
        Matrix2x4 m(*this);
        m.Invert();
        return m;
    }

    // The matrix rotating by angle radians.
    // src: PC_PDB_2019 0x1421e7e60
    static Matrix2x4 Rotation(T r)
    {
        T cosAngle = cosf(r);
        T sinAngle = sinf(r);
        return Matrix2x4(cosAngle, -sinAngle, 0, sinAngle, cosAngle, 0);
    }

    T M[2][4];
};

template Matrix2x4<float> Matrix2x4<float>::Rotation(float angle);

}
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_Rotation

// @f4 0x1421e7ed0  Scaleform/render/Render_Matrix3x4.h:618
namespace ns_Scaleform_Render_Matrix3x4_float_RotationX {
namespace Scaleform { namespace Render {

template <class T>
struct Matrix3x4Data
{
    T M[3][4];
};

template <class T>
class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    Matrix3x4() { memset(this->M, 0, sizeof(this->M)); }
    static Matrix3x4<T> RotationX(T angle);
};

// src: PC_PDB_2019 0x1421e7ed0
template <>
Matrix3x4<float> Matrix3x4<float>::RotationX(float angle)
{
    Matrix3x4<float> m;
    float c = cosf(angle);
    float s = sinf(angle);
    m.M[0][0] = 1;
    m.M[0][1] = 0;
    m.M[1][0] = 0;
    m.M[1][1] = c;
    m.M[2][0] = 0;
    m.M[0][2] = 0;
    m.M[2][1] = s;
    m.M[2][2] = c;
    m.M[1][2] = -s;
    return m;
}

} }
}   // namespace ns_Scaleform_Render_Matrix3x4_float_RotationX

// @f4 0x1421e7f50  Scaleform/render/Render_Matrix3x4.h:639
namespace ns_Scaleform_Render_Matrix3x4_float_RotationY {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix3x4
{
public:
    void Clear() { memset(M, 0, sizeof(M)); }

    // The matrix rotating by angle radians about the y axis.
    // src: PC_PDB_2019 0x1421e7f50
    static Matrix3x4 RotationY(T angle)
    {
        Matrix3x4 m;
        m.Clear();
        T cosAngle = cosf(angle);
        T sinAngle = sinf(angle);
        m.M[0][0] = cosAngle;
        m.M[1][0] = 0;
        m.M[2][0] = -sinAngle;
        m.M[0][1] = 0;
        m.M[1][1] = 1;
        m.M[2][1] = 0;
        m.M[0][2] = sinAngle;
        m.M[1][2] = 0;
        m.M[2][2] = cosAngle;
        return m;
    }

    T M[3][4];
};

template Matrix3x4<float> Matrix3x4<float>::RotationY(float angle);

}
}
}   // namespace ns_Scaleform_Render_Matrix3x4_float_RotationY

// @f4 0x1421e7fd0  Scaleform/render/Render_Matrix3x4.h:660
namespace ns_Scaleform_Render_Matrix3x4_float_RotationZ {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix3x4
{
public:
    void Clear() { memset(M, 0, sizeof(M)); }

    // The matrix rotating by angle radians about the z axis.
    // src: PC_PDB_2019 0x1421e7fd0
    static Matrix3x4 RotationZ(T angle)
    {
        Matrix3x4 m;
        m.Clear();
        T cosAngle = cosf(angle);
        T sinAngle = sinf(angle);
        m.M[0][0] = cosAngle;
        m.M[1][0] = sinAngle;
        m.M[2][0] = 0;
        m.M[0][1] = -sinAngle;
        m.M[1][1] = cosAngle;
        m.M[2][1] = 0;
        m.M[0][2] = 0;
        m.M[1][2] = 0;
        m.M[2][2] = 1;
        return m;
    }

    T M[3][4];
};

template Matrix3x4<float> Matrix3x4<float>::RotationZ(float angle);

}
}
}   // namespace ns_Scaleform_Render_Matrix3x4_float_RotationZ

// @f4 0x1421e8050  Scaleform/render/Render_Matrix3x4.h:754
namespace ns_Scaleform_Render_Matrix3x4_float_Scaling {
// src: PC_PDB_2019 0x1421e8050

namespace Scaleform
{
    namespace Render
    {
        template <class T>
        class Matrix3x4
        {
        public:
            Matrix3x4()
            {
                memset(this, 0, sizeof(*this));
            }

            static Matrix3x4 Scaling(T sX, T sY, T sZ)
            {
                Matrix3x4 m;
                m.M[0][0] = sX;
                m.M[1][1] = sY;
                m.M[2][2] = sZ;
                return m;
            }

            T M[3][4];
        };
    }
}

template class Scaleform::Render::Matrix3x4<float>;
}   // namespace ns_Scaleform_Render_Matrix3x4_float_Scaling

// @f4 0x1421e80b0  Scaleform/gfx/GFx_DisplayObject.cpp:1761
namespace ns_Scaleform_GFx_DisplayObject_SetAcceptAnimMoves {
// src: PC_PDB_2019 0x1421e80b0

namespace Scaleform {
namespace GFx {

extern __declspec(align(16)) const float xmm_0000000000000000000000003f800000[4];
extern __declspec(align(16)) const float xmm_00000000000000003f80000000000000[4];
extern const double real_4059000000000000;
extern __declspec(align(16)) const double xmm_40590000000000000000000000000000[2];

struct ForeignState {
    char pad[0x2f80];
    unsigned int packedFlags;
};

struct MovieHandle {
    char pad[0x10];
    ForeignState* state;
};

inline bool allowsAnimMoves(const ForeignState* state)
{
    unsigned char shifted = static_cast<unsigned char>(state->packedFlags >> 13);
    return (shifted & 1) != 0;
}

class DisplayObjectBase {
public:
    struct GeomDataType {
        void* source;
        double left;
        double top;
        double depth;
        __m128 matrix;
        __m128 color;
        __m128d bounds;
        __m128 padding;
    };

    virtual void baseVirtual() = 0;

    GeomDataType& GetGeomData(GeomDataType& data) const;
    void SetGeomData(const GeomDataType& data);

    char pad0[0x18];
    MovieHandle* movie;
    char pad1[0x28];
    void* nameHandle;
    char pad2[0x18];
};

class DisplayObject : public DisplayObjectBase {
public:
    virtual void SetAcceptAnimMoves(bool accept);

    char pad0[0x18];
    unsigned short flags;
    char pad1[6];
};

class DispatchObject {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void releaseHandle(void* handle) = 0;
};

extern DispatchObject* Scaleform_Memory_pGlobalHeap;

void DisplayObject::SetAcceptAnimMoves(bool accept)
{
    if (this->nameHandle == 0) {
        GeomDataType geomData;
        __m128 m = _mm_load_ps(xmm_0000000000000000000000003f800000);
        __m128 c = _mm_load_ps(xmm_00000000000000003f80000000000000);
        geomData.source = 0;
        geomData.matrix = m;
        geomData.color = c;
        double v = real_4059000000000000;
        geomData.top = v;
        geomData.left = v;
        c = _mm_setzero_ps();
        _mm_store_sd(&geomData.depth, _mm_castps_pd(c));
        __m128d b = _mm_load_pd(xmm_40590000000000000000000000000000);
        geomData.padding = c;
        geomData.bounds = b;
        SetGeomData(GetGeomData(geomData));
    }

    if (accept)
        this->flags |= 8;
    else
        this->flags &= static_cast<unsigned short>(~8);

    if (allowsAnimMoves(this->movie->state))
        this->flags |= 0x10;
    else
        this->flags &= static_cast<unsigned short>(~0x10);

    if (allowsAnimMoves(this->movie->state) && accept) {
        Scaleform_Memory_pGlobalHeap->releaseHandle(this->nameHandle);
        this->nameHandle = 0;
    }
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayObject_SetAcceptAnimMoves

// @f4 0x1421e81c0  Scaleform/gfx/GFx_DisplayObject.h:375
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_DisplayObjectBase_SetAcceptAnimMoves() {
}

// @f4 0x1421e81d0  Scaleform/gfx/GFx_DisplayObject.h:856
namespace ns_Scaleform_GFx_DisplayObject_SetAcceptAnimMovesFlag {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx {

struct DisplayObject
{
    uint8_t unknown000[0x88];
    uint16_t Flags;
};

void Scaleform_GFx_DisplayObject_SetAcceptAnimMovesFlag(DisplayObject* const object, bool v)
{
    if (v)
        object->Flags |= 8;
    else
        object->Flags &= 0xfff7;
}

} }
}   // namespace ns_Scaleform_GFx_DisplayObject_SetAcceptAnimMovesFlag

// @f4 0x1421e81f0  Scaleform/gfx/GFx_DisplayObject.cpp:1265
namespace ns_Scaleform_GFx_DisplayObjectBase_SetAlpha {
namespace Scaleform {
namespace Render {
class Cxform {
public:
    __declspec(align(16)) float M[2][4];
};

namespace ContextImpl {
class EntryData {
public:
    virtual ~EntryData();
    unsigned short type, flags;
};
class Entry {
protected:
    EntryData* getWritableData(unsigned change);
public:
    Entry* prev;
    Entry* next;
    void* native;
    void* renderer;
    Entry* parent;
    Entry* propagatePrev;
    Entry* propagateNext;
};
struct EntryPage;
struct SnapshotPage {
    SnapshotPage* prev;
    SnapshotPage* next;
    EntryPage* entryPage;
    SnapshotPage* olderSnapshotPage;
    SnapshotPage* newerSnapshotPage;
    EntryData* data[72];
};
struct EntryPage {
    EntryPage* prev;
    EntryPage* next;
    unsigned useCount;
    void* snapshot;
    SnapshotPage* snapshotPage;
    SnapshotPage* displaySnapshotPage;
    SnapshotPage* tempPage;
    Entry entries[72];
};
}
class TreeNode : public ContextImpl::Entry {
public:
    class NodeData : public ContextImpl::EntryData {
    public:
        unsigned char transformState[0x40];
        Cxform cxform;
    };
    const Cxform& GetCxform() const {
        using namespace ContextImpl;
        const EntryPage* page = reinterpret_cast<const EntryPage*>(
            reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
        unsigned index = static_cast<unsigned>(static_cast<const Entry*>(this) - page->entries);
        return static_cast<const NodeData*>(page->snapshotPage->data[index])->cxform;
    }
    void SetCxform(const Cxform& cx) {
        memcpy(&static_cast<NodeData*>(getWritableData(2))->cxform, &cx, sizeof(cx));
    }
};
}
namespace GFx {
class DisplayObjectBase {
public:
    struct Methods {
        void* beforeSetAcceptAnimMoves[53];
        void (DisplayObjectBase::*SetAcceptAnimMoves)(bool);
    };
    const Methods* methods;
    int refCount;
    void* weakProxy;
    void* logVTable;
    void* pASRoot;
    unsigned Id;
    int Depth;
    unsigned CreateFrame;
    DisplayObjectBase* pParent;
    float LastHitTestX, LastHitTestY;
    Render::TreeNode* pRenNode;

    Render::TreeNode* GetRenderNode() const;
    void SetAlpha(double alpha);
};

union DoubleBits { double number; uint64_t bits; };
static inline bool IsNaN(double value)
{
    DoubleBits rep = { value };
    const uint64_t exponent = 0x7ff0000000000000ULL & rep.bits;
    const uint64_t fraction = rep.bits & 0xfffffffffffffULL;
    if (0x7ff0000000000000ULL == exponent)
        return fraction != 0;
    return false;
}
}
}
extern const Scaleform::Render::Cxform Scaleform_Render_Cxform_Identity;

// src: PC_PDB_2019 0x1421e81f0
void Scaleform::GFx::DisplayObjectBase::SetAlpha(double alpha)
{
    if (IsNaN(alpha))
        return;
    Render::Cxform cx = pRenNode ? pRenNode->GetCxform() : Scaleform_Render_Cxform_Identity;
    cx.M[0][3] = static_cast<float>(alpha / 100.0);
    GetRenderNode()->SetCxform(cx);
    (this->*methods->SetAcceptAnimMoves)(false);
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetAlpha

// @f4 0x1421e82e0  Scaleform/gfx/GFx_DisplayObject.cpp:496
extern void Scaleform_Render_TreeNode_SetBlendMode(uint64_t, uint32_t);
extern uint64_t Scaleform_GFx_DisplayObjectBase_GetRenderNode(void);

void Scaleform_GFx_DisplayObjectBase_SetBlendMode(int64_t self,int blend)
{
  uint8_t value1;
  uint64_t renderNode;

  value1 = (uint8_t)blend;
  if (blend == 1) {
    blend = 0;
  }
  renderNode = Scaleform_GFx_DisplayObjectBase_GetRenderNode();
  Scaleform_Render_TreeNode_SetBlendMode((uint64_t)(renderNode), (uint32_t)(blend));
  *(uint8_t *)(self + 0x6c) = value1;
  return;
}

// @f4 0x1421e8440  Scaleform/gfx/GFx_DisplayObject.cpp:468
namespace ns_Scaleform_GFx_DisplayObjectBase_SetCxform {
namespace Scaleform { namespace Render
{
    class __declspec(align(16)) Cxform
    {
    public:
        float M[2][4];
    };

    namespace ContextImpl
    {
        class EntryData
        {
        };

        class Entry
        {
        public:
            template<class D>
            D* GetWritableData(unsigned changeBits)
            {
                return static_cast<D*>(getWritableData(changeBits));
            }

        protected:
            EntryData* getWritableData(unsigned changeBits);
        };
    }

    enum ChangeBits
    {
        Change_CxForm = 0x2
    };

    class TreeNode : public ContextImpl::Entry
    {
    public:
        class NodeData : public ContextImpl::EntryData
        {
        public:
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
                Cxform   Cx;
        };

        void SetCxform(const Cxform& cx)
        {
            NodeData* data = GetWritableData<NodeData>(Change_CxForm);
            data->Cx = cx;
        }
    };
} }

namespace Scaleform { namespace GFx
{
    class DisplayObjectBase
    {
    public:
        Render::TreeNode* GetRenderNode() const;

        void SetCxform(const Render::Cxform& cx);
    };

    // src: PC_PDB_2019 0x1421e8440
    void DisplayObjectBase::SetCxform(const Render::Cxform& cx)
    {
        GetRenderNode()->SetCxform(cx);
    }
} }
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetCxform

// @f4 0x1421e8470  Scaleform/render/Render_TreeNode.h:212
namespace ns_Scaleform_Render_TreeNode_SetCxform {
namespace Scaleform { namespace Render
{
    class __declspec(align(16)) Cxform
    {
    public:
        float M[2][4];
    };

    namespace ContextImpl
    {
        class EntryData
        {
        };

        class Entry
        {
        public:
            template<class D>
            D* GetWritableData(unsigned changeBits)
            {
                return static_cast<D*>(getWritableData(changeBits));
            }

        protected:
            EntryData* getWritableData(unsigned changeBits);
        };
    }

    enum ChangeBits
    {
        Change_CxForm = 0x2
    };

    class TreeNode : public ContextImpl::Entry
    {
    public:
        class NodeData : public ContextImpl::EntryData
        {
        public:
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
                Cxform   Cx;
        };

        void SetCxform(const Cxform& cx);
    };

    // src: PC_PDB_2019 0x1421e8470
    void TreeNode::SetCxform(const Cxform& cx)
    {
        NodeData* data = GetWritableData<NodeData>(Change_CxForm);
        data->Cx = cx;
    }
} }
}   // namespace ns_Scaleform_Render_TreeNode_SetCxform

// @f4 0x1421e84a0  Scaleform/gfx/GFx_DisplayObject.cpp:1435
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_DisplayObjectBase_SetDirtyFlag() {
}

// @f4 0x1421e84b0  Scaleform/gfx/GFx_DisplayObject.cpp:388
namespace ns_Scaleform_GFx_DisplayObjectBase_SetFOV {
// src: PC_PDB_2019 0x1421e84b0


struct MemoryHeap
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void* AllocAutoHeap(const void* p, uint64_t size, const AllocInfo* info) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct PerspectiveDataType
{
    double FovDeg;
    char rest[0x48];
};

PerspectiveDataType* Scaleform_GFx_DisplayObjectBase_PerspectiveDataType_ctor(PerspectiveDataType* self);

static inline bool IsNaN(double v)
{
    union { double d; uint64_t i; } bits;
    bits.d = v;
    return (bits.i & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL && (bits.i & 0x000FFFFFFFFFFFFFULL) != 0;
}

static inline bool IsNEGATIVE_INFINITY(double v)
{
    return *reinterpret_cast<uint64_t*>(&v) == 0xFFF0000000000000ULL;
}

static inline bool IsPOSITIVE_INFINITY(double v)
{
    return *reinterpret_cast<uint64_t*>(&v) == 0x7FF0000000000000ULL;
}

struct DisplayObjectBase
{
    char unknown00[0x58];
    PerspectiveDataType* pPerspectiveData;

    void UpdateViewAndPerspective();
    void SetFOV(double fovdeg);
};

void DisplayObjectBase::SetFOV(double fovdeg)
{
    if (IsNaN(fovdeg))
        return;
    if (IsNEGATIVE_INFINITY(fovdeg) || IsPOSITIVE_INFINITY(fovdeg))
        fovdeg = 0;
    if (!pPerspectiveData)
    {
        AllocInfo info = { 322 };
        void* memory = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(PerspectiveDataType), &info);
        pPerspectiveData = memory ? Scaleform_GFx_DisplayObjectBase_PerspectiveDataType_ctor(static_cast<PerspectiveDataType*>(memory)) : 0;
    }
    if (pPerspectiveData->FovDeg != fovdeg)
    {
        pPerspectiveData->FovDeg = fovdeg;
        UpdateViewAndPerspective();
    }
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetFOV

// @f4 0x1421e8580  Scaleform/gfx/GFx_DisplayObject.cpp:544
void* Scaleform_Render_TreeNode_SetFilters(void*, void*);
void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(void*);

void Scaleform_GFx_DisplayObjectBase_SetFilters(void* apArg1, void* apArg2)
{
    void* result = Scaleform_GFx_DisplayObjectBase_GetRenderNode(apArg1);
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_DisplayObjectBase_GetRenderNode(apArg1);
        Scaleform_Render_TreeNode_SetFilters(result2, apArg2);
    }
}

// @f4 0x1421e85c0  Scaleform/gfx/GFx_DisplayObject.cpp:412
namespace ns_Scaleform_GFx_DisplayObjectBase_SetFocalLength {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo {
    unsigned StatId;
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
};

class MemoryHeap {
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
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

class Memory {
public:
    static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
};

namespace GFx {

union DoubleBits { double d; unsigned long long i; };
static inline bool IsNaN(double v)
{
    DoubleBits u; u.d = v;
    return (u.i & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (u.i & 0xfffffffffffffULL) != 0;
}
static inline bool IsNegInf(double v) { DoubleBits u; u.d = v; return u.i == 0xfff0000000000000ULL; }
static inline bool IsPosInf(double v) { DoubleBits u; u.d = v; return u.i == 0x7ff0000000000000ULL; }

class DisplayObjectBase
{
public:
    struct PerspectiveDataType
    {
        PerspectiveDataType() throw();
        char pad00[8];
        double FocalLength;     // 0x08
        char pad10[0x50 - 0x10];
    };

    virtual void SetFocalLength(double focalLength);
    virtual void UpdateViewAndPerspective();

    char pad08[0x58 - 0x8];
    PerspectiveDataType* pPerspectiveData;     // 0x58
};

// src: PC_PDB_2019 0x1421e85c0
void DisplayObjectBase::SetFocalLength(double focalLength)
{
    if (IsNaN(focalLength))
        return;
    if (IsNegInf(focalLength) || IsPosInf(focalLength))
        focalLength = 0.0;
    if (!pPerspectiveData)
    {
        PerspectiveDataType* pData = static_cast<PerspectiveDataType*>(Memory::AllocAutoHeap(this, 0x50, AllocInfo(0x142)));
        if (pData)
            pData = new (pData) PerspectiveDataType;
        pPerspectiveData = pData;
    }
    if (pPerspectiveData->FocalLength != focalLength)
    {
        pPerspectiveData->FocalLength = focalLength;
        DisplayObjectBase::UpdateViewAndPerspective();
    }
}

}}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetFocalLength

// @f4 0x1421e8690  Scaleform/gfx/GFx_DisplayObject.cpp:888
namespace ns_Scaleform_GFx_DisplayObjectBase_SetGeomData {
// src: PC_PDB_2019 0x1421e8690 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, virtual slots, template arguments)
namespace Scaleform
{
    class SysAllocPaged;
    class MemAddressStub;

    // src: PDB 1.10.155 (member, constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char* file, unsigned int line) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
        virtual void* AllocAutoHeap(const void* address, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* address, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    template <int> class NewOverrideBase;

    // src: PDB 1.10.155 (operator new and delete by address)
    template <>
    class NewOverrideBase<322>
    {
    public:
        static void* operator new(unsigned __int64 size, MemAddressStub* address)
        {
            AllocInfo info(322, 0, 0);
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(address, size, &info);
        }

        static void operator delete(void* memory, MemAddressStub* address)
        {
            Scaleform_Memory_pGlobalHeap->Free(memory);
        }
    };

    namespace Render
    {
        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        // src: PDB 1.10.155 (base, copy, assignment, SetMatrix)
        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            Matrix2x4(const Matrix2x4& other) { SetMatrix(other); }

            const Matrix2x4& operator=(const Matrix2x4& other)
            {
                SetMatrix(other);
                return *this;
            }

            // element by element, both rows
            void SetMatrix(const Matrix2x4& other)
            {
                for (int row = 0; row < 2; ++row)
                {
                    this->M[row][0] = other.M[row][0];
                    this->M[row][1] = other.M[row][1];
                    this->M[row][2] = other.M[row][2];
                    this->M[row][3] = other.M[row][3];
                }
            }
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, GeomDataType, SetGeomData)
        class DisplayObjectBase
        {
        public:
            // src: PDB 1.10.155 (base, members)
            struct GeomDataType : public NewOverrideBase<322>
            {
                int X;
                int Y;
                double XScale;
                double YScale;
                double Rotation;
                Render::Matrix2x4<float> OrigMatrix;
                double Z;
                double ZScale;
                double XRotation;
                double YRotation;
            };

            void SetGeomData(const GeomDataType& gd);

            uint8_t unknown000[0x50];
            GeomDataType* pGeomData;
        };

        void DisplayObjectBase::SetGeomData(const GeomDataType& gd)
        {
            // the first call makes the record in this object's heap; later calls overwrite it
            if (pGeomData)
            {
                *pGeomData = gd;
            }
            else
            {
                pGeomData = new (reinterpret_cast<MemAddressStub*>(this)) GeomDataType(gd);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetGeomData

// @f4 0x1421e8e70  Scaleform/gfx/GFx_DisplayObject.cpp:1810
namespace ns_Scaleform_GFx_DisplayObject_SetMask {
// src: PC_PDB_2019 0x1421e8e70
// Scaleform::GFx::DisplayObject::SetMask -- attach pmaskSprite as this object's mask, or
// detach the current mask when pmaskSprite is null.

namespace Scaleform {

// The non-thread-safe reference-counted core of the display tree.
class RefCountNTSImpl {
public:
    void AddRef() const { ++RefCount; }
    void Release() const;                       // ?Release@RefCountNTSImpl@Scaleform@@QEBAXXZ
protected:
    void* pVTable;                              // 0x00
    mutable unsigned int RefCount;              // 0x08
    unsigned int m_pad0c;
};

namespace Render {

// A node of the render tree: a counted object.
class ContextImpl {
public:
    class Entry {
    public:
        void AddRef() { ++RefCount; }
        void Release() { if (--RefCount == 0) destroyHelper(); }
    protected:
        void destroyHelper();                    // ?destroyHelper@Entry@ContextImpl@Render@Scaleform@@IEAAXXZ
        void* pVTable;                          // 0x00
        size_t RefCount;                        // 0x08
    };
};

class TreeNode : public ContextImpl::Entry {
public:
    void SetMaskNode(TreeNode* pnode);           // ?SetMaskNode@TreeNode@Render@Scaleform@@QEAAXPEAV123@@Z
};

template <class T> class Rect { public: T x1, y1, x2, y2; };

}  // namespace Render

// A counted handle to a render-tree node; the node is released when the handle goes away.
template <class T> class Ptr {
public:
    Ptr() : pObject(0) {}
    Ptr(T* p) : pObject(p) { if (pObject) pObject->AddRef(); }
    Ptr(const Ptr<T>& src) : pObject(src.pObject) { if (pObject) pObject->AddRef(); }
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr<T>& operator=(const Ptr<T>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace GFx {

class DisplayObject;
class DisplayObjectBase;

// The DisplayObjectBase vtable slot consulted by SetMask.
struct DisplayObjectBaseVTable {
    void* slots[0x270 / 8];
    bool (*IsUsedAsMask)(const DisplayObjectBase* pThis);
};

class DisplayObjectBase : public Scaleform::RefCountNTSImpl {
public:
    Render::TreeNode* GetRenderNode() const;     // ?GetRenderNode@DisplayObjectBase@GFx@Scaleform@@QEBAPEAVTreeNode@Render@3@XZ
    bool IsUsedAsMask() const
    {
        return ((const DisplayObjectBaseVTable*) pVTable)->IsUsedAsMask(this);
    }
protected:
    Scaleform::Ptr<Render::TreeNode> SetIndirectTransform(Render::TreeNode* pnode);
    void RemoveIndirectTransform();              // ?RemoveIndirectTransform@DisplayObjectBase@GFx@Scaleform@@IEAAXXZ
    char m_pad10[0x60];
};

class DisplayObject : public DisplayObjectBase {
public:
    void SetMask(DisplayObject* pmaskSprite) throw();
    void SetMaskOwner(DisplayObject* powner);    // ?SetMaskOwner@DisplayObject@GFx@Scaleform@@QEAAXPEAV123@@Z
    DisplayObject* GetMaskOwner() const
    {
        if (pMaskOwner && IsUsedAsMask())
            return pMaskOwner;
        return 0;
    }
    void SetScrollRect(const Render::Rect<double>* prect);
protected:
    void ResetClipDepth();                       // ?ResetClipDepth@DisplayObject@GFx@Scaleform@@IEAAXXZ
public:
    void* pNameHandle;                           // 0x70
    union {
        DisplayObject* pMaskCharacter;           // 0x78
        DisplayObject* pMaskOwner;
    };
    void* pScrollRect;                           // 0x80
    unsigned short Flags;                        // 0x88
    unsigned short m_pad8a;
    int m_pad8c;
};

void DisplayObject::SetMask(DisplayObject* pmaskSprite) throw()
{
    Render::TreeNode* pnodePtr = GetRenderNode();
    if (pnodePtr) pnodePtr->AddRef();
    Scaleform::Ptr<Render::TreeNode> pnode;
    pnode.pObject = pnodePtr;

    ResetClipDepth();

    if (pmaskSprite)
    {
        if (pScrollRect)
            SetScrollRect(0);
        pmaskSprite->ResetClipDepth();
    }

    // Take the mask that is in place off this object.
    if (pMaskCharacter && !IsUsedAsMask())
    {
        DisplayObject* pmask = pMaskCharacter;
        if (pmask)
        {
            if (pmask->pMaskCharacter && !pmask->IsUsedAsMask() && pmask->pMaskCharacter)
                pmask->SetMask(0);

            pmask->Flags &= 0xfffb;
            pmask->pMaskOwner = 0;
            pnode->SetMaskNode(0);
            pmask->RemoveIndirectTransform();
        }
    }

    if (pMaskCharacter && IsUsedAsMask() && pMaskCharacter)
        pMaskCharacter->SetMask(0);

    if (pmaskSprite && pmaskSprite->GetMaskOwner())
        pmaskSprite->GetMaskOwner()->SetMask(0);

    if (pMaskCharacter && !IsUsedAsMask())
        pMaskCharacter->Release();

    Scaleform::Ptr<Render::TreeNode> pmaskNode;
    if (pmaskSprite)
        pmaskNode = pmaskSprite->SetIndirectTransform(pnode);

    pnode->SetMaskNode(pmaskNode);
    Flags &= 0xfffb;

    if (pmaskNode)
    {
        pMaskCharacter = pmaskSprite;
        if (pmaskSprite)
        {
            pmaskSprite->AddRef();
            pmaskSprite->SetMaskOwner(this);
        }
    }
    else
        pMaskCharacter = 0;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayObject_SetMask

// @f4 0x1421e9070  Scaleform/gfx/GFx_DisplayObject.cpp:1883
namespace ns_Scaleform_GFx_DisplayObject_SetMaskOwner {
struct DisplayObject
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
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual bool unk270();

    uint8_t unk08_pad[0x70];
    void*   unk78_field;
    uint8_t unk80_pad[0x8];
    uint16_t flags;
    void SetMaskOwner(void* value);
};

void Scaleform_GFx_DisplayObject_SetMask(DisplayObject* self, int arg);

void DisplayObject::SetMaskOwner(void* pmaskOwner)
{
    if (unk78_field != 0)
    {
        if (!unk270())
        {
            if (unk78_field != 0)
                Scaleform_GFx_DisplayObject_SetMask(this, 0);
        }
    }

    unk78_field = pmaskOwner;

    if (pmaskOwner != 0)
        flags |= 4;
    else
        flags &= 0xFFFB;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_SetMaskOwner

// @f4 0x1421e9470  Scaleform/gfx/GFx_DisplayObject.cpp:209
extern void Scaleform_Render_ContextImpl_Entry_getWritableData(uint64_t, uint64_t);
extern void Scaleform_Render_TreeNode_SetMatrix3D(uint64_t, uint64_t);
extern uint64_t Scaleform_GFx_DisplayObjectBase_GetRenderNode(uint64_t);
extern void Scaleform_GFx_DisplayObjectBase_UpdateViewAndPerspective(uint64_t);

void Scaleform_GFx_DisplayObjectBase_SetMatrix3D(int64_t self,uint32_t *m)
{
  uint32_t *value1;
  uint64_t renderNode;

  value1 = *(uint32_t **)(self + 0x60);
  if (value1 == (uint32_t *)0x0) {
    renderNode = Scaleform_GFx_DisplayObjectBase_GetRenderNode((uint64_t)(self));
    Scaleform_Render_TreeNode_SetMatrix3D((uint64_t)(renderNode), (uint64_t)(m));
    Scaleform_GFx_DisplayObjectBase_UpdateViewAndPerspective((uint64_t)(self));
    return;
  }
  *value1 = *m;
  value1[1] = m[1];
  value1[2] = m[2];
  value1[3] = m[3];
  value1[4] = m[4];
  value1[5] = m[5];
  value1[6] = m[6];
  value1[7] = m[7];
  value1[8] = m[8];
  value1[9] = m[9];
  value1[10] = m[10];
  value1[0xb] = m[0xb];
  *(uint8_t *)(*(int64_t *)(self + 0x60) + 0x30) = 1;
  renderNode = Scaleform_GFx_DisplayObjectBase_GetRenderNode((uint64_t)(self));
  Scaleform_Render_ContextImpl_Entry_getWritableData((uint64_t)(renderNode), (uint64_t)(1));
  Scaleform_GFx_DisplayObjectBase_UpdateViewAndPerspective((uint64_t)(self));
  return;
}

// @f4 0x1421e9780  Scaleform/gfx/GFx_DisplayObject.cpp:179
namespace ns_Scaleform_GFx_DisplayObjectBase_SetMatrix {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObject.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421e9780
typedef __int64 ptrdiff_t;
extern "C" void* memcpy(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef long                SInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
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
struct AllocInfo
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
class   WeakPtrProxy;
class RefCountImplCore
{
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
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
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
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
};
class Event : public Waitable, public AcquireInterface
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point3
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    public:
        Matrix3x4(const Matrix2x4<T> &m);
        void Set(const T *pVals, int count) { ((void)0); memcpy(M, pVals, count*sizeof(T));   }
        void Set(const Matrix3x4 &mat)      { Set(&mat.M[0][0], 12); }
        inline const Matrix3x4&            operator =  (const Matrix3x4 &m)
        {
            Set(m);
            return *this;
        }
    };
    template<typename T>
    inline Matrix3x4<T>::Matrix3x4(const Matrix2x4<T> &m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
        M[2][0] = 0;
        M[2][1] = 0;
        M[2][2] = 1.0f;
        M[2][3] = 0;
    }
    typedef Matrix3x4<float> Matrix3F;
    template<>
    class Matrix3x4Data<float>
    {
    public:
        static const unsigned Rows = 3;
        __declspec(align(16)) float M[Rows][4];
    };
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
typedef Matrix4x4<float>    Matrix4F;
}}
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
namespace Scaleform { namespace GFx {
class InteractiveObject;
}}
namespace Scaleform {
namespace GFx {
using Render::Matrix2F;
using Render::Matrix3F;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class FileTypeConstants
{
};
}}
namespace Scaleform {
namespace GFx {
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform { namespace Render {
enum TreeChangeConstants
{
    Change_Context_NewNode  = 0x80000000,
    Change_Context_Mask     = Change_Context_NewNode,
    Change_Matrix           = 0x00000001,
    Change_CxForm           = 0x00000002,
    Change_Visible          = 0x00000004,
    Change_AproxBounds      = 0x00000008,
    Change_MorphRatio       = 0x00000010,
    Change_EdgeAAMode       = 0x00000020,
    Change_IsMask           = 0x00000080,
    Change_ChildInsert      = 0x00000100,
    Change_ChildRemove      = 0x00000200,
    Change_Shape            = 0x00000400,
    Change_TextLayout       = Change_Shape,
    Change_Viewport         = 0x00001000,
    Change_3D               = 0x00002000,
    Change_Node_Mask        = 0x0000FFFF,
    Change_State_Scale9             = 0x00010000,
    Change_State_BlendMode          = 0x00020000,
    Change_State_MaskNode           = 0x00040000,
    Change_State_ViewMatrix3D       = 0x00080000,
    Change_State_ProjectionMatrix3D = 0x00100000,
    Change_State_Filter             = 0x00200000,
    Change_State_UserData           = 0x00400000,
    Change_State_Mask               = 0x00FF0000,
    Change_State_Effect_Mask= Change_State_BlendMode | Change_State_MaskNode | Change_State_Filter |
                              Change_State_ViewMatrix3D | Change_State_ProjectionMatrix3D | Change_State_UserData,
    Change_HandleChanges_Mask = Change_ChildInsert | Change_ChildRemove | Change_EdgeAAMode |
                                Change_Shape | Change_TextLayout | Change_MorphRatio | Change_3D | Change_Viewport,
    Update_Pattern          = 0x01000000,
    Update_PatternBounds    = 0x02000000,
    Update_Pattern_Mask     = 0x03000000,
    Update_InList           = 0x80000000
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class Entry
{
protected:
    EntryData*      getWritableData(unsigned changeBits);
};
class EntryData
{
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    };
    inline NodeData* GetWritableData(unsigned cb) { return (NodeData*)Entry::getWritableData(cb); }
    void            SetMatrix(const Matrix2F& m);
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase;
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
        Matrix3F OrigTransformMatrix;
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
public:
    virtual void            SetMatrix(const Matrix& m);
    virtual void            UpdateViewAndPerspective();
    Render::TreeNode*       GetRenderNode() const;
public:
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
};
}}
namespace Scaleform { namespace GFx {
void DisplayObjectBase::SetMatrix(const Matrix& m)
{
    if (!pIndXFormData)
        GetRenderNode()->SetMatrix(m);
    else
    {
        pIndXFormData->OrigTransformMatrix = m;
        GetRenderNode()->GetWritableData(Render::Change_Matrix);
    }
    DisplayObjectBase::UpdateViewAndPerspective();
}
}}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetMatrix

// @f4 0x1421e9980  Scaleform/gfx/GFx_DisplayObject.h:765
namespace ns_Scaleform_GFx_CharacterHandle_SetOriginalName {
namespace Scaleform { namespace GFx
{
    class ASStringManager;

    class ASStringNode
    {
    public:
        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }

        void ReleaseNode();

        const char*      pData;
        ASStringManager* pManager;
        ASStringNode*    pNextAlloc;
        uint32_t         RefCount;
        uint32_t         HashFlags;
        uint32_t         Size;
    };

    class ASConstString
    {
    protected:
        void AssignNode(ASStringNode* pnode) const
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }

        mutable ASStringNode* pNode;
    };

    class ASString : public ASConstString
    {
    public:
        void operator=(const ASString& src) { AssignNode(src.pNode); }
    };
} }

namespace Scaleform { namespace GFx
{
    class DisplayObject;

    class CharacterHandle
    {
    public:
        void SetOriginalName(const ASString& on);

        int            RefCount;
        DisplayObject* pCharacter;
        ASString       Name;
        ASString       NamePath;
        ASString       OriginalName;
    };

    // src: PC_PDB_2019 0x1421e9980
    void CharacterHandle::SetOriginalName(const ASString& on)
    {
        OriginalName = on;
    }
} }
}   // namespace ns_Scaleform_GFx_CharacterHandle_SetOriginalName

// @f4 0x1421e99b0  Scaleform/gfx/GFx_DisplayObject.cpp:1729
extern void Scaleform_GFx_ASStringNode_ReleaseNode(void*);
extern uint64_t Scaleform_GFx_DisplayObject_CreateCharacterHandle(uint64_t);
extern void Scaleform_GFx_DisplayObject_SetName(void);

void Scaleform_GFx_DisplayObject_SetOriginalName(int64_t self,int64_t *name)
{
  int *value1;
  int64_t value2;
  int64_t value3;

  Scaleform_GFx_DisplayObject_SetName();
  value3 = *(int64_t *)(self + 0x70);
  if ((value3 == 0) && (value3 = Scaleform_GFx_DisplayObject_CreateCharacterHandle((uint64_t)(self)), value3 == 0)) {
    return;
  }
  value2 = *name;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  int64_t last = *(int64_t *)(value3 + 0x20);
  value1 = (int *)(last + 0x18);
  *value1 = *value1 + -1;
  if (*value1 == 0) {
    Scaleform_GFx_ASStringNode_ReleaseNode((void *)last);
  }
  *(int64_t *)(value3 + 0x20) = value2;
  return;
}

// @f4 0x1421e9b80  Scaleform/gfx/GFx_DisplayObject.cpp:307
namespace ns_Scaleform_GFx_DisplayObjectBase_SetProjectionMatrix3D {
namespace Scaleform {
namespace Render {

template <class T> class Matrix4x4;

namespace ContextImpl {

class EntryData;

struct SnapshotPage {
    uint8_t links[0x28];
    EntryData* Entries[72];
};

class Entry {
public:
    const EntryData* GetData() const;

private:
    uint8_t state[0x38];
};

struct EntryPage {
    uint8_t links[0x20];
    SnapshotPage* pSnapshot;
    uint8_t snapshotState[0x10];
    Entry Entries[72];
};

inline const EntryData* Entry::GetData() const
{
    const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    const unsigned index = static_cast<unsigned>(this - page->Entries);
    return page->pSnapshot->Entries[index];
}

class EntryData {
    uint8_t state[0xa];

protected:
    unsigned short renderFlags : 9;
    unsigned short is3D : 1;
    unsigned short matrixFlags : 2;
    unsigned short hasProjectionMatrix3D : 1;
};

} // namespace ContextImpl

class TreeNode : public ContextImpl::Entry {
    class NodeData : public ContextImpl::EntryData {
    public:
        bool Is3D() const { return is3D; }
        bool HasProjectionMatrix3D() const { return hasProjectionMatrix3D; }
    };

public:
    bool Is3D() const { return static_cast<const NodeData*>(GetData())->Is3D(); }
    bool HasProjectionMatrix3D() const { return static_cast<const NodeData*>(GetData())->HasProjectionMatrix3D(); }
    void SetProjectionMatrix3D(const Matrix4x4<float>& matrix);
};

} // namespace Render

namespace GFx {

class DisplayObjectBase;
class DisplayObjContainer;

class MovieImpl {
public:
    struct LevelInfo {
        int Level;
        DisplayObjContainer* pSprite;
    };

    uint8_t movieState[0x58];
    LevelInfo* LevelMovies;
    uint8_t levelState[0x28];
    Render::TreeNode* pRenderRoot;
    uint8_t renderState[8];
    Render::TreeNode* pTopmostRoot;
};

class ASMovieRootBase {
public:
    uint8_t rootState[0x10];
    MovieImpl* pMovieImpl;
};

class DisplayObjectBase {
public:
    virtual void SetProjectionMatrix3D(const Render::Matrix4x4<float>& matrix);

    Render::TreeNode* GetRenderNode() const;
    bool Is3D() const { return pRenderNode && pRenderNode->Is3D(); }
    MovieImpl* GetMovieImpl() const { return pASRoot->pMovieImpl; }

private:
    struct PerspectiveDataType;

    uint8_t displayState[0x18];
    ASMovieRootBase* pASRoot;
    uint8_t rootState[0x10];
    DisplayObjContainer* pParent;
    uint8_t parentState[8];
    Render::TreeNode* pRenderNode;
    uint8_t renderState[8];
    PerspectiveDataType* pPerspectiveData;
};

class DisplayObjContainer : public DisplayObjectBase {};

// src: PC_PDB_2019 0x1421e9b80
void DisplayObjectBase::SetProjectionMatrix3D(const Render::Matrix4x4<float>& m)
{
    const bool hasProjection = pRenderNode && pRenderNode->HasProjectionMatrix3D();
    if (!pParent || !pParent->Is3D() || pParent->pPerspectiveData || hasProjection) {
        GetRenderNode()->SetProjectionMatrix3D(m);
        MovieImpl* movie = GetMovieImpl();
        if (movie && movie->LevelMovies[0].pSprite == this) {
            movie->pRenderRoot->SetProjectionMatrix3D(m);
            movie->pTopmostRoot->SetProjectionMatrix3D(m);
        }
    }
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetProjectionMatrix3D

// @f4 0x1421e9ca0  Scaleform/gfx/GFx_DisplayObject.cpp:1585
namespace ns_Scaleform_GFx_DisplayObjectBase_SetRendererFloat {
namespace Scaleform {
namespace Render {
namespace ContextImpl {
class Entry
{
public:
    void Release() { if (--RefCount == 0) destroyHelper(); }
    void AddRef() { ++RefCount; }
protected:
    void destroyHelper() throw();
private:
    uint64_t pad;
    uint64_t RefCount;
};
}

class TreeNode : public ContextImpl::Entry
{
public:
    void SetRendererFloat(float f);
};
}

namespace GFx {

class DisplayObjectBase
{
public:
    Render::TreeNode* GetRenderNode() const;
    void SetRendererFloat(float fl);
};

// src: PC_PDB_2019 0x1421e9ca0
void DisplayObjectBase::SetRendererFloat(float fl)
{
    Render::TreeNode* node = GetRenderNode();
    if (node)
        node->AddRef();
    node->SetRendererFloat(fl);
    if (node)
        node->Release();
}

}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetRendererFloat

// @f4 0x1421e9cf0  Scaleform/gfx/GFx_DisplayObject.cpp:1579
extern void Scaleform_Render_ContextImpl_Entry_destroyHelper(uint64_t);
extern void Scaleform_Render_TreeNode_SetRendererString(uint64_t, uint64_t);
extern uint64_t Scaleform_GFx_DisplayObjectBase_GetRenderNode(void);

void Scaleform_GFx_DisplayObjectBase_SetRendererString(uint64_t self,uint64_t str)
{
  int64_t *value1;
  int64_t renderNode;

  renderNode = Scaleform_GFx_DisplayObjectBase_GetRenderNode();
  if (renderNode != 0) {
    *(int64_t *)(renderNode + 8) = *(int64_t *)(renderNode + 8) + 1;
  }
  Scaleform_Render_TreeNode_SetRendererString((uint64_t)(renderNode), (uint64_t)(str));
  if (renderNode != 0) {
    value1 = (int64_t *)(renderNode + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_ContextImpl_Entry_destroyHelper((uint64_t)(renderNode));
    }
  }
  return;
}

// @f4 0x1421ea080  Scaleform/gfx/GFx_DisplayObject.cpp:1549
extern void Scaleform_Render_TreeNode_SetScale9Grid(uint64_t, uint64_t);
extern uint64_t Scaleform_GFx_DisplayObjectBase_GetRenderNode(void);

void Scaleform_GFx_DisplayObjectBase_SetScale9Grid(uint64_t self,uint64_t gr)
{
  uint64_t renderNode;

  renderNode = Scaleform_GFx_DisplayObjectBase_GetRenderNode();
  Scaleform_Render_TreeNode_SetScale9Grid((uint64_t)(renderNode), (uint64_t)(gr));
  return;
}

// @f4 0x1421ea810  Scaleform/gfx/GFx_DisplayObject.cpp:563
namespace ns_Scaleform_GFx_DisplayObjectBase_SetVisibleFlag {
// void Scaleform::GFx::DisplayObjectBase::SetVisibleFlag(bool v)
// src: PC_PDB_2019 0x1421ea810
namespace Scaleform {
namespace Render { class TreeNode { public: void SetVisible(bool visible); }; }
namespace GFx {

class DisplayObjectBase
{
public:
    enum { Mask_Visible = 0x4000 };
    char pad[0x48];
    Render::TreeNode* pRenNode;
    char pad2[0x6a - 0x50];
    unsigned short Flags;

    Render::TreeNode* GetRenderNode() const;
    void SetVisibleFlag(bool v);
};

// src: PC_PDB_2019 0x1421ea810
void DisplayObjectBase::SetVisibleFlag(bool v)
{
    if (v)
    {
        Flags |= Mask_Visible;
        if (pRenNode)
            pRenNode->SetVisible(v);
    }
    else
    {
        Flags &= ~Mask_Visible;
        GetRenderNode()->SetVisible(false);
    }
}

}}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetVisibleFlag

// @f4 0x1421eaeb0  Scaleform/gfx/GFx_DisplayObject.cpp:1108
namespace ns_Scaleform_GFx_DisplayObjectBase_SetXRotation {

namespace Scaleform {
namespace Render { class TreeNode; }
namespace GFx {
class InteractiveObject;
class MovieImpl {
public:
    struct Methods {
        void* preceding[70];
        bool (MovieImpl::*GetMovieFlagBit0)() const;
    };
    const Methods* methods;
};
class ASMovieRootBase {
public:
    void* vtable;
    int refCount;
    MovieImpl* movieImpl;
    void* asSupport;
    unsigned char avmVersion;
};
class DisplayObjectBase {
public:
    struct GeomDataType {
        int X, Y;
        double XScale, YScale, Rotation;
        float originalMatrix[2][4];
        double Z, ZScale, XRotation, YRotation;
    };
    struct Methods {
        void* beforeTransform[13];
        void (DisplayObjectBase::*UpdateTransform3D)();
        void* beforeAnimation[39];
        void (DisplayObjectBase::*SetAcceptAnimMoves)(bool);
    };
    struct Dispatch { const Methods* methods; };
    int refCount;
    void* weakProxy;
    void* logVTable;
    ASMovieRootBase* pASRoot;
    unsigned Id;
    int Depth;
    unsigned CreateFrame;
    InteractiveObject* pParent;
    float LastHitTestX, LastHitTestY;
    Render::TreeNode* pRenNode;
    GeomDataType* pGeomData;

    void EnsureGeomDataCreated();
    virtual void SetXRotation(double rotation);
};

union RotationBits { double number; uint64_t bits; };
static inline bool IsNaN(double value)
{
    RotationBits rep = { value };
    const uint64_t exponent = 0x7ff0000000000000ULL & rep.bits;
    const uint64_t fraction = rep.bits & 0xfffffffffffffULL;
    if (0x7ff0000000000000ULL == exponent)
        return fraction != 0;
    return false;
}

// src: PC_PDB_2019 0x1421eaeb0
void DisplayObjectBase::SetXRotation(double rotation)
{
    if (IsNaN(rotation))
        return;

    const Dispatch* dispatch = reinterpret_cast<const Dispatch*>(this);
    if (pASRoot && (pASRoot->movieImpl->*pASRoot->movieImpl->methods->GetMovieFlagBit0)())
        EnsureGeomDataCreated();
    else
        (this->*dispatch->methods->SetAcceptAnimMoves)(false);

    if (pASRoot->avmVersion == 1) {
        double angle = fmod(rotation, 360.0);
        if (angle > 180.0)
            angle -= 360.0;
        else if (angle < -180.0)
            angle += 360.0;
        pGeomData->XRotation = angle;
    } else {
        pGeomData->XRotation = rotation;
    }
    (this->*dispatch->methods->UpdateTransform3D)();
}
}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetXRotation

// @f4 0x1421eb410  Scaleform/gfx/GFx_DisplayObject.cpp:1135
namespace ns_Scaleform_GFx_DisplayObjectBase_SetYRotation {

namespace Scaleform {
namespace Render { class TreeNode; }
namespace GFx {
class InteractiveObject;
class MovieImpl {
public:
    struct Methods {
        void* preceding[70];
        bool (MovieImpl::*GetMovieFlagBit0)() const;
    };
    const Methods* methods;
};
class ASMovieRootBase {
public:
    void* vtable;
    int refCount;
    MovieImpl* movieImpl;
    void* asSupport;
    unsigned char avmVersion;
};
class DisplayObjectBase {
public:
    struct GeomDataType {
        int X, Y;
        double XScale, YScale, Rotation;
        float originalMatrix[2][4];
        double Z, ZScale, XRotation, YRotation;
    };
    struct Methods {
        void* beforeTransform[13];
        void (DisplayObjectBase::*UpdateTransform3D)();
        void* beforeAnimation[39];
        void (DisplayObjectBase::*SetAcceptAnimMoves)(bool);
    };
    struct Dispatch { const Methods* methods; };
    int refCount;
    void* weakProxy;
    void* logVTable;
    ASMovieRootBase* pASRoot;
    unsigned Id;
    int Depth;
    unsigned CreateFrame;
    InteractiveObject* pParent;
    float LastHitTestX, LastHitTestY;
    Render::TreeNode* pRenNode;
    GeomDataType* pGeomData;

    void EnsureGeomDataCreated();
    virtual void SetYRotation(double rotation);
};

union RotationBits { double number; uint64_t bits; };
static inline bool IsNaN(double value)
{
    RotationBits rep = { value };
    const uint64_t exponent = 0x7ff0000000000000ULL & rep.bits;
    const uint64_t fraction = rep.bits & 0xfffffffffffffULL;
    if (0x7ff0000000000000ULL == exponent)
        return fraction != 0;
    return false;
}

// src: PC_PDB_2019 0x1421eb410
void DisplayObjectBase::SetYRotation(double rotation)
{
    if (IsNaN(rotation))
        return;

    const Dispatch* dispatch = reinterpret_cast<const Dispatch*>(this);
    if (pASRoot && (pASRoot->movieImpl->*pASRoot->movieImpl->methods->GetMovieFlagBit0)())
        EnsureGeomDataCreated();
    else
        (this->*dispatch->methods->SetAcceptAnimMoves)(false);

    if (pASRoot->avmVersion == 1) {
        double angle = fmod(rotation, 360.0);
        if (angle > 180.0)
            angle -= 360.0;
        else if (angle < -180.0)
            angle += 360.0;
        pGeomData->YRotation = angle;
    } else {
        pGeomData->YRotation = rotation;
    }
    (this->*dispatch->methods->UpdateTransform3D)();
}
}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetYRotation

// @f4 0x1421eb7a0  Scaleform/gfx/GFx_DisplayObject.cpp:953
namespace ns_Scaleform_GFx_DisplayObjectBase_SetZ {
namespace Scaleform {
namespace GFx {

class MovieImpl {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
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
    virtual bool IsAS3();
};

class ASMovieRootBase {
public:
    uint8_t pad00[0x10];
    MovieImpl* pMovieImpl;
};

class DisplayObjectBase {
public:
    struct GeomDataType {
        uint8_t pad00[0x40];
        double Z;
    };

    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void UpdateViewAndPerspective();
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
    virtual void SetAcceptAnimMoves(bool accept);
    virtual void SetZ(double z);

    void EnsureGeomDataCreated();

    uint8_t pad08[0x18];
    ASMovieRootBase* pASRoot;
    uint8_t pad28[0x28];
    GeomDataType* pGeomData;
};

static inline bool IsNaN(double v) {
    union {
        double d;
        uint64_t u;
    } bits;
    bits.d = v;
    return ((bits.u & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL) &&
           ((bits.u & 0x000fffffffffffffULL) != 0);
}

static inline bool IsNEGATIVE_INFINITY(double v) {
    union {
        double d;
        uint64_t u;
    } bits;
    bits.d = v;
    return bits.u == 0xfff0000000000000ULL;
}

static inline bool IsPOSITIVE_INFINITY(double v) {
    union {
        double d;
        uint64_t u;
    } bits;
    bits.d = v;
    return bits.u == 0x7ff0000000000000ULL;
}

// src: PC_PDB_2019 0x1421eb7a0
void DisplayObjectBase::SetZ(double z) {
    if (IsNaN(z)) {
        return;
    }
    if (IsNEGATIVE_INFINITY(z) || IsPOSITIVE_INFINITY(z)) {
        z = 0.0;
    }
    if (pASRoot && pASRoot->pMovieImpl->IsAS3()) {
        EnsureGeomDataCreated();
    } else {
        SetAcceptAnimMoves(false);
    }
    pGeomData->Z = z;
    UpdateViewAndPerspective();
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetZ

// @f4 0x1421eb860  Scaleform/gfx/GFx_DisplayObject.cpp:1047
namespace ns_Scaleform_GFx_DisplayObjectBase_SetZScale {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void OnTransformChanged();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void SetPerspectiveEnabled(bool enabled);
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void Dummy66();
    virtual void Dummy67();
    virtual void Dummy68();
    virtual void Dummy69();
    virtual bool IsAvm2Enabled();
};

struct ASMovieRootBase
{
    char pad[0x10];
    MovieImpl* pMovieImpl;
};

struct GeomDataType
{
    char pad[0x48];
    double ZScale;
};

class DisplayObjectBase
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void OnTransformChanged();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void SetPerspectiveEnabled(bool enabled);
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void Dummy66();
    virtual void Dummy67();
    virtual void Dummy68();
    virtual void Dummy69();
    virtual void SetZScale(double zscale);
    void EnsureGeomDataCreated();

    char pad08[0x18];
    ASMovieRootBase* pASRoot;       // 0x20
    char pad28[0x28];
    GeomDataType* pGeomData;        // 0x50
};

union DoubleBits { double d; unsigned long long i; };
static inline bool IsNaN(double v)
{
    DoubleBits u; u.d = v;
    return (u.i & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (u.i & 0xfffffffffffffULL) != 0;
}
static inline bool IsNegInf(double v) { DoubleBits u; u.d = v; return u.i == 0xfff0000000000000ULL; }
static inline bool IsPosInf(double v) { DoubleBits u; u.d = v; return u.i == 0x7ff0000000000000ULL; }

// src: PC_PDB_2019 0x1421eb860
void DisplayObjectBase::SetZScale(double zscale)
{
    if (IsNaN(zscale) || IsNegInf(zscale) || IsPosInf(zscale))
        return;
    if (pASRoot && pASRoot->pMovieImpl->IsAvm2Enabled())
        EnsureGeomDataCreated();
    else
        SetPerspectiveEnabled(false);
    pGeomData->ZScale = zscale;
    OnTransformChanged();
}

}}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetZScale

// @f4 0x1421eb960  Scaleform/render/Render_Matrix4x4.h:354
namespace ns_Scaleform_Render_Matrix4x4_float_TransformHomogeneous {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Point3
{
public:
    Point3(T x0, T y0, T z0) : x(x0), y(y0), z(z0) {}

    T x;
    T y;
    T z;
};

template<typename T>
class Matrix4x4
{
public:
    // Transforms p as (x, y, z, 1) and divides by the resulting w.
    // src: PC_PDB_2019 0x1421eb960
    Point3<T> TransformHomogeneous(const Point3<T>& p) const
    {
        T w = M[3][0] * p.x + M[3][1] * p.y + M[3][2] * p.z + M[3][3];
        return Point3<T>((M[0][0] * p.x + M[0][1] * p.y + M[0][2] * p.z + M[0][3]) / w,
                         (M[1][0] * p.x + M[1][1] * p.y + M[1][2] * p.z + M[1][3]) / w,
                         (M[2][0] * p.x + M[2][1] * p.y + M[2][2] * p.z + M[2][3]) / w);
    }

    T M[4][4];
};

template Point3<float> Matrix4x4<float>::TransformHomogeneous(const Point3<float>& p) const;

}
}
}   // namespace ns_Scaleform_Render_Matrix4x4_float_TransformHomogeneous

// @f4 0x1421ec060  Scaleform/gfx/GFx_DisplayObject.cpp:2043
namespace ns_Scaleform_GFx_DisplayObject_TransformPointToLocalAndCheckBounds {
namespace Scaleform
{
    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(const Point<T>& pt) : x(pt.x), y(pt.y) {}
            void Offset(T dx, T dy) { x += dx; y += dy; }
            const Point<T>& operator=(const Point<T>& pt) { x = pt.x; y = pt.y; return *this; }

            T x;
            T y;
        };

        template <class T>
        class Rect
        {
        public:
            T Width() const { return x2 - x1; }
            T Height() const { return y2 - y1; }

            T x1, y1, x2, y2;
        };

        template <class T> class Matrix2x4;
    }

    namespace GFx
    {
        class DisplayObjectBase
        {
        public:
            void TransformPointToLocal(Render::Point<float>* p, const Render::Point<float>& pt,
                bool bPtInParentSpace, const Render::Matrix2x4<float>* mat) const;
        };

        class DisplayObject : public DisplayObjectBase
        {
        public:
            struct ScrollRectInfo
            {
                Render::Rect<double> Rectangle;
            };

            bool TransformPointToLocalAndCheckBounds(Render::Point<float>* p, const Render::Point<float>& pt,
                bool bPtInParentSpace, const Render::Matrix2x4<float>* mat) const;

            char pad0[0x80];
            ScrollRectInfo* pScrollRect;   // +0x80
        };

        // src: PC_PDB_2019 0x1421ec060
        bool DisplayObject::TransformPointToLocalAndCheckBounds(Render::Point<float>* p, const Render::Point<float>& pt,
            bool bPtInParentSpace, const Render::Matrix2x4<float>* mat) const
        {
            if (pScrollRect)
            {
                Render::Point<float> localPt2;
                TransformPointToLocal(&localPt2, pt, bPtInParentSpace, mat);
                *p = localPt2;
                p->Offset((float)pScrollRect->Rectangle.x1, (float)pScrollRect->Rectangle.y1);
                if (localPt2.x < 0 || localPt2.y < 0 || localPt2.x > pScrollRect->Rectangle.Width() || localPt2.y > pScrollRect->Rectangle.Height())
                    return false;
            }
            else
                TransformPointToLocal(p, pt, bPtInParentSpace, mat);
            return true;
        }
    }
}
}   // namespace ns_Scaleform_GFx_DisplayObject_TransformPointToLocalAndCheckBounds

// @f4 0x1421ec130  Scaleform/render/Render_Matrix3x4.h:729
namespace ns_Scaleform_Render_Matrix3x4_float_Translation {
struct Object {
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
};

Object* Scaleform_Render_Matrix3x4_float_Translation(Object* matrix, float tX, float tY, float tZ)
{
    memset(matrix, 0, 0x30);
    matrix->m03 = tX;
    matrix->m13 = tY;
    matrix->m23 = tZ;
    matrix->m00 = 1.0f;
    matrix->m11 = 1.0f;
    matrix->m22 = 1.0f;
    return matrix;
}
}   // namespace ns_Scaleform_Render_Matrix3x4_float_Translation

// @f4 0x142b1af50  Scaleform/kernel/sf_array.h:100
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_GFx_DisplayObject {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_DisplayObject()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_GFx_DisplayObject
