// Functions of gamebryo/corelibs/nimain/NiTPointerAllocatorSingleThread in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141bd8310  gamebryo/corelibs/nimain/NiTPointerAllocatorSingleThread.cpp:34
namespace ns_BSPointerAllocatorSingleThread_Allocate {
extern "C" void* sBSPointerAllocatorSingleThreadInstance_pInitialChunkFreeBlock;
extern "C" void* sBSPointerAllocatorSingleThreadInstance_pInitialChunkCurr;
extern "C" void* sBSPointerAllocatorSingleThreadInstance_pInitialChunkEnd;
extern "C" uint32_t sBSPointerAllocatorSingleThreadInstance_TotalFreeBlocks;
extern "C" void* sBSPointerAllocatorSingleThreadInstance_pCurrAlloc;
extern "C" void* sBSPointerAllocatorSingleThreadInstance;
extern "C" void* NiMalloc_uint64(uint32_t size);
extern "C" void BSSmallBlockAllocatorUtil_Pool_AddPageExternal(void* a, void* b);
extern "C" void* BSSmallBlockAllocatorUtil_Pool_AllocateFromPage(void* a, void* b);

extern "C" void* BSPointerAllocatorSingleThread_Allocate()
{
    void* rax = sBSPointerAllocatorSingleThreadInstance_pInitialChunkFreeBlock;
    if (rax != nullptr) {
        sBSPointerAllocatorSingleThreadInstance_pInitialChunkFreeBlock = *static_cast<void**>(rax);
        return rax;
    }
    uint8_t* p = static_cast<uint8_t*>(sBSPointerAllocatorSingleThreadInstance_pInitialChunkCurr);
    uint8_t* next = p + 0x18;
    if (next <= sBSPointerAllocatorSingleThreadInstance_pInitialChunkEnd) {
        sBSPointerAllocatorSingleThreadInstance_pInitialChunkCurr = next;
        return p;
    }
    void* rbx;
    void* rdi = nullptr;
    if (sBSPointerAllocatorSingleThreadInstance_TotalFreeBlocks != 0) {
        rbx = sBSPointerAllocatorSingleThreadInstance_pCurrAlloc;
        if (rbx == nullptr || *reinterpret_cast<uint16_t*>(static_cast<uint8_t*>(rbx) + 0x1a) == 0) {
            rbx = sBSPointerAllocatorSingleThreadInstance;
        }
    } else {
        void* mem = NiMalloc_uint64(0x2000);
        rbx = static_cast<uint8_t*>(mem) + 0x1fe0;
        BSSmallBlockAllocatorUtil_Pool_AddPageExternal(&sBSPointerAllocatorSingleThreadInstance, rbx);
    }
    if (rbx != nullptr) {
        rdi = BSSmallBlockAllocatorUtil_Pool_AllocateFromPage(&sBSPointerAllocatorSingleThreadInstance, rbx);
    }
    return rdi;
}
}   // namespace ns_BSPointerAllocatorSingleThread_Allocate

// @f4 0x141bd8410  gamebryo/corelibs/nimain/NiTPointerAllocatorSingleThread.cpp:40
namespace ns_BSPointerAllocatorSingleThread_SDMShutdown {
// The array of pending entries is stored in a lazily maintained global pointer;
// draining it repeatedly consumes entries until the pointer becomes null.
extern "C" void* sBSPointerAllocatorSingleThreadInstance;
extern "C" void* sBSPointerAllocatorSingleThreadInstance_pInitialChunkStart;

extern "C" void BSSmallBlockAllocatorUtil_Pool_RemovePage(void** entries, void* entry);

void NiFree(void* p);

void BSPointerAllocatorSingleThread_SDMShutdown() {
    while (sBSPointerAllocatorSingleThreadInstance)
        BSSmallBlockAllocatorUtil_Pool_RemovePage(&sBSPointerAllocatorSingleThreadInstance, sBSPointerAllocatorSingleThreadInstance);
    if (sBSPointerAllocatorSingleThreadInstance_pInitialChunkStart)
        NiFree(sBSPointerAllocatorSingleThreadInstance_pInitialChunkStart);
}
}   // namespace ns_BSPointerAllocatorSingleThread_SDMShutdown

