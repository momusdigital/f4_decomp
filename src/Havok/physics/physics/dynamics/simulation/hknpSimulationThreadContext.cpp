// Functions of Havok/physics/physics/dynamics/simulation/hknpSimulationThreadContext in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "types/hkCommand.h"
#include "types/hkPrimaryCommandDispatcher.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hkBlockStreamCommandWriter.h"

// @f4 0x14176b090  Havok/physics/physics/dynamics/simulation/hknpSimulationThreadContext.cpp:165
namespace ns_hknpCommandGrid_dispatchCommands {


// hkPrimaryCommandDispatcher::exec (unbound)
void hkPrimaryCommandDispatcher_exec(hkPrimaryCommandDispatcher* dispatcher, const hkCommand* command);

// src: Havok (hkBlockStreamBase)
class hkBlockStreamBase
{
public:
    class Block;

    class Range
    {
    public:
        bool isEmpty() const { return m_numElements == 0; }

        Block* m_startBlock;
        uint16_t m_startByteLocation;
        uint16_t m_startBlockNumElements;
        int m_numElements;
    };

    class __declspec(align(16)) LinkedRange : public Range
    {
    public:
        LinkedRange* m_next;
    };

    class Reader
    {
    public:
        void setToRange(const Range* range);

        template <class T>
        const T* access()
        {
            return (const T*)m_currentByteLocation;
        }

        template <class T>
        const T* advance(int numBytes)
        {
            m_numElementsToReadInThisBlock--;
            if (m_numElementsToReadInThisBlock > 0)
            {
                const char* next = m_currentByteLocation + numBytes;
                m_currentByteLocation = next;
                return (const T*)next;
                return (const T*)m_currentByteLocation;
            }
            return (const T*)advanceToNewBlock();
        }

    protected:
        const void* advanceToNewBlock();

        const Block* m_currentBlock;
        const char* m_currentByteLocation;
        int m_numElementsToReadInOtherBlocks;
        int m_numElementsToReadInThisBlock;
        void* m_blockStream;
    };
};


// src: PC_PDB_2019 (hknpGrid<T>)
template <class T>
class hknpGrid
{
public:
    hkArray<T> m_entries;
};

class hknpCommandGrid : public hknpGrid<hkBlockStreamBase::LinkedRange>
{
public:
    void dispatchCommands(hkPrimaryCommandDispatcher* dispatcher);
};

// src: PC_PDB_2019 0x14176b090
void hknpCommandGrid::dispatchCommands(hkPrimaryCommandDispatcher* dispatcher)
{
    for (int i = 0; i < m_entries.getSize(); i++)
    {
        const hkBlockStreamBase::LinkedRange* range = &m_entries[i];
        if (range->isEmpty())
        {
            continue;
        }
        do
        {
            hkBlockStreamBase::Reader reader;
            reader.setToRange(range);
            for (const hkCommand* command = reader.access<hkCommand>(); command;
                 command = reader.advance<hkCommand>(command->m_sizePaddedTo16))
            {
                hkPrimaryCommandDispatcher_exec(dispatcher, command);
            }
            range = range->m_next;
        } while (range);
    }
}
}   // namespace ns_hknpCommandGrid_dispatchCommands

// @f4 0x14176b170  Havok/physics/physics/dynamics/simulation/hknpSimulationThreadContext.cpp:21
struct Object;

struct Member50_Object
{
	char data[0xf0];
};

struct Member140_Object
{
	char data[0x180];
};

struct Member2e0_Object
{
	char data[0xdc];
};

struct Object
{
	char pad00[0x50];
	Member50_Object k50;
	Member140_Object k140;
	void* p2c0;
	unsigned int u2c8;
	unsigned int u2cc;
	char pad2d0[0x10];
	Member2e0_Object k2e0;
	unsigned int u3bc;
	unsigned __int64 u3c0;
};

void hknpInplaceTriangleShape_ctor(void*, float);

Object* hknpSimulationThreadContext_ctor(Object* apThis)
{
	hknpInplaceTriangleShape_ctor(&apThis->k50, 0.01f);
	hknpInplaceTriangleShape_ctor(&apThis->k140, 0.01f);
	apThis->u2cc = 0x80000018;
	apThis->p2c0 = &apThis->k2e0;
	apThis->u2c8 = 0;
	apThis->u3bc = 0;
	apThis->u3c0 = 0;
	return apThis;
}

// @f4 0x14176b490  Havok/physics/physics/dynamics/simulation/hknpSimulationThreadContext.cpp:134
namespace ns_hknpSimulationThreadContext_appendCommands {
struct hkBlockStreamCommandWriter
{
    char pad00[0x10];
    char sub[1];                // 0x10
};

struct hknpSimulationThreadContext
{
    char pad00[0x270];
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;             // 0x270
    char pad278[0x28];
    char block2a0[8];           // 0x2a0
    uint32_t m_commandBlockStream_m_numTotalElements;          // 0x2a8
    char pad2ac[0xf4];
    hkBlockStreamCommandWriter* child;     // 0x3a0

