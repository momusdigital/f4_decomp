// Functions of Havok/common/serialize/util/xml/hkParserBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "fields/hkParserBuffer.h"
#include "types/hkStreamReader.h"

// @f4 0x1419419e0  Havok/common/serialize/util/xml/hkParserBuffer.cpp:35
namespace ns_hkParserBuffer_dtor {
struct hkParserBuffer;
struct hkMemoryAllocator;

struct hkParserBuffer
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m_buffer_m_data; // +0x20
    int m_buffer_m_size; // +0x28
    int m_buffer_m_capacityAndFlags; // +0x2c
    hkStreamReader* m_reader; // +0x30
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkParserBuffer_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkParserBuffer_dtor(hkParserBuffer* apArg1)
{
    apArg1->m0 = hkParserBuffer_vftable;
    HkRemoveReference(apArg1->m_reader);
    int value = apArg1->m_buffer_m_capacityAndFlags;
    apArg1->m_buffer_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_buffer_m_data, value & 0x3fffffff);
    }
    apArg1->m_buffer_m_data = 0;
    apArg1->m_buffer_m_capacityAndFlags = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkParserBuffer_dtor

// @f4 0x141941a90  Havok/common/serialize/util/xml/hkParserBuffer.cpp:155
uint32_t hkString_strLen(void* arg);

void hkParserBuffer_match_int(void* self, void* data, void* context, uint32_t value);

void* hkParserBuffer_match(void* self, void* data, void* context)
{
    uint32_t value = hkString_strLen(context);
    hkParserBuffer_match_int(self, data, context, value);
    return data;
}

// @f4 0x141941ae0  Havok/common/serialize/util/xml/hkParserBuffer.cpp:160
namespace ns_hkParserBuffer_matchAndConsume {
class hkStreamReader;

// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:
		hkBool matchAndConsume(const char* text);
		hkBool match(const char* text, int len);
		inline void advance(int numChars = 1);
		__forceinline int getPostSize() const { return int(m_buffer.end() - m_pos); }

	protected:
		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
		hkStreamReader* m_reader;
		int m_row;
		int m_col;
};

// Havok 2014.1 hkParserBuffer.inl
void hkParserBuffer::advance(int numChars)
{
	int postSize = getPostSize();
	if (numChars <= postSize)
	{
		m_pos += numChars;
	}
}

// src: PC_PDB_2019 0x141941ae0
hkBool hkParserBuffer::matchAndConsume(const char* text)
{
	int len = hkString::strLen(text);
	if (match(text, len))
	{
		advance(len);
		return true;
	}
	return false;
}
}   // namespace ns_hkParserBuffer_matchAndConsume

// @f4 0x141941b60  Havok/common/serialize/util/xml/hkParserBuffer.cpp:144
namespace ns_hkParserBuffer_match_int {
class hkStreamReader;

// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:
		hkBool match(const char* text, int len);
		__forceinline int getPostSize() const { return int(m_buffer.end() - m_pos); }
		inline int requirePostSize(int size);
		int read(int size);

	protected:
		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
		hkStreamReader* m_reader;
		int m_row;
		int m_col;
};

// Havok 2014.1 hkParserBuffer.inl
inline int hkParserBuffer::requirePostSize(int size)
{
	int postSize = getPostSize();
	if (size <= postSize)
	{
		return postSize;
	}
	else
	{
		read(size - postSize);
		return getPostSize();
	}
}

// src: PC_PDB_2019 0x141941b60
hkBool hkParserBuffer::match(const char* text, int len)
{
	if (requirePostSize(len) < len)
	{
		return false;
	}
	return hkString::strNcmp(m_pos, text, len) == 0;
}
}   // namespace ns_hkParserBuffer_match_int

// @f4 0x141941c00  Havok/common/serialize/util/xml/hkParserBuffer.cpp:40
namespace ns_hkParserBuffer_read {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator singleton

struct hkResult {
    hkResult(int e = 0) : m_enum(e) {}
    int m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int numElem, int elemSize);
};


template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkResult reserve(int n)
    {
        if (getCapacity() < n) {
            int c = getCapacity() * 2;
            return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, n < c ? c : n, sizeof(T));
        }
        return hkResult(0);
    }
    T* expandBy(int n)
    {
        int oldsize = m_size;
        reserve(m_size + n);
        m_size += n;
        return m_data + oldsize;
    }
};


class hkParserBuffer : public hkReferencedObject {
public:
    int read(int size);

    int m_bufferStart;
    int m_lexemeStart;
    char* m_pos;
    hkArray<char> m_buffer;
    hkStreamReader* m_reader;
    int m_row;
    int m_col;
};

