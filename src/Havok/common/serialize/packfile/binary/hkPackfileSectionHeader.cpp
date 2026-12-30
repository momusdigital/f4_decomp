// Functions of Havok/common/serialize/packfile/binary/hkPackfileSectionHeader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>
#include "havok_base.h"

// @f4 0x1418e1ff0  Havok/common/serialize/packfile/binary/hkPackfileSectionHeader.cpp:36
namespace ns_hkPackfileSectionHeader_getExports {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB 1.10.155 0x1418e1ff0; Havok 2014 SDK hkPackfileSectionHeader.cpp getExports (rebuilt from the listing; no .cpp in the SDK tree)

struct hkResourceExport
{
    const char* name;
    void* data;
};

class hkPackfileSectionHeader
{
public:
    int getExportsSize() const { return m_importsOffset - m_exportsOffset; }
    char pad[0x24];
    hkInt32 m_exportsOffset;  // +0x24
    hkInt32 m_importsOffset;  // +0x28
};

namespace
{
    template <typename T> T extractAndAdvance(const void* p, int& offset);
    const char* extractAndAdvanceString(const void* p, int& offset);
}

void hkPackfileSectionHeader_getExports(const hkPackfileSectionHeader* __restrict self, const void* sectionBegin, hkArray<hkResourceExport, hkContainerHeapAllocator>& exportsOut)
{
    const void* data = hkAddByteOffsetConst(sectionBegin, self->m_exportsOffset);
    for (int i = 0; i < self->getExportsSize(); )
    {
        int off = extractAndAdvance<int>(data, i);
        if (off == -1) break;
        const char* name = extractAndAdvanceString(data, i);
        hkResourceExport& e = exportsOut.expandOne();
        e.name = name;
        e.data = hkAddByteOffset(const_cast<void*>(sectionBegin), off);
    }
}
}   // namespace ns_hkPackfileSectionHeader_getExports

// @f4 0x1418e20d0  Havok/common/serialize/packfile/binary/hkPackfileSectionHeader.cpp:54
namespace ns_hkPackfileSectionHeader_getImports {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PC_PDB_2019 0x1418e20d0
int extractAndAdvance_int(const void*, int&);
namespace hkResource
{
    struct Import
    {
        const char* name;
        void** location;
    };
}

class hkPackfileSectionHeader
{
public:
    int getImportsSize() const { return m_endOffset - m_importsOffset; }  // src: Havok 2014.1 hkPackfileSectionHeader.h:70
    char pad0[0x28];
    hkInt32 m_importsOffset;
    hkInt32 m_endOffset;
};

extern const char* extractAndAdvanceString(const void* p, int& offset);

void hkPackfileSectionHeader_getImports(const hkPackfileSectionHeader* __restrict self, const void* sectionBegin,
    hkArray<hkResource::Import, hkContainerHeapAllocator>& importsOut)
{
    const void* cursor = static_cast<const void*>(
    reinterpret_cast<const char*>(sectionBegin) + self->m_importsOffset);
    for (int offset = 0; offset < self->getImportsSize(); )
    {
        int locationOffset = extractAndAdvance_int(cursor, offset);
        if (locationOffset == -1)
            break;
        const char* __restrict name = extractAndAdvanceString(cursor, offset);
        hkResource::Import& entry = importsOut.expandOne();
        entry.name = name;
        entry.location = static_cast<void**>(hkAddByteOffset(const_cast<void*>(sectionBegin), locationOffset));
    }
}
}   // namespace ns_hkPackfileSectionHeader_getImports

// @f4 0x1418e21b0  Havok/common/serialize/packfile/binary/hkPackfileSectionHeader.cpp:22
namespace ns_extractAndAdvanceString {
struct StringTableEntry
{
    int32_t offset;
};

char* extractAndAdvanceString(char* p, StringTableEntry* off)
{
    int32_t offset = off->offset;
    char* start = p + offset;
    uint32_t length = 0;

    if (*start != 0)
    {
        char* current = start;
        do
        {
            ++current;
            ++length;
        } while (*current != 0);
    }
    ++length;

    while ((length & 3) != 0)
        ++length;

    off->offset = offset + length;
    return start;
}
}   // namespace ns_extractAndAdvanceString

// @f4 0x1418e21f0  Havok/common/base/container/array/hkArrayUtil.inl:15
namespace ns_hkArrayUtil_construct_hkResource_Export {
namespace hkResource {
// src: PC_PDB_2019 (hkResource::Import), 16 bytes
struct Import {
    uint8_t m_data[16];
};
}

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x1418e21f0
template void hkArrayUtil::construct<hkResource::Import>(hkResource::Import* t, int n, hkTrait::TraitBool<false>);
}   // namespace ns_hkArrayUtil_construct_hkResource_Export

// @f4 0x1418e2200  Havok/common/base/container/array/hkArrayUtil.inl:15
void hkArrayUtil_construct_hkResource_Import()
{
}

// @f4 0x1418e2210  Havok/common/serialize/packfile/binary/hkPackfileSectionHeader.cpp:15
namespace ns_extractAndAdvance_int {
// src: PC_PDB_2019 0x1418e2210
//
// Anonymous-namespace helper: point at the next value of the given type in a
// packed buffer, step the running offset past it, and read the value.

namespace
{
	template <class T>
	T extractAndAdvance(const void* p, int& off)
	{
		const T* at = (const T*)((const char*)p + off);
		off += sizeof(T);
		return *at;
	}

	template int extractAndAdvance<int>(const void* a_pData, int& a_off);
}
}   // namespace ns_extractAndAdvance_int

// @f4 0x1418e2220  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkResource_Export_expandOne {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type


// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);


struct hkArrayBase {
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f& hkArrayBase_hkResource_Export_expandOne(hkArrayBase* array, hkMemoryAllocator& alloc)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(alloc, array, sizeof(hkVector4f));
    }
    return array->m_data[array->m_size++];
}
}   // namespace ns_hkArrayBase_hkResource_Export_expandOne

// @f4 0x1418e2270  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkResource_Import_expandOne {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type


// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);


struct hkArrayBase {
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f& hkArrayBase_hkResource_Import_expandOne(hkArrayBase* array, hkMemoryAllocator& alloc)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(alloc, array, sizeof(hkVector4f));
    }
    return array->m_data[array->m_size++];
}
}   // namespace ns_hkArrayBase_hkResource_Import_expandOne

// @f4 0x1418e22c0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkResource_Export_hkContainerHeapAllocator_expandOne {
class hkResource
{
public:
    struct Export
    {
        const char* name;
        void* data;
    };

    struct Import
    {
        const char* name;
        void** location;
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x1418e22c0
template <>
hkResource::Export& hkArray<hkResource::Export, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkResource::Export));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkResource_Export_hkContainerHeapAllocator_expandOne

// @f4 0x1418e2310  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkResource_Import_hkContainerHeapAllocator_expandOne {
class hkResource
{
public:
    struct Export
    {
        const char* name;
        void* data;
    };

    struct Import
    {
        const char* name;
        void** location;
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x1418e2310
template <>
hkResource::Import& hkArray<hkResource::Import, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkResource::Import));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkResource_Import_hkContainerHeapAllocator_expandOne