    void hknpSimulationThreadContext_appendCommands(void* arg);
};

void hkBlockStreamBase_Writer_finalize(void* sub);
void hkBlockStreamBase_Stream_append(void* arg, void* field270, void* block);

void hknpSimulationThreadContext::hknpSimulationThreadContext_appendCommands(void* externalCommandStream)
{
    if (child)
        hkBlockStreamBase_Writer_finalize(child->sub);
    if (m_commandBlockStream_m_numTotalElements)
        hkBlockStreamBase_Stream_append(externalCommandStream, m_tempAllocator, block2a0);
}
}   // namespace ns_hknpSimulationThreadContext_appendCommands

// @f4 0x14176b4f0  Havok/physics/physics/dynamics/simulation/hknpSimulationThreadContext.cpp:147
namespace ns_hknpSimulationThreadContext_dispatchCommands {
extern "C" void hkBlockStreamBase_Writer_finalize(void* self);
extern "C" void hknpCommandGrid_dispatchCommands(void* self, void* arg);

class hknpCommandGrid;

extern "C" void hknpSimulationThreadContext_dispatchCommands(hknpSimulationThreadContext* self, void* dispatcher)
{
    if (self->m_commandGrid != nullptr) {
        void* p = self->m_commandWriter;
        if (p != nullptr) {
            hkBlockStreamBase_Writer_finalize(reinterpret_cast<uint8_t*>(p) + 0x10);
        }
        if (dispatcher == nullptr) {
            void** vtable = *reinterpret_cast<void***>(self);
            dispatcher = vtable[0x598 / 8];
        }
        hknpCommandGrid_dispatchCommands(self->m_commandGrid, dispatcher);
    }
}
}   // namespace ns_hknpSimulationThreadContext_dispatchCommands

// @f4 0x14176b550  Havok/physics/physics/dynamics/simulation/hknpSimulationThreadContext.cpp:112
namespace ns_hknpSimulationThreadContext_shutdownThreadContext {
// The TLS slot holding the per-thread heap, and the Win32 accessor for it.
extern "C" {
    extern unsigned long hkMemoryRouter_s_memoryRouter;
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
}

// src: Havok hkAllocator vtable - deallocate is the third virtual method.
struct hkMemoryAllocator {
    virtual void reserve0() = 0;
    virtual void reserve1() = 0;
    virtual void deallocate(void* block, unsigned long size) = 0;
};

// src: Havok hkThreadMemory layout - the allocator lives at offset 0x58.
struct hkThreadMemory {
    void* unk00;
    hkMemoryAllocator* m_memory;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    hkMemoryAllocator* allocator;
};

// Releases one tracked element and frees its 0x58-byte block.
void hkThreadLocalBlockStreamAllocator_clear(void* item);

// Destroys the subobject embedded at offset 0x2a0.
void hkBlockStreamBase_Stream_clear(void* subobject, void* arg);

// src: vtable layout - slot 8 unregisters the tracked list from its owner.
struct hknpConstraintSolver {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual void allocateTemps() = 0;
    virtual void solveJacobians() = 0;
    virtual void getContactSolverType() = 0;
    virtual void createInjectors() = 0;
    virtual void unregister(void* list, int flags) = 0;
};

// Owner object referenced through offset 0x30.
struct hknpModifierManager {
    char unk00[0x568];
    hknpConstraintSolver* iface;
};


// Layout of the object this routine tears down.
struct hknpSimulationThreadContext {
    char unk00[0x30];
    hknpModifierManager* m_modifierManager;
    char unk38[0x238];
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
    hkThreadLocalBlockStreamAllocator* m_jacobianAllocator;
    char listHead[0x18];
    char subobject[0x100];
    hkBlockStreamCommandWriter* m_commandWriter;
    void shutdownThreadContext(hkThreadLocalBlockStreamAllocator* tempAllocator, hkThreadLocalBlockStreamAllocator* heapAllocator);
};

// Frees a single tracked element through the thread-local allocator.
static void releaseItem(void* item)
{
    hkThreadLocalBlockStreamAllocator_clear(item);
    hkThreadMemory* memory = static_cast<hkThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    memory->allocator->deallocate(item, 0x58);
}

void hknpSimulationThreadContext::shutdownThreadContext(hkThreadLocalBlockStreamAllocator* tempAllocator, hkThreadLocalBlockStreamAllocator* heapAllocator)
{
    delete m_commandWriter;
    m_commandWriter = nullptr;
    hkBlockStreamBase_Stream_clear(subobject, heapAllocator);

    if (m_tempAllocator != m_heapAllocator && m_tempAllocator)
        releaseItem(m_tempAllocator);
    if (m_heapAllocator)
        releaseItem(m_heapAllocator);

    m_tempAllocator = nullptr;
    m_heapAllocator = nullptr;
    m_jacobianAllocator = nullptr;
    m_modifierManager->iface->unregister(&listHead, 3);
}
}   // namespace ns_hknpSimulationThreadContext_shutdownThreadContext