// src: PC_PDB_2019 0x141941c00
int hkParserBuffer::read(int size)
{
    char* oldData = m_buffer.m_data;
    int bufferSize = m_buffer.m_size;
    if (size < 256)
        size = 256;
    char* dst = m_buffer.expandBy(size + 1);
    int nRead = m_reader->read(dst, size);
    m_buffer.m_data[bufferSize + nRead] = 0;
    m_buffer.m_size = bufferSize + nRead;
    if (m_buffer.m_data != oldData)
        m_pos += m_buffer.m_data - oldData;
    return m_buffer.m_size - bufferSize;
}
}   // namespace ns_hkParserBuffer_read

// @f4 0x141941cd0  Havok/common/serialize/util/xml/hkParserBuffer.cpp:75
struct BufferState {
    uint8_t unk00[0x14];
    int32_t offset;
    uint8_t* end;
    uint8_t* base;
    uint8_t unk28[0x10];
    uint32_t lineCount;
    uint32_t linePos;
};

void hkParserBuffer_lexemeCommit(BufferState* state)
{
    uint8_t* end = state->end;
    for (uint8_t* current = state->base + state->offset; current < end; ++current)
    {
        uint8_t c = *current;
        if (c == '\r' || c == '\n')
        {
            ++state->lineCount;
            state->linePos = 0;
        }
    }
    state->offset = static_cast<int32_t>(state->end - state->base);
}

// @f4 0x141941d10  Havok/common/serialize/util/xml/hkParserBuffer.cpp:108
extern void hkString_memMove(uint64_t, uint64_t, uint32_t);

void hkParserBuffer_bufferCommit(int64_t self)
{
  int value1;

  value1 = ((fields::hkParserBuffer *)self)->m_lexemeStart;
  ((fields::hkParserBuffer *)self)->m_bufferStart = value1;
  if (0x400 < value1) {
    hkString_memMove((uint64_t)(*(int64_t *)&((fields::hkParserBuffer *)self)->m_buffer_m_data), (uint64_t)(*(int64_t *)&((fields::hkParserBuffer *)self)->m_buffer_m_data + (int64_t)value1), (uint32_t)(((fields::hkParserBuffer *)self)->m_buffer_m_size - value1));
    value1 = ((fields::hkParserBuffer *)self)->m_buffer_m_size - ((fields::hkParserBuffer *)self)->m_bufferStart;
    ((fields::hkParserBuffer *)self)->m_buffer_m_size = value1;
    *(uint8_t *)((int64_t)value1 + *(int64_t *)&((fields::hkParserBuffer *)self)->m_buffer_m_data) = 0;
    value1 = ((fields::hkParserBuffer *)self)->m_bufferStart;
    *(uint32_t *)&((fields::hkParserBuffer *)self)->m_bufferStart = 0;
    *(int64_t *)&((fields::hkParserBuffer *)self)->m_pos = *(int64_t *)&((fields::hkParserBuffer *)self)->m_pos - (int64_t)value1;
    ((fields::hkParserBuffer *)self)->m_lexemeStart = ((fields::hkParserBuffer *)self)->m_lexemeStart - value1;
  }
  return;
}

// @f4 0x141941d70  Havok/common/serialize/util/xml/hkParserBuffer.h:21
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkParserBuffer_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141941dc0
namespace ns_hkParserBuffer_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkParserBuffer_dtor(void* self);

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
    hkParserBuffer_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkParserBuffer_scalar_deleting_dtor

// @f4 0x141941e50  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_char_hkContainerHeapAllocator_expandBy {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141941e50
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template char* hkArray<char, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_char_hkContainerHeapAllocator_expandBy

// @f4 0x141941ee0  Havok/common/serialize/util/xml/hkParserBuffer.inl:23
namespace ns_hkParserBuffer_requirePostSize {
// src: PC_PDB_2019 0x141941ee0



// The array's data pointer is read first: it holds the pointer at +0x28 and the size at +0x20.
template <class T, class Allocator>
class hkArray {
public:
    int availableFrom(char* pos) const { return m_size + (int)(m_data - pos); }

    int m_size;  // 20
    int m_capacityAndFlags;  // 24
    T* m_data;  // 28
};

class hkStreamReader;

class hkParserBuffer : public hkReferencedObject {
public:
    int requirePostSize(int size);

    int m_bufferStart;
    int m_lexemeStart;
    char* m_pos;
    hkArray<char, hkContainerHeapAllocator> m_buffer;
    hkStreamReader* m_reader;
    int m_row;
    int m_col;
};

// hkParserBuffer::read, the callee at 0x141941c00.
void hkParserBuffer_read(hkParserBuffer* buffer, int size);

int hkParserBuffer::requirePostSize(int size)
{
    int available = m_buffer.availableFrom(m_pos);
    if (size > available)
    {
        hkParserBuffer_read(this, size - available);
        available = m_buffer.availableFrom(m_pos);
    }
    return available;
}
}   // namespace ns_hkParserBuffer_requirePostSize
