// Functions of Scaleform/render/Render_MatrixPool in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <xmmintrin.h>
#include <string.h>
#include <stdint.h>

// @f4 0x14233f150  Scaleform/render/Render_MatrixPool.cpp:401
namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_ctor {
struct MatrixPool;
struct Object2;
struct Object3;
struct Object4;

struct MatrixPool
{
    void* volatile m0; // +0x0
    int m8; // +0x8
    char padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    unsigned char m40; // +0x40
    uint8_t pad41[0xf];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    unsigned char m60; // +0x60
    uint8_t pad61[0xf];
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_Render_MatrixPoolImpl_MatrixPool_vftable[];

MatrixPool* Scaleform_Render_MatrixPoolImpl_MatrixPool_ctor(MatrixPool* apArg1, void* heap)
{
    apArg1->m10 = heap;
    apArg1->m0 = Scaleform_RefCountImplCore_vftable;
    (&apArg1->m8)[0] = 1;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    (&apArg1->m28)[0] = 0;
    void* ownVtable = Scaleform_Render_MatrixPoolImpl_MatrixPool_vftable;
    apArg1->m0 = ownVtable;
    (&apArg1->m30)[0] = heap;
    apArg1->m38 = apArg1;
    Object2* sub;
    sub = (Object2*)&apArg1->m40;
    sub->m0 = &apArg1->m40;
    (&sub->m8)[0] = sub;
    Object3* sub2 = (Object3*)&apArg1->m50;
    sub2->m0 = &apArg1->m50;
    (&sub2->m8)[0] = sub2;
    Object4* sub3 = (Object4*)&apArg1->m60;
    sub3->m0 = &apArg1->m60;
    sub3->m8 = sub3;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_ctor

// @f4 0x14233f1c0
void Scaleform_RefCountImplCore_dtor();

void Scaleform_RefCountBase_dtor(void)
{
    Scaleform_RefCountImplCore_dtor();
    return;
}

// @f4 0x14233f1d0
void Scaleform_RefCountImplCore_dtor();

void Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_73_dtor(void)
{
    Scaleform_RefCountImplCore_dtor();
    return;
}

// @f4 0x14233f1e0  Scaleform/render/Render_MatrixPool.cpp:168
// Does nothing (an empty override or callback).
void Scaleform_Render_MatrixPoolImpl_EntryHandleTable_dtor()
{
}

// @f4 0x14233f1f0  Scaleform/render/Render_MatrixPool.cpp:405
namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_dtor {
struct MatrixPool;
struct Object2;
struct DataPage;
struct Object4;
struct Object5;
struct MemoryHeap;

struct MatrixPool
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    __int64 m18; // +0x18
    __int64 m20; // +0x20
    uint8_t pad28[0x38];
    unsigned char m60; // +0x60
    uint8_t pad61[0x7];
    DataPage* m68; // +0x68
    uint8_t pad70[0x10];
    void* m80; // +0x80
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct DataPage
{
    Object4* m0; // +0x0
    Object5* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object5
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
extern unsigned char Scaleform_Render_MatrixPoolImpl_MatrixPool_vftable[];
void Scaleform_RefCountImplCore_dtor(MatrixPool*);

void Scaleform_Render_MatrixPoolImpl_MatrixPool_dtor(MatrixPool* apArg1)
{
    apArg1->m0 = Scaleform_Render_MatrixPoolImpl_MatrixPool_vftable;
    Object2* sub = (Object2*)&apArg1->m60;
    if (sub->m8 != sub)
    {
        DataPage* value2;
        do
        {
            value2 = apArg1->m68;
            apArg1->m68->m0->m8 = apArg1->m68->m8;
            value2->m8->m0 = value2->m0;
            (*(__int64*)&value2->m0) = -1;
            (*(__int64*)&value2->m8) = -1;
            void* value6 = apArg1->m80;
            apArg1->m18 += -0xfe0;
            --apArg1->m20;
            if (value6 != 0)
            {
                Scaleform_Memory_pGlobalHeap->vf12(value6);
            }
            apArg1->m80 = value2;
        } while (sub->m8 != sub);
    }
    if (apArg1->m80 != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1->m80);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_dtor

// @f4 0x14233f2d0  Scaleform/render/Render_MatrixPool.cpp:384
namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_operator_assign {
struct SharedOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    int64_t freeBytes;
};

// The header of the block a shared entry lives in.
struct SharedPage {
    void* unk00;
    void* unk08;
    SharedOwner* owner;
    uint16_t unk18;
    uint16_t freeUnits;
};

// A reference-counted entry inside a pooled block.
struct SharedEntry {
    void* text;
    int32_t refCount;
    int16_t pageOffset;
    uint8_t units;

    SharedPage* GetPage() { return reinterpret_cast<SharedPage*>(reinterpret_cast<uint8_t*>(this) + pageOffset); }
};

struct SharedNode {
    SharedEntry* entry;
};

extern SharedNode Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

void Scaleform_Render_MatrixPoolImpl_EntryHandle_ReleaseHandle(void* text);

// A handle to a shared node; the static empty node is not counted.
struct SharedHandle {
    SharedNode* node;

    void Scaleform_Render_MatrixPoolImpl_HMatrix_operator_assign(const SharedHandle& other);
};

// Copies another handle, taking a reference on its entry and dropping the old one.
void SharedHandle::Scaleform_Render_MatrixPoolImpl_HMatrix_operator_assign(const SharedHandle& other) {
    if (other.node != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
        ++other.node->entry->refCount;
    if (node != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle) {
        SharedEntry* entry = node->entry;
        if (--entry->refCount == 0) {
            SharedPage* page = entry->GetPage();
            page->freeUnits += static_cast<uint16_t>(entry->units << 4);
            page->owner->freeBytes += entry->units << 4;
            Scaleform_Render_MatrixPoolImpl_EntryHandle_ReleaseHandle(entry->text);
            entry->text = 0;
        }
    }
    node = other.node;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_operator_assign

// @f4 0x14233f370  Scaleform/render/Render_Matrix2x4.h:310
extern "C" {
    int32_t memcmp_2(const void* param1, const void* param2, size_t param3);
}

bool Scaleform_Render_operator_eq_Matrix2x4(const void* param_rdi, const void* param_rsi, const void* param_rdx)
{
    uint32_t compare_size = 0x20;
    int32_t result = memcmp_2(param_rdi, param_rsi, compare_size);

    return (result == 0);
}

// @f4 0x14233f390  Scaleform/render/Render_Matrix3x4.h:270
extern "C" {
    int32_t memcmp_2(const void* param1, const void* param2, size_t param3);
}

bool Scaleform_Render_operator_eq_Matrix3x4(const void* param_rdi, const void* param_rsi, const void* param_rdx)
{
    uint32_t compare_size = 0x30;
    int32_t result = memcmp_2(param_rdi, param_rsi, compare_size);

    return (result == 0);
}

// @f4 0x14233f3b0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_MatrixPoolImpl {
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
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_MatrixPoolImpl(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_MatrixPoolImpl

// @f4 0x14233f3f0
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_73 {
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
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_73(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_73

// @f4 0x14233f430
namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_scalar_deleting_dtor {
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
void Scaleform_Render_MatrixPoolImpl_MatrixPool_dtor(void* apThis);

void* Scaleform_Render_MatrixPoolImpl_MatrixPool_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_MatrixPoolImpl_MatrixPool_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_scalar_deleting_dtor

// @f4 0x14233f4a0  Scaleform/render/Render_MatrixPool.cpp:211
namespace ns_Scaleform_Render_MatrixPoolImpl_EntryHandleTable_AllocEntry {
struct MatrixPoolListNode
{
    MatrixPoolListNode* pPrev;
    MatrixPoolListNode* pNext;

    bool IsEmpty() const { return pNext == this; }
};

struct EntryHandle
{
    void* pHeader;
};

struct MatrixPoolHandlePage : MatrixPoolListNode
{
    int UseCount;
    EntryHandle* pFreeList;
};

struct EntryHandleTable
{
    char pad0[0x10];
    MatrixPoolListNode FullPages;
    MatrixPoolListNode PartiallyFreePages;
    EntryHandle* AllocEntry(void* header);
};

extern "C" bool Scaleform_Render_MatrixPoolImpl_EntryHandleTable_allocEntryPage(EntryHandleTable* table);

// Scaleform::Render::MatrixPoolImpl::EntryHandleTable::AllocEntry  // src: PDB 1.10.155
EntryHandle*EntryHandleTable::AllocEntry(void* header)
{
    if (PartiallyFreePages.IsEmpty() && !Scaleform_Render_MatrixPoolImpl_EntryHandleTable_allocEntryPage(this))
        return nullptr;

    MatrixPoolHandlePage* page = (MatrixPoolHandlePage*)PartiallyFreePages.pNext;
    EntryHandle* freeEntry = page->pFreeList;
    void* nextHeader = freeEntry->pHeader;
    ++page->UseCount;
    page->pFreeList = (EntryHandle*)nextHeader;
    if (freeEntry->pHeader == nullptr)
    {
        page->pPrev->pNext = page->pNext;
        page->pNext->pPrev = page->pPrev;
        page->pPrev = (MatrixPoolListNode*)-1;
        page->pNext = (MatrixPoolListNode*)-1;

        page->pPrev = FullPages.pPrev;
        page->pNext = (MatrixPoolListNode*)&FullPages;
        FullPages.pPrev->pNext = page;
        FullPages.pPrev = page;
    }
    freeEntry->pHeader = header;
    return freeEntry;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_EntryHandleTable_AllocEntry

// @f4 0x14233f540  Scaleform/render/Render_MatrixPool.cpp:115
namespace ns_Scaleform_Render_MatrixPoolImpl_DataPage_CopyData {
extern "C" void* memmove_2(void* dest, const void* src, size_t count);

struct Node {
    Node* prev;
    uint32_t unk08;
    uint16_t unk0c;
    uint8_t unk0e;
    uint8_t pad0f;
};

extern "C" void Scaleform_Render_MatrixPoolImpl_DataPage_CopyData(Node* self, Node* dest, Node* source)
{
    if (dest == source) {
        return;
    }
    uint32_t size = static_cast<uint32_t>(source->unk0e) << 4;
    memmove_2(dest, source, static_cast<int64_t>(static_cast<int32_t>(size)));
    Node* prev = dest->prev;
    dest->unk0c = static_cast<uint16_t>(reinterpret_cast<uintptr_t>(self) - reinterpret_cast<uintptr_t>(dest));
    *reinterpret_cast<Node**>(prev) = dest;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_DataPage_CopyData

// @f4 0x14233f5c0  Scaleform/render/Render_MatrixPool.cpp:479
namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_CreateMatrix_Matrix2x4_Cxform {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 Scaleform_Render_MatrixPoolImpl_MatrixPool_createMatrixHelper_Matrix2x4(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

Arg1* Scaleform_Render_MatrixPoolImpl_MatrixPool_CreateMatrix_Matrix2x4_Cxform(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 m, unsigned __int64 cx, unsigned int formatBits)
{
	unsigned __int64 matrix2x = Scaleform_Render_MatrixPoolImpl_MatrixPool_createMatrixHelper_Matrix2x4(auiArg0, m, cx, (unsigned int)formatBits);
	apArg1->u0 = matrix2x;
	return apArg1;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_CreateMatrix_Matrix2x4_Cxform

// @f4 0x14233f5f0  Scaleform/render/Render_MatrixPool.cpp:471
namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_CreateMatrix_Matrix2x4_float {
extern unsigned char Scaleform_Render_Cxform_Identity[];

// The result object holds the handle returned by the pool.  // src: PDB 1.10.155
typedef void* HMatrix;

// src: PDB 1.10.155
void* Scaleform_Render_MatrixPoolImpl_MatrixPool_createMatrixHelper_Matrix2x4(void* pPool, const void* pMatrix, const unsigned char* pCxform, unsigned int formatBits);

HMatrix* Scaleform_Render_MatrixPoolImpl_MatrixPool_CreateMatrix_Matrix2x4_float(void* pPool, HMatrix* pResult, const void* m, unsigned int formatBits)
{
    *pResult = Scaleform_Render_MatrixPoolImpl_MatrixPool_createMatrixHelper_Matrix2x4(pPool, m, Scaleform_Render_Cxform_Identity, formatBits);
    return pResult;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_CreateMatrix_Matrix2x4_float

// @f4 0x14233f620  Scaleform/render/Render_MatrixPool.cpp:483
namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_CreateMatrix_Matrix3x4_Cxform {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 Scaleform_Render_MatrixPoolImpl_MatrixPool_createMatrixHelper_Matrix3x4(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

Arg1* Scaleform_Render_MatrixPoolImpl_MatrixPool_CreateMatrix_Matrix3x4_Cxform(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 m, unsigned __int64 cx, unsigned int formatBits)
{
	unsigned __int64 matrix3x = Scaleform_Render_MatrixPoolImpl_MatrixPool_createMatrixHelper_Matrix3x4(auiArg0, m, cx, (unsigned int)formatBits);
	apArg1->u0 = matrix3x;
	return apArg1;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_CreateMatrix_Matrix3x4_Cxform

// @f4 0x14233f650  Scaleform/render/Render_MatrixPool.cpp:475
namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_CreateMatrix_Matrix3x4_float {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

extern char Scaleform_Render_Cxform_Identity[];
unsigned __int64 Scaleform_Render_MatrixPoolImpl_MatrixPool_createMatrixHelper_Matrix3x4(unsigned __int64, unsigned __int64, void*);

Arg1* Scaleform_Render_MatrixPoolImpl_MatrixPool_CreateMatrix_Matrix3x4_float(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 m)
{
	unsigned __int64 matrix3x = Scaleform_Render_MatrixPoolImpl_MatrixPool_createMatrixHelper_Matrix3x4(auiArg0, m, Scaleform_Render_Cxform_Identity);
	apArg1->u0 = matrix3x;
	return apArg1;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_CreateMatrix_Matrix3x4_float

// @f4 0x14233f680  Scaleform/render/Render_MatrixPool.cpp:467
namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_CreateMatrix {
extern uint8_t Scaleform_Render_Matrix2x4_float_Identity[]; // the type descriptor
extern uint8_t Scaleform_Render_Cxform_Identity[]; // the type name

// src: reasoned (a handle returned by value)
struct Handle
{
    Handle(void* p) : pointer(p) {}

    void* pointer;
};

// src: reasoned
struct MatrixPool
{
    Handle Scaleform_Render_MatrixPoolImpl_MatrixPool_CreateMatrix(uint32_t flags);
    void*            Scaleform_Render_MatrixPoolImpl_MatrixPool_createMatrixHelper_Matrix2x4(void* type, void* name, uint32_t flags);
};

// Looks the registered type up and returns its handle.
Handle MatrixPool::Scaleform_Render_MatrixPoolImpl_MatrixPool_CreateMatrix(uint32_t formatBits)
{
    return Handle(Scaleform_Render_MatrixPoolImpl_MatrixPool_createMatrixHelper_Matrix2x4(Scaleform_Render_Matrix2x4_float_Identity, Scaleform_Render_Cxform_Identity, formatBits));
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_CreateMatrix

// @f4 0x14233f7d0  Scaleform/render/Render_MatrixPool.cpp:488
namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_MemorySqueeze {
extern "C" bool Scaleform_Render_MatrixPoolImpl_MatrixPool_squeezeMemoryRange(void* self, void* a, void* b, uint32_t c);

struct MatrixPool {
    uint8_t unk00[0x18];
    uint64_t unk18;
    uint8_t unk20[8];
    uint64_t unk28;
    uint8_t unk30[0x38];
    void* unk68;
    uint8_t unk70[8];
    void* unk78;
};

extern "C" bool Scaleform_Render_MatrixPoolImpl_MatrixPool_MemorySqueeze(MatrixPool* self, uint32_t type)
{
    if (type != 2) {
        uint64_t r8 = (self->unk18 + self->unk18 * 2) >> 5;
        if (self->unk28 < r8) {
            return false;
        }
    }
    if (type == 0) {
        void* rdx = self->unk78;
        if (rdx != nullptr) {
            void** r8 = static_cast<void**>(self->unk68);
            if (Scaleform_Render_MatrixPoolImpl_MatrixPool_squeezeMemoryRange(self, rdx, *r8, 0)) {
                return true;
            }
        }
    }
    void* rdx = self->unk68;
    void* r8 = *static_cast<void**>(rdx);
    return Scaleform_Render_MatrixPoolImpl_MatrixPool_squeezeMemoryRange(self, rdx, r8, type);
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_MemorySqueeze

// @f4 0x14233f900  Scaleform/render/Render_MatrixPool.cpp:244
namespace ns_Scaleform_Render_MatrixPoolImpl_DataHeader_Release {
extern "C" void Scaleform_Render_MatrixPoolImpl_EntryHandle_ReleaseHandle(void* self);

struct Scaleform_Render_MatrixPoolImpl_DataHeader_Release_Struct {
    void* unk00;
    uint32_t unk08;
    int16_t unk0c;
    uint8_t unk0e;
    uint8_t pad0f;
    uint8_t unk10[0x0a];
    int16_t unk1a;
};

extern "C" void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(Scaleform_Render_MatrixPoolImpl_DataHeader_Release_Struct* self)
{
    if (--self->unk08 == 0) {
        uint16_t ax = (uint16_t)self->unk0e << 4;
        int64_t rdx = self->unk0c;
        int16_t* p1 = reinterpret_cast<int16_t*>(reinterpret_cast<uint8_t*>(self) + rdx + 0x1a);
        *p1 += static_cast<int16_t>(ax);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        uint32_t eax = (uint32_t)self->unk0e << 4;
        void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + rdx + 0x10);
        uint64_t* p2 = reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x28);
        *p2 += static_cast<int64_t>(static_cast<int32_t>(eax));
        Scaleform_Render_MatrixPoolImpl_EntryHandle_ReleaseHandle(self->unk00);
        self->unk00 = nullptr;
    }
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_DataHeader_Release

// @f4 0x14233f950  Scaleform/render/Render_MatrixPool.cpp:136
namespace ns_Scaleform_Render_MatrixPoolImpl_EntryHandle_ReleaseHandle {
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Node {
    Node* prev;
    Node* next;
    uint32_t count;
    uint32_t unk14;
    Node* unk18;
    Node* unk20;
};

extern "C" void Scaleform_Render_MatrixPoolImpl_EntryHandle_ReleaseHandle(Node* self)
{
    Node* r8 = reinterpret_cast<Node*>(reinterpret_cast<uintptr_t>(self) & 0xfffffffffffff800ULL);
    Node* r9 = self;

    if (r8->unk18 == nullptr) {
        Node* rdx = r8->prev;
        Node* rax = r8->next;
        rdx->next = rax;
        rax = r8->prev;
        rdx = r8->next;
        rdx->prev = rax;
        Node* rcx = r8->unk20;
        r8->prev = reinterpret_cast<Node*>(0xffffffffffffffffULL);
        r8->next = reinterpret_cast<Node*>(0xffffffffffffffffULL);
        rax = *reinterpret_cast<Node**>(reinterpret_cast<uint8_t*>(rcx) + 0x28);
        rcx = reinterpret_cast<Node*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        r8->next = rax;
        r8->prev = rcx;
        rax = rcx->next;
        rax->prev = r8;
        rcx->next = r8;
    }

    Node* rax = r8->unk18;
    r9->prev = rax;
    --r8->count;
    r8->unk18 = r9;

    if (r8->count != 0) {
        return;
    }

    Node* rcx = r8->prev;
    rax = r8->next;
    rcx->next = rax;
    rcx = r8->next;
    rax = r8->prev;
    rcx->prev = rax;
    r8->prev = reinterpret_cast<Node*>(0xffffffffffffffffULL);
    r8->next = reinterpret_cast<Node*>(0xffffffffffffffffULL);
    rcx = static_cast<Node*>(Scaleform_Memory_pGlobalHeap);
    void** vtbl = *reinterpret_cast<void***>(rcx);
    reinterpret_cast<void(*)(void*, Node*)>(vtbl[0xc])(rcx, r8);
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_EntryHandle_ReleaseHandle

// @f4 0x14233f9f0  Scaleform/kernel/sf_list.h:49
namespace ns_Scaleform_ListNode_Scaleform_Render_MatrixPoolImpl_DataPage_RemoveNode {
// A node of an intrusive doubly linked list: next at +0, previous at +8.
struct ListNode
{
	ListNode* m_next;
	ListNode* m_prev;

	void RemoveNode();
};

// Takes the node out of its list and marks its links as unlinked.
void ListNode::RemoveNode()
{
	m_next->m_prev = m_prev;
	m_prev->m_next = m_next;
	m_next = reinterpret_cast<ListNode*>(-1);
	m_prev = reinterpret_cast<ListNode*>(-1);
}
}   // namespace ns_Scaleform_ListNode_Scaleform_Render_MatrixPoolImpl_DataPage_RemoveNode

// @f4 0x14233fa20  Scaleform/kernel/sf_list.h:49
namespace ns_Scaleform_ListNode_RemoveNode_MatrixPoolImpl {
struct ListNode {
    ListNode* prev;
    ListNode* next;
    void RemoveNode();
};

void ListNode::RemoveNode()
{
    prev->next = next;
    next->prev = prev;
    prev = (ListNode*)-1;
    next = (ListNode*)-1;
}
}   // namespace ns_Scaleform_ListNode_RemoveNode_MatrixPoolImpl

// @f4 0x14233fa50  Scaleform/render/Render_MatrixPool.cpp:339
namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_SetCxform {
struct DataHeader {
    uint64_t header;
    uint32_t size;
    uint16_t capacity;
    uint8_t subtype;
    uint8_t flags;
};

struct EntryHandle {
    DataHeader* data;
};

struct ValuePool;
struct PoolOwner {
    void* allocator;
    ValuePool* pool;
};

struct ValuePage {
    uint8_t pageHeader[0x20];
    PoolOwner* owner;
};

struct Cxform {
    __m128 first;
    __m128 second;
};

extern const Cxform Scaleform_Render_Cxform_Identity;
extern const uint8_t Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[][5];

bool Scaleform_Render_Cxform_operator_eq(const Cxform*, const Cxform*);
void Scaleform_Render_MatrixPoolImpl_MatrixPool_reallocMatrixData(ValuePool*, EntryHandle*, uint32_t);

struct HMatrix {
    EntryHandle* handle;

    void Scaleform_Render_MatrixPoolImpl_HMatrix_SetCxform(const Cxform& value);
};

void HMatrix::Scaleform_Render_MatrixPoolImpl_HMatrix_SetCxform(const Cxform& m)
{
    if (!(handle->data->flags & 1)) {
        if (Scaleform_Render_Cxform_operator_eq(&m, &Scaleform_Render_Cxform_Identity)) {
            return;
        }

        EntryHandle* current = handle;
        const uint32_t flags = current->data->flags | 1;
        const uintptr_t pageAddress = reinterpret_cast<uintptr_t>(current) & ~uintptr_t(0x7ff);
        ValuePage* page = reinterpret_cast<ValuePage*>(pageAddress);
        Scaleform_Render_MatrixPoolImpl_MatrixPool_reallocMatrixData(page->owner->pool, current, flags);
    }

    DataHeader* data = handle->data;
    const size_t slot = Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[data->flags & 0xf][0] + size_t(1);
    __m128* destination = reinterpret_cast<__m128*>(data) + slot;
    destination[0] = m.first;
    destination[1] = m.second;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_SetCxform

// @f4 0x14233fc60  Scaleform/render/Render_MatrixPool.cpp:327
namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_SetMatrix3D {
struct Block
{
    uint8_t pad[0xf];
    uint8_t type : 4;       // 0xf
    uint8_t dirty : 1;
    uint8_t pad2 : 3;
    uint8_t data[1];        // 0x10
};

struct Mat
{
    uint32_t m[12];

    Mat& operator=(const Mat& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2]; m[3] = o.m[3];
        m[4] = o.m[4]; m[5] = o.m[5]; m[6] = o.m[6]; m[7] = o.m[7];
        m[8] = o.m[8]; m[9] = o.m[9]; m[10] = o.m[10]; m[11] = o.m[11];
        return *this;
    }
};

struct Row
{
    uint8_t pad[0x10];
    Mat mat;
};

struct Context
{
    char pad[8];
    void* owner;            // 0x08
};

struct Page
{
    char pad[0x20];
    Context* context;     // 0x20
};

extern uint8_t Scaleform_Render_Matrix3x4_float_Identity[];
extern uint8_t Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_4[];

void Scaleform_Render_MatrixPoolImpl_MatrixPool_reallocMatrixData(void* owner, Block** slot, uint32_t flags);

struct HMatrix
{
    Block** slot;

    void Scaleform_Render_MatrixPoolImpl_HMatrix_SetMatrix3D(const Mat* src);
};

void HMatrix::Scaleform_Render_MatrixPoolImpl_HMatrix_SetMatrix3D(const Mat* m)
{
    Block** s = slot;
    uint8_t flags = ((uint8_t*)*s)[0xf];
    if (!(flags & 0x10))
    {
        if (memcmp(m, Scaleform_Render_Matrix3x4_float_Identity, 0x30) == 0)
            return;
        Page* page = (Page*)((uint64_t)s & 0xfffffffffffff800ull);
        Scaleform_Render_MatrixPoolImpl_MatrixPool_reallocMatrixData(page->context->owner, s, flags | 0x10);
    }
    Block* block = *slot;
    Row* row = (Row*)((char*)block + (int)(Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_4[block->type * 5] << 4));
    row->mat = *m;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_SetMatrix3D

// @f4 0x14233fd50  Scaleform/render/Render_MatrixPool.cpp:351
namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_SetTextureMatrix {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MatrixPool.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14233fd50
extern "C" int memcmp(const void* a, const void* b, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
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
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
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
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    static Matrix2x4    Scaleform_Render_Matrix2x4_float_Identity;
    inline void        SetMatrix(const Matrix2x4 &m);
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
    inline friend bool                operator == (const Matrix2x4 &m1, const Matrix2x4 &m2)
	{
        return memcmp(m1.M, m2.M, sizeof(Matrix2x4<T>)) == 0;
	}
};
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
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
typedef Matrix2x4<float> Matrix2F;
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
namespace MatrixPoolImpl {
    class MatrixPool;
}
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class  DataHeader;
struct HandlePage;
enum {
    Pool_DataUnitSize   = 16,
    Pool_DataUnitAlign  = 16,
    Pool_DataUnitMask   = Pool_DataUnitAlign - 1,
    Pool_UserDataUnits  = 4,
    Pool_UserDataSize   = Pool_DataUnitSize * Pool_UserDataUnits
};
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform      = 0,
        Element_T0          = 1,
        Element_T1          = 2,
        Element_UserData    = 3,
        Element_Matrix      = 4,
        Element_Last_Index  = Element_Matrix
    };
    enum {
        Has_TableSize = 1 << Element_Last_Index,
        Has_TableMask = Has_TableSize - 1
    };
    struct ElementsInfo
    {
        UByte Offsets[Element_Last_Index+1];
    };
    static ElementsInfo Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Has_TableSize];
};
struct EntryHandle
{
    typedef HMatrixConstants::ElementIndex ElementIndex;
    union {
        DataHeader*  pHeader;
        EntryHandle* pNext;
    };
    inline HandlePage* GetHandlePage();
    void ReallocToFormat(unsigned formatBits);
    void ReallocAddElement(ElementIndex index);
    inline Matrix2F* GetTextureMatrixPtr(ElementIndex e);
    inline bool      FormatHasElement(ElementIndex index) const;
};
class EntryHandleTable
{
    friend struct EntryHandle;
    MemoryHeap*         pHeap;
    MatrixPool*         pPool;
};
class DataHeader : public HMatrixConstants
{
public:
    EntryHandle* pHandle;
    UInt32       RefCount;
    SInt16       DataPageOffset;
    UByte        UnitSize;
    UByte        Format;
    UByte*       GetDataStart()
    { return ((UByte*)this + Pool_DataUnitSize); }
    void*       GetData(ElementIndex index)
    { return (GetDataStart() + GetElementInfo().Offsets[index] * Pool_DataUnitSize); }
    Matrix2F*   GetTextureMatrixPtr(ElementIndex e) { return (Matrix2F*)GetData(e); }
    const ElementsInfo& GetElementInfo() const
    { return Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Format & Has_TableMask]; }
    bool FormatHasElement(ElementIndex index)
    {
        return (Format & (1<<index)) != 0;
    }
    unsigned GetFormatBits() const { return (unsigned)Format; }
};
inline Matrix2F* EntryHandle::GetTextureMatrixPtr(ElementIndex e)
{ return pHeader->GetTextureMatrixPtr(e); }
inline bool      EntryHandle::FormatHasElement(ElementIndex index) const
{ return pHeader->FormatHasElement(index); }
class HMatrix : public HMatrixConstants
{
    EntryHandle *pHandle;
    static ElementIndex toTextureElementIndex(unsigned index)
    {
        return (ElementIndex)(Element_T0 + index);
    }
public:
    void            SetTextureMatrix(const Matrix2F& m, unsigned index);
};
class MatrixPool : public RefCountBase<MatrixPool, StatRender_MatrixPool_Mem>,
                   public HMatrixConstants
{
    friend struct EntryHandle;
private:
    bool        reallocMatrixData(EntryHandle* handle, unsigned formatBits);
};
}}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
enum {
    Pool_HandlePageSize = 2048 - 16,
    Pool_HandlePageAlign= 2048,
    Pool_HandlePageMask = Pool_HandlePageAlign-1,
    Pool_DataPageSize   = 4096,
    Pool_DataPageAlign  = Pool_DataUnitAlign
};
struct HandlePageBase : ListNode<HandlePageBase>
{
    unsigned          UseCount;
    EntryHandle*      pFreeList;
    EntryHandleTable* pTable;
};
struct HandlePage : HandlePageBase
{
};
inline HandlePage* EntryHandle::GetHandlePage()
{
    return (HandlePage*)(UPInt(this) & ~UPInt(Pool_HandlePageMask));
}
void EntryHandle::ReallocToFormat(unsigned formatBits)
{
    GetHandlePage()->pTable->pPool->reallocMatrixData(this, formatBits);
}
void EntryHandle::ReallocAddElement(ElementIndex index)
{
    ReallocToFormat(pHeader->GetFormatBits() | (1 << index));
}
void HMatrix::SetTextureMatrix(const Matrix2F& m, unsigned index)
{
    ElementIndex e = toTextureElementIndex(index);
    if (!pHandle->FormatHasElement(e))
    {
        if (m == Matrix2F::Scaleform_Render_Matrix2x4_float_Identity)
            return;
        pHandle->ReallocAddElement(e);
    }
    *pHandle->GetTextureMatrixPtr(e) = m;
}
}}}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_SetTextureMatrix

// @f4 0x14233fe50  Scaleform/render/Render_MatrixPool.cpp:364
namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_SetUserData {
struct DataHeader
{
    uint64_t header;
    uint32_t size;
    union
    {
        uint32_t attributes;
        struct
        {
            uint16_t capacity;
            uint8_t subtype;
            uint8_t flags;
        } fields;
    };
};

struct EntryHandle
{
    DataHeader* data;
};

struct ValuePool;
struct PoolOwner
{
    void* allocator;
    ValuePool* pool;
};

struct ValuePage
{
    unsigned char pageHeader[0x20];
    PoolOwner* owner;
};

extern const uint8_t Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_3[][5];
void Scaleform_Render_MatrixPoolImpl_MatrixPool_reallocMatrixData(ValuePool* pool, EntryHandle* handle, uint32_t flags);

struct HMatrix
{
    EntryHandle* handle;

    void Scaleform_Render_MatrixPoolImpl_HMatrix_SetUserData(const void* source, size_t size);
};

void HMatrix::Scaleform_Render_MatrixPoolImpl_HMatrix_SetUserData(const void* source, size_t size)
{
    if (!(handle->data->fields.flags & 8))
    {
        if (!source)
            return;

        const uint32_t flags = (handle->data->attributes >> 24) | 8;
        const uintptr_t pageAddress = reinterpret_cast<uintptr_t>(handle) & ~uintptr_t(0x7ff);
        ValuePage* page = reinterpret_cast<ValuePage*>(pageAddress);
        Scaleform_Render_MatrixPoolImpl_MatrixPool_reallocMatrixData(page->owner->pool, handle, flags);
    }

    DataHeader* data = handle->data;
    const int offset = Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_3[data->fields.flags & 0xf][0] * 16;
    unsigned char* destination = reinterpret_cast<unsigned char*>(data + 1) + offset;
    if (source)
    {
        memcpy(destination, source, size);
        return;
    }
    memset(destination, 0, size);
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_SetUserData

// @f4 0x14233ff00  Scaleform/render/Render_MatrixPool.cpp:566
namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_allocData {
extern "C" bool Scaleform_Render_MatrixPoolImpl_MatrixPool_ensureAllocSpace(void* self, uint64_t size);

struct MatrixPool {
    uint8_t unk00[0x70];
    uint8_t* unk70;
};

extern "C" void* Scaleform_Render_MatrixPoolImpl_MatrixPool_allocData(MatrixPool* self, uint64_t size, void* handle)
{
    uint8_t* rax = self->unk70;
    uint64_t rdi = size + 0x10;
    if (rax != nullptr) {
        uint16_t v = *reinterpret_cast<uint16_t*>(rax + 0x18);
        if (static_cast<uint64_t>(v) >= rdi) {
            goto alloc;
        }
    }
    if (!Scaleform_Render_MatrixPoolImpl_MatrixPool_ensureAllocSpace(self, rdi)) {
        return nullptr;
    }
alloc:
    {
        uint8_t* rcx = self->unk70;
        uint64_t rbx = size >> 4;
        uint16_t ax = *reinterpret_cast<uint16_t*>(rcx + 0x18);
        uint16_t* r8 = reinterpret_cast<uint16_t*>(rcx + 0x18);
        uint8_t* rdx = rcx - ax + 0x1000;
        uint8_t bl = static_cast<uint8_t>(rbx) + 1;
        uint16_t cx = static_cast<uint16_t>(reinterpret_cast<uintptr_t>(rcx) - reinterpret_cast<uintptr_t>(rdx));
        *reinterpret_cast<uint16_t*>(rdx + 0xc) = cx;
        *reinterpret_cast<void**>(rdx) = handle;
        *reinterpret_cast<uint32_t*>(rdx + 8) = 1;
        *(rdx + 0xe) = bl;
        *(rdx + 0xf) = 0;
        *r8 = static_cast<uint16_t>(*r8 - static_cast<uint16_t>(rdi));
        return rdx;
    }
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_allocData

// @f4 0x14233ffa0  Scaleform/render/Render_MatrixPool.cpp:511
namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_allocDataPage {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MatrixPool.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14233ffa0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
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
public:
    typedef T ValueType;
    void PushBack(ValueType* p)
    {
        p->pPrev          =  Root.pPrev;
        p->pNext          = (ValueType*)&Root;
        Root.pPrev->pNext =  p;
        Root.pPrev        =  p;
    }
private:
    ListNode<B> Root;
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
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size, UPInt align)                          { return heap->Alloc(size, align); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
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
}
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
    };
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class MatrixPool;
}
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
struct DataPage;
struct HandlePage;
struct HandlePageBase;
enum {
    Pool_DataUnitSize   = 16,
    Pool_DataUnitAlign  = 16,
    Pool_DataUnitMask   = Pool_DataUnitAlign - 1,
    Pool_UserDataUnits  = 4,
    Pool_UserDataSize   = Pool_DataUnitSize * Pool_UserDataUnits
};
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform      = 0,
        Element_T0          = 1,
        Element_T1          = 2,
        Element_UserData    = 3,
        Element_Matrix      = 4,
        Element_Last_Index  = Element_Matrix
    };
};
class EntryHandleTable
{
    MemoryHeap*         pHeap;
    MatrixPool*         pPool;
    List<HandlePage, HandlePageBase> FullPages;
    List<HandlePage, HandlePageBase> PartiallyFreePages;
};
class MatrixPool : public RefCountBase<MatrixPool, StatRender_MatrixPool_Mem>,
                   public HMatrixConstants
{
private:
    MemoryHeap* pHeap;
    UPInt       AllocatedSpace;
    UPInt       DataPageCount;
    UPInt       FreedSpace;
    EntryHandleTable HandleTable;
    List<DataPage> DataPages;
    DataPage* pAllocPage;
    DataPage* pSqueezePage;
    DataPage* pLastFreedPage;
    bool        allocDataPage();
};
}}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
enum {
    Pool_HandlePageSize = 2048 - 16,
    Pool_HandlePageAlign= 2048,
    Pool_HandlePageMask = Pool_HandlePageAlign-1,
    Pool_DataPageSize   = 4096,
    Pool_DataPageAlign  = Pool_DataUnitAlign
};
struct DataPage : ListNode<DataPage>
{
    MatrixPool* pPool;
    UInt16      FreeTail;
    UInt16      FreeMiddle;
    static inline UPInt  GetDataSize()
    { return Pool_DataPageSize - sizeof(DataPage); }
    void Init(MatrixPool* pool)
    {
        pPool     = pool;
        FreeTail  = (UInt16)DataPage::GetDataSize();
        FreeMiddle= 0;
    }
};
bool MatrixPool::allocDataPage()
{
    DataPage* page;
    if (!pLastFreedPage)
    {
        page = (DataPage*)Scaleform::Memory::AllocInHeap((pHeap),(Pool_DataPageSize),(Pool_DataPageAlign));
        if (!page) return false;
    }
    else
    {
        page = pLastFreedPage;
        pLastFreedPage = 0;
    }
    page->Init(this);
    DataPages.PushBack(page);
    AllocatedSpace += DataPage::GetDataSize();
    DataPageCount++;
    pAllocPage = page;
    return true;
}
}}}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_allocDataPage

// @f4 0x142340030  Scaleform/render/Render_MatrixPool.cpp:189
namespace ns_Scaleform_Render_MatrixPoolImpl_EntryHandleTable_allocEntryPage {
// src: reasoned name. Adds a page to a fixed-size block pool: allocates a 0x7f0-byte page (2 KB aligned) from the
// pool's allocator, threads its 0xf9 eight-byte blocks into a free list, and links the page at the front of the
// pool's page list. Returns false when the allocation fails.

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
    virtual void* Alloc(size_t size, size_t alignment, void* info);   // slot 9
};

struct PageLink
{
    PageLink* next;   // 00
    PageLink* prev;   // 08
};

struct Pool;

struct Page
{
    PageLink link;        // 00
    uint32_t usedCount;            // 10
    void* freeList;                // 18
    Pool* owner;          // 20
    void* blocks[0xf9];            // 28
};

struct Pool
{
    bool AddPage();

    MemoryHeap* allocator;   // 00
    char unk08[0x20 - 0x08];
    PageLink pages;             // 20
};

bool Pool::AddPage()
{
    Page* page = (Page*)allocator->Alloc(0x7f0, 0x800, 0);
    if (!page)
        return false;
    page->owner = this;
    page->usedCount = 0;
    void* next = 0;
    void** slot = &page->blocks[0xf8];
    for (int i = 0; i < 0xf9; ++i) {
        *slot = next;
        next = slot;
        --slot;
    }
    PageLink* head = &pages;
    page->freeList = next;
    PageLink* first = head->next;
    page->link.prev = head;
    page->link.next = first;
    head->next->prev = &page->link;
    head->next = &page->link;
    return true;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_EntryHandleTable_allocEntryPage

// @f4 0x1423400b0  Scaleform/render/Render_MatrixPool.cpp:587
namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_allocMatrixData {
struct SizeClassInfo {
    uint8_t size;
    uint8_t unk01[4];
};

extern SizeClassInfo Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_4[];

struct EntryHandle {
    uint8_t* memory;
};

struct BlockList;
EntryHandle* Scaleform_Render_MatrixPoolImpl_EntryHandleTable_AllocEntry(BlockList* list, void* unused);
void Scaleform_Render_MatrixPoolImpl_EntryHandle_ReleaseHandle(EntryHandle* block);

struct MatrixPool {
    EntryHandle* Scaleform_Render_MatrixPoolImpl_MatrixPool_allocMatrixData(uint32_t flags);
    uint8_t* Scaleform_Render_MatrixPoolImpl_MatrixPool_allocData(uint32_t size, EntryHandle* block);

    uint8_t unk00[0x30];
    BlockList* list;
};

// Allocates a block whose size follows the flags' size class.
EntryHandle* MatrixPool::Scaleform_Render_MatrixPoolImpl_MatrixPool_allocMatrixData(uint32_t formatBits) {
    uint32_t sizeClass = Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_4[formatBits & 0xf].size;
    EntryHandle* block = Scaleform_Render_MatrixPoolImpl_EntryHandleTable_AllocEntry(reinterpret_cast<BlockList*>(&list), 0);
    if (!block) {
        return 0;
    }
    uint32_t sizeIndex = (((formatBits & 0x10) | 0x20) >> 4) + sizeClass;
    uint8_t* memory = Scaleform_Render_MatrixPoolImpl_MatrixPool_allocData(sizeIndex * 16, block);
    block->memory = memory;
    if (!memory) {
        Scaleform_Render_MatrixPoolImpl_EntryHandle_ReleaseHandle(block);
        return 0;
    }
    memory[0xf] = static_cast<uint8_t>(formatBits);
    return block;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_allocMatrixData

// @f4 0x142340140  Scaleform/render/Render_MatrixPool.cpp:419
namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_createMatrixHelper_Matrix2x4 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MatrixPool.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142340140
extern "C" void* memset(void* dst, int value, size_t count);

namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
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
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
};
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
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
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
typedef Matrix2x4<float> Matrix2F;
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
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class  DataHeader;
enum {
    Pool_DataUnitSize   = 16,
    Pool_DataUnitAlign  = 16,
    Pool_DataUnitMask   = Pool_DataUnitAlign - 1,
    Pool_UserDataUnits  = 4,
    Pool_UserDataSize   = Pool_DataUnitSize * Pool_UserDataUnits
};
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform      = 0,
        Element_T0          = 1,
        Element_T1          = 2,
        Element_UserData    = 3,
        Element_Matrix      = 4,
        Element_Last_Index  = Element_Matrix
    };
    enum FormatBits
    {
        Has_Cxform          = 1 << Element_Cxform,
        Has_T0              = 1 << Element_T0,
        Has_T1              = 1 << Element_T1,
        Has_UserData        = 1 << Element_UserData,
        Has_3D              = 1 << Element_Matrix,
        Has_2D              = 0,
        Has_T0_T1           = Has_T0 | Has_T1,
        Has_Cxform_T0       = Has_Cxform | Has_T0,
        Has_Cxform_T0_T1    = Has_Cxform | Has_T0 | Has_T1,
        Has_Cxform_3D       = Has_Cxform | Has_3D,
        Has_Cxform_T0_3D    = Has_Cxform | Has_T0 | Has_3D,
        Has_Cxform_T0_T1_3D = Has_Cxform | Has_T0 | Has_T1 | Has_3D,
    };
    enum {
        Has_TableSize = 1 << Element_Last_Index,
        Has_TableMask = Has_TableSize - 1
    };
    struct ElementsInfo
    {
        UByte Offsets[Element_Last_Index+1];
    };
    static ElementsInfo Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Has_TableSize];
};
struct EntryHandle
{
    typedef HMatrixConstants::ElementIndex ElementIndex;
    union {
        DataHeader*  pHeader;
        EntryHandle* pNext;
    };
    inline void*     GetUserDataPtr();
    inline Matrix2F* GetMatrixPtr();
    inline Cxform*   GetCxformPtr();
    inline Matrix2F* GetTextureMatrixPtr(ElementIndex e);
};
class DataHeader : public HMatrixConstants
{
public:
    EntryHandle* pHandle;
    UInt32       RefCount;
    SInt16       DataPageOffset;
    UByte        UnitSize;
    UByte        Format;
    UByte*       GetDataStart()
    { return ((UByte*)this + Pool_DataUnitSize); }
    void*       GetData(ElementIndex index)
    { return (GetDataStart() + GetElementInfo().Offsets[index] * Pool_DataUnitSize); }
    void*       GetUserDataPtr()    { return GetData(Element_UserData); }
    Matrix2F*   GetMatrixPtr()      { return (Matrix2F*)GetData(Element_Matrix); }
    Cxform*     GetCxformPtr()      { return (Cxform*)GetData(Element_Cxform); }
    Matrix2F*   GetTextureMatrixPtr(ElementIndex e) { return (Matrix2F*)GetData(e); }
    const ElementsInfo& GetElementInfo() const
    { return Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Format & Has_TableMask]; }
};
inline void*     EntryHandle::GetUserDataPtr()      { return pHeader->GetUserDataPtr(); }
inline Matrix2F* EntryHandle::GetMatrixPtr()        { return pHeader->GetMatrixPtr(); }
inline Cxform*   EntryHandle::GetCxformPtr()        { return pHeader->GetCxformPtr(); }
inline Matrix2F* EntryHandle::GetTextureMatrixPtr(ElementIndex e)
{ return pHeader->GetTextureMatrixPtr(e); }
class HMatrix : public HMatrixConstants
{
    friend class  MatrixPool;
    static EntryHandle NullHandle;
};
class MatrixPool : public RefCountBase<MatrixPool, StatRender_MatrixPool_Mem>,
                   public HMatrixConstants
{
private:
    EntryHandle* createMatrixHelper(const Matrix2F& m, const Cxform& cx,
                                    unsigned formatBits);
    EntryHandle* allocMatrixData(unsigned formatBits);
};
}}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
EntryHandle* MatrixPool::createMatrixHelper(const Matrix2F& m, const Cxform& cx,
                                            unsigned formatBits)
{
    EntryHandle* h = allocMatrixData(formatBits);
    if (h)
    {
        *h->GetMatrixPtr() = m;
        if (formatBits & Has_Cxform)
            *h->GetCxformPtr() = cx;
        if (formatBits & Has_T0)
            h->GetTextureMatrixPtr(Element_T0)->SetIdentity();
        if (formatBits & Has_T1)
            h->GetTextureMatrixPtr(Element_T1)->SetIdentity();
        if (formatBits & Has_UserData)
            memset(h->GetUserDataPtr(), 0, Pool_UserDataSize);
    }
    else
    {
        h = &HMatrix::NullHandle;
    }
    return h;
}
}}}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_createMatrixHelper_Matrix2x4

// @f4 0x142340300  Scaleform/render/Render_MatrixPool.cpp:444
namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_createMatrixHelper_Matrix3x4 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MatrixPool.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142340300
extern "C" void* memcpy(void* dst, const void* src, size_t count);
extern "C" void* memset(void* dst, int value, size_t count);

namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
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
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
     void     SetIdentity();
};
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
typedef Matrix2x4<float> Matrix2F;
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
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    public:
        void Set(const T *pVals, int count) { ((void)0); memcpy(M, pVals, count*sizeof(T));   }
        void Set(const Matrix3x4 &mat)      { Set(&mat.M[0][0], 12); }
        inline const Matrix3x4&            operator =  (const Matrix3x4 &m)
        {
            Set(m);
            return *this;
        }
    };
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
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class  DataHeader;
enum {
    Pool_DataUnitSize   = 16,
    Pool_DataUnitAlign  = 16,
    Pool_DataUnitMask   = Pool_DataUnitAlign - 1,
    Pool_UserDataUnits  = 4,
    Pool_UserDataSize   = Pool_DataUnitSize * Pool_UserDataUnits
};
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform      = 0,
        Element_T0          = 1,
        Element_T1          = 2,
        Element_UserData    = 3,
        Element_Matrix      = 4,
        Element_Last_Index  = Element_Matrix
    };
    enum FormatBits
    {
        Has_Cxform          = 1 << Element_Cxform,
        Has_T0              = 1 << Element_T0,
        Has_T1              = 1 << Element_T1,
        Has_UserData        = 1 << Element_UserData,
        Has_3D              = 1 << Element_Matrix,
        Has_2D              = 0,
        Has_T0_T1           = Has_T0 | Has_T1,
        Has_Cxform_T0       = Has_Cxform | Has_T0,
        Has_Cxform_T0_T1    = Has_Cxform | Has_T0 | Has_T1,
        Has_Cxform_3D       = Has_Cxform | Has_3D,
        Has_Cxform_T0_3D    = Has_Cxform | Has_T0 | Has_3D,
        Has_Cxform_T0_T1_3D = Has_Cxform | Has_T0 | Has_T1 | Has_3D,
    };
    enum {
        Has_TableSize = 1 << Element_Last_Index,
        Has_TableMask = Has_TableSize - 1
    };
    struct ElementsInfo
    {
        UByte Offsets[Element_Last_Index+1];
    };
    static ElementsInfo Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Has_TableSize];
};
struct EntryHandle
{
    typedef HMatrixConstants::ElementIndex ElementIndex;
    union {
        DataHeader*  pHeader;
        EntryHandle* pNext;
    };
    inline void*     GetUserDataPtr();
    inline Matrix3F* GetMatrix3DPtr();
    inline Cxform*   GetCxformPtr();
    inline Matrix2F* GetTextureMatrixPtr(ElementIndex e);
};
class DataHeader : public HMatrixConstants
{
public:
    EntryHandle* pHandle;
    UInt32       RefCount;
    SInt16       DataPageOffset;
    UByte        UnitSize;
    UByte        Format;
    UByte*       GetDataStart()
    { return ((UByte*)this + Pool_DataUnitSize); }
    void*       GetData(ElementIndex index)
    { return (GetDataStart() + GetElementInfo().Offsets[index] * Pool_DataUnitSize); }
    void*       GetUserDataPtr()    { return GetData(Element_UserData); }
    Matrix3F*   GetMatrix3DPtr()    { return (Matrix3F*)GetData(Element_Matrix); }
    Cxform*     GetCxformPtr()      { return (Cxform*)GetData(Element_Cxform); }
    Matrix2F*   GetTextureMatrixPtr(ElementIndex e) { return (Matrix2F*)GetData(e); }
    const ElementsInfo& GetElementInfo() const
    { return Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Format & Has_TableMask]; }
};
inline void*     EntryHandle::GetUserDataPtr()      { return pHeader->GetUserDataPtr(); }
inline Matrix3F* EntryHandle::GetMatrix3DPtr()      { return pHeader->GetMatrix3DPtr(); }
inline Cxform*   EntryHandle::GetCxformPtr()        { return pHeader->GetCxformPtr(); }
inline Matrix2F* EntryHandle::GetTextureMatrixPtr(ElementIndex e)
{ return pHeader->GetTextureMatrixPtr(e); }
class HMatrix : public HMatrixConstants
{
    friend class  MatrixPool;
    static EntryHandle NullHandle;
};
class MatrixPool : public RefCountBase<MatrixPool, StatRender_MatrixPool_Mem>,
                   public HMatrixConstants
{
private:
    EntryHandle* createMatrixHelper(const Matrix3F& m, const Cxform& cx,
                                    unsigned formatBits);
    EntryHandle* allocMatrixData(unsigned formatBits);
};
}}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
EntryHandle* MatrixPool::createMatrixHelper(const Matrix3F& m, const Cxform& cx,
                                            unsigned formatBits)
{
    EntryHandle* h = allocMatrixData(formatBits);
    if (h)
    {
        *h->GetMatrix3DPtr() = m;
        if (formatBits & Has_Cxform)
            *h->GetCxformPtr() = cx;
        if (formatBits & Has_T0)
            h->GetTextureMatrixPtr(Element_T0)->SetIdentity();
        if (formatBits & Has_T1)
            h->GetTextureMatrixPtr(Element_T1)->SetIdentity();
        if (formatBits & Has_UserData)
            memset(h->GetUserDataPtr(), 0, Pool_UserDataSize);
    }
    else
    {
        h = &HMatrix::NullHandle;
    }
    return h;
}
}}}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_createMatrixHelper_Matrix3x4

// @f4 0x1423404e0  Scaleform/render/Render_MatrixPool.cpp:546
namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_ensureAllocSpace {
namespace Scaleform {
namespace Render {
namespace MatrixPoolImpl {

struct DataPage
{
    DataPage* pPrev;            // 0x00
    DataPage* pNext;            // 0x08
    char pad10[8];
    uint16_t FreeSpace;         // 0x18
};

struct DataPageList
{
    DataPage* GetFirst() const { return Root.pNext; }
    DataPage* GetLast() const { return Root.pPrev; }
    bool IsEmpty() const { return Root.pNext == (DataPage*)&Root; }

    struct { DataPage* pPrev; DataPage* pNext; } Root;
};

class MatrixPool
{
public:
    enum SqueezeType { Squeeze_Dummy };

    bool ensureAllocSpace(unsigned __int64 size);

private:
    bool allocDataPage();
    bool squeezeMemoryRange(DataPage* apFrom, DataPage* apTo, SqueezeType aeType);

    char pad00[0x18];
    unsigned __int64 AllocatedSpace;        // 0x18
    unsigned __int64 DataPageCount;         // 0x20
    unsigned __int64 FreedSpace;            // 0x28
    char pad30[0x30];
    DataPageList DataPages;                 // 0x60
    DataPage* pAllocPage;                   // 0x70
    DataPage* pSqueezePage;                 // 0x78
    DataPage* pLastFreedPage;               // 0x80
};

// src: PC_PDB_2019 0x1423404e0
bool MatrixPool::ensureAllocSpace(unsigned __int64 size)
{
    DataPage* pLast = DataPages.GetLast();
    if (pAllocPage != pLast && !DataPages.IsEmpty()) {
        pAllocPage = pLast;
        if (pAllocPage->FreeSpace >= size)
            return true;
    }
    if (FreedSpace >= AllocatedSpace * 3 / 32) {
        if (!pSqueezePage || !squeezeMemoryRange(pSqueezePage, DataPages.GetFirst()->pPrev, Squeeze_Dummy))
            squeezeMemoryRange(DataPages.GetFirst(), DataPages.GetFirst()->pPrev, Squeeze_Dummy);
    }
    if (pAllocPage && pAllocPage->FreeSpace >= size)
        return true;
    return allocDataPage();
}

}
}
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_ensureAllocSpace

// @f4 0x142340590  Scaleform/render/Render_MatrixPool.cpp:535
namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_freeDataPage {
class MemoryHeap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_Render_MatrixPoolImpl_MatrixPool_freeDataPage(uint64_t self, uint64_t page)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(page);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(page + 0x8);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(page + 0x8);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(page);
    *reinterpret_cast<uint64_t*>(value4) = value5;
    *reinterpret_cast<uint64_t*>(page) = 0xffffffffffffffffULL;
    *reinterpret_cast<uint64_t*>(page + 0x8) = 0xffffffffffffffffULL;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(self + 0x80);
    *reinterpret_cast<uint64_t*>(self + 0x18) = (*reinterpret_cast<const uint64_t*>(self + 0x18) + 0xfffffffffffff020ULL);
    *reinterpret_cast<uint64_t*>(self + 0x20) = (*reinterpret_cast<const uint64_t*>(self + 0x20) - 1);
    if (!(value9 == 0)) {
        const uint64_t value12 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value13 = *reinterpret_cast<const uint64_t*>(value12);
        const uint64_t callResult1 = reinterpret_cast<MemoryHeap*>(value12)->Invoke(value9, value4);
        *reinterpret_cast<uint64_t*>(self + 0x80) = page;
        return callResult1;
    }
    *reinterpret_cast<uint64_t*>(self + 0x80) = page;
    return value5;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_freeDataPage

// @f4 0x142340660  Scaleform/render/Render_MatrixPool.cpp:605
namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_reallocMatrixData {
// src: PC_PDB_2019 0x142340660 (function name)
// src: PDB 1.10.155 (class, member, method, enum and parameter names, layouts)
namespace Scaleform
{
namespace Render
{

template<typename T> class Matrix2x4Data;
template<typename T> class Matrix3x4Data;

// the float matrices keep their rows 16-byte aligned, as the library declares them
template<> class Matrix2x4Data<float>
{
public:
    __declspec(align(16)) float M[2][4];
};

template<> class Matrix3x4Data<float>
{
public:
    __declspec(align(16)) float M[3][4];
};

// src: PDB 1.10.155 (base, SetMatrix, assignment, Identity)
template<typename T> class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    void SetMatrix(const Matrix2x4& other)
    {
        this->M[0][0] = other.M[0][0];
        this->M[0][1] = other.M[0][1];
        this->M[0][2] = other.M[0][2];
        this->M[0][3] = other.M[0][3];
        this->M[1][0] = other.M[1][0];
        this->M[1][1] = other.M[1][1];
        this->M[1][2] = other.M[1][2];
        this->M[1][3] = other.M[1][3];
    }

    const Matrix2x4& operator=(const Matrix2x4& other)
    {
        SetMatrix(other);
        return *this;
    }
};

// src: PDB 1.10.155 (base, the constructor from a 2D matrix, Set, assignment)
template<typename T> class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    // a 2D matrix as a 3D one: its two rows, then the unit z row
    Matrix3x4(const Matrix2x4<T>& other)
    {
        this->M[0][0] = other.M[0][0];
        this->M[0][1] = other.M[0][1];
        this->M[0][2] = other.M[0][2];
        this->M[0][3] = other.M[0][3];

        this->M[1][0] = other.M[1][0];
        this->M[1][1] = other.M[1][1];
        this->M[1][2] = other.M[1][2];
        this->M[1][3] = other.M[1][3];

        this->M[2][0] = 0;
        this->M[2][1] = 0;
        this->M[2][2] = 1.0f;
        this->M[2][3] = 0;
    }

    void Set(const T* values, int count) { memcpy(this->M, values, count * sizeof(T)); }
    void Set(const Matrix3x4& other) { Set(&other.M[0][0], 12); }

    const Matrix3x4& operator=(const Matrix3x4& other)
    {
        Set(other);
        return *this;
    }
};

// src: PDB 1.10.155 (members, Identity); rows 16-byte aligned, as the library declares them
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};

// Cxform::Identity (src: PDB 1.10.155), a static member the shared map does not name
extern Cxform Scaleform_Render_Cxform_Identity;
// Matrix2x4<float>::Identity (src: PDB 1.10.155), a static member the shared map does not name
extern Matrix2x4<float> Scaleform_Render_Matrix2x4_float_Identity;

namespace MatrixPoolImpl
{

struct EntryHandle;
class DataHeader;

// the pool's data unit and the user data's size, in bytes
enum
{
    DataUnitBytes = 16,
    UserDataBytes = 64
};

// src: PDB 1.10.155 (ElementIndex, FormatBits, ElementsInfo, GetFormatDataSize)
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform = 0,
        Element_T0 = 1,
        Element_T1 = 2,
        Element_UserData = 3,
        Element_Matrix = 4,
        Element_Last_Index = 4
    };

    // one bit per element; a 2D matrix has no bit
    enum FormatBits
    {
        Has_Cxform = 1,
        Has_T0 = 2,
        Has_T1 = 4,
        Has_UserData = 8,
        Has_3D = 0x10
    };

    // the element offsets, in data units, of one format; the last is the matrix's
    struct ElementsInfo
    {
        unsigned char Offsets[Element_Last_Index + 1];
    };

    static unsigned GetFormatDataSize(unsigned formatBits);
};

// HMatrixConstants::MatrixElementSizeTable (src: PDB 1.10.155), indexed by the low four format bits; the shared map
// does not name it
extern HMatrixConstants::ElementsInfo Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[16];

// the data's size: the units before the matrix, then two rows for a 2D matrix or three for a 3D one
inline unsigned HMatrixConstants::GetFormatDataSize(unsigned formatBits)
{
    unsigned frontUnits = Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[formatBits & 15].Offsets[Element_Last_Index];
    return (frontUnits + ((formatBits & Has_3D) ? 3 : 2)) * DataUnitBytes;
}

// src: PDB 1.10.155 (member)
struct EntryHandle
{
    DataHeader* pHeader;
};

// HMatrix::NullHandle (src: PDB 1.10.155), a static member the shared map does not name
extern EntryHandle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle_address;

// src: PDB 1.10.155 (members); a private stand-in
struct DataPage
{
    uint8_t unknown000[0x1a];
    unsigned short FreeMiddle;
};

// src: PDB 1.10.155 (base, members, the data accessors, GetElementInfo, GetDataPage)
class DataHeader : public HMatrixConstants
{
public:
    EntryHandle* pHandle;
    unsigned long RefCount;
    short DataPageOffset;
    unsigned char UnitSize;
    unsigned char Format;

    // the elements follow the header's own unit
    unsigned char* GetDataStart() { return (unsigned char*)this + DataUnitBytes; }
    void* GetData(ElementIndex index) { return GetDataStart() + GetElementInfo().Offsets[index] * DataUnitBytes; }

    void* GetUserDataPtr() { return GetData(Element_UserData); }
    Matrix2x4<float>* GetMatrixPtr() { return (Matrix2x4<float>*)GetData(Element_Matrix); }
    Matrix3x4<float>* GetMatrix3DPtr() { return (Matrix3x4<float>*)GetData(Element_Matrix); }
    Cxform* GetCxformPtr() { return (Cxform*)GetData(Element_Cxform); }
    Matrix2x4<float>* GetTextureMatrixPtr(ElementIndex index) { return (Matrix2x4<float>*)GetData(index); }

    const ElementsInfo& GetElementInfo() const { return Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Format & 15]; }

    // the page sits at a signed byte offset from its header
    DataPage* GetDataPage() { return (DataPage*)((unsigned char*)this + DataPageOffset); }
};

// src: PDB 1.10.155 (members, allocData, reallocMatrixData); a private stand-in
class MatrixPool : public HMatrixConstants
{
private:
    uint8_t unknown000[0x28];
    size_t FreedSpace;

    DataHeader* allocData(size_t size, EntryHandle* handle);
    bool reallocMatrixData(EntryHandle* handle, unsigned formatBits);
};

// Moves the handle's matrix data to a block of the new format: the elements both formats have are copied, a 2D
// matrix becomes 3D with the unit z row, elements only the new format has start as identities (user data as zeros),
// and the old block is marked free.
bool MatrixPool::reallocMatrixData(EntryHandle* handle, unsigned formatBits)
{
    size_t dataSize = GetFormatDataSize(formatBits);
    DataHeader* newHeader = allocData(dataSize, handle);
    if (!newHeader)
        return false;

    // the old header is read only now, as allocating can move the data
    DataHeader* oldHeader = handle->pHeader;
    newHeader->Format = (unsigned char)formatBits;
    newHeader->RefCount = oldHeader->RefCount;

    unsigned char previousFormat = oldHeader->Format;
    if (formatBits & Has_3D)
    {
        if (oldHeader->Format & Has_3D)
        {
            const Matrix3x4<float>* oldMatrix = oldHeader->GetMatrix3DPtr();
            *newHeader->GetMatrix3DPtr() = *oldMatrix;
        }
        else
        {
            const Matrix2x4<float>* oldMatrix = oldHeader->GetMatrixPtr();
            *newHeader->GetMatrix3DPtr() = *oldMatrix;
        }
    }
    else
    {
        const Matrix2x4<float>* oldMatrix = oldHeader->GetMatrixPtr();
        *newHeader->GetMatrixPtr() = *oldMatrix;
    }

    if (formatBits & Has_Cxform)
    {
        const Cxform* oldCxform = (previousFormat & Has_Cxform) ? oldHeader->GetCxformPtr() : &Scaleform_Render_Cxform_Identity;
        *newHeader->GetCxformPtr() = *oldCxform;
    }
    if (formatBits & Has_T0)
    {
        const Matrix2x4<float>* oldTexture =
            (previousFormat & Has_T0) ? oldHeader->GetTextureMatrixPtr(Element_T0) : &Scaleform_Render_Matrix2x4_float_Identity;
        *newHeader->GetTextureMatrixPtr(Element_T0) = *oldTexture;
    }
    if (formatBits & Has_T1)
    {
        const Matrix2x4<float>* oldTexture =
            (previousFormat & Has_T1) ? oldHeader->GetTextureMatrixPtr(Element_T1) : &Scaleform_Render_Matrix2x4_float_Identity;
        *newHeader->GetTextureMatrixPtr(Element_T1) = *oldTexture;
    }
    if (formatBits & Has_UserData)
    {
        void* userData = newHeader->GetUserDataPtr();
        if (previousFormat & Has_UserData)
            memcpy(userData, oldHeader->GetUserDataPtr(), UserDataBytes);
        else
            memset(userData, 0, UserDataBytes);
    }

    // the old block is free from now on (the null handle's shared block never is)
    if (oldHeader->pHandle != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle_address)
    {
        unsigned short freedBytes = (unsigned short)(oldHeader->UnitSize * DataUnitBytes);

        oldHeader->pHandle = 0;
        oldHeader->RefCount = 0;
        unsigned short& pageFreeMiddle = oldHeader->GetDataPage()->FreeMiddle;
        pageFreeMiddle = pageFreeMiddle + freedBytes;
        FreedSpace += freedBytes;
    }

    handle->pHeader = newHeader;
    return true;
}

} // namespace MatrixPoolImpl
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_reallocMatrixData

// @f4 0x142340b60  Scaleform/render/Render_MatrixPool.cpp:685
namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_squeezeMemoryRange {
// src: PC_PDB_2019 0x142340b60
// Scaleform::Render::MatrixPoolImpl::MatrixPool::squeezeMemoryRange,
// from Scaleform/Render/Render_MatrixPool.cpp.

namespace Scaleform {

// The game links its own memmove; declare it unadorned so the call is direct.
namespace MemoryOps {
extern "C" void* __cdecl memmove(void* dest, const void* source, size_t count);
}

typedef size_t UPInt;
typedef ptrdiff_t SPInt;
typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef short SInt16;
typedef unsigned int UInt32;

// The global heap's virtual Free is at vtable slot 12; its pointer is the
// process-wide Memory::pGlobalHeap.
class MemoryHeap
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Free(void* p);
    virtual ~MemoryHeap();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Ref-counted base: vfptr, reference count and padding.
template<class C, int Stat>
class RefCountBase
{
protected:
    volatile int RefCount;

public:
    virtual ~RefCountBase();
};

namespace Render {
namespace MatrixPoolImpl {

enum {
    Pool_DataUnitSize  = 16,
    Pool_DataUnitAlign = 16,
    Pool_DataUnitMask  = Pool_DataUnitAlign - 1,

    Pool_DataPageSize  = 4096,
    Pool_DataPageAlign = Pool_DataUnitAlign
};

// Base for classes that expose the matrix element layout constants.
class HMatrixConstants
{
};

template<class T>
struct ListNode
{
    T* pPrev;
    T* pNext;

    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = (T*)~(UPInt)0;
        pNext = (T*)~(UPInt)0;
    }
};

template<class T, class B = T>
class List
{
public:
    List()
    {
        Root.pNext = Root.pPrev = (T*)&Root;
    }

    bool IsNull(const T* p) const
    {
        return p == (const T*)(const B*)&Root;
    }

private:
    ListNode<B> Root;
};

class MatrixPool;
class DataHeader;

struct EntryHandle
{
    DataHeader* pHeader;
};

class DataHeader
{
public:
    EntryHandle* pHandle;
    UInt32       RefCount;
    SInt16       DataPageOffset;
    UByte        UnitSize;
    UByte        Format;

    DataHeader* GetNextHeader(unsigned unitSize)
    {
        return (DataHeader*)((UByte*)this + Pool_DataUnitSize * unitSize);
    }
};

struct DataPage : ListNode<DataPage>
{
    MatrixPool* pPool;
    UInt16      FreeTail;
    UInt16      FreeMiddle;

    static UPInt GetDataSize()
    {
        return Pool_DataPageSize - sizeof(DataPage);
    }

    UByte* GetData()
    {
        return (UByte*)(this + 1);
    }

    DataHeader* GetFirstHeader()
    {
        return (DataHeader*)GetData();
    }

    DataHeader* GetHeaderTailEnd()
    {
        return (DataHeader*)(GetData() + GetDataSize() - FreeTail);
    }

    DataHeader* GetHeaderBufferEnd()
    {
        return (DataHeader*)(GetData() + GetDataSize());
    }

    void CopyData(DataHeader* dest, DataHeader* source)
    {
        if (dest != source)
        {
            MemoryOps::memmove(dest, source, source->UnitSize * Pool_DataUnitSize);
            dest->DataPageOffset = (SInt16)((UByte*)this - (UByte*)dest);
            dest->pHandle->pHeader = dest;
        }
    }
};

struct HandlePageBase;
struct HandlePage;

class EntryHandleTable
{
    MemoryHeap* pHeap;
    MatrixPool* pPool;
    List<HandlePage, HandlePageBase> FullPages;
    List<HandlePage, HandlePageBase> PartiallyFreePages;
};

class MatrixPool : public RefCountBase<MatrixPool, 73>, public HMatrixConstants
{
public:
    enum SqueezeType
    {
        Squeeze_Incremental,
        Squeeze_Full,
        Squeeze_Force
    };

private:
    bool squeezeMemoryRange(DataPage* squeezeStart, DataPage* squeezeEnd,
                            SqueezeType type);

    void freeDataPage(DataPage* page)
    {
        page->RemoveNode();
        AllocatedSpace -= DataPage::GetDataSize();
        DataPageCount--;
        if (pLastFreedPage)
            Scaleform_Memory_pGlobalHeap->Free(pLastFreedPage);
        pLastFreedPage = page;
    }

    MemoryHeap*              pHeap;
    UPInt                    AllocatedSpace;
    UPInt                    DataPageCount;
    UPInt                    FreedSpace;
    EntryHandleTable         HandleTable;
    List<DataPage, DataPage> DataPages;
    DataPage*                pAllocPage;
    DataPage*                pSqueezePage;
    DataPage*                pLastFreedPage;
};

bool MatrixPool::squeezeMemoryRange(DataPage* squeezeStart, DataPage* squeezeEnd,
                                    MatrixPool::SqueezeType type)
{
    bool freedData = false;

    enum {
        // 5% squeeze
        SquezePageThreshold        = (Pool_DataPageSize - sizeof(DataPage)) / 20,
        FreeTailTerminateThreshold = (Pool_DataPageSize - sizeof(DataPage)) / 4
    };

    // These will be re-assigned later on.
    pAllocPage   = 0;
    pSqueezePage = 0;

    // Destination is initialized on-demand in the loop.
    DataPage*   sourcePage = squeezeStart;
    DataPage*   destPage = 0;
    DataHeader *destHeader = 0, *destBufferEnd = 0;

    while(sourcePage != squeezeEnd)
    {
        // Only include pages that needs squeezing.
        if ((sourcePage->FreeMiddle + sourcePage->FreeTail) <= SquezePageThreshold)
        {
            sourcePage = sourcePage->pNext;
            continue;
        }

        // Copy to destination page, advancing the later as needed.
        // We stop processing page once we hit sourceEnd.
        DataHeader* sourceHeader = sourcePage->GetFirstHeader();
        DataHeader* sourceEnd    = sourcePage->GetHeaderTailEnd();
        UInt16      middleFreed = sourcePage->FreeMiddle;

        if (!destPage)
        {
            destPage = sourcePage;
            destHeader = destPage->GetFirstHeader();
            destBufferEnd = destPage->GetHeaderBufferEnd();

            if (sourcePage->FreeMiddle == 0)
            {
                sourceHeader = sourceEnd;
                destHeader = sourceEnd;
            }
        }

        // Store advanceUnitSize since it can be overwritten by data move.
        unsigned advanceUnitSize = 0;
        for(; sourceHeader != sourceEnd;
              sourceHeader = sourceHeader->GetNextHeader(advanceUnitSize))
        {
            advanceUnitSize = sourceHeader->UnitSize;
            if (!sourceHeader->RefCount) // Skip empty space.
                continue;

            // Ensure that there should be enough space in destination.
            // If destPage isn't initialized, then it will begin at the same page.
            if ((destHeader->GetNextHeader(advanceUnitSize)) > destBufferEnd)
            {
                // This destination page is done; record FreeTail.
                destPage->FreeTail = (UInt16)((UByte*)destBufferEnd - (UByte*)destHeader);

                // Since source would've skipped any non-eligible pages in
                // between and freed empty ones, move directly to source.
                destPage = sourcePage;
                destHeader = destPage->GetFirstHeader();
                destBufferEnd = destPage->GetHeaderBufferEnd();
            }

            // Copy to destination & advance pointers.
            destPage->CopyData(destHeader, sourceHeader);
            destHeader = destHeader->GetNextHeader(advanceUnitSize);
        }

        // Squeeze of a source page eliminates its middle space.
        FreedSpace -= sourcePage->FreeMiddle;
        sourcePage->FreeMiddle = 0;

        // We are done with source page; it may be empty or not.
        if ((destPage != sourcePage) ||
            (destHeader == destPage->GetFirstHeader()))
        {
            if (destPage == sourcePage)
                destPage = 0;
            // Page is fully empty as all data fit into earlier page.
            DataPage *oldPage = sourcePage;
            sourcePage = sourcePage->pNext;
            freeDataPage(oldPage);

            freedData = true;
            // If page freed, ok to terminate.
            if (type == Squeeze_Incremental)
                break;
            continue;
        }

        SPInt freeSpaceInPage = (UByte*)destBufferEnd - (UByte*)destHeader;
        if (middleFreed && (freeSpaceInPage >= FreeTailTerminateThreshold))
        {
            freedData = true;
            if (type == Squeeze_Incremental)
                break;
        }

        sourcePage = sourcePage->pNext;
    }

    // If we were writing into destination page, update it now that we are done.
    if (destPage)
    {
        SPInt freeSpaceInPage = (UByte*)destBufferEnd - (UByte*)destHeader;
        destPage->FreeTail = (UInt16)freeSpaceInPage;

        // This can now be an allocation page.
        pAllocPage   = destPage;
        pSqueezePage = destPage;
    }
    else
    {
        pAllocPage = 0;
        if (!DataPages.IsNull(sourcePage))
            pSqueezePage = sourcePage;
    }

    return freedData;
}

}} // MatrixPoolImpl
}  // Render
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_MatrixPool_squeezeMemoryRange

// @f4 0x142b24b50  Scaleform/render/Render_Matrix3x4.h:137
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Render_MatrixPool {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_Render_MatrixPool()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Render_MatrixPool

// @f4 0x142b24b90  Scaleform/render/Render_MatrixPool.cpp:310
namespace ns_init_Scaleform_Render_MatrixPoolImpl_HMatrix_DefaultMatrixData {
struct Object;

struct Object
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
    float m10; // +0x10
    float m14; // +0x14
    float m18; // +0x18
    float m1c; // +0x1c
};

extern float Scaleform_Render_Matrix2x4_float_Identity;
extern float Scaleform_Render_Matrix2x4_float_Identity_M_0_1;
extern float Scaleform_Render_Matrix2x4_float_Identity_M_0_2;
extern float Scaleform_Render_Matrix2x4_float_Identity_M_0_3;
extern float Scaleform_Render_Matrix2x4_float_Identity_M_1_0;
extern float Scaleform_Render_Matrix2x4_float_Identity_M_1_1;
extern float Scaleform_Render_Matrix2x4_float_Identity_M_1_2;
extern float Scaleform_Render_Matrix2x4_float_Identity_M_1_3;
extern unsigned char Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_4;
extern unsigned char Scaleform_Render_MatrixPoolImpl_HMatrix_DefaultMatrixData_DataBytes_16[];

void* init_Scaleform_Render_MatrixPoolImpl_HMatrix_DefaultMatrixData()
{
    Object* sub;
    auto t1 = Scaleform_Render_MatrixPoolImpl_HMatrix_DefaultMatrixData_DataBytes_16;
    sub = (Object*)(t1 + ((__int64)(Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_4 << 4)));
    sub->m0 = Scaleform_Render_Matrix2x4_float_Identity;
    sub->m4 = Scaleform_Render_Matrix2x4_float_Identity_M_0_1;
    sub->m8 = Scaleform_Render_Matrix2x4_float_Identity_M_0_2;
    sub->mc = Scaleform_Render_Matrix2x4_float_Identity_M_0_3;
    sub->m10 = Scaleform_Render_Matrix2x4_float_Identity_M_1_0;
    sub->m14 = Scaleform_Render_Matrix2x4_float_Identity_M_1_1;
    sub->m18 = Scaleform_Render_Matrix2x4_float_Identity_M_1_2;
    sub->m1c = Scaleform_Render_Matrix2x4_float_Identity_M_1_3;
    return Scaleform_Render_MatrixPoolImpl_HMatrix_DefaultMatrixData_DataBytes_16;
}
}   // namespace ns_init_Scaleform_Render_MatrixPoolImpl_HMatrix_DefaultMatrixData
