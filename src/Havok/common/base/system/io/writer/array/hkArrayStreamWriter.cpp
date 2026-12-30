// Functions of Havok/common/base/system/io/writer/array/hkArrayStreamWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include "havok_base.h"
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "shared/HashSlot.h"
#include "shared/HashTable.h"
#include "types/hkStreamReader.h"

// @f4 0x1418e2ac0  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.cpp:27
namespace ns_hkMemoryTrack_dtor {
struct hkMemoryTrack;
struct hkMemoryAllocator;

struct hkMemoryTrack
{
    uint8_t pad0[0x10];
    void* m_sectors_m_data;
    int m_sectors_m_size;
    int m_sectors_m_capacityAndFlags;
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMemoryTrack_clear(void*);

void hkMemoryTrack_dtor(hkMemoryTrack* apArg1)
{
    hkMemoryTrack_clear(apArg1);
    int value2 = apArg1->m_sectors_m_capacityAndFlags;
    apArg1->m_sectors_m_size = 0;
    if (value2 >= 0)
    {
        void* sectors = apArg1->m_sectors_m_data;
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(sectors, (value2 & 0x3fffffff) * 8);
    }
    apArg1->m_sectors_m_capacityAndFlags = 0x80000000;
    (&apArg1->m_sectors_m_data)[0] = 0;
}
}   // namespace ns_hkMemoryTrack_dtor

// @f4 0x1418e2b20  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.cpp:32
namespace ns_hkMemoryTrack_clear {
// Havok 2014.1 hkArrayStreamWriter.h
class hkMemoryTrack
{
public:
	void clear();

	int m_numBytesPerSector;
	int m_numBytesLastSector;
	int m_numBytesRead;
	int m_numSectorsUnloaded;
	hkArray<hkUint8*> m_sectors;
};

// src: PC_PDB_2019 0x1418e2b20
void hkMemoryTrack::clear()
{
	for (int i = 0; i < m_sectors.getSize(); i++)
	{
		hkDeallocateChunk<hkUint8>(m_sectors[i], m_numBytesPerSector, HK_MEMORY_CLASS_ARRAY);
	}
	m_sectors.clearAndDeallocate();
	m_numBytesLastSector = m_numBytesPerSector;
	m_numBytesRead = 0;
	m_numSectorsUnloaded = 0;
}
}   // namespace ns_hkMemoryTrack_clear

// @f4 0x1418e2bf0  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.cpp:44
namespace ns_hkMemoryTrack_write {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// hkMemoryRouter::s_memoryRouter's TLS slot and hkContainerHeapAllocator::s_alloc.
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern char hkContainerHeapAllocator_s_alloc;


struct LocalHkMemoryRouter {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    hkMemoryAllocator* m_heap;
};

// hkArrayUtil::_reserveMore
void hkArrayUtil_reserveMore(void* alloc, void* array, int sizeElem);
// hkString::memCpy
void hkString_memCpy(void* dst, const void* src, int n);

struct hkArrayCharPtr {
    char** m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(char* const& e)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(char*));
        m_data[m_size++] = e;
    }
};

class hkMemoryTrack {
public:
    void write(const void* data, int numBytes);

    int m_numBytesPerBlock;
    int m_numBytesLastBlock;
    uint64_t unk08;
    hkArrayCharPtr m_blocks;
};

// src: PC_PDB_2019 0x1418e2bf0
void hkMemoryTrack::write(const void* data, int numBytes)
{
    const char* cur = static_cast<const char*>(data);
    int bufIndex = m_blocks.m_size - 1;
    while (numBytes > 0)
    {
        int blockSize = m_numBytesPerBlock;
        int space = blockSize - m_numBytesLastBlock;
        if (space == 0)
        {
            LocalHkMemoryRouter* router = static_cast<LocalHkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            char* block = static_cast<char*>(router->m_heap->blockAlloc(blockSize));
            m_blocks.pushBack(block);
            space = m_numBytesPerBlock;
            m_numBytesLastBlock = 0;
            bufIndex++;
        }
        char* dst = m_blocks.m_data[bufIndex] + m_numBytesLastBlock;
        if (numBytes > space)
        {
            hkString_memCpy(dst, cur, space);
            numBytes -= space;
            cur += space;
            m_numBytesLastBlock = m_numBytesPerBlock;
        }
        else
        {
            hkString_memCpy(dst, cur, numBytes);
            m_numBytesLastBlock += numBytes;
            break;
        }
    }
}
}   // namespace ns_hkMemoryTrack_write

