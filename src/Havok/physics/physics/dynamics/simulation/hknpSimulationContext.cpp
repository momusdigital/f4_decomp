// Functions of Havok/physics/physics/dynamics/simulation/hknpSimulationContext in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include "BSTArray.h"
#include <windows.h>
#include <type_traits>
#include <xmmintrin.h>
#include "types/hkPrimaryCommandDispatcher.h"
#include "types/hkTaskGraph.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkSecondaryCommandDispatcher.h"
#include "types/hkCommand.h"

// @f4 0x141774f30  Havok/physics/physics/dynamics/simulation/hknpSimulationContext.cpp:22
namespace ns_hknpSimulationContext_getCurrentThreadNumber {
extern "C" __declspec(dllimport) unsigned long __stdcall TlsGetValue(unsigned long dwTlsIndex);

// The TLS slot the simulation context keeps its per-thread number in.
extern unsigned long hkThreadNumber;

class hknpSimulationContext {
public:
    static int getCurrentThreadNumber();
};

// src: PC_PDB_2019 0x141774f30
int hknpSimulationContext::getCurrentThreadNumber()
{
    return (int)TlsGetValue(hkThreadNumber);
}
}   // namespace ns_hknpSimulationContext_getCurrentThreadNumber

// @f4 0x141774f50  Havok/physics/physics/dynamics/simulation/hknpSimulationContext.cpp:30
struct Entry
{
    uint64_t m0;
    uint32_t m8;
    uint32_t mc;
    uint64_t m10;
    uint64_t m18;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(void*, void*, void*, int, int);

struct CommandGrid
{
    Entry* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int newSize)
    {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < newSize)
        {
            int cap2 = cap * 2;
            uint64_t res;
            hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, this, newSize < cap2 ? cap2 : newSize, 0x20);
        }

        int oldSize = m_size;
        int diff = newSize - oldSize;
        Entry* p = m_data + oldSize;
        for (int i = 0; i < diff; ++i)
        {
            Entry* elem = p + i;
            if (elem != 0)
            {
                elem->mc = 0;
                elem->m10 = 0;
            }
        }
        m_size = newSize;
    }

    __forceinline void clearCells()
    {
        for (int i = 0; i < m_size; ++i)
        {
            Entry* e = &m_data[i];
            e->m0 = 0;
            e->mc = 0;
            e->m10 = 0;
        }
    }
};

struct SpaceSplitter
{
    uint8_t pad0[0x20];
    int m20;
};

struct World
{
    uint8_t pad0[0x170];
    SpaceSplitter* m_spaceSplitter;
    uint8_t pad178[0x90];
    uint8_t m_contactCachingEnabled;
};

struct StepInput
{
    uint8_t pad0[0x10];
    int m_numCpuThreads;
    int m_numSpuThreads;
};

struct ThreadContext
{
    uint8_t pad0[0x3e0];
};

struct SimulationContext
{
    void* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
    ThreadContext m_threadContexts[12];
    CommandGrid m_commandGrid;
    uint8_t pad2ea0[0x100];
    void* m_deferredCommandStreamAllocator;

    void hknpSimulationContext_init(World* world, const StepInput& stepInfo, void* tempAllocator);
};

void hknpSimulationThreadContext_init(ThreadContext*, World*, CommandGrid*, void*, int, bool, bool);

void SimulationContext::hknpSimulationContext_init(World* world, const StepInput& stepInfo, void* tempAllocator)
{
    int numSpu = stepInfo.m_numSpuThreads;
    int numCpu = stepInfo.m_numCpuThreads;
    m_numCpuThreads = numCpu;
    m_numSpuThreads = stepInfo.m_numSpuThreads;
    m_taskGraph = 0;

    int numCells = world->m_spaceSplitter->m20;
    int totalThreads = numSpu + numCpu;
    m_commandGrid.setSize(numCells);
    m_commandGrid.clearCells();

    for (int i = 0; i < totalThreads; ++i)
    {
        hknpSimulationThreadContext_init(&m_threadContexts[i], world, &m_commandGrid, tempAllocator, i, i < stepInfo.m_numCpuThreads, world->m_contactCachingEnabled != 0);
    }
    m_deferredCommandStreamAllocator = 0;
}

