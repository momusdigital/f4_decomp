// Functions of Havok/common/base/system/io/oarchive/hkOArchive in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include "havok_base.h"
#include "types/hkClass.h"

// @f4 0x1417c5660  Havok/common/base/system/io/oarchive/hkOArchive.cpp:23
namespace ns_hkOArchive_ctor_char {

class hkStreamReader;

// Havok 2014.1 hkFileSystem.h
class hkFileSystem : public hkReferencedObject
{
public:
    enum OpenFlags
    {
        OPEN_BUFFERED = 1,
        OPEN_TRUNCATE = 2,
        OPEN_DEFAULT_READ = OPEN_BUFFERED,
        OPEN_DEFAULT_WRITE = OPEN_BUFFERED | OPEN_TRUNCATE
    };

    virtual hkRefNew<hkStreamReader> openReader(const char* name, OpenFlags flags = OPEN_DEFAULT_READ) = 0;
    virtual hkRefNew<hkStreamWriter> openWriter(const char* name, OpenFlags flags = OPEN_DEFAULT_WRITE) = 0;
};

extern hkFileSystem* hkSingleton_hkFileSystem_s_instance;   // hkSingleton<hkFileSystem>::s_instance (static member name not in the symbol map)

// Havok 2014.1 hkOArchive.h
class hkOArchive : public hkReferencedObject
{
public:
    hkOArchive(const char* filename, hkBool byteswap);
    virtual ~hkOArchive();

protected:
    hkRefPtr<hkStreamWriter> m_writer;
    hkBool m_byteSwap;
};

// Opens the named file for writing through the file system singleton.
// src: PC_PDB_2019 0x1417c5660
hkOArchive::hkOArchive(const char* filename, hkBool bs)
    : m_byteSwap(bs)
{
    m_writer = hkSingleton_hkFileSystem_s_instance->openWriter(filename);
}
}   // namespace ns_hkOArchive_ctor_char

// @f4 0x1417c5700  Havok/common/base/system/io/oarchive/hkOArchive.cpp:29
namespace ns_hkOArchive_ctor_int {
// Havok classes this constructor uses. The shared headers do not declare them.

typedef short hkInt16;
typedef unsigned short hkUint16;


extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



template <typename T>
class hkRefPtr
{
public:
    hkRefPtr(T* p = 0) : m_p(p)
    {
        if (m_p)
            m_p->addReference();
    }

    ~hkRefPtr()
    {
        if (m_p)
            m_p->removeReference();
    }

    hkRefPtr& operator=(T* p)
    {
        if (m_p)
        {
            if (m_p != p)
                m_p->removeReference();
        }
        m_p = p;
        return *this;
    }

    T* m_p;
};

class hkStreamWriter : public hkReferencedObject
{
public:
    virtual ~hkStreamWriter();
};

class hkBufferedStreamWriter : public hkStreamWriter
{
public:
    hkBufferedStreamWriter(void* mem, int memSize, hkBool memoryIsString);
    virtual ~hkBufferedStreamWriter();

protected:
    hkStreamWriter* m_stream; // 0x10
    char* m_buf;              // 0x18
    int m_bufSize;            // 0x20
    int m_bufCapacity;        // 0x24
    hkBool m_ownBuffer;       // 0x28
};





class hkOArchive : public hkReferencedObject
{
public:
    hkOArchive(void* mem, int memSize, hkBool bs);

private:
    hkRefPtr<hkStreamWriter> m_writer; // 0x10
    hkBool m_byteSwap;                 // 0x18
};


// src: PC_PDB_2019 0x1417c5700
hkOArchive::hkOArchive(void* mem, int memSize, hkBool bs)
    : m_writer(0), m_byteSwap(bs)
{
    hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
    void* buffer = memoryRouter.heap().blockAlloc(sizeof(hkBufferedStreamWriter));

    hkBufferedStreamWriter* writer = 0;
    if (buffer)
        writer = new (buffer) hkBufferedStreamWriter(mem, memSize, false);

    m_writer = writer;
}
}   // namespace ns_hkOArchive_ctor_int

// @f4 0x1417c58a0  Havok/common/base/system/io/oarchive/hkOArchive.cpp:40
class hkOArchive : public hkReferencedObject {
public:
    virtual ~hkOArchive();
    hkRefPtr<hkStreamWriter> m_writer;   // 10
    bool m_byteSwap;                     // 18
};

// src: PC_PDB_2019 0x1417c58a0
hkOArchive::~hkOArchive() {
}
