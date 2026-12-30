// Functions of Havok/common/base/system/io/util/hkLoadUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "types/hkStreamReader.h"

// @f4 0x141a82420  Havok/common/base/system/io/util/hkLoadUtil.cpp:37
namespace ns_hkLoadUtil_toArray_hkArrayBase {
class hkSeekableStreamReader;

// Havok 2014.1 hkStreamReader.h
class hkStreamReader : public hkReferencedObject
{
public:
	virtual hkBool isOk() const = 0;
	virtual int read(void* buf, int nbytes) = 0;
	virtual int skip(int nbytes);
	virtual int peek(void* buf, int n);
	virtual hkSeekableStreamReader* isSeekTellSupported() { return 0; }
};

class hkSeekableStreamReader : public hkStreamReader
{
public:
	enum SeekWhence { STREAM_SET = 0, STREAM_CUR = 1, STREAM_END = 2 };
	virtual hkResult seek(int offset, SeekWhence whence) = 0;
	virtual int tell() const = 0;
};

// Havok 2014.1 hkFileSystem.h
class hkFileSystem : public hkReferencedObject
{
public:
	enum Result
	{
		RESULT_OK = 0,
		RESULT_ERROR,
		RESULT_NOT_IMPLEMENTED
	};

	enum OpenFlags
	{
		OPEN_BUFFERED = 1,
		OPEN_TRUNCATE = 2,
		OPEN_DEFAULT_READ = OPEN_BUFFERED,
		OPEN_DEFAULT_WRITE = OPEN_BUFFERED | OPEN_TRUNCATE
	};

	struct TimeStamp
	{
		TimeStamp() : m_time(0) {}
		hkUint64 m_time;
	};

	struct Entry
	{
		enum FlagValues
		{
			F_ISFILE = 1,
			F_ISDIR = 2,
			F_ISUNKNOWN = 4
		};
		typedef hkFlags<FlagValues, hkUint32> Flags;

		Entry() : m_fs(0), m_mtime(), m_size(-1), m_flags(0) {}
		hkInt64 getSize() const { return m_size; }

		// Entry::openReader (name not in the symbol map)
		hkRefNew<hkStreamReader> openReader(OpenFlags flags) const;

		hkFileSystem* m_fs;
		hkStringPtr m_path;
		TimeStamp m_mtime;
		hkInt64 m_size;
		Flags m_flags;
	};

	virtual hkRefNew<hkStreamReader> openReader(const char* name, OpenFlags flags = OPEN_DEFAULT_READ) = 0;
	virtual void* openWriter(const char* name, OpenFlags flags = OPEN_DEFAULT_WRITE) = 0;
	virtual Result remove(const char* path);
	virtual Result mkdir(const char* path);
	virtual Result stat(const char* path, Entry& entryOut) = 0;
};

extern hkFileSystem* hkSingleton_hkFileSystem_s_instance;   // hkSingleton<hkFileSystem>::s_instance (static member name not in the symbol map)

// Havok 2014.1 hkLoadUtil.h
class hkLoadUtil
{
public:
	bool toArray(hkArrayBase<char>& out, hkMemoryAllocator& mem);

private:
	const char* m_fileName;
	hkRefPtr<hkStreamReader> m_reader;
};

// src: PC_PDB_2019 0x141a82420
bool hkLoadUtil::toArray(hkArrayBase<char>& out, hkMemoryAllocator& mem)
{
	hkRefPtr<hkStreamReader> sr;
	hkLong pos = -1;
	if (m_fileName)
	{
		hkFileSystem::Entry entry;
		switch (hkSingleton_hkFileSystem_s_instance->stat(m_fileName, entry))
		{
			case hkFileSystem::RESULT_OK:
			{
				sr = entry.openReader(hkFileSystem::OPEN_DEFAULT_READ);
				if (sr == 0)
				{
					return false;
				}
				out._reserve(mem, out.getSize() + int(entry.getSize()));
				break;
			}
			case hkFileSystem::RESULT_ERROR:
			{
				return false;
			}
			case hkFileSystem::RESULT_NOT_IMPLEMENTED:
			{
				sr = hkSingleton_hkFileSystem_s_instance->openReader(m_fileName);
				if (sr == 0)
				{
					return false;
				}
				break;
			}
		}
	}
	else if (m_reader && m_reader->isOk())
	{
		sr = m_reader;
		if (hkSeekableStreamReader* s = sr->isSeekTellSupported())
		{
			pos = s->tell();
		}
	}
	else
	{
		return false;
	}

	char buf[4096];
	bool ok;
	while (1)
	{
		int n = sr->read(buf, sizeof(buf));
		if (n <= 0)
		{
			ok = (n == 0);
			break;
		}
		int oldSize = out.getSize();
		if (out._trySetSize(mem, oldSize + n) != HK_SUCCESS)
		{
			ok = false;
			break;
		}
		hkMemUtil::memCpy(out.begin() + oldSize, buf, n);
	}
	if (pos != -1)
	{
		sr->isSeekTellSupported()->seek(int(pos), hkSeekableStreamReader::STREAM_SET);
	}
	return ok;
}
}   // namespace ns_hkLoadUtil_toArray_hkArrayBase