// @f4 0x1417750d0  Havok/physics/physics/dynamics/simulation/hknpSimulationContext.cpp:69
namespace ns_hknpSimulationContext_clear {
// src: PC_PDB_2019 0x1417750d0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;


class hkThreadLocalBlockStreamAllocator {
public:
    uint8_t unk[0x58];
    void clear();
    __forceinline ~hkThreadLocalBlockStreamAllocator() {
        clear();
    }
    static void operator delete(void* p, size_t sz) {
        void** tls = static_cast<void**>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        static_cast<hkLifoAllocator*>(tls[11])->blockFree(p, static_cast<int>(sz));
    }
};

namespace hkBlockStreamBase {
    class Stream {
    public:
        void clear(hkThreadLocalBlockStreamAllocator* __restrict alloc);
    };
}

class hknpSimulationThreadContext {
public:
    uint8_t unk00[0x270];
    hkThreadLocalBlockStreamAllocator* m_alloc1; // +0x270 (+0x280 in simCtx)
    hkThreadLocalBlockStreamAllocator* m_alloc2; // +0x278 (+0x288 in simCtx)
    uint8_t unk280[0x160];
    void shutdownThreadContext(hkThreadLocalBlockStreamAllocator* a1, hkThreadLocalBlockStreamAllocator* a2);
};

class hknpSimulationContext {
public:
    uint64_t m_unk00;                                  // +0x00
    int32_t m_num1;                                    // +0x08
    int32_t m_num2;                                    // +0x0c
    hknpSimulationThreadContext m_threadContexts[12];  // +0x10 (12 * 0x3e0 = 0x2e80 -> +0x2e90)
    uint8_t unk2E90[0x10];                             // +0x2e90
    hkBlockStreamBase::Stream m_stream;                // +0x2ea0
    uint8_t unk2EA1[0xff];                             // +0x2ea1
    hkThreadLocalBlockStreamAllocator* m_unk2FA0;      // +0x2fa0

    static int getCurrentThreadNumber();
    void clear();
};

void hknpSimulationContext::clear() {
    int cur = getCurrentThreadNumber();
    hknpSimulationThreadContext* curCtx = &m_threadContexts[cur];
    for (int i = 0; i < m_num1 + m_num2; ++i) {
        if (i != cur) {
            m_threadContexts[i].shutdownThreadContext(curCtx->m_alloc1, curCtx->m_alloc2);
        }
    }
    if (m_unk2FA0) {
        m_stream.clear(m_unk2FA0);
        delete m_unk2FA0;
        m_unk2FA0 = 0;
    }
    curCtx->shutdownThreadContext(curCtx->m_alloc1, curCtx->m_alloc2);
    m_num1 = 0;
    m_num2 = 0;
    m_unk00 = 0;
}
}   // namespace ns_hknpSimulationContext_clear

// @f4 0x1417751e0  Havok/physics/physics/dynamics/simulation/hknpSimulationContext.cpp:100
extern DWORD hkThreadNumber;

uint8_t* hknpSimulationContext_getThreadContext(uint8_t* base)
{
    DWORD tlsIndex = hkThreadNumber;
    int value = (int)(intptr_t)TlsGetValue(tlsIndex);
    return base + 0x10 + (int64_t)value * 0x3e0;
}

// @f4 0x141775220  Havok/physics/physics/dynamics/simulation/hknpSimulationContext.cpp:107
namespace ns_hknpSimulationContext_dispatchCommands {
// src: Havok (hkCommand header)
class hkCommand
{
public:
    uint16_t m_sizePaddedTo16;
    uint8_t m_filterBits;
    uint8_t m_primaryType;
    uint16_t m_secondaryType;
};


// hkPrimaryCommandDispatcher::exec (unbound)
void hkPrimaryCommandDispatcher_exec(hkPrimaryCommandDispatcher* dispatcher, const hkCommand* command);

// src: Havok (hkBlockStreamBase)
class hkBlockStreamBase
{
public:
    class Block;
    class Stream;

