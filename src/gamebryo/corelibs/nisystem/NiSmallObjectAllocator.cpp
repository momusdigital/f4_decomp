// Functions of gamebryo/corelibs/nisystem/NiSmallObjectAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "types/NiFixedAllocator.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/BSCriticalSection.h"
#include "types/NiSmallObjectAllocator.h"

// @f4 0x141b41200  gamebryo/corelibs/nisystem/NiSmallObjectAllocator.cpp:45
namespace ns_NiFixedAllocator_Chunk_Init {
extern void* NiExternalAlignedMalloc(size_t size, uint32_t alignment);

struct Chunk {
    uint8_t* data;
    uint8_t unk08;
    uint8_t count;
    void Init(size_t stride, uint8_t count);
};

void Chunk::Init(size_t stBlockSize, uint8_t ucBlocks)
{
    uint8_t* data = (uint8_t*)NiExternalAlignedMalloc((size_t)ucBlocks * stBlockSize, 8);
    unk08 = 0;
    this->count = ucBlocks;
    this->data = data;

    uint8_t index = 0;
    uint8_t* slot = data;
    while (index != ucBlocks)
    {
        ++index;
        *slot = index;
        slot += stBlockSize;
    }
}
}   // namespace ns_NiFixedAllocator_Chunk_Init

// @f4 0x141b41360  gamebryo/corelibs/nisystem/NiSmallObjectAllocator.cpp:217
namespace ns_NiFixedAllocator_Push_Back {
extern "C" void* NiExternalRealloc(void* ptr, uint64_t size);


extern "C" void NiFixedAllocator_Push_Back(NiFixedAllocator* self, const uint64_t* kChunk)
{
    uint64_t idx = self->m_stNumChunks;
    uint64_t next = idx + 1;
    if (next > self->m_stMaxNumChunks) {
        void* p = NiExternalRealloc(self->m_pkChunks, next << 4);
        self->m_stMaxNumChunks = next;
        self->m_pkChunks = p;
    }
    uint64_t* dst = static_cast<uint64_t*>(self->m_pkChunks);
    dst[idx * 2] = kChunk[0];
    dst[idx * 2 + 1] = kChunk[1];
    ++self->m_stNumChunks;
}
}   // namespace ns_NiFixedAllocator_Push_Back

// @f4 0x141b413f0  gamebryo/corelibs/nisystem/NiSmallObjectAllocator.cpp:238
namespace ns_NiFixedAllocator_Reserve {
extern "C" void* NiExternalRealloc(void* ptr, uint64_t size);


extern "C" void NiFixedAllocator_Reserve(NiFixedAllocator* self, uint64_t stNewSize)
{
    if (stNewSize > self->m_stMaxNumChunks) {
        void* result = NiExternalRealloc(self->m_pkChunks, stNewSize << 4);
        self->m_stMaxNumChunks = stNewSize;
        self->m_pkChunks = result;
    }
}
}   // namespace ns_NiFixedAllocator_Reserve

// @f4 0x141b41430  gamebryo/corelibs/nisystem/NiSmallObjectAllocator.cpp:390
namespace ns_NiFixedAllocator_DoDeallocate {
void NiExternalAlignedFree(void* memory) throw();

struct Chunk
{
    char* memory;                      // 0x00
    uint8_t freeHead;                  // 0x08
    uint8_t freeCount;                 // 0x09

    void Release(char* block, uint64_t blockSize)
    {
        *block = freeHead;
        freeHead = (uint8_t)((uint64_t)(block - memory) / blockSize);
        ++freeCount;
    }
};

class NiFixedAllocator
{
public:
    void NiFixedAllocator_DoDeallocate(char* block);

    uint64_t blockSize;                // 0x00
    uint8_t blocksPerPage;             // 0x08
    char pad09[7];
    Chunk* m_pkChunks;             // 0x10
    uint64_t m_stNumChunks;                // 0x18
    char pad20[8];
    Chunk* last;              // 0x28
    Chunk* current;           // 0x30
    Chunk* emptyPage;         // 0x38
};

void NiFixedAllocator::NiFixedAllocator_DoDeallocate(char* p)
{
    current->Release(p, blockSize);
    if (current->freeCount == blocksPerPage)
    {
        Chunk* empty = emptyPage;
        if (empty)
        {
            Chunk* back = &m_pkChunks[m_stNumChunks - 1];
            if (back == current)
            {
                current = empty;
            }
            else if (back != empty)
            {
                Chunk tmp = *empty;
                *empty = *back;
                *back = tmp;
            }
            NiExternalAlignedFree(back->memory);
            --m_stNumChunks;
            last = current;
        }
        emptyPage = current;
    }
}
}   // namespace ns_NiFixedAllocator_DoDeallocate

