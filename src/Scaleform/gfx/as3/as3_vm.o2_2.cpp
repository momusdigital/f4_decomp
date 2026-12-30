// Functions of Scaleform/gfx/as3/as3_vm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <math.h>
#include "shared/AllocatorStub.h"
#include "shared/DataDesc.h"
#include "shared/MemoryHeap.h"
#include "shared/RCntPtr.h"
#include "shared/ScaleformHeap.h"
#include "shared/RefCountedBlock.h"
#include "shared/RefCounted.h"
#include "shared/HandleManager.h"
#include "shared/WeakProxy.h"
#include "shared/Extra.h"

// @f4 0x1420755b0
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_Function {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Cls {
    uint8_t unk00[8];
    void* ptr08;
};

extern "C" Cls* Scaleform_HashNode_scalar_deleting_dtor_InstanceTraits(Cls* self, uint32_t flags)
{
    void* p = self->ptr08;
    if (p != nullptr) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptr08 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else {
            uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20);
            if ((v & 0x3FFFFF) != 0) {
                v = v - 1;
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20) = v;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_Function

// @f4 0x142075610
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_MovieDefImpl {
extern "C" void Scaleform_GFx_Resource_Release(void* ptr);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Cls {
    uint64_t unk00;
    void* unk08;
};

extern "C" Cls* Scaleform_HashNode_scalar_deleting_dtor_MovieDefImpl(Cls* self, uint32_t flags)
{
    void* ptr = self->unk08;
    if (ptr != nullptr) {
        Scaleform_GFx_Resource_Release(ptr);
    }
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_MovieDefImpl

// @f4 0x142075650
void Scaleform_HashNode_dtor_Object(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* Scaleform_HashNode_scalar_deleting_dtor_Object(void* apArg1, int apArg2)
{
    Scaleform_HashNode_dtor_Object(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}

// @f4 0x142075680
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_AbcMultinameHash {
// Scaleform_HashNode_scalar_deleting_dtor_AbcMultinameHash: deleting destructor: drops the tagged value reference (a tagged pointer loses
// its tag bit's extra count; an object loses one reference and is checked for release), then
// frees the object when asked.

struct TaggedTarget
{
    void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();

    unsigned char pad00[0x20];
    unsigned int refBits;
};

void FreeDefaultAlignedAllocation(void* a_block);

struct TaggedValueHolder
{
    TaggedValueHolder* Scaleform_HashNode_scalar_deleting_dtor_AbcMultinameHash(unsigned int a_flags);

    unsigned char pad00[0x10];
    unsigned long long tagged;
};

TaggedValueHolder* TaggedValueHolder::Scaleform_HashNode_scalar_deleting_dtor_AbcMultinameHash(unsigned int a_flags)
{
    unsigned long long value = tagged;
    if (value) {
        if (value & 1) {
            tagged = value - 1;
        } else {
            TaggedTarget* target = reinterpret_cast<TaggedTarget*>(value);
            unsigned int bits = target->refBits;
            if (bits & 0x3fffff) {
                target->refBits = bits - 1;
                target->Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
            }
        }
    }
    if (a_flags & 1) {
        FreeDefaultAlignedAllocation(this);
    }
    return this;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_AbcMultinameHash

// @f4 0x1420756e0
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_ClassTraits {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Cls {
    void* unk00;
    void* unk08;
};

extern "C" Cls* Scaleform_HashNode_scalar_deleting_dtor_ClassTraits(Cls* self, uint32_t flags)
{
    void* p = self->unk08;
    if (p != nullptr) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->unk08 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else {
            uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20);
            if ((v & 0x3FFFFF) != 0) {
                v = v - 1;
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20) = v;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
    void* q = self->unk00;
    if (--*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(q) + 0x18) == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(q);
    }
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_ClassTraits

// @f4 0x142075750
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_MultinameHash_bool {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Cls {
    void* unk00;
    void* unk08;
};

extern "C" Cls* Scaleform_HashNode_scalar_deleting_dtor_MultinameHash_bool(Cls* self, uint32_t flags)
{
    void* p = self->unk08;
    if (p != nullptr) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->unk08 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else {
            uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20);
            if ((v & 0x3FFFFF) != 0) {
                v = v - 1;
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20) = v;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
    void* q = self->unk00;
    if (--*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(q) + 0x18) == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(q);
    }
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_MultinameHash_bool

// @f4 0x1420757c0
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_ASStringNode {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct ASStringNode {
    uint64_t pData;
    uint64_t pManager;
    uint64_t pLower;
    uint32_t RefCount;
};

struct Holder {
    ASStringNode* ptr;
};

extern "C" Holder* Scaleform_HashNode_scalar_deleting_dtor_ASStringNode(Holder* self, uint32_t flags)
{
    ASStringNode* obj = self->ptr;
    if (obj != nullptr) {
        if (--obj->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(obj);
        }
    }
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_ASStringNode

// @f4 0x142075800
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_MovieImpl {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Cls {
    void* unk00;
};

extern "C" Cls* Scaleform_HashNode_scalar_deleting_dtor_MovieImpl(Cls* self, uint32_t flags)
{
    uint8_t* inner = static_cast<uint8_t*>(self->unk00);
    if (--*reinterpret_cast<int32_t*>(inner + 0x18) == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(inner);
    }
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_MovieImpl

// @f4 0x142075840
void Scaleform_HashNode_dtor_ASString_ASStringHashFunctor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* Scaleform_HashNode_scalar_deleting_dtor_ASString_Value(void* apArg1, int apArg2)
{
    Scaleform_HashNode_dtor_ASString_ASStringHashFunctor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}

// @f4 0x142075870
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_Abc {
// A heap object whose reference count lives in the word at +0x20.  src: RTTI
struct RefCounted {
    char reserved[0x20];
    uint32_t refCount;
};

// Releases one reference to a counted object.  src: shared symbol map
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted* target);
// Frees a block obtained from the engine's default aligned allocator.  src: shared symbol map
void FreeDefaultAlignedAllocation(void* block);

// A holder of a tagged reference.  Bit 0 of the reference marks an untagged,
// non-counted reference; a clear bit marks a heap object with a packed count.
// src: reasoned name
class TaggedRefHolder {
public:
    void* unk00;
    RefCounted* reference;  // +0x08

    TaggedRefHolder* Release(uint32_t flags);
};

TaggedRefHolder* TaggedRefHolder::Release(uint32_t flags)
{
    RefCounted* target = this->reference;
    if (target != nullptr) {
        if (((uintptr_t)target & 1) != 0) {
            this->reference = (RefCounted*)((uintptr_t)target - 1);
        } else {
            uint32_t refs = target->refCount;
            if ((refs & 0x3fffff) != 0) {
                target->refCount = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
            }
        }
    }
    if (flags & 1) {
        FreeDefaultAlignedAllocation(this);
    }
    return this;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_Abc

// @f4 0x1420758d0
namespace ns_Scaleform_Ptr_Scaleform_GFx_ASStringNode_scalar_deleting_dtor {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct ASStringNode {
    uint64_t pData;
    uint64_t pManager;
    uint64_t pLower;
    uint32_t RefCount;
};

struct Holder {
    ASStringNode* ptr;
};

extern "C" Holder* Scaleform_Ptr_Scaleform_GFx_ASStringNode_scalar_deleting_dtor(Holder* self, uint32_t flags)
{
    ASStringNode* obj = self->ptr;
    if (obj != nullptr) {
        if (--obj->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(obj);
        }
    }
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ASStringNode_scalar_deleting_dtor

// @f4 0x142075910
namespace ns_Scaleform_Ptr_Scaleform_AmpMovieObjectDesc_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Cls {
    void* unk00;
};

extern "C" Cls* Scaleform_Ptr_Scaleform_AmpMovieObjectDesc_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        Scaleform_RefCountImpl_Release(self->unk00);
    }
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_AmpMovieObjectDesc_scalar_deleting_dtor

// @f4 0x142075950
namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObjectBase_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountNTSImpl_Release(void* ptr);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Cls {
    void* unk00;
};

extern "C" Cls* Scaleform_Ptr_Scaleform_GFx_DisplayObjectBase_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        Scaleform_RefCountNTSImpl_Release(self->unk00);
    }
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObjectBase_scalar_deleting_dtor

// @f4 0x142075990
namespace ns_Scaleform_Ptr_Scaleform_GFx_InteractiveObject_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountNTSImpl_Release(void* ptr);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Cls {
    void* unk00;
};

extern "C" Cls* Scaleform_Ptr_Scaleform_GFx_InteractiveObject_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        Scaleform_RefCountNTSImpl_Release(self->unk00);
    }
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_InteractiveObject_scalar_deleting_dtor

// @f4 0x1420759d0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ComplexFill {
extern "C" void Scaleform_RefCountImplCore_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_RefCountBase_scalar_deleting_dtor_ComplexFill(unsigned int flag);
};

void *ObjectStub::Scaleform_RefCountBase_scalar_deleting_dtor_ComplexFill(unsigned int flag)
{
    Scaleform_RefCountImplCore_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ComplexFill

// @f4 0x142075a10
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_MovieImpl {
extern "C" void Scaleform_RefCountImplCore_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_RefCountBase_scalar_deleting_dtor_MovieImpl(unsigned int flag);
};

void *ObjectStub::Scaleform_RefCountBase_scalar_deleting_dtor_MovieImpl(unsigned int flag)
{
    Scaleform_RefCountImplCore_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_MovieImpl

// @f4 0x142075a50
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_RefCountCollector {
extern "C" void Scaleform_RefCountImplCore_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_RefCountBase_scalar_deleting_dtor_RefCountCollector(unsigned int flag);
};

void *ObjectStub::Scaleform_RefCountBase_scalar_deleting_dtor_RefCountCollector(unsigned int flag)
{
    Scaleform_RefCountImplCore_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_RefCountCollector

// @f4 0x142075a90
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ASIntervalTimerIntf {
extern "C" void Scaleform_RefCountImplCore_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_RefCountBase_scalar_deleting_dtor_ASIntervalTimerIntf(unsigned int flag);
};

void *ObjectStub::Scaleform_RefCountBase_scalar_deleting_dtor_ASIntervalTimerIntf(unsigned int flag)
{
    Scaleform_RefCountImplCore_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ASIntervalTimerIntf

// @f4 0x142075ad0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ASMovieRootBase {
extern "C" void Scaleform_RefCountImplCore_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_RefCountBase_scalar_deleting_dtor_ASMovieRootBase(unsigned int flag);
};

void *ObjectStub::Scaleform_RefCountBase_scalar_deleting_dtor_ASMovieRootBase(unsigned int flag)
{
    Scaleform_RefCountImplCore_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ASMovieRootBase

// @f4 0x142075b10
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_AmpMovieObjectDesc {
extern "C" void Scaleform_RefCountImplCore_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_RefCountBase_scalar_deleting_dtor_AmpMovieObjectDesc(unsigned int flag);
};

void *ObjectStub::Scaleform_RefCountBase_scalar_deleting_dtor_AmpMovieObjectDesc(unsigned int flag)
{
    Scaleform_RefCountImplCore_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_AmpMovieObjectDesc

// @f4 0x142075b50
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ShapeDataInterface {
extern "C" void Scaleform_RefCountImplCore_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_RefCountBase_scalar_deleting_dtor_ShapeDataInterface(unsigned int flag);
};

void *ObjectStub::Scaleform_RefCountBase_scalar_deleting_dtor_ShapeDataInterface(unsigned int flag)
{
    Scaleform_RefCountImplCore_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ShapeDataInterface

// @f4 0x142075b90
extern "C" void* Scaleform_GFx_AS3_RefCountBaseGC_328_vftable;
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void* Scaleform_GFx_AS3_RefCountBaseGC_328_scalar_deleting_dtor(void* self, uint32_t flags)
{
    *reinterpret_cast<void**>(self) = &Scaleform_GFx_AS3_RefCountBaseGC_328_vftable;
    if (flags & 1) {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vtable = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0xC])(mgr, self);
    }
    return self;
}

// @f4 0x142075bd0
namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_ImageDesc {
extern "C" void Scaleform_RefCountNTSImplCore_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_RefCountBaseNTS_scalar_deleting_dtor_ImageDesc(unsigned int flag);
};

void *ObjectStub::Scaleform_RefCountBaseNTS_scalar_deleting_dtor_ImageDesc(unsigned int flag)
{
    Scaleform_RefCountNTSImplCore_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_ImageDesc

// @f4 0x142075c10
namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_Allocator {
extern "C" void Scaleform_RefCountNTSImplCore_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_RefCountBaseNTS_scalar_deleting_dtor_Allocator(unsigned int flag);
};

void *ObjectStub::Scaleform_RefCountBaseNTS_scalar_deleting_dtor_Allocator(unsigned int flag)
{
    Scaleform_RefCountNTSImplCore_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_Allocator

// @f4 0x142075c50
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_323 {
extern "C" void Scaleform_RefCountImplCore_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_323(unsigned int flag);
};

void *ObjectStub::Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_323(unsigned int flag)
{
    Scaleform_RefCountImplCore_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_323

// @f4 0x142075c90
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_327 {
extern "C" void Scaleform_RefCountImplCore_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_327(unsigned int flag);
};

void *ObjectStub::Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_327(unsigned int flag)
{
    Scaleform_RefCountImplCore_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_327

// @f4 0x142075cd0
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_328 {
extern "C" void Scaleform_RefCountImplCore_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_328(unsigned int flag);
};

void *ObjectStub::Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_328(unsigned int flag)
{
    Scaleform_RefCountImplCore_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_328

// @f4 0x142075d10
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_71 {
extern "C" void Scaleform_RefCountImplCore_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_71(unsigned int flag);
};

void *ObjectStub::Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_71(unsigned int flag)
{
    Scaleform_RefCountImplCore_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_71

// @f4 0x142075d50
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_74 {
extern "C" void Scaleform_RefCountNTSImplCore_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_74(unsigned int flag);
};

void *ObjectStub::Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_74(unsigned int flag)
{
    Scaleform_RefCountNTSImplCore_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_74

// @f4 0x142075d90
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountVImpl {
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

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountVImpl(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountVImpl

// @f4 0x142075dd0
namespace ns_Scaleform_RefCountBaseV_Scaleform_Render_Image_3_scalar_deleting_dtor {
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

void* Scaleform_RefCountBaseV_Scaleform_Render_Image_3_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseV_Scaleform_Render_Image_3_scalar_deleting_dtor

// @f4 0x142075e10
namespace ns_Scaleform_GFx_AS3_RefCountCollector_328_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_RefCountCollector_328_dtor(void*, int);

void* Scaleform_GFx_AS3_RefCountCollector_328_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_RefCountCollector_328_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountCollector_328_scalar_deleting_dtor

// @f4 0x142075e50
namespace ns_Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_Instances_fl_Namespace_AS3_All {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_Instances_fl_Namespace_AS3_All(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        if ((((unsigned __int64)apArg1->m0) & 1) != 0)
        {
            apArg1->m0 = (Object2*)((uint8_t*)apArg1->m0 - 1);
        }
        else
        {
            if ((apArg1->m0->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m0;
                apArg1->m0->m20 = apArg1->m0->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_Instances_fl_Namespace_AS3_All

// @f4 0x142075eb0
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_ASStringNode_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct SPtr_ASStringNode;
struct Object2;

struct SPtr_ASStringNode
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*, int);

// src: PC_PDB_2019 0x142075eb0 (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::ASStringNode> scalar deleting destructor)
void* SPtr_ASStringNode_ScalarDeletingDestructor(SPtr_ASStringNode* self, int flags)
{
    if (self->m0 != 0)
    {
        if ((((unsigned __int64)self->m0) & 1) != 0)
        {
            self->m0 = (Object2*)((uint8_t*)self->m0 - 1);
        }
        else
        {
            void* value2 = self->m0;
            if (--self->m0->m18 == 0)
            {
                Scaleform_GFx_ASStringNode_ReleaseNode(value2, flags);
            }
        }
    }
    if ((flags & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_ASStringNode_scalar_deleting_dtor

// @f4 0x142075f00
namespace ns_Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_InstanceTraits {
struct Object;
struct Catch;

struct Object
{
    Catch* m0; // +0x0
};

struct Catch
{
    uint8_t pad0[0x20];
    int RefCount; // +0x20
};

void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_InstanceTraits(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        if ((((unsigned __int64)apArg1->m0) & 1) != 0)
        {
            apArg1->m0 = (Catch*)((uint8_t*)apArg1->m0 - 1);
        }
        else
        {
            if ((apArg1->m0->RefCount & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m0;
                apArg1->m0->RefCount = apArg1->m0->RefCount - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_InstanceTraits

// @f4 0x142075f60
namespace ns_Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_GASRefCountBase {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_GASRefCountBase(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        if ((((unsigned __int64)apArg1->m0) & 1) != 0)
        {
            apArg1->m0 = (Object2*)((uint8_t*)apArg1->m0 - 1);
        }
        else
        {
            if ((apArg1->m0->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m0;
                apArg1->m0->m20 = apArg1->m0->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_GASRefCountBase

// @f4 0x142075fc0
namespace ns_Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_GlobalObjectScript {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_GlobalObjectScript(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        if ((((unsigned __int64)apArg1->m0) & 1) != 0)
        {
            apArg1->m0 = (Object2*)((uint8_t*)apArg1->m0 - 1);
        }
        else
        {
            if ((apArg1->m0->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m0;
                apArg1->m0->m20 = apArg1->m0->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_GlobalObjectScript

// @f4 0x142076020
namespace ns_Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_Instances_fl_Namespace_AS3_All_2 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_Instances_fl_Namespace_AS3_All_2(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        if ((((unsigned __int64)apArg1->m0) & 1) != 0)
        {
            apArg1->m0 = (Object2*)((uint8_t*)apArg1->m0 - 1);
        }
        else
        {
            if ((apArg1->m0->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m0;
                apArg1->m0->m20 = apArg1->m0->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_Instances_fl_Namespace_AS3_All_2

// @f4 0x142076080
namespace ns_Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_NamespaceSet {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct NamespaceSetSPtr;
struct NamespaceSet;

struct NamespaceSetSPtr
{
    NamespaceSet* pObject; // +0x0
};

struct NamespaceSet
{
    uint8_t pad0[0x20];
    int RefCount; // +0x20
};

void* operator_delete_BGSAIWorldLocation(void*);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

// src: PC_PDB_2019 0x142076080 (Scaleform::GFx::AS3::SPtr<NamespaceSet> scalar deleting destructor)
void* NamespaceSetSPtr_ScalarDeletingDestructor(NamespaceSetSPtr* self, int flags)
{
    if (self->pObject != 0)
    {
        if ((((unsigned __int64)self->pObject) & 1) != 0)
        {
            self->pObject = (NamespaceSet*)((uint8_t*)self->pObject - 1);
        }
        else
        {
            if ((self->pObject->RefCount & 0x3fffff) != 0)
            {
                void* pObject2 = self->pObject;
                self->pObject->RefCount = self->pObject->RefCount - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(pObject2, flags);
            }
        }
    }
    if ((flags & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_NamespaceSet

// @f4 0x1420760e0
namespace ns_Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_ClassTraits {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void* operator_delete_BGSAIWorldLocation(void*);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_ClassTraits(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        if ((((unsigned __int64)apArg1->m0) & 1) != 0)
        {
            apArg1->m0 = (Object2*)((uint8_t*)apArg1->m0 - 1);
        }
        else
        {
            if ((apArg1->m0->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m0;
                apArg1->m0->m20 = apArg1->m0->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_ClassTraits

// @f4 0x142076140
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAbcFile_scalar_deleting_dtor {
// src: reasoned name unknown; kept as the placeholder (SPtr<VMAbcFile>'s scalar deleting destructor).
// Drops the reference (a tagged pointer only loses its tag) and frees the pointer object when asked to.

void FreeDefaultAlignedAllocation(void* p);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    template <int Stat>
    class RefCountBaseGC
    {
    public:
        void Release()
        {
            if ((RefCount & 0x3fffff) == 0)
                return;
            --RefCount;
            ReleaseInternal();
        }

    private:
        void ReleaseInternal() const;

        uint8_t unk00[0x20];
        unsigned RefCount;
    };

    class VMAbcFile : public RefCountBaseGC<328>
    {
    };

    // An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
    class AbcFilePtr
    {
    public:
        ~AbcFilePtr()
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (VMAbcFile*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
        }

        void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAbcFile_scalar_deleting_dtor(unsigned int flags);

        VMAbcFile* pObject;
    };

    void* AbcFilePtr::Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAbcFile_scalar_deleting_dtor(unsigned int flags)
    {
        this->~AbcFilePtr();
        if (flags & 1)
            FreeDefaultAlignedAllocation(this);
        return this;
    }
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAbcFile_scalar_deleting_dtor

// @f4 0x1420761a0
namespace ns_Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_VMAppDomain {
void FreeDefaultAlignedAllocation(void* p);
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00, unk08, unk10, unk18;
public:
    uint32_t RefCount;   // 20
};
class VMAppDomain : public RefCountBaseGC<328> {};
template <class T>
class SPtr {
public:
    static void operator delete(void* p) { FreeDefaultAlignedAllocation(p); }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    void* Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_VMAppDomain(unsigned int flags);   // scalar deleting destructor
    T* pObject;
};
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420761a0 (scalar deleting destructor)
template <>
void* SPtr<VMAppDomain>::Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_VMAppDomain(unsigned int flags) {
    this->~SPtr();
    if (flags & 1)
        SPtr<VMAppDomain>::operator delete(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_VMAppDomain

// @f4 0x142076200
namespace ns_Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_XML {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_XML(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        if ((((unsigned __int64)apArg1->m0) & 1) != 0)
        {
            apArg1->m0 = (Object2*)((uint8_t*)apArg1->m0 - 1);
        }
        else
        {
            if ((apArg1->m0->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m0;
                apArg1->m0->m20 = apArg1->m0->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_XML

// @f4 0x142076260
namespace ns_Scaleform_Render_ShapeDataFloatTempl_scalar_deleting_dtor_Array {
struct Object;
struct MemoryHeap;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x17];
    unsigned char m30; // +0x30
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

void* Scaleform_Render_ShapeDataFloatTempl_scalar_deleting_dtor_Array(Object* apArg1, int apArg2)
{
    Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(&apArg1->m30, apArg2);
    Scaleform_ArrayDataBase_dtor_Render_FillStyleType(&apArg1->m18);
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_scalar_deleting_dtor_Array

// @f4 0x1420762b0
namespace ns_Scaleform_WeakPtr_Scaleform_GFx_DisplayObject_scalar_deleting_dtor {
// void* Scaleform::WeakPtr<Scaleform::GFx::DisplayObject>::`scalar deleting destructor'(unsigned int)
// src: PC_PDB_2019 0x1420762b0
void FreeDefaultAlignedAllocation(void* p); // operator delete

namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

class MemoryHeap
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void Free(void* p) throw();
};

class WeakPtrProxy
{
public:
    int RefCount;
    void Release()
    {
        if (--RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(this);
    }
};

template <class C> class WeakPtr
{
public:
    WeakPtrProxy* pProxy;
    ~WeakPtr()
    {
        if (pProxy)
            pProxy->Release();
    }
};

namespace GFx { class DisplayObject; }

}

void* Scaleform_WeakPtr_Scaleform_GFx_DisplayObject_scalar_deleting_dtor(Scaleform::WeakPtr<Scaleform::GFx::DisplayObject>* p, unsigned int flags)
{
    p->~WeakPtr();
    if (flags & 1)
        FreeDefaultAlignedAllocation(p);
    return p;
}
}   // namespace ns_Scaleform_WeakPtr_Scaleform_GFx_DisplayObject_scalar_deleting_dtor

// @f4 0x142076300
namespace ns_Scaleform_GFx_ASIntervalTimerIntf_scalar_deleting_dtor {
struct ASIntervalTimerIntf;
struct MemoryHeap;

struct ASIntervalTimerIntf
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
extern unsigned char Scaleform_GFx_ASIntervalTimerIntf_vftable[];
void Scaleform_RefCountImplCore_dtor(ASIntervalTimerIntf*, int);

void* Scaleform_GFx_ASIntervalTimerIntf_scalar_deleting_dtor(ASIntervalTimerIntf* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_ASIntervalTimerIntf_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ASIntervalTimerIntf_scalar_deleting_dtor

// @f4 0x142076350
namespace ns_Scaleform_GFx_ASMovieRootBase_scalar_deleting_dtor {
struct Manager;

extern void* Scaleform_GFx_ASMovieRootBase_vftable;
extern Manager* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountImpl_Release(void*);
void Scaleform_RefCountImplCore_dtor(void* object);

struct ASMovieRootBase
{
    void* vftable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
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
    virtual void Free(void* object);
};

ASMovieRootBase* Scaleform_GFx_ASMovieRootBase_scalar_deleting_dtor(ASMovieRootBase* object, int flags)
{
    object->vftable = &Scaleform_GFx_ASMovieRootBase_vftable;

    if (object->unk18 != 0)
        Scaleform_RefCountImpl_Release(object->unk18);

    Scaleform_RefCountImplCore_dtor(object);

    if ((unsigned char)flags & 1)
    {
        MemoryHeap* deleter = (MemoryHeap*)(*&Scaleform_Memory_pGlobalHeap);
        deleter->Free(object);
    }

    return object;
}
}   // namespace ns_Scaleform_GFx_ASMovieRootBase_scalar_deleting_dtor

// @f4 0x1420763b0
namespace ns_Scaleform_GFx_AS3_ASRefCountCollector_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_RefCountCollector_328_dtor(void*, int);

void* Scaleform_GFx_AS3_ASRefCountCollector_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_RefCountCollector_328_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ASRefCountCollector_scalar_deleting_dtor

// @f4 0x1420763f0
namespace ns_Scaleform_GFx_ASString_scalar_deleting_dtor {
void Scaleform_GFx_ASStringNode_ReleaseNode(void* object);
void FreeDefaultAlignedAllocation(void* object);

struct ASStringNode
{
    uint64_t pData;
    uint64_t pManager;
    uint64_t pLower;
    uint32_t RefCount;
};

struct ASString
{
    ASStringNode* inner;
};

ASString* Scaleform_GFx_ASString_scalar_deleting_dtor(ASString* owner, uint32_t flags)
{
    ASStringNode* inner = owner->inner;
    if (--inner->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(inner);
    if (flags & 1)
        FreeDefaultAlignedAllocation(owner);
    return owner;
}
}   // namespace ns_Scaleform_GFx_ASString_scalar_deleting_dtor

// @f4 0x142076430
namespace ns_Scaleform_GFx_AS3_ASVM_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_ASVM_dtor(void*, int);

void* Scaleform_GFx_AS3_ASVM_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_ASVM_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ASVM_scalar_deleting_dtor

// @f4 0x142076470
namespace ns_Scaleform_GFx_AS3_ASVM_AbcFileWithMovieDef_scalar_deleting_dtor {
struct AbcFileWithMovieDef;
struct MemoryHeap;

struct AbcFileWithMovieDef
{
    void* m0; // +0x0
    uint8_t pad8[0x168];
    void* pDefImpl; // +0x170
    void* pAbcData; // +0x178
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
extern unsigned char Scaleform_GFx_AS3_ASVM_AbcFileWithMovieDef_vftable[];
void Scaleform_RefCountImpl_Release(void*, int);
void Scaleform_GFx_Resource_Release(void*);
void Scaleform_GFx_AS3_Abc_File_dtor(void*);

void* Scaleform_GFx_AS3_ASVM_AbcFileWithMovieDef_scalar_deleting_dtor(AbcFileWithMovieDef* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_ASVM_AbcFileWithMovieDef_vftable;
    if (apArg1->pAbcData != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pAbcData, apArg2);
    }
    if (apArg1->pDefImpl != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->pDefImpl);
    }
    Scaleform_GFx_AS3_Abc_File_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ASVM_AbcFileWithMovieDef_scalar_deleting_dtor

// @f4 0x1420764e0
namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionEntry_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_MovieRoot_ActionEntry_dtor(void*, int);

void* Scaleform_GFx_AS3_MovieRoot_ActionEntry_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_MovieRoot_ActionEntry_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionEntry_scalar_deleting_dtor

// @f4 0x142076520
namespace ns_Scaleform_Render_Text_Allocator_scalar_deleting_dtor {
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
void Scaleform_Render_Text_Allocator_dtor(void*, int);

void* Scaleform_Render_Text_Allocator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_Text_Allocator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_Allocator_scalar_deleting_dtor

// @f4 0x142076560
namespace ns_Scaleform_AmpMovieObjectDesc_scalar_deleting_dtor {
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
void Scaleform_AmpMovieObjectDesc_dtor(void*, int);

void* Scaleform_AmpMovieObjectDesc_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_AmpMovieObjectDesc_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_AmpMovieObjectDesc_scalar_deleting_dtor

// @f4 0x1420765a0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Anonimous_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_Anonimous_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Anonimous_scalar_deleting_dtor

// @f4 0x1420765e0
namespace ns_Scaleform_GFx_AS3_AvmBitmap_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_AvmBitmap_dtor(void*, int);

void* Scaleform_GFx_AS3_AvmBitmap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_AvmBitmap_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmBitmap_scalar_deleting_dtor

// @f4 0x142076620
namespace ns_Scaleform_GFx_AS3_AvmButton_scalar_deleting_dtor {
extern void* Scaleform_GFx_AvmDisplayObjBase_vftable[];
extern void* Scaleform_GFx_AS3_AvmInteractiveObj_vftable_AvmDisplayObj[];

extern "C" void Scaleform_GFx_AS3_AvmDisplayObj_dtor(void* self);

struct AvmButton {
    void* vfptr00;               // +0x00
    void* pAS3CollectiblePtr;                 // +0x08
    void* pAS3RawPtr;                 // +0x10
    void* pDispObj;                 // +0x18
    void* pClassName;                 // +0x20
    void* AppDomain;                 // +0x28
    void* unk30;                 // +0x30
    void* vfptr38;               // +0x38
    void* unk40;                 // +0x40
    void* vfptr48;               // +0x48
};

// src: PC_PDB_2019 0x142076620
void* Scaleform_GFx_AS3_AvmButton_scalar_deleting_dtor(AvmButton* self, unsigned int flags)
{
    self->vfptr48 = Scaleform_GFx_AvmDisplayObjBase_vftable;
    self->vfptr00 = Scaleform_GFx_AS3_AvmInteractiveObj_vftable_AvmDisplayObj;
    self->vfptr38 = Scaleform_GFx_AvmDisplayObjBase_vftable;
    Scaleform_GFx_AS3_AvmDisplayObj_dtor(self);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_scalar_deleting_dtor

// @f4 0x142076660
namespace ns_Scaleform_GFx_AvmButtonBase_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_GFx_AvmDisplayObjBase_vftable;

struct AvmButtonBase {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
AvmButtonBase *Scaleform_GFx_AvmButtonBase_scalar_deleting_dtor(AvmButtonBase *object, unsigned char flags)
{
    object->vftable = &Scaleform_GFx_AvmDisplayObjBase_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AvmButtonBase_scalar_deleting_dtor

// @f4 0x142076690
void Scaleform_GFx_AS3_AvmDisplayObj_dtor(void*);

void* Scaleform_GFx_AS3_AvmDisplayObj_scalar_deleting_dtor(void* apArg1)
{
    Scaleform_GFx_AS3_AvmDisplayObj_dtor(apArg1);
    return apArg1;
}

// @f4 0x1420766b0
namespace ns_Scaleform_GFx_AvmDisplayObjBase_scalar_deleting_dtor {
struct AvmDisplayObjBase;

struct AvmDisplayObjBase
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AvmDisplayObjBase_vftable[];
void operator_delete_BGSAIWorldLocation(AvmDisplayObjBase*, unsigned char);

void* Scaleform_GFx_AvmDisplayObjBase_scalar_deleting_dtor(AvmDisplayObjBase* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AvmDisplayObjBase_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AvmDisplayObjBase_scalar_deleting_dtor

// @f4 0x1420766e0
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_scalar_deleting_dtor {
extern void* Scaleform_GFx_AvmDisplayObjBase_vftable[];
extern void* Scaleform_GFx_AS3_AvmInteractiveObj_vftable_AvmDisplayObj[];

extern "C" void Scaleform_GFx_AS3_AvmDisplayObj_dtor(void* self);

// The first base: its vtable, the second vtable at +0x38.
struct Base1 {
    void* vtbl;    // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* vtbl38;  // 38
    void* unk40;
    void init();
};

// The second base, at +0x48 in the complete object.
struct Base2 {
    void* vtbl48;
    void init();
};

struct AvmDisplayObjContainer : Base1, Base2 {
};

void Base1::init() {
    vtbl = Scaleform_GFx_AS3_AvmInteractiveObj_vftable_AvmDisplayObj;
    vtbl38 = Scaleform_GFx_AvmDisplayObjBase_vftable;
}

void Base2::init() {
    vtbl48 = Scaleform_GFx_AvmDisplayObjBase_vftable;
}

// Scalar deleting destructor of AvmObjContainer: resets the vtables, then the base teardown.
void* Scaleform_GFx_AS3_AvmDisplayObjContainer_scalar_deleting_dtor(AvmDisplayObjContainer* self, unsigned int flags)
{
    self->Base2::init();
    self->Base1::init();
    Scaleform_GFx_AS3_AvmDisplayObj_dtor(self);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_scalar_deleting_dtor

// @f4 0x142076720
namespace ns_Scaleform_GFx_AvmDisplayObjContainerBase_scalar_deleting_dtor {
struct AvmDisplayObjContainerBase;

struct AvmDisplayObjContainerBase
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AvmDisplayObjBase_vftable[];
void operator_delete_BGSAIWorldLocation(AvmDisplayObjContainerBase*, unsigned char);

void* Scaleform_GFx_AvmDisplayObjContainerBase_scalar_deleting_dtor(AvmDisplayObjContainerBase* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AvmDisplayObjBase_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AvmDisplayObjContainerBase_scalar_deleting_dtor

// @f4 0x142076750
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_scalar_deleting_dtor {
struct AvmInteractiveObj;

struct AvmInteractiveObj
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    void* m38; // +0x38
};

extern unsigned char Scaleform_GFx_AvmDisplayObjBase_vftable[];
extern unsigned char Scaleform_GFx_AS3_AvmInteractiveObj_vftable_AvmDisplayObj[];
void Scaleform_GFx_AS3_AvmDisplayObj_dtor(AvmInteractiveObj*);

void* Scaleform_GFx_AS3_AvmInteractiveObj_scalar_deleting_dtor(AvmInteractiveObj* apArg1)
{
    apArg1->m0 = Scaleform_GFx_AS3_AvmInteractiveObj_vftable_AvmDisplayObj;
    apArg1->m38 = Scaleform_GFx_AvmDisplayObjBase_vftable;
    Scaleform_GFx_AS3_AvmDisplayObj_dtor(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_scalar_deleting_dtor

// @f4 0x142076780
namespace ns_Scaleform_GFx_AvmInteractiveObjBase_scalar_deleting_dtor {
struct AvmInteractiveObjBase;

struct AvmInteractiveObjBase
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AvmDisplayObjBase_vftable[];
void operator_delete_BGSAIWorldLocation(AvmInteractiveObjBase*, unsigned char);

void* Scaleform_GFx_AvmInteractiveObjBase_scalar_deleting_dtor(AvmInteractiveObjBase* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AvmDisplayObjBase_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AvmInteractiveObjBase_scalar_deleting_dtor

// @f4 0x1420767b0
namespace ns_Scaleform_GFx_AS3_AvmLoader_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_AvmLoader_dtor(void*, int);

void* Scaleform_GFx_AS3_AvmLoader_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_AvmLoader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmLoader_scalar_deleting_dtor

// @f4 0x1420767f0
extern uint8_t Scaleform_GFx_AS3_AvmMovieClip_vftable_AvmDisplayObj[];
extern uint8_t Scaleform_GFx_AS3_AvmMovieClip_vftable_AvmInteractiveObjBase[];
extern uint8_t Scaleform_GFx_AS3_AvmMovieClip_vftable_AvmDisplayObjContainer[];
extern uint8_t Scaleform_GFx_AS3_AvmMovieClip_vftable_AvmSpriteBase[];
extern void Scaleform_GFx_AS3_AvmSprite_dtor(void);

uint64_t * Scaleform_GFx_AS3_AvmMovieClip_scalar_deleting_dtor(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_AvmMovieClip_vftable_AvmDisplayObj);
  argument1[7] = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_AvmMovieClip_vftable_AvmInteractiveObjBase);
  argument1[9] = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_AvmMovieClip_vftable_AvmDisplayObjContainer);
  argument1[10] = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_AvmMovieClip_vftable_AvmSpriteBase);
  Scaleform_GFx_AS3_AvmSprite_dtor();
  return argument1;
}

// @f4 0x142076840
void Scaleform_GFx_AS3_AvmSprite_dtor(void*);

void* Scaleform_GFx_AS3_AvmSprite_scalar_deleting_dtor(void* apArg1)
{
    Scaleform_GFx_AS3_AvmSprite_dtor(apArg1);
    return apArg1;
}

// @f4 0x142076860
namespace ns_Scaleform_GFx_AvmSpriteBase_scalar_deleting_dtor {
struct AvmSpriteBase;

struct AvmSpriteBase
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AvmDisplayObjBase_vftable[];
void operator_delete_BGSAIWorldLocation(AvmSpriteBase*, unsigned char);

void* Scaleform_GFx_AvmSpriteBase_scalar_deleting_dtor(AvmSpriteBase* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AvmDisplayObjBase_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AvmSpriteBase_scalar_deleting_dtor

// @f4 0x142076890
namespace ns_Scaleform_GFx_AS3_AvmStage_scalar_deleting_dtor {
extern void* Scaleform_GFx_AvmDisplayObjBase_vftable[];
extern void* Scaleform_GFx_AS3_AvmInteractiveObj_vftable_AvmDisplayObj[];

extern "C" void Scaleform_GFx_AS3_AvmDisplayObj_dtor(void* self);

// The first base: its vtable, the second vtable at +0x38.
struct Base1 {
    void* vtbl;    // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* vtbl38;  // 38
    void* unk40;
    void init();
};

// The second base, at +0x48 in the complete object.
struct Base2 {
    void* vtbl48;
    void init();
};

struct AvmStage : Base1, Base2 {
};

void Base1::init() {
    vtbl = Scaleform_GFx_AS3_AvmInteractiveObj_vftable_AvmDisplayObj;
    vtbl38 = Scaleform_GFx_AvmDisplayObjBase_vftable;
}

void Base2::init() {
    vtbl48 = Scaleform_GFx_AvmDisplayObjBase_vftable;
}

// Scalar deleting destructor of AvmStage: resets the vtables, then the base teardown.
void* Scaleform_GFx_AS3_AvmStage_scalar_deleting_dtor(AvmStage* self, unsigned int flags)
{
    self->Base2::init();
    self->Base1::init();
    Scaleform_GFx_AS3_AvmDisplayObj_dtor(self);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmStage_scalar_deleting_dtor

// @f4 0x1420768d0
namespace ns_Scaleform_GFx_AS3_AvmStaticText_scalar_deleting_dtor {
struct AvmStaticText;

struct AvmStaticText
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_AvmStaticText_vftable[];
void Scaleform_GFx_AS3_AvmDisplayObj_dtor(AvmStaticText*);

void* Scaleform_GFx_AS3_AvmStaticText_scalar_deleting_dtor(AvmStaticText* apArg1)
{
    apArg1->m0 = Scaleform_GFx_AS3_AvmStaticText_vftable;
    Scaleform_GFx_AS3_AvmDisplayObj_dtor(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmStaticText_scalar_deleting_dtor

// @f4 0x142076900
namespace ns_Scaleform_GFx_AS3_AvmTextField_scalar_deleting_dtor {
extern void* Scaleform_GFx_AvmDisplayObjBase_vftable[];
extern void* Scaleform_GFx_AS3_AvmInteractiveObj_vftable_AvmDisplayObj[];

extern "C" void Scaleform_GFx_AS3_AvmDisplayObj_dtor(void* self);

// The first base: its vtable, the second vtable at +0x38.
struct Base1 {
    void* vtbl;    // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* vtbl38;  // 38
    void* unk40;
    void init();
};

// The second base, at +0x48 in the complete object.
struct Base2 {
    void* vtbl48;
    void init();
};

struct AvmTextField : Base1, Base2 {
};

void Base1::init() {
    vtbl = Scaleform_GFx_AS3_AvmInteractiveObj_vftable_AvmDisplayObj;
    vtbl38 = Scaleform_GFx_AvmDisplayObjBase_vftable;
}

void Base2::init() {
    vtbl48 = Scaleform_GFx_AvmDisplayObjBase_vftable;
}

// Scalar deleting destructor of AvmTextField: resets the vtables, then the base teardown.
void* Scaleform_GFx_AS3_AvmTextField_scalar_deleting_dtor(AvmTextField* self, unsigned int flags)
{
    self->Base2::init();
    self->Base1::init();
    Scaleform_GFx_AS3_AvmDisplayObj_dtor(self);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_scalar_deleting_dtor

// @f4 0x142076940
namespace ns_Scaleform_GFx_AvmTextFieldBase_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AvmDisplayObjBase_vftable[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_AvmTextFieldBase_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AvmDisplayObjBase_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AvmTextFieldBase_scalar_deleting_dtor

// @f4 0x142076970
namespace ns_Scaleform_GFx_AS3_TR_Block_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_TR_Block_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_Block_scalar_deleting_dtor

// @f4 0x1420769a0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_CTraits_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_CTraits_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_CTraits_scalar_deleting_dtor

// @f4 0x1420769e0
namespace ns_Scaleform_GFx_AS3_CallFrame_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_CallFrame_dtor(void*, int);

void* Scaleform_GFx_AS3_CallFrame_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_CallFrame_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_CallFrame_scalar_deleting_dtor

// @f4 0x142076a20
namespace ns_Scaleform_GFx_Button_CharToRec_scalar_deleting_dtor {
struct CharToRec;

struct CharToRec
{
    void* Char; // +0x0
};

void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_RefCountNTSImpl_Release(void*, int);

void* Scaleform_GFx_Button_CharToRec_scalar_deleting_dtor(CharToRec* apArg1, int apArg2)
{
    if (apArg1->Char != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->Char, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_Button_CharToRec_scalar_deleting_dtor

// @f4 0x142076a60
namespace ns_Scaleform_GFx_AS3_Class_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Class_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Class_scalar_deleting_dtor

// @f4 0x142076aa0
namespace ns_Scaleform_GFx_AS3_Abc_ClassInfo_scalar_deleting_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;

uint64_t * Scaleform_GFx_AS3_Abc_ClassInfo_scalar_deleting_dtor(uint64_t *argument1,uint32_t argument2)
{
  ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(argument1[9]));
  ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(argument1[6]));
  ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*argument1));
  if ((argument2 & 1) != 0) {
    ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_ClassInfo_scalar_deleting_dtor

// @f4 0x142076b10
namespace ns_Scaleform_Render_ComplexFill_scalar_deleting_dtor {
struct ComplexFill;
struct RefCountVImpl;
struct MemoryHeap;

struct ComplexFill
{
    uint8_t pad0[0x10];
    RefCountVImpl* pImage; // +0x10
    void* pGradient; // +0x18
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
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
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* Scaleform_Render_ComplexFill_scalar_deleting_dtor(ComplexFill* apArg1, int apArg2)
{
    if (apArg1->pGradient != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pGradient, apArg2);
    }
    if (apArg1->pImage != 0)
    {
        apArg1->pImage->Release();
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ComplexFill_scalar_deleting_dtor

// @f4 0x142076b70
namespace ns_Scaleform_Render_Text_DocView_ImageSubstitutor_Element_scalar_deleting_dtor {
struct Element;

struct Element
{
    uint8_t pad0[0x28];
    void* pImageDesc; // +0x28
};

void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_RefCountNTSImpl_Release(void*, int);

void* Scaleform_Render_Text_DocView_ImageSubstitutor_Element_scalar_deleting_dtor(Element* apArg1, int apArg2)
{
    if (apArg1->pImageDesc != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->pImageDesc, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_DocView_ImageSubstitutor_Element_scalar_deleting_dtor

// @f4 0x142076bb0
void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_Render_ContextImpl_EntryData_dtor(void*, int);

void* Scaleform_Render_ContextImpl_EntryData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_ContextImpl_EntryData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}

// @f4 0x142076be0
namespace ns_Scaleform_GFx_AS3_Abc_File_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_Abc_File_dtor(void*, int);

void* Scaleform_GFx_AS3_Abc_File_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Abc_File_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_File_scalar_deleting_dtor

// @f4 0x142076c20
namespace ns_Scaleform_Render_FillStyleType_scalar_deleting_dtor {
struct FillStyleType;

struct FillStyleType
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* Scaleform_Render_FillStyleType_scalar_deleting_dtor(FillStyleType* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m8, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_FillStyleType_scalar_deleting_dtor

// @f4 0x142076c60
namespace ns_Scaleform_GFx_AS3_FlashUI_scalar_deleting_dtor {
struct FlashUI;

struct FlashUI
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_FlashUI_vftable[];
void operator_delete_BGSAIWorldLocation(FlashUI*, unsigned char);

void* Scaleform_GFx_AS3_FlashUI_scalar_deleting_dtor(FlashUI* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_FlashUI_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_FlashUI_scalar_deleting_dtor

// @f4 0x142076c90
namespace ns_Scaleform_GFx_AS3_FrameCounter_scalar_deleting_dtor {
struct FrameCounter;
struct MemoryHeap;

struct FrameCounter
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0xb8];
    void* pRoot; // +0xd8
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
extern unsigned char Scaleform_GFx_AS3_FrameCounter_vftable_RefCountBaseWeakSupport[];
extern unsigned char Scaleform_GFx_AS3_FrameCounter_vftable_LogBase[];
void Scaleform_RefCountNTSImpl_Release(void*, int);
void Scaleform_GFx_InteractiveObject_dtor(void*);

void* Scaleform_GFx_AS3_FrameCounter_scalar_deleting_dtor(FrameCounter* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_FrameCounter_vftable_RefCountBaseWeakSupport;
    apArg1->m18 = Scaleform_GFx_AS3_FrameCounter_vftable_LogBase;
    if (apArg1->pRoot != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->pRoot, apArg2);
    }
    Scaleform_GFx_InteractiveObject_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_FrameCounter_scalar_deleting_dtor

// @f4 0x142076d00
namespace ns_Scaleform_GFx_AS3_GASRefCountBase_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_GASRefCountBase_dtor(void*, int);

void* Scaleform_GFx_AS3_GASRefCountBase_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_GASRefCountBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_GASRefCountBase_scalar_deleting_dtor

// @f4 0x142076d40
namespace ns_Scaleform_GFx_KeyboardState_IListener_scalar_deleting_dtor {
struct IListener;

struct IListener
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_KeyboardState_IListener_vftable[];
void operator_delete_BGSAIWorldLocation(IListener*, unsigned char);

void* Scaleform_GFx_KeyboardState_IListener_scalar_deleting_dtor(IListener* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_KeyboardState_IListener_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_KeyboardState_IListener_scalar_deleting_dtor

// @f4 0x142076d70
namespace ns_Scaleform_Render_Image_scalar_deleting_dtor {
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
void Scaleform_Render_Image_dtor(void*, int);

void* Scaleform_Render_Image_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_Image_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Image_scalar_deleting_dtor

// @f4 0x142076db0
namespace ns_Scaleform_Render_ImageBase_scalar_deleting_dtor {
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

void* Scaleform_Render_ImageBase_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ImageBase_scalar_deleting_dtor

// @f4 0x142076df0
namespace ns_Scaleform_GFx_ImageResource_ImageDelegate_scalar_deleting_dtor {
struct ImageDelegate;
struct RefCountVImpl;
struct MemoryHeap;

struct ImageDelegate
{
    uint8_t pad0[0x28];
    RefCountVImpl* pImage; // +0x28
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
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
void Scaleform_Render_Image_dtor(void*);

void* Scaleform_GFx_ImageResource_ImageDelegate_scalar_deleting_dtor(ImageDelegate* apArg1, int apArg2)
{
    if (apArg1->pImage != 0)
    {
        apArg1->pImage->Release(apArg2);
    }
    Scaleform_Render_Image_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ImageResource_ImageDelegate_scalar_deleting_dtor

// @f4 0x142076e40
namespace ns_Scaleform_Render_ImageDelegate_scalar_deleting_dtor {
struct ImageDelegate;
struct RefCountVImpl;
struct MemoryHeap;

struct ImageDelegate
{
    uint8_t pad0[0x28];
    RefCountVImpl* m28; // +0x28
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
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
void Scaleform_Render_Image_dtor(void*);

void* Scaleform_Render_ImageDelegate_scalar_deleting_dtor(ImageDelegate* apArg1, int apArg2)
{
    if (apArg1->m28 != 0)
    {
        apArg1->m28->Release(apArg2);
    }
    Scaleform_Render_Image_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ImageDelegate_scalar_deleting_dtor

// @f4 0x142076e90
namespace ns_Scaleform_Render_Text_ImageDesc_scalar_deleting_dtor {
struct ImageDesc;
struct RefCountVImpl;
struct MemoryHeap;

struct ImageDesc
{
    uint8_t pad0[0x10];
    RefCountVImpl* pImage; // +0x10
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
void Scaleform_RefCountNTSImplCore_dtor(void*);

void* Scaleform_Render_Text_ImageDesc_scalar_deleting_dtor(ImageDesc* apArg1, int apArg2)
{
    if (apArg1->pImage != 0)
    {
        apArg1->pImage->vf2(apArg2);
    }
    Scaleform_RefCountNTSImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_ImageDesc_scalar_deleting_dtor

// @f4 0x142076ee0
namespace ns_Scaleform_GFx_ImageResource_scalar_deleting_dtor {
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
void Scaleform_GFx_ImageResource_dtor(void*, int);

void* Scaleform_GFx_ImageResource_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_ImageResource_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ImageResource_scalar_deleting_dtor

// @f4 0x142076f20
namespace ns_Scaleform_String_InitStruct_scalar_deleting_dtor {
struct InitStruct;

struct InitStruct
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_String_InitStruct_vftable[];
void operator_delete_BGSAIWorldLocation(InitStruct*, unsigned char);

void* Scaleform_String_InitStruct_scalar_deleting_dtor(InitStruct* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_String_InitStruct_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_String_InitStruct_scalar_deleting_dtor

// @f4 0x142076f50
namespace ns_Scaleform_GFx_AS3_Instance_scalar_deleting_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t Scaleform_GFx_AS3_Instance_vftable[];
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_GFx_AS3_Object_dtor(uint64_t);
extern void Scaleform_GFx_AS3_Traits_DestructTail(uint64_t, uint64_t);

uint64_t * Scaleform_GFx_AS3_Instance_scalar_deleting_dtor(uint64_t *argument1,uint32_t argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Instance_vftable);
  Scaleform_GFx_AS3_Traits_DestructTail((uint64_t)(argument1[5] & 0xfffffffffffffffe), (uint64_t)(argument1));
  Scaleform_GFx_AS3_Object_dtor((uint64_t)(argument1));
  if ((argument2 & 1) != 0) {
    ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instance_scalar_deleting_dtor

// @f4 0x142076fb0
namespace ns_Scaleform_GFx_AS3_IntervalTimer_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_IntervalTimer_dtor(void*, int);

void* Scaleform_GFx_AS3_IntervalTimer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_IntervalTimer_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_IntervalTimer_scalar_deleting_dtor

// @f4 0x142076ff0
namespace ns_Scaleform_GFx_MovieImpl_LevelInfo_scalar_deleting_dtor {
struct LevelInfo;

struct LevelInfo
{
    uint8_t pad0[0x8];
    void* pSprite; // +0x8
};

void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_RefCountNTSImpl_Release(void*, int);

void* Scaleform_GFx_MovieImpl_LevelInfo_scalar_deleting_dtor(LevelInfo* apArg1, int apArg2)
{
    if (apArg1->pSprite != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->pSprite, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_LevelInfo_scalar_deleting_dtor

// @f4 0x142077030
namespace ns_Scaleform_GFx_AS3_RefCountCollector_ListRootNode_scalar_deleting_dtor {
struct Object;
struct MemoryHeap;

struct Object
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
extern unsigned char Scaleform_GFx_AS3_RefCountBaseGC_328_vftable[];

void* Scaleform_GFx_AS3_RefCountCollector_ListRootNode_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_RefCountBaseGC_328_vftable;
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountCollector_ListRootNode_scalar_deleting_dtor

// @f4 0x142077070
namespace ns_Scaleform_GFx_AS3_LoadQueueEntry_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_LoadQueueEntry_dtor(void*, int);

void* Scaleform_GFx_AS3_LoadQueueEntry_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_LoadQueueEntry_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_LoadQueueEntry_scalar_deleting_dtor

// @f4 0x1420770b0
namespace ns_Scaleform_GFx_LoadQueueEntry_scalar_deleting_dtor {
struct LocalManager;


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
    virtual void Free(void* object);
};

struct LoadQueueEntry
{
    void* vtable;
    uint64_t pNext;
    uint64_t unk10;
    RefCountedBlock* URL;
};

extern MemoryHeap Scaleform_GFx_LoadQueueEntry_vftable;
extern LocalManager* Scaleform_Memory_pGlobalHeap;

LoadQueueEntry* Scaleform_GFx_LoadQueueEntry_scalar_deleting_dtor(LoadQueueEntry* object, int flags)
{
    uintptr_t blockAddr = (uintptr_t)object->URL & ~(uintptr_t)3;
    object->vtable = &Scaleform_GFx_LoadQueueEntry_vftable;

    long* refCount = (long*)(blockAddr + 8);
    if (_InterlockedDecrement(refCount) == 0)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Free((void*)blockAddr);

    if (flags & 1)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Free(object);

    return object;
}
}   // namespace ns_Scaleform_GFx_LoadQueueEntry_scalar_deleting_dtor

// @f4 0x142077110
namespace ns_Scaleform_GFx_AS3_LoadQueueEntryMT_LoadMovie_scalar_deleting_dtor {
struct LocalManager;

extern void* Scaleform_GFx_AS3_LoadQueueEntryMT_LoadMovie_vftable;
extern LocalManager* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_RefCountImpl_Release(void* object);
extern "C" void Scaleform_GFx_LoadQueueEntryMT_dtor(void* object);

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

struct OwnedObject
{
    void* vftable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* owner;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

OwnedObject* Scaleform_GFx_AS3_LoadQueueEntryMT_LoadMovie_scalar_deleting_dtor(OwnedObject* object, uint32_t flags)
{
    object->vftable = &Scaleform_GFx_AS3_LoadQueueEntryMT_LoadMovie_vftable;

    void* owner = object->owner;
    if (owner != 0)
        Scaleform_RefCountImpl_Release(owner);

    Scaleform_GFx_LoadQueueEntryMT_dtor(object);

    if (flags & 1)
    {
        MemoryHeap* manager = (MemoryHeap*)Scaleform_Memory_pGlobalHeap;
        manager->unk60(object);
    }

    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_LoadQueueEntryMT_LoadMovie_scalar_deleting_dtor

// @f4 0x142077170
namespace ns_Scaleform_GFx_AS3_Abc_MetadataInfo_scalar_deleting_dtor {
struct MemoryHeap;
struct MetadataInfo;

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

struct MetadataInfo
{
    uint8_t pad0[0x10];
    void* Items_Data_Data; // +0x10
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void* Scaleform_GFx_AS3_Abc_MetadataInfo_scalar_deleting_dtor(MetadataInfo* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->Free(apArg1->Items_Data_Data);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_MetadataInfo_scalar_deleting_dtor

// @f4 0x1420771c0
namespace ns_Scaleform_GFx_AS3_MethodInfo_scalar_deleting_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void operator_delete_BGSAIWorldLocation(uint64_t);

int64_t Scaleform_GFx_AS3_MethodInfo_scalar_deleting_dtor(int64_t argument1,uint32_t argument2)
{
  ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*(uint64_t *)(argument1 + 0x20)));
  ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*(uint64_t *)(argument1 + 8)));
  if ((argument2 & 1) != 0) {
    operator_delete_BGSAIWorldLocation((uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_MethodInfo_scalar_deleting_dtor

// @f4 0x142077210
namespace ns_Scaleform_GFx_AS3_Abc_MethodInfo_scalar_deleting_dtor {
struct MemoryHeap;
struct MethodInfo;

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

struct MethodInfo
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x10];
    void* m28; // +0x28
    uint8_t pad30[0x10];
    void* m40; // +0x40
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void* Scaleform_GFx_AS3_Abc_MethodInfo_scalar_deleting_dtor(MethodInfo* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m40);
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m28);
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m10);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_MethodInfo_scalar_deleting_dtor

// @f4 0x142077280
namespace ns_Scaleform_GFx_AS3_MovieDefRootNode_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_MovieDefRootNode_dtor(void*, int);

void* Scaleform_GFx_AS3_MovieDefRootNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_MovieDefRootNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieDefRootNode_scalar_deleting_dtor

// @f4 0x1420772c0
namespace ns_Scaleform_GFx_MovieDefRootNode_scalar_deleting_dtor {
struct MovieDefRootNode;
struct MemoryHeap;

struct MovieDefRootNode
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    void* pFontManager; // +0x38
};

struct MemoryHeap
{
    virtual void CreateArena();
    virtual void vf1();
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
extern unsigned char Scaleform_GFx_MovieDefRootNode_vftable[];
void Scaleform_RefCountImpl_Release(void*, int);

void* Scaleform_GFx_MovieDefRootNode_scalar_deleting_dtor(MovieDefRootNode* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_MovieDefRootNode_vftable;
    if (apArg1->pFontManager != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pFontManager, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieDefRootNode_scalar_deleting_dtor

// @f4 0x142077310
namespace ns_Scaleform_GFx_AS3_MovieRoot_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_MovieRoot_dtor(void*, int);

void* Scaleform_GFx_AS3_MovieRoot_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_MovieRoot_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_scalar_deleting_dtor

// @f4 0x142077350
void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_GFx_AS3_Multiname_dtor(void*, int);

void* Scaleform_GFx_AS3_Multiname_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Multiname_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}

// @f4 0x142077380
namespace ns_Scaleform_GFx_AS3_NamespaceSet_scalar_deleting_dtor {
struct NamespaceSet;
struct MemoryHeap;

struct NamespaceSet
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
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
void Scaleform_ArrayDataBase_dtor_Namespace(void*, int);
void Scaleform_GFx_AS3_GASRefCountBase_dtor(void*);

void* Scaleform_GFx_AS3_NamespaceSet_scalar_deleting_dtor(NamespaceSet* apArg1, int apArg2)
{
    Scaleform_ArrayDataBase_dtor_Namespace(&apArg1->m28, apArg2);
    Scaleform_GFx_AS3_GASRefCountBase_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_NamespaceSet_scalar_deleting_dtor

// @f4 0x142077420
namespace ns_Scaleform_Render_TreeShape_NodeData_scalar_deleting_dtor {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_TreeShape_NodeData_vftable[];
extern void operator_delete_BGSAIWorldLocation(uint64_t);
extern void Scaleform_Render_ContextImpl_EntryData_dtor(uint64_t);
extern void Scaleform_Render_StateData_destroyBag_NotEmpty(uint64_t);

uint64_t * Scaleform_Render_TreeShape_NodeData_scalar_deleting_dtor(uint64_t *argument1,uint32_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_TreeShape_NodeData_vftable);
  value1 = argument1[0x12];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10)))((uint64_t)(value1 + 0x10));
  }
  if (argument1[8] != 0) {
    Scaleform_Render_StateData_destroyBag_NotEmpty((uint64_t)(argument1 + 8));
  }
  Scaleform_Render_ContextImpl_EntryData_dtor((uint64_t)(argument1));
  if ((argument2 & 1) != 0) {
    operator_delete_BGSAIWorldLocation((uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace ns_Scaleform_Render_TreeShape_NodeData_scalar_deleting_dtor

// @f4 0x142077490
namespace ns_Scaleform_GFx_AS3_Object_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_Object_dtor(void*, int);

void* Scaleform_GFx_AS3_Object_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Object_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Object_scalar_deleting_dtor

// @f4 0x1420774d0
namespace ns_Scaleform_GFx_Value_ObjectInterface_scalar_deleting_dtor {
struct ObjectInterface;
struct MemoryHeap;

struct ObjectInterface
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
extern unsigned char Scaleform_GFx_Value_ObjectInterface_vftable[];

void* Scaleform_GFx_Value_ObjectInterface_scalar_deleting_dtor(ObjectInterface* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_Value_ObjectInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_scalar_deleting_dtor

// @f4 0x142077510
namespace ns_Scaleform_GFx_AS3_SlotContainerType_Pair_scalar_deleting_dtor {
struct Pair;
struct Object2;

struct Pair
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_GFx_AS3_SlotInfo_dtor(void*, int);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void* Scaleform_GFx_AS3_SlotContainerType_Pair_scalar_deleting_dtor(Pair* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_SlotInfo_dtor(&apArg1->m10, apArg2);
    if (apArg1->m0 != 0)
    {
        void* value2 = apArg1->m0;
        if (--apArg1->m0->m18 == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(value2);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SlotContainerType_Pair_scalar_deleting_dtor

// @f4 0x142077560
namespace ns_Scaleform_GFx_AS3_Slots_Pair_scalar_deleting_dtor {
// void* Scaleform::GFx::AS3::Slots::Pair::`scalar deleting destructor'(unsigned int)
// src: PC_PDB_2019 0x142077560
void FreeDefaultAlignedAllocation(void* p); // operator delete

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    char pad[0x18];
    int RefCount;
};

namespace AS3 {

class SlotInfo
{
public:
    ~SlotInfo() throw();
    char pad[0x20];
};

namespace Slots {

// The key: a string node pointer released when the pair is destroyed.
struct Key
{
    ASStringNode* pNode;
    void* pad;
    ~Key()
    {
        if (pNode)
            pNode->Release();
    }
};

struct Pair
{
    Key First;
    SlotInfo Second;
};

}}}}

void* Scaleform_GFx_AS3_Slots_Pair_scalar_deleting_dtor(Scaleform::GFx::AS3::Slots::Pair* p, unsigned int flags)
{
    p->~Pair();
    if (flags & 1)
        FreeDefaultAlignedAllocation(p);
    return p;
}
}   // namespace ns_Scaleform_GFx_AS3_Slots_Pair_scalar_deleting_dtor

// @f4 0x1420775b0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Prototype_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_Prototype_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Prototype_scalar_deleting_dtor

// @f4 0x1420775f0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_RTraits_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_InstanceTraits_RTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_RTraits_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_RTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_RTraits_scalar_deleting_dtor

// @f4 0x142077630
void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountNTSImpl_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}

// @f4 0x142077660
void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountNTSImplCore_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}

// @f4 0x142077690
void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountVImpl_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}

// @f4 0x1420776c0
namespace ns_Scaleform_GFx_Resource_scalar_deleting_dtor {
struct Resource;
struct MemoryHeap;

struct Resource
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
extern unsigned char Scaleform_GFx_Resource_vftable[];

void* Scaleform_GFx_Resource_scalar_deleting_dtor(Resource* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_Resource_vftable;
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_Resource_scalar_deleting_dtor

// @f4 0x142077700
namespace ns_Scaleform_GFx_AS3_STPtr_scalar_deleting_dtor {
namespace Scaleform { namespace GFx { namespace AS3 {

template <unsigned N> class RefCountBaseGC
{
    void ReleaseInternal() const;
public:
    void Release()
    {
        if (RefCount & 0x3FFFFF) {
            --RefCount;
            ReleaseInternal();
        }
    }
    char pad00[0x20];
    uint32_t RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328> {};

class STPtr
{
public:
    ~STPtr()
    {
        GASRefCountBase* p = pObject;
        if (p) {
            uintptr_t v = (uintptr_t)p & ~(uintptr_t)6;
            if (v & 1)
                pObject = (GASRefCountBase*)(v + ((uintptr_t)((uint32_t)(uintptr_t)pObject & 6) - 1));
            else
                ((GASRefCountBase*)v)->Release();
        }
    }
    static void operator delete(void* p) { ::operator delete(p); }
    void* Scaleform_GFx_AS3_STPtr_scalar_deleting_dtor(uint32_t flags);
    GASRefCountBase* pObject;
};

// src: PC_PDB_2019 0x142077700
void* STPtr::Scaleform_GFx_AS3_STPtr_scalar_deleting_dtor(uint32_t flags)
{
    this->STPtr::~STPtr();
    if (flags & 1)
        operator delete(this);
    return this;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_STPtr_scalar_deleting_dtor

// @f4 0x142077760
namespace ns_Scaleform_GFx_AS3_Abc_ScriptInfo_scalar_deleting_dtor {
struct MemoryHeap;
struct ScriptInfo;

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

struct ScriptInfo
{
    void* obj_traits_Data_Data; // +0x0
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void* Scaleform_GFx_AS3_Abc_ScriptInfo_scalar_deleting_dtor(ScriptInfo* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->obj_traits_Data_Data);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_ScriptInfo_scalar_deleting_dtor

// @f4 0x1420777b0
namespace ns_Scaleform_Render_ShapeDataFloat_scalar_deleting_dtor {
struct LocalManager;

struct MemoryHeap {
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Free(void* ptr);
};

extern LocalManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(void* p);
void Scaleform_ArrayDataBase_dtor_Render_FillStyleType(void* p);
void Scaleform_RefCountImplCore_dtor(void* p);

struct ShapeDataFloat {
    char unk00[0x18];
    char sub18[0x18];
    char sub30[0x38];
    void* Container_Data_Data;
};

ShapeDataFloat* Scaleform_Render_ShapeDataFloat_scalar_deleting_dtor(ShapeDataFloat* object, int flags)
{
    void* ptr = object->Container_Data_Data;
    if (ptr != 0)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Free(ptr);

    Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(&object->sub30);
    Scaleform_ArrayDataBase_dtor_Render_FillStyleType(&object->sub18);
    Scaleform_RefCountImplCore_dtor(object);

    if (flags & 1)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Free(object);

    return object;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloat_scalar_deleting_dtor

// @f4 0x142077820
namespace ns_Scaleform_Render_ShapeDataInterface_scalar_deleting_dtor {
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

void* Scaleform_Render_ShapeDataInterface_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ShapeDataInterface_scalar_deleting_dtor

// @f4 0x142077860
namespace ns_Scaleform_GFx_AS3_ShapeObject_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_ShapeObject_dtor(void*, int);

void* Scaleform_GFx_AS3_ShapeObject_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_ShapeObject_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ShapeObject_scalar_deleting_dtor

// @f4 0x1420778a0
namespace ns_Scaleform_GFx_AS3_Stage_scalar_deleting_dtor {
struct Stage;
struct ASStringNode;
struct MemoryHeap;

struct Stage
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0xf0];
    void* pRoot; // +0x110
    void* FrameCounterObj; // +0x118
    ASStringNode* CurrentStageOrientation; // +0x120
};

struct ASStringNode
{
    uint8_t pad0[0x18];
    int m18; // +0x18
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
extern unsigned char Scaleform_GFx_AS3_Stage_vftable_RefCountBaseWeakSupport[];
extern unsigned char Scaleform_GFx_AS3_Stage_vftable_LogBase[];
void Scaleform_RefCountNTSImpl_Release(void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*, int);
void Scaleform_GFx_DisplayObjContainer_dtor(void*);

void* Scaleform_GFx_AS3_Stage_scalar_deleting_dtor(Stage* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Stage_vftable_RefCountBaseWeakSupport;
    apArg1->m18 = Scaleform_GFx_AS3_Stage_vftable_LogBase;
    void* value = apArg1->CurrentStageOrientation;
    if (--apArg1->CurrentStageOrientation->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value, apArg2);
    }
    if (apArg1->FrameCounterObj != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->FrameCounterObj);
    }
    if (apArg1->pRoot != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->pRoot);
    }
    Scaleform_GFx_DisplayObjContainer_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Stage_scalar_deleting_dtor

// @f4 0x142077930
namespace ns_Scaleform_GFx_AS3_TR_State_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_TR_State_dtor(void*, int);

void* Scaleform_GFx_AS3_TR_State_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_TR_State_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_scalar_deleting_dtor

// @f4 0x142077970
namespace ns_Scaleform_GFx_MovieImpl_StickyVarNode_scalar_deleting_dtor {
struct LocalManager;

extern uint8_t Scaleform_GFx_MovieImpl_StickyVarNode_vftable;
extern LocalManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_ASStringNode_ReleaseNode(void* object);

struct RefCounted
{
    char pad00[0x18];
    long refCount;
};

struct StickyVarNode
{
    void* vtable;
    RefCounted* ref;
};

struct MemoryHeap
{
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* object);
};

StickyVarNode* Scaleform_GFx_MovieImpl_StickyVarNode_scalar_deleting_dtor(StickyVarNode* object, int flags)
{
    object->vtable = &Scaleform_GFx_MovieImpl_StickyVarNode_vftable;

    RefCounted* ref = object->ref;
    if (--ref->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(ref);

    if (flags & 1)
    {
        MemoryHeap* deleter = (MemoryHeap*)Scaleform_Memory_pGlobalHeap;
        deleter->unk60(object);
    }

    return object;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_StickyVarNode_scalar_deleting_dtor

// @f4 0x1420779c0
namespace ns_Scaleform_GFx_AS3_MovieRoot_StickyVarNode_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_MovieRoot_StickyVarNode_dtor(void*, int);

void* Scaleform_GFx_AS3_MovieRoot_StickyVarNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_MovieRoot_StickyVarNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_StickyVarNode_scalar_deleting_dtor

// @f4 0x142077a00
namespace ns_Scaleform_String_scalar_deleting_dtor {
// src: reasoned
struct MemoryHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
struct String {
    uint64_t HeapTypeBits;
};
String* Scaleform_String_scalar_deleting_dtor(String* self, unsigned int flags)
{
    DataDesc* d = (DataDesc*)(self->HeapTypeBits & ~(uint64_t)3);
    if (_InterlockedDecrement(reinterpret_cast<long*>(&d->RefCount)) == 0)
        Scaleform_Memory_pGlobalHeap->Free(d);
    if (flags & 1)
        operator delete(self);
    return self;
}
}   // namespace ns_Scaleform_String_scalar_deleting_dtor

// @f4 0x142077a50
namespace ns_Scaleform_Render_StrokeStyleType_scalar_deleting_dtor {
struct StrokeStyleType;

struct StrokeStyleType
{
    uint8_t pad0[0x18];
    void* pFill; // +0x18
    void* pDashes; // +0x20
};

void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Render_StrokeStyleType_scalar_deleting_dtor(StrokeStyleType* apArg1, int apArg2)
{
    if (apArg1->pDashes != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pDashes);
    }
    if (apArg1->pFill != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pFill);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_StrokeStyleType_scalar_deleting_dtor

// @f4 0x142077aa0
namespace ns_Scaleform_GFx_AS3_MovieRoot_UnloadMovie_TextFormatVisitor_scalar_deleting_dtor {
struct TextFormatVisitor;

struct TextFormatVisitor
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_Text_Allocator_TextFormatVisitor_vftable[];
void operator_delete_BGSAIWorldLocation(TextFormatVisitor*, unsigned char);

void* Scaleform_GFx_AS3_MovieRoot_UnloadMovie_TextFormatVisitor_scalar_deleting_dtor(TextFormatVisitor* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_Render_Text_Allocator_TextFormatVisitor_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_UnloadMovie_TextFormatVisitor_scalar_deleting_dtor

// @f4 0x142077ad0
namespace ns_Scaleform_Render_Text_Allocator_TextFormatVisitor_scalar_deleting_dtor {
struct TextFormatVisitor;

struct TextFormatVisitor
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_Text_Allocator_TextFormatVisitor_vftable[];
void operator_delete_BGSAIWorldLocation(TextFormatVisitor*, unsigned char);

void* Scaleform_Render_Text_Allocator_TextFormatVisitor_scalar_deleting_dtor(TextFormatVisitor* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_Render_Text_Allocator_TextFormatVisitor_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_Allocator_TextFormatVisitor_scalar_deleting_dtor

// @f4 0x142077b00
void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_GFx_AS3_Tracer_dtor(void*, int);

void* Scaleform_GFx_AS3_Tracer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Tracer_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}

// @f4 0x142077b30
namespace ns_Scaleform_GFx_AS3_Abc_TraitInfo_scalar_deleting_dtor {
struct MemoryHeap;
struct TraitInfo;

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

struct TraitInfo
{
    uint8_t pad0[0x18];
    void* meta_info_info_Data_Data; // +0x18
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void* Scaleform_GFx_AS3_Abc_TraitInfo_scalar_deleting_dtor(TraitInfo* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->meta_info_info_Data_Data);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_TraitInfo_scalar_deleting_dtor

// @f4 0x142077b80
namespace ns_Scaleform_GFx_AS3_Traits_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_Traits_dtor(void*, int);

void* Scaleform_GFx_AS3_Traits_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Traits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_scalar_deleting_dtor

// @f4 0x142077bc0
namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

// src: PC_PDB_2019 0x142077bc0
Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_scalar_deleting_dtor

// @f4 0x142077c30
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Traits_scalar_deleting_dtor {
struct Traits;
struct Object2;
struct MemoryHeap;

struct Traits
{
    void* m0; // +0x0
    uint8_t pad8[0xc0];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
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
extern unsigned char Scaleform_GFx_AS3_InstanceTraits_Traits_vftable[];
void Scaleform_GFx_AS3_Traits_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_Traits_scalar_deleting_dtor(Traits* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_Traits_vftable;
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Traits_scalar_deleting_dtor

// @f4 0x142077cb0
namespace ns_Scaleform_GFx_AS3_Classes_UDBase_scalar_deleting_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t Scaleform_GFx_AS3_Classes_UDBase_vftable[];
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_GFx_AS3_Class_dtor(uint64_t);
extern void Scaleform_GFx_AS3_Traits_DestructTail(uint64_t, uint64_t);

uint64_t * Scaleform_GFx_AS3_Classes_UDBase_scalar_deleting_dtor(uint64_t *argument1,uint32_t argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_UDBase_vftable);
  Scaleform_GFx_AS3_Traits_DestructTail((uint64_t)(argument1[5] & 0xfffffffffffffffe), (uint64_t)(argument1));
  Scaleform_GFx_AS3_Class_dtor((uint64_t)(argument1));
  if ((argument2 & 1) != 0) {
    ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_UDBase_scalar_deleting_dtor

// @f4 0x142077d10
namespace ns_Scaleform_GFx_AS3_Object_UserDataHolder_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Object_UserDataHolder_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Object_UserDataHolder_scalar_deleting_dtor

// @f4 0x142077d40
namespace ns_Scaleform_GFx_AS3_UserDefinedFunction_scalar_deleting_dtor {
struct UserDefinedFunction;
struct MemoryHeap;

struct UserDefinedFunction
{
    uint8_t pad0[0x48];
    void* pContext; // +0x48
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
void Scaleform_RefCountImpl_Release(void*, int);
void Scaleform_GFx_AS3_Instances_FunctionBase_dtor(void*);

void* Scaleform_GFx_AS3_UserDefinedFunction_scalar_deleting_dtor(UserDefinedFunction* apArg1, int apArg2)
{
    if (apArg1->pContext != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pContext, apArg2);
    }
    Scaleform_GFx_AS3_Instances_FunctionBase_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_UserDefinedFunction_scalar_deleting_dtor

// @f4 0x142077d90
namespace ns_Scaleform_GFx_AS3_VM_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_VM_dtor(void*, int);

void* Scaleform_GFx_AS3_VM_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_VM_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_scalar_deleting_dtor

// @f4 0x142077dd0
namespace ns_Scaleform_GFx_AS3_VMAbcFile_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_VMAbcFile_dtor(void*, int);

void* Scaleform_GFx_AS3_VMAbcFile_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_VMAbcFile_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VMAbcFile_scalar_deleting_dtor

// @f4 0x142077e10
namespace ns_Scaleform_GFx_AS3_VMAppDomain_scalar_deleting_dtor {
struct LocalManager;

extern void* Scaleform_GFx_AS3_VMAppDomain_vftable;
extern LocalManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_VMAppDomain(void* p);
void Scaleform_HashSetBase_Clear_ClassTraits(void* p);
void Scaleform_HashSetBase_dtor_ClassTraits(void* p);
void Scaleform_GFx_AS3_GASRefCountBase_dtor(void* p);

struct VMAppDomain
{
    void* vtable;
    char unk08[0x28];
    char unk30[0x10];
    char unk40[0x08];
};

VMAppDomain* Scaleform_GFx_AS3_VMAppDomain_scalar_deleting_dtor(VMAppDomain* object, int flags)
{
    object->vtable = &Scaleform_GFx_AS3_VMAppDomain_vftable;
    Scaleform_ArrayDataBase_dtor_VMAppDomain(&object->unk40);
    Scaleform_HashSetBase_Clear_ClassTraits(&object->unk30);
    Scaleform_HashSetBase_dtor_ClassTraits(&object->unk30);
    Scaleform_GFx_AS3_GASRefCountBase_dtor(object);
    if (flags & 1)
    {
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtable = *reinterpret_cast<void***>(manager);
        reinterpret_cast<void (*)(void*, VMAppDomain*)>(vtable[0x60 / 8])(manager, object);
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_VMAppDomain_scalar_deleting_dtor

// @f4 0x142077e80
namespace ns_Scaleform_GFx_AS3_VMFile_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_VMFile_dtor(void*, int);

void* Scaleform_GFx_AS3_VMFile_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_VMFile_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VMFile_scalar_deleting_dtor

// @f4 0x142077ec0
namespace ns_Scaleform_GFx_AS3_VTable_scalar_deleting_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(uint64_t, uint64_t);

int64_t Scaleform_GFx_AS3_VTable_scalar_deleting_dtor(int64_t argument1,uint32_t argument2)
{
  Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray((uint64_t)(*(uint64_t *)(argument1 + 8)), (uint64_t)(*(uint64_t *)(argument1 + 0x10)));
  ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*(uint64_t *)(argument1 + 8)));
  if ((argument2 & 1) != 0) {
    ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_VTable_scalar_deleting_dtor

// @f4 0x142077f10
namespace ns_Scaleform_GFx_AS3_Value_scalar_deleting_dtor {
struct Value;
struct Object2;
struct MemoryHeap;

struct Value
{
    uint32_t m0; // +0x0
    uint8_t pad4[0x4];
    Object2* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf10();
    virtual void vf9();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_Value_scalar_deleting_dtor(Value* apArg1, int apArg2)
{
    if (((int)(apArg1->m0 & 0x1f)) > 9)
    {
        if ((((uint8_t)((&apArg1->m0)[0] >> 9) & 1)) != 0)
        {
            void* __restrict value3;
            value3 = apArg1->m8;
            if (--apArg1->m8->m0 == 0)
            {
                Scaleform_Memory_pGlobalHeap->vf12(value3);
            }
            apArg1->m8 = 0;
            apArg1->m0 &= -0x220;
            (&apArg1->m10)[0] = 0;
            apArg1->m18 = 0;
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(apArg1, apArg2);
        }
    }
    if ((1 & apArg2) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_scalar_deleting_dtor

// @f4 0x142077f90
namespace ns_Scaleform_GFx_Value_scalar_deleting_dtor {
extern "C" void Scaleform_GFx_Value_ReleaseManagedValue(void* object);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Value
{
    void* pObjectInterface;
    uint32_t Type;
    uint32_t pad14;
    uint64_t mValue;
    uint64_t DataAux;
};

// src: PC_PDB_2019 0x142077f90
void* Scaleform_GFx_Value_scalar_deleting_dtor(Value* object, unsigned int flags)
{
    uint32_t type = object->Type;
    uint32_t shifted = type >> 6;
    uint8_t managed = (uint8_t)shifted;
    if ((managed & 1) != 0)
        Scaleform_GFx_Value_ReleaseManagedValue(object);
    object->Type = 0;
    if ((flags & 1) != 0)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_Value_scalar_deleting_dtor

// @f4 0x142077fe0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Void_scalar_deleting_dtor {
namespace Scaleform {
class MemoryHeap {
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
    virtual void Free(void* apMemory);
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {
class CTraits {
public:
    virtual ~CTraits();
};
class Void : public CTraits {
public:
    void* Scaleform_GFx_AS3_InstanceTraits_Void_scalar_deleting_dtor(unsigned int auiFlags);   // Void::`vector deleting destructor'
};
}}}}

// Void's deleting destructor: runs ~CTraits (Void adds nothing to destroy) and frees through the global heap.
void* Scaleform::GFx::AS3::InstanceTraits::Void::Scaleform_GFx_AS3_InstanceTraits_Void_scalar_deleting_dtor(unsigned int auiFlags) {
    this->CTraits::~CTraits();
    if (auiFlags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Void_scalar_deleting_dtor

// @f4 0x142078020
namespace ns_Scaleform_GFx_MovieImpl_WideStringStorage_scalar_deleting_dtor {
struct LocalManager;

extern uint8_t Scaleform_GFx_MovieImpl_WideStringStorage_vftable;
extern LocalManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_ASStringNode_ReleaseNode(void* object);
void Scaleform_RefCountImplCore_dtor(void* object);

struct WideStringStorage
{
    void* vtable;
    char pad08[0x08];
    void* pNode;
};

struct Inner
{
    char pad00[0x18];
    int refCount;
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

WideStringStorage* Scaleform_GFx_MovieImpl_WideStringStorage_scalar_deleting_dtor(WideStringStorage* object, int flags)
{
    object->vtable = &Scaleform_GFx_MovieImpl_WideStringStorage_vftable;

    Inner* inner = (Inner*)object->pNode;
    if (--inner->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(inner);

    Scaleform_RefCountImplCore_dtor(object);

    if (flags & 1)
    {
        MemoryHeap* manager = (MemoryHeap*)Scaleform_Memory_pGlobalHeap;
        manager->unk60(object);
    }

    return object;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_WideStringStorage_scalar_deleting_dtor

// @f4 0x142078080
namespace ns_Scaleform_GFx_AS3_XMLSupport_scalar_deleting_dtor {
struct XMLSupport;
struct MemoryHeap;

struct XMLSupport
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
extern unsigned char Scaleform_GFx_AS3_XMLSupport_vftable[];
void Scaleform_GFx_AS3_GASRefCountBase_dtor(XMLSupport*, int);

void* Scaleform_GFx_AS3_XMLSupport_scalar_deleting_dtor(XMLSupport* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_XMLSupport_vftable;
    Scaleform_GFx_AS3_GASRefCountBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupport_scalar_deleting_dtor

// @f4 0x1420780d0
namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_XMLSupportImpl_dtor(void*, int);

void* Scaleform_GFx_AS3_XMLSupportImpl_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_XMLSupportImpl_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_scalar_deleting_dtor

// @f4 0x142078110  Scaleform/gfx/as3/as3_object.cpp:1640
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Object_AS3Constructor() {
}

// @f4 0x142078120  Scaleform/gfx/as3/as3_instance.cpp:51
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_InstanceTraits_Traits_AS3Constructor(uint64_t self,uint64_t argument2,int64_t _this,uint32_t argc, uint64_t argv)
{
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(_this + 0x10) + 0x58)))((uint64_t)(*(int64_t **)(_this + 0x10)), (uint64_t)(argc), (uint64_t)(argv));
  return;
}

// @f4 0x142078140  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:1510
void* Scaleform_GFx_AS3ToGFxDisplayObjContainer(void* obj)
{
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x60);
}

// @f4 0x142078150  Scaleform/gfx/as3/obj/as3_obj_xmllist.h:384
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3toXMLString_AS3_All {
struct Inner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
    uint8_t unk1c[0x1ec];
    void* unk208;
};

struct VM {
    uint64_t unk00;
    uint64_t unk08;
    Inner* unk10;
};

struct Traits {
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
    VM* unk80;
};

struct XMLList {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    Traits* pTraits;
};

struct ASString {
    Inner* ptr;
};

void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3toXMLString_ASString(XMLList* self, ASString* result);

ASString* Scaleform_GFx_AS3_Instances_fl_XMLList_AS3toXMLString_AS3_All(XMLList* self, ASString* result)
{
    Traits* outer = self->pTraits;
    VM* mid = outer->unk80;
    Inner* inner = mid->unk10;
    Inner* target = (Inner*)((uint8_t*)inner->unk208 + 0x40);
    result->ptr = target;
    ++target->refCount;
    Scaleform_GFx_AS3_Instances_fl_XMLList_AS3toXMLString_ASString(self, result);
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_AS3toXMLString_AS3_All

// @f4 0x142079520  Scaleform/gfx/as3/as3_avmbutton.h:79
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_AS3_AvmButton_ActsAsButton()
{
    return true;
}

// @f4 0x142079530  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:74
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_AvmDisplayObjContainer_ActsAsButton()
{
    return false;
}

// @f4 0x142079540  Scaleform/gfx/as3/as3_avminteractiveobj.cpp:174
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ActsAsButton {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {
class EventDispatcher { public: bool HasButtonHandlers() const; };
}}}}}
using Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher;
struct ObjPrefix { void* p00; void* p08; };

bool Scaleform_GFx_AS3_AvmInteractiveObj_ActsAsButton(void* obj)
{
    ObjPrefix* pre = reinterpret_cast<ObjPrefix*>(static_cast<char*>(obj) - 0x30);
    void* x = pre->p08;
    if (!x && reinterpret_cast<uintptr_t>(pre->p00) == reinterpret_cast<uintptr_t>(x))
        return true;
    void* p = reinterpret_cast<uintptr_t>(pre->p08) ? x : reinterpret_cast<void**>(obj)[-6];
    if (reinterpret_cast<uintptr_t>(p) & 1)
        p = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - 1);
    return static_cast<EventDispatcher*>(p)->HasButtonHandlers();
}
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ActsAsButton

// @f4 0x142079570  Scaleform/gfx/as3/as3_avmsprite.cpp:588
namespace ns_Scaleform_GFx_AS3_AvmSprite_ActsAsButton {
namespace Scaleform { namespace GFx {
class DisplayObject;
class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
};
class AvmInteractiveObjBase {
public:
    virtual ~AvmInteractiveObjBase();
    virtual bool ActsAsButton() const;
};
namespace AS3 {
class VMAppDomain;
namespace Instances { namespace fl_events {
class EventDispatcher {
public:
    bool HasButtonHandlers() const;
};
} namespace fl_display {
class DisplayObject : public fl_events::EventDispatcher {};
}}
template<class T> class SPtr {
public:
    T* pointer;
};
class AvmDisplayObj : public AvmDisplayObjBase {
protected:
    typedef Instances::fl_display::DisplayObject ASObject;
    SPtr<ASObject> collectible;
    ASObject* raw;
    GFx::DisplayObject* displayObject;
    char* className;
    VMAppDomain* appDomain;
    unsigned char flags;
    bool HasAS3Obj() const { return raw || collectible.pointer; }
    ASObject* GetAS3Obj() const {
        ASObject* object = raw ? raw : collectible.pointer;
        uintptr_t address = reinterpret_cast<uintptr_t>(object);
        return address & 1 ? reinterpret_cast<ASObject*>(address - 1) : object;
    }
};
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase {
public:
    virtual bool ActsAsButton() const {
        if (!HasAS3Obj())
            return true;
        return GetAS3Obj()->HasButtonHandlers();
    }
};
class AvmSprite : public AvmInteractiveObj {
    bool ButtonMode() const { return (*(reinterpret_cast<const unsigned char*>(this) + 0x68) & 1) != 0; }
public:
    virtual bool ActsAsButton() const;
};

// src: PC_PDB_2019 0x142079570
bool AvmSprite::ActsAsButton() const
{
    if (ButtonMode())
        return true;
    if (!HasAS3Obj())
        return false;
    return AvmInteractiveObj::ActsAsButton();
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_ActsAsButton

// @f4 0x1420795d0  Scaleform/gfx/as3/as3_avmtextfield.h:109
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_AvmTextField_ActsAsButton()
{
    return false;
}

// @f4 0x1420795e0  Scaleform/gfx/as3/as3_traits.cpp:954
namespace ns_Scaleform_GFx_AS3_Traits_Add2StoredScopeStack {
void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(void* self, void* data, uint64_t count);
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct(void* element, void* arg);

struct Element {
    uint8_t unk00[0x20];
};

struct Container {
    Element* data;
    uint64_t count;
    uint8_t unk10[8];
    void* unk18;
};

void Scaleform_GFx_AS3_Traits_Add2StoredScopeStack(void* self, void* o)
{
    Container* container = (Container*)((uint8_t*)self + 0xa8);
    Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(container, container->unk18, container->count + 1);
    Element* element = container->data + container->count - 1;
    Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct(element, o);
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_Add2StoredScopeStack

// @f4 0x142079630  Scaleform/gfx/as3/as3_traits.cpp:687
namespace ns_Scaleform_GFx_AS3_Traits_Add2VT_SlotInfo_Value {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value;
class Traits;

class AbsoluteIndex
{
public:
	explicit AbsoluteIndex(__int64 ind) : Index(ind) {}

	bool IsValid() const { return Index >= 0; }
	__int64 Get() const { return Index; }

private:
	__int64 Index;
};

class SlotInfo
{
public:
	enum BindingType
	{
		BT_Code = 11,
		BT_Get = 12,
		BT_Set = 13,
		BT_GetSet = 14
	};

	void SetCppBinding(bool cpp) { CppBinding = cpp; }
	BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }
	AbsoluteIndex GetValueInd() const { return AbsoluteIndex(ValueInd); }
	void Bind(BindingType dt, AbsoluteIndex ind)
	{
		BindType = dt;
		ValueInd = static_cast<long>(ind.Get());
	}

private:
	long ReadOnly : 2;
	long DontEnum : 2;
	long DontDelete : 2;
	long Internal : 2;
	long CppBinding : 2;
	long BindType : 5;
	long ValueInd : 17;
};

class VTable
{
	friend class Traits;

private:
	void SetMethod(AbsoluteIndex ind, const Value& m, SlotInfo::BindingType bt);
	AbsoluteIndex AddMethod(const Value& m, SlotInfo::BindingType bt);
};

class Traits
{
public:
	VTable& GetVT() const;

private:
	void Add2VT(SlotInfo& si, const Value& v, SlotInfo::BindingType new_bt);
};

// src: PC_PDB_2019 0x142079630
void Traits::Add2VT(SlotInfo& si, const Value& v, SlotInfo::BindingType new_bt)
{
	VTable& vt = GetVT();

	AbsoluteIndex ind = si.GetValueInd();
	si.SetCppBinding(true);

	if (ind.IsValid())
	{
		const SlotInfo::BindingType bt = si.GetBindingType();

		if (bt == SlotInfo::BT_Code && new_bt != bt)
			return;

		vt.SetMethod(ind, v, new_bt);

		SlotInfo::BindingType result_bt = bt;
		if ((bt == SlotInfo::BT_Get && new_bt == SlotInfo::BT_Set) || (bt == SlotInfo::BT_Set && new_bt == SlotInfo::BT_Get))
			result_bt = SlotInfo::BT_GetSet;

		if (result_bt != bt)
			si.Bind(result_bt, ind);
	}
	else
	{
		ind = vt.AddMethod(v, new_bt);
		si.Bind(new_bt, ind);
	}
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Traits_Add2VT_SlotInfo_Value

// @f4 0x142079710  Scaleform/gfx/as3/as3_traits.cpp:1176
void Scaleform_GFx_AS3_Traits_Add2VT_SlotInfo_Value(__int64, __int64, __int64, int);
void Scaleform_GFx_AS3_Slots_Add(__int64, __int64, __int64);
void Scaleform_GFx_AS3_Traits_UpdateVT4IM(__int64, __int64, __int64, __int64, int);

void Scaleform_GFx_AS3_Traits_Add2VT_ASString(__int64 self, __int64 mn_name, __int64 mn_ns, __int64 nsi, __int64 v, int bt)
{
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1026;
    unsigned int v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 v1033;
    __int64 v1034;
    v1007 = (__int64)((__int64)(mn_ns));
    v1008 = (__int64)((__int64)(mn_name));
    v1009 = (__int64)((__int64)(mn_name));
    v1010 = (__int64)((__int64)(self));
    v1012 = (__int64)((__int64)(self) + (__int64)40);
    {
        int v_lh0;
        v1011 = (__int64)((__int64)&v_lh0);
        Scaleform_GFx_AS3_Slots_Add((__int64)(v1012), (__int64)(v1011), (__int64)(v1009));
        v1026 = (unsigned int)(v_lh0);
    }
    v1027 = (unsigned int)((int)(bt));
    v1028 = (__int64)(v1026 - (__int64)*(__int64*)((char*)(v1010) + 40));
    v1029 = (__int64)((__int64)(v));
    v1030 = (__int64)(v1007);
    v1031 = (__int64)(v1008);
    v1032 = (__int64)(v1010);
    v1033 = (__int64)(v1028 * (__int64)56);
    v1034 = (__int64)(v1033 + (__int64)*(__int64*)((char*)(v1010) + 56));
    Scaleform_GFx_AS3_Traits_UpdateVT4IM((__int64)(v1032), (__int64)(v1031), (__int64)(v1030), (__int64)(v1029), (int)((int)(v1027)));
    Scaleform_GFx_AS3_Traits_Add2VT_SlotInfo_Value((__int64)(v1010), (__int64)(v1034 + 16), (__int64)(v), (int)((int)(v1027)));
}

// @f4 0x142079d70  Scaleform/gfx/as3/as3_vm.h:324
namespace ns_Scaleform_GFx_AS3_AbcMultinameHash_Add_Abc {
namespace Scaleform
{
template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };

    struct NodeHashF;
    struct NodeAltHashF;

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key, size_t hashValue)
    {
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;

    template <class CRef>
    void Add(const CRef& key, size_t hashValue)
    {
        BaseType::Add(this, key, hashValue);
    }
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    void Add(const C& key, const U& value);

    Container mHash;
};


template <class T>
class FixedSizeHash
{
public:
    size_t operator()(const T& key) const
    {
        const unsigned char* data = reinterpret_cast<const unsigned char*>(&key);
        size_t hash = 5381;
        size_t size = sizeof(T);
        do
        {
            const unsigned char byte = data[--size];
            hash = hash * 65599 + byte;
        } while (size);
        return hash;
    }
};

namespace GFx
{
namespace AS3
{
namespace Abc
{
enum MultinameKind : int;

class Multiname
{
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    MultinameKind Kind;
};
}

namespace Instances
{
namespace fl
{
class Namespace;
}
}

template <class T>
class SPtr
{
    T* pObject;
};

template <class T, int SID>
class AbcMultinameHash
{
public:
    struct Key
    {
        Key(const Abc::Multiname& mn) : Ind(mn.Ind), NextIndex(mn.NextIndex) {}

        intptr_t Ind;
        intptr_t NextIndex;
    };

    typedef FixedSizeHash<Key> KeyHash;
    typedef HashNode<Key, T, KeyHash> Node;
    typedef AllocatorLH<Key, SID> Allocator;
    typedef HashsetCachedNodeEntry<Node, typename Node::NodeHashF> Entry;
    typedef HashSet<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, Allocator, Entry> Set;

    void Add(const Abc::Multiname& mn, const T& val);

private:
    Hash<Key, T, KeyHash, Allocator, Node, Entry, Set> Entries;
};

typedef SPtr<Instances::fl::Namespace> NamespacePtr;
typedef AbcMultinameHash<NamespacePtr, 340> NamespaceHash;

// src: PC_PDB_2019 0x142079d70
template <>
void NamespaceHash::Add(const Abc::Multiname& mn, const NamespacePtr& val)
{
    const Key key(mn);
    const Node::NodeRef e = { &key, &val };
    Entries.mHash.Add(e, KeyHash()(key));
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AbcMultinameHash_Add_Abc

// @f4 0x142079dd0  Scaleform/gfx/as3/as3_vm.h:320
namespace ns_Scaleform_GFx_AS3_AbcMultinameHash_Add_uint64 {
namespace Scaleform
{
template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };

    struct NodeHashF;
    struct NodeAltHashF;

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key, size_t hashValue)
    {
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;

    template <class CRef>
    void Add(const CRef& key, size_t hashValue)
    {
        BaseType::Add(this, key, hashValue);
    }
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    void Add(const C& key, const U& value);

    Container mHash;
};


template <class T>
class FixedSizeHash
{
public:
    size_t operator()(const T& key) const
    {
        const unsigned char* data = reinterpret_cast<const unsigned char*>(&key);
        size_t hash = 5381;
        size_t size = sizeof(T);
        do
        {
            const unsigned char byte = data[--size];
            hash = hash * 65599 + byte;
        } while (size);
        return hash;
    }
};

namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{
class Namespace;
}
}

template <class T>
class SPtr
{
    T* pObject;
};

template <class T, int SID>
class AbcMultinameHash
{
public:
    struct Key
    {
        Key(size_t nsInd) : Ind(nsInd), NextIndex(-1) {}

        intptr_t Ind;
        intptr_t NextIndex;
    };

    typedef FixedSizeHash<Key> KeyHash;
    typedef HashNode<Key, T, KeyHash> Node;
    typedef AllocatorLH<Key, SID> Allocator;
    typedef HashsetCachedNodeEntry<Node, typename Node::NodeHashF> Entry;
    typedef HashSet<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, Allocator, Entry> Set;

    void Add(size_t nsInd, const T& val);

private:
    Hash<Key, T, KeyHash, Allocator, Node, Entry, Set> Entries;
};

typedef SPtr<Instances::fl::Namespace> NamespacePtr;
typedef AbcMultinameHash<NamespacePtr, 340> NamespaceHash;

// src: PC_PDB_2019 0x142079dd0
template <>
void NamespaceHash::Add(size_t nsInd, const NamespacePtr& val)
{
    const Key key(nsInd);
    const Node::NodeRef e = { &key, &val };
    Entries.mHash.Add(e, KeyHash()(key));
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AbcMultinameHash_Add_uint64

// @f4 0x142079e30  Scaleform/kernel/sf_hash.h:1300
void Scaleform_HashSetBase_add_int(void* arg0, void* arg1, void* arg2, int64_t count);

void Scaleform_Hash_Add_int(void* self, int* countPtr, void* value)
{
    int64_t count = *countPtr;
    void* local[2];
    local[0] = countPtr;
    local[1] = value;
    Scaleform_HashSetBase_add_int(self, self, local, count);
}

// @f4 0x142079e60  Scaleform/kernel/sf_hash.h:1300
namespace ns_Scaleform_Hash_Add_Function {
// Scaleform::Hash<...>::Add(const C& key, const U& value), key size 4
// src: PC_PDB_2019 0x142079e60
struct Key { char bytes[4]; };
struct Value { void* p; };

// HashNode<C, U, HashF>::NodeRef
struct LocalNodeRef
{
    const Key* pFirst;
    const Value* pSecond;
    LocalNodeRef(const Key& f, const Value& s) : pFirst(&f), pSecond(&s) {}
};

// Scaleform::FixedSizeHash<C>: SDBM hash of the key's bytes
inline unsigned __int64 SDBM_Hash(const void* dataIn, unsigned __int64 size)
{
    const unsigned char* data = (const unsigned char*)dataIn;
    unsigned __int64 h = 5381;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (unsigned __int64)data[size];
    }
    return h;
}

struct HashSet
{
    void* pTable;
    void Scaleform_HashSetBase_add_HashNode_ulong_GFx_AS3_All_2(void* pheapAddr, const LocalNodeRef& key, unsigned __int64 hashValue); // HashSetBase::add<NodeRef>
};

struct LocalHash
{
    HashSet mHash;
    void Scaleform_Hash_Add_Function(const Key& key, const Value& value);
};

void LocalHash::Scaleform_Hash_Add_Function(const Key& key, const Value& value)
{
    LocalNodeRef e(key, value);
    mHash.Scaleform_HashSetBase_add_HashNode_ulong_GFx_AS3_All_2(this, e, SDBM_Hash(&key, sizeof(Key)));
}
}   // namespace ns_Scaleform_Hash_Add_Function

// @f4 0x142079eb0  Scaleform/kernel/sf_hash.h:1300
namespace ns_Scaleform_Hash_Add_int64 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};

void Scaleform_HashSetBase_add_HashNode_GFx_ASStringNode_AS3_All_2(void*, void*, void*, int);

void Scaleform_Hash_Add_int64(void* apArg1, Object* key, void* apArg3)
{
    StackObj20 e;
    Object2* value = key->m0;
    e.m8 = apArg3;
    e.m0 = key;
    Scaleform_HashSetBase_add_HashNode_GFx_ASStringNode_AS3_All_2(apArg1, apArg1, &e, value->m1c);
}
}   // namespace ns_Scaleform_Hash_Add_int64

// @f4 0x142079ee0  Scaleform/kernel/sf_hash.h:1300
namespace ns_Scaleform_Hash_Add_GASRefCountBase {
// Scaleform::Hash<...>::Add(const C& key, const U& value), key size 8
// src: PC_PDB_2019 0x142079ee0
struct Key { char bytes[8]; };
struct Value { void* p; };

// HashNode<C, U, HashF>::NodeRef
struct LocalNodeRef
{
    const Key* pFirst;
    const Value* pSecond;
    LocalNodeRef(const Key& f, const Value& s) : pFirst(&f), pSecond(&s) {}
};

// Scaleform::FixedSizeHash<C>: SDBM hash of the key's bytes
inline unsigned __int64 SDBM_Hash(const void* dataIn, unsigned __int64 size)
{
    const unsigned char* data = (const unsigned char*)dataIn;
    unsigned __int64 h = 5381;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (unsigned __int64)data[size];
    }
    return h;
}

struct HashSet
{
    void* pTable;
    void Scaleform_HashSetBase_add_WeakProxy(void* pheapAddr, const LocalNodeRef& key, unsigned __int64 hashValue); // HashSetBase::add<NodeRef>
};

struct LocalHash
{
    HashSet mHash;
    void Scaleform_Hash_Add_GASRefCountBase(const Key& key, const Value& value);
};

void LocalHash::Scaleform_Hash_Add_GASRefCountBase(const Key& key, const Value& value)
{
    LocalNodeRef e(key, value);
    mHash.Scaleform_HashSetBase_add_WeakProxy(this, e, SDBM_Hash(&key, sizeof(Key)));
}
}   // namespace ns_Scaleform_Hash_Add_GASRefCountBase

// @f4 0x142079f30  Scaleform/kernel/sf_hash.h:1300
namespace ns_Scaleform_Hash_Add_MovieDefImpl {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_HashSetBase_add_MovieDefImpl(void*, void*, void*, void*);

void Scaleform_Hash_Add_MovieDefImpl(void* apArg1, Object* key, void* apArg3)
{
    StackObj20 e;
    void* value = key->m0;
    e.m8 = apArg3;
    e.m0 = key;
    Scaleform_HashSetBase_add_MovieDefImpl(apArg1, apArg1, &e, value);
}
}   // namespace ns_Scaleform_Hash_Add_MovieDefImpl

// @f4 0x142079f60  Scaleform/kernel/sf_hash.h:1300
namespace ns_Scaleform_Hash_Add_AbcMultinameHash {
// Scaleform::Hash<...>::Add(const C& key, const U& value), key size 16
// src: PC_PDB_2019 0x142079f60
struct Key { char bytes[16]; };
struct Value { void* p; };

// HashNode<C, U, HashF>::NodeRef
struct LocalNodeRef
{
    const Key* pFirst;
    const Value* pSecond;
    LocalNodeRef(const Key& f, const Value& s) : pFirst(&f), pSecond(&s) {}
};

// Scaleform::FixedSizeHash<C>: SDBM hash of the key's bytes
inline unsigned __int64 SDBM_Hash(const void* dataIn, unsigned __int64 size)
{
    const unsigned char* data = (const unsigned char*)dataIn;
    unsigned __int64 h = 5381;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (unsigned __int64)data[size];
    }
    return h;
}

struct HashSet
{
    void* pTable;
    void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_7(void* pheapAddr, const LocalNodeRef& key, unsigned __int64 hashValue); // HashSetBase::add<NodeRef>
};

struct LocalHash
{
    HashSet mHash;
    void Scaleform_Hash_Add_AbcMultinameHash(const Key& key, const Value& value);
};

void LocalHash::Scaleform_Hash_Add_AbcMultinameHash(const Key& key, const Value& value)
{
    LocalNodeRef e(key, value);
    mHash.Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_7(this, e, SDBM_Hash(&key, sizeof(Key)));
}
}   // namespace ns_Scaleform_Hash_Add_AbcMultinameHash

// @f4 0x142079fb0  Scaleform/kernel/sf_hash.h:1300
namespace ns_Scaleform_Hash_Add_ClassTraits {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {
struct Traits {
    char pad[0x1c];
    uint32_t flags : 24;
};
}
}
}
}
typedef Scaleform::GFx::AS3::ClassTraits::Traits Traits;

struct Multiname {
    char pad[0x28];
    int64_t bits : 4;
    char pad2[0x8];
    Traits* traits;
};

struct Key {
    Traits* first;
    Multiname* second;
};

struct NodeRef {
    NodeRef(const Key* k, const void* t) : key(k), traitsRef(t) {}
    const Key* key;
    const void* traitsRef;
};

struct HashSetBase {
    char pad[8];
    void* node;
};

extern "C" void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_8(HashSetBase* self, void* node, const NodeRef& ref, uint64_t hash);

void Scaleform_Hash_Add_ClassTraits(HashSetBase* self, const Key* key, const void* value)
{
    uint64_t hash = (uint32_t)key->second->bits
                  ^ (uint32_t)(key->second->traits->flags << 2)
                  ^ (uint32_t)key->first->flags;
    Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_8(self, self->node, NodeRef(key, value), hash);
}
}   // namespace ns_Scaleform_Hash_Add_ClassTraits

// @f4 0x14207a010  Scaleform/kernel/sf_hash.h:1300
namespace ns_Scaleform_Hash_Add_MultinameHash_bool {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {
struct Traits {
    char pad[0x1c];
    uint32_t flags : 24;
};
}
}
}
}
typedef Scaleform::GFx::AS3::ClassTraits::Traits Traits;

struct Multiname {
    char pad[0x28];
    int64_t bits : 4;
    char pad2[0x8];
    Traits* traits;
};

struct Key {
    Traits* first;
    Multiname* second;
};

struct NodeRef {
    NodeRef(const Key* k, const void* t) : key(k), traitsRef(t) {}
    const Key* key;
    const void* traitsRef;
};

struct HashSetBase {
    char pad[8];
    void* node;
};

void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_9(HashSetBase* self, void* node, const NodeRef& ref, uint64_t hash);

void Scaleform_Hash_Add_MultinameHash_bool(HashSetBase* self, const Key* key, const void* value)
{
    uint64_t hash = (uint32_t)key->second->bits
                  ^ (uint32_t)(key->second->traits->flags << 2)
                  ^ (uint32_t)key->first->flags;
    Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_9(self, self->node, NodeRef(key, value), hash);
}
}   // namespace ns_Scaleform_Hash_Add_MultinameHash_bool

// @f4 0x14207a070  Scaleform/kernel/sf_hash.h:1300
namespace ns_Scaleform_Hash_Add_ASStringNodePtrHashFunc {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};

void Scaleform_HashSetBase_add_HashNode_Ptr_GFx_AS3_All_2(void*, void*, void*, int);

void Scaleform_Hash_Add_ASStringNodePtrHashFunc(void* apArg1, Object* key, void* apArg3)
{
    StackObj20 e;
    Object2* value = key->m0;
    e.m8 = apArg3;
    e.m0 = key;
    Scaleform_HashSetBase_add_HashNode_Ptr_GFx_AS3_All_2(apArg1, apArg1, &e, value->m1c);
}
}   // namespace ns_Scaleform_Hash_Add_ASStringNodePtrHashFunc

// @f4 0x14207a0a0  Scaleform/kernel/sf_hash.h:1300
namespace ns_Scaleform_Hash_Add_Abc {
// Scaleform::Hash<...>::Add(const C& key, const U& value), key size 4
// src: PC_PDB_2019 0x14207a0a0
struct Key { char bytes[4]; };
struct Value { void* p; };

// HashNode<C, U, HashF>::NodeRef
struct LocalNodeRef
{
    const Key* pFirst;
    const Value* pSecond;
    LocalNodeRef(const Key& f, const Value& s) : pFirst(&f), pSecond(&s) {}
};

// Scaleform::FixedSizeHash<C>: SDBM hash of the key's bytes
inline unsigned __int64 SDBM_Hash(const void* dataIn, unsigned __int64 size)
{
    const unsigned char* data = (const unsigned char*)dataIn;
    unsigned __int64 h = 5381;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (unsigned __int64)data[size];
    }
    return h;
}

struct HashSet
{
    void* pTable;
    void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_10(void* pheapAddr, const LocalNodeRef& key, unsigned __int64 hashValue); // HashSetBase::add<NodeRef>
};

struct LocalHash
{
    HashSet mHash;
    void Scaleform_Hash_Add_Abc(const Key& key, const Value& value);
};

void LocalHash::Scaleform_Hash_Add_Abc(const Key& key, const Value& value)
{
    LocalNodeRef e(key, value);
    mHash.Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_10(this, e, SDBM_Hash(&key, sizeof(Key)));
}
}   // namespace ns_Scaleform_Hash_Add_Abc

// @f4 0x14207a0f0  Scaleform/gfx/as3/as3_vm.h:235
namespace ns_Scaleform_GFx_AS3_MultinameHash_Add {
namespace Scaleform {
namespace GFx {

class ASStringNode;
class ASString;

namespace AS3 {

class MultinameHashKey;
class HashNodeRef;

namespace Instances { namespace fl { class Namespace; } }
namespace ClassTraits { class Traits; }

} // AS3
} // GFx
} // Scaleform

void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform::GFx::ASStringNode* pNode);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(const Scaleform::GFx::AS3::Instances::fl::Namespace* pObject);
void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_8(void* pHashSet, void* pHeap,
                   const Scaleform::GFx::AS3::HashNodeRef& nodeRef,
                   unsigned __int64 hashCode);

namespace Scaleform {
namespace GFx {

// src: PDB 1.10.155
class ASStringNode
{
public:
    char gap0[0x18];
    int RefCount;               // 0x18
    unsigned int HashFlags;     // 0x1c

    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) Scaleform_GFx_ASStringNode_ReleaseNode(this); }
};

// src: PDB 1.10.155
class ASString
{
public:
    ASStringNode* pNode;        // 0x00

    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    void Release() { pNode->Release(); }
};

namespace AS3 {

namespace Instances { namespace fl {

// src: PDB 1.10.155
class Namespace
{
public:
    char gap0[0x20];
    mutable unsigned int RefCount;  // 0x20
    char gap24[4];
    __int64 Kind : 4;               // 0x28
    unsigned __int64 IsInterface : 1;
    char gap30[8];                  // 0x30 VMRef
    ASString Uri;                   // 0x38

    void AddRef() const { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
    void Release() const
    {
        if (RefCount & 0x3FFFFF)
        {
            RefCount = RefCount - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
        }
    }
};

} } // Instances::fl

// Held namespace pointer of a multiname key; keeps the namespace alive and drops
// its tag bit again when the key goes away. // src: PDB 1.10.155
class NamespacePtr
{
public:
    const Instances::fl::Namespace* pObject;    // 0x00

    NamespacePtr(const Instances::fl::Namespace* object) : pObject(object)
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            if ((unsigned __int64)pObject & 1)
                pObject = (const Instances::fl::Namespace*)((const char*)pObject - 1);
            else
                pObject->Release();
        }
    }
};

// Name and namespace of a multiname. // src: PDB 1.10.155
class MultinameHashKey
{
public:
    ASString Name;                      // 0x00
    NamespacePtr pNs;                   // 0x08

    MultinameHashKey(const ASString& name, const Instances::fl::Namespace& ns)
        : Name(name), pNs(&ns) { }
};

// The key/value pair handed to the hash set. // src: PDB 1.10.155
class HashNodeRef
{
public:
    const MultinameHashKey* pFirst;     // 0x00
    ClassTraits::Traits* const* pSecond; // 0x08

    HashNodeRef(const MultinameHashKey& key, ClassTraits::Traits* const& val) : pFirst(&key), pSecond(&val) { }
};

// src: PDB 1.10.155
class HashTable
{
public:
    char gap0[8];
    void* pHeap;                        // 0x08
};

// src: PDB 1.10.155
class HashDH
{
public:
    HashTable mHash;                    // 0x00
};

// src: PC_PDB_2019 0x14207a0f0
template<class T, int Stat>
class MultinameHash
{
public:
    HashDH Entries;                     // 0x00

    void Add(const ASString& name, const Instances::fl::Namespace& ns, const T& val);
};

template<class T, int Stat>
void MultinameHash<T, Stat>::Add(const ASString& name, const Instances::fl::Namespace& ns, const T& val)
{
    MultinameHashKey key(name, ns);
    void* pHeap = this->Entries.mHash.pHeap;

    unsigned __int64 nsKind = ((unsigned __int64)(unsigned int)key.pNs.pObject->Kind);

    Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_8(&this->Entries.mHash, pHeap, HashNodeRef(key, val),
                  nsKind ^
                  ((unsigned __int64)((key.pNs.pObject->Uri.pNode->HashFlags & 0xFFFFFFu) << 2)) ^
                  ((unsigned __int64)(key.Name.pNode->HashFlags & 0xFFFFFFu)));

    key.pNs.Release();
    key.Name.Release();
}

template void MultinameHash<ClassTraits::Traits*, 329>::Add(const ASString& name,
                                                            const Instances::fl::Namespace& ns,
                                                            ClassTraits::Traits* const& val);

} // AS3
} // GFx
} // Scaleform
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Add

// @f4 0x14207a1c0  Scaleform/gfx/as3/as3_vm.h:235
namespace ns_Scaleform_GFx_AS3_MultinameHash_bool_2_Add {
namespace Scaleform {
namespace GFx {

class ASStringNode;
class ASString;

namespace AS3 {

class MultinameHashKey;
class HashNodeRef;

namespace Instances { namespace fl { class Namespace; } }

} // AS3
} // GFx
} // Scaleform

void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform::GFx::ASStringNode* pNode);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(const Scaleform::GFx::AS3::Instances::fl::Namespace* pObject);
void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_9(void* pHashSet, void* pHeap,
                   const Scaleform::GFx::AS3::HashNodeRef& nodeRef,
                   unsigned __int64 hashCode);

namespace Scaleform {
namespace GFx {

// src: PDB 1.10.155
class ASStringNode
{
public:
    char gap0[0x18];
    int RefCount;               // 0x18
    unsigned int HashFlags;     // 0x1c

    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) Scaleform_GFx_ASStringNode_ReleaseNode(this); }
};

// src: PDB 1.10.155
class ASString
{
public:
    ASStringNode* pNode;        // 0x00

    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    void Release() { pNode->Release(); }
};

namespace AS3 {

namespace Instances { namespace fl {

// src: PDB 1.10.155
class Namespace
{
public:
    char gap0[0x20];
    mutable unsigned int RefCount;  // 0x20
    char gap24[4];
    __int64 Kind : 4;               // 0x28
    unsigned __int64 IsInterface : 1;
    char gap30[8];                  // 0x30 VMRef
    ASString Uri;                   // 0x38

    void AddRef() const { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
    void Release() const
    {
        if (RefCount & 0x3FFFFF)
        {
            RefCount = RefCount - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
        }
    }
};

} } // Instances::fl

// Held namespace pointer of a multiname key; keeps the namespace alive and drops
// its tag bit again when the key goes away. // src: PDB 1.10.155
class NamespacePtr
{
public:
    const Instances::fl::Namespace* pObject;    // 0x00

    NamespacePtr(const Instances::fl::Namespace* object) : pObject(object)
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            if ((unsigned __int64)pObject & 1)
                pObject = (const Instances::fl::Namespace*)((const char*)pObject - 1);
            else
                pObject->Release();
        }
    }
};

// Name and namespace of a multiname. // src: PDB 1.10.155
class MultinameHashKey
{
public:
    ASString Name;                      // 0x00
    NamespacePtr pNs;                   // 0x08

    MultinameHashKey(const ASString& name, const Instances::fl::Namespace& ns)
        : Name(name), pNs(&ns) { }
};

// The key/value pair handed to the hash set. // src: PDB 1.10.155
class HashNodeRef
{
public:
    const MultinameHashKey* pFirst;     // 0x00
    const bool* pSecond;                // 0x08

    HashNodeRef(const MultinameHashKey& key, const bool& val) : pFirst(&key), pSecond(&val) { }
};

// src: PDB 1.10.155
class HashTable
{
public:
    char gap0[8];
    void* pHeap;                        // 0x08
};

// src: PDB 1.10.155
class HashDH
{
public:
    HashTable mHash;                    // 0x00
};

// src: PC_PDB_2019 0x14207a1c0
template<class T, int Stat>
class MultinameHash
{
public:
    HashDH Entries;                     // 0x00

    void Add(const ASString& name, const Instances::fl::Namespace& ns, const T& val);
};

template<class T, int Stat>
void MultinameHash<T, Stat>::Add(const ASString& name, const Instances::fl::Namespace& ns, const T& val)
{
    MultinameHashKey key(name, ns);
    void* pHeap = this->Entries.mHash.pHeap;

    unsigned __int64 nsKind = ((unsigned __int64)(unsigned int)key.pNs.pObject->Kind);

    Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_9(&this->Entries.mHash, pHeap, HashNodeRef(key, val),
                  nsKind ^
                  ((unsigned __int64)((key.pNs.pObject->Uri.pNode->HashFlags & 0xFFFFFFu) << 2)) ^
                  ((unsigned __int64)(key.Name.pNode->HashFlags & 0xFFFFFFu)));

    key.pNs.Release();
    key.Name.Release();
}

template void MultinameHash<bool, 2>::Add(const ASString& name,
                                          const Instances::fl::Namespace& ns,
                                          const bool& val);

} // AS3
} // GFx
} // Scaleform
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_bool_2_Add

// @f4 0x14207a690  Scaleform/gfx/as3/as3_object.cpp:2141
namespace ns_Scaleform_GFx_AS3_NamespaceSet_Add {
struct Namespace
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint32_t flags;
};

struct Object
{
    Namespace** items;
    uint64_t size;
};

struct NamespaceSet
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Object array;
    void Add(Namespace* object);
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorLH(Object* array, Object* unused, uint64_t count);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Namespace* object);

void NamespaceSet::Add(Namespace* ns)
{
    if (ns != 0)
    {
        uint32_t flags = ns->flags;
        ++flags;
        flags &= 0x8fbfffff;
        ns->flags = flags;
    }

    Object* array = &this->array;
    Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorLH(array, array, array->size + 1);

    Namespace** slot = &array->items[array->size - 1];
    if (slot != 0)
    {
        *slot = ns;
        if (ns != 0)
        {
            uint32_t flags = ns->flags;
            ++flags;
            flags &= 0x8fbfffff;
            ns->flags = flags;
        }
    }

    if (ns != 0 && (((uintptr_t)ns) & 1) == 0)
    {
        uint32_t flags = ns->flags;
        if ((flags & 0x3fffff) != 0)
        {
            --flags;
            ns->flags = flags;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ns);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_NamespaceSet_Add

// @f4 0x14207ab70  Scaleform/render/Render_TreeNode.h:544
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
    uint8_t unk00[0x90];
    uintptr_t info;
};

struct HeapSlotInfo {
    uint8_t unk00[0x08];
    void* data;
};

struct HeapSlotOwner2 {
    uint8_t unk00[0x98];
    void* field98;
};

void Scaleform_Render_TreeContainer_Insert(void* block, uint64_t mode, void* arg);

void Scaleform_Render_TreeContainer_Add(void* block, void* arg)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion* region = (HeapRegion*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner* owner = (HeapSlotOwner*)region->lookup->slots[(uint32_t)index];
    uintptr_t info = owner->info;

    if (info == 0) {
        Scaleform_Render_TreeContainer_Insert(block, 0, arg);
        return;
    }

    if ((info & 1) != 0) {
        HeapSlotInfo* slotInfo = (HeapSlotInfo*)(info & ~(uintptr_t)1);
        Scaleform_Render_TreeContainer_Insert(block, (uint64_t)slotInfo->data, arg);
        return;
    }

    HeapSlotOwner2* owner2 = (HeapSlotOwner2*)owner;
    uint64_t mode = (owner2->field98 != 0) ? 2 : 1;
    Scaleform_Render_TreeContainer_Insert(block, mode, arg);
}

// @f4 0x14207ac00  Scaleform/gfx/as3/as3_vm.cpp:1171
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_XMLSupport_Add()
{
    return false;
}

// @f4 0x14207ac10  Scaleform/gfx/as3/as3_xmlsupport.cpp:159
namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_Add {
struct Traits {
    uint8_t unk00[0x70];
    uint8_t flags;
    uint8_t unk71[7];
    uint32_t kind;
};

struct Object {
    uint8_t unk00[0x28];
    Traits* data;
};

struct MemoryHeap;
struct VM;
struct Result;

struct MemoryHeap {
    virtual void LocalUnk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void* resolve(uint32_t formId, uint32_t* out) = 0;
};

struct VM {
    uint8_t unk00[0x30];
    MemoryHeap* resolver;
};

struct Result {
    uint8_t unk00[0x68];
    uint32_t formId;
    uint8_t unk6c[0x14];
    VM* resolverHost;
};

struct XMLSupportImpl {
    virtual void LocalUnk00() = 0;
    virtual void unk08() = 0;
    virtual void Finalize_GC() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void EqualsXMLList() = 0;
    virtual void EqualsQName() = 0;
    virtual void Add() = 0;
    virtual void ToXMLString() = 0;
    virtual void DescribeType() = 0;
    virtual void GetClassTraitsXML() = 0;
    virtual void GetITraitsXML() = 0;
    virtual void GetClassTraitsXMLList() = 0;
    virtual Result* getResult() = 0;
};

void* Scaleform_GFx_AS3_Instances_fl_XMLList_ctor(void* resolved, Result* result);
void Scaleform_GFx_AS3_Instances_fl_XMLList_Apppend_XML(void* applied, Object* actor);
void Scaleform_GFx_AS3_Instances_fl_XMLList_Apppend_AS3_Obj_All(void* applied, Object* actor);
void Scaleform_GFx_AS3_Value_Pick_Object(void* target, void* applied);

bool Scaleform_GFx_AS3_XMLSupportImpl_Add(XMLSupportImpl* source, void* target, Object* first, Object* r)
{
    Traits* firstData = first->data;
    uint32_t firstKind = firstData->kind;
    Traits* secondData = r->data;
    uint32_t secondKind = secondData->kind;

    if ((uint32_t)(firstKind - 0xd) <= 1 &&
        ((uint8_t)~(firstData->flags >> 5) & 1) != 0 &&
        (uint32_t)(secondKind - 0xd) <= 1 &&
        ((uint8_t)~(secondData->flags >> 5) & 1) != 0)
    {
        Result* result = source->getResult();
        uint32_t formId = 0x151;
        void* resolved = result->resolverHost->resolver->resolve(result->formId, &formId);
        void* applied = resolved ? Scaleform_GFx_AS3_Instances_fl_XMLList_ctor(resolved, result) : 0;

        switch (firstKind) {
        case 0xd:
            Scaleform_GFx_AS3_Instances_fl_XMLList_Apppend_XML(applied, first);
            break;
        case 0xe:
            Scaleform_GFx_AS3_Instances_fl_XMLList_Apppend_AS3_Obj_All(applied, first);
            break;
        }

        switch (secondKind) {
        case 0xd:
            Scaleform_GFx_AS3_Instances_fl_XMLList_Apppend_XML(applied, r);
            break;
        case 0xe:
            Scaleform_GFx_AS3_Instances_fl_XMLList_Apppend_AS3_Obj_All(applied, r);
            break;
        }

        Scaleform_GFx_AS3_Value_Pick_Object(target, applied);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_Add

// @f4 0x14207af10  Scaleform/gfx/as3/as3_tracer.cpp:8855
namespace ns_Scaleform_GFx_AS3_Tracer_AddBlock_AS3_All {
// Scaleform AS3 tracer: the block list the tracer builds while it walks the
// byte code. Only the types this function touches are declared, with the class
// layouts of the tracer's own translation unit.

namespace Scaleform
{
class MemoryHeap;

// Allocator the tracer takes its blocks from. Only the allocation entry this
// function calls is named; the entries before it belong to the heap's own
// interface.
class MemoryHeap
{
public:
    virtual void* Reserved00();
    virtual void* Reserved01();
    virtual void* Reserved02();
    virtual void* Reserved03();
    virtual void* Reserved04();
    virtual void* Reserved05();
    virtual void* Reserved06();
    virtual void* Reserved07();
    virtual void* Reserved08();
    virtual void* Reserved09();
    virtual void* Allocate(unsigned __int64 size, unsigned __int64 align);
};

struct StringDataPtr
{
    const char* pData;
    unsigned __int64 Size;
};

struct ArrayDefaultPolicy
{
    unsigned __int64 GrowSize;
};

// Header of one resizable position table.
template <class T, int SID, class Policy = ArrayDefaultPolicy>
class ArrayDH_POD
{
public:
    T* pData;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    Policy PolicyValue;
};

// Same header for the tables that hold constructed elements.
template <class T, int SID, class Policy = ArrayDefaultPolicy>
class ArrayDH
{
public:
    T* pData;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    Policy PolicyValue;
};

// Links of the tracer's intrusive block list.
template <class T>
class ListLinks
{
public:
    T* pNext;
    T** pPrev;
};

template <class T, class S>
class List
{
public:
    ListLinks<S> Root;
};

namespace GFx
{
class CallFrame;
class MethodInfo;

// Interface the tracer reports through.
class FlashUI
{
public:
    virtual void Output(int messageType, const char* pmsg);
    unsigned int Flags;   // 0x08
    bool Enabled;         // 0x0c
};

namespace AS3
{
namespace TR
{
class State;
class Block;
}

namespace InstanceTraits
{
class Catch;
}

template <class T>
class SPtr;

class Tracer : public FlashUI
{
private:
    void AddBlock(unsigned __int64 from);
    TR::Block* GetBlock(unsigned __int64 from);

    struct Recalculate;
    bool Done;                                                                // 0x10
    Scaleform::MemoryHeap* Heap;                                              // 0x18
    const CallFrame& CF;                                                      // 0x20
    MethodInfo& MI;                                                           // 0x28
    unsigned __int64 CurrOffset;                                              // 0x30
    const Scaleform::StringDataPtr BCode;                                     // 0x38
    const unsigned char* pCode;                                               // 0x48
    const unsigned __int64 CodeEnd;                                           // 0x50
    unsigned __int64 PrintOffset;                                             // 0x58
    TR::Block* CurrBlock;                                                     // 0x60
    Scaleform::ArrayDH_POD<unsigned __int64, 328> OrigOpcodePos;              // 0x68
    Scaleform::ArrayDH_POD<unsigned __int64, 328> NewOpcodePos;               // 0x88
    Scaleform::ArrayDH_POD<Recalculate, 328> PosToRecalculate;                // 0xa8
    Scaleform::ArrayDH_POD<unsigned __int64, 328> Orig2newPosMap;             // 0xc8
    Scaleform::ArrayDH<TR::State*, 328> States;                               // 0xe8
    Scaleform::List<TR::Block, TR::Block> Blocks;                             // 0x108
    Scaleform::ArrayDH<SPtr<InstanceTraits::Catch>, 2> CatchTraits;           // 0x118
};

namespace TR
{
// One basic block of the traced byte code.
class Block : public Scaleform::ListLinks<Block>
{
public:
    Block(unsigned __int64 from)
        : Initialized(1), Type(0), pState(0), Offset(from), CurOpStackSize(0)
    {
    }

    // Links pNode into the list directly before this block.
    void InsertNodeBefore(Block* pNode)
    {
        pNode->pNext = *pPrev;
        pNode->pPrev = pPrev;
        *pPrev = pNode;
        pPrev = &pNode->pNext;
    }

    unsigned __int64 GetFrom() const
    {
        return Offset;
    }

    unsigned Initialized : 1;         // 0x10
    int Type;                         // 0x14
    State* pState;                    // 0x18
    unsigned __int64 Offset;          // 0x20
    unsigned __int64 CurOpStackSize;  // 0x28
};
}

// src: PC_PDB_2019 0x14207af10
void Tracer::AddBlock(unsigned __int64 from)
{
    TR::Block* block = GetBlock(from);
    if (block && from == block->GetFrom())
        return;

    TR::Block* newNode = new (Heap->Allocate(sizeof(TR::Block), 0)) TR::Block(from);
    block->InsertNodeBefore(newNode);

    if (CurrBlock)
        newNode->CurOpStackSize = CurrBlock->CurOpStackSize;
}

inline TR::Block* Tracer::GetBlock(unsigned __int64 from)
{
    TR::Block* block = Blocks.Root.pNext;
    while (block && from < block->GetFrom())
        block = block->pNext;
    return block;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_AddBlock_AS3_All

// @f4 0x14207b140  Scaleform/gfx/as3/as3_vm.cpp:1776
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_VMAppDomain(uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_VMAppDomain_AddChild(int64_t self,uint64_t childDomain)
{
  uint64_t *value1;

  if (childDomain != 0) {
    *(uint32_t *)(childDomain + 0x20) = *(int *)(childDomain + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_ArrayDataBase_ResizeNoConstruct_VMAppDomain((uint64_t)(self + 0x40), (uint64_t)(self + 0x40), (uint64_t)(*(int64_t *)(self + 0x48) + 1));
  value1 = (uint64_t *)(*(int64_t *)(self + 0x40) + (*(int64_t *)(self + 0x48) + -1) * 8);
  if (value1 != (uint64_t *)0x0) {
    *value1 = childDomain;
    if (childDomain == 0) goto finish;
    *(uint32_t *)(childDomain + 0x20) = *(int *)(childDomain + 0x20) + 1U & 0x8fbfffff;
  }
  if (((childDomain != 0) && ((childDomain & 1) == 0)) && ((*(uint32_t *)(childDomain + 0x20) & 0x3fffff) != 0)) {
    *(uint32_t *)(childDomain + 0x20) = *(uint32_t *)(childDomain + 0x20) - 1;
    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(childDomain));
  }
finish:
  *(int64_t *)(childDomain + 0x28) = self;
  return;
}

// @f4 0x14207b360  Scaleform/gfx/as3/as3_vm.cpp:1845
void Scaleform_GFx_AS3_MultinameHash_Add(void* pThis, const void* pName, const void* pNamespace, void** pValue);

void Scaleform_GFx_AS3_VMAppDomain_AddClassTrait(void* pThis, const void* pName, const void* pNamespace, void* pValue)
{
    Scaleform_GFx_AS3_MultinameHash_Add((char*)pThis + 0x30, pName, pNamespace, &pValue);
}

// @f4 0x14207b380  Scaleform/gfx/as3/as3_vm.h:991
namespace ns_Scaleform_GFx_AS3_VMFile_AddClassTrait {
struct VMFile;
struct VMAppDomain;

struct VMFile
{
    uint8_t pad0[0x30];
    VMAppDomain* AppDomain; // +0x30
    void AddClassTrait(void* apArg2, void* apArg3, void* apArg4);
};

struct VMAppDomain
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void Scaleform_GFx_AS3_MultinameHash_Add(void*, void*, void*, void*);

void VMFile::AddClassTrait(void* name, void* ns, void* val)
{
    void* tmp;
    VMAppDomain* value = AppDomain;
    tmp = val;
    Scaleform_GFx_AS3_MultinameHash_Add(&value->m30, name, ns, &tmp);
}
}   // namespace ns_Scaleform_GFx_AS3_VMFile_AddClassTrait

// @f4 0x14207c110  Scaleform/gfx/GFx_DisplayObjContainer.h:80
namespace ns_Scaleform_GFx_DisplayObjContainer_AddDisplayObject {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_DisplayObjContainer_AddDisplayObject();
};

int BGSActionData::Scaleform_GFx_DisplayObjContainer_AddDisplayObject() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_AddDisplayObject

// @f4 0x14207c230  Scaleform/render/render_shapedatafloat.h:80
namespace ns_Scaleform_Render_ShapeDataFloatTempl_AddFillStyle {
extern "C" void Scaleform_RefCountImpl_AddRef(void* obj);

namespace Scaleform
{

struct ArrayDefaultPolicy
{
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array
{
public:
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};

template <class T, int SID = 2>
struct AllocatorLH
{
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    size_t Size;
    size_t PolicyCapacity;

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    void PushBack(const T& val)
    {
        ResizeNoConstruct(this, Size + 1);
        T* dst = Data + Size - 1;
        if (dst)
        {
            new (dst) T(val);
        }
    }
};

template <class T>
class Ptr
{
public:
    T* pObject;

    Ptr(const Ptr& src)
    {
        if (src.pObject)
            Scaleform_RefCountImpl_AddRef(src.pObject);
        pObject = src.pObject;
    }
};

namespace Render
{

struct ComplexFill;

struct FillStyleType
{
    unsigned long Color;
    Ptr<ComplexFill> pFill;
};

struct ShapeDataInterface
{
    void* vftable;
    uint64_t refCount;
};

template <class ContainerType>
class ShapeDataFloatTempl : public ShapeDataInterface
{
public:
    uint64_t Status;
    ArrayDataBase<FillStyleType, AllocatorLH<FillStyleType, 2>, ArrayDefaultPolicy> Fills;

    unsigned int AddFillStyle(const FillStyleType& fill);
};

// src: PC_PDB_2019 0x14207c230
template <>
unsigned int ShapeDataFloatTempl<Array<unsigned char, 2, ArrayDefaultPolicy> >::AddFillStyle(const FillStyleType& fill)
{
    Fills.PushBack(fill);
    return static_cast<unsigned int>(Fills.Size);
}

}
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_AddFillStyle

// @f4 0x14207c540  Scaleform/gfx/as3/as3_instance.cpp:253
namespace ns_Scaleform_GFx_AS3_InstanceTraits_CTraits_AddInterfaceSlots2This {
struct Multiname {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Traits {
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    void* value;
};

struct VM {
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    void* defaultTag;
};

struct VMAbcFile {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* tag;
};

struct Counter {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct ErrorInfo {
    void* unk00;
    Counter* counter;
};

struct CTraits {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t unk68;
    uint64_t Flags;
    uint64_t unk78;
    VM* pVM;
    uint64_t pConstructor;
    uint64_t pParent;
    uint64_t pVTable_pObject;
    uint64_t unkA0;
    uint64_t InitScope_Data_Data;
    uint64_t InitScope_Data_Size;
    uint64_t InitScope_Data_Policy;
    uint64_t InitScope_Data_pHeap;
    uint64_t Ns;
    uint64_t CI;
    Multiname* ImplementsInterfaces_Data_Data;
    uint64_t ImplementsInterfaces_Data_Size;
};

extern "C" uint8_t Scaleform_GFx_AS3_fl_VerifyErrorTI;

Traits* Scaleform_GFx_AS3_VM_Resolve2ClassTraits_Multiname_VMAppDomain(VM* manager, Multiname* item, void* tag);
void Scaleform_GFx_AS3_InstanceTraits_Traits_AddInterfaceSlots(void* context, VMAbcFile* arg, void* value);
void* Scaleform_GFx_AS3_VM_Error_ctor(ErrorInfo* info, int code, VM* manager);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM* manager, void* message, const uint8_t* data);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_GFx_AS3_InstanceTraits_CTraits_AddInterfaceSlots2This(CTraits* state, VMAbcFile* file_ptr, void* This)
{
    VM* manager = state->pVM;
    uint64_t count = state->ImplementsInterfaces_Data_Size;
    VMAbcFile* a = file_ptr;
    CTraits* s = state;
    void* tag = file_ptr != 0 ? file_ptr->tag : manager->defaultTag;

    for (uint64_t index = 0; index < count; ++index) {
        Traits* result = Scaleform_GFx_AS3_VM_Resolve2ClassTraits_Multiname_VMAppDomain(manager, &s->ImplementsInterfaces_Data_Data[index], tag);
        if (result != 0 && result->value != 0) {
            Scaleform_GFx_AS3_InstanceTraits_Traits_AddInterfaceSlots(This, a, result->value);
        } else {
            ErrorInfo info;
            VM* failedManager = s->pVM;
            void* message = Scaleform_GFx_AS3_VM_Error_ctor(&info, 0x3f6, failedManager);
            Scaleform_GFx_AS3_VM_ThrowErrorInternal(failedManager, message, &Scaleform_GFx_AS3_fl_VerifyErrorTI);
            Counter* counter = info.counter;
            if (--counter->refCount == 0)
                Scaleform_GFx_ASStringNode_ReleaseNode(counter);
            break;
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_CTraits_AddInterfaceSlots2This

// @f4 0x14207c640  Scaleform/gfx/as3/as3_instance.cpp:127
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_Traits_AddInterfaceSlots2This() {
}

// @f4 0x14207cec0  Scaleform/gfx/as3/as3_movieroot.cpp:2717
namespace ns_Scaleform_GFx_AS3_MovieRoot_AddInvokeAlias {
struct Manager;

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
    virtual void* Allocate(uint32_t size, uint32_t align);
};

struct MovieRoot
{
    uint8_t unk00[0x80];
    void** slot80;
    void AddInvokeAlias(void* alias, void* closure);
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_Hash_Set_ASString_ASStringHashFunctor(void* slot, void* arg1, void* arg2);

void MovieRoot::AddInvokeAlias(void* alias, void* closure)
{
    if (slot80 == 0)
    {
        void** block = (void**)(*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Allocate(8, 0);
        if (block != 0)
            *block = 0;
        slot80 = block;
    }

    Scaleform_Hash_Set_ASString_ASStringHashFunctor(slot80, alias, closure);
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_AddInvokeAlias

// @f4 0x14207d350  Scaleform/gfx/as3/as3_movieroot.cpp:3509
namespace ns_Scaleform_GFx_AS3_MovieRoot_AddNewLoadQueueEntry_fl_utils {
struct MovieRoot;
struct Object2;
struct MemoryHeap;

struct MovieRoot
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    void AddNewLoadQueueEntry(void* apArg2, void* apArg3, int apArg4);
};

struct Object2
{
    uint8_t pad0[0x40];
    MemoryHeap* m40; // +0x40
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
    virtual void* vf10(int, int, int);
};

void* Scaleform_GFx_AS3_LoadQueueEntry_ctor_fl_utils(void*, void*, void*, int);
void Scaleform_GFx_MovieImpl_AddLoadQueueEntry(void*, void*);

void MovieRoot::AddNewLoadQueueEntry(void* bytes, void* loader, int method)
{
    void* result = m10->m40->vf10(0 + 0x60, 0, method);
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_AS3_LoadQueueEntry_ctor_fl_utils(result, bytes, loader, method);
        if (result2 != 0)
        {
            Scaleform_GFx_MovieImpl_AddLoadQueueEntry(m10, result2);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_AddNewLoadQueueEntry_fl_utils

// @f4 0x14207da00  Scaleform/gfx/GFx_ImageResource.h:74
namespace ns_Scaleform_GFx_ImageResource_ImageDelegate_AddRef {
namespace Scaleform {
namespace GFx {

class Resource {
public:
    virtual ~Resource();
    char pad[0x18];
    void AddRef();
};

class ImageResource : public Resource {
public:
    class ImageDelegate {
    public:
        virtual ~ImageDelegate();
        virtual void AddRef();
    };
    ImageDelegate Delegate;
};

// src: PC_PDB_2019 0x14207da00
void ImageResource::ImageDelegate::AddRef() {
    reinterpret_cast<ImageResource*>(reinterpret_cast<char*>(this) - offsetof(ImageResource, Delegate))->AddRef();
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ImageResource_ImageDelegate_AddRef

// @f4 0x14207da10  Scaleform/kernel/SF_RefCount.h:173
namespace ns_Scaleform_RefCountNTSImpl_AddRef {
// src: PC_PDB_2019 0x14207da10
namespace Scaleform {
class RefCountNTSImpl {
public:
    void AddRef() const;
};
}

void Scaleform::RefCountNTSImpl::AddRef() const
{
    ++*reinterpret_cast<int*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x8);
}
}   // namespace ns_Scaleform_RefCountNTSImpl_AddRef

// @f4 0x14207da20  Scaleform/gfx/as3/as3_value.cpp:1922
void Scaleform_GFx_AS3_STPtr_AddRef(uint64_t *self)
{
  uint64_t value1;

  if (*self != 0) {
    value1 = *self & 0xfffffffffffffff8;
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  return;
}

// @f4 0x14207da40  Scaleform/gfx/as3/as3_value.h:1540
namespace ns_Scaleform_GFx_AS3_Value_AddRef {
// src: PC_PDB_2019 0x14207da40

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class RefCountedGC
{
public:
    void AddRef() const { RefCount = (RefCount + 1) & 0x8FBFFFFF; }

protected:
    unsigned __int64 m_state[4];
    mutable unsigned int RefCount;
};

class StringNode
{
public:
    void AddRef() const { ++RefCount; }

protected:
    unsigned __int64 m_state[3];
    mutable int RefCount;
};

class WeakRefObject
{
public:
    void AddRef() const { ++m_refCount; }

    mutable int m_refCount;
};

class Value
{
private:
    void AddRef() const;

    unsigned long Flags;
    union
    {
        WeakRefObject* m_weakRef;
        unsigned __int64 m_weakBits;
    } Bonus;
    union
    {
        struct
        {
            void* m_first;
            void* m_second;
        } m_object;
        unsigned __int64 m_bits[2];
    } value;
};

void Value::AddRef() const
{
    unsigned long flags = Flags;
    int kind = (int)(flags & 0x1F);
    if (kind <= 9)
        return;
    bool weakRef = ((flags >> 9) & 1) != 0;
    if (weakRef)
    {
        Bonus.m_weakRef->AddRef();
        return;
    }
    switch (kind)
    {
    case 10:
        ((StringNode*)value.m_object.m_first)->AddRef();
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        if (value.m_object.m_first)
            ((RefCountedGC*)value.m_object.m_first)->AddRef();
        break;
    case 16:
    case 17:
        if (value.m_object.m_second)
            ((RefCountedGC*)value.m_object.m_second)->AddRef();
        break;
    }
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_AddRef

// @f4 0x14207daa0  Scaleform/gfx/as3/as3_gc.h:1395
namespace ns_Scaleform_GFx_AS3_WeakProxy_AddRef {
// src: PC_PDB_2019 0x14207daa0  void Scaleform::WeakPtrProxy::AddRef()
struct Scaleform_GFx_AS3_WeakProxy_AddRef
{
    int value;                // 0x00
    void inc();
};

void Scaleform_GFx_AS3_WeakProxy_AddRef::inc()
{
    ++value;
}
}   // namespace ns_Scaleform_GFx_AS3_WeakProxy_AddRef

// @f4 0x14207dab0  Scaleform/kernel/SF_RefCount.h:643
namespace ns_Scaleform_WeakPtrProxy_AddRef {
// src: PC_PDB_2019 0x14207dab0  void Scaleform::WeakPtrProxy::AddRef()
struct Scaleform_WeakPtrProxy_AddRef
{
    int value;                // 0x00
    void inc();
};

void Scaleform_WeakPtrProxy_AddRef::inc()
{
    ++value;
}
}   // namespace ns_Scaleform_WeakPtrProxy_AddRef

// @f4 0x14207dac0  Scaleform/gfx/as3/as3_object.h:990
void Scaleform_GFx_AS3_Value_AddRefClosure(int64_t self)
{
  int64_t value1;

  value1 = *(int64_t *)(self + 0x18);
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  return;
}

// @f4 0x14207dae0  Scaleform/gfx/as3/as3_object.cpp:117
namespace ns_Scaleform_GFx_AS3_Value_AddRefInternal {
// void Scaleform::GFx::AS3::Value::AddRefInternal() const
// src: PC_PDB_2019 0x14207dae0
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    char pad[0x18];
    int RefCount;
    void AddRef() { ++RefCount; }
};

namespace AS3 {

class GASRefCountBase
{
public:
    char pad[0x20];
    unsigned int RefCount;
    void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
};

class Value
{
public:
    enum KindType { kString = 10, kNamespace = 11, kObject = 15, kThunkClosure = 16, kVTableIndClosure = 17 };
    unsigned int Flags;
    void* Bonus;
    union { ASStringNode* VStr; GASRefCountBase* VObj; } _1;
    GASRefCountBase* _2;

    KindType GetKind() const { return (KindType)(Flags & 0x1F); }
    void AddRefInternal() const;
};

// src: PC_PDB_2019 0x14207dae0
void Value::AddRefInternal() const
{
    switch (GetKind())
    {
    case kString:
        _1.VStr->AddRef();
        break;
    case 11: case 12: case 13: case 14: case 15:
        if (_1.VObj)
            _1.VObj->AddRef();
        break;
    case kThunkClosure: case kVTableIndClosure:
        if (_2)
            _2->AddRef();
        break;
    default:
        break;
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Value_AddRefInternal

// @f4 0x14207db20  Scaleform/gfx/as3/as3_object.h:983
void Scaleform_GFx_AS3_Value_AddRefObject(int64_t self)
{
  int64_t value1;

  value1 = *(int64_t *)(self + 0x10);
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  return;
}

// @f4 0x14207db40  Scaleform/gfx/as3/as3_value.h:1512
namespace ns_Scaleform_GFx_AS3_Value_AddRefString {
namespace Scaleform { namespace GFx {

class ASStringManager;

// Interned string node of the GFx string manager.
struct ASStringNode
{
    const char*      pData;
    ASStringManager* pManager;
    ASStringNode*    pLower;
    unsigned int     RefCount;
    unsigned int     HashFlags;
    unsigned int     Size;
};

namespace AS3 {

class Value
{
public:
    union Extra
    {
        void* pObj;
    };
    union VU
    {
        ASStringNode* VS;
        void*         VObj;
    };

    void AddRefString() const;

    unsigned long Flags;
    Extra         Bonus;
    VU            value;
};

// src: PC_PDB_2019 0x14207db40
// Takes another reference on the string node this value holds.
void Value::AddRefString() const
{
    value.VS->RefCount++;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_Value_AddRefString

// @f4 0x14207db50  Scaleform/gfx/as3/as3_object.cpp:155
namespace ns_Scaleform_GFx_AS3_Value_AddRefWeakRef {
// src: PC_PDB_2019 0x14207db50

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
private:
    struct Extra {
        unsigned long RefCount;
    };

    union VU {
        unsigned long long u64[2];
        double d;
    };

    void AddRefWeakRef() const;

    unsigned long Flags; // +0
    Extra* Bonus;        // +8
    VU value;            // +16
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14207db50
void Scaleform::GFx::AS3::Value::AddRefWeakRef() const {
    // A weak reference keeps the extra block alive by bumping its refcount.
    ++Bonus->RefCount;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_AddRefWeakRef

// @f4 0x14207db60  Scaleform/gfx/as3/as3_gc.h:355
struct Flagged
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_AddRef_Unsafe(Flagged* object)
{
    uint32_t flags = object->flags;
    flags = (flags + 1) & 0x8fbfffff;
    object->flags = flags;
}

// @f4 0x14207dbd0  Scaleform/gfx/as3/as3_movieroot.cpp:2735
namespace ns_Scaleform_GFx_AS3_MovieRoot_AddScriptableMovieClip {
namespace Scaleform
{
	namespace GFx
	{
		class DisplayObjContainer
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
			virtual void Unk0A();
			virtual void Unk0B();
			virtual void Unk0C();
			virtual void Unk0D();
			virtual void Unk0E();
			virtual void Unk0F();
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
			virtual void Unk1A();
			virtual void Unk1B();
			virtual void Unk1C();
			virtual void Unk1D();
			virtual void Unk1E();
			virtual void Unk1F();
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
			virtual void Unk2A();
			virtual void Unk2B();
			virtual void Unk2C();
			virtual void Unk2D();
			virtual void Unk2E();
			virtual void Unk2F();
			virtual void Unk30();
			virtual void Unk31();
			virtual void Unk32();
			virtual void Unk33();
			virtual void Unk34();
			virtual void Unk35();
			virtual void Unk36();
			virtual void Unk37();
			virtual void Unk38();
			virtual void Unk39();
			virtual void Unk3A();
			virtual void Unk3B();
			virtual void Unk3C();
			virtual void Unk3D();
			virtual void Unk3E();
			virtual void Unk3F();
			virtual void Unk40();
			virtual void Unk41();
			virtual void Unk42();
			virtual void Unk43();
			virtual void Unk44();
			virtual void Unk45();
			virtual void Unk46();
			virtual void Unk47();
			virtual void Unk48();
			virtual void Unk49();
			virtual void Unk4A();
			virtual void Unk4B();
			virtual void Unk4C();
			virtual void Unk4D();
			virtual void Unk4E();
			virtual void Unk4F();
			virtual void Unk50();
			virtual void Unk51();
			virtual void Unk52();
			virtual void Unk53();
			virtual void Unk54();
			virtual void Unk55();
			virtual void Unk56();
			virtual void Unk57();
			virtual void Unk58();
			virtual void Unk59();
			virtual void Unk5A();
			virtual void Unk5B();
			virtual void Unk5C();
			virtual void Unk5D();
			virtual void Unk5E();
			virtual void Unk5F();
			virtual void Unk60();
			virtual void Unk61();
			virtual void Unk62();
			virtual void Unk63();
			virtual void Unk64();
			virtual void Unk65();
			virtual void Unk66();
			virtual int CheckAdvanceStatus(bool playingNow);  // 338

			void Scaleform_GFx_InteractiveObject_AddToPlayList();  // InteractiveObject::SetOptimizedPlayList-related helper
			void Scaleform_GFx_InteractiveObject_AddToOptimizedPlayList();  // InteractiveObject::AddToOptimizedPlayList

			bool IsLoaded() const { return ((Flags >> 21) & 1) != 0; }
			bool IsUnloading() const { return ((Flags >> 22) & 1) != 0; }
			void SetUnloading() { Flags |= 0x400000; }

			uint8_t unk08[0x30];
			void* pPlayNext;   // 38
			uint8_t unk40[0x78];
			uint32_t Flags;    // B8
		};

		namespace AS3
		{
			class MovieRoot
			{
			public:
				void AddScriptableMovieClip(DisplayObjContainer* pspr);
			};

			// src: PC_PDB_2019 0x14207dbd0
			void MovieRoot::AddScriptableMovieClip(DisplayObjContainer* pspr)
			{
				if (!pspr->pPlayNext) {
					pspr->Scaleform_GFx_InteractiveObject_AddToPlayList();
					const int status = pspr->CheckAdvanceStatus(pspr->IsLoaded() && !pspr->IsUnloading());
					if (status != -1) {
						if (status == 1)
							pspr->Scaleform_GFx_InteractiveObject_AddToOptimizedPlayList();
					} else {
						pspr->SetUnloading();
					}
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_AddScriptableMovieClip

// @f4 0x14207e580  Scaleform/gfx/as3/as3_traits.h:182
void Scaleform_GFx_AS3_Slots_Add(void*, void*);

void* Scaleform_GFx_AS3_Slots_AddSlotInfo(void* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_Slots_Add(apArg1, apArg2);
    return apArg2;
}

// @f4 0x14207e5a0  Scaleform/gfx/as3/as3_traits.cpp:662
namespace ns_Scaleform_GFx_AS3_Traits_AddSlots {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

namespace Abc
{
class HasTraits;  // src: PC_PDB_2019 0x14207e5a0
}

class VMAbcFile;  // src: PC_PDB_2019 0x14207e5a0

class CheckResult  // src: PC_PDB_2019 0x14207e5a0
{
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Traits  // src: PC_PDB_2019 0x14207e5a0
{
public:
    CheckResult AddSlots(const Abc::HasTraits& traits, VMAbcFile& file, unsigned int parent_size);

protected:
    void CalculateMemSize(unsigned int parent_size);  // src: PC_PDB_2019 0x142082630

private:
    CheckResult AddSlotsWithID(const Abc::HasTraits& traits, VMAbcFile& file);  // src: PC_PDB_2019 0x14207e640
    // src: PC_PDB_2019 0x14207e850
    CheckResult AddSlotsWithoutID(const Abc::HasTraits& traits, VMAbcFile& file, bool add_value_slots);
};

// src: PC_PDB_2019 0x14207e5a0
CheckResult Traits::AddSlots(const Abc::HasTraits& traits, VMAbcFile& file, unsigned int parent_size)
{
    const bool slots_added = AddSlotsWithID(traits, file) &&
                             AddSlotsWithoutID(traits, file, true) &&
                             AddSlotsWithoutID(traits, file, false);
    if (slots_added)
        CalculateMemSize(parent_size);
    return slots_added;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_AddSlots

// @f4 0x14207ef60  Scaleform/gfx/as3/as3_movieroot.cpp:1593
namespace ns_Scaleform_GFx_AS3_MovieRoot_AddStickyVariable {
namespace Scaleform {

struct AllocInfo;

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
    virtual void* Alloc(unsigned __int64 size, const AllocInfo* info);
};

namespace GFx {

struct ASStringNode
{
    char pad00[0x20];
    unsigned Size;              // 0x20
};

class ASConstString
{
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
};

class Movie
{
public:
    enum SetVarType { SV_Normal, SV_Sticky, SV_Permanent };
};

class MovieImpl
{
public:
    struct StickyVarNode
    {
        char data[0x40];
    };

    void AddStickyVariableNode(const ASString& path, StickyVarNode* node);

    char pad00[0x40];
    MemoryHeap* pHeap;          // 0x40
};

namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
};

class ASMovieRootBase
{
public:
    virtual void Slot0();
    char pad08[8];
    MovieImpl* pMovieImpl;      // 0x10
};

class MovieRoot : public ASMovieRootBase
{
public:
    struct StickyVarNode : public MovieImpl::StickyVarNode
    {
        StickyVarNode(const ASString& name, const Value& val, bool permanent) throw();
    };

protected:
    void AddStickyVariable(const ASString& path, const ASString& name, const Value& val, Movie::SetVarType setType);
};

// src: PC_PDB_2019 0x14207ef60
void MovieRoot::AddStickyVariable(const ASString& path, const ASString& name, const Value& val, Movie::SetVarType setType)
{
    if (name.pNode->Size != 0)
    {
        void* memory = pMovieImpl->pHeap->Alloc(0x40, 0);
        StickyVarNode* node = memory ? new (memory) StickyVarNode(name, val, setType == Movie::SV_Permanent) : 0;
        if (node)
            pMovieImpl->AddStickyVariableNode(path, node);
    }
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_AddStickyVariable

// @f4 0x14207eff0  Scaleform/gfx/as3/as3_movieroot.cpp:2852
namespace ns_Scaleform_GFx_AS3_MovieRoot_AddToAccelerometers {
struct Block
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Array
{
    uint64_t* data;
    uint64_t size;
    uint64_t capacity;
};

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
    virtual Block* unk50(uint32_t count, uint32_t itemSize) = 0;
};

struct MovieImpl
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    MemoryHeap* allocator;
};

struct MovieRoot
{
    uint64_t unk00;
    uint64_t unk08;
    MovieImpl* field10;
    uint64_t unk18[0x8c];
    Array* array;
    void AddToAccelerometers(uint64_t value);
};

void Scaleform_AutoPtr_operator_assign_Accelerometer(Array** array, Block* block);
void Scaleform_ArrayDataBase_Reserve_Accelerometer(Array* array, Array* owner, uint64_t capacity);

static inline uint64_t FindIndex(Array* array, uint64_t value)
{
    uint64_t count = array->size;
    if (count == 0)
        return (uint64_t)-1;
    uint64_t* data = array->data;
    uint64_t i = 0;
    do {
        if (*data == value)
            return i;
        ++i;
        ++data;
    } while (i < count);
    return (uint64_t)-1;
}

static inline void ResizeNoConstruct(Array* array, uint64_t newSize)
{
    if (newSize < array->size) {
        if (newSize < array->capacity / 2)
            Scaleform_ArrayDataBase_Reserve_Accelerometer(array, array, newSize);
    } else if (newSize > array->capacity) {
        Scaleform_ArrayDataBase_Reserve_Accelerometer(array, array, newSize + newSize / 4);
    }
    array->size = newSize;
}

void MovieRoot::AddToAccelerometers(uint64_t pAccelerometer)
{
    Array** arrayPtr = &this->array;
    uint64_t index = 0;
    if (*arrayPtr == 0) {
        Block* block = field10->allocator->unk50(0x18, 0);
        if (block != 0) {
            block->unk00 = index;
            block->unk08 = index;
            block->unk10 = index;
        } else {
            block = (Block*)index;
        }
        Scaleform_AutoPtr_operator_assign_Accelerometer(arrayPtr, block);
    }
    Array* array = *arrayPtr;
    if (array != 0) {
        uint64_t found = FindIndex(array, pAccelerometer);
        if (found != (uint64_t)-1)
            return;
    }
    ResizeNoConstruct(array, array->size + 1);
    uint64_t* slot = array->data + array->size - 1;
    if (slot != 0)
        *slot = pAccelerometer;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_AddToAccelerometers

// @f4 0x14207f2b0  Scaleform/gfx/as3/as3_movieroot.cpp:2745
namespace ns_Scaleform_GFx_AS3_MovieRoot_AddToExtensionContexts {
struct ExtensionContext;
struct ArrayDataBase;
extern "C" void Scaleform_ArrayDataBase_Reserve_fl_external(ArrayDataBase* self, const void* heapAddr, uint64_t newCapacity);

struct ArrayDataBase {
    ExtensionContext** Data;
    uint64_t Size;
    uint64_t Capacity;
};

struct ArrayLH : ArrayDataBase {
};

struct AutoPtr {
    ArrayLH* ptr;
};

struct MemoryHeap {
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void* Allocate(unsigned int size, unsigned int align) = 0;
};

inline int64_t FindArray(ArrayLH* arr, ExtensionContext* value) {
    uint64_t i = 0;
    while (i < arr->Size) {
        if (arr->Data[i] == value)
            return (int64_t)i;
        ++i;
    }
    return -1;
}

inline ArrayLH* CreateArray(MemoryHeap* heap) {
    uint64_t zero = 0;
    void* p = heap->Allocate(0x18, 0);
    if (p) {
        ((uint64_t*)p)[0] = zero;
        ((uint64_t*)p)[1] = zero;
        ((uint64_t*)p)[2] = zero;
        return (ArrayLH*)p;
    }
    return (ArrayLH*)zero;
}

inline void ResizeNoConstruct(ArrayLH* arr, const void* heapAddr, uint64_t newSize) {
    uint64_t oldSize = arr->Size;
    if (newSize < oldSize) {
        if (newSize < (arr->Capacity >> 1))
            Scaleform_ArrayDataBase_Reserve_fl_external(arr, heapAddr, newSize);
    } else if (newSize > arr->Capacity) {
        Scaleform_ArrayDataBase_Reserve_fl_external(arr, heapAddr, newSize + (newSize >> 2));
    }
    arr->Size = newSize;
}

extern "C" void Scaleform_AutoPtr_operator_assign_fl_external(AutoPtr* self, ArrayLH* value);

struct MovieRoot {
    void AddToExtensionContexts(ExtensionContext* pExtensionContext);
};

// src: PC_PDB_2019 0x14207f2b0
void MovieRoot::AddToExtensionContexts(ExtensionContext* pExtensionContext)
{
    AutoPtr* ext = (AutoPtr*)(this + 0x498);
    uint64_t index = 0;
    if (ext->ptr == 0) {
        void** obj = *(void***)(this + 0x10);
        MemoryHeap* heap = (MemoryHeap*)*(void**)((char*)obj + 0x40);
        Scaleform_AutoPtr_operator_assign_fl_external(ext, CreateArray(heap));
    }

    ArrayLH* arr = ext->ptr;
    if (arr && arr->Size) {
        if (FindArray(arr, pExtensionContext) != -1)
            return;
    }
    ResizeNoConstruct(arr, arr, arr->Size + 1);
    ExtensionContext** slot = arr->Data + arr->Size - 1;
    if (slot)
        *slot = pExtensionContext;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_AddToExtensionContexts

// @f4 0x14207f3a0  Scaleform/gfx/as3/as3_movieroot.cpp:2572
namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionQueueType_AddToFreeList {
// src: PC_PDB_2019 0x14207f3a0
// Scaleform::GFx::AS3::MovieRoot::ActionQueueType::AddToFreeList

namespace Scaleform {

struct RefCountNTSImpl {
    void Release() const;   // ?Release@RefCountNTSImpl@Scaleform@@QEBAXXZ
};

struct Heap {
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
    virtual void Free(void* p) = 0;
};

extern Heap* Scaleform_Memory_pGlobalHeap;

extern "C" {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void* self);
void Scaleform_RefCountImpl_Release(void* self);
}

namespace GFx {
namespace AS3 {

template <unsigned N>
struct RefCountBaseGC {
    unsigned char reserved[0x20];
    unsigned int RefCount;
};

struct Value {
    unsigned int Flags;
    unsigned int Reserved;
    void* Obj;
    void* Extra1;
    void* Extra2;

    ~Value() {
        int flags = (int)Flags;
        if ((flags & 0x1f) > 9) {
            unsigned char b = (unsigned char)((unsigned int)flags >> 9);
            if ((b & 1) != 0) {
                int* refs = static_cast<int*>(Obj);
                if (--*refs == 0)
                    Scaleform_Memory_pGlobalHeap->Free(refs);
                Flags &= ~(0x1fu | 0x200u);
                Obj = 0;
                Extra1 = 0;
                Extra2 = 0;
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
        Flags &= ~0x1fu;
    }
};

struct DisplayObject : RefCountNTSImpl {};

struct AS3DisplayObject : RefCountBaseGC<328> {};

struct SPtrBase {
    void* Ptr;

    void Reset() {
        if (Ptr) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(Ptr);
            if (raw & 1) {
                Ptr = reinterpret_cast<void*>(raw - 1);
            } else {
                AS3DisplayObject* obj = static_cast<AS3DisplayObject*>(Ptr);
                if ((obj->RefCount & 0x3fffffu) != 0) {
                    --obj->RefCount;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
                }
            }
            Ptr = 0;
        }
    }
};

struct EventId {
    unsigned char Data[24];
};

namespace MovieRoot {

struct ActionEntry {
    ActionEntry* pNextEntry;
    int Type;
    unsigned int Reserved;
    DisplayObject* pCharacter;
    SPtrBase pAS3Obj;
    EventId mEventId;
    Value Function;
    void* CFunction;
    RefCountNTSImpl* pNLoadInitCL;

    ~ActionEntry();
};

struct ActionQueueType {
    unsigned char Entries[168];
    int ModId;
    ActionEntry* pFreeEntry;
    unsigned int FreeEntriesCount;
    void* pHeap;

    void AddToFreeList(ActionEntry* pentry);
};

// src: PC_PDB_2019 0x14207f3a0
void ActionQueueType::AddToFreeList(ActionEntry* pentry)
{
    ActionEntry* const& ref = pentry;
    ref->Type = 0;
    if (ref->pCharacter)
        ref->pCharacter->Release();
    ref->pCharacter = 0;
    ref->pAS3Obj.Reset();
    ref->CFunction = 0;
    ref->Function.~Value();
    if (ref->pNLoadInitCL)
        Scaleform_RefCountImpl_Release(ref->pNLoadInitCL);
    ref->pNLoadInitCL = 0;
    if (FreeEntriesCount < 50) {
        ref->pNextEntry = pFreeEntry;
        ++FreeEntriesCount;
        pFreeEntry = pentry;
    } else {
        ref->~ActionEntry();
        Scaleform_Memory_pGlobalHeap->Free(pentry);
    }
}

} // namespace MovieRoot
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionQueueType_AddToFreeList

// @f4 0x14207f4c0  Scaleform/gfx/as3/as3_movieroot.cpp:2930
namespace ns_Scaleform_GFx_AS3_MovieRoot_AddToGeolocations {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    unsigned StatId;
};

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
    virtual void* Alloc(UPInt size, const AllocInfo* info);
};

template <class T, int Stat>
struct AllocatorLH {};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetMinCapacity() const { return 0; }
    bool NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;                // 0x00
    UPInt Size;             // 0x08
    SizePolicy Policy;      // 0x10

    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, int SID, class Policy>
class ArrayLH : public ArrayDataBase<T, AllocatorLH<T, SID>, Policy>
{
public:
    ArrayLH() { this->Data = 0; this->Size = 0; this->Policy.Capacity = 0; }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}

    UPInt FindIndex(const T& v) const
    {
        for (UPInt i = 0; i < this->Size; i++)
        {
            if (this->Data[i] == v)
                return i;
        }
        return (UPInt)-1;
    }

    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(this, this->Size + 1);
        new (&this->Data[this->Size - 1]) T(val);
    }
};

template <class C>
class AutoPtr
{
public:
    C* pObject;
    AutoPtr& operator=(C* p);
};

namespace GFx {

struct MovieImpl
{
    char pad00[0x40];
    MemoryHeap* pHeap;                  // 0x40
};

namespace AS3 {

namespace Instances { namespace fl_sensors { class Geolocation; } }

class MovieRoot
{
public:
    void AddToGeolocations(Instances::fl_sensors::Geolocation* pGeolocation);

    char pad00[0x10];
    MovieImpl* pMovieImpl;              // 0x10
    char pad18[0x488 - 0x18];
    AutoPtr<ArrayLH<Instances::fl_sensors::Geolocation*, 2, ArrayDefaultPolicy> > GeolocationArray;  // 0x488
};

// src: PC_PDB_2019 0x14207f4c0
void MovieRoot::AddToGeolocations(Instances::fl_sensors::Geolocation* pGeolocation)
{
    typedef ArrayLH<Instances::fl_sensors::Geolocation*, 2, ArrayDefaultPolicy> GeoArray;
    if (!GeolocationArray.pObject)
        GeolocationArray = new (pMovieImpl->pHeap) GeoArray();
    GeoArray* arr = GeolocationArray.pObject;
    if (!arr || arr->FindIndex(pGeolocation) == (UPInt)-1)
        arr->PushBack(pGeolocation);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_AddToGeolocations

// @f4 0x14207f670  Scaleform/render/Render_Context.h:324
struct ObjectState
{
    char pad00[0x28];
    uint64_t unk28;
};

void Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(ObjectState* state);

void Scaleform_Render_ContextImpl_Entry_AddToPropagate(ObjectState* state)
{
    if (state->unk28 == 0)
        Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(state);
}

// @f4 0x14207f680  Scaleform/gfx/as3/as3_gc.h:838
namespace ns_Scaleform_GFx_AS3_RefCountCollector_328_AddToRootList {
// Root-list node used by the AS3 reference-count collector.
struct RefCountBaseGC
{
    void* vtable;                 // 0x00
    void* pRCC;                   // 0x08
    RefCountBaseGC* pNext;        // 0x10
    RefCountBaseGC* pPrev;        // 0x18
    unsigned long RefCount;       // 0x20
};

struct RootDesc
{
    RefCountBaseGC* pRootHead;    // 0x00
    unsigned int nRoots;          // 0x08
};

class RefCountCollector
{
public:
    void AddToRootList(RootDesc& r, RefCountBaseGC* root);
};

void RefCountCollector::AddToRootList(RootDesc& r, RefCountBaseGC* root)
{
    root->pNext = r.pRootHead;
    root->pPrev = nullptr;
    if (r.pRootHead != nullptr)
        r.pRootHead->pPrev = root;
    ++r.nRoots;
    r.pRootHead = root;
    root->RefCount |= 0x80000000ul;
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountCollector_328_AddToRootList

// @f4 0x14207f6b0  Scaleform/gfx/as3/as3_vm.cpp:2083
namespace ns_Scaleform_GFx_AS3_VM_AddVMAbcFileWeak {
// src: PC_PDB_2019 0x14207f6b0
// Scaleform::GFx::AS3::VM::AddVMAbcFileWeak — append an ABC file to the VM's weak list,
// unless the VM is being torn down.

// Scaleform::ArrayDataBase<...>::Reserve, bound at 0x1420c8190.
// this (the array) arrives in rcx, the new capacity hint in rdx, the requested count in r8.
void Scaleform_ArrayDataBase_Reserve_VMAbcFile(void* self, const void* p, size_t n);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class VMAbcFile;

// Minimal stand-in for Scaleform::ArrayLH_POD<VMAbcFile*,329,ArrayDefaultPolicy>.
struct AbcFileArray {
    VMAbcFile** data;   // +0
    size_t size;        // +8
    size_t capacity;    // +0x10
};

class VM {
    char pad0[9];
public:
    bool InDestructor;                  // +9
private:
    char pad1[0x2b8 - 10];
public:
    AbcFileArray VMAbcFilesWeak;        // +0x2b8

    void AddVMAbcFileWeak(VMAbcFile* f);
};

void VM::AddVMAbcFileWeak(VMAbcFile* f)
{
    if (InDestructor)
        return;

    AbcFileArray& a = VMAbcFilesWeak;
    size_t oldSize = a.size;
    size_t newSize = oldSize + 1;
    if (newSize < oldSize)                 // size + 1 wrapped around
    {
        if (newSize < (a.capacity >> 1))
            Scaleform_ArrayDataBase_Reserve_VMAbcFile(&a, &a, newSize);
    }
    else
    {
        if (newSize > a.capacity)          // grow by 25% when full
            Scaleform_ArrayDataBase_Reserve_VMAbcFile(&a, &a, newSize + newSize / 4);
    }
    a.size = newSize;
    a.data[newSize - 1] = f;
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VM_AddVMAbcFileWeak

// @f4 0x14207f730  Scaleform/gfx/as3/as3_gc.cpp:119
namespace ns_Scaleform_GFx_AS3_ASRefCountCollector_AdvanceFrame {
namespace Scaleform {
class RefCountVImpl {
public:
  void AddRef();
  void Release();
};
class AmpStats : public RefCountVImpl {};
template <class T> struct Ptr {
  T *pObject;
  Ptr(T *p) throw() {
    if (p)
      p->AddRef();
    pObject = p;
  }
  ~Ptr() {
    if (pObject)
      pObject->Release();
  }
};
namespace GFx {
namespace AS3 {
template <int Stat> class RefCountCollector {
  unsigned char collectorState[168];

public:
  struct Stats {
    Ptr<AmpStats> AdvanceStats;
    unsigned RootsNumber, RootsFreedTotal, ObjectsIteratedNumber,
        ObjectsFreedTotal, GensNumber;
    explicit Stats(AmpStats *stats) throw() : AdvanceStats(stats) {
      RootsNumber = RootsFreedTotal = ObjectsIteratedNumber =
          ObjectsFreedTotal = GensNumber = 0;
    }
  };
  unsigned __int64 GetRootsCount(unsigned) const;
  bool Collect(unsigned, bool, Stats *) throw();
};
class ASRefCountCollector : public RefCountCollector<328> {
  unsigned FrameCnt, MaxRootCount, PeakRootCount, LastRootCount,
      LastCollectedRoots, LastPeakRootCount;
  unsigned TotalFramesCount, LastCollectionFrameNum, PresetMaxRootCount,
      MaxFramesBetweenCollections;
  unsigned RunsCnt, RunsToUpgradeGen, RunsToCollectYoung, RunsToCollectOld,
      CollectionScheduledFlags;
  unsigned char SuspendCnt;

public:
  void AdvanceFrame(unsigned *, unsigned *, AmpStats *);
};

// src: PC_PDB_2019 0x14207f730
void ASRefCountCollector::AdvanceFrame(unsigned *movieFrameCnt,
                                       unsigned *movieLastCollectFrame,
                                       AmpStats *ampStats) {
  if (*movieLastCollectFrame != LastCollectionFrameNum) {
    *movieLastCollectFrame = LastCollectionFrameNum;
    *movieFrameCnt = 1;
    return;
  }
  unsigned frame = FrameCnt;
  if (*movieFrameCnt < frame) {
    ++*movieFrameCnt;
    return;
  }
  unsigned generation = 0;
  bool upgrade = false;
  if (RunsCnt) {
    if (RunsCnt % RunsToCollectOld == 0)
      generation = 2;
    else if (RunsCnt % RunsToCollectYoung == 0)
      generation = 1;
    if (RunsCnt % RunsToUpgradeGen == 0)
      upgrade = true;
  }
  unsigned roots = static_cast<unsigned>(GetRootsCount(generation));
  ++TotalFramesCount;
  FrameCnt = ++frame;
  PeakRootCount = roots < PeakRootCount ? PeakRootCount : roots;
  if (SuspendCnt <= 0 && ((PresetMaxRootCount && roots > MaxRootCount) ||
                          (MaxFramesBetweenCollections &&
                           FrameCnt >= MaxFramesBetweenCollections &&
                           roots > PresetMaxRootCount))) {
    Stats stats(ampStats);
    Collect(generation, upgrade, &stats);
    ++RunsCnt;
    if (stats.RootsFreedTotal > PresetMaxRootCount) {
      PeakRootCount = roots;
      MaxRootCount = PresetMaxRootCount;
    }
    if (roots > stats.RootsFreedTotal) {
      unsigned remaining = roots - stats.RootsFreedTotal;
      MaxRootCount = remaining < MaxRootCount ? MaxRootCount : remaining;
    }
    unsigned threshold = static_cast<unsigned>(0.7 * MaxRootCount);
    if (PeakRootCount < threshold)
      MaxRootCount = threshold;
    LastPeakRootCount = PeakRootCount;
    LastCollectionFrameNum = TotalFramesCount;
    FrameCnt = 0;
    LastCollectedRoots = stats.RootsFreedTotal;
  }
  LastRootCount = roots;
  *movieFrameCnt = FrameCnt;
  *movieLastCollectFrame = LastCollectionFrameNum;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ASRefCountCollector_AdvanceFrame

// @f4 0x14207fa60  Scaleform/gfx/GFx_DisplayObject.h:564
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_DisplayObjectBase_AdvanceFrame() {
}

// @f4 0x14207fa70  Scaleform/gfx/as3/as3_avmstage.cpp:69
namespace ns_Scaleform_GFx_AS3_FrameCounter_AdvanceFrame {
struct VM
{
    uint8_t pad0[0xa8];
    uint8_t bExecuting;
};

struct MovieRoot
{
    uint8_t pad0[0x48];
    VM* pVM;
    uint8_t pad50[0x328];
    uint32_t actionQueueCount;
};

struct MovieImpl
{
    uint8_t pad0[0x18];
    MovieRoot* pMovieRoot;
};

struct ASMovieRootBase
{
    uint8_t pad0[0x10];
    MovieImpl* pMovieImpl;
};

struct FrameCounter
{
    uint8_t pad0[0x20];
    ASMovieRootBase* pRoot;

    void AdvanceFrame(bool nextFrame, float framePos);
};

extern "C" int Scaleform_GFx_AS3_VM_ExecuteCode(VM*, uint32_t);
extern "C" void Scaleform_GFx_AS3_MovieRoot_ExecuteActionQueue(MovieRoot*, int);
extern "C" void Scaleform_GFx_AS3_FrameCounter_QueueFrameActions(FrameCounter*);
extern "C" void Scaleform_GFx_AS3_MovieRoot_RequeueActionQueue(MovieRoot*, int, int);

void FrameCounter::AdvanceFrame(bool nextFrame, float framePos)
{
    MovieRoot* pMovieRoot = pRoot->pMovieImpl->pMovieRoot;
    if (!nextFrame)
        return;

    if (pMovieRoot->actionQueueCount != 0)
    {
        Scaleform_GFx_AS3_VM_ExecuteCode(pMovieRoot->pVM, pMovieRoot->actionQueueCount);
        if (pMovieRoot->pVM->bExecuting != 0)
            pMovieRoot->pVM->bExecuting = 0;
        pMovieRoot->actionQueueCount = 0;
    }

    Scaleform_GFx_AS3_MovieRoot_ExecuteActionQueue(pMovieRoot, 0);
    Scaleform_GFx_AS3_MovieRoot_ExecuteActionQueue(pMovieRoot, 1);
    Scaleform_GFx_AS3_FrameCounter_QueueFrameActions(this);
    Scaleform_GFx_AS3_MovieRoot_RequeueActionQueue(pMovieRoot, 6, 6 - 3);
}
}   // namespace ns_Scaleform_GFx_AS3_FrameCounter_AdvanceFrame

// @f4 0x14207fcf0  Scaleform/kernel/sf_allocator.h:200
namespace ns_Scaleform_AllocatorBaseDH_2_Alloc {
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
    virtual void unk50(void* arg, int* value);
};

void Scaleform_AllocatorBaseDH_2_Alloc(MemoryHeap* object, void* size)
{
    int value = 2;
    object->unk50(size, &value);
}
}   // namespace ns_Scaleform_AllocatorBaseDH_2_Alloc

// @f4 0x14207fd10  Scaleform/kernel/sf_allocator.h:200
namespace ns_Scaleform_AllocatorBaseDH_327_Alloc {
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
    virtual void unk50(void* arg, uint32_t* value);
};

void Scaleform_AllocatorBaseDH_327_Alloc(MemoryHeap* handler, void* size)
{
    uint32_t value = 0x147;
    handler->unk50(size, &value);
}
}   // namespace ns_Scaleform_AllocatorBaseDH_327_Alloc

// @f4 0x14207fd30  Scaleform/kernel/sf_allocator.h:200
namespace ns_Scaleform_AllocatorBaseDH_328_Alloc {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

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
    virtual void* unknown050(uint64_t size, const uint32_t& allocatorId);
};

void* Scaleform_AllocatorBaseDH_328_Alloc(const void* pheap, uint64_t size, const char* source, uint32_t line)
{
    return ((MemoryHeap*)pheap)->unknown050(size, 328);
}
}   // namespace ns_Scaleform_AllocatorBaseDH_328_Alloc

// @f4 0x14207fd50  Scaleform/kernel/sf_allocator.h:200
namespace ns_Scaleform_AllocatorBaseDH_329_Alloc {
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
    virtual void unk50(void* arg, int* value);
};

void Scaleform_AllocatorBaseDH_329_Alloc(MemoryHeap* handler, void* size)
{
    int value = 0x149;
    handler->unk50(size, &value);
}
}   // namespace ns_Scaleform_AllocatorBaseDH_329_Alloc

// @f4 0x14207fd70  Scaleform/kernel/sf_allocator.h:200
namespace ns_Scaleform_AllocatorBaseDH_341_Alloc {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class MemoryHeap
{
public:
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
    virtual void* unknown050(uint64_t size, const uint32_t& alignment, uint32_t flags);
};

void* Scaleform_AllocatorBaseDH_341_Alloc(MemoryHeap* pheap, uint64_t size, const char* source, uint32_t flags)
{
    return pheap->unknown050(size, 341, flags);
}
}   // namespace ns_Scaleform_AllocatorBaseDH_341_Alloc

// @f4 0x14207fdc0  Scaleform/kernel/sf_allocator.h:154
namespace ns_Scaleform_AllocatorBaseLH_323_Alloc {
struct Parameters
{
    uint32_t value;
    uint8_t unknown004[0x0c];
};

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
    virtual void Free();
    virtual void unknown068();
    virtual void unknown070(void* object, void* source, const Parameters& parameters);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_AllocatorBaseLH_323_Alloc(void* pheapAddr, void* size)
{
    Parameters parameters;
    parameters.value = 0x143;
    Scaleform_Memory_pGlobalHeap->unknown070(pheapAddr, size, parameters);
}
}   // namespace ns_Scaleform_AllocatorBaseLH_323_Alloc

// @f4 0x14207fe50  Scaleform/kernel/sf_allocator.h:154
namespace ns_Scaleform_AllocatorBaseLH_329_Alloc {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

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
    virtual void Free();
    virtual void unknown068();
    virtual void* unknown070(const void* pheapAddr, uint64_t size, const uint32_t* allocatorId);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void* Scaleform_AllocatorBaseLH_329_Alloc(const void* pheapAddr, uint64_t size, const char* file, unsigned int line)
{
    uint32_t allocatorId = 329;
    return Scaleform_Memory_pGlobalHeap->unknown070(pheapAddr, size, &allocatorId);
}
}   // namespace ns_Scaleform_AllocatorBaseLH_329_Alloc

// @f4 0x14207fe80  Scaleform/kernel/sf_allocator.h:154
namespace ns_Scaleform_AllocatorBaseLH_331_Alloc {
struct Info
{
    uint32_t unknown000;
    uint8_t unknown004[0xc];
};

class MemoryHeap
{
public:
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
    virtual void Free();
    virtual void unknown068();
    virtual void unknown070(void* object, void* context, const Info& info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_AllocatorBaseLH_331_Alloc(void* pheapAddr, void* size)
{
    Info info;
    info.unknown000 = 0x14b;
    Scaleform_Memory_pGlobalHeap->unknown070(pheapAddr, size, info);
}
}   // namespace ns_Scaleform_AllocatorBaseLH_331_Alloc

// @f4 0x14207feb0  Scaleform/kernel/sf_allocator.h:154
namespace ns_Scaleform_AllocatorBaseLH_332_Alloc {
// src: PC_PDB_2019 0x14207feb0

extern void* Scaleform_Memory_pGlobalHeap;

struct AllocRequest
{
    unsigned int m_heapId;  // 333 = 0x14c
};

// Scaleform's heap interface: the allocation virtual is slot 14 of the vtable.
struct MemoryHeap
{
    virtual void* m_virtual00();
    virtual void* m_virtual01();
    virtual void* m_virtual02();
    virtual void* m_virtual03();
    virtual void* m_virtual04();
    virtual void* m_virtual05();
    virtual void* m_virtual06();
    virtual void* m_virtual07();
    virtual void* m_virtual08();
    virtual void* m_virtual09();
    virtual void* m_virtual10();
    virtual void* m_virtual11();
    virtual void* m_virtual12();
    virtual void* m_virtual13();
    virtual void* Allocate(const void* pheapAddr, unsigned __int64 size, AllocRequest* request);
};

namespace Scaleform {
namespace AllocatorBaseLH333 {

// Scaleform's fixed-heap allocator forwards to the global heap interface's allocation virtual.
// src: PC_PDB_2019 0x14207feb0
void* Alloc(const void* pheapAddr, unsigned __int64 size, const char*, unsigned int)
{
    AllocRequest request;
    request.m_heapId = 0x14c;
    return ((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->Allocate(pheapAddr, size, &request);
}

} // namespace AllocatorBaseLH333
} // namespace Scaleform
}   // namespace ns_Scaleform_AllocatorBaseLH_332_Alloc

// @f4 0x14207ff10  Scaleform/kernel/sf_allocator.h:154
namespace ns_Scaleform_AllocatorBaseLH_338_Alloc {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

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
    virtual void* unknown070(const void* heap, uint64_t size, const uint32_t* heapId);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void* Scaleform_AllocatorBaseLH_338_Alloc(const void* pheapAddr, uint64_t size, const char* source, uint32_t line)
{
    uint32_t heapId = 0x152;
    return Scaleform_Memory_pGlobalHeap->unknown070(pheapAddr, size, &heapId);
}
}   // namespace ns_Scaleform_AllocatorBaseLH_338_Alloc

// @f4 0x14207ff40  Scaleform/kernel/sf_allocator.h:154
namespace ns_Scaleform_AllocatorBaseLH_340_Alloc {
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70(void* arg, void* data, uint32_t* code);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_AllocatorBaseLH_340_Alloc(void* pheapAddr, void* size)
{
    uint32_t code[4];
    MemoryHeap* manager = Scaleform_Memory_pGlobalHeap;
    code[0] = 0x154;
    manager->unk70(pheapAddr, size, code);
}
}   // namespace ns_Scaleform_AllocatorBaseLH_340_Alloc

// @f4 0x14207ff70  Scaleform/kernel/sf_stackmempool.h:99
namespace ns_Scaleform_StackMemPool_512_8_Scaleform_MemPoolImmediateFree_Alloc {
namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
namespace Scaleform {
class MemoryHeap {
public:
    void** vtable;
    void* Alloc(uint64_t size, uint64_t alignment, const void* info) {
        typedef void* (*AlignedAlloc)(MemoryHeap*, uint64_t, uint64_t, const void*);
        return reinterpret_cast<AlignedAlloc>(vtable[9])(this, size, alignment, info);
    }
};

struct MemPoolImmediateFree {
    MemoryHeap* pHeap;
    void* Alloc(uint64_t size) {
        if (pHeap) return pHeap->Alloc(size, 8, 0);
        return ns_Scaleform_StackMemPool_512_8_Scaleform_MemPoolImmediateFree_Alloc::Scaleform_Memory_pGlobalHeap->Alloc(size, 8, 0);
    }
};
template<int PoolSize, int Alignment, class Policy> class StackMemPool : public Policy {
public:
    char Buff[PoolSize];
    char* BuffPtr;
    uint64_t BuffSize;
    void* Alloc(uint64_t nbytes);
};
// src: PC_PDB_2019 0x14207ff70
template<> void* StackMemPool<512, 8, MemPoolImmediateFree>::Alloc(uint64_t nbytes) {
    if (nbytes <= BuffSize) {
        char* result = BuffPtr;
        --nbytes;
        nbytes += reinterpret_cast<uintptr_t>(BuffPtr);
        nbytes &= ~uintptr_t(7);
        nbytes += 8;
        BuffPtr = reinterpret_cast<char*>(nbytes);
        uint64_t used = BuffPtr - Buff;
        uint64_t remaining = sizeof(Buff);
        if (used < sizeof(Buff))
            remaining -= used;
        else
            remaining = 0;
        BuffSize = remaining;
        return result;
    }
    return MemPoolImmediateFree::Alloc(nbytes);
}
}


}   // namespace ns_Scaleform_StackMemPool_512_8_Scaleform_MemPoolImmediateFree_Alloc

// @f4 0x14207ffe0  Scaleform/render/render_containers.h:98
namespace ns_Scaleform_Render_LinearHeap_Alloc {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef size_t UPInt;
    typedef __int64 SPInt;

    struct AllocInfo;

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
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

    namespace Render
    {
        class LinearHeap
        {
        public:
            struct PageType
            {
                UByte* pStart;
                UByte* pEnd;
                UByte* pFree;
            };

            void* Alloc(UPInt size);

        private:
            void* allocFromLastPage(UPInt size);

        public:

            MemoryHeap* pHeap;
            UPInt Granularity;
            PageType* pPagePool;
            PageType* pLastPage;
            UPInt MaxPages;
        };
    }
}

// Allocates size bytes (8-aligned) from the current page, starting a new page (and growing the page table) when needed.
// src: PC_PDB_2019 0x14207ffe0
void* Scaleform::Render::LinearHeap::Alloc(UPInt size)
{
    size = (size + 7) & ~UPInt(7);
    if (pLastPage)
    {
        void* ptr = allocFromLastPage(size);
        if (ptr)
            return ptr;
        ++pLastPage;
    }
    else
    {
        pPagePool = static_cast<PageType*>(pHeap->Alloc(sizeof(PageType) * 64));
        pLastPage = pPagePool;
        memset(pPagePool, 0, sizeof(PageType) * 64);
        MaxPages = 64;
    }

    SPInt numPages = pLastPage - pPagePool;
    if (numPages >= SPInt(MaxPages))
    {
        PageType* newPool = static_cast<PageType*>(pHeap->Alloc(sizeof(PageType) * MaxPages * 2));
        memcpy(newPool, pPagePool, sizeof(PageType) * MaxPages);
        memset(newPool + MaxPages, 0, sizeof(PageType) * MaxPages);
        pHeap->Free(pPagePool);
        pPagePool = newPool;
        MaxPages *= 2;
        pLastPage = pPagePool + numPages;
    }
    return allocFromLastPage(size);
}
}   // namespace ns_Scaleform_Render_LinearHeap_Alloc

// @f4 0x142080150  Scaleform/gfx/as3/as3_traits.cpp:247
namespace ns_Scaleform_GFx_AS3_Traits_Alloc {
struct Traits;
struct Object2;
struct MemoryHeap;

struct Traits
{
    uint8_t pad0[0x68];
    int m68; // +0x68
    uint8_t pad6c[0x14];
    Object2* m80; // +0x80
    void Alloc();
};

struct Object2
{
    uint8_t pad0[0x30];
    MemoryHeap* m30; // +0x30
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
    virtual void vf10(int, void*);
};


void Traits::Alloc()
{
    int ainfo;
    Object2* value = m80;
    int value2 = m68;
    ainfo = 0x151;
    value->m30->vf10(value2, &ainfo);
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_Alloc

// @f4 0x1420801d0  Scaleform/gfx/as3/as3_valuestack.cpp:347
namespace ns_Scaleform_GFx_AS3_ValueRegisterFile_AllocPage {
namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned __int64 UPInt;
struct AllocInfo;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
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

namespace Alg {
template <class T> inline T Max(const T a, const T b) { return (a < b) ? b : a; }
}

namespace GFx { namespace AS3 {

class Value
{
public:
    char data[0x20];
};

class VRFBase
{
public:
    char pad00[0x10];
};

class ValueRegisterFile : public VRFBase
{
public:
    struct Page
    {
        UInt16 CurrPos;
        UInt16 PageSize;
        UInt16 ReservedNum;
        Value* pCurrent;
        Page* pNext;
        Page* pPrev;
        Value Values[1];
    };

private:
    Page* AllocPage(UInt16 pageSize);

public:
    UInt16 MaxReservedPageSize;
    UInt16 MaxAllocatedPageSize;
    Page* pCurrentPage;
    Page* pReserved;
};

}}
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace GFx { namespace AS3 {

// src: PC_PDB_2019 0x1420801d0
ValueRegisterFile::Page* ValueRegisterFile::AllocPage(UInt16 pageSize)
{
    if (pageSize > MaxAllocatedPageSize)
        MaxAllocatedPageSize = ((pageSize + 64) / 64) * 64;
    else
        MaxAllocatedPageSize = Alg::Max<UInt16>(64, MaxAllocatedPageSize);
    const UInt16 size = MaxAllocatedPageSize;
    Page* page = (Page*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(Page) + sizeof(Value) * (size - 1) + sizeof(UInt16) * size);
    page->PageSize = size;
    page->ReservedNum = 0;
    page->CurrPos = 0;
    page->pCurrent = 0;
    return page;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_ValueRegisterFile_AllocPage

// @f4 0x142080250  Scaleform/gfx/as3/as3_valuestack.cpp:180
namespace ns_Scaleform_GFx_AS3_ValueStack_AllocPage {
namespace Scaleform
{
    class AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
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
        virtual void* AllocAutoHeap(const void* apAddress, size_t auiSize, const AllocInfo* apInfo);
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                uint32_t Flags;
                void* Bonus;
                void* value[2];
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pReserved;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page
                {
                    unsigned short ReservationNum;
                    unsigned short PageSize;
                    Value* pFirst;
                    Value* pCurrent;
                    Page* pNext;
                    Page* pPrev;
                    Value Values[1];
                };

                Page* pCurrentPage;
                Page* pReserved;

            private:
                Page* AllocPage(unsigned short pageSize);
            };
        }
    }
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142080250
ValueStack::Page* ValueStack::AllocPage(unsigned short pageSize)
{
    unsigned short size = 64;
    if (size < pageSize)
        size = pageSize;
    Page* page = static_cast<Page*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(Page) + sizeof(Value) * (size - 1), 0));
    page->PageSize = size;
    page->ReservationNum = 0;
    return page;
}
}   // namespace ns_Scaleform_GFx_AS3_ValueStack_AllocPage

// @f4 0x142080360  Scaleform/kernel/sf_array.h:256
namespace ns_Scaleform_ArrayData_Append_Abc {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace GFx { namespace AS3 { namespace Abc
    {
        class MethodBodyInfo
        {
        public:
            class ExceptionInfo
            {
            public:
                unsigned long from;
                unsigned long to;
                unsigned long target;
                unsigned long exc_type_ind;
                unsigned long var_name_ind;
            };
        };
    } } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void ConstructArray(void* p, UPInt count, const T* source)
        {
            memcpy(p, source, count * sizeof(T));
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

        // src: PC_PDB_2019 0x142080360
        void Append(const T other[], UPInt count)
        {
            if (count)
            {
                UPInt size = this->Size;
                BaseType::ResizeNoConstruct(this, size + count);
                Allocator::ConstructArray(this->Data + size, count, other);
            }
        }
    };

    typedef GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo ExceptionInfo;
    template void ArrayData<ExceptionInfo, AllocatorLH_POD<ExceptionInfo, 338>, ArrayDefaultPolicy>::Append(const ExceptionInfo other[], UPInt count);
}
}   // namespace ns_Scaleform_ArrayData_Append_Abc

// @f4 0x142080400  Scaleform/kernel/sf_array.h:256
extern void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray(uint64_t, uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_331(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_Append_Value(int64_t *self,uint64_t other,int64_t count)
{
  int64_t value1;

  if (count != 0) {
    value1 = self[1];
    Scaleform_ArrayDataBase_ResizeNoConstruct_Value_331((uint64_t)(self), (uint64_t)(self), (uint64_t)(count + value1));
    Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray((uint64_t)(value1 * 0x20 + *self), (uint64_t)(count), (uint64_t)(other));
  }
  return;
}

// @f4 0x142080500  Scaleform/kernel/sf_array.h:320
extern void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray(uint64_t, uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayDataDH_Append_AS3(int64_t *self,uint64_t other,int64_t count)
{
  int64_t value1;

  if (count != 0) {
    value1 = self[1];
    Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH((uint64_t)(self), (uint64_t)(self[3]), (uint64_t)(count + value1));
    Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray((uint64_t)(value1 * 0x20 + *self), (uint64_t)(count), (uint64_t)(other));
  }
  return;
}

// @f4 0x142080610  Scaleform/render/Render_Matrix2x4.h:645
namespace ns_Scaleform_Render_Matrix2x4_float_AppendScaling {
struct Object {
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
};

Object* Scaleform_Render_Matrix2x4_float_AppendScaling(Object* matrix, float sx, float sy)
{
    matrix->m00 *= sx;
    matrix->m01 *= sx;
    matrix->m02 *= sx;
    matrix->m03 *= sx;
    matrix->m10 *= sy;
    matrix->m11 *= sy;
    matrix->m12 *= sy;
    matrix->m13 *= sy;
    return matrix;
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_AppendScaling

// @f4 0x142080680  Scaleform/render/Render_Matrix2x4.h:703
int64_t Scaleform_Render_Matrix2x4_float_AppendTranslation(int64_t self,float dx,float dy)
{
  *(float *)(self + 0xc) = dx + *(float *)(self + 0xc);
  *(float *)(self + 0x1c) = dy + *(float *)(self + 0x1c);
  return self;
}

// @f4 0x1420806a0  Scaleform/gfx/as3/as3_object.cpp:2104
namespace ns_Scaleform_GFx_AS3_Class_ApplyTypeArgs {
// src: PC_PDB_2019 0x1420806a0
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Class {
public:
    virtual class Scaleform::GFx::AS3::Class & ApplyTypeArgs(unsigned int, class Scaleform::GFx::AS3::Value const *);
};
}
}
}

class Scaleform::GFx::AS3::Class & Scaleform::GFx::AS3::Class::ApplyTypeArgs(unsigned int, class Scaleform::GFx::AS3::Value const *)
{
    return *this;
}
}   // namespace ns_Scaleform_GFx_AS3_Class_ApplyTypeArgs

// @f4 0x1420806b0  Scaleform/gfx/as3/obj/as3_obj_xmllist.h:114
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_Apppend_XML {

struct XML {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint32_t RefCount;
};

struct ItemArray {
    XML** items;
    uint64_t count;
};

struct XMLList {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    uint64_t TargetObject;
    uint64_t TargetProperty;
    uint64_t TargetNamespace;
    ItemArray List;
    void Apppend(XML* object);
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_Instances_fl_XML(ItemArray* array, ItemArray* array2, uint64_t minCount);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);

void XMLList::Apppend(XML* v)
{
    if (v != 0) {
        v->RefCount = (v->RefCount + 1) & 0x8fbfffff;
    }

    uint64_t minCount = List.count + 1;
    ItemArray* array = &List;
    Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_Instances_fl_XML(array, array, minCount);

    XML** slot = &array->items[array->count - 1];
    if (slot != 0) {
        *slot = v;
        if (v != 0) {
            v->RefCount = (v->RefCount + 1) & 0x8fbfffff;
        }
    }

    if (v != 0 && (reinterpret_cast<uintptr_t>(v) & 1) == 0) {
        uint32_t flags = v->RefCount;
        if ((flags & 0x3fffff) != 0) {
            v->RefCount = flags - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)v);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_Apppend_XML

// @f4 0x142080ce0  Scaleform/gfx/as3/as3_asstring.cpp:78
namespace ns_Scaleform_GFx_AS3_AsString_Abc {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Abc
{

enum NamespaceKind
{
    NS_Public = 0,
    NS_Protected = 1,
    NS_StaticProtected = 2,
    NS_Private = 3,
    NS_Explicit = 4,
    NS_PackageInternal = 5
};

}

// Text of a namespace kind; Scaleform::GFx::AS3::AsString uses it to print a namespace value.
const char* AsString(Abc::NamespaceKind kind)
{
    switch (kind)
    {
    case Abc::NS_Public:
        return "public";
    case Abc::NS_Protected:
        return "protected";
    case Abc::NS_StaticProtected:
        return "static protected";
    case Abc::NS_Private:
        return "private";
    case Abc::NS_Explicit:
        return "explicit";
    case Abc::NS_PackageInternal:
        return "package internal";
    }
    return "Invalid Namespace type";
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_AsString_Abc

// @f4 0x142080d50  Scaleform/gfx/as3/as3_vm.cpp:2155
namespace ns_Scaleform_GFx_AS3_VM_AsString {
struct Inner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;
};

struct Outer {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Inner inner;
};

struct Owner {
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    Holder* holder;
};

extern "C" void Scaleform_GFx_AS3_Value_Convert2String_ASString(void* self, void** out, void* arg);

void* Scaleform_GFx_AS3_VM_AsString(Outer* self, void** out, void* value)
{
    Owner* owner = (Owner*)self->unk10;
    Holder* holder = owner->holder;
    Inner* inner = &holder->inner;
    void* result;
    *out = inner;
    ++inner->refCount;
    Scaleform_GFx_AS3_Value_Convert2String_ASString(value, &result, out);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_AsString

// @f4 0x142080df0  Scaleform/kernel/sf_hash.h:220
namespace ns_Scaleform_HashSetBase_Assign_Ptr {
// src: PC_PDB_2019 0x142080df0
// Scaleform/GFx/AS3/AS3_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    struct NodeRef
    {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }

        const C* pFirst;
        const U* pSecond;
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return (pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    HashsetEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    template <class K>
    HashsetCachedNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    HashsetNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template <class K>
    HashsetNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    struct ConstIterator
    {
        const C& operator*() const { return pHash->E(Index).Value; }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        bool operator==(const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
                return true;
            else
                return (pHash == it.pHash) && (Index == it.Index);
        }
        bool operator!=(const ConstIterator& it) const { return !(*this == it); }

        bool IsEnd() const { return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask); }

        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const SelfType* h, SPInt index) : pHash(h), Index(index) {}

        const SelfType* pHash;
        SPInt Index;
    };

    void Clear();
    void CheckExpand(void* pheapAddr);

    bool IsEmpty() const { return pTable == 0 || pTable->EntryCount == 0; }
    UPInt GetSize() const { return pTable == 0 ? 0 : (UPInt)pTable->EntryCount; }

    void SetCapacity(void* pheapAddr, UPInt newSize)
    {
        UPInt newRawSize = (newSize * 5) / 4;
        if (newRawSize <= GetSize())
            return;
        setRawCapacity(pheapAddr, newRawSize);
    }

    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);

        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return ConstIterator(this, i0);
    }
    ConstIterator End() const { return ConstIterator(0, 0); }

    void Assign(void* pmemAddr, const SelfType& src);

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }
    const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        C* operator->() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }
}

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class ASStringNodePtrHashFunc
            {
            public:
                UPInt operator()(const Ptr<ASStringNode>& str) const { return str->HashFlags; }
            };
        }
    }
}

typedef Scaleform::HashNode<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, unsigned long, Scaleform::GFx::AS3::ASStringNodePtrHashFunc> NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, 333>,
                               Scaleform::HashsetNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::Assign(void* pmemAddr, const SelfType& src)
{
    Clear();
    if (src.IsEmpty() == false)
    {
        SetCapacity(pmemAddr, src.GetSize());

        ConstIterator it;
        for (it = src.Begin(); it != src.End(); ++it)
        {
            Add(pmemAddr, *it);
        }
    }
}
}   // namespace ns_Scaleform_HashSetBase_Assign_Ptr

// @f4 0x142080f20  Scaleform/gfx/GFx_PlayerImpl.h:482
namespace ns_Scaleform_GFx_MovieImpl_StickyVarNode_Assign {
struct RefTarget;

struct ASStringNode {
    uint64_t pData;
    uint64_t pManager;
    uint64_t pLower;
    int RefCount;
};

struct StickyVarNode {
    uint64_t unk00;
    ASStringNode* Name;
    uint64_t pNext;
    uint8_t Permanent;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget*);

void Scaleform_GFx_MovieImpl_StickyVarNode_Assign(StickyVarNode* dest, StickyVarNode* node)
{
    ASStringNode* incoming = node->Name;
    ++incoming->RefCount;

    ASStringNode* previous = dest->Name;
    if (--previous->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefTarget*)previous);

    dest->Name = incoming;
    dest->Permanent = node->Permanent;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_StickyVarNode_Assign

// @f4 0x142080f70  Scaleform/gfx/as3/as3_movieroot.h:664
namespace ns_Scaleform_GFx_AS3_MovieRoot_StickyVarNode_Assign {
struct RefTarget;

struct RefCounted
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct Item
{
    uint64_t unk00;
    RefCounted* ref;
    uint8_t unk10[8];
    uint8_t flag;
    uint8_t unk19[7];
    uint64_t unk20;
    uint64_t unk28;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget*);
void Scaleform_GFx_AS3_Value_Assign_AS3_All(void* dest, void* src);

void Scaleform_GFx_AS3_MovieRoot_StickyVarNode_Assign(Item* dest, Item* node)
{
    RefCounted* incoming = node->ref;
    ++incoming->refCount;

    RefCounted* previous = dest->ref;
    if (--previous->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefTarget*)previous);

    dest->ref = incoming;
    dest->flag = node->flag;
    Scaleform_GFx_AS3_Value_Assign_AS3_All(&dest->unk20, &node->unk20);
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_StickyVarNode_Assign

// @f4 0x142080fd0  Scaleform/gfx/as3/as3_value.cpp:224
namespace ns_Scaleform_GFx_AS3_Value_Assign_AS3_All {
namespace Scaleform {
struct MemoryHeap {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void Free(void* ptr); // +0x60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount; // +0x18
};

namespace AS3 {
struct RefCountBaseGC {
    char pad00[0x20];
    unsigned int RefCount; // +0x20

    void AddRef() {
        RefCount = (RefCount + 1) & 0x8FBFFFFFu;
    }
};

struct WeakProxy {
    unsigned int UseCount; // +0x00

    void Release() {
        if (--UseCount == 0) {
            Scaleform_Memory_pGlobalHeap->Free(this);
        }
    }
};

class Value {
public:
    unsigned int Flags; // +0x00
    unsigned int pad04;
    WeakProxy* VWeak;   // +0x08
    union {
        ASStringNode* VStr;
        RefCountBaseGC* VObj1;
        unsigned __int64 Raw10;
    }; // +0x10
    union {
        RefCountBaseGC* VObj2;
        unsigned __int64 Raw18;
    }; // +0x18

    int GetKind() const { return static_cast<int>(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

private:
    void ReleaseInternal();

public:
    void Assign(const Value& other);
};

void Value::Assign(const Value& other) {
    if (&other == this) {
        return;
    }
    if (IsRefCounted()) {
        if (IsWeakRef()) {
            VWeak->Release();
            VWeak = 0;
            Flags &= ~0x21Fu;
            Raw10 = 0;
            Raw18 = 0;
        } else {
            ReleaseInternal();
        }
    }
    _mm_prefetch(reinterpret_cast<const char*>(&other), _MM_HINT_T1);
    memcpy(this, &other, sizeof(Value));
    int k = GetKind();
    if (k > 9) {
        if (IsWeakRef()) {
            ++VWeak->UseCount;
            return;
        }
        switch (k) {
        case 10:
            ++VStr->RefCount;
            break;
        case 11: case 12: case 13: case 14: case 15:
            if (VObj1) VObj1->AddRef();
            break;
        case 16: case 17:
            if (VObj2) VObj2->AddRef();
            break;
        default:
            break;
        }
    }
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Assign_AS3_All

// @f4 0x1420810c0  Scaleform/gfx/as3/as3_value.cpp:247
namespace ns_Scaleform_GFx_AS3_Value_Assign_ASString {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace GFx
{

class ASStringManager;

struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    union
    {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

class ASString
{
public:
    ASStringNode* pNode;
};

namespace AS3
{
class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

class Value
{
public:
    void Assign(ASString const& v);

private:
    enum Kind
    {
        kString = 0xa,
        kStringStatic = 0xc,
        kLastPrimitive = 9
    };

    union Extra
    {
        unsigned long* counter;
        uint64_t bits;
    };

    union VU
    {
        VU() {}
        explicit VU(ASStringNode* p) : node(p) {}
        ASStringNode* node;
        volatile uint64_t words[2];
    };

    volatile unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x1420810c0
void Value::Assign(ASString const& v)
{
    const uint64_t zero = 0;
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & 0x1fu);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
        {
            unsigned long* counter = Bonus.counter;
            if (--*counter == 0)
                Scaleform_Memory_pGlobalHeap->Free(counter);
            Flags &= 0xfffffde0u;
            Bonus.bits = zero;
            value.words[0] = zero;
            value.words[1] = zero;
        }
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }

    if (v.pNode == reinterpret_cast<ASStringNode*>(reinterpret_cast<char*>(v.pNode->pManager) + 0x68))
    {
        VU scratch;
        const uint64_t tail = scratch.words[1];
        Flags &= 0xffffffecu;
        Flags |= kStringStatic;
        value.words[0] = 0;
        value.words[1] = tail;
    }
    else
    {
        Flags &= 0xffffffeau;
        Flags |= kString;
        value = VU(v.pNode);
        ++value.node->RefCount;
    }
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Assign_ASString

// @f4 0x142081180  Scaleform/gfx/as3/as3_value.cpp:281
namespace ns_Scaleform_GFx_AS3_Value_Assign_ASStringNode {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace GFx
{

class ASStringManager;

struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    union
    {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

namespace AS3
{
class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

class Value
{
public:
    void Assign(ASStringNode* v);

private:
    enum Kind
    {
        kString = 0xa,
        kStringStatic = 0xc,
        kLastPrimitive = 9
    };

    union Extra
    {
        unsigned long* counter;
        uint64_t bits;
    };

    union VU
    {
        explicit VU(ASStringNode* p) : node(p) {}
        ASStringNode* node;
        uint64_t words[2];
    };

    volatile unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x142081180
void Value::Assign(ASStringNode* v)
{
    const uint64_t zero = 0;
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & 0x1fu);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
        {
            unsigned long* counter = Bonus.counter;
            if (--*counter == 0)
                Scaleform_Memory_pGlobalHeap->Free(counter);
            Flags &= 0xfffffde0u;
            Bonus.bits = zero;
            value.words[0] = zero;
            value.words[1] = zero;
        }
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }

    value = VU(v);

    if (v)
    {
        if (v == reinterpret_cast<ASStringNode*>(reinterpret_cast<char*>(v->pManager) + 0x68))
        {
            value = VU(nullptr);
            Flags &= 0xffffffecu;
            Flags |= kStringStatic;
        }
        else
        {
            Flags &= 0xffffffeau;
            Flags |= kString;
            ++v->RefCount;
        }
    }
    else
    {
        Flags &= 0xffffffecu;
        Flags |= kStringStatic;
    }
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Assign_ASStringNode

// @f4 0x142081240  Scaleform/gfx/as3/as3_object.cpp:2180
namespace ns_Scaleform_GFx_AS3_Value_Assign_Class {
namespace Scaleform {
struct MemoryHeap {
    virtual void pad00() = 0;
    virtual void pad08() = 0;
    virtual void pad10() = 0;
    virtual void pad18() = 0;
    virtual void pad20() = 0;
    virtual void pad28() = 0;
    virtual void pad30() = 0;
    virtual void pad38() = 0;
    virtual void pad40() = 0;
    virtual void pad48() = 0;
    virtual void pad50() = 0;
    virtual void pad58() = 0;
    virtual void Free(void* ptr) = 0;
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct WeakProxy {
    unsigned int UseCount;
    void Release() {
        if (--UseCount == 0) {
            Scaleform_Memory_pGlobalHeap->Free(this);
        }
    }
};

struct RefCountBase {
    char pad00[0x20];
    unsigned int RefCount;

    void AddRef() {
        RefCount = (RefCount + 1) & 0x8FBFFFFFu;
    }
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kNamespace = 10,
        kObject = 13
    };

    struct VU {
        RefCountBase* VObj;
        void* VPad;
    };

    unsigned int Flags;
    unsigned int pad04;
    WeakProxy* VWeak;
    VU value;

private:
    void ReleaseInternal();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                VWeak->Release();
                VWeak = 0;
                value.VObj = 0;
                value.VPad = 0;
                Flags &= ~0x21Fu;
            } else {
                ReleaseInternal();
            }
        }
    }

    void AssignObject(RefCountBase* p);
};

void Value::AssignObject(RefCountBase* v) {
    Release();
    Flags = (Flags & ~0x1Fu) | kObject;
    VU u;
    u.VObj = v;
    value = u;
    if (v) {
        v->AddRef();
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Assign_Class

// @f4 0x1420812d0  Scaleform/gfx/as3/as3_object.cpp:2163
namespace ns_Scaleform_GFx_AS3_Value_Assign_Object {
// src: PC_PDB_2019 0x1420812d0
// Scaleform::GFx::AS3::Value::Assign(Object*) (Scaleform/GFx/AS3/AS3_All.cpp): releases the old value, then holds a
// counted reference to the object.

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

namespace GFx { namespace AS3 {

// src: Scaleform SDK (GASRefCountBase: the collector's count and flags at +0x20)
class GASRefCountBase
{
public:
    void AddRef()
    {
        RefCount = (RefCount + 1) & 0x8FBFFFFF;
    }

    char unk00[0x20];
    uint32_t RefCount;   // 20
};

// src: PC_PDB_2019 (AS3::Object, reduced)
class Object : public GASRefCountBase
{
};

class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value) throw();  // ReleaseInternal

// src: Scaleform SDK (AS3 weak proxy: reference count first)
struct WeakProxy
{
    int32_t RefCount;
};

// src: Scaleform SDK (AS3::Value: flags with the kind in the low 5 bits, then the value storage)
class Value
{
public:
    enum KindType { kObject = 12 };

    // src: Scaleform SDK (Value::VU, the two-word value storage)
    union VU
    {
        VU() {}
        VU(Object* v) { VS._1.VObj = v; }

        struct
        {
            union { Object* VObj; void* VPtr; } _1;
            union { void* VPtr; } _2;
        } VS;
    };

    void Assign(Object* v);

    void Release() throw()
    {
        if ((int)kind > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    void ReleaseWeakRef() throw()
    {
        WeakProxy* p = Bonus;
        if (--p->RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(p);
        Bonus = 0;
        value.VS._1.VPtr = 0;
        value.VS._2.VPtr = 0;
        kind = 0;
        weakRef = 0;
    }

    void SetKind(KindType k) { kind = k; }
    bool IsWeakRef() const { return weakRef != 0; }

    union
    {
        uint32_t Flags;  // 00
        struct
        {
            uint32_t kind : 5;
            uint32_t unknown : 4;
            uint32_t weakRef : 1;
        };
    };

    WeakProxy* Bonus;   // 08
    VU value;           // 10
};

void Value::Assign(Object* v)
{
    Release();
    SetKind(kObject);
    value = v;
    if (v)
        v->AddRef();
}

}}  // GFx::AS3

}  // Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Assign_Object

// @f4 0x142081360  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:501
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_AssignAS3Obj {
struct DisplayObject;
struct VMAppDomain;

struct RefCountBaseGC
{
    uint8_t pad0[0x20];
    uint32_t RefCount;
};

struct AvmDisplayObj
{
    uint64_t base;
    volatile uintptr_t pAS3CollectiblePtr;
    DisplayObject* pAS3RawPtr;
    void* pDispObj;
    const char* pClassName;
    VMAppDomain* AppDomain;
    uint8_t Flags;

    void AssignAS3Obj(DisplayObject* pas3obj);
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

void AvmDisplayObj::AssignAS3Obj(DisplayObject* pas3obj)
{
    pAS3RawPtr = pas3obj;
    uintptr_t oldPtr = pAS3CollectiblePtr;
    if (oldPtr != 0)
    {
        if ((oldPtr & 1) != 0)
        {
            pAS3CollectiblePtr = oldPtr - 1;
        }
        else
        {
            RefCountBaseGC* oldObj = (RefCountBaseGC*)oldPtr;
            uint32_t count = oldObj->RefCount;
            if ((count & 0x3fffff) != 0)
            {
                oldObj->RefCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(oldObj);
            }
        }
        pAS3CollectiblePtr = (uintptr_t)0;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_AssignAS3Obj

// @f4 0x1420813c0  Scaleform/gfx/GFx_ASString.h:535
namespace ns_Scaleform_GFx_ASString_AssignNode {
struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t RefCount;
};

struct ASString
{
    ASStringNode* target;
    void AssignNode(ASStringNode* incoming);
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* target);

void ASString::AssignNode(ASStringNode* pnode)
{
    ++pnode->RefCount;
    ASStringNode* previous = target;
    if (--previous->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(previous);
    target = pnode;
}
}   // namespace ns_Scaleform_GFx_ASString_AssignNode

// @f4 0x142081400  Scaleform/gfx/as3/as3_value.cpp:235
namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_AS3_All {
namespace Scaleform { namespace GFx { namespace AS3 {

struct WeakProxy
{
    unsigned RefCount;
};

struct VObject
{
    char pad[0x18];
    unsigned RefCount;
    char gap[4];
    unsigned Size;
};

struct Extra
{
    WeakProxy* pWeakProxy;
};

class Value
{
public:
    void AssignUnsafe(const Value& other);
    unsigned long Flags;
    Extra Bonus;
    VObject* str;
    VObject* obj;
};

// src: PC_PDB_2019 0x142081400
void Value::AssignUnsafe(const Value& other)
{
    if (&other != this)
    {
        _mm_prefetch((const char*)&other, _MM_HINT_T1);
        *this = other;
        unsigned long flags = Flags;
        int type = flags & 0x1f;
        if (type > 9)
        {
            if ((unsigned char)(flags >> 9) & 1)
            {
                ++Bonus.pWeakProxy->RefCount;
                return;
            }
            if (type != 10)
            {
                if (type <= 10)
                    return;
                VObject* node;
                if (type > 15)
                {
                    if (type > 17)
                        return;
                    node = obj;
                }
                else
                    node = str;
                if (node)
                {
                    node->Size = (node->Size + 1) & 0x8fbfffff;
                    return;
                }
            }
            else
                ++str->RefCount;
        }
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_AS3_All

// @f4 0x142081480  Scaleform/gfx/as3/as3_value.cpp:264
namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_ASString {
namespace Scaleform { namespace GFx {

struct ASStringManager
{
    char pad[0x68];
    char emptyNode[1];      // 0x68
};

class ASStringNode
{
public:
    char pad[8];
    ASStringManager* pManager;  // 0x08
    char pad2[0x8];
    unsigned int RefCount;      // 0x18
};

class ASString
{
public:
    ASStringNode* pNode;
};

namespace AS3 {

class Value
{
public:
    enum { kKindMask = 0x1f, kString = 10, kStringEmpty = 12 };

    union VU
    {
        bool BValue;
        double NValue;
        void* VObj[2];
    };

    void AssignUnsafe(const ASString& v);

    unsigned long Flags;
    void* Bonus;
    VU value;
};

// src: PC_PDB_2019 0x142081480
void Value::AssignUnsafe(const ASString& v)
{
    if ((char*)v.pNode == v.pNode->pManager->emptyNode)
    {
        Flags = (Flags & ~kKindMask) | kStringEmpty;
        VU t;
        t.VObj[0] = 0;
        value = t;
    }
    else
    {
        Flags = (Flags & ~kKindMask) | kString;
        VU t;
        t.VObj[0] = v.pNode;
        value = t;
        ++((ASStringNode*)value.VObj[0])->RefCount;
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_ASString

// @f4 0x1420814e0  Scaleform/gfx/as3/as3_value.cpp:306
namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_ASStringNode {
// src: Scaleform GFx 4.3.28 public source (GPL-3), Src/GFx/AS3/AS3_Value.h + AS3_Value.cpp (AssignUnsafe).
// Layouts from the PDB: Flags +0x00, Bonus +0x08, value +0x10 (16 bytes). ASStringNode's refcount is at +0x18, its manager at
// +0x08, and the manager's null-string node sits AT manager+0x68 (the game compares the node against that address).

struct ASStringManager;

struct ASStringNode {
    char pad_0x08[0x08];
    ASStringManager* pManager;      // +0x08
    char pad_0x10[0x08];            // +0x10
    unsigned int RefCount;          // +0x18

    bool IsNull() const;
    void AddRef() { ++RefCount; }
};

struct ASStringManager {
    char pad_0x68[0x68];            // the null-string node starts at +0x68
    ASStringNode NullNode;
};

inline bool ASStringNode::IsNull() const { return this == &pManager->NullNode; }

// The value union: assignment from a string node copies a 16-byte temporary (its upper half is not initialised by the
// constructor, which is why the game loads it from its own frame).
union VU {
    ASStringNode* VStr;
    long long raw[2];

    VU() {}
    VU(ASStringNode* p) { VStr = p; }
};

struct Value {
    unsigned int Flags;             // +0x00
    unsigned int pad_0x04;
    void* Bonus;                    // +0x08
    VU value;                       // +0x10

    void SetKind(unsigned int k) { Flags = (Flags & ~0x1Fu) | k; }
    void AssignUnsafe(ASStringNode* v);
};

void Value::AssignUnsafe(ASStringNode* v)
{
    value = v;
    if (v)
    {
        if (v->IsNull())
        {
            value = (ASStringNode*)0;
            SetKind(12);            // kObject
        }
        else
        {
            SetKind(10);            // kString
            v->AddRef();
        }
    }
    else
        SetKind(12);                // kObject
}
}   // namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_ASStringNode

// @f4 0x142081530  Scaleform/gfx/as3/as3_object.cpp:2189
namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_Class {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

struct Class
{
    uint8_t unknown000[0x20];
    uint32_t refCount;
};

struct VU
{
    Class* pClass;
    uint64_t data;
};

struct Value
{
    uint32_t Flags;
    uint8_t unknown004[4];
    uint8_t Bonus[8];
    VU value;
};

}
}
}

void Scaleform_GFx_AS3_Value_AssignUnsafe_Class(Scaleform::GFx::AS3::Value* object, Scaleform::GFx::AS3::Class* v)
{
    Scaleform::GFx::AS3::VU temp;
    temp.pClass = v;
    object->Flags &= 0xffffffed;
    object->Flags |= 0xd;
    object->value = temp;
    if (v != NULL)
    {
        v->refCount = (v->refCount + 1) & 0x8fbfffff;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_Class

// @f4 0x142081560  Scaleform/gfx/as3/as3_object.cpp:2172
namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_Object {
// src: PC_PDB_2019 0x142081560
namespace Scaleform { namespace GFx { namespace AS3 {

class GASRefCountBase
{
public:
    // Adds one reference, dropping the collector's mark bits.
    void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
protected:
    void*    unk00;
    void*    unk08;
    void*    unk10;
    void*    unk18;
    unsigned RefCount;
    unsigned unk24;
};

class Object : public GASRefCountBase
{
public:
    void*    pTraits;
    void*    DynAttrs;
    void*    pUserDataHolder;
};

class Value
{
public:
    struct Extra
    {
        void* unk00;
    };

    struct VU
    {
        explicit VU(Object* p) : VPtr(p) {}
        void*   VPtr;
        void*   unk08;
    };

    void AssignUnsafe(Object* v);

    unsigned Flags;
    Extra    Bonus;
    VU       value;
};

// Stores an object instance into this value without any bookkeeping.
void Value::AssignUnsafe(Object* v)
{
    Flags = (Flags & 0xFFFFFFEC) | 0x0C;
    value = VU(v);
    if (v)
        v->AddRef();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_Object

// @f4 0x1420823f0  Scaleform/gfx/as3/as3_avmdisplayobj.h:87
// Object that keeps a reference-counted pointer at 0x18; the leading fields are not known yet.
class RefPtrHandle {
public:
    void Scaleform_GFx_AS3_AvmDisplayObj_Bind(void* object);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Stores the object pointer without taking a reference.
void RefPtrHandle::Scaleform_GFx_AS3_AvmDisplayObj_Bind(void* object) {
    unk18 = object;
}

// @f4 0x142082400  Scaleform/gfx/as3/as3_slot.h:257
void Scaleform_GFx_AS3_SlotInfo_Bind(uint32_t *self,uint32_t dt,int offset)
{
  *self = *self & 0x3ff;
  *self = *self | (((offset << 5) | dt & 0x1f) << 10);
  return;
}

// @f4 0x142082420  Scaleform/gfx/as3/as3_movieroot.cpp:2910
namespace ns_Scaleform_GFx_AS3_MovieRoot_BroadcastGeolocationStatusEvent {
extern "C" void* memmove_2(void* dst, const void* src, size_t count);

namespace Scaleform {
class MemoryHeap;
}
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class MemoryHeap {
public:
    virtual void pad00() = 0;
    virtual void pad08() = 0;
    virtual void pad10() = 0;
    virtual void pad18() = 0;
    virtual void pad20() = 0;
    virtual void pad28() = 0;
    virtual void pad30() = 0;
    virtual void pad38() = 0;
    virtual void pad40() = 0;
    virtual void pad48() = 0;
    virtual void pad50() = 0;
    virtual void pad58() = 0;
    virtual void Free(void* ptr) = 0;
};

namespace GFx {

class EventId {
public:
    unsigned long Id;
    unsigned long WcharCode;
    unsigned long KeyCode;
    unsigned char AsciiCode;
    unsigned char pad0d[3];
    unsigned char RollOverCnt;
    char ControllerIndex;
    unsigned char KeysState;
    char MouseWheelDelta;
};

class DisplayObject;

namespace AS3 {
namespace Instances {
namespace fl_events {

class EventDispatcher {
public:
    bool Dispatch(const Scaleform::GFx::EventId& id, Scaleform::GFx::DisplayObject* target);
};

} // namespace fl_events

namespace fl_sensors {

class Geolocation : public fl_events::EventDispatcher {};

} // namespace fl_sensors
} // namespace Instances

class MovieRoot {
public:
    struct GeolocationArrayData {
        Instances::fl_sensors::Geolocation** Data;
        size_t Size;
        size_t Capacity;

        void RemoveAt(size_t index) {
            if (Size == 1) {
                if ((Capacity & ~size_t(1)) > 0) {
                    if (Data) {
                        Scaleform_Memory_pGlobalHeap->Free(Data);
                        Data = nullptr;
                    }
                    Capacity = 0;
                }
                Size = 0;
            } else {
                memmove_2(Data + index, Data + index + 1, (Size - index - 1) * sizeof(void*));
                --Size;
            }
        }
    };

    uint8_t pad0[0x480];
    GeolocationArrayData* GeolocationArray;

    virtual void BroadcastGeolocationStatusEvent(const Scaleform::GFx::EventId* id);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x142082420
void Scaleform::GFx::AS3::MovieRoot::BroadcastGeolocationStatusEvent(
    const Scaleform::GFx::EventId* id) {
    if (!GeolocationArray) {
        return;
    }

    for (intptr_t i = static_cast<intptr_t>(GeolocationArray->Size) - 1; i >= 0; --i) {
        if (!GeolocationArray->Data[i]) {
            GeolocationArray->RemoveAt(static_cast<size_t>(i));
        } else {
            GeolocationArray->Data[i]->Dispatch(*id, nullptr);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_BroadcastGeolocationStatusEvent

// @f4 0x142082530  Scaleform/gfx/as3/as3_tracer.cpp:9268
namespace ns_Scaleform_GFx_AS3_Tracer_CalcOpStackSize {
// src: PC_PDB_2019 0x142082530
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Abc {
namespace Code {
enum OpCode { op_newobject = 0x55 };

// Stack effect of each opcode (two bytes per opcode).
struct OpCodeInfo
{
    unsigned char           : 5;
    unsigned char pop       : 2;
    unsigned char           : 1;
    unsigned char push      : 2;
    unsigned char arg_count : 1;
    unsigned char multiname : 1;
    unsigned char           : 4;
};
} // namespace Code

// Multiname kinds whose namespace and/or name live on the operand stack.
enum MultinameKind
{
    MN_RTQName = 1, MN_RTQNameL = 5, MN_RTQNameA = 6,
    MN_MultinameL = 9, MN_RTQNameLA = 13, MN_MultinameLA = 14
};

struct Multiname
{
    int pad_0[3];
    MultinameKind Kind;
};

struct ConstPool
{
    char pad_0[0xb0];
    const Multiname* Multinames;
};
} // namespace Abc

struct VMAbcFile
{
    char pad_0[0x98];
    const Abc::ConstPool* ConstPool;
};

struct CallFrame
{
    char pad_0[0x28];
    VMAbcFile* pFile;
};

struct MethodInfo
{
    unsigned __int64 MaxStackSize;
};

namespace TR {
struct Block
{
    char pad_0[0x28];
    unsigned __int64 StackSize;
};
}

}}} // namespace Scaleform::GFx::AS3

extern const Scaleform::GFx::AS3::Abc::Code::OpCodeInfo Scaleform_GFx_AS3_Abc_Code_opcode_info[];

namespace Scaleform { namespace GFx { namespace AS3 {

class Tracer
{
public:
    void CalcOpStackSize(Abc::Code::OpCode opcode, unsigned __int64 arg1, unsigned __int64 arg2);

    void* vtable_FlashUI;
    void* FlashUI_data;
    bool Done;
    void* Heap;
    const CallFrame& CF;
    MethodInfo& MI;
    unsigned __int64 CurrOffset;
    unsigned __int64 BCode[2];
    const unsigned char* pCode;
    unsigned __int64 CodeEnd;
    unsigned __int64 PrintOffset;
    TR::Block* CurrBlock;
};

void Tracer::CalcOpStackSize(Abc::Code::OpCode opcode, unsigned __int64 arg1, unsigned __int64 arg2)
{
    const Abc::Code::OpCodeInfo& info = Scaleform_GFx_AS3_Abc_Code_opcode_info[opcode];
    int stack = -(int)info.pop;

    if (info.multiname)
    {
        switch (CF.pFile->ConstPool->Multinames[arg1].Kind)
        {
        case Abc::MN_RTQNameL:
        case Abc::MN_RTQNameLA:
            stack -= 2;
            break;
        case Abc::MN_RTQName:
        case Abc::MN_RTQNameA:
        case Abc::MN_MultinameL:
        case Abc::MN_MultinameLA:
            --stack;
            break;
        default:
            break;
        }
    }

    if (info.arg_count)
    {
        if (opcode == Abc::Code::op_newobject)
            stack -= (int)arg2 * 2;
        else
            stack -= (int)arg2;
    }

    TR::Block& block = *CurrBlock;
    block.StackSize += stack + info.push;
    MI.MaxStackSize = (block.StackSize < MI.MaxStackSize) ? MI.MaxStackSize : block.StackSize;
}

}}} // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Tracer_CalcOpStackSize

// @f4 0x142082860  Scaleform/gfx/as3/as3_object.cpp:2110
namespace ns_Scaleform_GFx_AS3_Class_Call {
struct Traits {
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
    virtual bool unk58(void* value) = 0;

    uint8_t unk08Pad[0x78];
    void* unk80;
};

struct Class {
    uint8_t unk00[0x28];
    Traits* target;
};

struct Counted {
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct Message {
    uint8_t unk00[8];
    Counted* counted;
};

extern uint8_t Scaleform_GFx_AS3_fl_TypeErrorTI;
extern uint8_t Scaleform_GFx_AS3_fl_RangeErrorTI;

extern "C" void* Scaleform_GFx_AS3_VM_Error_ctor(Message* message, uint32_t code, void* target);
extern "C" void Scaleform_GFx_AS3_VM_ThrowErrorInternal(void* target, void* result, const void* name);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(Counted* counted);

void Scaleform_GFx_AS3_Class_Call(Class* owner, void* arg2, void* arg3, unsigned int argc, void* argv)
{
    Message message;
    void* object;
    void* result;
    const void* name;

    if (argc == 1)
    {
        if (owner->target->unk58(argv))
            return;
        object = owner->target->unk80;
        result = Scaleform_GFx_AS3_VM_Error_ctor(&message, 0x40a, object);
        name = &Scaleform_GFx_AS3_fl_TypeErrorTI;
    }
    else
    {
        object = owner->target->unk80;
        result = Scaleform_GFx_AS3_VM_Error_ctor(&message, 0x458, object);
        name = &Scaleform_GFx_AS3_fl_RangeErrorTI;
    }

    Scaleform_GFx_AS3_VM_ThrowErrorInternal(object, result, name);

    Counted* counted = message.counted;
    if (--counted->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(counted);
}
}   // namespace ns_Scaleform_GFx_AS3_Class_Call

// @f4 0x1420828f0  Scaleform/gfx/as3/as3_object.cpp:2134
namespace ns_Scaleform_GFx_AS3_ClassCallConstruct_Call {
// src: PC_PDB_2019 0x1420828f0
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value;

// The class object of the AS3 runtime. Only the virtual table positions the
// construct entry needs are modelled.
class ClassCallConstruct
{
public:
    virtual void Call(Value const& callThis, Value& result, unsigned int argc,
                      Value const* const argv);
    virtual void Entry1();
    virtual void Entry2();
    virtual void Entry3();
    virtual void Entry4();
    virtual void Entry5();
    virtual void Entry6();
    virtual void Entry7();
    virtual void Entry8();
    virtual void Entry9();
    virtual void Entry10();
    virtual void Entry11();
    virtual void CallConstructEntry(Value& result, unsigned int argc, Value const* const argv, char isConstruct);

private:
    unsigned char unknown_00[0x50]; // 0x00: class state
};

// Constructs an instance: the result slot and the argument list are handed to
// the construct entry.
void ClassCallConstruct::Call(Value const& callThis, Value& result, unsigned int argc,
                              Value const* const argv)
{
    CallConstructEntry(result, argc, argv, 0);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ClassCallConstruct_Call

// @f4 0x142082910  Scaleform/gfx/as3/as3_object.cpp:1634
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Object_Call() {
}

// @f4 0x142082ac0  Scaleform/gfx/as3/as3_tracer.h:1786
namespace ns_Scaleform_GFx_AS3_TR_State_CanBeNull {
struct Node
{
    Node* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Node* unk20;
    Node* unk28;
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
    uint64_t value;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    Node* unk1f0;
    Node* unk1f8;
    Node* unk200;
    Node* unk208;
};

int Scaleform_GFx_AS3_TR_State_CanBeNull(Node* root, uint64_t tr)
{
    Node* first = root->unk00;
    Node* second = first->unk20;
    Node* third = second->unk28;
    Node* fourth = third->unk28;

    int matched;
    if (tr == fourth->unk200->value ||
        tr == fourth->unk208->value ||
        tr == fourth->unk1f8->value ||
        tr == fourth->unk1f0->value)
        matched = 1;
    else
        matched = 0;

    return (uint8_t)matched ? 0 : 2;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_CanBeNull

// @f4 0x142082b30  Scaleform/gfx/as3/as3_tracer.cpp:9448
namespace ns_Scaleform_GFx_AS3_Tracer_CanBeNull_Value {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Traits {
public:
    char pad00[0x70];
    struct {
        unsigned __int64 b0 : 5;
        unsigned __int64 IsClass : 1;
    } Flags;

    bool IsClassTraits() const { return Flags.IsClass != 0; }
};

namespace InstanceTraits {
class Traits : public AS3::Traits {};
}

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kClass = 8,
        kFunction = 9
    };

    enum TraceNullType {
        kNotNull = 0,
        kNull = 1,
        kCanBeNull = 2
    };

    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    Traits* VTraits;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
};

class VM {
public:
    char pad00[0x1D0];
    Traits* pTraitsA; // +0x1D0
    Traits* pTraitsB; // +0x1D8
    char pad1E0[0x90];
    Traits* pTraitsUndefined; // +0x270

    Traits& GetValueTraits(const Value& v) const;
};

struct VMHolder2 {
    char pad00[0x28];
    VM* pVM;
};

struct VMHolder1 {
    char pad00[0x28];
    VMHolder2* pH2;
};

class Tracer {
public:
    char pad00[0x20];
    VMHolder1* pH1; // +0x20

    VM* GetVM() const { return pH1->pH2->pVM; }

    Traits* GetTraits(const Value& v) const {
        Traits* tr;
        switch (v.GetKind()) {
        case Value::kUndefined:
            tr = GetVM()->pTraitsUndefined;
            break;
        case Value::kClass:
            tr = v.VTraits;
            break;
        case Value::kFunction:
            tr = v.VTraits;
            break;
        default:
            tr = &GetVM()->GetValueTraits(v);
            break;
        }
        if (tr) {
            VM* vm = GetVM();
            if (tr == vm->pTraitsA)
                return vm->pTraitsB;
        }
        return tr;
    }

    Value::TraceNullType CanBeNull(const InstanceTraits::Traits& tr) const;
    Value::TraceNullType LocalCanBeNull(const Value& v) const;
};

Value::TraceNullType Tracer::LocalCanBeNull(const Value& v) const {
    const Traits* tr;
    switch (v.GetKind()) {
    case Value::kUndefined:
        tr = GetVM()->pTraitsUndefined;
        break;
    case Value::kClass:
        tr = v.VTraits;
        break;
    case Value::kFunction:
        tr = v.VTraits;
        break;
    default:
        tr = &GetVM()->GetValueTraits(v);
        break;
    }
    if (tr) {
        VM* vm = GetVM();
        if (tr == vm->pTraitsA)
            tr = vm->pTraitsB;
    }
    if (!tr)
        return Value::kCanBeNull;
    if (tr->IsClassTraits())
        return Value::kNotNull;
    return CanBeNull(*static_cast<const InstanceTraits::Traits*>(tr));
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_CanBeNull_Value

// @f4 0x142082bd0  Scaleform/gfx/as3/as3_tracer.h:1437
namespace ns_Scaleform_GFx_AS3_Tracer_CanBeNull_InstanceTraits {
struct Ref;

// src: reasoned name
struct Slot {
    char unknown000[0xc8];
    Ref* ref;
};

// src: reasoned name
struct Holder {
    char unknown000[0x1f0];
    Slot* slot1f0;
    Slot* slot1f8;
    Slot* slot200;
    Slot* slot208;
};

// src: reasoned name
inline bool HasRef(Holder* holder, Ref* ref)
{
    return ref == holder->slot200->ref || ref == holder->slot208->ref
        || ref == holder->slot1f8->ref || ref == holder->slot1f0->ref;
}

// src: reasoned name
struct Inner {
    char unknown000[0x28];
    Holder* holder;
};

// src: reasoned name
struct Middle {
    char unknown000[0x28];
    Inner* inner;
};

// src: reasoned name
struct Tracer {
    char unknown000[0x20];
    Middle* middle;
    int32_t CanBeNull(Ref* ref);
};

// Returns 0 when the ref sits in one of the holder's four slots, else 2.
int32_t Tracer::CanBeNull(Ref* tr)
{
    return HasRef(middle->inner->holder, tr) ? 0 : 2;
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_CanBeNull_InstanceTraits

// @f4 0x142082c40  Scaleform/gfx/as3/as3_movieroot.h:198
void Scaleform_GFx_AS3_LoadQueueEntry_Cancel(int64_t self,int64_t e)
{
  if (((*(int64_t *)(self + 0x28) != 0) &&
      (*(int64_t *)(self + 0x28) == *(int64_t *)(e + 0x28))) ||
     ((*(int64_t *)(self + 0x30) != 0 &&
      (*(int64_t *)(self + 0x30) == *(int64_t *)(e + 0x30))))) {
    *(uint8_t *)(self + 0x25) = 1;
  }
  return;
}

// @f4 0x142082ed0  Scaleform/gfx/as3/as3_avmstage.cpp:42
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_GFx_AS3_FrameCounter_CheckAdvanceStatus()
{
    return 1;
}

// @f4 0x142082ee0  Scaleform/gfx/GFx_InteractiveObject.h:324
namespace ns_Scaleform_GFx_InteractiveObject_CheckAdvanceStatus {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_InteractiveObject_CheckAdvanceStatus();
};

int BGSActionData::Scaleform_GFx_InteractiveObject_CheckAdvanceStatus() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_CheckAdvanceStatus

// @f4 0x142082ef0  Scaleform/gfx/as3/as3_movieroot.cpp:307
namespace ns_Scaleform_GFx_AS3_MovieRoot_CheckAvm {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

struct State
{
    uint8_t pad00[0x18];
    unsigned char flag;
};

struct StateBag
{
    virtual void* Unknown0();
    virtual void* Unknown1();
    virtual void* Unknown2();
    virtual State* GetStateAddRef(unsigned int index);
};

struct MovieImplBase
{
    virtual void* Unknown();
    uint8_t pad08[8];
};

struct Heap
{
    virtual void* Unknown0();
    virtual void* Unknown1();
    virtual void* Unknown2();
    virtual void* Unknown3();
    virtual void* Unknown4();
    virtual void* Unknown5();
    virtual void* Unknown6();
    virtual void* Unknown7();
    virtual void* Unknown8();
    virtual void* Unknown9();
    virtual void* Alloc_2(unsigned int size, void* hint);
};

struct MovieImpl : MovieImplBase, StateBag
{
    uint8_t pad18[0x28];
    Heap* pHeap;
};

struct MemContext
{
    uint8_t pad00[0x20];
    void* asgc;
};

struct ASVM
{
    virtual void Destroy(unsigned int flags);
};

struct FlashUI
{
    uint8_t pad00[8];
};

struct BuiltinsMgr
{
    uint8_t pad00[8];
};

struct MovieRoot
{
    uint8_t pad00[0x10];
    MovieImpl* pMovieImpl;
    uint8_t pad18[0x10];
    FlashUI flashUI;
    unsigned int state;
    unsigned char needToCheck;
    uint8_t pad35[0xb];
    MemContext* memContext;
    ASVM* pAvm;
    unsigned char owner;
    uint8_t pad51[0x10f];
    BuiltinsMgr builtins;

    bool CheckAvm();
};

struct SelfHolder
{
    MovieRoot* root;
};

struct NextHolder
{
    ASVM* vm;
};

struct AllocHolder
{
    void* mem;
};

struct AddrPair
{
    void* flash;
    void* builtins;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void Scaleform_RefCountImpl_Release(void* obj);
void* Scaleform_GFx_AS3_ASVM_ctor(void* allocation, void* root, void* flashUI, void* builtins, void* asgc);
void Scaleform_GFx_AS3_VM_ExecuteCode(void* vm, unsigned int code);

// src: PC_PDB_2019 0x142082ef0
bool Scaleform::GFx::AS3::MovieRoot::CheckAvm()
{
    SelfHolder self;
    self.root = this;
    NextHolder holder;

    if (self.root->pAvm == nullptr)
    {
        State* addedState = self.root->pMovieImpl->GetStateAddRef(3);
        if (addedState != nullptr)
        {
            Scaleform_RefCountImpl_Release(addedState);
            self.root->needToCheck = (addedState->flag & 1) != 0;
        }
        else
        {
            self.root->needToCheck = false;
        }

        self.root->state = 3;

        AllocHolder alloc;
        alloc.mem = self.root->pMovieImpl->pHeap->Alloc_2(0x3c8, nullptr);
        if (alloc.mem != nullptr)
        {
            AddrPair pair;
            pair.flash = &self.root->flashUI;
            pair.builtins = &self.root->builtins;
            holder.vm = (ASVM*)Scaleform_GFx_AS3_ASVM_ctor(alloc.mem, self.root, pair.flash, pair.builtins, self.root->memContext->asgc);
        }
        else
            holder.vm = nullptr;

        ASVM* previous = self.root->pAvm;
        if (previous != holder.vm)
        {
            if (previous != nullptr && self.root->owner)
            {
                self.root->owner = false;
                previous->Destroy(1);
            }
            self.root->pAvm = holder.vm;
        }
        self.root->owner = holder.vm != nullptr;
        Scaleform_GFx_AS3_VM_ExecuteCode(self.root->pAvm, 1);
    }
    return self.root->pAvm != nullptr;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_CheckAvm

// @f4 0x142082fe0  Scaleform/gfx/GFx_Sprite.h:65
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AvmSpriteBase_CheckCandidateListLevel()
{
    return false;
}

// @f4 0x142082ff0  Scaleform/gfx/GFx_DisplayList.h:372
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_DisplayList_CheckConsistency() {
}

// @f4 0x142083000  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_AutoPtr {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_AutoPtr(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_AutoPtr(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_AutoPtr(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_AutoPtr(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_AutoPtr

// @f4 0x142083050  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_Function {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_Function(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_Function(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_Function(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_Function(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_Function

// @f4 0x1420830a0  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_int64 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_int64(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_int64(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_int64(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_int64(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_int64

// @f4 0x1420830f0  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_WeakProxy {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_WeakProxy(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_WeakProxy(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_WeakProxy(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_WeakProxy(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_WeakProxy

// @f4 0x142083140  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_MovieDefImpl {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_MovieDefImpl(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_MovieDefImpl(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_MovieDefImpl(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_MovieDefImpl(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_MovieDefImpl

// @f4 0x142083190  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_DynAttrsKey {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_DynAttrsKey(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_DynAttrsKey(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_DynAttrsKey(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_DynAttrsKey(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_DynAttrsKey

// @f4 0x1420831e0  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_AbcMultinameHash {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_AbcMultinameHash(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_AbcMultinameHash(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_AbcMultinameHash(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_AbcMultinameHash(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_AbcMultinameHash

// @f4 0x142083230  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_ClassTraits {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_ClassTraits(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_ClassTraits(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_ClassTraits(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_ClassTraits(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_ClassTraits

// @f4 0x142083280  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_MultinameHash_bool {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_MultinameHash_bool(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_MultinameHash_bool(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_MultinameHash_bool(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_MultinameHash_bool(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_MultinameHash_bool

// @f4 0x1420832d0  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_ulong_ASStringNodePtrHashFunc {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_ulong_ASStringNodePtrHashFunc(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_ulong_ASStringNodePtrHashFunc(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_ulong_ASStringNodePtrHashFunc(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_ulong_ASStringNodePtrHashFunc(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_ulong_ASStringNodePtrHashFunc

// @f4 0x142083320  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_MovieImpl {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_MovieImpl(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_MovieImpl(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_MovieImpl(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_MovieImpl(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_MovieImpl

// @f4 0x142083370  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_ASStringHashFunctor_324 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_ASStringHashFunctor_324(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_ASStringHashFunctor_324(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_ASStringHashFunctor_324(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_ASStringHashFunctor_324(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_ASStringHashFunctor_324

// @f4 0x1420833c0  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_Abc {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_Abc(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_Abc(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_Abc(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_Abc(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_Abc

// @f4 0x142083410  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_HashsetEntry {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_ASStringNode_ASStringNodePtrHashFunc(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_HashsetEntry(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_ASStringNode_ASStringNodePtrHashFunc(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_ASStringNode_ASStringNodePtrHashFunc(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_HashsetEntry

// @f4 0x142083460  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_SPtr_GASRefCountBase {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_SPtr_GASRefCountBase(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_SPtr_GASRefCountBase(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_SPtr_GASRefCountBase(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_SPtr_GASRefCountBase(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_SPtr_GASRefCountBase

// @f4 0x1420834b0  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_GlobalObjectScript {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_GlobalObjectScript(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_GlobalObjectScript(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_GlobalObjectScript(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_GlobalObjectScript(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_GlobalObjectScript

// @f4 0x142083500  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_ASString_AllocatorDH {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_ASString_AllocatorDH(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_ASString_AllocatorDH(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_ASString_AllocatorDH(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_ASString_AllocatorDH(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_ASString_AllocatorDH

// @f4 0x142083550  Scaleform/gfx/as3/as3_gc.cpp:99
namespace ns_Scaleform_GFx_AS3_ASRefCountCollector_CheckGenerations {
struct ASRefCountCollector
{
    char gap[0xd0];
    unsigned int generation;
    unsigned int runsToUpgradeGen;
    unsigned int runsToCollectYoung;
    unsigned int runsToCollectOld;
    unsigned int CheckGenerations(bool* upgradeGen);
};

// src: PC_PDB_2019 0x142083550
unsigned int ASRefCountCollector::CheckGenerations(bool* upgradeGen)
{
    unsigned int result = 0;
    *upgradeGen = false;
    unsigned int generation = this->generation;
    if (generation == 0) goto done;
    if (generation % runsToCollectOld == 0) result = 2;
    else if (generation % runsToCollectYoung == 0) result = 1;
    if (generation % runsToUpgradeGen == 0) *upgradeGen = true;
done:
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ASRefCountCollector_CheckGenerations

// @f4 0x1420835b0  Scaleform/gfx/as3/as3_vmread.h:41
namespace ns_Scaleform_GFx_AS3_StackReader_CheckObject {
struct StackReader {
    void* VMRef;
};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t handle;
};

struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Scope {
    uint64_t unk00;
    RefCounted* counter;
};

extern "C" uint8_t Scaleform_GFx_AS3_fl_TypeErrorTI;

extern "C" void* Scaleform_GFx_AS3_VM_Error_ctor(Scope* scope, int code, void* object);
extern "C" void Scaleform_GFx_AS3_VM_ThrowErrorInternal(void* object, void* value, void* data);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted* counter);

static inline bool specialKind(uint32_t kind, const Value* info)
{
    uint32_t delta = kind - 0xc;
    return (delta <= 3 || kind == 0xa) && info->handle == 0;
}

void Scaleform_GFx_AS3_StackReader_CheckObject(StackReader* context, Value* v)
{
    uint32_t kind = v->flags & 0x1f;
    if (kind != 0 && !specialKind(kind, v))
        return;

    void* object = context->VMRef;
    int code = specialKind(kind, v) ? 0x3f1 : 0x3f2;

    Scope scope;
    void* value = Scaleform_GFx_AS3_VM_Error_ctor(&scope, code, object);
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(object, value, &Scaleform_GFx_AS3_fl_TypeErrorTI);

    RefCounted* counter = scope.counter;
    if (--counter->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(counter);
}
}   // namespace ns_Scaleform_GFx_AS3_StackReader_CheckObject

// @f4 0x1420836f0  Scaleform/gfx/as3/as3_value.h:1328
namespace ns_Scaleform_GFx_AS3_Value_Clean {

struct MemoryManagerVtbl;

struct MemoryManager
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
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
    void (*unk60)(MemoryManager* self, void* block);
};


struct Value
{
    uint32_t Flags;
    uint32_t unk04;
    WeakProxy* block;
    void* unk10;
    void* unk18;
    void Clean();
};

extern HandleManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* handle);

void Value::Clean()
{
    uint32_t flags = Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
        {
            WeakProxy* block = this->block;
            if (--block->refCount == 0)
                (*reinterpret_cast<MemoryManager**>(&Scaleform_Memory_pGlobalHeap))->vtbl->unk60((*reinterpret_cast<MemoryManager**>(&Scaleform_Memory_pGlobalHeap)), block);
            this->block = 0;
            unk10 = 0;
            unk18 = 0;
            Flags = 0;
            return;
        }
        Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
    Flags = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Clean

// @f4 0x142083750  Scaleform/gfx/as3/as3_gc.h:817
namespace ns_Scaleform_GFx_AS3_RefCountCollector_328_CleanDelayedReleaseProxies {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class PtrReleaseProxy328
{
public:
    uint8_t pad00[0x20];
    PtrReleaseProxy328* next;
};

class AmpStats;

class RefCountCollector328
{
public:
    uint8_t pad00[0x94];
    unsigned char flags;
    PtrReleaseProxy328* head;

    void CleanDelayedReleaseProxies(AmpStats* ampStats);
};

void Scaleform_RefCountImpl_AddRef(PtrReleaseProxy328* obj);
void Scaleform_RefCountImpl_Release(PtrReleaseProxy328* obj);

// src: PC_PDB_2019 0x142083750
void RefCountCollector328::CleanDelayedReleaseProxies(AmpStats* ampStats)
{
    if (head != 0)
    {
        Scaleform_RefCountImpl_AddRef(head);
    }

    PtrReleaseProxy328* current = head;
    if (current != 0)
    {
        Scaleform_RefCountImpl_Release(current);
    }

    PtrReleaseProxy328* nullPtr = 0;
    head = nullPtr;

    if (current != 0)
    {
        flags = (unsigned char)(flags | 0x10);
        do
        {
            if (current->next != 0)
            {
                Scaleform_RefCountImpl_AddRef(current->next);
            }

            PtrReleaseProxy328* next = current->next;
            if (next != 0)
            {
                Scaleform_RefCountImpl_Release(next);
            }

            current->next = nullPtr;

            if (next != 0)
            {
                Scaleform_RefCountImpl_AddRef(next);
            }

            Scaleform_RefCountImpl_Release(current);
            current = next;
            if (current != 0)
            {
                Scaleform_RefCountImpl_Release(current);
            }
        } while (current != 0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountCollector_328_CleanDelayedReleaseProxies

// @f4 0x142083810  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_327_4 {
void Scaleform_ArrayDataBase_Reserve_327_4(void* self, void* arg, uint64_t flags);

struct Container
{
    uint64_t unk00;
    uint64_t count;
    uint64_t unk10;
};

void Scaleform_ArrayBase_Clear_327_4(Container* self)
{
    if (self->count > 0 && (self->unk10 & ~(uint64_t)1) > 0)
        Scaleform_ArrayDataBase_Reserve_327_4(self, self, 0);
    self->count = 0;
}
}   // namespace ns_Scaleform_ArrayBase_Clear_327_4

// @f4 0x142083860  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_Accelerometer {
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

void Scaleform_ArrayBase_Clear_Accelerometer(Object* object)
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
}   // namespace ns_Scaleform_ArrayBase_Clear_Accelerometer

// @f4 0x1420838c0  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_fl_external {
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

void Scaleform_ArrayBase_Clear_fl_external(Object* object)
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
}   // namespace ns_Scaleform_ArrayBase_Clear_fl_external

// @f4 0x142083920  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_Geolocation {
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

void Scaleform_ArrayBase_Clear_Geolocation(Object* object)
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
}   // namespace ns_Scaleform_ArrayBase_Clear_Geolocation

// @f4 0x142083980  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_GlobalObject {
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

void Scaleform_ArrayBase_Clear_GlobalObject(Object* object)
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
}   // namespace ns_Scaleform_ArrayBase_Clear_GlobalObject

// @f4 0x1420839e0  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_VMAbcFile {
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

void Scaleform_ArrayBase_Clear_VMAbcFile(Object* object)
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
}   // namespace ns_Scaleform_ArrayBase_Clear_VMAbcFile

// @f4 0x142083af0  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_uint64_338 {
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

void Scaleform_ArrayBase_Clear_uint64_338(Object* object)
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
}   // namespace ns_Scaleform_ArrayBase_Clear_uint64_338

// @f4 0x142083be0  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_AutoPtr {
class MemoryManager {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};

struct Object;

struct Slot {
    int64_t key;            // 0x00
    uint64_t unk08;         // 0x08
    Object* obj;  // 0x10
    uint8_t owned;          // 0x18
    uint8_t unk19;
    uint16_t unk1a;
    uint32_t unk1c;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;     // 0x08
    Slot slots[1];    // 0x10
};


extern HandleManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_DisplayObject(Object* obj);

void Scaleform_HashSetBase_Clear_int(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2) {
                Object* obj = slot.obj;
                if (obj) {
                    if (slot.owned) {
                        slot.owned = 0;
                        Scaleform_ArrayDataBase_dtor_DisplayObject(obj);
                        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(obj);
                    }
                    slot.obj = 0;
                }
                slot.owned = 0;
                slot.key = -2;
            }
        }
        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_AutoPtr

// @f4 0x142083cb0  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_Function {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(const void* obj);

namespace GFx
{
namespace AS3
{
class RefCountBaseGC328
{
public:
    unsigned char m_pad[0x20];
    unsigned int m_refCount;
};

template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        uintptr_t p = reinterpret_cast<uintptr_t>(m_ptr);
        if (p)
        {
            if (p & 1)
            {
                m_ptr = reinterpret_cast<T*>(p - 1);
            }
            else
            {
                RefCountBaseGC328* obj = reinterpret_cast<RefCountBaseGC328*>(p);
                if (obj->m_refCount & 0x3fffff)
                {
                    --obj->m_refCount;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
                }
            }
        }
    }

private:
    T* m_ptr;
};

namespace InstanceTraits
{
class Function;
}
}
}

template <class T, int Stat>
struct AllocatorLH
{
    static void Free(void* address)
    {
        Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

template <class Key>
class FixedSizeHash;

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF;
    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::AS3::SPtr<GFx::AS3::InstanceTraits::Function> FunctionPtr;
typedef HashNode<unsigned long, FunctionPtr, FixedSizeHash<unsigned long> > FunctionNode;
typedef HashsetCachedNodeEntry<FunctionNode, FunctionNode::NodeHashF> FunctionEntry;

// src: PC_PDB_2019 0x142083cb0
template <>
void HashSetBase<FunctionNode, FunctionNode::NodeHashF, FunctionNode::NodeAltHashF,
                 AllocatorLH<unsigned long, 340>, FunctionEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorLH<unsigned long, 340>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_Clear_Function

// @f4 0x142083d60  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_int64 {
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
};

struct Entry
{
    int64_t nextInChain;            // 0x00
    void* key;                      // 0x08
    int64_t value;                  // 0x10
};

struct TableType
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    Entry entries[1];     // 0x10
};

// Scaleform HashSetBase<HashNode<ASStringNode*, __int64, ...>, ...>::Clear
class Map
{
public:
    void Scaleform_HashSetBase_Clear_int64();

    TableType* pTable;
};

// src: PC_PDB_2019 0x142083d60
void Map::Scaleform_HashSetBase_Clear_int64()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            Entry& entry = pTable->entries[i];
            if (entry.nextInChain != -2)
                entry.nextInChain = -2;
        }
        GlobalHeap::get().Free(pTable);
        pTable = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_int64

// @f4 0x142083dc0  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_WeakProxy {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

namespace GFx
{
namespace AS3
{
class GASRefCountBase;
class WeakProxy;
}
}

template <class Key>
class FixedSizeHash;

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF;
    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
struct HashsetCachedNodeEntry
{
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::AS3::GASRefCountBase* RefKey;
typedef HashNode<RefKey, GFx::AS3::WeakProxy*, FixedSizeHash<RefKey> > WeakProxyNode;
typedef HashsetCachedNodeEntry<WeakProxyNode, WeakProxyNode::NodeHashF> WeakProxyEntry;

// src: PC_PDB_2019 0x142083dc0
template <>
void HashSetBase<WeakProxyNode, WeakProxyNode::NodeHashF, WeakProxyNode::NodeAltHashF,
                 AllocatorGH<RefKey, 2>, WeakProxyEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<RefKey, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_Clear_WeakProxy

// @f4 0x142083e20  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_MovieDefImpl {

class MemoryManager {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};

struct Object;

struct Slot {
    int64_t key;
    uint64_t unk08;
    Object* obj;
    uint64_t unk18;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

class LocalHandleManager;
extern HandleManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_Resource_Release(Object* obj);

void Scaleform_HashSetBase_Clear_MovieDefImpl(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2) {
                Object* obj = slot.obj;
                if (obj)
                    Scaleform_GFx_Resource_Release(obj);
                slot.key = -2;
            }
        }
        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_MovieDefImpl

// @f4 0x142083eb0  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_DynAttrsKey {
// src: PC_PDB_2019 0x142083eb0
// Scaleform HashSetBase<HashNode<Object::DynAttrsKey, AS3::Value>>::Clear: destroys all used nodes, marks them empty, frees the
// table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
// The dynamic-attribute node record (destructor at 0x142068ad0).
struct Record
{
    ~Record();

    uint8_t data[0x30];
};

class Value
{
};

class Object
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
};
}
}

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
    };

    GFx::AS3::Record kRecord;
};

class MemoryHeap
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
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorLH
{
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    void Clear();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef HashNode<GFx::AS3::Object::DynAttrsKey, GFx::AS3::Value, GFx::AS3::Object::DynAttrsKey::HashFunctor> SetC;
typedef SetC::NodeHashF SetHashF;
typedef SetC::NodeAltHashF SetAltHashF;
typedef AllocatorLH<GFx::AS3::Object::DynAttrsKey, 2> SetAllocator;
typedef HashsetCachedNodeEntry<SetC, SetHashF> SetEntry;

template <>
void HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::Clear()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            SetEntry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        SetAllocator::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_Clear_DynAttrsKey

// @f4 0x142083f40  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_AbcMultinameHash {

class MemoryManager {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};

extern HandleManager* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);

struct Slot {
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t ref;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

void Scaleform_HashSetBase_Clear_AbcMultinameHash(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2) {
                uint64_t ref = slot.ref;
                if (ref) {
                    if (ref & 1) {
                        --ref;
                        slot.ref = ref;
                    } else {
                        uint32_t count = *(uint32_t*)(ref + 0x20);
                        if (count & 0x3fffff) {
                            --count;
                            *(uint32_t*)(ref + 0x20) = count;
                            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(reinterpret_cast<RefCounted*>((void*)ref));
                        }
                    }
                }
                slot.key = -2;
            }
        }
        (*reinterpret_cast<MemoryManager**>(&Scaleform_Memory_pGlobalHeap))->Free(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_AbcMultinameHash

// @f4 0x142084170  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_ulong_ASStringNodePtrHashFunc {
struct RefTarget;

class MemoryManager {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};
extern HandleManager* Scaleform_Memory_pGlobalHeap;

struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;
};

struct Slot {
    int64_t key;
    RefCounted* value;
    uint64_t unk10;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget*);

void Scaleform_HashSetBase_Clear_ulong_ASStringNodePtrHashFunc(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2) {
                RefCounted* value = slot.value;
                if (value) {
                    if (--value->refCount == 0)
                        Scaleform_GFx_ASStringNode_ReleaseNode((RefTarget*)value);
                }
                slot.key = -2;
            }
        }
        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_ulong_ASStringNodePtrHashFunc

// @f4 0x142084200  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_MovieImpl {
struct RefTarget;

class MemoryManager {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};

class LocalHandleManager;
extern HandleManager* Scaleform_Memory_pGlobalHeap;

struct RefObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Slot {
    int64_t key;
    RefObject* obj;
    uint64_t unk10;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget*);

void Scaleform_HashSetBase_Clear_MovieImpl(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2) {
                RefObject* obj = slot.obj;
                if (--obj->refCount == 0)
                    Scaleform_GFx_ASStringNode_ReleaseNode((RefTarget*)obj);
                slot.key = -2;
            }
        }
        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_MovieImpl

// @f4 0x142084290  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_ASString_ASStringHashFunctor {
// src: PC_PDB_2019 0x142084290
// Scaleform HashSetBase<HashNode<ASString, AS3::Value>>::Clear: destroys all used nodes, marks them empty, frees the
// table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace GFx
{
class ASString
{
public:
    void* pNode;
};

struct ASStringHashFunctor
{
};

namespace AS3
{
class Value
{
public:
    uint8_t data[0x20];
};
}
}

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
    };

    ~HashNode();

    C First;
    U Second;
};

class MemoryHeap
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
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorLH
{
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    void Clear();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef HashNode<GFx::ASString, GFx::AS3::Value, GFx::ASStringHashFunctor> SetC;
typedef SetC::NodeHashF SetHashF;
typedef SetC::NodeAltHashF SetAltHashF;
typedef AllocatorLH<GFx::ASString, 324> SetAllocator;
typedef HashsetNodeEntry<SetC, SetHashF> SetEntry;

template <>
void HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::Clear()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            SetEntry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        SetAllocator::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_Clear_ASString_ASStringHashFunctor

// @f4 0x142084320  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_Abc {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(const void* obj);

namespace GFx
{
namespace AS3
{
class RefCountBaseGC328
{
public:
    unsigned char m_pad[0x20];
    unsigned int m_refCount;
};

template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        uintptr_t p = reinterpret_cast<uintptr_t>(m_ptr);
        if (p)
        {
            if (p & 1)
            {
                m_ptr = reinterpret_cast<T*>(p - 1);
            }
            else
            {
                RefCountBaseGC328* obj = reinterpret_cast<RefCountBaseGC328*>(p);
                if (obj->m_refCount & 0x3fffff)
                {
                    --obj->m_refCount;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
                }
            }
        }
    }

private:
    T* m_ptr;
};

namespace InstanceTraits
{
class Traits;
}
}
}

template <class T, int Stat>
struct AllocatorLH
{
    static void Free(void* address)
    {
        Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

template <class Key>
class FixedSizeHash;

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF;
    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

namespace GFx { namespace AS3 { namespace Abc {
struct MbiInd { unsigned char m_pad[8]; };
}}}

typedef GFx::AS3::SPtr<GFx::AS3::InstanceTraits::Traits> FunctionPtr;
typedef HashNode<GFx::AS3::Abc::MbiInd, FunctionPtr, FixedSizeHash<GFx::AS3::Abc::MbiInd> > FunctionNode;
typedef HashsetCachedNodeEntry<FunctionNode, FunctionNode::NodeHashF> FunctionEntry;

// src: PC_PDB_2019 0x142084320
template <>
void HashSetBase<FunctionNode, FunctionNode::NodeHashF, FunctionNode::NodeAltHashF,
                 AllocatorLH<GFx::AS3::Abc::MbiInd, 340>, FunctionEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorLH<GFx::AS3::Abc::MbiInd, 340>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_Clear_Abc

// @f4 0x1420843d0  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_ASStringNode_ASStringNodePtrHashFunc {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace GFx
{
struct ASStringNode
{
public:
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    __declspec(nothrow) void ReleaseNode();

private:
    char stringState[24];
    unsigned int RefCount;
};

namespace AS3
{
class ASStringNodePtrHashFunc;
}
}

template <class T>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

private:
    T* pObject;
};

template <class T, int Stat>
struct AllocatorLH
{
    static void Free(void* address)
    {
        Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

template <class Node, class Hash>
class HashsetEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef Ptr<GFx::ASStringNode> StringPtr;
typedef GFx::AS3::ASStringNodePtrHashFunc StringHashFunc;

// src: PC_PDB_2019 0x1420843d0
template <>
void HashSetBase<StringPtr, StringHashFunc, StringHashFunc,
                 AllocatorLH<StringPtr, 340>, HashsetEntry<StringPtr, StringHashFunc> >::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorLH<StringPtr, 340>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_Clear_ASStringNode_ASStringNodePtrHashFunc

// @f4 0x142084460  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_SPtr_GASRefCountBase {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace GFx
{
namespace AS3
{

template <int N>
class RefCountBaseGC
{
public:
    void Release()
    {
        if (RefCount & 0x3fffff)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    char pad[0x20];
    unsigned int RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject)
        {
            uintptr_t bits = reinterpret_cast<uintptr_t>(pObject);
            if (bits & 1)
            {
                --bits;
                pObject = reinterpret_cast<T*>(bits);
            }
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <class Key>
class FixedSizeHash;

}
}

template <class T, int Stat>
struct AllocatorLH
{
    static void Free(void* address)
    {
        Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF;
    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::AS3::SPtr<GFx::AS3::GASRefCountBase> RefKey;
typedef HashsetCachedEntry<RefKey, GFx::AS3::FixedSizeHash<RefKey> > RefEntry;

// src: PC_PDB_2019 0x142084460
template <>
void HashSetBase<RefKey, GFx::AS3::FixedSizeHash<RefKey>, GFx::AS3::FixedSizeHash<RefKey>,
                 AllocatorLH<RefKey, 2>, RefEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorLH<RefKey, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_Clear_SPtr_GASRefCountBase

// @f4 0x142084510  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_GlobalObjectScript {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace GFx
{
namespace AS3
{

template <int N>
class RefCountBaseGC
{
public:
    void Release()
    {
        if (RefCount & 0x3fffff)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    char pad[0x20];
    unsigned int RefCount;
};

namespace Instances
{
namespace fl
{
class GlobalObjectScript : public RefCountBaseGC<328>
{
};
}
}

template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject)
        {
            uintptr_t bits = reinterpret_cast<uintptr_t>(pObject);
            if (bits & 1)
            {
                --bits;
                pObject = reinterpret_cast<T*>(bits);
            }
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <class Key>
class FixedSizeHash;

}
}

template <class T, int Stat>
struct AllocatorLH
{
    static void Free(void* address)
    {
        Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF;
    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::AS3::SPtr<GFx::AS3::Instances::fl::GlobalObjectScript> RefKey;
typedef HashsetCachedEntry<RefKey, GFx::AS3::FixedSizeHash<RefKey> > RefEntry;

// src: PC_PDB_2019 0x142084510
template <>
void HashSetBase<RefKey, GFx::AS3::FixedSizeHash<RefKey>, GFx::AS3::FixedSizeHash<RefKey>,
                 AllocatorLH<RefKey, 2>, RefEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorLH<RefKey, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_Clear_GlobalObjectScript

// @f4 0x1420845c0  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_ASString_AllocatorDH {
// src: PC_PDB_2019 0x1420845c0
// Scaleform HashSetBase<ASString>::Clear: releases the strings of all used entries, marks them empty, frees the
// table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};
}

template <class C>
class FixedSizeHash
{
};

class MemoryHeap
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
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorDH
{
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    void Clear();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef GFx::ASString SetC;
typedef FixedSizeHash<GFx::ASString> SetHashF;
typedef SetHashF SetAltHashF;
typedef AllocatorDH<GFx::ASString, 2> SetAllocator;
typedef HashsetCachedEntry<SetC, SetHashF> SetEntry;

template <>
void HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::Clear()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            SetEntry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        SetAllocator::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_Clear_ASString_AllocatorDH

// @f4 0x142084670  Scaleform/kernel/sf_hash.h:166
namespace ns_Scaleform_HashsetCachedEntry_Clear_GASRefCountBase {
struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
};

struct Handle
{
    uint64_t value;
    uint64_t unk08;
    uint64_t ptr;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted* object);

void Scaleform_HashsetCachedEntry_Clear_GASRefCountBase(Handle* handle)
{
    RefCounted* object = (RefCounted*)handle->ptr;

    if (object != 0)
    {
        if (((uintptr_t)object & 1) != 0)
        {
            uint64_t* ptrSlot = &handle->ptr;
            uint64_t* valueSlot = &handle->value;
            *ptrSlot = (uintptr_t)object - 1;
            *valueSlot = 0xfffffffffffffffe;
            return;
        }

        if ((object->flags & 0x3fffff) != 0)
        {
            --object->flags;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }

    handle->value = 0xfffffffffffffffe;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_Clear_GASRefCountBase

// @f4 0x1420846c0  Scaleform/kernel/sf_hash.h:166
namespace ns_Scaleform_HashsetCachedEntry_Clear_Instances {
struct RefCounted;

struct LocalRefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
};

struct Handle
{
    uint64_t value;
    uint64_t unk08;
    uint64_t ptr;
};
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);

void Scaleform_HashsetCachedEntry_Clear_Instances(Handle* handle)
{
    LocalRefCounted* object = (LocalRefCounted*)handle->ptr;

    if (object != 0)
    {
        if (((uintptr_t)object & 1) != 0)
        {
            uint64_t* ptrSlot = &handle->ptr;
            uint64_t* valueSlot = &handle->value;
            *ptrSlot = (uintptr_t)object - 1;
            *valueSlot = 0xfffffffffffffffe;
            return;
        }

        if ((object->flags & 0x3fffff) != 0)
        {
            --object->flags;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)object);
        }
    }

    handle->value = 0xfffffffffffffffe;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_Clear_Instances

// @f4 0x142084710  Scaleform/kernel/sf_hash.h:166
namespace ns_Scaleform_HashsetCachedEntry_Clear_ASString {
// src: PC_PDB_2019 0x142084710
// Scaleform::HashsetCachedEntry<Scaleform::GFx::ASString,
//     Scaleform::FixedSizeHash<Scaleform::GFx::ASString>>::Clear
// Releases the cached string node and marks the chain link empty.

namespace Scaleform
{

template <class T>
class FixedSizeHash
{
};

namespace GFx
{

class ASString
{
};

class ASStringNode
{
public:
	void ReleaseNode();

	char m_prefix[0x18];
	int m_refCount;   // 0x18
};

}   // namespace GFx

template <class K, class H>
class HashsetCachedEntry
{
public:
	void Clear();

	__int64 NextInChain;          // 0x0
	char m_gap[8];                // 0x8
	GFx::ASStringNode* m_pNode;   // 0x10
};

template <class K, class H>
void HashsetCachedEntry<K, H>::Clear()
{
	GFx::ASStringNode* pnode = m_pNode;
	if (--pnode->m_refCount == 0)
	{
		pnode->ReleaseNode();
	}
	NextInChain = -2;
}

}   // namespace Scaleform

template void Scaleform::HashsetCachedEntry<Scaleform::GFx::ASString, Scaleform::FixedSizeHash<Scaleform::GFx::ASString>>::Clear();
}   // namespace ns_Scaleform_HashsetCachedEntry_Clear_ASString

// @f4 0x142084740  Scaleform/kernel/sf_hash.h:1244
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_ulong {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class C>
    class FixedSizeHash
    {
    };

    template<class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };

        C First;
        U Second;
    };

    template<class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        // Destroys the value and marks the entry empty.
        // src: PC_PDB_2019 0x142084740
        void Clear()
        {
            Value.~C();
            NextInChain = (UPInt)-2;
        }

        UPInt NextInChain;
        UPInt HashValue;
        C     Value;
    };

    namespace GFx { namespace AS3
    {
        template<int Stat>
        class RefCountBaseGC
        {
        public:
            void Release() const
            {
                if ((RefCount & Mask_RefCount) != 0)
                {
                    --RefCount;
                    ReleaseInternal();
                }
            }

        private:
            enum { Mask_RefCount = 0x3FFFFF };

            void ReleaseInternal() const;

            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            mutable unsigned RefCount;
        };

        template<class T>
        class SPtr
        {
        public:
            ~SPtr()
            {
                if (pObject)
                {
                    if ((UPInt)pObject & 1)
                        pObject = (T*)((UPInt)pObject - 1);
                    else
                        pObject->Release();
                }
            }

            T* pObject;
        };
    } }

    namespace GFx { namespace AS3 { namespace InstanceTraits
    {
        class Function : public RefCountBaseGC<328>
        {
        };
    } } }

    typedef HashNode<unsigned long, GFx::AS3::SPtr<GFx::AS3::InstanceTraits::Function>, FixedSizeHash<unsigned long> > NodeType;
    template void HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF>::Clear();
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_ulong

// @f4 0x1420847a0  Scaleform/kernel/sf_hash.h:1244
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_Object {
struct Object;

struct Object
{
    __int64 m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

void Scaleform_HashNode_dtor_Object(void*);

void Scaleform_HashsetCachedNodeEntry_Clear_Object(Object* apArg1)
{
    Scaleform_HashNode_dtor_Object(&apArg1->m10);
    apArg1->m0 = -2;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_Object

// @f4 0x1420847c0  Scaleform/kernel/sf_hash.h:1244
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_AbcMultinameHash {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class C>
    class FixedSizeHash
    {
    };

    template<class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };

        C First;
        U Second;
    };

    template<class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        // Destroys the value and marks the entry empty.
        // src: PC_PDB_2019 0x1420847c0
        void Clear()
        {
            Value.~C();
            NextInChain = (UPInt)-2;
        }

        UPInt NextInChain;
        UPInt HashValue;
        C     Value;
    };

    namespace GFx { namespace AS3
    {
        template<int Stat>
        class RefCountBaseGC
        {
        public:
            void Release() const
            {
                if ((RefCount & Mask_RefCount) != 0)
                {
                    --RefCount;
                    ReleaseInternal();
                }
            }

        private:
            enum { Mask_RefCount = 0x3FFFFF };

            void ReleaseInternal() const;

            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            mutable unsigned RefCount;
        };

        template<class T>
        class SPtr
        {
        public:
            ~SPtr()
            {
                if (pObject)
                {
                    if ((UPInt)pObject & 1)
                        pObject = (T*)((UPInt)pObject - 1);
                    else
                        pObject->Release();
                }
            }

            T* pObject;
        };
    } }

    namespace GFx
    {
        class ASStringNode;

        namespace AS3
        {
            namespace Instances { namespace fl
            {
                class Namespace : public RefCountBaseGC<328>
                {
                };
            } }

            template<class T, int Stat>
            class AbcMultinameHash
            {
            public:
                struct Key
                {
                    ASStringNode* pName;
                    const void*   pNs;
                };
            };
        }
    }

    typedef HashNode<GFx::AS3::AbcMultinameHash<GFx::AS3::SPtr<GFx::AS3::Instances::fl::Namespace>, 340>::Key, GFx::AS3::SPtr<GFx::AS3::Instances::fl::Namespace>, FixedSizeHash<GFx::AS3::AbcMultinameHash<GFx::AS3::SPtr<GFx::AS3::Instances::fl::Namespace>, 340>::Key> > NodeType;
    template void HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF>::Clear();
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_AbcMultinameHash

// @f4 0x142084810  Scaleform/kernel/sf_hash.h:1244
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_ClassTraits {
struct RefCounted;
struct RefTarget;

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t RefCount;
};

struct TaggedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

struct Context
{
    int64_t state;
    uint64_t unk08;
    ASStringNode* other;
    uintptr_t taggedPtr;
};
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget*);

void Scaleform_HashsetCachedNodeEntry_Clear_ClassTraits(Context* self)
{
    uintptr_t tagged = self->taggedPtr;
    if (tagged != 0)
    {
        if ((tagged & 1) != 0)
        {
            self->taggedPtr = tagged - 1;
        }
        else
        {
            TaggedObject* object = reinterpret_cast<TaggedObject*>(tagged);
            if ((object->refCount & 0x3fffff) != 0)
            {
                --object->refCount;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)object);
            }
        }
    }

    ASStringNode* other = self->other;
    if (--other->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefTarget*)other);

    self->state = -2;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_ClassTraits

// @f4 0x142084860  Scaleform/kernel/sf_hash.h:1244
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_MultinameHash_2 {
struct RefCounted;
struct RefTarget;

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct TaggedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

struct Context
{
    int64_t state;
    uint64_t unk08;
    ASStringNode* other;
    uintptr_t taggedPtr;
};
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget*);

void Scaleform_HashsetCachedNodeEntry_Clear_MultinameHash_2(Context* self)
{
    uintptr_t tagged = self->taggedPtr;
    if (tagged != 0)
    {
        if ((tagged & 1) != 0)
        {
            self->taggedPtr = tagged - 1;
        }
        else
        {
            TaggedObject* object = reinterpret_cast<TaggedObject*>(tagged);
            if ((object->refCount & 0x3fffff) != 0)
            {
                --object->refCount;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)object);
            }
        }
    }

    ASStringNode* other = self->other;
    if (--other->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefTarget*)other);

    self->state = -2;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_MultinameHash_2

// @f4 0x1420848b0  Scaleform/kernel/sf_hash.h:1244
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_Abc {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class C>
    class FixedSizeHash
    {
    };

    template<class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };

        C First;
        U Second;
    };

    template<class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        // Destroys the value and marks the entry empty.
        // src: PC_PDB_2019 0x1420848b0
        void Clear()
        {
            Value.~C();
            NextInChain = (UPInt)-2;
        }

        UPInt NextInChain;
        UPInt HashValue;
        C     Value;
    };

    namespace GFx { namespace AS3
    {
        template<int Stat>
        class RefCountBaseGC
        {
        public:
            void Release() const
            {
                if ((RefCount & Mask_RefCount) != 0)
                {
                    --RefCount;
                    ReleaseInternal();
                }
            }

        private:
            enum { Mask_RefCount = 0x3FFFFF };

            void ReleaseInternal() const;

            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            mutable unsigned RefCount;
        };

        template<class T>
        class SPtr
        {
        public:
            ~SPtr()
            {
                if (pObject)
                {
                    if ((UPInt)pObject & 1)
                        pObject = (T*)((UPInt)pObject - 1);
                    else
                        pObject->Release();
                }
            }

            T* pObject;
        };
    } }

    namespace GFx { namespace AS3
    {
        namespace Abc
        {
            class MbiInd
            {
            public:
                int Ind;
            };
        }

        namespace InstanceTraits
        {
            class Traits : public RefCountBaseGC<328>
            {
            };
        }
    } }

    typedef HashNode<GFx::AS3::Abc::MbiInd, GFx::AS3::SPtr<GFx::AS3::InstanceTraits::Traits>, FixedSizeHash<GFx::AS3::Abc::MbiInd> > NodeType;
    template void HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF>::Clear();
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_Abc

// @f4 0x142084900  Scaleform/kernel/sf_hash.h:130
namespace ns_Scaleform_HashsetEntry_Clear {
struct RefTarget;
void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget*);

struct Handle
{
    uint64_t unk00;
    struct ASStringNode* block;
};

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

void Scaleform_HashsetEntry_Clear(Handle* handle)
{
    ASStringNode* block = handle->block;
    if (block != 0 && --block->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefTarget*)block);
    handle->unk00 = 0xfffffffffffffffe;
}
}   // namespace ns_Scaleform_HashsetEntry_Clear

// @f4 0x142084930  Scaleform/kernel/sf_hash.h:1209
namespace ns_Scaleform_HashsetNodeEntry_Clear_int {
class HandleManager;
struct Object;

struct ScopedHandle
{
    uint64_t unk00;
    uint64_t unk08;
    void* handle;
    uint8_t owned;
};

class MemoryHeap
{
public:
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
    virtual void unk60(void* handle);
};

extern HandleManager* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor_DisplayObject(Object*);

void Scaleform_HashsetNodeEntry_Clear_int(ScopedHandle* scoped)
{
    void* handle = scoped->handle;
    if (handle != 0)
    {
        if (scoped->owned != 0)
        {
            scoped->owned = 0;
            Scaleform_ArrayDataBase_dtor_DisplayObject(reinterpret_cast<Object*>(handle));
            (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(handle);
        }
        scoped->handle = 0;
        scoped->owned = 0;
        scoped->unk00 = 0xfffffffffffffffe;
        return;
    }
    scoped->owned = 0;
    scoped->unk00 = 0xfffffffffffffffe;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_Clear_int

// @f4 0x1420849b0  Scaleform/kernel/sf_hash.h:1209
namespace ns_Scaleform_HashsetNodeEntry_Clear_MovieDefImpl {
struct Object;

struct Object
{
    __int64 m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

void Scaleform_GFx_Resource_Release(void*);

void Scaleform_HashsetNodeEntry_Clear_MovieDefImpl(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->m10);
    }
    apArg1->m0 = -2;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_Clear_MovieDefImpl

// @f4 0x1420849e0  Scaleform/kernel/sf_hash.h:1209
namespace ns_Scaleform_HashsetNodeEntry_Clear_ASStringNode {
struct RefTarget;
void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget*);

struct Handle
{
    uint64_t unk00;
    struct ASStringNode* block;
};

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

void Scaleform_HashsetNodeEntry_Clear_ASStringNode(Handle* handle)
{
    ASStringNode* block = handle->block;
    if (block != 0 && --block->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefTarget*)block);
    handle->unk00 = 0xfffffffffffffffe;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_Clear_ASStringNode

// @f4 0x142084a10  Scaleform/kernel/sf_hash.h:1209
namespace ns_Scaleform_HashsetNodeEntry_Clear_MovieImpl {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    uint8_t unknown000[0x18];
    uint32_t refCount;
    void ReleaseNode();
};

}}

struct Object
{
    int64_t NextInChain;
    Scaleform::GFx::ASStringNode* Value;
    uint8_t unknown010[0x8];
};

void Scaleform_HashsetNodeEntry_Clear_MovieImpl(Object* object)
{
    Scaleform::GFx::ASStringNode* node = object->Value;
    if (--node->refCount == 0)
        node->ReleaseNode();
    object->NextInChain = -2;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_Clear_MovieImpl

// @f4 0x142084a40  Scaleform/kernel/sf_hash.h:1209
namespace ns_Scaleform_HashsetNodeEntry_Clear_Value {
struct Object;

struct Object
{
    __int64 m0; // +0x0
    unsigned char m8; // +0x8
};

void Scaleform_HashNode_dtor_ASString_ASStringHashFunctor(void*);

void Scaleform_HashsetNodeEntry_Clear_Value(Object* apArg1)
{
    Scaleform_HashNode_dtor_ASString_ASStringHashFunctor(&apArg1->m8);
    apArg1->m0 = -2;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_Clear_Value

// @f4 0x142084a90  Scaleform/kernel/SF_RefCount.h:521
namespace ns_Scaleform_Ptr_Scaleform_WeakPtrProxy_Clear {

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Memory::pGlobalHeap

namespace Scaleform
{
	class WeakPtrProxy
	{
	public:
		void Release()
		{
			if (--RefCount == 0)
				Scaleform_Memory_pGlobalHeap->Free(this);
		}
		int RefCount;  // 00
	};

	template <class C> class Ptr
	{
	public:
		void Clear();
		C* pObject;
	};

	// src: PC_PDB_2019 0x142084a90
	template <>
	void Ptr<WeakPtrProxy>::Clear()
	{
		if (pObject)
			pObject->Release();
		pObject = 0;
	}
}
}   // namespace ns_Scaleform_Ptr_Scaleform_WeakPtrProxy_Clear

// @f4 0x142084b90  Scaleform/gfx/as3/as3_intervaltimer.cpp:119
namespace ns_Scaleform_GFx_AS3_IntervalTimer_Clear {

struct Timer
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t count;
};

struct IntervalTimer
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Timer* target;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t unk68;
    uint8_t flag6c;
};
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);

void Scaleform_GFx_AS3_IntervalTimer_Clear(IntervalTimer* handle)
{
    handle->flag6c = 0;
    Timer* target = handle->target;
    if (target == 0)
        return;

    if (((uintptr_t)target & 1) != 0)
    {
        handle->target = (Timer*)((uintptr_t)target - 1);
    }
    else
    {
        uint32_t value = target->count;
        if ((value & 0x3fffff) != 0)
        {
            target->count = value - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)target);
        }
    }

    handle->target = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_IntervalTimer_Clear

// @f4 0x142084bf0  Scaleform/gfx/as3/as3_movieroot.h:495
namespace ns_Scaleform_GFx_AS3_MovieRoot_MouseState_Clear {
struct MouseState;

struct MouseState
{
    uint8_t pad0[0x18];
    void* LastMouseOverObj; // +0x18
    void Clear();
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_323(void*, void*, int);
void Scaleform_RefCountNTSImpl_Release(void*);

void MouseState::Clear()
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_323(this, this, 0);
    if (LastMouseOverObj != 0)
    {
        Scaleform_RefCountNTSImpl_Release(LastMouseOverObj);
    }
    LastMouseOverObj = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_MouseState_Clear

// @f4 0x142084c20  Scaleform/gfx/as3/as3_socketbuffer.cpp:134
namespace ns_Scaleform_GFx_AS3_SocketBuffer_Clear {
extern "C" void Scaleform_ArrayDataBase_Reserve_327_4(void* self, const void* buffer, unsigned __int64 count);

// src: PC_PDB_2019 0x142084c20
// Clears the socket buffer's array then tail-calls the base virtual.

struct ArrayDataBase
{
    void* data;
    unsigned __int64 size;
    unsigned __int64 capacityAndFlags;


};

class SocketBuffer
{
public:
    virtual void v00();
    virtual void GetFilePath();
    virtual void IsValid();
    virtual void IsWritable();
    virtual void Tell();
    virtual void LTell();
    virtual void GetLength();
    virtual void LGetLength();
    virtual void GetErrorCode();
    virtual void Write();
    virtual void Read();
    virtual void SkipBytes();
    virtual void BytesAvailable();
    virtual void Flush();
    virtual void Seek();
    virtual void LSeek();
    virtual void SeekToBegin();

    void Clear();

    char between[8];
    ArrayDataBase Data;
    int readPosition;
};

void SocketBuffer::Clear()
{
    ArrayDataBase* p = &Data;
    if (p->size > 0 && (p->capacityAndFlags & ~1ull) > 0)
        Scaleform_ArrayDataBase_Reserve_327_4(p, p, 0);
    p->size = 0;
    SeekToBegin();
}
}   // namespace ns_Scaleform_GFx_AS3_SocketBuffer_Clear

// @f4 0x142084c70  Scaleform/gfx/as3/as3_vm.cpp:588
namespace ns_Scaleform_GFx_AS3_VMFile_Clear {
struct VMFile;

struct VMFile
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    unsigned char m40; // +0x40
    uint8_t pad41[0x17];
    unsigned char m58; // +0x58
    uint8_t pad59[0x17];
    unsigned char m70; // +0x70
    uint8_t pad71[0x1f];
    unsigned char m90; // +0x90
    void Clear();
};

void Scaleform_HashSetBase_Clear_AbcMultinameHash(void*);
void Scaleform_HashSetBase_Clear_Abc(void*);
void Scaleform_HashSetBase_Clear_ASStringNode_ASStringNodePtrHashFunc(void*);
void Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_340(void*, void*, int);
void Scaleform_ArrayDataBase_ResizeNoConstruct_NamespaceSet(void*, void*, int);

void VMFile::Clear()
{
    Scaleform_HashSetBase_Clear_AbcMultinameHash(&m38);
    Scaleform_ArrayDataBase_ResizeNoConstruct_NamespaceSet(&m40, &m40, 0);
    Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_340(&m58, &m58, 0);
    Scaleform_HashSetBase_Clear_Abc(&m70);
    Scaleform_HashSetBase_Clear_ASStringNode_ASStringNodePtrHashFunc(&m90);
}
}   // namespace ns_Scaleform_GFx_AS3_VMFile_Clear

// @f4 0x142084cc0  Scaleform/gfx/as3/as3_movieroot.h:1113
namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionEntry_ClearAction {
struct ActionEntry;
struct DisplayObject;
struct WeakProxy;
struct MemoryHeap;

struct ActionEntry
{
    uint8_t pad0[0x8];
    int Type;
    uint8_t padc[0x4];
    void* pCharacter_pObject;
    DisplayObject* pAS3Obj_pObject;
    uint8_t pad20[0x18];
    int Function_Flags;
    uint8_t pad3c[0x4];
    WeakProxy* Function_Bonus;
    void* m48;
    void* m50;
    void* CFunction;
    void* pNLoadInitCL_pObject;
    void ClearAction();
};

struct DisplayObject
{
    uint8_t pad0[0x20];
    int m20;
};

struct WeakProxy
{
    int m0;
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
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_RefCountNTSImpl_Release(void*);

void ActionEntry::ClearAction()
{
    Type = 0;
    if (pCharacter_pObject != 0)
    {
        Scaleform_RefCountNTSImpl_Release(pCharacter_pObject);
    }
    (&pCharacter_pObject)[0] = 0;
    if (pAS3Obj_pObject != 0)
    {
        if ((((unsigned __int64)pAS3Obj_pObject) & 1) != 0)
        {
            pAS3Obj_pObject = (DisplayObject*)((uint8_t*)pAS3Obj_pObject - 1);
        }
        else
        {
            if ((pAS3Obj_pObject->m20 & 0x3fffff) != 0)
            {
                void* value3 = pAS3Obj_pObject;
                pAS3Obj_pObject->m20 = pAS3Obj_pObject->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value3);
            }
        }
        (&pAS3Obj_pObject)[0] = 0;
    }
    (&CFunction)[0] = 0;
    unsigned int value = Function_Flags;
    int low = value & 0x1f;
    if (low > 9)
    {
        uint8_t bit = (uint8_t)(value >> 9);
        if ((bit & 1) != 0)
        {
            void* value7 = Function_Bonus;
            if (--Function_Bonus->m0 == 0)
            {
                Scaleform_Memory_pGlobalHeap->vf12(value7);
            }
            (&Function_Flags)[0] &= -0x220;
            Function_Bonus = 0;
            m48 = 0;
            m50 = 0;
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(&Function_Flags);
        }
    }
    (&Function_Flags)[0] &= -0x20;
    if (pNLoadInitCL_pObject != 0)
    {
        Scaleform_RefCountImpl_Release(pNLoadInitCL_pObject);
    }
    pNLoadInitCL_pObject = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionEntry_ClearAction

// @f4 0x142084d90  Scaleform/kernel/sf_arraypaged.h:155
namespace ns_Scaleform_ArrayPagedBase_ClearAndRelease_AS3 {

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
    virtual void unk60(void* memory);
};

extern HandleManager* Scaleform_Memory_pGlobalHeap;

struct CallFrame
{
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
};

void Scaleform_GFx_AS3_CallFrame_dtor(CallFrame* element);

struct PoolState
{
    uint64_t unk00;
    uint64_t mask;
    uint64_t count;
    uint64_t unk18;
    CallFrame** chunks;
};

void Scaleform_ArrayPagedBase_ClearAndRelease_AS3(PoolState* self)
{
    uint64_t chunkCount = (&self->count)[0];
    if (chunkCount != 0)
    {
        CallFrame** chunk = &self->chunks[chunkCount - 1];
        uint64_t mask = self->mask;
        uint64_t fullChunks = mask != 0 ? (mask >> 6) : 0;

        do
        {
            --self->count;
            uint64_t remaining = self->count;
            uint64_t toDestroy;
            if (remaining < fullChunks)
                toDestroy = 64;
            else if (remaining == fullChunks)
                toDestroy = (uint32_t)self->mask & 0x3f;
            else
                toDestroy = 0;

            CallFrame* element = *chunk - 1 + toDestroy;
            while (toDestroy != 0)
            {
                Scaleform_GFx_AS3_CallFrame_dtor(element);
                --element;
                --toDestroy;
            }

            (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(*chunk);
            --chunk;
        } while (self->count != 0);

        --self->count;
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(self->chunks);
    }

    self->unk18 = 0;
    self->count = 0;
    self->mask = 0;
    self->chunks = 0;
}
}   // namespace ns_Scaleform_ArrayPagedBase_ClearAndRelease_AS3

// @f4 0x142084ef0  Scaleform/gfx/GFx_DisplayObjContainer.h:90
namespace ns_Scaleform_GFx_DisplayObjContainer_ClearDisplayList {
struct DisplayObjContainer;

struct DisplayObjContainer
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
    void ClearDisplayList();
};

void Scaleform_GFx_DisplayObjectBase_SetDirtyFlag(void*);
void Scaleform_GFx_DisplayList_Clear(void*, void*);

void DisplayObjContainer::ClearDisplayList()
{
    Scaleform_GFx_DisplayList_Clear(&md8, this);
    Scaleform_GFx_DisplayObjectBase_SetDirtyFlag(this);
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_ClearDisplayList

// @f4 0x142084f20  Scaleform/gfx/as3/as3_movieroot.cpp:1418
namespace ns_Scaleform_GFx_AS3_MovieRoot_ClearDisplayList {
struct MovieRoot;
struct Object2;
struct DisplayObjContainer;

struct MovieRoot
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x50];
    DisplayObjContainer* m50; // +0x50
    unsigned char m58; // +0x58
};

struct DisplayObjContainer
{
    virtual void vf0();
    virtual void CreateRenderNode();
    virtual void GetMatrix();
    virtual void SetMatrix();
    virtual void GetMatrix3D();
    virtual void SetMatrix3D();
    virtual void GetProjectionMatrix3D();
    virtual void SetProjectionMatrix3D();
    virtual void ClearProjectionMatrix3D();
    virtual void GetViewMatrix3D();
    virtual void SetViewMatrix3D();
    virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective();
    virtual void UpdateTransform3D();
    virtual void Has3D();
    virtual void GetBlendMode();
    virtual void SetBlendMode();
    virtual void GetRatio();
    virtual void SetRatio();
    virtual void SetScale9Grid();
    virtual void PropagateScale9GridExists();
    virtual void SetX();
    virtual void GetX();
    virtual void SetY();
    virtual void GetY();
    virtual void SetZ();
    virtual void GetZ();
    virtual void SetXScale();
    virtual void GetXScale();
    virtual void SetYScale();
    virtual void GetYScale();
    virtual void SetZScale();
    virtual void GetZScale();
    virtual void SetRotation();
    virtual void GetRotation();
    virtual void SetXRotation();
    virtual void GetXRotation();
    virtual void SetYRotation();
    virtual void GetYRotation();
    virtual void SetFOV();
    virtual void GetFOV();
    virtual void SetFocalLength();
    virtual void GetFocalLength();
    virtual void SetProjectionCenter();
    virtual void GetProjectionCenter();
    virtual void SetWidth();
    virtual void GetWidth();
    virtual void SetHeight();
    virtual void GetHeight();
    virtual void GetMouseX();
    virtual void GetMouseY();
    virtual void GetAcceptAnimMoves();
    virtual void GetContinueAnimationFlag();
    virtual void SetAcceptAnimMoves();
    virtual void GetCacheAsBitmap();
    virtual void SetCacheAsBitmap();
    virtual void SetFilters();
    virtual void GetFilters();
    virtual void SetVisible();
    virtual void GetVisible();
    virtual void ForceShutdown();
    virtual void GetBounds();
    virtual void GetRectBounds();
    virtual void PointTestLocal();
    virtual void GetTopMostMouseEntity();
    virtual void GetCharacterDef();
    virtual void GetResourceMovieDef();
    virtual void GetFontManager();
    virtual void GetTopParent();
    virtual void GetRenderContainer();
    virtual void Restart();
    virtual void AdvanceFrame();
    virtual void OnEvent();
    virtual void OnEventLoad();
    virtual void OnUnloading();
    virtual void OnEventUnload();
    uint8_t pad8[0xd0];
    unsigned char md8; // +0xd8
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_LevelInfo(void*, void*, int);
void Scaleform_GFx_DisplayObjectBase_SetDirtyFlag(void*);
void Scaleform_GFx_DisplayList_Clear(void*, void*);

void Scaleform_GFx_AS3_MovieRoot_ClearDisplayList(MovieRoot* apArg1)
{
    void* value = apArg1->m10->m50;
    Scaleform_GFx_DisplayList_Clear(&apArg1->m10->m50->md8, apArg1->m10->m50);
    Scaleform_GFx_DisplayObjectBase_SetDirtyFlag(value);
    apArg1->m10->m50->OnEventUnload();
    apArg1->m10->m50->ForceShutdown();
    Scaleform_ArrayDataBase_ResizeNoConstruct_LevelInfo(&apArg1->m10->m58, &apArg1->m10->m58, 0);
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ClearDisplayList

// @f4 0x142084fb0  Scaleform/gfx/as3/as3_intervaltimer.cpp:125
namespace ns_Scaleform_GFx_AS3_IntervalTimer_ClearFor {
namespace Scaleform { namespace GFx {

class MovieDefImpl;

namespace AS3 {

struct DefImplHolder
{
    char pad00[0x170];
    MovieDefImpl* pDefImpl;                 // 0x170
};

struct TraitsOwner
{
    char pad00[0x98];
    DefImplHolder* pHolder;                 // 0x98

    bool IsFor(MovieDefImpl* defimpl) const { return pHolder->pDefImpl == defimpl; }
};

class Traits
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual TraitsOwner* GetOwner();        // 0x38
};

class Value
{
public:
    enum Kind { kObject = 10, kClass = 12, kFunction = 13, kThunk = 14, kThunkFunction = 15 };

    unsigned Flags;
    char pad04[0x0c];
    void* pObject;                          // 0x10
    char pad18[0x20 - 0x18];

    unsigned GetKind() const { return Flags & 0x1f; }
    bool IsNullObject() const
    {
        unsigned kind = GetKind();
        return (kind - kClass <= 3 || kind == kObject) && pObject == 0;
    }
};

class VM
{
public:
    Traits& GetValueTraits(const Value& v) const;
};

struct ASMovieRoot
{
    char pad00[0x48];
    VM* pVM;                                // 0x48
};

namespace Instances { namespace fl_utils {
class Timer
{
public:
    char pad00[0x28];
    Traits* pTraits;                        // 0x28
};
}}

}

class MovieImpl
{
public:
    char pad00[0x18];
    AS3::ASMovieRoot* pASMovieRoot;         // 0x18
};

class ASIntervalTimerIntf
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Clear();                   // 0x20
};

namespace AS3 {

// src: RTTI
class IntervalTimer : public ASIntervalTimerIntf
{
public:
    virtual bool ClearFor(MovieImpl* proot, MovieDefImpl* defimpl);

    char pad08[0x10 - 0x8];
    Value Function;                         // 0x10
    Instances::fl_utils::Timer* TimerObj;   // 0x30
};

// src: PC_PDB_2019 0x142084fb0
bool IntervalTimer::ClearFor(MovieImpl* proot, MovieDefImpl* defimpl)
{
    if (!Function.IsNullObject())
    {
        Traits& traits = proot->pASMovieRoot->pVM->GetValueTraits(Function);
        TraitsOwner* owner = traits.GetOwner();
        if (owner && owner->IsFor(defimpl))
        {
            Clear();
            return true;
        }
    }
    if (TimerObj)
    {
        TraitsOwner* owner = TimerObj->pTraits->GetOwner();
        if (owner && owner->IsFor(defimpl))
        {
            Clear();
            return true;
        }
    }
    return false;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_IntervalTimer_ClearFor

// @f4 0x142085080  Scaleform/gfx/as3/as3_vm.cpp:1677
namespace ns_Scaleform_GFx_AS3_CallFrame_ClearOpStack {
struct VM
{
    uint8_t unk000[0xa8];
    uint8_t flag;
};

struct VMAbcFile
{
    uint8_t unk00[0x28];
    VM* VMRef;
};

struct CallFrame
{
    uint8_t flag;
    uint8_t unk01[0x27];
    VMAbcFile* middle;
    uint8_t unk30[0x20];
    void* target;
    void ClearOpStack();
};

void Scaleform_GFx_AS3_ValueStack_PopReserved(void* arg, void* target, uint8_t flag);

void CallFrame::ClearOpStack()
{
    VM* inner = middle->VMRef;
    void* base = (uint8_t*)inner + 0x40;
    if (flag == 0 && inner->flag == 0)
        return Scaleform_GFx_AS3_ValueStack_PopReserved(base, target, 1);
    return Scaleform_GFx_AS3_ValueStack_PopReserved(base, target, 0);
}
}   // namespace ns_Scaleform_GFx_AS3_CallFrame_ClearOpStack

// @f4 0x1420850c0  Scaleform/gfx/as3/as3_vm.h:741
namespace ns_Scaleform_GFx_AS3_CallFrame_ClearScopeStack {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    template<class T, int SID>
    struct AllocatorDH
    {
        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T();
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }

        const MemoryHeap* pHeap;
    };

    template<class ArrayData>
    class ArrayBase
    {
    public:
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayData Data;
    };

    template<class T, int SID, class SizePolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
    };

    namespace GFx { namespace AS3
    {
        class ValueRegisterFile;
        class VMAbcFile;
        class Traits;

        class Value
        {
        public:
            Value() : Flags(0), Bonus(0) {}

            unsigned long Flags;
            void*         Bonus;
            void*         VS1;
            void*         VS2;
        };

        class CallFrame
        {
        public:
            void ClearScopeStack();

            bool                                          DiscardResult;
            bool                                          ACopy;
            UPInt                                         ScopeStackBaseInd;
            const UPInt*                                  CP;
            ValueRegisterFile*                            pRegisterFile;
            MemoryHeap*                                   pHeap;
            VMAbcFile*                                    pFile;
            UPInt                                         MBIIndex;
            const ArrayDH<Value, 2, ArrayDefaultPolicy>*  pSavedScope;
            const Traits*                                 OriginationTraits;
            ArrayDH<Value, 2, ArrayDefaultPolicy>*        pScopeStack;
        };

        // Drops the scopes this frame pushed.
        // src: PC_PDB_2019 0x1420850c0
        void CallFrame::ClearScopeStack()
        {
            pScopeStack->Resize(ScopeStackBaseInd);
        }
    } }
}
}   // namespace ns_Scaleform_GFx_AS3_CallFrame_ClearScopeStack

// @f4 0x142085130  Scaleform/gfx/as3/as3_avmbutton.h:86
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_AvmButton_CloneInternalData() {
}

// @f4 0x142085140  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:88
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_AvmDisplayObjContainer_CloneInternalData() {
}

// @f4 0x142085150  Scaleform/gfx/as3/as3_avminteractiveobj.cpp:84
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_AvmInteractiveObj_CloneInternalData() {
}

// @f4 0x142085160  Scaleform/gfx/as3/as3_avmsprite.cpp:63
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_AvmSprite_CloneInternalData() {
}

// @f4 0x142085180  Scaleform/gfx/as3/as3_avmtextfield.h:111
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_AvmTextField_CloneInternalData() {
}

// @f4 0x142085190  Scaleform/render/render_shapedatafloat.h:171
void Scaleform_Render_ShapeDataFloatTempl_LineTo_Array(void* object, float a, float b);

void Scaleform_Render_ShapeDataFloatTempl_ClosePath(void* object)
{
    float* f = (float*)object;
    float v54 = f[0x54 / 4];
    float v5c = f[0x5c / 4];
    if (v5c != v54 || f[0x60 / 4] != f[0x58 / 4])
    {
        Scaleform_Render_ShapeDataFloatTempl_LineTo_Array(object, v54, f[0x58 / 4]);
    }
}

// @f4 0x1420852b0  Scaleform/gfx/as3/as3_traits.cpp:1504
void Scaleform_GFx_AS3_ClassTraits_Traits_CoerceValue();

void Scaleform_GFx_AS3_ClassTraits_Traits_Coerce(void)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_CoerceValue();
    return;
}

// @f4 0x1420852c0  Scaleform/gfx/as3/as3_vm.cpp:6302
namespace ns_Scaleform_GFx_AS3_Impl_CoerceInternal {
typedef uint64_t code_t(...);

struct VM
{
    uint8_t pad0[0xf0];
    int64_t count;
    uint8_t padf8[0x10];
    int64_t** pages;
    uint8_t pad110[0x90];
    int64_t domain;
};

struct VMVolatile
{
    uint8_t pad0[0xf0];
    volatile int64_t count;
};

extern uint8_t Scaleform_GFx_AS3_VMAppDomain_Enabled;
void Scaleform_GFx_AS3_Value_Assign_AS3_All(int64_t, int64_t);
int64_t Scaleform_GFx_AS3_VM_Resolve2ClassTraits_TypeInfo(int64_t, int64_t, int64_t);

void Scaleform_GFx_AS3_Impl_CoerceInternal(VM* vm, int64_t ti, int64_t to, int64_t from)
{
    char ok;
    int64_t domain;

    if (vm->count != 0 && Scaleform_GFx_AS3_VMAppDomain_Enabled != 0) {
        uint64_t last = (uint64_t)(((VMVolatile*)vm)->count - 1);
        int64_t** pages = vm->pages;
        int64_t page = (int64_t)(pages[last >> 6]);
        int64_t elem = *(int64_t*)(page + (last & 0x3f) * 0x88 + 0x28);
        domain = *(int64_t*)(elem + 0x30);
    } else {
        domain = vm->domain;
    }
    int64_t* traits = (int64_t*)Scaleform_GFx_AS3_VM_Resolve2ClassTraits_TypeInfo((int64_t)vm, ti, domain);
    if (traits != 0 && (ok = (char)((**(code_t**)(*traits + 0x58))(traits, from, to)), ok != 0)) {
        return;
    }
    Scaleform_GFx_AS3_Value_Assign_AS3_All(to, from);
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_CoerceInternal

// @f4 0x142085360  Scaleform/gfx/as3/as3_traits.cpp:1509
namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_CoerceValue {
// src: PC_PDB_2019 0x142085360 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, enum values, helpers)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Object;
            class Class;
            class VM;
            class Value;

            // src: PDB 1.10.155 (enum values)
            enum BuiltinTraitsType
            {
                Traits_Unknown = 0,
                Traits_Boolean = 1,
                Traits_SInt = 2,
                Traits_UInt = 3,
                Traits_Number = 4,
                Traits_String = 5,
                Traits_Namespace = 6,
                Traits_Array = 7,
                Traits_Date = 8,
                Traits_Function = 9
            };

            // src: PDB 1.10.155 (members, GetTraitsType, GetVM)
            class Traits
            {
            public:
                BuiltinTraitsType GetTraitsType() const { return TraitsType; }
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x78];
                BuiltinTraitsType TraitsType;
                VM* pVM;
            };

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (base, IsParentTypeOf, CoerceValue)
                class Traits : public AS3::Traits
                {
                public:
                    bool IsParentTypeOf(const Traits& other) const;
                    bool CoerceValue(const Value& value, Value& result) const;
                };

                namespace fl
                {
                    class Object : public Traits
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator*)
            template <class T>
            class SPtr
            {
            public:
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (layout, member)
            class Object
            {
            public:
                AS3::Traits& GetTraits() const { return *pTraits; }

                uint8_t unknown000[0x28];
                SPtr<AS3::Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            // src: PDB 1.10.155 (base, GetClassTraits)
            class Class : public Object
            {
            public:
                const ClassTraits::Traits& GetClassTraits() const
                {
                    return static_cast<const ClassTraits::Traits&>(GetTraits());
                }
            };

            // src: PDB 1.10.155 (members, kinds, accessors, SetNull, SetNumber, Assign, assignment)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                union V1U
                {
                    long VInt;
                    unsigned long VUInt;
                    Object* VObj;
                    Class* VClass;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                KindType GetKind() const { return (KindType)(Flags & 0x1f); }   // the kind bits
                long AsInt() const { return value.VS._1.VInt; }
                unsigned long AsUInt() const { return value.VS._1.VUInt; }
                Object* GetObject() const { return value.VS._1.VObj; }
                const Class& AsClass() const { return *value.VS._1.VClass; }

                void SetNull();
                void SetNumber(double number);
                void Assign(const Value& other);

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                unsigned long Flags;
                uint8_t unknown004[0xc];
                VU value;
            };

            // src: PDB 1.10.155 (members, GetClassTraits, GetClassTraitsObject, IsObject)
            class VM
            {
            public:
                const ClassTraits::Traits& GetClassTraits(const Value& value) const;
                ClassTraits::fl::Object& GetClassTraitsObject() const { return *TraitsObject; }
                bool IsObject(const ClassTraits::Traits& traits) const { return &traits == &GetClassTraitsObject(); }

                uint8_t unknown000[0x1d8];
                SPtr<ClassTraits::fl::Object> TraitsObject;
            };

            namespace ClassTraits
            {
                bool Traits::CoerceValue(const Value& value, Value& result) const
                {
                    // primitives coerce to their own type and to Object; integers also to Number
                    VM& vm = GetVM();
                    const BuiltinTraitsType type = GetTraitsType();

                    switch (value.GetKind())
                    {
                    case Value::kUndefined:
                        result.SetNull();
                        break;
                    case Value::kInt:
                        if (!vm.IsObject(*this) && type != Traits_Number && type != Traits_SInt)
                        {
                            return false;
                        }
                        result.SetNumber(value.AsInt());
                        break;
                    case Value::kUInt:
                        if (!vm.IsObject(*this) && type != Traits_Number && type != Traits_UInt)
                        {
                            return false;
                        }
                        result.SetNumber(value.AsUInt());
                        break;
                    case Value::kThunk:
                    case Value::kVTableInd:
                        if (!vm.IsObject(*this) && type != Traits_Function)
                        {
                            return false;
                        }
                        result = value;
                        break;
                    case Value::kBoolean:
                        if (!vm.IsObject(*this) && type != Traits_Boolean)
                        {
                            return false;
                        }
                        result = value;
                        break;
                    case Value::kNumber:
                        if (!vm.IsObject(*this) && type != Traits_Number)
                        {
                            return false;
                        }
                        result = value;
                        break;
                    case Value::kString:
                        if (!vm.IsObject(*this) && type != Traits_String)
                        {
                            return false;
                        }
                        result = value;
                        break;
                    case Value::kNamespace:
                        if (!vm.IsObject(*this) && type != Traits_Namespace)
                        {
                            return false;
                        }
                        result = value;
                        break;
                    case Value::kFunction:
                    case Value::kObject:
                    case Value::kThunkFunction:
                        if (value.GetObject())
                        {
                            const Traits& other = vm.GetClassTraits(value);
                            if (IsParentTypeOf(other))
                            {
                                result = value;
                            }
                            else
                            {
                                return false;
                            }
                        }
                        else
                        {
                            result = value;
                        }
                        break;
                    case Value::kThunkClosure:
                    case Value::kVTableIndClosure:
                        result = value;
                        break;
                    case Value::kClass:
                        if (IsParentTypeOf(value.AsClass().GetClassTraits()))
                        {
                            result = value;
                        }
                        else
                        {
                            return false;
                        }
                        break;
                    default:
                        break;
                    }

                    return true;
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_CoerceValue

// @f4 0x142085e10  Scaleform/gfx/as3/as3_movieroot.cpp:4518
namespace ns_Scaleform_GFx_AS3_MemoryContextImpl_HeapLimit_Collect {
struct HeapLimit;
struct MemoryContextImpl;
struct ASRefCountCollector;
struct MemoryHeap;

struct HeapLimit
{
    uint8_t pad0[0x10];
    MemoryContextImpl* MemContext; // +0x10
    uint8_t pad18[0x8];
    void* LastCollectionFootprint; // +0x20
    void* Collect(MemoryHeap* apArg2);
};

struct MemoryContextImpl
{
    uint8_t pad0[0x20];
    ASRefCountCollector* ASGC; // +0x20
    void* TextAllocator; // +0x28
};

struct ASRefCountCollector
{
    uint8_t pad0[0xac];
    int MaxRootCount; // +0xac
    int PeakRootCount; // +0xb0
    uint8_t padb4[0x14];
    int PresetMaxRootCount; // +0xc8
    uint8_t padcc[0x14];
    int CollectionScheduledFlags; // +0xe0
    unsigned char SuspendCnt; // +0xe4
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void* vf20();
};

void Scaleform_GFx_AS3_ASRefCountCollector_ForceCollect(void*, int, int);
void Scaleform_Render_Text_Allocator_FlushParagraphFormatCache(void*, unsigned char);
void Scaleform_Render_Text_Allocator_FlushTextFormatCache(void*, unsigned char);

void* HeapLimit::Collect(MemoryHeap* heap)
{
    if (MemContext->TextAllocator != 0)
    {
        Scaleform_Render_Text_Allocator_FlushTextFormatCache(MemContext->TextAllocator, 1);
        Scaleform_Render_Text_Allocator_FlushParagraphFormatCache(MemContext->TextAllocator, 1);
    }
    if (MemContext->ASGC->SuspendCnt > 0)
    {
        MemContext->ASGC->CollectionScheduledFlags = 0xa;
    }
    else
    {
        ASRefCountCollector* value5 = MemContext->ASGC;
        Scaleform_GFx_AS3_ASRefCountCollector_ForceCollect(MemContext->ASGC, 0, 0 + 2);
        int value7 = value5->PresetMaxRootCount;
        value5->PeakRootCount = 0;
        value5->MaxRootCount = value7;
    }
    void* result4 = heap->vf20();
    LastCollectionFootprint = result4;
    return result4;
}
}   // namespace ns_Scaleform_GFx_AS3_MemoryContextImpl_HeapLimit_Collect

// @f4 0x142085fd0  Scaleform/kernel/sf_allocator.h:326
namespace ns_Scaleform_ConstructorMov_Scaleform_Render_FillStyleType_Construct {
struct CopyTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
};

struct FillStyleType
{
    uint32_t Color;
    uint32_t unk04;
    void* pFill_pObject;
};

void Scaleform_RefCountImpl_AddRef(void* ptr);

void Scaleform_ConstructorMov_Scaleform_Render_FillStyleType_Construct(CopyTarget* p, FillStyleType* source)
{
    if (p == 0)
        return;
    p->unk00 = source->Color;
    if (source->pFill_pObject != 0)
        Scaleform_RefCountImpl_AddRef(source->pFill_pObject);
    p->unk08 = source->pFill_pObject;
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Render_FillStyleType_Construct

// @f4 0x142086300  Scaleform/kernel/sf_allocator.h:326
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct {
// src: PC_PDB_2019 0x142086300
namespace Scaleform {
namespace GFx {
namespace AS3 {

class ValueExtra {
public:
    int refs;
};

class ObjectA {
public:
    char pad[0x18];
    int refs;
};

class ObjectB {
public:
    char pad[0x20];
    unsigned long refs;
};

class ValueVU {
public:
    ObjectB* first;
    ObjectB* second;
};

class Value {
public:
    unsigned long Flags;
    ValueExtra* Bonus;
    ValueVU value;
};

} // namespace AS3
} // namespace GFx

template <class T>
struct ConstructorMov {
    static void Construct(void* p, const T& source);
};

template <>
void ConstructorMov<GFx::AS3::Value>::Construct(void* p, const GFx::AS3::Value& source) {
    if (!p)
        return;
    GFx::AS3::Value* dst = static_cast<GFx::AS3::Value*>(p);
    dst->Flags = source.Flags;
    dst->Bonus = source.Bonus;
    dst->value = source.value;

    const unsigned long flags = source.Flags;
    const int type = static_cast<int>(flags & 0x1f);
    if (type <= 9)
        return;
    if (((unsigned char)(flags >> 9)) & 1) {
        ++source.Bonus->refs;
        return;
    }
    switch (type) {
    case 10:
        ++reinterpret_cast<GFx::AS3::ObjectA*>(source.value.first)->refs;
        return;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    case 16:
    case 17:
        break;
    default:
        return;
    }
    GFx::AS3::ObjectB* obj = (type <= 15) ? source.value.first : source.value.second;
    if (!obj)
        return;
    obj->refs = (obj->refs + 1) & 0x8fbfffffUL;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct

// @f4 0x142086380  Scaleform/kernel/sf_allocator.h:270
namespace ns_Scaleform_ConstructorPOD_unsigned_char_Construct {
namespace Scaleform {
template<class T> class ConstructorPOD { public: static void Construct(void* p, const T& source); };
// src: PC_PDB_2019 0x142086380
template<> void ConstructorPOD<unsigned char>::Construct(void* p, const unsigned char& source) { *static_cast<unsigned char*>(p) = source; }
}
}   // namespace ns_Scaleform_ConstructorPOD_unsigned_char_Construct

// @f4 0x142086390  Scaleform/kernel/sf_allocator.h:270
// Copies the leading pointer-sized value from src into dst.
void Scaleform_ConstructorPOD_Scaleform_GFx_AS3_VMAbcFile_Construct(void** dst, void** src) {
    *dst = *src;
}

// @f4 0x1420863a0  Scaleform/kernel/sf_allocator.h:270
namespace ns_Scaleform_ConstructorPOD_Scaleform_GFx_AS3_Tracer_Recalculate_Construct {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct Tracer {
    struct Recalculate {
        uint64_t unknown000;
        uint64_t unknown008;
    };
};

}
}
}

void Scaleform_ConstructorPOD_Scaleform_GFx_AS3_Tracer_Recalculate_Construct(void *p, const Scaleform::GFx::AS3::Tracer::Recalculate &source)
{
    Scaleform::GFx::AS3::Tracer::Recalculate *destination = (Scaleform::GFx::AS3::Tracer::Recalculate *)p;
    destination->unknown000 = source.unknown000;
    destination->unknown008 = source.unknown008;
}
}   // namespace ns_Scaleform_ConstructorPOD_Scaleform_GFx_AS3_Tracer_Recalculate_Construct

// @f4 0x1420863b0  Scaleform/kernel/sf_allocator.h:270
void Scaleform_ConstructorPOD_Construct_GFx(uint32_t *p,uint32_t *source)
{
  *p = *source;
  p[1] = source[1];
  p[2] = source[2];
  p[3] = source[3];
  p[4] = source[4];
  return;
}

// @f4 0x1420863d0  Scaleform/kernel/sf_allocator.h:270
// Copies the leading pointer-sized value from src into dst.
void Scaleform_ConstructorPOD_unsigned_int64_Construct(void** dst, void** src) {
    *dst = *src;
}

// @f4 0x1420863e0  Scaleform/gfx/as3/as3_object.cpp:1966
namespace ns_Scaleform_GFx_AS3_Class_Construct {
struct Class;
struct Value;
struct VM;
struct Traits;
struct ASStringNode;

struct Object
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
    virtual void vf13(bool);
};

struct Value
{
    uint32_t flags;
    uint8_t pad4[12];
    Object* obj;
};

struct ClassInfo
{
    uint8_t pad0[0x80];
    VM* vm;
    uint8_t pad88[0x40];
    Traits* traits;
};

struct Class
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
    virtual uint8_t* vf20(void* result, Value& _this);
    virtual void vf21(Value& _this, unsigned int argc, Value const* argv);

    uint8_t pad8[0x20];
    ClassInfo* info;
};

struct Traits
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
    virtual void vf11(Value& _this, Traits* traits);
};

struct ASStringNode
{
    uint8_t pad0[0x18];
    int refCount;
};

struct Error
{
    void* m0;
    ASStringNode* message;
};

extern unsigned char Scaleform_GFx_AS3_fl_errors_MemoryErrorTI[];
extern "C" void* Scaleform_GFx_AS3_VM_Error_ctor(void*, int, void*);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(void*, void*, void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_GFx_AS3_Class_Construct(Class* apThis, Value& _this, unsigned int argc, Value const* argv, bool extCall)
{
    Traits* traits = apThis->info->traits;
    VM* vm = apThis->info->vm;
    traits->vf11(_this, traits);

    uint32_t type = _this.flags & 0x1f;
    if ((type - 0xc <= 3 || type == 0xa) && _this.obj == 0)
    {
        Error err;
        void* pErr = Scaleform_GFx_AS3_VM_Error_ctor(&err, 0x3e8, vm);
        Scaleform_GFx_AS3_VM_ThrowErrorInternal(vm, pErr, Scaleform_GFx_AS3_fl_errors_MemoryErrorTI);
        ASStringNode* node = err.message;
        if (--node->refCount == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
        }
    }

    uint8_t resBuf[8];
    uint8_t* res = apThis->vf20(resBuf, _this);
    if (*res != 0)
    {
        _this.obj->vf13(extCall);
        apThis->vf21(_this, argc, argv);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Class_Construct

// @f4 0x1420864c0  Scaleform/gfx/as3/as3_instance.cpp:401
namespace ns_Scaleform_GFx_AS3_Instance_Construct {
struct RefTarget;

struct Instance
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    void* pTraits;
};

struct Inner
{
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
    void* unk80;
};

struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;
};

extern const char Scaleform_GFx_AS3_fl_TypeErrorTI;

void* Scaleform_GFx_AS3_VM_Error_ctor(void* out, int id, void* owner);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(void* target, void* arg, const char* name);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget*);

void Scaleform_GFx_AS3_Instance_Construct(Instance* owner)
{
    Inner* inner = (Inner*)owner->pTraits;
    void* target = inner->unk80;

    uint64_t out[2];
    void* result = Scaleform_GFx_AS3_VM_Error_ctor(&out, 0x45b, target);
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(target, result, &Scaleform_GFx_AS3_fl_TypeErrorTI);

    RefCounted* ref = (RefCounted*)out[1];
    if (--ref->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefTarget*)ref);
}
}   // namespace ns_Scaleform_GFx_AS3_Instance_Construct

// @f4 0x142086510  Scaleform/gfx/as3/as3_vm.cpp:4749
namespace ns_Scaleform_GFx_AS3_VM_Construct {
namespace Scaleform { namespace GFx { namespace AS3 {

struct VMAppDomain;
struct TypeInfo;
struct Value;
struct Class;

struct ASStringNode
{
    uint8_t pad00[0x18];
    int32_t refCount;
};

struct StringDataPtr
{
    const char* text;
    size_t length;
};

struct ClassVTable
{
    uint8_t pad00[0x60];
    void (*Construct)(Class* cls, Value& result, unsigned int argc, Value const* argv, bool extCall);
};

struct Class
{
    ClassVTable* vtable;
    uint8_t pad08[0x18];
    uint32_t refCount;

    void Construct(Value& result, unsigned int argc, Value const* argv, bool extCall)
    {
        ClassVTable* table = vtable;
        table->Construct(this, result, argc, argv, extCall);
    }
};

struct Value
{
    int32_t flags;
    uint8_t pad04[4];
    void* counter;
    Class* cls;
    ASStringNode* node;

    Value()
    {
        flags = 0;
        counter = nullptr;
    }
};

struct GlobalObject
{
    void** vtable;
};
extern GlobalObject* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value& value);

struct VMError
{
    uint8_t pad00[8];
    ASStringNode* node;

    VMError()
    {
    }
};

struct VM
{
    uint8_t pad00[0xa8];
    bool HandleException;
    uint8_t padA9[0x47];
    uint64_t stackCount;

    bool Construct(char const* gname, VMAppDomain& appDomain, Value& result, unsigned int argc, Value const* argv, bool extCall);
};

}}}

using namespace Scaleform::GFx::AS3;

extern const unsigned char Scaleform_GFx_AS3_fl_ReferenceErrorTI[];

extern "C" Class* Scaleform_GFx_AS3_VM_GetClass(VM& vm, StringDataPtr const& key, VMAppDomain& appDomain);
extern "C" VMError* Scaleform_GFx_AS3_VM_Error_ctor(VMError& error, int id, VM& vm);
extern "C" void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM& vm, VMError const* error, const void* typeInfo);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

namespace Scaleform { namespace GFx { namespace AS3 {

// src: PC_PDB_2019 0x142086510
bool VM::Construct(char const* gname, VMAppDomain& appDomain, Value& result, unsigned int argc, Value const* argv, bool extCall)
{
    Value& out = result;
    void* counter = nullptr;
    uint64_t savedStackCount = stackCount;
    int state = 0;
    StringDataPtr key;
    VMError error;
    Value value;
    bool ok;

    key.text = gname;
    key.length = gname ? strlen(gname) : 0;

    Class* cls = Scaleform_GFx_AS3_VM_GetClass(*this, key, appDomain);
    if (cls)
    {
        value.node = error.node;
        unsigned int count = cls->refCount;
        value.cls = cls;
        ++count;
        state = 13;
        count &= 0x8fbfffff;
        value.flags = state;
        (&cls->refCount)[0] = count;
        cls->Construct(out, argc, argv, extCall);
        if (!HandleException)
        {
            ok = stackCount > savedStackCount;
            goto done;
        }
    }
    else if (!HandleException)
    {
        VMError* err = Scaleform_GFx_AS3_VM_Error_ctor(error, 0x429, *this);
        Scaleform_GFx_AS3_VM_ThrowErrorInternal(*this, err, (const void*)&Scaleform_GFx_AS3_fl_ReferenceErrorTI);
        ASStringNode* node = error.node;
        if (!--node->refCount)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
    ok = false;

done:
    if ((state & 0x1f) > 9)
    {
        if (((unsigned char)((unsigned int)state >> 9) & 1) != 0)
        {
            if (--*(int32_t*)counter == 0)
            {
                GlobalObject* obj = Scaleform_Memory_pGlobalHeap;
                ((void (*)(GlobalObject*, int))obj->vtable[12])(obj, 0);
            }
        }
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(value);
    }
    return ok;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_VM_Construct

// @f4 0x1420868a0  Scaleform/kernel/sf_allocator.h:352
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray {
namespace Scaleform
{

template <class T>
class ConstructorMov
{
public:
    static void ConstructArray(void* p, unsigned __int64 count, const T* psource);
};

namespace GFx
{
namespace AS3
{

struct WeakProxy
{
    uint32_t RefCount;
};

struct ASStringNode
{
    uint8_t pad00[0x18];
    uint32_t RefCount;
};

struct GASRefCountBase
{
    uint8_t pad00[0x20];
    uint32_t RefCount;

    void AddRef()
    {
        RefCount = (RefCount + 1) & 0x8FBFFFFFU;
    }
};

class Value
{
public:
    enum Kind
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString = 10,
        kObject = 11,
        kNamespace = 12,
        kFunction = 13,
        kClass = 14,
        kInstance = 15,
        kThunkClosure = 16,
        kVtableClosure = 17
    };

    union Extra
    {
        WeakProxy* pWeakProxy;
    };

    struct V1U
    {
        union
        {
            ASStringNode* VStr;
            GASRefCountBase* VObj;
            uint64_t raw;
        };
    };

    struct V2U
    {
        union
        {
            GASRefCountBase* VObj;
            uint64_t raw;
        };
    };

    struct VU
    {
        V1U _1;
        V2U _2;
    };

    Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , value(other.value)
    {
        other.AddRefInternal();
    }

    Kind GetKind() const
    {
        return static_cast<Kind>(Flags & 0x1F);
    }

    bool IsWeakRef() const
    {
        return (Flags & 0x200) != 0;
    }

    void AddRefInternal() const
    {
        if (GetKind() > kClassTraits)
        {
            if (IsWeakRef())
            {
                ++Bonus.pWeakProxy->RefCount;
            }
            else
            {
                switch (GetKind())
                {
                case kString:
                    ++value._1.VStr->RefCount;
                    break;
                case kObject:
                case kNamespace:
                case kFunction:
                case kClass:
                case kInstance:
                    if (value._1.VObj)
                    {
                        value._1.VObj->AddRef();
                    }
                    break;
                case kThunkClosure:
                case kVtableClosure:
                    if (value._2.VObj)
                    {
                        value._2.VObj->AddRef();
                    }
                    break;
                default:
                    break;
                }
            }
        }
    }

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

} // namespace AS3
} // namespace GFx

// src: PC_PDB_2019 0x1420868a0
template <>
void ConstructorMov<GFx::AS3::Value>::ConstructArray(void* p, unsigned __int64 count, const GFx::AS3::Value* psource)
{
    GFx::AS3::Value* dst = static_cast<GFx::AS3::Value*>(p);
    for (unsigned __int64 i = 0; i < count; ++i, ++dst, ++psource)
    {
        new (dst) GFx::AS3::Value(*psource);
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray

// @f4 0x142086960  Scaleform/kernel/sf_allocator.h:281
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorPOD_unsigned_char_ConstructArray() {
}

// @f4 0x142086970  Scaleform/kernel/sf_allocator.h:281
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorPOD_Scaleform_GFx_AS3_VMAbcFile_ConstructArray() {
}

// @f4 0x142086980  Scaleform/kernel/sf_allocator.h:291
// src: REASONED (no name in the shared symbol map; copies a run of 20-byte records)
void Scaleform_ConstructorPOD_ConstructArray_GFx(void* dst, unsigned __int64 count, const void* src)
{
    memcpy(dst, src, count * 20);
}

// @f4 0x1420869a0  Scaleform/kernel/sf_allocator.h:281
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorPOD_unsigned_int64_ConstructArray_AS3_All() {
}

// @f4 0x1420869b0  Scaleform/kernel/sf_allocator.h:291
void* memcpy_2(void* dest, const void* src, uint64_t size);

void* Scaleform_ConstructorPOD_unsigned_int64_ConstructArray_AS3_All_2(void* dest, uint64_t count, const void* src)
{
    return memcpy_2(dest, src, count * 8);
}

// @f4 0x142086c80  Scaleform/render/Render_Context.h:966
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ConstructCopy_TreeShape {
extern int Scaleform_Render_ContextImpl_ConstructCopyCalls;
extern uint8_t Scaleform_Render_TreeShape_NodeData_vftable;

struct MeshProvider_RCImpl {
    virtual void unk00();
    virtual void unk08();
};

struct RefObject {
    uint64_t unk00;
    uint64_t unk08;
    MeshProvider_RCImpl unk10;
};

struct Object {
    void* unk00;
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
    RefObject* unk90;
    int unk98;
};

void* Scaleform_Render_LinearHeap_Alloc(void* allocator, uint32_t size);
void Scaleform_Render_TreeNode_NodeData_ctor_AS3_All(Object* destination, Object* source);

Object* Scaleform_Render_ContextImpl_ContextData_ImplMixin_ConstructCopy_TreeShape(Object* source, void* heap)
{
    ++Scaleform_Render_ContextImpl_ConstructCopyCalls;
    Object* result = (Object*)Scaleform_Render_LinearHeap_Alloc(heap, 0xa0);
    if (result != 0) {
        Scaleform_Render_TreeNode_NodeData_ctor_AS3_All(result, source);
        result->unk00 = &Scaleform_Render_TreeShape_NodeData_vftable;
        RefObject* ref = source->unk90;
        if (ref != 0)
            ref->unk10.unk08();
        result->unk90 = source->unk90;
        result->unk98 = source->unk98;
        return result;
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ConstructCopy_TreeShape

// @f4 0x142086d60  Scaleform/gfx/as3/as3_traits.cpp:1298
namespace ns_Scaleform_GFx_AS3_Traits_ConstructTail {
namespace Scaleform { namespace GFx { namespace AS3 {
class Object;
class AbsoluteIndex {
    ptrdiff_t Index;
public:
    explicit AbsoluteIndex(ptrdiff_t i) : Index(i) {}
    bool operator<(size_t other) const { return Index < 0 ? true : static_cast<size_t>(Index) < other; }
    unsigned Get() const { return static_cast<unsigned>(Index); }
};

class Value {
    unsigned Flags;
    void* Extra;
    uint64_t Data;
public:
    Value() : Flags(0), Extra(0) {}
};
class SlotInfo {
    unsigned Attributes : 8;
    unsigned Storage : 2;
    signed BindingType : 5;
    signed Offset : 17;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
public:
    void Construct(Object& obj) const {
        if (Storage) return;
        char* address = reinterpret_cast<char*>(&obj) + Offset;
        switch (BindingType) {
        case 2: new (address) Value(); break;
        case 3: if (address) *reinterpret_cast<void**>(address) = 0; break;
        case 9: *reinterpret_cast<void**>(address) = 0; break;
        }
    }
};

class Slots {
    struct Pair { void* Key; ptrdiff_t Prev; SlotInfo Value; };
    size_t FirstOwnSlotNum;
    const Slots* Parent;
    struct SlotArray {
        Pair* Data;
        size_t Size, Capacity;
        const Pair& operator[](size_t i) const { return Data[i]; }
    } VArray;
    void* Set;
public:
    size_t GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.Size; }
    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const {
        if (ind < FirstOwnSlotNum) return Parent->GetSlotInfo(ind);
        return VArray[ind.Get() - FirstOwnSlotNum].Value;
    }
};
class GASRefCountBase {
    void* unk00;
    size_t unk08, unk10, unk18, unk20;
};
class Traits : public GASRefCountBase, public Slots {
    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }
    void ConstructTail(Object& obj) const;
};

// src: PC_PDB_2019 0x142086d60
void Traits::ConstructTail(Object& obj) const {
    const size_t size = GetSlotInfoNum();
    for (size_t i = 0; i < size; ++i)
        GetSlotInfo(AbsoluteIndex(i)).Construct(obj);
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Traits_ConstructTail

// @f4 0x142086ea0  Scaleform/gfx/as3/as3_object.cpp:579
namespace ns_Scaleform_GFx_AS3_Multiname_ContainsNamespace {
// src: PC_PDB_2019 0x142086ea0

namespace Scaleform {

typedef size_t UPInt;

template <class T, int SID = 2>
struct AllocatorLH {};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase {
public:
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    UPInt GetSize() const { return Size; }
    T& operator[](UPInt index) { return Data[index]; }
    const T& operator[](UPInt index) const { return Data[index]; }
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH : public ArrayDataBase<T, AllocatorLH<T, SID>, SizePolicy> {};

namespace GFx {

typedef struct {
    char pad[0x1c];
    unsigned int HashFlags;
} ASStringNode;

class ASString {
public:
    ASStringNode* pNode;

    bool operator==(const ASString& other) const {
        return pNode == other.pNode;
    }
};

namespace AS3 {

class GASRefCountBase {
public:
    virtual ~GASRefCountBase() {}
    char pad[0x20];
};

template <class T>
class SPtr {
public:
    T* pObject;

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
};

namespace Abc {
enum MultinameKind {
    MN_QName = 0,
    MN_Multiname = 2
};
}

namespace Instances {
namespace fl {

class Namespace : public GASRefCountBase {
public:
    unsigned __int64 Kind : 4;
    unsigned __int64 IsInterface : 1;
    unsigned __int64 pad_28 : 59;
    void* VMRef; // offset 48 (0x30)
    ASString Uri; // offset 56 (0x38)
    void* pFactory; // offset 64 (0x40)
    char Prefix[32]; // offset 72 (0x48)

    bool operator==(const Namespace& other) const {
        return Uri == other.Uri && Kind == other.Kind;
    }
};

} // namespace fl
} // namespace Instances

class NamespaceSet : public GASRefCountBase {
public:
    ArrayLH<SPtr<Instances::fl::Namespace> > Namespaces;

    const ArrayLH<SPtr<Instances::fl::Namespace> >& GetNamespaces() const {
        return Namespaces;
    }
};

class Multiname {
public:
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    char Name[32];

    inline bool IsMultiname() const {
        return (Kind & 3) == 2;
    }

    const Instances::fl::Namespace& GetNamespace() const {
        return *reinterpret_cast<const Instances::fl::Namespace*>(Obj.GetPtr());
    }

    const NamespaceSet& GetNamespaceSet() const {
        return *reinterpret_cast<const NamespaceSet*>(Obj.GetPtr());
    }

    bool ContainsNamespace(const Instances::fl::Namespace& ns) const;
};

bool Multiname::ContainsNamespace(const Instances::fl::Namespace& ns) const {
    if (!IsMultiname())
        return GetNamespace() == ns;

    const ArrayLH<SPtr<Instances::fl::Namespace> >& namespaces = GetNamespaceSet().GetNamespaces();
    for (UPInt i = 0; i < namespaces.GetSize(); ++i) {
        if (*namespaces[i] == ns)
            return true;
    }
    return false;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Multiname_ContainsNamespace

// @f4 0x142086f10  Scaleform/gfx/as3/as3_value.cpp:397
namespace ns_Scaleform_GFx_AS3_Value_Convert2Boolean {
// src: PC_PDB_2019 0x142086f10 (function name, class names)
// src: PDB 1.10.155 (members, helper names, layouts, enum values)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (members)
        struct ASStringNode
        {
            uint8_t unknown000[0x20];
            unsigned int Size;
        };

        namespace NumberUtil
        {
            // src: PDB 1.10.155 (IsNaN, IsPOSITIVE_ZERO, IsNEGATIVE_ZERO)
            inline bool IsNaN(double v)
            {
                // all exponent bits set and a mantissa that is not zero
                union
                {
                    unsigned __int64 I;
                    double D;
                    uint8_t unknown000[0x8];
                } u;
                u.D = v;
                return (u.I & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (u.I & 0xfffffffffffffULL);
            }

            bool IsPOSITIVE_ZERO(double v);
            bool IsNEGATIVE_ZERO(double v);
        }

        namespace AS3
        {
            class Object;

            // src: PDB 1.10.155 (members, KindType, kind tests, number tests, Convert2Boolean)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 0x10,
                    kVTableIndClosure = 0x11
                };

                union V1U
                {
                    bool VBool;
                    long VInt;
                    unsigned long VUInt;
                    ASStringNode* VStr;
                    Object* VObj;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VStruct VS;
                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                KindType GetKind() const { return KindType(Flags & 0x1f); }

                static bool IsString(KindType kind) { return kind == kString; }
                static bool IsObject(KindType kind) { return kind > kNamespace && kind < kThunkClosure; }
                bool IsNull() const
                {
                    KindType kind = GetKind();
                    return (IsObject(kind) || IsString(kind)) && value.VS._1.VObj == 0;
                }

                // forced inline, as the library declares them
                __forceinline bool IsNaN() const { return NumberUtil::IsNaN(value.VNumber); }
                __forceinline bool IsPOSITIVE_ZERO() const { return NumberUtil::IsPOSITIVE_ZERO(value.VNumber); }
                __forceinline bool IsNEGATIVE_ZERO() const { return NumberUtil::IsNEGATIVE_ZERO(value.VNumber); }

                bool Convert2Boolean() const;

                unsigned long Flags;
                uint8_t unknown004[0xc];
                VU value;
            };

            bool Value::Convert2Boolean() const
            {
                bool result = false;

                switch (GetKind())
                {
                case kUndefined:
                    result = false;
                    break;
                case kBoolean:
                    result = value.VS._1.VBool;
                    break;
                case kInt:
                    result = value.VS._1.VInt != 0;
                    break;
                case kUInt:
                    result = value.VS._1.VUInt != 0;
                    break;
                case kNumber:
                    // NaN and both zeros are false
                    if (IsNaN() || IsPOSITIVE_ZERO() || IsNEGATIVE_ZERO())
                    {
                        result = false;
                    }
                    else
                    {
                        result = true;
                    }
                    break;
                case kString:
                    // an empty string and null are false
                    if (value.VS._1.VStr)
                    {
                        result = value.VS._1.VStr->Size != 0;
                    }
                    else
                    {
                        result = false;
                    }
                    break;
                case kNamespace:
                    result = false;
                    break;
                case kFunction:
                case kObject:
                case kClass:
                case kThunkFunction:
                    if (IsNull())
                    {
                        result = false;
                    }
                    else
                    {
                        result = true;
                    }
                    break;
                case kThunkClosure:
                case kVTableIndClosure:
                    // a closure is never null
                    result = true;
                    break;
                case kThunk:
                case kVTableInd:
                    result = true;
                    break;
                default:
                    break;
                }

                return result;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Convert2Boolean

// @f4 0x1420872e0  Scaleform/gfx/as3/as3_value.cpp:460
void Scaleform_GFx_AS3_Value_Convert2NumberInline(void*, void*);

void* Scaleform_GFx_AS3_Value_Convert2Number(void* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_Value_Convert2NumberInline(apArg1, apArg2);
    return apArg2;
}

// @f4 0x142087300  Scaleform/gfx/as3/as3_value.h:1254
namespace ns_Scaleform_GFx_AS3_Value_Convert2NumberInline {
namespace Scaleform { namespace GFx {
namespace NumberUtil {
double POSITIVE_INFINITY();
double POSITIVE_ZERO();
}

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
private:
    bool Result;
};

class Value
{
public:
    CheckResult Convert2NumberInline(double& result) const;

private:
    // Enumerator names are inferred from the conversions.
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber };
    CheckResult Convert2NumberInternal(double& result, KindType kind) const;
    unsigned long Flags;
    union Extra {
        void* uiUnknown08; // meaning unknown
    } Bonus;
    union VU {
        // Member names are inferred from the stored types.
        bool VBool;
        int VInt;
        unsigned int VUInt;
        double VNumber;
    } value;
};

// src: PC_PDB_2019 0x142087300
CheckResult Value::Convert2NumberInline(double& result) const
{
    KindType kind = static_cast<KindType>(Flags & 0x1f);
    switch (kind) {
    case kUndefined:
        result = NumberUtil::POSITIVE_INFINITY();
        break;
    case kBoolean:
        result = value.VBool ? 1.0 : NumberUtil::POSITIVE_ZERO();
        break;
    case kInt:
        result = value.VInt;
        break;
    case kUInt:
        result = value.VUInt;
        break;
    case kNumber:
        result = value.VNumber;
        break;
    default:
        return Convert2NumberInternal(result, kind);
    }
    return true;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_Value_Convert2NumberInline

// @f4 0x1420876e0  Scaleform/gfx/as3/as3_object.cpp:242
namespace ns_Scaleform_GFx_AS3_Value_Convert2PrimitiveValueUnsafe {
namespace Scaleform
{
namespace GFx
{

struct ASStringNode;

class ASString
{
public:
    ASStringNode* pNode;
};

class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long hash);
};

namespace AS3
{

class CheckResult
{
public:
    CheckResult(bool v) : Result(v) {}
    operator bool() const { return Result; }

    bool Result;
};

namespace Instances
{
namespace fl
{
class Namespace
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    ASString Uri;
};
}
}

class Object;

class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kMethodInd = 6,
        kVTableInd = 7,
        kInstanceTraits = 8,
        kClassTraits = 9,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };

    enum Hint
    {
        hintNone = 0,
        hintNumber = 1,
        hintString = 2
    };

    struct VU
    {
        VU() {}
        explicit VU(double v) : VNumber(v) {}

        union
        {
            double VNumber;
            Object* VObj;
            Instances::fl::Namespace* VNs;
        };
        double VPad;
    };

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1fu); }
    void SetKind(KindType k) { Flags = (Flags & ~0x1fu) | static_cast<uint32_t>(k); }

    void Assign(const Value& other);
    void Assign(const ASString& s);
    void AssignUnsafe(ASStringNode* n);
    void SetNumber(double v);

    CheckResult Convert2PrimitiveValueUnsafe(ASStringManager& sm, Value& result, Hint hint) const;

    uint32_t Flags;
    uint32_t unk04;
    uint64_t unk08;
    VU value;
};

class Object
{
public:
    CheckResult GetDefaultValueUnsafe(Value& result, Value::Hint hint);
};

}
}
}

// src: PC_PDB_2019 0x1420876e0
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Value::Convert2PrimitiveValueUnsafe(
    ASStringManager& sm, Value& result, Hint hint) const
{
    KindType k = GetKind();
    if (k <= kNumber || k == kString) {
        result.Assign(*this);
        return true;
    }

    switch (k) {
    case kThunk:
    case kVTableInd:
    case kThunkClosure:
    case kVTableIndClosure:
        result.SetNumber(0.0);
        break;
    case kNamespace:
        result.Assign(value.VNs->Uri);
        break;
    default:
        if (value.VObj) {
            if (!value.VObj->GetDefaultValueUnsafe(result, hint))
                return false;
        } else {
            switch (hint) {
            case hintNone:
            case hintNumber:
                result.SetKind(kNumber);
                result.value = VU(0.0);
                break;
            case hintString:
                result.AssignUnsafe(sm.CreateConstStringNode("null", 4, 0));
                break;
            }
        }
        break;
    }

    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Convert2PrimitiveValueUnsafe

// @f4 0x142087840  Scaleform/gfx/as3/as3_object.cpp:323
namespace ns_Scaleform_GFx_AS3_Value_Convert2PrimitiveValueUnsafeHintNumber {
namespace Scaleform { namespace GFx {

class ASString;

namespace AS3 {

class Value;

class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    bool IsOK() const { return Result; }
};

class Object;

struct ValueUnion {
    union {
        double NValue;
        Object* pObject;
        ASString* pString;
    };
    double extra;
    ValueUnion() {}
    ValueUnion(double n) { NValue = n; }
};

class Value {
public:
    enum Hint { hintNone, hintNumber, hintString };
    uint32_t Flags;
    uint64_t Bonus;
    ValueUnion value;

    void Assign(const Value& other);
    void Assign(const ASString& other);
    void SetNumber(double v);
    CheckResult Convert2PrimitiveValueUnsafeHintNumber(Value& result) const;
};

class Object {
public:
    CheckResult GetDefaultValueUnsafe(Value& result, Value::Hint hint);
};

// src: PC_PDB_2019 0x142087840
CheckResult Value::Convert2PrimitiveValueUnsafeHintNumber(Value& result) const
{
    int kind = Flags & 0x1f;
    if (kind <= 4 || kind == 10) {
        result.Assign(*this);
        return true;
    }
    if (kind == 5 || kind == 7 || (kind != 11 && (unsigned)(kind - 16) <= 1)) {
        result.SetNumber(0.0);
        return true;
    }
    if (kind == 11) {
        result.Assign(*reinterpret_cast<const ASString*>(reinterpret_cast<const char*>(value.pObject) + 0x38));
        return true;
    }
    if (value.pObject) {
        if (!value.pObject->GetDefaultValueUnsafe(result, hintNumber).IsOK())
            return false;
    } else {
        result.Flags = (result.Flags & ~0x1bu) | 4;
        result.value = ValueUnion(0.0);
    }
    return true;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Value_Convert2PrimitiveValueUnsafeHintNumber

// @f4 0x1420885d0  Scaleform/gfx/as3/as3_object.cpp:2073
typedef void (*Callback1V)(uint64_t);
extern uint64_t Scaleform_GFx_AS3_Classes_Function_MakeCheckTypeInstance(uint64_t, uint64_t, uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Value_PickUnsafe_ThunkFunction(uint64_t, uint64_t);

uint32_t * Scaleform_GFx_AS3_Class_ConvertCheckType(int64_t argument1,uint32_t *argument2,int64_t argument3)
{
  uint64_t value1;
  int64_t *value2;
  uint64_t *makeCheckTypeInstance;
  uint8_t buffer8 [8];

  value1 = *(uint64_t *)(argument3 + 0x10);
  value2 = *(int64_t **)
            (*(int64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x28) + 0x80) + 0x1e8) + 200);
  if (value2[0x11] == 0) {
    ((Callback1V)(*(uint64_t *)(*value2 + 0x50)))((uint64_t)(value2));
  }
  makeCheckTypeInstance = (uint64_t *)Scaleform_GFx_AS3_Classes_Function_MakeCheckTypeInstance((uint64_t)(value2[0x11]), (uint64_t)(buffer8), (uint64_t)(argument1), (uint64_t)(value1));
  value1 = *makeCheckTypeInstance;
  *argument2 = 0;
  *(uint64_t *)(argument2 + 2) = 0;
  Scaleform_GFx_AS3_Value_PickUnsafe_ThunkFunction((uint64_t)(argument2), (uint64_t)(value1));
  return argument2;
}

// @f4 0x142088660  Scaleform/gfx/as3/as3_object.cpp:2067
namespace ns_Scaleform_GFx_AS3_Class_ConvertCopy {
namespace Scaleform { namespace GFx { namespace AS3 {

struct CountedString
{
    uint64_t unk00, unk08, unk10;
    unsigned int refCount;          // 0x18
};
struct CountedObject
{
    void AddRef() { refCount = (refCount + 1) & 0x8fbfffff; }

    uint64_t unk00, unk08, unk10, unk18;
    unsigned int refCount;          // 0x20: the count in the low bits, the state of the collector above
};
class Value
{
public:
    __forceinline Value(const Value& other) : flags(other.flags), weakProxy(other.weakProxy), data(other.data) { other.AddRef(); }

    int GetKind() const { return flags & 0x1f; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }
    __forceinline void AddRef() const
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ++*weakProxy;
            else
                AddStrongRef();
        }
    }
    __forceinline void AddStrongRef() const
    {
        switch (GetKind())
        {
        case 10:
            ++data.string->refCount;
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            if (data.object)
                data.object->AddRef();
            break;
        case 16:
        case 17:
            if (data.method)
                data.method->AddRef();
            break;
        }
    }

private:
    struct Data
    {
        union
        {
            CountedString* string;
            CountedObject* object;
            uint64_t bits;
        };
        CountedObject* method;
    };

    unsigned int flags;             // 0x00: the kind in the low 5 bits, bit 9: weak reference
    int* weakProxy;                 // 0x08
    Data data;                      // 0x10
};

namespace Classes { namespace fl {
class String
{
public:
    Value Scaleform_GFx_AS3_Class_ConvertCopy(const Value& argument) const;
};

// Function of the string prototype: returns its argument unchanged.
Value String::Scaleform_GFx_AS3_Class_ConvertCopy(const Value& v) const
{
    return v;
}
} }

} } }
}   // namespace ns_Scaleform_GFx_AS3_Class_ConvertCopy

// @f4 0x1420886e0  Scaleform/gfx/as3/as3_value.cpp:564
namespace ns_Scaleform_GFx_AS3_ConvertDouble2SInt32 {
// src: PC_PDB_2019 0x1420886e0 (Scaleform/GFx/AS3/AS3_All.cpp)

namespace Scaleform { namespace GFx {

namespace NumberUtil {

    inline bool IsNaNOrInfinity(double v)
    {
        union {
            double d;
            uint64_t i;
        } u;
        u.d = v;
        return (u.i & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL;
    }
}

// NumberUtil::IsPOSITIVE_ZERO and NumberUtil::IsNEGATIVE_ZERO; the symbol map has no names for them.
bool Scaleform_GFx_NumberUtil_IsNEGATIVE_ZERO(double v);
bool Scaleform_GFx_NumberUtil_IsPOSITIVE_ZERO(double v);

namespace AS3 {

// ECMA-262 ToInt32.
int ConvertDouble2SInt32(double n)
{
    if (NumberUtil::IsNaNOrInfinity(n) || Scaleform_GFx_NumberUtil_IsNEGATIVE_ZERO(n) || Scaleform_GFx_NumberUtil_IsPOSITIVE_ZERO(n))
        return 0;

    double absValue = n;
    if (n < 0)
        absValue = -n;
    double posInt = floor(absValue);

    if (posInt > 4294967295.0)
        posInt = fmod(posInt, 4294967296.0);

    if (posInt >= 2147483648.0)
    {
        posInt -= 2147483648.0;
        const unsigned r = (unsigned)(int)posInt;
        return (int)(n < 0 ? 0x80000000u - r : 0x80000000u + r);
    }

    if (n < 0)
        posInt = -posInt;
    return (int)posInt;
}

}

} }
}   // namespace ns_Scaleform_GFx_AS3_ConvertDouble2SInt32

// @f4 0x142088860  Scaleform/gfx/as3/as3_tracer.cpp:1956
namespace ns_Scaleform_GFx_AS3_TR_State_ConvertRegisterTo {
// src: PC_PDB_2019 0x142088860
// Scaleform::GFx::AS3::TR::State::ConvertRegisterTo(AbsoluteIndex, Traits&, Value::TraceNullType)

namespace Scaleform { namespace GFx { namespace AS3 {

class AbsoluteIndex
{
public:
    __int64 Index;
};

class Value
{
public:
    enum TraceNullType
    {
        TNT_None = 0,
        TNT_Null = 8,
        TNT_Undefined = 16
    };

    unsigned int Flags;             // +0
    unsigned int pad0;              // +4
    void* Data;                     // +8
    void* Obj;                      // +16
    unsigned long long pad1;        // +24

    void Assign(Value const& other);
};

namespace InstanceTraits {

class Traits
{
public:
    unsigned char pad[208];
};

} // namespace InstanceTraits

namespace TR {

class State
{
public:
    void* pTracer;                  // +0
    unsigned long long BCP;         // +8
    unsigned long long OpcodeCP;    // +16
    Value* Registers;               // +24

    void ConvertRegisterTo(AbsoluteIndex index, InstanceTraits::Traits& tr, Value::TraceNullType isNull);
};

} // namespace TR
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* value);
extern "C" { extern void* Scaleform_Memory_pGlobalHeap; }

namespace {
struct RefCount
{
    int count;
};
}

void Scaleform::GFx::AS3::TR::State::ConvertRegisterTo(
    Scaleform::GFx::AS3::AbsoluteIndex index,
    Scaleform::GFx::AS3::InstanceTraits::Traits& tr,
    Scaleform::GFx::AS3::Value::TraceNullType isNull)
{
    Scaleform::GFx::AS3::Value v;
    v.Data = 0;
    v.Obj = &tr;
    v.Flags = ((unsigned int)isNull & 0xfffffff7u) << 5 | 8u;

    Registers[(unsigned int)index.Index].Assign(v);

    int fs = v.Flags;
    if ((fs & 0x1f) > 9)
    {
        if (((unsigned char)((unsigned int)fs >> 9)) & 1u)
        {
            RefCount* pRef = (RefCount*)v.Data;
            if (--pRef->count == 0)
            {
                void** vt = *(void***)Scaleform_Memory_pGlobalHeap;
                ((void (*)(void*, RefCount*))vt[12])(Scaleform_Memory_pGlobalHeap, pRef);
            }
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(&v);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_ConvertRegisterTo

// @f4 0x142088a40  Scaleform/gfx/as3/as3_avmbutton.h:90
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_AvmButton_CopyPhysicalProperties() {
}

// @f4 0x142088a50  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:105
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_AvmDisplayObjContainer_CopyPhysicalProperties() {
}

// @f4 0x142088a60  Scaleform/gfx/as3/as3_avminteractiveobj.cpp:88
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_AvmInteractiveObj_CopyPhysicalProperties() {
}

// @f4 0x142088a70  Scaleform/gfx/as3/as3_avmsprite.h:117
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_AvmSprite_CopyPhysicalProperties() {
}

// @f4 0x142088a90  Scaleform/gfx/as3/as3_avmtextfield.h:115
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_AvmTextField_CopyPhysicalProperties() {
}

// @f4 0x142088aa0  Scaleform/render/Render_Context.h:971
typedef void (*Callback1V)(uint64_t);
extern uint32_t Scaleform_Render_ContextImpl_CopyCalls;
extern void Scaleform_Render_TreeNode_NodeData_operator_assign(uint64_t, uint64_t);

void Scaleform_Render_ContextImpl_ContextData_ImplMixin_CopyTo_TreeShape(int64_t self,int64_t pdest)
{
  int64_t value1;

  Scaleform_Render_TreeNode_NodeData_operator_assign((uint64_t)(pdest), (uint64_t)(self));
  value1 = *(int64_t *)(self + 0x90);
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 8)))((uint64_t)(value1 + 0x10));
  }
  value1 = *(int64_t *)(pdest + 0x90);
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10)))((uint64_t)(value1 + 0x10));
  }
  *(uint64_t *)(pdest + 0x90) = *(uint64_t *)(self + 0x90);
  *(uint32_t *)(pdest + 0x98) = *(uint32_t *)(self + 0x98);
  Scaleform_Render_ContextImpl_CopyCalls = Scaleform_Render_ContextImpl_CopyCalls + 1;
  return;
}

// @f4 0x142088fe0  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:553
extern uint64_t Scaleform_GFx_AS3_AvmDisplayObj_CallCtor(uint64_t, uint64_t);
extern uint64_t Scaleform_GFx_AS3_AvmDisplayObj_CreateASInstanceNoCtor(void);

uint64_t Scaleform_GFx_AS3_AvmDisplayObj_CreateASInstance(int64_t self,uint8_t execute)
{
  char createASInstanceNoCtor;
  uint64_t callCtor;

  if ((*(int64_t *)(self + 0x10) == 0) && (*(int64_t *)(self + 8) == 0)) {
    createASInstanceNoCtor = (char)Scaleform_GFx_AS3_AvmDisplayObj_CreateASInstanceNoCtor();
    if (createASInstanceNoCtor != '\0') {
      callCtor = Scaleform_GFx_AS3_AvmDisplayObj_CallCtor((uint64_t)(self), (uint64_t)(execute));
      return callCtor;
    }
  }
  return 0;
}

// @f4 0x1420892f0  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:2001
namespace ns_Scaleform_GFx_AS3_MovieRoot_CreateArray {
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
    virtual void* dispatch(int32_t mode, uint32_t* request);
};

struct VM
{
    uint8_t pad00[0x30];
    MemoryHeap* MHeap;
};

struct Traits
{
    uint8_t pad00[0x68];
    int32_t memSize;
    uint8_t pad6c[0x14];
    VM* provider;
};

struct TraitsArray
{
    uint8_t pad00[0xc8];
    Traits* traits;
};

struct ASVM
{
    uint8_t pad00[0x218];
    TraitsArray* traitsArray;
};

struct MovieRoot
{
    uint8_t pad00[0x48];
    ASVM* pAVM;
};


union V1U
{
    void* vObj;
    unsigned __int64 raw;
};

union V2U
{
    const Traits* pTraits;
    WeakProxy* pWeakProxy;
    WeakProxy* volatile readPtr;
    int32_t* pCount;
    unsigned __int64 raw;
};

struct VStruct
{
    V1U first;
    V2U second;
};

union LocalVU
{
    long double number;
    VStruct parts;
};

struct Value
{
    uint32_t flags;
    uint8_t pad04[4];
    V2U bonus;
    LocalVU value;
};

struct Heap
{
    virtual void slot00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void slot48();
    virtual void slot50();
    virtual void Realloc();
    virtual void freeObject(WeakProxy* proxy);
};

extern Heap* Scaleform_Memory_pGlobalHeap;

void* Scaleform_GFx_AS3_Instances_fl_Array_ctor(void* result, Traits* traits);
void Scaleform_GFx_AS3_MovieRoot_ASValue2GFxValue(MovieRoot* self, Value* value, void* pvalue);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

void Scaleform_GFx_AS3_MovieRoot_CreateArray(MovieRoot* self, void* pvalue)
{
    ASVM* pAVM = self->pAVM;
    uint32_t request = 0x151;
    TraitsArray* traitsArray = pAVM->traitsArray;
    Traits* traits = traitsArray->traits;
    VM* provider = traits->provider;
    int32_t memSize = traits->memSize;
    void* result = provider->MHeap->dispatch(memSize, &request);
    if (result)
        result = Scaleform_GFx_AS3_Instances_fl_Array_ctor(result, traits);

    Value arr;
    arr.bonus.pWeakProxy = nullptr;
    arr.value.parts.first.vObj = result;
    arr.value.parts.second.raw = (unsigned __int64)arr.bonus.readPtr;
    arr.flags = 0xc;
    Scaleform_GFx_AS3_MovieRoot_ASValue2GFxValue(self, &arr, pvalue);

    int32_t flags = (int32_t)arr.flags;
    if ((flags & 0x1f) > 9)
    {
        if ((uint8_t)((uint32_t)flags >> 9) & 1)
        {
            WeakProxy* proxy = arr.bonus.pWeakProxy;
            if (--proxy->refCount == 0)
                Scaleform_Memory_pGlobalHeap->freeObject(proxy);
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(&arr);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_CreateArray

// @f4 0x142089f90  Scaleform/gfx/as3/as3_avmsprite.cpp:73
namespace ns_Scaleform_GFx_AS3_AvmSprite_CreateChildren {
namespace Scaleform { namespace GFx {

class AvmTarget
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
    virtual void SetFlag(int arg);              // 0xd8
};

class AvmHolder
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual AvmTarget* GetTarget();             // 0x10
};

class InteractiveObject
{
public:
    bool IsInPlayList() const;
    void ModifyOptimizedPlayList();

    char pad00[0x38];
    InteractiveObject* pParent;                 // 0x38
    char pad40[0x2d];
    uint8_t AvmObjOffset;                       // 0x6d
    char pad6e[0x138 - 0x6e];
    uint32_t Flags138;                          // 0x138
};

class Sprite : public InteractiveObject
{
public:
    void DefaultOnEventLoad();
};

namespace AS3 {

class AvmInteractiveObj
{
public:
    void InsertChildToPlayList(InteractiveObject* child);
};

void Scaleform_GFx_InteractiveObject_AddToPlayList(InteractiveObject* object);

class AvmDisplayObj
{
public:
    virtual void Dummy0();
    AvmInteractiveObj* GetAvmParent() const;
};

// src: PC_PDB_2019 0x142089f90
class AvmSprite : public AvmDisplayObj
{
public:
    void CreateChildren();

    char pad08[0x10];
    InteractiveObject* pDispObj;                // 0x18
    char pad20[0x48];
    uint8_t Flags;                              // 0x68
};

void AvmSprite::CreateChildren()
{
    if (!(Flags & 4))
    {
        InteractiveObject* object = pDispObj;
        if (!object->IsInPlayList() && object->pParent && object->pParent->IsInPlayList())
        {
            if (object->pParent)
                GetAvmParent()->InsertChildToPlayList(object);
            else
                Scaleform_GFx_InteractiveObject_AddToPlayList(object);
            object->ModifyOptimizedPlayList();
        }
        if (!(object->Flags138 & 8))
            static_cast<Sprite*>(object)->DefaultOnEventLoad();
        if (object->AvmObjOffset)
        {
            AvmHolder* holder = (AvmHolder*)((uint32_t*)object + object->AvmObjOffset);
            holder->GetTarget()->SetFlag(0);
        }
        Flags |= 4;
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_CreateChildren

// @f4 0x14208a040  Scaleform/gfx/GFx_ASString.h:920
namespace ns_Scaleform_GFx_ASStringBuiltinManagerT_CreateConstString {
namespace Scaleform {

typedef size_t UPInt;
typedef unsigned int UInt32;

namespace GFx {

class ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pNextAlloc;
    UInt32 RefCount;

    void AddRef() { RefCount++; }
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
};

class ASString {
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

    ASStringNode* pNode;
};

struct ASStringNodeHolder {
    ASStringNode* pNode;
};

namespace AS3 {
enum BuiltinType {
    AS3Builtin_empty_
};
} // namespace AS3

template <class BuiltinType, int BuiltinCount>
class ASStringBuiltinManagerT {
public:
    ASString CreateConstString(const char* pstr) const {
        return ASString(pStringManager->CreateConstStringNode(pstr, strlen(pstr), 0));
    }

    ASStringNodeHolder Builtins[BuiltinCount];
    ASStringManager* pStringManager;
    const char** pStaticStrings;
};

// src: PC_PDB_2019 0x14208a040
template ASString ASStringBuiltinManagerT<AS3::BuiltinType, 65>::CreateConstString(const char* pstr) const;

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ASStringBuiltinManagerT_CreateConstString

// @f4 0x14208a080  Scaleform/gfx/GFx_ASString.h:812
namespace ns_Scaleform_GFx_ASStringManager_CreateConstString_AS3_All {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    int refCount;                   // 0x18
};

class ASString
{
public:
    ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->refCount; }
    ASStringNode* pNode;
};

class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long flags) throw();
    ASString CreateConstString(const char* pstr) throw();
};

// src: PC_PDB_2019 0x14208a080
ASString ASStringManager::CreateConstString(const char* pstr) throw()
{
    return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
}

} }
}   // namespace ns_Scaleform_GFx_ASStringManager_CreateConstString_AS3_All

// @f4 0x14208a340  Scaleform/gfx/as3/as3_movieroot.cpp:1112
namespace ns_Scaleform_GFx_AS3_MovieRoot_CreateEventObject {
namespace Scaleform {
namespace GFx {

class ASString
{
public:
    void* pNode;
};

namespace AS3 {

namespace Instances { namespace fl_events { class Event; } }

template <class T>
class SPtr
{
public:
    T* pObject;
};

namespace Classes { namespace fl_events {
class EventDispatcher
{
public:
    SPtr<Instances::fl_events::Event> CreateEventObject(const ASString& type, bool bubbles, bool cancelable);
};
}}

struct ASVM
{
    char pad00[0x3a8];
    Classes::fl_events::EventDispatcher* EventDispatcherClass;     // 0x3a8
};

template <class T>
struct AutoPtr
{
    T* pObject;
    T* operator->() const { return pObject; }
};

class MovieRoot
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    SPtr<Instances::fl_events::Event> CreateEventObject(const ASString& type, bool bubbles, bool cancelable);

    char pad08[0x40 - 8];
    void* MemContext;       // 0x40
    AutoPtr<ASVM> pAVM;     // 0x48
};

// src: PC_PDB_2019 0x14208a340
SPtr<Instances::fl_events::Event> MovieRoot::CreateEventObject(const ASString& type, bool bubbles, bool cancelable)
{
    Slot4();
    return pAVM->EventDispatcherClass->CreateEventObject(type, bubbles, cancelable);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_CreateEventObject

// @f4 0x14208a3b0  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:2009
namespace ns_Scaleform_GFx_AS3_MovieRoot_CreateFunction {
struct MovieRoot;
struct ASVM;
struct MemoryHeap;
struct Function;
struct Object5;
struct Object6;
struct Object7;

struct MovieRoot
{
    uint8_t pad0[72u];
    ASVM* m48;
    ~MovieRoot() throw() {}
    void Scaleform_GFx_AS3_MovieRoot_CreateFunction(void* apArg2, void* apArg3, void* apArg4);
};

struct ASVM
{
    uint8_t pad0[0x30];
    MemoryHeap* MHeap;
    uint8_t pad38[0x1b0];
    Function* TraitsFunction;
    ASVM& operator=(const ASVM& rhs_) { MHeap = rhs_.MHeap; TraitsFunction = rhs_.TraitsFunction; memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(pad38, rhs_.pad38, sizeof(pad38)); return *this; }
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
    virtual Object5* vf10(int, int, void*);
};

struct Function
{
    int8_t pad0[0xc8];
    void* ITraits;
};

struct Object5
{
    void* m0;
    uint8_t pad8[0x40];
    void* m48;
    void* m50;
};

struct Object6
{
    int32_t m0;
    Object6(const Object6& rhs_) { m0 = rhs_.m0; }
    Object6() {}
};

struct Object7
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
    virtual void* Free(void*);
};

struct StackObj20
{
    unsigned int m0;
    char pad4[0x4];
    Object6* m8;
};

extern Object7* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_UserDefinedFunction_vftable[];
extern "C" void Scaleform_GFx_AS3_MovieRoot_ASValue2GFxValue(MovieRoot*, void*, void*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_RefCountImpl_Release(void*);
void* Scaleform_GFx_AS3_Instances_FunctionBase_ctor(void*, void*);
void Scaleform_GFx_AS3_Value_PickUnsafe_FunctionBase(void*, Object5*);

void MovieRoot::Scaleform_GFx_AS3_MovieRoot_CreateFunction(void* pvalue, void* pfc, void* puserData)
{

    Object5* result = (Object5*)(this->m48->MHeap->vf10(0 + 0x58, 0, puserData));
    Object5* value5;
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_FunctionBase_ctor(result, this->m48->TraitsFunction->ITraits);
        result->m0 = Scaleform_GFx_AS3_UserDefinedFunction_vftable;
        (&result->m48)[0] = 0;
        if (pfc != 0)
        {
            Scaleform_RefCountImpl_AddRef(pfc);
        }
        if (result->m48)
        {
            Scaleform_RefCountImpl_Release(((result->m48)));
        }
        result->m48 = pfc;
        result->m50 = puserData;
        value5 = result;
    }
    else
    {
        value5 = 0;
    }
    union { StackObj20 tmp; unsigned char pad_1[32]; };
    tmp.m0 = 0;
    tmp.m8 = 0;
    Scaleform_GFx_AS3_Value_PickUnsafe_FunctionBase(&tmp, value5);
    Scaleform_GFx_AS3_MovieRoot_ASValue2GFxValue(this, &tmp, pvalue);
    if (((int)(tmp.m0 & 0x1f)) > 9)
    {
        if ((((uint8_t)(tmp.m0 >> 9) & 1)) != 0)
        {
            Object6* p = tmp.m8;
            if (--p->m0 != 0)
            {
                return;
            } else {
              Scaleform_Memory_pGlobalHeap->Free(p);
            }
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(&tmp);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_CreateFunction

// @f4 0x14208a4d0  Scaleform/render/text/Text_DocView.h:482
namespace ns_Scaleform_Render_Text_DocView_CreateImageSubstitutor {
namespace Scaleform {
class MemoryHeap {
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
    virtual void* Alloc(size_t size, const void* info);   // 50
    virtual void VUnk011();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap
namespace Scaleform {
class NewOverrideBase {
public:
    void* operator new(size_t sz) { return Scaleform_Memory_pGlobalHeap->Alloc(sz, 0); }
    void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
template <class T>
struct ArrayLH {
    ArrayLH() : Data(0), Size(0), Capacity(0) {}
    T* Data;
    size_t Size;
    size_t Capacity;
};
namespace Render { namespace Text {
struct ImageSubstitutionElement;
class DocView {
public:
    struct ImageSubstitutor : public NewOverrideBase {
        ArrayLH<ImageSubstitutionElement> Elements;
    };
    ImageSubstitutor* CreateImageSubstitutor();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ImageSubstitutor* pImageSubstitutor;   // 30
};
}}
}

using namespace Scaleform::Render::Text;

// src: PC_PDB_2019 0x14208a4d0
DocView::ImageSubstitutor* DocView::CreateImageSubstitutor() {
    if (!pImageSubstitutor)
        pImageSubstitutor = new ImageSubstitutor;
    return pImageSubstitutor;
}
}   // namespace ns_Scaleform_Render_Text_DocView_CreateImageSubstitutor

// @f4 0x14208a530  Scaleform/gfx/GFx_TextField.h:388
namespace ns_Scaleform_GFx_TextField_CreateImageSubstitutor {
struct MemoryHeap
{
    virtual void v00(); virtual void CreateArena(); virtual void DestroyArena(); virtual void ArenaIsEmpty();
    virtual void CreateHeap(); virtual void SetLimitHandler(); virtual void SetLimit(); virtual void AddRef();
    virtual void Release(); virtual void v09();
    virtual void* Allocate(size_t size, uint32_t alignment);   // 0x50
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace Render { namespace Text {

class DocView
{
public:
    struct ImageSubstitutor
    {
        ImageSubstitutor() : pData(0), Size(0), Policy(0) {}
        static void* operator new(size_t size) { return Scaleform_Memory_pGlobalHeap->Allocate(size, 0); }

        void* pData;
        uint64_t Size;
        uint64_t Policy;
    };

    char pad[0x30];
    ImageSubstitutor* pImageSubstitutor;
};

}}

namespace GFx {

class TextField
{
public:
    Render::Text::DocView::ImageSubstitutor* CreateImageSubstitutor();

    char pad[0xe0];
    Render::Text::DocView* pDocument;
};

// src: PC_PDB_2019 0x14208a530
Render::Text::DocView::ImageSubstitutor* TextField::CreateImageSubstitutor()
{
    Render::Text::DocView* pdoc = pDocument;
    if (!pdoc->pImageSubstitutor)
        pdoc->pImageSubstitutor = new Render::Text::DocView::ImageSubstitutor();
    return pdoc->pImageSubstitutor;
}

}}
}   // namespace ns_Scaleform_GFx_TextField_CreateImageSubstitutor

// @f4 0x14208a590  Scaleform/gfx/as3/as3_movieroot.cpp:1315
namespace ns_Scaleform_GFx_AS3_MovieRoot_CreateMovieClip {
namespace Scaleform
{
namespace GFx
{

class CharacterDef;
class MovieDefImpl;
class MovieImpl;
class InteractiveObject;
class ASSupport;

// Arguments for creating a character instance inside a movie.
class CharacterCreateInfo
{
public:
    CharacterDef* pCharDef;      // 0x00
    MovieDefImpl* pBindDefImpl;  // 0x08
    void* pResource;             // 0x10
};

// Base of every display object; only the flag word this function updates is needed.
class DisplayObjectBase
{
public:
    unsigned char Unknown00[0x6a];  // 0x00
    unsigned short Flags;            // 0x6a
};

class DisplayObject : public DisplayObjectBase
{
};

class InteractiveObject : public DisplayObject
{
};

class Sprite : public InteractiveObject
{
};

// Interface the AS3 movie root uses to create engine side characters.
class ASSupport
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Sprite* CreateCharacterInstance(MovieImpl* pmovie, CharacterCreateInfo* ccinfo,
                                            InteractiveObject* parent, int* pid, int charId);
};

// The character definitions are named by an id inside the ACC.
enum CharacterDefId
{
    CharId_Sprite = 3
};

}  // namespace GFx
}  // namespace Scaleform

void Scaleform_GFx_Sprite_SetLoadedSeparately(Scaleform::GFx::Sprite* pthis, bool loadedSeparately);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class MovieRoot
{
public:
    // src: PC_PDB_2019 0x14208a590
    Scaleform::GFx::Sprite* CreateMovieClip(Scaleform::GFx::CharacterDef* pdef,
                                            Scaleform::GFx::MovieDefImpl* pdefImpl,
                                            Scaleform::GFx::InteractiveObject* parent, int* pid,
                                            bool loadedSeparately);

    Scaleform::GFx::MovieImpl* GetMovieImpl() const { return this->pMovieImpl; }
    Scaleform::GFx::ASSupport* GetASSupport() const { return this->pASSupport; }

private:
    unsigned char Unknown00[0x10];                  // 0x00
    Scaleform::GFx::MovieImpl* pMovieImpl;          // 0x10  src: PDB 1.10.155
    Scaleform::GFx::ASSupport* pASSupport;          // 0x18  src: PDB 1.10.155
};

Scaleform::GFx::Sprite* MovieRoot::CreateMovieClip(Scaleform::GFx::CharacterDef* pdef,
                                                   Scaleform::GFx::MovieDefImpl* pdefImpl,
                                                   Scaleform::GFx::InteractiveObject* parent,
                                                   int* pid, bool loadedSeparately)
{
    Scaleform::GFx::CharacterCreateInfo ccinfo;
    ccinfo.pCharDef = pdef;
    int id = *pid;
    ccinfo.pBindDefImpl = pdefImpl;
    ccinfo.pResource = 0;

    Scaleform::GFx::Sprite* pclip = GetASSupport()->CreateCharacterInstance(
        GetMovieImpl(), &ccinfo, parent, &id, Scaleform::GFx::CharId_Sprite);

    Scaleform_GFx_Sprite_SetLoadedSeparately(pclip, loadedSeparately);
    pclip->Flags |= 0x800;
    return pclip;
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_CreateMovieClip

// @f4 0x14208a600  Scaleform/gfx/as3/as3_movieroot.cpp:1441
namespace ns_Scaleform_GFx_AS3_MovieRoot_CreateMovieDefRootNode {
struct MemoryHeap;
struct MovieDefRootNode;

struct MemoryHeap
{
    virtual void vf1();
    virtual void Size();
    virtual void GetMemoryStats();
    virtual void ContainsBlockImpl() throw();
    virtual void AllocateAlignImpl() throw();
    virtual void DeallocateAlignImpl() throw();
    virtual void TryAllocateImpl() throw();
    virtual void GetName();
    virtual void Allocate() throw();
    virtual void Deallocate();
    virtual MovieDefRootNode* PointerInHeap(unsigned int, unsigned int, unsigned char);
};

struct MovieDefRootNode
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    uint32_t SpriteRefCount; // +0x18
    uint8_t pad1c[0x4];
    void* pDefImpl; // +0x20
    uint8_t pad28[0x8];
    uint8_t ImportFlag; // +0x30
    uint8_t pad31[0x7];
    void* pFontManager; // +0x38
    void* AbcFiles_Data_Data; // +0x40
    void* AbcFiles_Data_Size; // +0x48
    void* AbcFiles_Data_Policy; // +0x50
};

extern uint8_t Scaleform_GFx_AS3_MovieDefRootNode_vftable[];

MovieDefRootNode* Scaleform_GFx_AS3_MovieRoot_CreateMovieDefRootNode(void* apArg1, MemoryHeap* pheap, void* pdefImpl, bool importFlag)
{
    MovieDefRootNode* result = pheap->PointerInHeap(0x58, 0, importFlag);
    MovieDefRootNode* ret;
    if (result)
    {
        result->SpriteRefCount = 1;
        result->pDefImpl = pdefImpl;
        result->ImportFlag = importFlag;
        (&result->pFontManager)[0] = 0;
        (&result->m0)[0] = Scaleform_GFx_AS3_MovieDefRootNode_vftable;
        result->AbcFiles_Data_Data = 0;
        result->AbcFiles_Data_Size = 0;
        result->AbcFiles_Data_Policy = 0;
        ret = result;
    }
    else
    {
        ret = 0;
    }
    return ret;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_CreateMovieDefRootNode

// @f4 0x14208a670  Scaleform/gfx/as3/as3_avmstage.cpp:348
namespace ns_Scaleform_GFx_AS3_Stage_CreateNewInstanceName {
struct RefTarget;

struct ResultObject
{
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
    uint32_t counter;
};

struct ASMovieRootBase
{
    virtual void unk00();
    virtual void SetMovie();
    virtual void AdvanceFrame();
    virtual void ChangeMouseCursorType();
    virtual void CheckAvm();
    virtual void ClearDisplayList();
    virtual void CreateMovieDefRootNode();
    virtual void DoActions();
    virtual void FindTarget();
    virtual void ForceCollect();
    virtual void ForceEmergencyCollect();
    virtual void SuspendGC();
    virtual void ScheduleGC();
    virtual void GenerateMouseEvents();
    virtual void GenerateTouchEvents();
    virtual void GenerateGestureEvents();
    virtual void GetRootMovie();
    virtual void Init();
    virtual void NotifyMouseEvent();
    virtual void NotifyOnResize();
    virtual void NotifyQueueSetFocus();
    virtual void NotifyTransferFocus();
    virtual void NotifyOnFocusChange();
    virtual void NotifyGamePadAnalogEvent();
    virtual void NotifyStatusEvent();
    virtual void NotifyAccelerometerEvent();
    virtual void NotifyGeolocationEvent();
    virtual void OnMovieFocus();
    virtual void OnNextFrame();
    virtual void OnDeviceOrientationChanged();
    virtual void OnAppLifecycleEvent();
    virtual void OnAccelerometerEvent();
    virtual void OnGeolocationEvent();
    virtual void PrintObjectsReport();
    virtual void GetObjectsTree();
    virtual void GetDisplayObjectsTree();
    virtual void ProcessLoadQueueEntry();
    virtual void ProcessLoadVarsMT();
    virtual void ProcessLoadBinaryMT();
    virtual void RegisterAuxASClasses();
    virtual void ResolveStickyVariables();
    virtual void SetExternalInterfaceRetVal();
    virtual void SetMemoryParams();
    virtual void Shutdown();
    virtual void CreateString();
    virtual void CreateStringW();
    virtual void CreateObject();
    virtual void CreateArray();
    virtual void CreateFunction();
    virtual void SetVariable();
    virtual void GetVariable();
    virtual void SetVariableArray();
    virtual void SetVariableArraySize();
    virtual void GetVariableArraySize();
    virtual void GetVariableArray();
    virtual void IsAvailable();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void InvokeArgs();
    virtual void GetMemoryContext();
    virtual ResultObject* GetStringManager();
};

struct Level2
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ASMovieRootBase* interfaceObject;
};

struct Level1
{
    uint64_t unk00;
    uint64_t unk08;
    Level2* level2;
};

struct Self
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Level1* level1;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget*);

uint64_t** Scaleform_GFx_AS3_Stage_CreateNewInstanceName(Self* self, uint64_t** out)
{
    Level1* level1 = self->level1;
    ASMovieRootBase* interfaceObject = level1->level2->interfaceObject;
    ResultObject* result = interfaceObject->GetStringManager();
    bool reachedZero = (++result->counter == 0);
    uint64_t* slot = &result->unk40;
    *out = slot;
    if (reachedZero)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefTarget*)slot);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Stage_CreateNewInstanceName