    class Writer
    {
    public:
        void finalize();
    };

    class Reader
    {
    public:
        void setToStartOfStream(const Stream* stream);

        template <class T>
        const T* access()
        {
            return (const T*)m_currentByteLocation;
        }

        template <class T>
        const T* advanceAndAccessNext(int thisElemSize)
        {
            m_numElementsToReadInThisBlock--;
            if (m_numElementsToReadInThisBlock > 0)
            {
                const char* next = m_currentByteLocation + thisElemSize;
                m_currentByteLocation = next;
                return (const T*)next;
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

// src: Havok (hkBlockStream<T>, reduced: the deferred stream is only passed by address)
template <class T>
class hkBlockStream : public hkBlockStreamBase
{
};

class hknpCommandGrid
{
public:
    void dispatchCommands(hkPrimaryCommandDispatcher* dispatcher);

    char m_entries[0x10];
};

// src: Havok (hkBlockStreamCommandWriter: an hkReferencedObject holding a block stream writer)
class hkBlockStreamCommandWriter
{
public:
    char m_referencedObject[0x10];
    hkBlockStreamBase::Writer m_writer;
};

class hknpWorld
{
public:
    char padding_0[0x598];
    hkPrimaryCommandDispatcher* m_commandDispatcher;
};

class hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;
    char padding_8[0x3a0 - 0x8];
    hkBlockStreamCommandWriter* m_commandWriter;
    char padding_3a8[0x3e0 - 0x3a8];
};

class hknpSimulationContext
{
public:
    void dispatchCommands(hkPrimaryCommandDispatcher* dispatcher);

    hkTaskGraph* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
    hknpSimulationThreadContext m_threadContexts[12];
    hknpCommandGrid m_commandGrid;
    char m_deferredCommandStream[0x100];
    hkThreadLocalBlockStreamAllocator* m_deferredCommandStreamAllocator;
};

// src: PC_PDB_2019 0x141775220
void hknpSimulationContext::dispatchCommands(hkPrimaryCommandDispatcher* dispatcher)
{
    if (!dispatcher)
    {
        dispatcher = m_threadContexts[0].m_world->m_commandDispatcher;
    }

    for (int i = 0; i < m_numCpuThreads; i++)
    {
        m_threadContexts[i].m_commandWriter->m_writer.finalize();
    }

    if (m_deferredCommandStreamAllocator)
    {
        hkBlockStreamBase::Reader reader;
        reader.setToStartOfStream((const hkBlockStreamBase::Stream*)m_deferredCommandStream);
        for (const hkCommand* command = reader.access<hkCommand>(); command;
             command = reader.advanceAndAccessNext<hkCommand>(command->m_sizePaddedTo16))
        {
            hkPrimaryCommandDispatcher_exec(dispatcher, command);
        }
    }

    m_commandGrid.dispatchCommands(dispatcher);
}
}   // namespace ns_hknpSimulationContext_dispatchCommands

// @f4 0x141775310  Havok/physics/physics/dynamics/simulation/hknpSimulationContext.cpp:141
namespace ns_hknpSimulationContext_dispatchPostCollideCommands {
// src: PC_PDB_2019 0x141775310. Field names for the stream views describe their inferred roles.
class hknpWorld;
class hknpSolverData;
class hknpSimulationThreadContext;
class hkThreadLocalBlockStreamAllocator;

class hkBlockStreamBase
{
public:
    struct Block
    {
        typedef std::aligned_storage<32, 16>::type Header;
        Header m_header;
        enum { DATA_SIZE = 4096 - sizeof(Header) };
        unsigned char m_data[DATA_SIZE];
    };

    class Range
    {
    public:
        Block* m_startBlock;
        int m_startByteOffset;
        int m_numElements;
    };

    class __declspec(align(16)) LinkedRange : public Range
    {
    public:
        LinkedRange* m_next;
    };

