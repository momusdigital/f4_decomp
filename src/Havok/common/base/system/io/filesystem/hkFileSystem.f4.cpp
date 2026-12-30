// Functions of Havok/common/base/system/io/filesystem/hkFileSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkStreamReader.h"

// @f4 0x1416de5a0  Havok/common/base/system/io/filesystem/hkFileSystem.cpp:91
namespace ns_hkFileSystem_Iterator_ctor {
// Havok: starts a directory walk at one folder, keeping the file system alive while the iterator exists.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;







// src: Havok (class name)
template <class TYPE>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}

    hkRefPtr(TYPE* e)
    {
        if (e) {
            e->addReference();
        }
        m_pntr = e;
    }

    TYPE* m_pntr;  // src: Havok
};

// src: Havok (class name)
class hkFileSystem : public hkReferencedObject {
public:
    // src: Havok (class name)
    struct TimeStamp {
        TimeStamp() : m_time(0) {}

        uint64_t m_time;  // src: Havok
    };

    // src: Havok (class name)
    struct Entry {
        Entry() : m_fs(0), m_size(-1), m_flags(0) {}

        hkFileSystem* m_fs;   // src: Havok
        hkStringPtr m_path;   // src: Havok
        TimeStamp m_mtime;    // src: Havok
        int64_t m_size;       // src: Havok
        uint32_t m_flags;     // src: Havok
    };

    // src: Havok (class name)
    class Iterator {
    public:
        // src: PC_PDB_2019 0x1416de5a0
        Iterator(hkFileSystem* fs, const char* top, const char* wildcard);

        // src: RTTI (class name)
        struct Impl;

        hkRefPtr<hkFileSystem> m_fs;      // src: Havok
        const char* m_wildcard;           // src: Havok
        hkRefPtr<Impl> m_impl;            // src: Havok
        Entry m_entry;                    // src: Havok
        hkArray<hkStringPtr> m_todo;      // src: Havok
    };
};

// src: PC_PDB_2019 0x1416de5a0
hkFileSystem::Iterator::Iterator(hkFileSystem* fs, const char* top, const char* wildcard)
    : m_fs(fs), m_wildcard(wildcard)
{
    m_todo.pushBack(top);
}
}   // namespace ns_hkFileSystem_Iterator_ctor

// @f4 0x1416de830  Havok/common/base/system/io/filesystem/hkFileSystem.cpp:79
namespace ns_hkFileSystem_listDirectory {
struct Item8;
struct LocalObject;

struct Iterator;
struct Object;
struct Record;

void hkFileSystem_Iterator_ctor(Iterator* iterator, void* source, void* extra, int zero);
bool hkFileSystem_Iterator_advance(Iterator* iterator);
void hkFileSystem_Iterator_dtor(Iterator* iterator);
void hkArrayUtil_reserveMore(void*,LocalObject*,int32_t);
void hkStringPtr_ctor_2(Item8*,void*);

struct Iterator {
    uint64_t m_fs;
    uint64_t m_wildcard;
    uint64_t m_impl;
    uint64_t m_entry_m_fs;
    void* m_entry_m_path;
    uint64_t m_entry_m_mtime;
    uint64_t m_entry_m_size;
    uint32_t m_entry_m_flags;
    uint64_t m_todo_m_data;
    uint64_t unk48;

    ~Iterator() { hkFileSystem_Iterator_dtor(this); }
};

struct Record {
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct Object {
    Record* items;
    int32_t count;
    int32_t capacityAndFlags;
    void* source;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

uint32_t* hkFileSystem_listDirectory(void* source, uint32_t* result, void* basePath, Object* listingOut)
{
    Iterator iter;
    hkFileSystem_Iterator_ctor(&iter, source, basePath, 0);
    listingOut->source = source;

    while (hkFileSystem_Iterator_advance(&iter)) {
        if (listingOut->count == (listingOut->capacityAndFlags & 0x3FFFFFFF))
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (LocalObject*)listingOut, 0x28);

        Record* item = &listingOut->items[listingOut->count];
        if (item != 0) {
            item->unk00 = iter.m_entry_m_fs;
            hkStringPtr_ctor_2((Item8*)&item->unk08, &iter.m_entry_m_path);
            item->unk10 = iter.m_entry_m_mtime;
            item->unk18 = iter.m_entry_m_size;
            item->unk20 = iter.m_entry_m_flags;
        }
        ++listingOut->count;
    }

    *result = 0;
    return result;
}
}   // namespace ns_hkFileSystem_listDirectory

// @f4 0x1416de920  Havok/common/base/system/io/filesystem/hkFileSystem.cpp:140
namespace ns_hkFileSystem_handleFlags_hkStreamReader {

// src: PC_PDB_2019 (hkBufferedStreamReader)
class hkBufferedStreamReader : public hkStreamReader
{
public:
    hkBufferedStreamReader(hkStreamReader* s, int bufSize);

