// Functions of bsresource/BSResourceReadBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <windows.h>
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x141b8ee70  bsresource/BSResourceReadBuffer.cpp:153
namespace ns_BSResource_ReadBuffer_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BufferDesc_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BufferDesc;
void* BufferDesc_ctor(void*);

void BSResource_ReadBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BufferDesc == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BufferDesc = BufferDesc_ctor(BSTSingletonSDMOpStaticBuffer_BufferDesc_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSResource_ReadBuffer_InitSDM

// @f4 0x141b8eea0  bsresource/BSResourceReadBuffer.cpp:157
namespace ns_BSResource_ReadBuffer_KillSDM {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BufferDesc;

extern "C" void BSResource_ReadBuffer_KillSDM()
{
    void* p = BSTSingletonSDMBase_pinstanceS_BufferDesc;
    if (p != nullptr) {
        void* block = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 8);
        if (block != nullptr) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
        }
        BSTSingletonSDMBase_pinstanceS_BufferDesc = nullptr;
    }
}
}   // namespace ns_BSResource_ReadBuffer_KillSDM

// @f4 0x141b8ef10  bsresource/BSResourceReadBuffer.cpp:166
namespace ns_BSResource_ReadBuffer_AllocateAlign {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

namespace
{
    // src: reasoned names for the allocation header and its link and size.
    struct ReadBufferAllocation
    {
        ReadBufferAllocation* previous;
        size_t size;
    };

    // src: PC_PDB_2019 0x141b8f0b0 for BufferDesc, reasoned names for its fields.
    struct BufferDesc
    {
        void* backingAllocation;
        unsigned char* buffer;
        unsigned char* next;
        unsigned char* end;
        ReadBufferAllocation* lastAllocation;
        BSSpinLock lock;
    };
}

extern BufferDesc* BSTSingletonSDMBase_pinstanceS_BufferDesc;

namespace BSResource
{
namespace ReadBuffer
{
    // src: PC_PDB_2019 0x141b8ef10
    void* AllocateAlign(unsigned __int64 aSize, unsigned __int64 aAlignment)
    {
        BufferDesc* desc = BSTSingletonSDMBase_pinstanceS_BufferDesc;
        void* allocation = 0;

        do {
            if (desc->lock.owningThread != GetCurrentThreadId()) {
                const unsigned long threadId = GetCurrentThreadId();
                if (desc->lock.owningThread == threadId) {
                    _InterlockedIncrement(&desc->lock.lockCount); // Q14: BSSpinLock.h:31
                } else {
                    const bool acquired =
                        _InterlockedCompareExchange(&desc->lock.lockCount, 1, 0) == 0; // Q14: BSSpinLock.h:31
                    if (!acquired)
                        break;
                    desc->lock.owningThread = threadId;
                    _mm_mfence();
                }
            }

            unsigned int alignment = 16;
            if (static_cast<unsigned int>(aAlignment) < alignment)
                alignment = static_cast<unsigned int>(aAlignment);

            if (desc->buffer != allocation) {
                ReadBufferAllocation* header = reinterpret_cast<ReadBufferAllocation*>(desc->next);
                unsigned char* data = reinterpret_cast<unsigned char*>(header + 1);

                if (alignment) {
                    const unsigned int misalignment = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(data)) & (alignment - 1);
                    if (misalignment) {
                        data += alignment - misalignment;
                        header = reinterpret_cast<ReadBufferAllocation*>(data) - 1;
                    }
                }

                const unsigned int size = static_cast<unsigned int>(aSize);
                unsigned char* next = data + size;
                if (next < desc->end) {
                    header->size = size;
                    ReadBufferAllocation* previous = desc->lastAllocation;
                    allocation = data;
                    header->previous = previous;
                    desc->lastAllocation = header;
                    desc->next = next;
                }
            }

        } while (false);

        return allocation;
    }
}
}
}   // namespace ns_BSResource_ReadBuffer_AllocateAlign

// @f4 0x141b8efe0  bsresource/BSResourceReadBuffer.cpp:180
void BSResource_ReadBuffer_AllocateAlign(void*, int);

void BSResource_ReadBuffer_Allocate(void* apArg1)
{
    BSResource_ReadBuffer_AllocateAlign(apArg1, 0x10);
}

