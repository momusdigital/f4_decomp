// Functions of Havok/behavior/behavior/classes/reflections/hkbEventPayloadReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"

// @f4 0x141986440  Havok/behavior/behavior/classes/reflections/hkbEventPayloadReflection.cpp:706
namespace ns_getVtablehkbStringEventPayload {
class hkbEventPayload : public hkReferencedObject {
public:
    hkbEventPayload(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
};

class hkbStringEventPayload : public hkbEventPayload {
public:
    hkbStringEventPayload(hkFinishLoadedObjectFlag flag) : hkbEventPayload(flag), m_data(flag) {}
    hkStringPtr m_data;
};

// src: PC_PDB_2019 0x141986440
const void* getVtablehkbStringEventPayload() {
    uint64_t storage[3];
    hkFinishLoadedObjectFlag flag;
    hkbStringEventPayload* u = new (storage) hkbStringEventPayload(flag);
    return *reinterpret_cast<const void* const*>(u);
}
}   // namespace ns_getVtablehkbStringEventPayload

// @f4 0x1419864c0  Havok/behavior/behavior/event/hkbEventPayload.h:140
namespace ns_hkbNamedEventPayload_ctor {
// src: PC_PDB_2019 0x1419864c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkbEventPayload
{
public:
    virtual ~hkbEventPayload();

    uint8_t pad08[0x8];
};


class hkbNamedEventPayload : public hkbEventPayload
{
public:
    hkbNamedEventPayload(hkFinishLoadedObjectFlag);

    hkStringPtr m_name;   // 10
};

hkbNamedEventPayload::hkbNamedEventPayload(hkFinishLoadedObjectFlag flag)
    : m_name(flag)
{
}
}   // namespace ns_hkbNamedEventPayload_ctor

// @f4 0x1419865a0  Havok/behavior/behavior/event/hkbEventPayload.h:119
// src: PC_PDB_2019 0x1419865a0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkbEventPayload
{
public:
    virtual ~hkbEventPayload();

    uint8_t pad08[0x8];
};


class hkbStringEventPayload : public hkbEventPayload
{
public:
    hkbStringEventPayload(hkFinishLoadedObjectFlag);

    hkStringPtr m_data;   // 10
};

hkbStringEventPayload::hkbStringEventPayload(hkFinishLoadedObjectFlag flag)
    : m_data(flag)
{
}

// @f4 0x141986980
namespace ns_hkbNamedEventPayload_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141986980
// hkbNamedEventPayload's scalar deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap heap, using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    hkMemoryAllocator& debug() { return *m_debug; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
    hkMemoryAllocator* m_debug;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}


class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};


class __declspec(novtable) hkbNamedEventPayload : public hkReferencedObject
{
public:
    virtual ~hkbNamedEventPayload() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkbNamedEventPayload) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkbNamedEventPayload_scalar_deleting_dtor(unsigned int auiFlags);

    hkStringPtr m_member10;
};

// The compiler-generated scalar deleting destructor, written out under the placeholder name.
void* hkbNamedEventPayload::hkbNamedEventPayload_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkbNamedEventPayload::~hkbNamedEventPayload();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkbNamedEventPayload_scalar_deleting_dtor

// @f4 0x141986ad0
namespace ns_hkbNamedStringEventPayload_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141986ad0
// hkbNamedStringEventPayload's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap heap, using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    hkMemoryAllocator& debug() { return *m_debug; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
    hkMemoryAllocator* m_debug;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}


class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};


class __declspec(novtable) hkbNamedStringEventPayload : public hkReferencedObject
{
public:
    virtual ~hkbNamedStringEventPayload() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkbNamedStringEventPayload) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkbNamedStringEventPayload_scalar_deleting_dtor(unsigned int auiFlags);

    hkStringPtr m_member10;
    hkStringPtr m_member18;
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkbNamedStringEventPayload::hkbNamedStringEventPayload_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkbNamedStringEventPayload::~hkbNamedStringEventPayload();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkbNamedStringEventPayload_scalar_deleting_dtor
