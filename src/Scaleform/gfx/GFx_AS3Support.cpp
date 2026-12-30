// Functions of Scaleform/gfx/GFx_AS3Support in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "shared/ObjectSlot.h"

// @f4 0x1422ed770  Scaleform/kernel/SF_RefCount.h:409
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_ASIMEManager_ctor_GFx_AS3Support(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}

// @f4 0x1422ed7b0  Scaleform/gfx/GFx_LoadProcess.h:296
namespace ns_Scaleform_GFx_LoadProcess_AllocTag_Scaleform_GFx_AS3_DoAbc {
struct LoadProcess;
struct LoadTaskData;
struct Object3;
struct Object4;

struct LoadProcess
{
    uint8_t pad0[0x38];
    LoadTaskData* m38; // +0x38
    void* AllocTag();
};

struct LoadTaskData
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
    void* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char Scaleform_GFx_AS3_DoAbc_vftable[];
void* Scaleform_GFx_DataAllocator_OverflowAlloc(void*, int, void*);

void* LoadProcess::AllocTag()
{
    Object4* value6;
    if ((unsigned __int64)((unsigned __int64)m38->m18) >= 0x10)
    {
        LoadTaskData* value = m38;
        void* value2 = m38->m18;
        void* value3 = m38->m10;
        m38->m10 = (Object3*)&m38->m10->m10;
        value->m18 = ((uint8_t*)value2 - 0x10);
        value6 = (Object4*)value3;
    }
    else
    {
        void* result = Scaleform_GFx_DataAllocator_OverflowAlloc(&m38->m10, 0x10, m38);
        value6 = (Object4*)result;
    }
    if (value6 != 0)
    {
        value6->m0 = Scaleform_GFx_AS3_DoAbc_vftable;
        (&value6->m8)[0] = 0;
        return value6;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_LoadProcess_AllocTag_Scaleform_GFx_AS3_DoAbc

// @f4 0x1422ed9f0  Scaleform/gfx/as3/as3_avmsprite.h:271
struct AvmMovieClip;

struct AvmMovieClip
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    void* m38; // +0x38
    uint8_t pad40[0x8];
    void* m48; // +0x48
    void* m50; // +0x50
};

extern unsigned char Scaleform_GFx_AS3_AvmMovieClip_vftable_AvmDisplayObj[];
extern unsigned char Scaleform_GFx_AS3_AvmMovieClip_vftable_AvmInteractiveObjBase[];
extern unsigned char Scaleform_GFx_AS3_AvmMovieClip_vftable_AvmDisplayObjContainer[];
extern unsigned char Scaleform_GFx_AS3_AvmMovieClip_vftable_AvmSpriteBase[];
void Scaleform_GFx_AS3_AvmSprite_ctor(void*);

void* Scaleform_GFx_AS3_AvmMovieClip_ctor(AvmMovieClip* apArg1)
{
    Scaleform_GFx_AS3_AvmSprite_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_AvmMovieClip_vftable_AvmDisplayObj;
    apArg1->m38 = Scaleform_GFx_AS3_AvmMovieClip_vftable_AvmInteractiveObjBase;
    apArg1->m48 = Scaleform_GFx_AS3_AvmMovieClip_vftable_AvmDisplayObjContainer;
    apArg1->m50 = Scaleform_GFx_AS3_AvmMovieClip_vftable_AvmSpriteBase;
    return apArg1;
}

// @f4 0x1422edba0
namespace ns_Scaleform_GFx_AS3_AbcDataBuffer_dtor {
struct DataDesc
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct AbcDataBuffer
{
    uint8_t unk00[0x10];
    DataDesc* block10;
    uint8_t unk18[0x08];
    DataDesc* block20;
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

extern void* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*);

void Scaleform_GFx_AS3_AbcDataBuffer_dtor(AbcDataBuffer* owner)
{
    DataDesc* block20 = (DataDesc*)((uintptr_t)owner->block20 & ~(uintptr_t)3);
    if (_InterlockedDecrement(&block20->refCount) == 0)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(block20);

    DataDesc* block10 = (DataDesc*)((uintptr_t)owner->block10 & ~(uintptr_t)3);
    if (_InterlockedDecrement(&block10->refCount) == 0)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(block10);

    Scaleform_RefCountImplCore_dtor(owner);
}
}   // namespace ns_Scaleform_GFx_AS3_AbcDataBuffer_dtor

// @f4 0x1422edc00
namespace ns_Scaleform_GFx_AS3_DoAbc_dtor {
struct DoAbc;

struct DoAbc
{
    void* m0; // +0x0
    void* pAbc; // +0x8
};

extern unsigned char Scaleform_GFx_ExecuteTag_vftable[];
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_GFx_AS3_DoAbc_dtor(DoAbc* apArg1)
{
    if (apArg1->pAbc != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pAbc);
    }
    apArg1->m0 = Scaleform_GFx_ExecuteTag_vftable;
    return Scaleform_GFx_ExecuteTag_vftable;
}
}   // namespace ns_Scaleform_GFx_AS3_DoAbc_dtor

// @f4 0x1422edc60  Scaleform/gfx/as3/as3_movieroot.h:287
namespace ns_Scaleform_GFx_AS3_MemoryContextImpl_dtor {
extern uint8_t Scaleform_GFx_AS3_MemoryContextImpl_vftable;
extern void* Scaleform_MemoryHeap_LimitHandler_vftable;
extern uint8_t Scaleform_GFx_MemoryContext_vftable;

void Scaleform_RefCountNTSImpl_Release(void* object);
void* Scaleform_RefCountImpl_Release(void*);
void Scaleform_RefCountImplCore_dtor(void* object);

struct MemoryHeap
{
    virtual void unk00() = 0;
    virtual void Size() = 0;
    virtual void GetMemoryStats() = 0;
    virtual void ContainsBlockImpl() = 0;
    virtual void AllocateAlignImpl() = 0;
    virtual void DeallocateAlignImpl(int arg) = 0;
};

struct MemoryContextImpl
{
    void* unk00;
    void* unk08;
    MemoryHeap* Heap;
    void* StringMgr;
    void* ASGC;
    void* TextAllocator_pObject;
    void* unk30;
};

void Scaleform_GFx_AS3_MemoryContextImpl_dtor(MemoryContextImpl* state)
{
    state->unk00 = &Scaleform_GFx_AS3_MemoryContextImpl_vftable;
    state->Heap->DeallocateAlignImpl(0);

    void** slot = &state->unk30;
    *slot = &Scaleform_MemoryHeap_LimitHandler_vftable;

    if (state->TextAllocator_pObject)
        Scaleform_RefCountNTSImpl_Release(state->TextAllocator_pObject);
    if (state->ASGC)
        Scaleform_RefCountImpl_Release(state->ASGC);
    if (state->StringMgr)
        Scaleform_RefCountImpl_Release(state->StringMgr);

    state->unk00 = &Scaleform_GFx_MemoryContext_vftable;
    return Scaleform_RefCountImplCore_dtor(state);
}
}   // namespace ns_Scaleform_GFx_AS3_MemoryContextImpl_dtor

// @f4 0x1422edde0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_ASRefCountCollector_operator_assign {
// src: PC_PDB_2019 0x1422edde0
namespace Scaleform
{
	class Unnamed;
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