    class Stream
    {
    public:
        void initBlockStream(hkThreadLocalBlockStreamAllocator* allocator, bool zeroNewBlocks);

    private:
        std::aligned_storage<256, 16>::type m_streamState;
    };

    class Reader
    {
    public:
        void setToRange(const Range* range);

        const Block* m_currentBlock;
        const unsigned char* m_currentPtr;
        int m_numElementsRemaining;
        int m_numElementsInBlock;

    protected:
        const void* advanceToNewBlock();

    public:
        const void* advanceAndAccessNext(int bytes)
        {
            if (--m_numElementsInBlock > 0) {
                const unsigned char* next = bytes + m_currentPtr;
                m_currentPtr = next;
                return next;
            }
            return advanceToNewBlock();
        }
    };

    class Writer
    {
    public:
        Writer() : m_stream(0) {}
        void setToEndOfStream(hkThreadLocalBlockStreamAllocator* allocator, Stream* stream);
        void finalize();

        void* access(int bytes)
        {
            if (m_currentByteOffset + bytes <= Block::DATA_SIZE) {
                return m_currentBlock->m_data + m_currentByteOffset;
            }
            return allocateAndAccessNewBlock();
        }

        void advance(int bytes)
        {
            m_currentByteOffset += bytes;
            ++m_numElementsInBlock;
        }

    protected:
        void* allocateAndAccessNewBlock();

        Stream* m_stream;
        Block* m_currentBlock;
        int m_currentByteOffset;
        int m_numElementsInBlock;
        hkThreadLocalBlockStreamAllocator* m_allocator;
        int m_numElements;
    };
};

template <class T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    };
};

class hkThreadLocalBlockStreamAllocator
{
public:
    hkThreadLocalBlockStreamAllocator(hkBlockStreamAllocator* allocator)
    {
        m_allocator = allocator;
        m_numCachedBlocks = 0;
        m_threadId = -1;
    }

    static void* operator new(size_t bytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(bytes));
    }

    static void operator delete(void* memory, size_t bytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(memory, static_cast<int>(bytes));
    }

    hkBlockStreamAllocator* getAllocator() const { return m_allocator; }

private:
    int m_threadId;
    hkBlockStreamAllocator* m_allocator;
    int m_numCachedBlocks;
    hkBlockStreamBase::Block* m_cachedBlocks[8];
};

// src: Reasoned names for the command header and its post-collision dispatch bit.
class __declspec(align(16)) hkCommand
{
public:
    enum DispatchFlags
    {
        DISPATCH_POST_COLLIDE = 1
    };

    unsigned short m_size;
    unsigned char m_dispatchFlags;
};

class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
    hkBlockStream<hkCommand>::Writer m_writer;
};

class hknpCommandGrid
{
public:
    hkArray<hkBlockStreamBase::LinkedRange> m_ranges;
};

class hknpSimulationThreadContext
{
public:
    void resetCommandStreamAndWriter(hkThreadLocalBlockStreamAllocator* allocator,
                                     hkThreadLocalBlockStreamAllocator* tempAllocator);

    std::aligned_storage<0x270, 16>::type m_simulationState;
    hkThreadLocalBlockStreamAllocator* m_blockStreamAllocator;
    hkThreadLocalBlockStreamAllocator* m_tempBlockStreamAllocator;
    std::aligned_storage<0x120, 16>::type m_commandStreamState;
    hkBlockStreamCommandWriter* m_commandWriter;
    std::aligned_storage<0x38, 8>::type m_threadState;
};



class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
public:
    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    hkBlockStream<hkCommand>::Writer* m_commandWriter;
};

class hknpSimulationContext
{
public:
    void dispatchPostCollideCommands(hkPrimaryCommandDispatcher* dispatcher, hknpEventDispatcher* eventDispatcher);
    hknpSimulationThreadContext* getThreadContext();

private:
    hkTaskGraph* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
    hknpSimulationThreadContext m_threadContexts[12];
    hknpCommandGrid m_commandGrid;
    hkBlockStream<hkCommand> m_deferredCommandStream;
    hkThreadLocalBlockStreamAllocator* m_deferredCommandStreamAllocator;
};

