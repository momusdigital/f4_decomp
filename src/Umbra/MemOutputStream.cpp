// Functions of Umbra/MemOutputStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <new>
#include <intrin.h>
#include <string.h>
#include <cstring>
#include <stdint.h>

// @f4 0x1428f6bd0
namespace ns_Umbra_MemOutputStream_ctor {
// src: PC_PDB_2019 0x1428f6bd0

extern const unsigned char Umbra_MemOutputStream_vftable[];
void* Umbra_getAllocator();

namespace Umbra
{
class OutputStream
{
public:
    OutputStream() {}
    virtual ~OutputStream();
};

class __declspec(novtable) MemOutputStream : public OutputStream
{
public:
    MemOutputStream(OutputStream* s);

    void* stream;
    unsigned __int64 field10;
    unsigned __int64 field18;
};
}

Umbra::MemOutputStream::MemOutputStream(OutputStream* s) : stream(s)
{
    if (!stream)
        stream = Umbra_getAllocator();
    *reinterpret_cast<const void**>(this) = Umbra_MemOutputStream_vftable; // the table is only set once the stream is known
    field10 = 0;
    field18 = 0;
}

}   // namespace ns_Umbra_MemOutputStream_ctor

// @f4 0x1428f6c30
namespace ns_Umbra_MemOutputStream_dtor {
// src: PDB 1.10.155 0x1428f6c30

namespace Umbra
{
	class Allocator
	{
	public:
		virtual ~Allocator() {}
		virtual void* allocate(unsigned __int64 auiSize) = 0;
		virtual void deallocate(void* apPointer) = 0;
	};

	class SystemAllocator : public Allocator
	{
	public:
		virtual void* allocate(unsigned __int64 auiSize);
		virtual void deallocate(void* apPointer);

		int iTlsIndex;
	};

	Allocator* getAllocator();

	class OutputStream
	{
	public:
		OutputStream(Allocator* apAllocator) : pAllocator(apAllocator ? apAllocator : getAllocator()) {}
		virtual ~OutputStream() {}

		Allocator* pAllocator;
	};

	class MemOutputStream : public OutputStream
	{
	public:
		MemOutputStream(Allocator* apAllocator);
		virtual ~MemOutputStream();

		void* pBuffer;
		unsigned __int64 uiSize;
	};

	MemOutputStream::~MemOutputStream()
	{
		if (pBuffer) {
			pAllocator->deallocate(pBuffer);
		}
	}
}
}   // namespace ns_Umbra_MemOutputStream_dtor

// @f4 0x1428f7250
namespace ns_Umbra_MemOutputStream_write {
namespace Umbra
{
    class OutOfMemoryException
    {
    };

    template <class T>
    inline const T& max(const T& a, const T& b)
    {
        return (a >= b) ? a : b;
    }
}

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

class ByteArray
{
public:
    uint64_t pad00;
    Allocator* allocator;
    char* data;
    uint32_t capacity;
    uint32_t size;

    uint32_t Umbra_MemOutputStream_write(const char* source, uint32_t count);
};

uint32_t ByteArray::Umbra_MemOutputStream_write(const char* source, uint32_t count)
{
    uint32_t newSize = size + count;
    uint32_t newCapacity = capacity;
    while (newSize > newCapacity)
        newCapacity = Umbra::max<uint32_t>(64u, newCapacity * 2);
    if (newCapacity != capacity)
    {
        char* newData = (char*)allocator->allocate(newCapacity, 0);
        if (!newData)
            throw Umbra::OutOfMemoryException();
        if (data)
        {
            if (size)
                memcpy(newData, data, size);
            allocator->deallocate(data);
        }
        data = newData;
        capacity = newCapacity;
    }
    memcpy(data + size, source, count);
    size = newSize;
    return count;
}
}   // namespace ns_Umbra_MemOutputStream_write