// @f4 0x141b8eff0  bsresource/BSResourceReadBuffer.cpp:190
namespace ns_BSResource_ReadBuffer_Deallocate {
namespace BSResource {
namespace ReadBuffer {

struct BufferNode {
    BufferNode* next;       // src: reasoned name
    int32_t flags;
};

struct BufferDescriptors {
    void* pad0;
    BufferNode* endMarker;      // src: reasoned name
    BufferNode* scanCursor;     // src: reasoned name
    void* pad18;
    BufferNode* freeHead;       // src: reasoned name
    BSSpinLock lock;
};

void Deallocate(void* apPtr);

}
}

extern BSResource::ReadBuffer::BufferDescriptors* BSTSingletonSDMBase_pinstanceS_BufferDesc;

// src: PC_PDB_2019 0x141b8eff0
void BSResource::ReadBuffer::Deallocate(void* apPtr)
{
    BufferDescriptors* inst = BSTSingletonSDMBase_pinstanceS_BufferDesc;
    if (inst->endMarker) {
        uint64_t freeBit = 0x80000000u;
        uint64_t* header = reinterpret_cast<uint64_t*>(apPtr) - 1;
        *header |= freeBit;
        BufferNode* node = inst->freeHead;
        bool bDone = false;
        do {
            if (!node) {
                inst->scanCursor = inst->endMarker;
                bDone = true;
            } else if (!(node->flags & freeBit)) {
                bDone = true;
            } else {
                inst->scanCursor = node;
                node = node->next;
            }
        } while (!bDone);
        inst->freeHead = node;
    }
    if (inst->scanCursor == inst->endMarker)
        inst->lock.Unlock();
}
}   // namespace ns_BSResource_ReadBuffer_Deallocate

// @f4 0x141b8f060  bsresource/BSResourceReadBuffer.cpp:204
namespace ns_BSResource_ReadBuffer_Contains {
// src: reasoned; the global block at 0x145c08d50 (begin at +8, end at +0x18)
struct Block {
    void* unk00;      // 00
    const char* begin;  // 08
    void* unk10;      // 10
    const char* end;    // 18
};

extern Block* BSTSingletonSDMBase_pinstanceS_BufferDesc;

// src: reasoned; true when the address lies inside the global block. Name unknown.
bool BSResource_ReadBuffer_Contains(const char* apPtr)
{
    Block* block = BSTSingletonSDMBase_pinstanceS_BufferDesc;
    return apPtr >= block->begin && apPtr < block->end;
}
}   // namespace ns_BSResource_ReadBuffer_Contains

// @f4 0x141b8f080  bscore/bstsingleton.h:173
namespace ns_BSTSingletonSDM_BufferDesc_BSTSingletonSDMOpStaticBuffer_ctor {
// src: reasoned; the global block at 0x145c08d50 (begin at +8, end at +0x18)
struct Block {
    void* unk00;      // 00
    const char* begin;  // 08
    void* unk10;      // 10
    const char* end;    // 18
};

extern Block* BSTSingletonSDMBase_pinstanceS_BufferDesc;

// src: reasoned; installs the global block and returns it. Name unknown.
Block* BSTSingletonSDM_BufferDesc_BSTSingletonSDMOpStaticBuffer_ctor(Block* block)
{
    BSTSingletonSDMBase_pinstanceS_BufferDesc = block;
    return block;
}
}   // namespace ns_BSTSingletonSDM_BufferDesc_BSTSingletonSDMOpStaticBuffer_ctor

// @f4 0x141b8f090  bscore/bstsingleton.h:85
namespace ns_BSTSingletonSDMBase_ctor_BufferDesc {
// src: reasoned; the global block at 0x145c08d50 (begin at +8, end at +0x18)
struct Block {
    void* unk00;      // 00
    const char* begin;  // 08
    void* unk10;      // 10
    const char* end;    // 18
};

extern Block* BSTSingletonSDMBase_pinstanceS_BufferDesc;

// src: reasoned; installs the global block and returns it (a second setter). Name unknown.
Block* BSTSingletonSDMBase_ctor_BufferDesc(Block* block)
{
    BSTSingletonSDMBase_pinstanceS_BufferDesc = block;
    return block;
}
}   // namespace ns_BSTSingletonSDMBase_ctor_BufferDesc