// @f4 0x141bd8460  bscore/BSSmallBlockAllocator.h:213
namespace ns_BSSmallBlockAllocatorUtil_ExternalPoolAllocatorBase_ctor {
extern "C" void BSSmallBlockAllocatorUtil_Pool_ctor(void* self);
extern "C" void* NiMalloc_uint64(uint64_t size);

struct Cls {
    uint8_t unk00[0x1c];
    uint32_t f1c;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
};

extern "C" Cls* BSSmallBlockAllocatorUtil_ExternalPoolAllocatorBase_ctor(Cls* self, uint64_t aiInitialChunkSize)
{
    BSSmallBlockAllocatorUtil_Pool_ctor(self);
    self->f1c = 0x18;
    self->f20 = nullptr;
    self->f28 = nullptr;
    self->f30 = nullptr;
    self->f38 = nullptr;
    if (aiInitialChunkSize > 0x18) {
        void* p = NiMalloc_uint64(aiInitialChunkSize);
        self->f20 = p;
        self->f30 = p;
        self->f28 = static_cast<uint8_t*>(p) + aiInitialChunkSize;
    }
    return self;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_ExternalPoolAllocatorBase_ctor

// @f4 0x141bd84c0  bscore/BSSmallBlockAllocator.h:332
namespace ns_BSSmallBlockAllocatorUtil_ExternalPoolAllocatorSingleThread_ctor {
extern "C" void BSSmallBlockAllocatorUtil_Pool_ctor(void* self);
extern "C" void* NiMalloc_uint64(uint64_t size);

struct Cls {
    uint8_t unk00[0x1c];
    uint32_t f1c;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
};

extern "C" Cls* BSSmallBlockAllocatorUtil_ExternalPoolAllocatorSingleThread_ctor(Cls* self, uint64_t aiInitialChunkSize)
{
    BSSmallBlockAllocatorUtil_Pool_ctor(self);
    self->f1c = 0x18;
    self->f20 = nullptr;
    self->f28 = nullptr;
    self->f30 = nullptr;
    self->f38 = nullptr;
    if (aiInitialChunkSize > 0x18) {
        void* p = NiMalloc_uint64(aiInitialChunkSize);
        self->f20 = p;
        self->f30 = p;
        self->f28 = static_cast<uint8_t*>(p) + aiInitialChunkSize;
    }
    return self;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_ExternalPoolAllocatorSingleThread_ctor

// @f4 0x141bd8520  bscore/BSSmallBlockAllocator.h:224
namespace ns_BSSmallBlockAllocatorUtil_ExternalPoolAllocatorBase_dtor {
extern "C" void BSSmallBlockAllocatorUtil_Pool_RemovePage(void* self, void* node);
extern "C" void NiFree_NiMemoryDefines(void* ptr);
extern "C" void BSSmallBlockAllocatorUtil_Pool_dtor(void* self);

struct List {
    void* head;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void BSSmallBlockAllocatorUtil_ExternalPoolAllocatorBase_dtor(List* self)
{
    void* node = self->head;
    if (node != nullptr) {
        do {
            BSSmallBlockAllocatorUtil_Pool_RemovePage(self, node);
            node = self->head;
        } while (node != nullptr);
    }
    if (self->unk20 != nullptr) {
        NiFree_NiMemoryDefines(self->unk20);
    }
    BSSmallBlockAllocatorUtil_Pool_dtor(self);
}
}   // namespace ns_BSSmallBlockAllocatorUtil_ExternalPoolAllocatorBase_dtor

// @f4 0x141bd8560  bscore/BSSmallBlockAllocator.h:334
namespace ns_BSSmallBlockAllocatorUtil_ExternalPoolAllocatorSingleThread_dtor {
extern "C" void BSSmallBlockAllocatorUtil_Pool_RemovePage(void* self, void* node);
extern "C" void NiFree_NiMemoryDefines(void* ptr);
extern "C" void BSSmallBlockAllocatorUtil_Pool_dtor(void* self);

struct List {
    void* head;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void BSSmallBlockAllocatorUtil_ExternalPoolAllocatorSingleThread_dtor(List* self)
{
    void* node = self->head;
    if (node != nullptr) {
        do {
            BSSmallBlockAllocatorUtil_Pool_RemovePage(self, node);
            node = self->head;
        } while (node != nullptr);
    }
    if (self->unk20 != nullptr) {
        NiFree_NiMemoryDefines(self->unk20);
    }
    BSSmallBlockAllocatorUtil_Pool_dtor(self);
}
}   // namespace ns_BSSmallBlockAllocatorUtil_ExternalPoolAllocatorSingleThread_dtor

// @f4 0x141bd8640  bscore/BSSmallBlockAllocator.h:235
namespace ns_BSSmallBlockAllocatorUtil_ExternalPoolAllocatorBase_ClearPages {
extern "C" void BSSmallBlockAllocatorUtil_Pool_RemovePage(void* self, void* node);
extern "C" void NiFree_NiMemoryDefines(void* ptr);

struct List {
    void* head;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void BSSmallBlockAllocatorUtil_ExternalPoolAllocatorBase_ClearPages(List* self)
{
    void* node = self->head;
    if (node != nullptr) {
        do {
            BSSmallBlockAllocatorUtil_Pool_RemovePage(self, node);
            node = self->head;
        } while (node != nullptr);
    }
    void* p = self->unk20;
    if (p != nullptr) {
        NiFree_NiMemoryDefines(p);
    }
}
}   // namespace ns_BSSmallBlockAllocatorUtil_ExternalPoolAllocatorBase_ClearPages

// @f4 0x141bd86b0  bscore/BSSmallBlockAllocator.h:128
namespace ns_BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalAlloc_BSPointerAllocatorPageAllocatorSingleThread {
struct Entry
{
    uint8_t unknown000[0x1a];
    uint16_t unknown01a;
};

struct Object
{
    Entry* unknown000;
    Entry* unknown008;
    uint32_t unknown010;
};

struct Buffer
{
    uint8_t unknown000[0x1fe0];
    Entry unknown1fe0;
};

Buffer* NiMalloc_uint64(uint32_t size);
void* BSSmallBlockAllocatorUtil_Pool_AddPageExternal(void* object, void* buffer);
int BSSmallBlockAllocatorUtil_Pool_AllocateFromPage(void* object, void* target);

int BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalAlloc_BSPointerAllocatorPageAllocatorSingleThread(Object* object, Object* arPool)
{
    Entry* target;
    if (arPool->unknown010 != 0)
    {
        target = arPool->unknown008;
        if (target == nullptr || target->unknown01a == 0)
            target = arPool->unknown000;
    }
    else
    {
        Buffer* buffer = NiMalloc_uint64(0x2000);
        target = &buffer->unknown1fe0;
        BSSmallBlockAllocatorUtil_Pool_AddPageExternal(arPool, target);
    }
    if (target)
        return BSSmallBlockAllocatorUtil_Pool_AllocateFromPage(arPool, target);
    return 0;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalAlloc_BSPointerAllocatorPageAllocatorSingleThread

// @f4 0x141bd8720  bscore/BSSmallBlockAllocator.h:165
namespace ns_BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalDealloc_BSPointerAllocatorPageAllocatorSingleThread {
namespace BSSmallBlockAllocatorUtil
{
struct BlockPage;

struct Pool
{
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    unsigned int TotalFreeBlocks;
    unsigned int TotalAllocatedBlocks;
    unsigned int TotalBytes;
    unsigned int ElementSize;
};
}

namespace BSSmallBlockAllocatorUtil
{
struct BlockPage
{
    BlockPage* pNext;
    BlockPage* pPrev;
};
}

extern "C" char* BSSmallBlockAllocatorUtil_BlockPage_QBlockStartAddressExternal(BSSmallBlockAllocatorUtil::BlockPage* apPage);
extern "C" bool BSSmallBlockAllocatorUtil_Pool_DeallocateToPage(BSSmallBlockAllocatorUtil::Pool* apPool, BSSmallBlockAllocatorUtil::BlockPage* apPage, void* apPtr);
extern "C" void BSSmallBlockAllocatorUtil_Pool_RemovePage(BSSmallBlockAllocatorUtil::Pool* apPool, BSSmallBlockAllocatorUtil::BlockPage* apPage);
extern "C" void NiFree_NiMemoryDefines(void* apPtr);

namespace BSSmallBlockAllocatorUtil
{
namespace
{
struct BSPointerAllocatorPageAllocatorSingleThread
{
};
}

template <class T>
struct ExternalAllocHelper
{
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

// src: PC_PDB_2019 0x141bd8720
bool ExternalAllocHelper<BSPointerAllocatorPageAllocatorSingleThread>::ExternalDealloc(void* apPtr, Pool& arPool)
{
    BlockPage* pFirst = arPool.pPageList;
    bool result = false;
    if (pFirst != 0)
    {
        BlockPage* pPage = pFirst;
        do
        {
            char* pStart = BSSmallBlockAllocatorUtil_BlockPage_QBlockStartAddressExternal(pPage);
            if (apPtr >= pStart && apPtr < pStart + 0x2000)
            {
                if (BSSmallBlockAllocatorUtil_Pool_DeallocateToPage(&arPool, pPage, apPtr))
                {
                    BSSmallBlockAllocatorUtil_Pool_RemovePage(&arPool, pPage);
                    NiFree_NiMemoryDefines(BSSmallBlockAllocatorUtil_BlockPage_QBlockStartAddressExternal(pPage));
                }
                result = true;
                break;
            }
            pPage = pPage->pPrev;
        } while (pPage != pFirst);
    }
    return result;
}
}
}   // namespace ns_BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalDealloc_BSPointerAllocatorPageAllocatorSingleThread

// @f4 0x142af0240  gamebryo/corelibs/nimain/NiTPointerAllocatorSingleThread.cpp:31
namespace ns_init_sBSPointerAllocatorSingleThreadInstance {
// src: a compiler-generated static initializer in src/f4staging/f4blk_o2.cpp
extern "C" {
    extern char sBSPointerAllocatorSingleThreadInstance[32];
    extern int  sBSPointerAllocatorSingleThreadInstance_ElementSize;
    extern __m128i sBSPointerAllocatorSingleThreadInstance_pInitialChunkStart;
    extern __m128i sBSPointerAllocatorSingleThreadInstance_pInitialChunkCurr;
    void* BSSmallBlockAllocatorUtil_Pool_ctor(void* p);
    void  atexit_atonexit(void* p);
    void  atexit_sBSPointerAllocatorSingleThreadInstance();
}
void init_sBSPointerAllocatorSingleThreadInstance()
{
    BSSmallBlockAllocatorUtil_Pool_ctor(sBSPointerAllocatorSingleThreadInstance);
    sBSPointerAllocatorSingleThreadInstance_ElementSize = 0x18;
    sBSPointerAllocatorSingleThreadInstance_pInitialChunkStart = _mm_setzero_si128();
    sBSPointerAllocatorSingleThreadInstance_pInitialChunkCurr = _mm_set_epi64x(0, 0);
    atexit_atonexit((void*)&atexit_sBSPointerAllocatorSingleThreadInstance);
}
}   // namespace ns_init_sBSPointerAllocatorSingleThreadInstance

// @f4 0x142bfe120
extern "C" void* sBSPointerAllocatorSingleThreadInstance;
extern "C" void* sBSPointerAllocatorSingleThreadInstance_pInitialChunkStart;
extern "C" void BSSmallBlockAllocatorUtil_Pool_RemovePage(void* a, void* b);
extern "C" void NiFree_NiMemoryDefines(void* p);
extern "C" void BSSmallBlockAllocatorUtil_Pool_dtor(void* p);

extern "C" void atexit_sBSPointerAllocatorSingleThreadInstance()
{
    void* node = sBSPointerAllocatorSingleThreadInstance;
    if (node != nullptr) {
        do {
            BSSmallBlockAllocatorUtil_Pool_RemovePage(&sBSPointerAllocatorSingleThreadInstance, node);
            node = sBSPointerAllocatorSingleThreadInstance;
        } while (node != nullptr);
    }
    if (sBSPointerAllocatorSingleThreadInstance_pInitialChunkStart != nullptr) {
        NiFree_NiMemoryDefines(sBSPointerAllocatorSingleThreadInstance_pInitialChunkStart);
    }
    BSSmallBlockAllocatorUtil_Pool_dtor(&sBSPointerAllocatorSingleThreadInstance);
}
