// Functions of Havok/common/visualize/hkVersionReporter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "types/hkStreamWriter.h"

// @f4 0x141a783c0  Havok/common/visualize/hkVersionReporter.cpp:123
namespace ns_hkVersionReporter_sendVersionInformation {
// src: PC_PDB_2019 0x141a783c0

class hkStreamWriter;
typedef unsigned char hkUint8;

struct LocalResult
{
    int m_enum;
    LocalResult() {}
    LocalResult& operator=(int e) { m_enum = e; return *this; }
};

struct AllocLike
{
    void* m_vtable;
};

extern "C" AllocLike hkContainerTempAllocator_s_alloc;
extern "C" AllocLike hkContainerHeapAllocator_s_alloc;

typedef void (__fastcall *FreeFn)(void* self, void* p, int nbytes);

struct hkByteArray
{
    hkUint8* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkByteArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    ~hkByteArray()
    {
        int cap = m_capacityAndFlags;
        m_size = 0;
        if (cap >= 0) {
            FreeFn freeFn = (FreeFn)((void**)hkContainerHeapAllocator_s_alloc.m_vtable)[4];
            freeFn(&hkContainerHeapAllocator_s_alloc, m_data, cap & 0x3fffffff);
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    hkUint8* begin() const { return m_data; }
    int getSize() const { return m_size; }
};

struct hkStringBufLocal
{
    char* m_data;
    int m_size;
    int m_capacityAndFlags;
    char m_inline[128];

    hkStringBufLocal()
    {
        m_data = m_inline;
        m_capacityAndFlags = 0x80000080;
        m_size = 1;
        m_inline[0] = 0;
    }

    ~hkStringBufLocal()
    {
        int cap = m_capacityAndFlags;
        m_size = 0;
        if (cap >= 0) {
            FreeFn freeFn = (FreeFn)((void**)hkContainerTempAllocator_s_alloc.m_vtable)[4];
            freeFn(&hkContainerTempAllocator_s_alloc, m_data, cap & 0x3fffffff);
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    int getLength() const { return m_size - 1; }
    const char* cString() const { return m_data; }
};

extern "C" int  hkString_strLen(const char* s);
extern "C" void hkStringBuf_printf(void* self, const char* fmt, ...);
extern "C" void hkOArchive_dtor(void* self);
extern "C" void hkOArchive_write8u(void* self, unsigned char v);
extern "C" void hkOArchive_write16u(void* self, unsigned short v);
extern "C" void hkOArchive_write32(void* self, unsigned int v);
extern "C" int  hkOArchive_writeRaw(void* self, const void* p, int len);
extern "C" void hkDisplaySerializeOStream_ctor_hkStreamWriter(void* self, hkStreamWriter* w);
extern "C" void hkDisplaySerializeOStream_ctor_hkArray(void* self, hkByteArray* buf);

extern "C" int hkVersionReporter_m_protocolVersion;
extern "C" int hkVersionReporter_m_protocolMinimumCompatible;

struct hkDisplaySerializeOStream
{
    void* m_slots[4];
    ~hkDisplaySerializeOStream() { hkOArchive_dtor(this); }
};

LocalResult hkVersionReporter_sendVersionInformation(hkStreamWriter* connection)
{
    hkByteArray rawData;
    hkDisplaySerializeOStream commandStream;
    hkDisplaySerializeOStream_ctor_hkArray(&commandStream, &rawData);

    hkOArchive_write8u(&commandStream, 0x90);
    hkOArchive_write32(&commandStream, hkVersionReporter_m_protocolVersion);
    hkOArchive_write32(&commandStream, hkVersionReporter_m_protocolMinimumCompatible);

    int platformLen = hkString_strLen("PC_64");
    if (platformLen > 0xffff) platformLen = 0xffff;
    hkOArchive_write16u(&commandStream, (unsigned short)platformLen);
    hkOArchive_writeRaw(&commandStream, "PC_64", platformLen);

    hkStringBufLocal compilerInfo;
    hkStringBuf_printf(&compilerInfo, "%s:%i", "MSVC", 1700);
    int compilerLen = compilerInfo.getLength();
    if (compilerLen > 0xffff) compilerLen = 0xffff;
    hkOArchive_write16u(&commandStream, (unsigned short)compilerLen);
    hkOArchive_writeRaw(&commandStream, compilerInfo.cString(), compilerLen);

    hkDisplaySerializeOStream connectionStream;
    hkDisplaySerializeOStream_ctor_hkStreamWriter(&connectionStream, connection);
    hkOArchive_write32(&connectionStream, (unsigned int)rawData.getSize());
    hkOArchive_writeRaw(&connectionStream, rawData.begin(), rawData.getSize());

    LocalResult result;
    result = 0;
    return result;
}
}   // namespace ns_hkVersionReporter_sendVersionInformation

// @f4 0x141a785a0  Havok/common/visualize/hkVersionReporter.cpp:174
namespace ns_hkVersionReporter_sendStructureLayout {

struct hkResult
{
    hkResult(int e = 0) : m_enum(e) {}
    ~hkResult() throw() {}
    int m_enum;
};

class hkOArchive
{
public:
    virtual ~hkOArchive();
    void hkOArchive_write8u(unsigned char value);
    void write32u(unsigned int value);
    char pad08[0x18];
};

class hkDisplaySerializeOStream : public hkOArchive
{
public:
    hkDisplaySerializeOStream(hkStreamWriter* sw);
};

class hkVersionReporter
{
public:
    static hkResult sendStructureLayout(hkStreamWriter* connection);
};

extern unsigned char hkStructureLayout_HostLayoutRules;
extern unsigned char hkStructureLayout_HostLayoutRules_m_littleEndian;
extern unsigned char hkStructureLayout_HostLayoutRules_m_reusePaddingOptimization;
extern unsigned char hkStructureLayout_HostLayoutRules_m_emptyBaseClassOptimization;

// src: PC_PDB_2019 0x141a785a0
hkResult hkVersionReporter::sendStructureLayout(hkStreamWriter* connection)
{
    hkDisplaySerializeOStream commandStream(connection);
    commandStream.write32u(5);
    commandStream.hkOArchive_write8u(0x91);
    commandStream.hkOArchive_write8u(hkStructureLayout_HostLayoutRules);
    commandStream.hkOArchive_write8u(hkStructureLayout_HostLayoutRules_m_littleEndian);
    commandStream.hkOArchive_write8u(hkStructureLayout_HostLayoutRules_m_reusePaddingOptimization);
    commandStream.hkOArchive_write8u(hkStructureLayout_HostLayoutRules_m_emptyBaseClassOptimization);
    return hkResult(0);
}
}   // namespace ns_hkVersionReporter_sendStructureLayout