    hkStreamReader* m_stream;   // 10
    char* m_buf;                // 18
    int m_current;              // 20
    int m_size;                 // 24
    int m_capacity;             // 28
    int m_markPos;              // 2c
    int m_markLimit;            // 30
};

// src: PC_PDB_2019 (hkFileSystem)
class hkFileSystem : public hkReferencedObject
{
public:
    enum OpenFlags
    {
        OPEN_BUFFERED = 1
    };

protected:
    hkStreamReader* _handleFlags(hkStreamReader* sr, OpenFlags flags);
};

// src: PC_PDB_2019 0x1416de920
hkStreamReader* hkFileSystem::_handleFlags(hkStreamReader* sr, OpenFlags flags)
{
    if (sr && (flags & OPEN_BUFFERED))
    {
        hkStreamReader* buffered = new hkBufferedStreamReader(sr, 0x4000);
        sr->removeReference();
        sr = buffered;
    }
    return sr;
}
}   // namespace ns_hkFileSystem_handleFlags_hkStreamReader

// @f4 0x1416de9c0  Havok/common/base/system/io/filesystem/hkFileSystem.cpp:155
namespace ns_hkFileSystem_handleFlags_hkStreamWriter {

// Havok 2014.1 hkBufferedStreamWriter.h
class hkBufferedStreamWriter : public hkStreamWriter
{
public:
    hkBufferedStreamWriter(hkStreamWriter* s, int bufSize = 4096);
    ~hkBufferedStreamWriter();
    virtual int write(const void* buf, int nbytes);
    virtual void flush();
    virtual hkBool isOk() const;
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int offset, SeekWhence whence);
    virtual int tell() const;
    virtual hkBool isBuffered() const;

protected:
    hkStreamWriter* m_stream;
    char* m_buf;
    int m_bufSize;
    int m_bufCapacity;
    hkBool m_ownBuffer;
};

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

protected:
    hkStreamReader* _handleFlags(hkStreamReader* sr, OpenFlags flags);
    hkStreamWriter* _handleFlags(hkStreamWriter* sw, OpenFlags flags);
};

// Wraps the writer in a buffered writer when OPEN_BUFFERED is set.
// src: PC_PDB_2019 0x1416de9c0
hkStreamWriter* hkFileSystem::_handleFlags(hkStreamWriter* sw, OpenFlags flags)
{
    if (sw && (flags & OPEN_BUFFERED))
    {
        hkStreamWriter* buffered = new hkBufferedStreamWriter(sw);
        sw->removeReference();
        sw = buffered;
    }
    return sw;
}
}   // namespace ns_hkFileSystem_handleFlags_hkStreamWriter

// @f4 0x1416dea60  Havok/common/base/container/array/hkArrayUtil.inl:33
namespace ns_hkArrayUtil_constructWithCopy_hkFileSystem_Entry {
// hkArrayUtil::constructWithCopy<hkFileSystem::Entry>: copy-constructs n entries from one.
// src: symbol map (signature from the claim; the specialisation for non-POD types)


class hkFileSystem
{
public:
    struct Entry
    {
        hkFileSystem* m_fs;
        hkStringPtr m_path;
        int64_t m_mtime;
        int64_t m_size;
        int m_flags;
    };
};

namespace hkTrait
{
    template <int VALUE>
    struct TraitBool
    {
    };
}

class hkArrayUtil
{
public:
    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TraitBool<0>);
};

template <>
void hkArrayUtil::constructWithCopy<hkFileSystem::Entry>(hkFileSystem::Entry* t, int n,
                                                          const hkFileSystem::Entry& tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkFileSystem::Entry(tcopy);
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkFileSystem_Entry