// @f4 0x141b414e0  gamebryo/corelibs/nisystem/NiSmallObjectAllocator.cpp:334
namespace ns_NiFixedAllocator_VicinityFind {
class NiFixedAllocator
{
public:
    struct Chunk
    {
        unsigned char* m_pucData;                   // 0x00
        unsigned char m_ucFirstAvailableBlock;      // 0x08
        unsigned char m_ucBlocksAvailable;          // 0x09

        bool HasBlock(void* p, size_t stChunkLength) const
        {
            unsigned char* pc = static_cast<unsigned char*>(p);
            return (m_pucData <= pc) && (pc < m_pucData + stChunkLength);
        }
    };

    Chunk* VicinityFind(void* p);

    size_t m_stBlockSize;                           // 0x00
    unsigned char m_ucNumBlocks;                    // 0x08
    Chunk* m_pkChunks;                              // 0x10
    size_t m_stNumChunks;                           // 0x18
    size_t m_stMaxNumChunks;                        // 0x20
    Chunk* m_pkAllocChunk;                          // 0x28
    Chunk* m_pkDeallocChunk;                        // 0x30
};

// src: PC_PDB_2019 0x141b414e0
NiFixedAllocator::Chunk* NiFixedAllocator::VicinityFind(void* p)
{
    Chunk* pkLower = m_pkDeallocChunk;
    Chunk* pkUpper = m_pkDeallocChunk + 1;
    Chunk* pkLowerBound = m_pkChunks;
    Chunk* pkUpperBound = m_pkChunks + m_stNumChunks;
    size_t stLength = m_ucNumBlocks * m_stBlockSize;

    if (pkUpper == pkUpperBound)
        pkUpper = 0;

    for (;;)
    {
        if (pkLower)
        {
            if (pkLower->HasBlock(p, stLength))
                return pkLower;
            if (pkLower == pkLowerBound)
            {
                pkLower = 0;
                if (0 == pkUpper)
                    break;
            }
            else
            {
                --pkLower;
            }
        }

        if (pkUpper)
        {
            if (pkUpper->HasBlock(p, stLength))
                return pkUpper;
            if (++pkUpper == pkUpperBound)
            {
                pkUpper = 0;
                if (0 == pkLower)
                    break;
            }
        }
    }

    return 0;
}
}   // namespace ns_NiFixedAllocator_VicinityFind

// @f4 0x141b41580  gamebryo/corelibs/nisystem/NiSmallObjectAllocator.cpp:174
namespace ns_NiFixedAllocator_ctor {
extern "C" void* imp_InitializeCriticalSection;

struct NiFixedAllocator {
    void* m_stBlockSize;
    uint8_t m_ucNumBlocks;
    uint8_t unk09[7];
    void* m_pkChunks;
    void* m_stNumChunks;
    void* m_stMaxNumChunks;
    void* m_pkAllocChunk;
    void* m_pkDeallocChunk;
    void* m_pkEmptyChunk;
};

extern "C" NiFixedAllocator* NiFixedAllocator_ctor(NiFixedAllocator* self)
{
    self->m_stBlockSize = nullptr;
    self->m_ucNumBlocks = 0;
    self->m_pkChunks = nullptr;
    self->m_stNumChunks = nullptr;
    self->m_stMaxNumChunks = nullptr;
    self->m_pkAllocChunk = nullptr;
    self->m_pkDeallocChunk = nullptr;
    self->m_pkEmptyChunk = nullptr;
    reinterpret_cast<void(__stdcall*)(void*)>(imp_InitializeCriticalSection)(&self->m_pkEmptyChunk + 1);
    return self;
}
}   // namespace ns_NiFixedAllocator_ctor

// @f4 0x141b415d0  gamebryo/corelibs/nisystem/NiSmallObjectAllocator.cpp:203
namespace ns_NiFixedAllocator_dtor {
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* apCriticalSection);
void NiExternalAlignedFree(void* apMemory);
void NiExternalFree(void* apMemory);

struct Chunk
{
    void* pData;
    uint64_t uiSize;
};

class NiFixedAllocator
{
public:
    ~NiFixedAllocator();

    char pad0[0x10];
    Chunk* m_pChunks;
    size_t m_uiNumChunks;
    char pad20[0x20];
    char m_kCriticalSection[0x28];
};