// @f4 0x141b8f0a0  bscore/bstsingleton.h:209
void* BSTSingletonSDMOpStaticBuffer_BufferDesc_ctor(void* value)
{
    return value;
}

// @f4 0x141b8f0b0  bsresource/BSResourceReadBuffer.cpp:39
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_BufferDesc;
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
}

struct TlsGuard {
    uint32_t prev;
    TlsGuard(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~TlsGuard() { etMemContextS = prev; }
};

struct Pool {
    uint64_t f00;
    uint8_t* f08;
    uint8_t* f10;
    uint8_t* f18;
    uint64_t f20;
    BSSpinLock lock;

    Pool* Init();
};

// Registers and allocates the global 24MB pool under TLS category 9.
// src: reasoned name
Pool* Pool::Init() {
    BSTSingletonSDMBase_pinstanceS_BufferDesc = this;
    f08 = 0;
    f10 = 0;
    f20 = 0;
    lock.owningThread = 0;
    lock.lockCount = 0;
    (void)lock;

    TlsGuard guard(9);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    uint8_t* mem = static_cast<uint8_t*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1800000, 0x80, true));
    f08 = mem;
    if (mem) {
        f10 = mem;
        f18 = mem + 0x1800000;
    }
    return this;
}

// @f4 0x141b8f1a0  bsresource/BSResourceReadBuffer.cpp:132
namespace ns_BufferDesc_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BufferDesc;

extern "C" void BufferDesc_dtor(void* self)
{
    void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    if (ptr != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
    }
    BSTSingletonSDMBase_pinstanceS_BufferDesc = nullptr;
}
}   // namespace ns_BufferDesc_dtor

// @f4 0x141b8f1f0
namespace ns_BufferDesc_scalar_deleting_dtor {
struct BufferDesc;

struct BufferDesc
{
    uint8_t pad0[0x8];
    void* pBase; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BufferDesc;
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

BufferDesc* BufferDesc_scalar_deleting_dtor(BufferDesc* apArg1, int apArg2)
{
    void* value3 = apArg1->pBase;
    if (apArg1->pBase != 0)
    {
        void* value2 = apArg1->pBase;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value = apArg1->pBase;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value2 = value;
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value2, 1);
        value3 = value2;
    }
    BSTSingletonSDMBase_pinstanceS_BufferDesc = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BufferDesc_scalar_deleting_dtor

// @f4 0x141b8f330  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_BufferDesc_Destroy {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BufferDesc;

extern "C" void BSTSingletonSDMOpStaticBuffer_BufferDesc_Destroy(void* apPtr)
{
    void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(apPtr) + 8);
    if (ptr != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
    }
    BSTSingletonSDMBase_pinstanceS_BufferDesc = nullptr;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BufferDesc_Destroy

// @f4 0x141b8f380  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_BufferDesc_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BufferDesc_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BufferDesc;
void* BufferDesc_ctor(void*);

void BSTSingletonSDM_BufferDesc_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BufferDesc == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BufferDesc = BufferDesc_ctor(BSTSingletonSDMOpStaticBuffer_BufferDesc_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_BufferDesc_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x141b8f3b0  bscore/bstsingleton.h:101
extern unsigned char BSTSingletonSDMOpStaticBuffer_BufferDesc_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BufferDesc;
void* BufferDesc_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BufferDesc()
{
    if (BSTSingletonSDMBase_pinstanceS_BufferDesc == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BufferDesc = BufferDesc_ctor(BSTSingletonSDMOpStaticBuffer_BufferDesc_QBuffer_cBuffer);
    }
}

// @f4 0x141b8f3e0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_BufferDesc_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BufferDesc;

extern "C" void BSTSingletonSDM_BufferDesc_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    void* p = BSTSingletonSDMBase_pinstanceS_BufferDesc;
    if (p != nullptr) {
        void* block = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 8);
        if (block != nullptr) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
        }
        BSTSingletonSDMBase_pinstanceS_BufferDesc = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_BufferDesc_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x141b8f450  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BufferDesc {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BufferDesc;

extern "C" void BSTSingletonSDMBase_KillSDM_BufferDesc()
{
    void* p = BSTSingletonSDMBase_pinstanceS_BufferDesc;
    if (p != nullptr) {
        void* block = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 8);
        if (block != nullptr) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
        }
        BSTSingletonSDMBase_pinstanceS_BufferDesc = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BufferDesc