void hkPrimaryCommandDispatcher_exec(hkPrimaryCommandDispatcher* dispatcher, const hkCommand& command);

// src: PC_PDB_2019 0x141775310
void hknpSimulationContext::dispatchPostCollideCommands(hkPrimaryCommandDispatcher* dispatcher,
                                                       hknpEventDispatcher* eventDispatcher)
{
    hknpSimulationThreadContext* threadContext = getThreadContext();
    int threadIndex = 0;

    hknpSimulationThreadContext* context = m_threadContexts;
    for (int cpuIndex = 0; cpuIndex < m_numCpuThreads; ++cpuIndex, ++context) {
        context->m_commandWriter->m_writer.finalize();
    }

    if (!m_deferredCommandStreamAllocator) {
        hkBlockStreamAllocator* allocator = threadContext->m_blockStreamAllocator->getAllocator();
        hkThreadLocalBlockStreamAllocator* deferredAllocator = new hkThreadLocalBlockStreamAllocator(allocator);
        m_deferredCommandStreamAllocator = deferredAllocator;
        m_deferredCommandStream.initBlockStream(deferredAllocator, false);
    }

    hkBlockStreamBase::Reader reader;
    hkBlockStream<hkCommand>::Writer deferredCommandWriter;
    deferredCommandWriter.setToEndOfStream(m_deferredCommandStreamAllocator, &m_deferredCommandStream);

    if (eventDispatcher) {
        eventDispatcher->m_commandWriter = &deferredCommandWriter;
    }

    for (int gridIndex = 0; gridIndex < m_commandGrid.m_ranges.getSize(); ++gridIndex) {
        const hkBlockStreamBase::LinkedRange* range = &m_commandGrid.m_ranges[gridIndex];
        if (range->m_numElements != 0) {
            do {
                reader.setToRange(range);
                const hkCommand* command = reinterpret_cast<const hkCommand*>(reader.m_currentPtr);
                while (command) {
                    if (command->m_dispatchFlags & hkCommand::DISPATCH_POST_COLLIDE) {
                        hkPrimaryCommandDispatcher_exec(dispatcher, *command);
                    } else {
                        int bytes = command->m_size;
                        void* destination = deferredCommandWriter.access(bytes);
                        hkString::memCpy16NonEmpty(destination, command, bytes >> 4);
                        deferredCommandWriter.advance(bytes);
                    }

                    command = static_cast<const hkCommand*>(reader.advanceAndAccessNext(command->m_size));
                }
                range = range->m_next;
            } while (range);

            hkBlockStreamBase::LinkedRange& head = m_commandGrid.m_ranges[gridIndex];
            head.m_startBlock = 0;
            head.m_numElements = 0;
            head.m_next = 0;
        }
    }

    deferredCommandWriter.finalize();
    if (eventDispatcher) {
        eventDispatcher->m_commandWriter = 0;
    }

    for (; threadIndex < m_numSpuThreads + m_numCpuThreads; ++threadIndex) {
        m_threadContexts[threadIndex].resetCommandStreamAndWriter(threadContext->m_blockStreamAllocator,
                                                                 threadContext->m_tempBlockStreamAllocator);
    }
}
}   // namespace ns_hknpSimulationContext_dispatchPostCollideCommands

// @f4 0x141775610  Havok/common/base/container/blockstream/hkblockstream.inl:69
namespace ns_hkBlockStream_Writer_write16_hkCommand {
// src: PC_PDB_2019 0x141775610
// Havok's hkBlockStream<T>::Writer::write16: reserves room for the command in the current block (or a new one),
// copies it 16 bytes at a time and advances the writer.


class hkBlockStreamBase
{
public:
    struct Block
    {
        uint8_t m_header[0x20];
        uint8_t m_data[0xfe0];

        void* begin() { return m_data; }
    };