// src: PC_PDB_2019 0x141b415d0
NiFixedAllocator::~NiFixedAllocator()
{
    for (size_t i = 0; i < m_uiNumChunks; ++i)
        NiExternalAlignedFree(m_pChunks[i].pData);
    NiExternalFree(m_pChunks);
    DeleteCriticalSection(m_kCriticalSection);
}
}   // namespace ns_NiFixedAllocator_dtor

// @f4 0x141b41690  gamebryo/corelibs/nisystem/NiSmallObjectAllocator.cpp:253
namespace ns_NiFixedAllocator_Allocate {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(BSCriticalSection*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(BSCriticalSection*);

extern void* NiExternalRealloc(void* pvMem, size_t stSizeInBytes);
extern void* NiExternalAlignedMalloc(size_t stSizeInBytes, size_t stAlignment);

class NiFixedAllocator {
    struct Chunk {
        unsigned char* data;
        unsigned char firstAvailable, blocksAvailable;
        void Init(size_t blockSize, unsigned char blocks) {
            data = static_cast<unsigned char*>(NiExternalAlignedMalloc(blockSize * blocks, 8));
            firstAvailable = 0;
            blocksAvailable = blocks;
            unsigned char i = 0;
            for (unsigned char* p = data; i != blocks; p += blockSize)
                *p = ++i;
        }
        void* Allocate(size_t blockSize) {
            if (!blocksAvailable)
                return 0;
            unsigned char* result = data + firstAvailable * blockSize;
            firstAvailable = *result;
            --blocksAvailable;
            return result;
        }
    };
    size_t m_stBlockSize;
    unsigned char m_ucNumBlocks;
    Chunk* m_pkChunks;
    size_t m_stNumChunks, m_stMaxNumChunks;
    Chunk *m_pkAllocChunk, *m_pkDeallocChunk, *m_pkEmptyChunk;
    BSCriticalSection m_kCriticalSection;
    void Reserve(size_t count) {
        if (count > m_stMaxNumChunks) {
            m_pkChunks = static_cast<Chunk*>(NiExternalRealloc(m_pkChunks, count * sizeof(Chunk)));
            m_stMaxNumChunks = count;
        }
    }
public:
    void* Allocate();
};

// src: PC_PDB_2019 0x141b41690
void* NiFixedAllocator::Allocate() {
    EnterCriticalSection(&m_kCriticalSection);
    if (m_pkAllocChunk && !m_pkAllocChunk->blocksAvailable)
        m_pkAllocChunk = 0;
    if (m_pkEmptyChunk) {
        m_pkAllocChunk = m_pkEmptyChunk;
        m_pkEmptyChunk = 0;
    }
    if (!m_pkAllocChunk) {
        for (size_t i = 0; i < m_stNumChunks; ++i) {
            if (m_pkChunks[i].blocksAvailable) {
                m_pkAllocChunk = &m_pkChunks[i];
                break;
            }
        }
        if (!m_pkAllocChunk) {
            Reserve(m_stNumChunks + 1);
            Chunk newChunk;
            newChunk.Init(m_stBlockSize, m_ucNumBlocks);
            size_t index = m_stNumChunks;
            Reserve(index + 1);
            m_pkChunks[index] = newChunk;
            ++m_stNumChunks;
            m_pkAllocChunk = &m_pkChunks[m_stNumChunks - 1];
            m_pkDeallocChunk = m_pkChunks;
        }
    }
    void* result = m_pkAllocChunk->Allocate(m_stBlockSize);
    LeaveCriticalSection(&m_kCriticalSection);
    return result;
}
}   // namespace ns_NiFixedAllocator_Allocate

// @f4 0x141b41840  gamebryo/corelibs/nisystem/NiSmallObjectAllocator.cpp:315
namespace ns_NiFixedAllocator_Deallocate {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" void* NiFixedAllocator_VicinityFind(void* self, void* arg);
extern "C" void NiFixedAllocator_DoDeallocate(void* self, void* arg);

struct NiFixedAllocator {
    uint8_t unk00[0x30];
    void* m_pkDeallocChunk;
    uint8_t unk38[0x8];
    uint8_t cs40[0x28];
};

extern "C" void NiFixedAllocator_Deallocate(NiFixedAllocator* self, void* p)
{
    EnterCriticalSection(self->cs40);
    self->m_pkDeallocChunk = NiFixedAllocator_VicinityFind(self, p);
    NiFixedAllocator_DoDeallocate(self, p);
    LeaveCriticalSection(self->cs40);
}
}   // namespace ns_NiFixedAllocator_Deallocate

// @f4 0x141b418a0  gamebryo/corelibs/nisystem/NiSmallObjectAllocator.cpp:446
namespace ns_NiSmallObjectAllocator_ctor {
extern "C" void* imp_InitializeCriticalSection;


extern "C" NiSmallObjectAllocator* NiSmallObjectAllocator_ctor(NiSmallObjectAllocator* self)
{
    uint8_t* rbx;
    int edi = 0xff;
    rbx = reinterpret_cast<uint8_t*>(self) + 0x10;
    do {
        *reinterpret_cast<void**>(rbx - 0x10) = nullptr;
        *(rbx - 8) = 0;
        *reinterpret_cast<void**>(rbx) = nullptr;
        *reinterpret_cast<void**>(rbx + 8) = nullptr;
        *reinterpret_cast<void**>(rbx + 0x10) = nullptr;
        *reinterpret_cast<void**>(rbx + 0x18) = nullptr;
        *reinterpret_cast<void**>(rbx + 0x20) = nullptr;
        *reinterpret_cast<void**>(rbx + 0x28) = nullptr;
        reinterpret_cast<void(__stdcall*)(void*)>(imp_InitializeCriticalSection)(rbx + 0x30);
        --edi;
        rbx += 0x68;
    } while (edi >= 0);

    uint64_t r8 = 1;
    uint8_t* rcx = reinterpret_cast<uint8_t*>(self) + 0x20;
    do {
        *reinterpret_cast<void**>(rcx - 8) = nullptr;
        uint64_t rax = 0x6400ULL / r8;
        *reinterpret_cast<void**>(rcx) = nullptr;
        *reinterpret_cast<void**>(rcx - 0x10) = nullptr;
        *reinterpret_cast<void**>(rcx + 8) = nullptr;
        *reinterpret_cast<uint64_t*>(rcx - 0x20) = r8;
        if (rax > 0xff) {
            rax = 0xff;
        } else if (rax == 0) {
            rax = r8 * 8;
        }
        ++r8;
        *(rcx - 0x18) = static_cast<uint8_t>(rax);
        rcx += 0x68;
    } while (r8 <= 0x100);

    return self;
}
}   // namespace ns_NiSmallObjectAllocator_ctor

// @f4 0x141b41980  gamebryo/corelibs/nisystem/NiSmallObjectAllocator.cpp:461
void NiFixedAllocator_Allocate(unsigned __int64, unsigned __int64);

void NiSmallObjectAllocator_Allocate(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	NiFixedAllocator_Allocate((auiArg0 + 0xffffffffffffff98) + (auiArg1 * 0x68), auiArg1 * 0x68);
}

// @f4 0x141b419a0  gamebryo/corelibs/nisystem/NiSmallObjectAllocator.cpp:475
namespace ns_NiSmallObjectAllocator_Deallocate {
// NiSmallObjectAllocator_Deallocate: 90 bytes.
// Real name (PC_PDB_2019): NiSmallObjectAllocator::Deallocate
// Declaration: void NiSmallObjectAllocator::Deallocate(void* p, unsigned __int64 stNumBytes)
// Decorated: ?Deallocate@NiSmallObjectAllocator@@QEAAXPEAX_K@Z
// Original source file: Gamebryo/CoreLibs/NiSystem/NiSmallObjectAllocator.cpp
// Tag it: // src: PC_PDB_2019 0x141b419a0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x141b419a0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

// src: PC_PDB_2019 0x141b419a0

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);

class NiFixedAllocator
{
public:
    struct Chunk;

    void Deallocate(void* p)
    {
        m_pkDeallocChunk = VicinityFind(p);
        DoDeallocate(p);
    }

private:
    Chunk* VicinityFind(void* p);
    void DoDeallocate(void* p);

public:
    char m_kChunks[0x30];
    Chunk* m_pkDeallocChunk;      // 0x30
    char m_pad38[0x8];
    char m_kCriticalSection[0x28]; // 0x40
};

class NiSmallObjectAllocator
{
public:
    void Deallocate(void* p, unsigned __int64 stNumBytes);

    NiFixedAllocator m_kPool[256];
};

void NiSmallObjectAllocator::Deallocate(void* p, unsigned __int64 stNumBytes)
{
    NiFixedAllocator& kAlloc = m_kPool[stNumBytes - 1];
    EnterCriticalSection(&kAlloc.m_kCriticalSection);
    kAlloc.Deallocate(p);
    LeaveCriticalSection(&kAlloc.m_kCriticalSection);
}
}   // namespace ns_NiSmallObjectAllocator_Deallocate