// @f4 0x1418e2d00  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.cpp:127
namespace ns_hkMemoryTrack_unloadReadSectors {
class hkMemoryTrack
{
public:
    int m_numBytesPerSector;
    int m_numBytesLastSector;
    int m_numBytesRead;
    int m_numSectorsUnloaded;
    hkArray<unsigned char*, hkContainerHeapAllocator> m_sectors;

    void unloadReadSectors();
};

// src: PC_PDB_2019 0x1418e2d00
void hkMemoryTrack::unloadReadSectors()
{
    int count = (m_numBytesRead - m_numBytesPerSector * m_numSectorsUnloaded) / m_numBytesPerSector;
    for (int i = 0; i < count; ++i)
    {
        int sectorSize = m_numBytesPerSector;
        unsigned char* sector = m_sectors[0];
        hkMemoryRouter::getInstance().heap().blockFree(sector, sectorSize);
        m_sectors.removeAtAndCopy(0);
        m_numSectorsUnloaded++;
    }
}
}   // namespace ns_hkMemoryTrack_unloadReadSectors

// @f4 0x1418e2dc0  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.cpp:76
namespace ns_hkMemoryTrack_appendByMove {
// src: PC_PDB_2019 0x1418e2dc0

extern "C" {
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern uint32_t hkMemoryRouter_s_memoryRouter;
}

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    inline void clearAndDeallocate() {
        int cap = m_capacityAndFlags;
        m_size = 0;
        if (cap >= 0) {
            hkMemoryAllocator& alloc = hkContainerHeapAllocator_s_alloc;
            alloc.bufFree(m_data, (cap & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

class hkMemoryTrack {
public:
    void write(const void* data, int numBytes);
    void clear();
    void appendByMove(hkMemoryTrack* other);

    int m_sectorSize;
    int m_curOffset;
    void* m_unk08;
    hkArray<void*> m_sectors;
};

void hkMemoryTrack::appendByMove(hkMemoryTrack* other) {
    int numSectors = other->m_sectors.m_size;
    for (int i = 0; i < numSectors - 1; ++i) {
        void* sec = other->m_sectors.m_data[i];
        write(sec, other->m_sectorSize);
        int sectorSize = other->m_sectorSize;
        void** tls = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ((hkMemoryAllocator*)tls[11])->blockFree(sec, sectorSize);
    }
    if (numSectors != 0) {
        void* lastSec = other->m_sectors.m_data[numSectors - 1];
        write(lastSec, other->m_curOffset);
        int sectorSize = other->m_sectorSize;
        void** tls = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ((hkMemoryAllocator*)tls[11])->blockFree(lastSec, sectorSize);
    }
    other->m_sectors.clearAndDeallocate();
    other->clear();
}
}   // namespace ns_hkMemoryTrack_appendByMove

// @f4 0x1418e2ef0  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.cpp:96
namespace ns_hkMemoryTrack_read {
// Havok 2014.1 hkArrayStreamWriter.h
class hkMemoryTrack
{
public:
	void read(void* data, int numBytes);

	int m_numBytesPerSector;
	int m_numBytesLastSector;
	int m_numBytesRead;
	int m_numSectorsUnloaded;
	hkArray<hkUint8*> m_sectors;
};

void hkString_memCpy(void* dst, const void* src, int n);

// src: PC_PDB_2019 0x1418e2ef0
void hkMemoryTrack::read(void* data, int numBytes)
{
	int sectorIndex = m_numBytesRead / m_numBytesPerSector - m_numSectorsUnloaded;
	int offset = m_numBytesRead - (sectorIndex + m_numSectorsUnloaded) * m_numBytesPerSector;
	while (numBytes > 0)
	{
		int sectorSize = (sectorIndex < m_sectors.getSize() - 1) ? m_numBytesPerSector : m_numBytesLastSector;
		int numAvailable = sectorSize - offset;
		const hkUint8* src = m_sectors[sectorIndex] + offset;
		if (numBytes <= numAvailable)
		{
			hkString_memCpy(data, src, numBytes);
			m_numBytesRead += numBytes;
			return;
		}
		hkString_memCpy(data, src, numAvailable);
		m_numBytesRead += numAvailable;
		numBytes -= numAvailable;
		data = static_cast<hkUint8*>(data) + numAvailable;
		sectorIndex++;
		offset = 0;
	}
}
}   // namespace ns_hkMemoryTrack_read

// @f4 0x1418e2fb0  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.cpp:139
namespace ns_hkMemoryTrackStreamWriter_clear {
struct hkMemoryTrackStreamWriter;

class hkMemoryTrack;
struct hkMemoryTrackStreamWriter
{
    uint8_t pad0[0x10];
    hkMemoryTrack* m_track; // +0x10
};

void hkMemoryTrack_clear(void*);

void hkMemoryTrackStreamWriter_clear(hkMemoryTrackStreamWriter* apArg1)
{
    hkMemoryTrack_clear(apArg1->m_track);
}
}   // namespace ns_hkMemoryTrackStreamWriter_clear

// @f4 0x1418e2fc0  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.cpp:144
namespace ns_hkMemoryTrackStreamWriter_write {
struct hkMemoryTrackStreamWriter;

class hkMemoryTrack;
struct hkMemoryTrackStreamWriter
{
    uint8_t pad0[0x10];
    hkMemoryTrack* m_track; // +0x10
};

void hkMemoryTrack_write(void*, void*, int);

int hkMemoryTrackStreamWriter_write(hkMemoryTrackStreamWriter* apArg1, void* mem, int size)
{
    hkMemoryTrack_write(apArg1->m_track, mem, size);
    return size;
}
}   // namespace ns_hkMemoryTrackStreamWriter_write

// @f4 0x1418e2fe0  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.cpp:182
namespace ns_hkMemoryTrackStreamReader_ctor {
struct hkMemoryTrackStreamReader;

class hkMemoryTrack;
struct hkMemoryTrackStreamReader
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    void* m_track; // +0x10
    unsigned int m_overflowOffset; // +0x18
    int m_memType; // +0x1c
    unsigned char m_unloadSectorsAfterRead; // +0x20
};

extern unsigned char hkMemoryTrackStreamReader_vftable[];

hkMemoryTrackStreamReader* hkMemoryTrackStreamReader_ctor(hkMemoryTrackStreamReader* apArg1, void* track, int t, bool unloadSectorsAfterRead)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m_memType = t;
    apArg1->m0 = hkMemoryTrackStreamReader_vftable;
    apArg1->m_track = track;
    apArg1->m_overflowOffset = 0xffffffff;
    apArg1->m_unloadSectorsAfterRead = unloadSectorsAfterRead;
    return apArg1;
}
}   // namespace ns_hkMemoryTrackStreamReader_ctor

// @f4 0x1418e3010  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.cpp:190
namespace ns_hkMemoryTrackStreamReader_dtor {
struct hkMemoryTrackStreamReader;
struct Object2;
struct hkMemoryAllocator;

class hkMemoryTrack;
struct hkMemoryTrackStreamReader
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    hkMemoryTrack* m_track; // +0x10
    uint8_t pad18[0x4];
    int m_memType; // +0x1c
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkMemoryTrackStreamReader_vftable[];
void hkMemoryTrack_dtor(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkMemoryTrackStreamReader_dtor(hkMemoryTrackStreamReader* apArg1)
{
    apArg1->m0 = hkMemoryTrackStreamReader_vftable;
    if (apArg1->m_memType == 1)
    {
        if (apArg1->m_track != 0)
        {
            void* value = apArg1->m_track;
            hkMemoryTrack_dtor(apArg1->m_track);
            TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->blockFree(value, 0x20);
            apArg1->m0 = hkBaseObject_vftable;
            return hkBaseObject_vftable;
        }
        apArg1->m0 = hkBaseObject_vftable;
        return hkBaseObject_vftable;
    }
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkMemoryTrackStreamReader_dtor

// @f4 0x1418e30a0  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.cpp:198
namespace ns_hkMemoryTrackStreamReader_read {
// src: PC_PDB_2019 0x1418e2ef0
class hkMemoryTrack
{
public:
    void read(void* buf, int nbytes);
    void unloadReadSectors();
    void clear();

    int getSize() const
    {
        return (m_numUnloadedSectors - 1 + m_sectors.getSize()) * m_sectorSize + m_lastSectorSize;
    }

    int getAvailable() const
    {
        return getSize() - m_readOffset;
    }

    int getReadOffset() const
    {
        return m_readOffset;
    }

private:
    // src: reasoned from the track size and read position
    int m_sectorSize;
    int m_lastSectorSize;
    int m_readOffset;
    int m_numUnloadedSectors;
    hkArray<unsigned char*> m_sectors;
};

// src: RTTI and stream reader virtual methods
class hkStreamReader : public hkReferencedObject
{
public:
    virtual hkBool isOk() const = 0;
    virtual int read(void* buf, int nbytes) = 0;
};

// src: PC_PDB_2019 0x1418e30a0
class hkMemoryTrackStreamReader : public hkStreamReader
{
public:
    virtual hkBool isOk() const;
    virtual int read(void* buf, int nbytes);

private:
    enum MemoryType : int;
    const hkMemoryTrack* m_track;
    int m_overflowOffset;
    MemoryType m_memType;
    bool m_unloadSectorsAfterRead;
};

// src: PC_PDB_2019 0x1418e30a0
int hkMemoryTrackStreamReader::read(void* buf, int nbytes)
{
    if (isOk()) {
        const int bytesRead = hkMath::min2(nbytes, m_track->getAvailable());
        if (nbytes > m_track->getAvailable()) {
            m_overflowOffset = m_track->getReadOffset() + nbytes;
            return 0;
        }

        const_cast<hkMemoryTrack*>(m_track)->read(buf, bytesRead);
        if (m_unloadSectorsAfterRead) {
            const_cast<hkMemoryTrack*>(m_track)->unloadReadSectors();
            if (m_track->getReadOffset() == m_track->getSize()) {
                const_cast<hkMemoryTrack*>(m_track)->clear();
                m_overflowOffset = -1;
            }
        }

        return bytesRead;
    }

    return 0;
}
}   // namespace ns_hkMemoryTrackStreamReader_read

// @f4 0x1418e3190  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.cpp:233
struct Obj
{
    int hkMemoryTrackStreamReader_skip();
};

int Obj::hkMemoryTrackStreamReader_skip()
{
    return 0;
}

// @f4 0x1418e31a0  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.cpp:152
namespace ns_hkArrayStreamWriter_clear {

struct ByteBuffer
{
    uint8_t* data;
    uint32_t length;
    uint32_t capacity;
};

struct Slot
{
    uint32_t value;
};

struct hkArrayStreamWriter
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    ByteBuffer* buffer;
    void* key;
    uint32_t unk20;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

void hkArrayStreamWriter_clear(hkArrayStreamWriter* owner)
{
    owner->buffer->length = 0;
    owner->unk20 = 0;

    int wanted = owner->buffer->length + 1;
    int count = owner->buffer->capacity & 0x3fffffff;
    if (count < wanted)
    {
        int doubled = count * 2;
        if (wanted < doubled)
            wanted = doubled;
        Slot slot;
        hkArrayUtil_reserve((HashSlot*)&slot, owner->key, (HashTable*)owner->buffer, wanted, 1);
    }

    owner->buffer->data[(int64_t)(int32_t)owner->buffer->length] = 0;
}
}   // namespace ns_hkArrayStreamWriter_clear

// @f4 0x1418e3210  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.cpp:159
namespace ns_hkArrayStreamWriter_write {
struct hkMemoryAllocator;

struct hkArrayBaseChar
{
    char* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkResult_8e3210
{
    int m_value;
};

extern "C" hkResult_8e3210 hkArrayUtil_reserve(hkResult_8e3210* result, hkMemoryAllocator* allocator, void** data, int capacity,
                                  int elementSize);
extern "C" void hkString_memCpy(void* dst, const void* src, int size);

class hkArrayStreamWriter
{
public:
    virtual int write(void const* mem, int size);

    uint8_t pad8[0x8];
    hkArrayBaseChar* m_arr;
    hkMemoryAllocator* m_allocator;
    int m_offset;
    int m_ownerShip;
};

// src: PC_PDB_2019 0x1418e3210
int hkArrayStreamWriter::write(void const* mem, int size)
{
    hkArrayBaseChar* arr = m_arr;
    int oldSize = arr->m_size;
    int available = oldSize - m_offset;
    int newSize;

    if (size > available)
    {
        newSize = oldSize - available + size;
        int capacity = arr->m_capacityAndFlags & 0x3fffffff;
        int required = newSize + 1;
        if (capacity < required)
        {
            int doubled = capacity + capacity;
            if (required < doubled)
                required = doubled;
            hkResult_8e3210 result;
            hkArrayUtil_reserve(&result, m_allocator, (void**)&arr->m_data, required, 1);
        }
        m_arr->m_size = newSize;
        m_arr->m_data[newSize] = 0;
    }
    else
    {
        newSize = oldSize;
        if ((arr->m_capacityAndFlags & 0x3fffffff) > newSize)
            arr->m_data[newSize] = 0;
    }

    hkString_memCpy(&m_arr->m_data[m_offset], mem, size);
    m_offset += size;
    return size;
}
}   // namespace ns_hkArrayStreamWriter_write

// @f4 0x1418e32e0  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.cpp:239




template <class T>
inline void constructWithCopy(T* p, int n, const T& fill)
{
    for (int i = 0; i < n; ++i)
        p[i] = fill;
}



// src: PC_PDB_2019 0x1418e32e0
class hkArrayStreamWriter : public hkStreamWriter
{
public:
    virtual hkResult seek(int offset, SeekWhence whence);

    hkArrayBase<char>* m_arr;           // 10
    hkMemoryAllocator* m_allocator;     // 18
    int m_offset;                       // 20
    int m_ownerShip;                    // 24
};

// src: PC_PDB_2019 0x1418e32e0
hkResult hkArrayStreamWriter::seek(int offset, SeekWhence whence)
{
    int absOffset = m_offset;
    switch (whence)
    {
        case STREAM_SET:
            absOffset = offset;
            break;
        case STREAM_CUR:
            absOffset = m_offset + offset;
            break;
        case STREAM_END:
            absOffset = m_arr->getSize() - offset;
            break;
        default:
            break;
    }

    if (absOffset >= 0)
    {
        if (absOffset > m_arr->getSize())
        {
            m_arr->_setSize(*m_allocator, absOffset + 1, 0);
            m_arr->setSizeUnchecked(absOffset);
        }
        m_offset = absOffset;
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

// @f4 0x1418e3420  Havok/common/base/memory/router/hkMemoryRouter.h:320
namespace ns_hkAllocateChunk_unsigned_char {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkAllocateChunk_unsigned_char(uint32_t numberOfObjects)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(numberOfObjects));
  return;
}
}   // namespace ns_hkAllocateChunk_unsigned_char

// @f4 0x1418e3450  Havok/common/base/memory/router/hkMemoryRouter.h:327
namespace ns_hkDeallocateChunk_unsigned_char {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkDeallocateChunk_unsigned_char(uint64_t ptr,uint32_t numberOfObjects)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(ptr), (uint64_t)(numberOfObjects));
  return;
}
}   // namespace ns_hkDeallocateChunk_unsigned_char

// @f4 0x1418e34d0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_dtor_hkArrayStreamWriter {
// src: PC_PDB_2019 0x140060630 (twin 0x1418e34d0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_dtor_hkArrayStreamWriter

// @f4 0x1418e3540  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.h:141
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkMemoryTrackStreamReader_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418e35a0
namespace ns_hkMemoryTrackStreamReader_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryTrackStreamReader_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkMemoryTrackStreamReader_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkMemoryTrackStreamReader_scalar_deleting_dtor

// @f4 0x1418e3600  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_unsigned_char_clearAndDeallocate_hkArrayStreamWriter {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_unsigned_char_clearAndDeallocate_hkArrayStreamWriter(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_unsigned_char_clearAndDeallocate_hkArrayStreamWriter

// @f4 0x1418e3660  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_unsigned_char_pushBack_hkArrayStreamWriter {

// src: PC_PDB_2019 (hkArrayUtil::_reserveMore)
struct hkArrayUtil
{
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// Copy-constructs n elements in place (Havok's hkArrayUtil::construct).
template <class T>
inline void hkConstructElements(T* p, int n, const T& t)
{
	for (int i = 0; i < n; ++i)
		p[i] = t;
}

// src: PC_PDB_2019 (hkArrayBase<T>: data, size, capacity and flags)
template <class T>
class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3fffffff };

	void _pushBack(hkMemoryAllocator& alloc, const T& e);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1418e3660
template <class T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	hkConstructElements(m_data + m_size, 1, t);
	m_size++;
}

template void hkArrayBase<unsigned char*>::_pushBack(hkMemoryAllocator& alloc, unsigned char* const& e);
}   // namespace ns_hkArrayBase_unsigned_char_pushBack_hkArrayStreamWriter

// @f4 0x1418e36c0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_clearAndDeallocate_hkArrayStreamWriter {
// src: PC_PDB_2019 0x140060630 (twin 0x1418e36c0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_clearAndDeallocate_hkArrayStreamWriter

// @f4 0x1418e3780  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.h:163
namespace ns_hkMemoryTrackStreamReader_isOk {

struct hkMemoryTrack {
    int m_scale;
    int m_bias;
    int m_reserved08;
    int m_count;
    int m_reserved10;
    int m_reserved14;
    int m_extent;
};


class hkMemoryTrackStreamReader : public hkStreamReader {
public:
    enum MemoryType : int {
        MEMORY_TYPE_NONE = 0
    };

    virtual hkBool isOk() const;

    const hkMemoryTrack* m_track;
    int m_overflowOffset;
    MemoryType m_memType;
    bool m_unloadSectorsAfterRead;
};

// src: PC_PDB_2019 0x1418e3780
hkBool hkMemoryTrackStreamReader::isOk() const {
    const hkMemoryTrack* track = m_track;
    int end = (track->m_count - 1 + track->m_extent) * track->m_scale + track->m_bias;
    return hkBool(end > m_overflowOffset);
}
}   // namespace ns_hkMemoryTrackStreamReader_isOk

// @f4 0x1418e37b0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_pushBack_hkArrayStreamWriter {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_pushBack_hkArrayStreamWriter

// @f4 0x142ae3010  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.cpp:15
extern unsigned char hkArrayStreamWriterClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkArrayStreamWriterClass()
{
    hkClass_ctor(hkArrayStreamWriterClass, "hkArrayStreamWriter", 0, 40, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