// @f4 0x14176b650  Havok/physics/physics/dynamics/simulation/hknpSimulationThreadContext.cpp:100
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpSimulationThreadContext_resetCommandStreamAndWriter {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x14176b650 (symbol map: hknpSimulationThreadContext::resetCommandStreamAndWriter,
//      hkBlockStreamBase::Stream::reset and hkBlockStreamBase::Writer::setToStartOfStream; the command writer at +0x3a0
//      is an hkBlockStreamCommandWriter whose block stream writer sits at +0x10, and the range at +0x3b0 is set to the
//      writer's start point)

class hkThreadLocalBlockStreamAllocator;

class hkBlockStreamBase
{
public:
    class Block;

    class Stream
    {
    public:
        void reset(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);

        void* m_allocator;          // 00
        int m_numTotalElements;     // 08
    };

    class Writer
    {
    public:
        void setToStartOfStream(hkThreadLocalBlockStreamAllocator* tlAllocator, Stream* blockStream);

        Stream* m_blockStream;          // 00
        Block* m_currentBlock;          // 08
        int m_currentByteLocation;      // 10
        int m_currentBlockNumElems;     // 14
    };

    class Range
    {
    public:
        void setStartPoint(const Writer* it)
        {
            // Q14: everything read from the writer before the range is written, as the game orders it
            const Stream* stream = it->m_blockStream;
            const hkUint16 byteOffset = hkUint16(it->m_currentByteLocation);
            const hkUint16 blockNumElements = hkUint16(it->m_currentBlockNumElems);
            const int numElements = -(stream->m_numTotalElements + it->m_currentBlockNumElems);
            Block* block = it->m_currentBlock;
            m_startBlock = block;
            m_startByteOffset = byteOffset;
            m_startBlockNumElements = blockNumElements;
            m_numElements = numElements;
        }

        Block* m_startBlock;                // 00
        hkUint16 m_startByteOffset;         // 08
        hkUint16 m_startBlockNumElements;   // 0a
        int m_numElements;                  // 0c
    };
};

class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
    hkBlockStreamBase::Writer m_writer;   // 10
};

// src: RTTI
class hknpSimulationThreadContext
{
public:
    void resetCommandStreamAndWriter(hkThreadLocalBlockStreamAllocator* tempAllocator,
                                     hkThreadLocalBlockStreamAllocator* heapAllocator);

    uint8_t unk000[0x278];
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;   // 278
    uint8_t unk280[0x2a0 - 0x280];
    hkBlockStreamBase::Stream m_commandBlockStream;       // 2a0
    uint8_t unk2b0[0x3a0 - 0x2b0];
    hkBlockStreamCommandWriter* m_commandWriter;          // 3a0
    uint8_t unk3a8[0x3b0 - 0x3a8];
    hkBlockStreamBase::Range m_commandRange;              // 3b0
};

void hknpSimulationThreadContext::resetCommandStreamAndWriter(hkThreadLocalBlockStreamAllocator* tempAllocator,
                                                              hkThreadLocalBlockStreamAllocator* heapAllocator)
{
    m_commandBlockStream.reset(heapAllocator);
    if (m_commandWriter) {
        m_commandWriter->m_writer.setToStartOfStream(m_heapAllocator, &m_commandBlockStream);
        m_commandRange.setStartPoint(&m_commandWriter->m_writer);
    }
}
}   // namespace ns_hknpSimulationThreadContext_resetCommandStreamAndWriter
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14176b800  Havok/common/base/container/commandstream/hkCommandStream.h:86
namespace ns_hkBlockStreamCommandWriter_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkBlockStreamCommandWriter_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkBlockStreamCommandWriter_operator_new

// @f4 0x14176b830  Havok/common/base/container/blockstream/allocator/hkThreadLocalBlockStreamAllocator.h:28
namespace ns_hkThreadLocalBlockStreamAllocator_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkThreadLocalBlockStreamAllocator_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x58);
}
}   // namespace ns_hkThreadLocalBlockStreamAllocator_operator_new

// @f4 0x14176b860  Havok/common/base/container/blockstream/allocator/hkThreadLocalBlockStreamAllocator.h:28
namespace ns_hkThreadLocalBlockStreamAllocator_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkThreadLocalBlockStreamAllocator_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x58);
    }
}
}   // namespace ns_hkThreadLocalBlockStreamAllocator_operator_delete

// @f4 0x14176b9a0
namespace ns_hkThreadLocalBlockStreamAllocator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkThreadLocalBlockStreamAllocator_clear(void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* hkThreadLocalBlockStreamAllocator_scalar_deleting_dtor(void* p, uint32_t flags) {
    hkThreadLocalBlockStreamAllocator_clear(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        r->m_heap->blockFree(p, 0x58);
    }
    return p;
}
}   // namespace ns_hkThreadLocalBlockStreamAllocator_scalar_deleting_dtor

// @f4 0x14176ba60  Havok/physics/physics/dynamics/world/hknpWorld.inl:170

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpWorld
{
public:
    unsigned char m_padding00_150[0x150];
    hknpModifierManager* m_modifierManager;
    unsigned char m_padding158_690[0x690 - 0x158];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    hknpModifierManager* getModifierManager();
};

// src: PC_PDB_2019 0x14176ba60
hknpModifierManager* hknpWorld::getModifierManager()
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    return m_modifierManager;
}