	template class Ptr<Unnamed>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_ASRefCountCollector_operator_assign

// @f4 0x1422ede20  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_ASStringManager_operator_assign {
// src: PC_PDB_2019 0x1422ede20
namespace Scaleform
{
	class Unnamed;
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

	template class Ptr<Unnamed>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ASStringManager_operator_assign

// @f4 0x1422ede60  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_AbcDataBuffer_operator_assign {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_AS3_AbcDataBuffer_operator_assign(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_AbcDataBuffer_operator_assign

// @f4 0x1422eded0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_AbcDataBuffer {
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

void* Scaleform_RefCountBase_scalar_deleting_dtor_AbcDataBuffer(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_AbcDataBuffer

// @f4 0x1422edf10
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_MemoryContext {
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

void* Scaleform_RefCountBase_scalar_deleting_dtor_MemoryContext(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_MemoryContext

// @f4 0x1422edf50
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_263 {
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

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_263(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_263

// @f4 0x1422edf90
namespace ns_Scaleform_GFx_AS3Support_scalar_deleting_dtor {
struct AS3Support;
struct MemoryHeap;

struct AS3Support
{
    void* m0; // +0x0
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
extern unsigned char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(AS3Support*, int);

void* Scaleform_GFx_AS3Support_scalar_deleting_dtor(AS3Support* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3Support_scalar_deleting_dtor

// @f4 0x1422edfe0
namespace ns_Scaleform_GFx_ASSupport_scalar_deleting_dtor {
struct ASSupport;
struct MemoryHeap;

struct ASSupport
{
    void* m0; // +0x0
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
extern unsigned char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(ASSupport*, int);

void* Scaleform_GFx_ASSupport_scalar_deleting_dtor(ASSupport* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ASSupport_scalar_deleting_dtor

// @f4 0x1422ee030
namespace ns_Scaleform_GFx_AS3_AbcDataBuffer_scalar_deleting_dtor {
namespace Scaleform
{
    // Only the slot this unit calls is named; Free is the thirteenth virtual function.
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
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
        virtual void Free(void* ptr);  // 60
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    struct AtomicOpsRaw_4ByteImpl
    {
        typedef unsigned int T;
        typedef volatile long* InterlockTPtr;

        static T ExchangeAdd_NoSync(volatile T* p, T val) { return (T)_InterlockedExchangeAdd((InterlockTPtr)p, (long)val); }
    };

    template <class C>
    class AtomicOps
    {
        typedef AtomicOpsRaw_4ByteImpl Ops;
        typedef Ops::T T;
        typedef volatile T* PT;
        union C2T_union
        {
            C c;
            T t;
        };

    public:
        static C ExchangeAdd_NoSync(volatile C* p, C val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };
}

namespace Scaleform
{
    class Memory
    {
    public:
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };
}

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;  // 08
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        static void checkInvalidDelete(RefCountImpl*) {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        void operator delete(void* p)
        {
            Base::checkInvalidDelete((Base*)p);
            Memory::Free(p);
        }
    };

    template <class C, int Stat>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
    {
    };

    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;              // 00
            volatile int RefCount;    // 08
            char Data[1];             // 0C

            void Release()
            {
                if ((AtomicOps<int>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Memory::Free(this);
            }
        };

        ~String() { GetData()->Release(); }

        typedef union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion u;
            u.pData = pData;
            u.HeapTypeBits = (u.HeapTypeBits & ~(size_t)3);
            return u.pData;
        }

        union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            class AbcDataBuffer : public RefCountBase<AbcDataBuffer, 263>
            {
            public:
                void* Scaleform_GFx_AS3_AbcDataBuffer_scalar_deleting_dtor(unsigned int flags);

                String Name;            // 10
                unsigned int DataSize;  // 18
                unsigned char Flags;    // 1C
                StringLH FileName;      // 20
                unsigned char Data[1];  // 28
            };

            // Q14: the compiler-generated scalar deleting destructor, written by hand.
            // src: PC_PDB_2019 0x1422ee030
            void* AbcDataBuffer::Scaleform_GFx_AS3_AbcDataBuffer_scalar_deleting_dtor(unsigned int flags)
            {
                FileName.~StringLH();
                Name.~String();
                this->RefCountImplCore::~RefCountImplCore();
                if (flags & 1)
                    operator delete(this);
                return this;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AbcDataBuffer_scalar_deleting_dtor

// @f4 0x1422ee0b0
namespace ns_Scaleform_GFx_AS3_DoAbc_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// ExecuteTag's vtable
extern unsigned char Scaleform_GFx_ExecuteTag_vftable[];
void* operator_delete_BGSAIWorldLocation(void*);
void* Scaleform_RefCountImpl_Release(void*, int);

struct DoAbc
{
    void* vtable;
    void* pAbc; // Ptr<AbcDataBuffer>
};

// src: PC_PDB_2019 0x1422ee0b0 (Scaleform::GFx::AS3::DoAbc scalar deleting destructor)
void* DoAbc_ScalarDeletingDestructor(DoAbc* self, int flags)
{
    if (self->pAbc != 0)
    {
        Scaleform_RefCountImpl_Release(self->pAbc, flags);
    }
    self->vtable = Scaleform_GFx_ExecuteTag_vftable;
    if ((flags & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_DoAbc_scalar_deleting_dtor

// @f4 0x1422ee100
namespace ns_Scaleform_GFx_AS3_MemoryContextImpl_HeapLimit_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_MemoryHeap_LimitHandler_vftable;

struct HeapLimit {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
HeapLimit *Scaleform_GFx_AS3_MemoryContextImpl_HeapLimit_scalar_deleting_dtor(HeapLimit *object, unsigned char flags)
{
    object->vftable = &Scaleform_MemoryHeap_LimitHandler_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_MemoryContextImpl_HeapLimit_scalar_deleting_dtor

// @f4 0x1422ee130
namespace ns_Scaleform_MemoryHeap_LimitHandler_scalar_deleting_dtor {
struct LimitHandler;

struct LimitHandler
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_MemoryHeap_LimitHandler_vftable[];
void operator_delete_BGSAIWorldLocation(LimitHandler*, unsigned char);

void* Scaleform_MemoryHeap_LimitHandler_scalar_deleting_dtor(LimitHandler* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_MemoryHeap_LimitHandler_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_MemoryHeap_LimitHandler_scalar_deleting_dtor

// @f4 0x1422ee160
namespace ns_Scaleform_GFx_MemoryContext_scalar_deleting_dtor {
struct MemoryContext;
struct MemoryHeap;

struct MemoryContext
{
    void* m0; // +0x0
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
extern unsigned char Scaleform_GFx_MemoryContext_vftable[];
void Scaleform_RefCountImplCore_dtor(MemoryContext*, int);

void* Scaleform_GFx_MemoryContext_scalar_deleting_dtor(MemoryContext* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_MemoryContext_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MemoryContext_scalar_deleting_dtor

// @f4 0x1422ee1b0
namespace ns_Scaleform_GFx_AS3_MemoryContextImpl_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_MemoryContextImpl_dtor(void*, int);

void* Scaleform_GFx_AS3_MemoryContextImpl_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_MemoryContextImpl_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_MemoryContextImpl_scalar_deleting_dtor

// @f4 0x1422ee1f0  Scaleform/gfx/GFx_AS3Support.cpp:374
namespace ns_Scaleform_GFx_AS3Support_AllocPlaceObject2Tag {
extern const void* const Scaleform_GFx_PlaceObject2Tag_vftable[];

namespace Scaleform {
namespace GFx {

class DataAllocator
{
public:
    uint8_t* pCurrent;
    unsigned __int64 BytesLeft;
};

struct MovieDataDef_LoadTaskData
{
    uint8_t pad0[0x10];
    DataAllocator TagMemAllocator;
};

class LoadProcess
{
public:
    uint8_t pad0[0x38];
    MovieDataDef_LoadTaskData* pLoadData;
};

class GFxPlaceObjectBase
{
public:
    const void* vtable;
};

class PlaceObject2Tag : public GFxPlaceObjectBase
{
public:
    uint8_t pData[1];
};

class ASSupport
{
public:
    uint8_t pad0[24];
};

class AS3Support : public ASSupport
{
public:
    virtual PlaceObject2Tag* AllocPlaceObject2Tag(LoadProcess* p, unsigned __int64 dataSz, unsigned char flags);
};

void* Scaleform_GFx_DataAllocator_OverflowAlloc(DataAllocator* allocator, unsigned __int64 bytes);

// src: PC_PDB_2019 0x1422ee1f0
PlaceObject2Tag* AS3Support::AllocPlaceObject2Tag(LoadProcess* p, unsigned __int64 dataSz, unsigned char)
{
    DataAllocator* allocator = &p->pLoadData->TagMemAllocator;
    unsigned __int64 allocSize = (dataSz + 0x16) & ~(unsigned __int64)7;
    unsigned __int64 bytesLeft = allocator->BytesLeft;
    void* memory;

    if (allocSize <= bytesLeft)
    {
        uint8_t* current = allocator->pCurrent;
        unsigned __int64 remaining = bytesLeft - allocSize;
        allocator->pCurrent = current + allocSize;
        allocator->BytesLeft = remaining;
        memory = current;
    }
    else
    {
        memory = Scaleform_GFx_DataAllocator_OverflowAlloc(allocator, allocSize);
    }

    if (memory != 0)
    {
        PlaceObject2Tag* tag = static_cast<PlaceObject2Tag*>(memory);
        tag->vtable = Scaleform_GFx_PlaceObject2Tag_vftable;
        return tag;
    }
    return 0;
}

}
}
}   // namespace ns_Scaleform_GFx_AS3Support_AllocPlaceObject2Tag

// @f4 0x1422ee250  Scaleform/gfx/GFx_AS3Support.cpp:379
namespace ns_Scaleform_GFx_AS3Support_AllocPlaceObject3Tag {
// src: PC_PDB_2019 0x1422ee250
// Allocates a PlaceObject3Tag (with dataSz trailing bytes) from the load data's tag allocator and constructs it.
extern void* Scaleform_GFx_PlaceObject3Tag_vftable; // PlaceObject3Tag vtable

namespace Scaleform { namespace GFx {

class DataAllocator
{
public:
    void* Alloc(unsigned __int64 bytes)
    {
        bytes = (bytes + 7) & ~(unsigned __int64)7;
        if (bytes <= BytesLeft)
        {
            void* p = pCurrent;
            pCurrent += bytes;
            BytesLeft -= bytes;
            return p;
        }
        return OverflowAlloc(bytes);
    }
private:
    void* OverflowAlloc(unsigned __int64 bytes);
    unsigned char* pCurrent;
    unsigned __int64 BytesLeft;
};

class MovieDataDef { public: class LoadTaskData { public: char pad[0x10]; DataAllocator TagMemAllocator; }; };

class LoadProcess
{
public:
    char pad[0x38];
    MovieDataDef::LoadTaskData* pLoadData;
};

class PlaceObject3Tag
{
public:
    PlaceObject3Tag() { vtbl = &Scaleform_GFx_PlaceObject3Tag_vftable; }
    void** vtbl;
    unsigned char pData[1];
};

class AS3Support
{
public:
    virtual PlaceObject3Tag* AllocPlaceObject3Tag(LoadProcess* p, unsigned __int64 dataSz);
};

PlaceObject3Tag* AS3Support::AllocPlaceObject3Tag(LoadProcess* p, unsigned __int64 dataSz)
{
    void* mem = p->pLoadData->TagMemAllocator.Alloc(sizeof(PlaceObject3Tag) - 1 + dataSz);
    return new (mem) PlaceObject3Tag;
}

} }
}   // namespace ns_Scaleform_GFx_AS3Support_AllocPlaceObject3Tag

// @f4 0x1422ee2b0  Scaleform/gfx/GFx_AS3Support.cpp:389
namespace ns_Scaleform_GFx_AS3Support_AllocRemoveObject2Tag {
extern void* Scaleform_GFx_RemoveObject2Tag_vftable;

struct LoadTaskData
{
    uint8_t unk00[0x10];
    uint8_t* TagMemAllocator_pCurrent;
    uint64_t TagMemAllocator_BytesLeft;
};

struct LoadProcess
{
    uint8_t unk00[0x38];
    LoadTaskData* buffer;
};

void* Scaleform_GFx_DataAllocator_OverflowAlloc(uint8_t* buffer, uint32_t size);

void* Scaleform_GFx_AS3Support_AllocRemoveObject2Tag(void* unused, LoadProcess* p)
{
    LoadTaskData* buffer = p->buffer;
    uint8_t* result;

    if (buffer->TagMemAllocator_BytesLeft >= 0x10)
    {
        result = buffer->TagMemAllocator_pCurrent;
        buffer->TagMemAllocator_pCurrent = result + 0x10;
        buffer->TagMemAllocator_BytesLeft -= 0x10;
    }
    else
    {
        result = (uint8_t*)Scaleform_GFx_DataAllocator_OverflowAlloc((uint8_t*)buffer + 0x10, 0x10);
    }

    if (result != 0)
    {
        *(void**)result = &Scaleform_GFx_RemoveObject2Tag_vftable;
        return result;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3Support_AllocRemoveObject2Tag

// @f4 0x1422ee310  Scaleform/gfx/GFx_AS3Support.cpp:384
namespace ns_Scaleform_GFx_AS3Support_AllocRemoveObjectTag {
extern uint8_t Scaleform_GFx_RemoveObjectTag_vftable;
void* Scaleform_GFx_DataAllocator_OverflowAlloc(uint8_t*,uint32_t);

struct LoadTaskData
{
    uint8_t unk00[0x10];
    uint8_t* TagMemAllocator_pCurrent;
    uint64_t TagMemAllocator_BytesLeft;
};

struct LoadProcess
{
    uint8_t unk00[0x38];
    LoadTaskData* allocator;
};

void* Scaleform_GFx_AS3Support_AllocRemoveObjectTag(void* unused, LoadProcess* p)
{
    LoadTaskData* allocator = p->allocator;
    void* result;

    if (allocator->TagMemAllocator_BytesLeft >= 0x18)
    {
        result = allocator->TagMemAllocator_pCurrent;
        allocator->TagMemAllocator_pCurrent += 0x18;
        allocator->TagMemAllocator_BytesLeft -= 0x18;
    }
    else
    {
        result = Scaleform_GFx_DataAllocator_OverflowAlloc((uint8_t*)&allocator->TagMemAllocator_pCurrent, 0x18);
    }

    if (result != 0)
    {
        *(void**)result = &Scaleform_GFx_RemoveObjectTag_vftable;
        return result;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3Support_AllocRemoveObjectTag

// @f4 0x1422ee370  Scaleform/gfx/GFx_AS3Support.cpp:216
namespace ns_Scaleform_GFx_AS3Support_CreateASIMEManager {
struct MemoryHeap;
struct Object2;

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
    virtual void* vf10(int, int);
};

struct Object2
{
    void* m0; // +0x0
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void* Scaleform_GFx_AS3_IMEManager_ctor(void*);

void* Scaleform_GFx_AS3Support_CreateASIMEManager(void* apArg1, Object2* apArg2)
{
    void* result = Scaleform_Memory_pGlobalHeap->vf10(0xe0, 0);
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_AS3_IMEManager_ctor(result);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3Support_CreateASIMEManager

// @f4 0x1422ee910  Scaleform/gfx/GFx_AS3Support.cpp:206
namespace ns_Scaleform_GFx_AS3Support_CreateMovie {
struct MemoryHeap
{
    virtual void* unk00();
    virtual void* Size();
    virtual void* GetMemoryStats();
    virtual void* ContainsBlockImpl();
    virtual void* AllocateAlignImpl();
    virtual void* DeallocateAlignImpl();
    virtual void* TryAllocateImpl();
    virtual void* GetName();
    virtual void* Allocate();
    virtual void* Deallocate();
    virtual void* PointerInHeap(uint32_t type, uint32_t flags);
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    MemoryHeap* component;
};

void* Scaleform_GFx_MovieImpl_ctor(void* component, MemoryHeap* owner);
void* Scaleform_GFx_AS3_MovieRoot_ctor(void* object, Holder* holder, void* arg, void* self);
void* Scaleform_RefCountImpl_Release(void*);

void* Scaleform_GFx_AS3Support_CreateMovie(void* self, Holder* memContext)
{
    MemoryHeap* component = memContext->component;

    void* first = component->PointerInHeap(0x3140, 0);
    void* intermediate;
    if (first)
        intermediate = Scaleform_GFx_MovieImpl_ctor(first, component);
    else
        intermediate = 0;

    MemoryHeap* second = (MemoryHeap*)component->PointerInHeap(0x4a8, 0);
    if (second)
    {
        void* result = Scaleform_GFx_AS3_MovieRoot_ctor(second, memContext, intermediate, self);
        if (result)
            Scaleform_RefCountImpl_Release(result);
    }

    return intermediate;
}
}   // namespace ns_Scaleform_GFx_AS3Support_CreateMovie

// @f4 0x1422eebe0  Scaleform/gfx/GFx_AS3Support.h:86
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3Support_DoActionLoader() {
}

// @f4 0x1422eebf0  Scaleform/gfx/GFx_AS3Support.cpp:368
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3Support_DoActions() {
}

// @f4 0x1422eec00  Scaleform/gfx/GFx_AS3Support.h:87
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3Support_DoInitActionLoader() {
}

// @f4 0x1422eecf0  Scaleform/gfx/GFx_AS3Support.cpp:71
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void Scaleform_GFx_AS3_DoAbc_ExecuteWithPriority(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s1();
    return;
}

// @f4 0x1422eed00  Scaleform/gfx/GFx_LoadProcess.h:486
struct SettingHolder {
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058; uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078; uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098; uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8; uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8; uint64_t unk0E0; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1A0; uint64_t unk1A8; uint64_t unk1B0; uint64_t unk1B8; uint64_t unk1C0; uint64_t unk1C8; uint64_t unk1D0; uint64_t unk1D8; uint64_t unk1E0; uint64_t unk1E8; uint64_t unk1F0; uint64_t unk1F8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298; uint64_t unk2A0; uint64_t unk2A8; uint64_t unk2B0; uint64_t unk2B8; uint64_t unk2C0; uint64_t unk2C8; uint64_t unk2D0; uint64_t unk2D8; uint64_t unk2E0; uint64_t unk2E8; uint64_t unk2F0; uint64_t unk2F8; uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358; uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390; uint64_t unk398; uint64_t unk3A0; uint64_t unk3A8; uint64_t unk3B0; uint64_t unk3B8; uint64_t unk3C0; uint64_t unk3C8; uint64_t unk3D0; uint64_t unk3D8; uint64_t unk3E0; uint64_t unk3E8; uint64_t unk3F0; uint64_t unk3F8; uint64_t unk400; uint64_t unk408;
    uint32_t value;   // +0x410
};

uint32_t Scaleform_GFx_LoadProcess_GetASInitActionTagsNum(SettingHolder* holder)
{
    return holder->value;
}

// @f4 0x1422eed10  Scaleform/gfx/GFx_AS3Support.h:79
char Scaleform_GFx_AS3Support_GetAVMVersion()
{
    return 2;
}

// @f4 0x1422eed20  Scaleform/gfx/GFx_LoadProcess.h:487
namespace ns_Scaleform_GFx_LoadProcess_IncASInitActionTagsNum {
// src: PC_PDB_2019 0x1422eed20

namespace Scaleform
{
    namespace GFx
    {
        // The load process; only the init-action tag counter is touched here.
        class LoadProcess
        {
        public:
            void IncASInitActionTagsNum();

        private:
            uint8_t m_reserved[0x410];
            unsigned int ASInitActionTagsNum;
        };

        // src: PC_PDB_2019 0x1422eed20
        void LoadProcess::IncASInitActionTagsNum()
        {
            ++ASInitActionTagsNum;
        }
    }
}
}   // namespace ns_Scaleform_GFx_LoadProcess_IncASInitActionTagsNum

// @f4 0x1422eed30  Scaleform/gfx/GFx_AS3Support.cpp:79
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_AS3_DoAbc_IsActionTag()
{
    return true;
}

// @f4 0x1422eed40  Scaleform/gfx/GFx_AS3Support.h:92
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3Support_ReadButton2ActionConditions() {
}

// @f4 0x1422eed50  Scaleform/gfx/GFx_AS3Support.h:90
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3Support_ReadButtonActions() {
}

// @f4 0x1422eef50  Scaleform/gfx/GFx_AS3Support.cpp:84
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_DoAbc_Trace() {
}

// @f4 0x142b24420  Scaleform/kernel/sf_hash.h:1209
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_AS3Support()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