// @f4 0x141a82710  Havok/common/base/system/io/util/hkLoadUtil.cpp:139
namespace ns_hkLoadUtil_toAllocation {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20

    template <typename TYPE>
    void _bufFree(void* p, int numElem) { bufFree(p, numElem * int(sizeof(TYPE))); }
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    ~hkArray()
    {
        _clearAndDeallocate(Allocator().get(this));
    }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<T>(m_data, getCapacity());
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkMemUtil_memCpy(void* dst, const void* src, int numBytes);



class hkLoadUtil
{
public:
    void* toAllocation(int* sizeOut, hkMemoryAllocator& mem);
    bool hkLoadUtil_toArray_hkContainerTempAllocator(hkArray<char, hkContainerHeapAllocator>& out);      // hkLoadUtil::toArray

    const char* m_fileName;
    hkRefPtr<hkStreamReader> m_reader;
};

namespace hkMemUtil
{
    void memCpy(void* dst, const void* src, int numBytes);
}

// src: PC_PDB_2019 0x141a82710
void* hkLoadUtil::toAllocation(int* sizeOut, hkMemoryAllocator& mem)
{
    hkArray<char, hkContainerHeapAllocator> temp;
    if (hkLoadUtil_toArray_hkContainerTempAllocator(temp))
    {
        *sizeOut = temp.m_size;
        void* p = mem.blockAlloc(temp.m_size);
        hkMemUtil::memCpy(p, temp.m_data, temp.m_size);
        return p;
    }
    return 0;
}
}   // namespace ns_hkLoadUtil_toAllocation

// @f4 0x141a828e0  Havok/common/base/system/io/util/hkLoadUtil.cpp:173
namespace ns_hkLoadUtil_toString_char {
// src: PC_PDB_2019 0x141a828e0

// The byte array and the allocator its destructor releases through are not part of the shared
// headers, so only the shapes this function touches are declared here.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkContainerTempAllocator : public hkMemoryAllocator
{
};

// The temporary allocator singleton the arrays release through.
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

template <typename T>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerTempAllocator_s_alloc;
            allocator.bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
        }
    }

    T* m_data;               // 0x00
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c
};

class hkStreamReader;
class hkLoadUtil
{
public:
    int toString(char* buf, int bufSize);

    const char* m_fileName;  // 0x00
    hkStreamReader* m_reader;          // 0x08
};

namespace hkMemUtil
{
void memCpy(void* dst, const void* src, int numBytes);
}

// Reads the whole file into the given array.
bool hkLoadUtil_toArray_hkContainerTempAllocator(hkLoadUtil* loadUtil, hkArray<char>& contents);

int hkLoadUtil::toString(char* buf, int bufSize)
{
    hkArray<char> temp;
    if (hkLoadUtil_toArray_hkContainerTempAllocator(this, temp))
    {
        int length = bufSize - 1;
        if (temp.m_size < length)
            length = temp.m_size;

        hkMemUtil::memCpy(buf, temp.m_data, length);
        buf[length] = 0;
        return length;
    }
    return 0;
}
}   // namespace ns_hkLoadUtil_toString_char