    class Writer
    {
    protected:
        void* allocateAndAccessNewBlock();

    public:
        __forceinline void* reserveBytes(int numBytes)
        {
            if (m_currentByteLocation + numBytes <= 0xfe0)
                return static_cast<uint8_t*>(m_currentBlock->begin()) + m_currentByteLocation;
            return allocateAndAccessNewBlock();
        }

        __forceinline void advance(int numBytes)
        {
            m_currentByteLocation += numBytes;
            m_currentBlockNumElems++;
        }

        void* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
    };
};

__forceinline void memCpy16NonEmpty(void* dst, const void* src, int numQuads)
{
    const __m128* srcQuad = static_cast<const __m128*>(src);
    __m128* dstQuad = static_cast<__m128*>(dst);
    do
    {
        *(dstQuad++) = *(srcQuad++);
    } while (--numQuads > 0);
}

template <class T>
class hkBlockStream : public hkBlockStreamBase
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
        T* write16(const T* data);
    };
};

template <>
hkCommand* hkBlockStream<hkCommand>::Writer::write16(const hkCommand* data)
{
    const int size = data->m_sizePaddedTo16;
    hkCommand* dst = static_cast<hkCommand*>(reserveBytes(size));
    memCpy16NonEmpty(dst, data, size >> 4);
    advance(size);
    return dst;
}
}   // namespace ns_hkBlockStream_Writer_write16_hkCommand

// @f4 0x141775690  Havok/common/base/container/blockstream/hkblockstream.inl:48
namespace ns_hkBlockStream_Writer_write16_hkCommand_int {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;


struct hkUint128
{
    hkUint128& operator=(const hkUint128& o)
    {
        m_quad = o.m_quad;
        return *this;
    }

    __m128 m_quad;
};

namespace hkString
{
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void memCpy16NonEmpty(void* dst, const void* src, int numQuads)
    {
        const hkUint128* __restrict src128 = reinterpret_cast<const hkUint128*>(src);
        hkUint128* __restrict dst128 = reinterpret_cast<hkUint128*>(dst);
        do
        {
            *(dst128++) = *(src128++);
        } while (--numQuads > 0);
    }
}

class hkBlockStreamBase
{
public:
    class Stream;

    struct Block
    {
        enum
        {
            BLOCK_DATA_SIZE = 4064
        };

        void* begin() { return m_data; }

        hkUint32 m_numElementsAndBytesUsed;
        int m_blockIndexInStream;
        Block* m_next;
        hkBlockStreamAllocator* m_allocator;
        Stream* m_blockStream;
        hkUint8 m_data[BLOCK_DATA_SIZE];
    };

    class Writer
    {
    public:
        void* reserveBytes(int numBytes)
        {
            if (m_currentByteLocation + numBytes <= Block::BLOCK_DATA_SIZE)
                return reinterpret_cast<hkUint8*>(m_currentBlock->begin()) + m_currentByteLocation;
            return allocateAndAccessNewBlock();
        }

        void advance(int numBytes)
        {
            m_currentByteLocation += numBytes;
            m_currentBlockNumElems++;
        }

    protected:
        void* allocateAndAccessNewBlock();

    public:
        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        int m_accessSize;
        hkBlockStreamAllocator* m_tlAllocator;
    };
};


template<typename T>
class hkBlockStream : public hkBlockStreamBase
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
        T* write16(const T* __restrict data, int numBytes);
    };
};

// Appends numBytes (a multiple of 16) copied from data and returns where they landed.
// src: PC_PDB_2019 0x141775690
template<typename T>
T* hkBlockStream<T>::Writer::write16(const T* __restrict data, int numBytes)
{
    T* dst = static_cast<T*>(reserveBytes(numBytes));
    hkString::memCpy16NonEmpty(dst, data, numBytes >> 4);
    advance(numBytes);
    return dst;
}

template hkCommand* hkBlockStream<hkCommand>::Writer::write16(const hkCommand* __restrict data, int numBytes);
}   // namespace ns_hkBlockStream_Writer_write16_hkCommand_int
