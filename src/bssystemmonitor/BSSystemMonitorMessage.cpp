// Functions of bssystemmonitor/BSSystemMonitorMessage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include <algorithm>
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14292a150  bssystemmonitor/BSSystemMonitorMessage.cpp:251
// A small record whose string field is copied in from a caller-supplied source.
struct NameRecord {
    int count;        // +0x00
    int capacity;     // +0x04
    int flags;        // +0x08
    char name[0x20];  // +0x0c

    NameRecord* BSSystemMonitorMessageTargetInfo_ctor(const char* source);
};

NameRecord* NameRecord::BSSystemMonitorMessageTargetInfo_ctor(const char* source) {
    capacity = 0x2c;
    flags = 1;
    count = 1;
    name[0] = '\0';
    if (source)
        strcpy_s(name, sizeof(name), source);
    return this;
}

// @f4 0x14292a210  bssystemmonitor/BSSystemMonitorMessage.cpp:271
struct Version {
    uint32_t major;  // 00
    uint32_t minor;  // 04
    uint32_t patch;  // 08
};

// Initializes to 1.12.2.
Version* BSSystemMonitorMessageNewSession_ctor(Version* version)
{
    version->minor = 12;
    version->patch = 2;
    version->major = 1;
    return version;
}

// @f4 0x14292a230  bssystemmonitor/BSSystemMonitorMessage.cpp:278
namespace ns_BSSystemMonitorMessageNewSession_DoEndianConvert {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf3Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
}
}   // namespace ns_BSSystemMonitorMessageNewSession_DoEndianConvert

// @f4 0x14292a2a0  bssystemmonitor/BSSystemMonitorMessage.cpp:286
namespace ns_BSSystemMonitorMessageRequest_DoEndianConvert {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf4Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
}
}   // namespace ns_BSSystemMonitorMessageRequest_DoEndianConvert

// @f4 0x14292a330  bssystemmonitor/BSSystemMonitorMessage.cpp:296
namespace ns_BSSystemMonitorMessageRequestScreenShot_DoEndianConvert {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf3Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
}
}   // namespace ns_BSSystemMonitorMessageRequestScreenShot_DoEndianConvert

// @f4 0x14292a3a0  bssystemmonitor/BSSystemMonitorMessage.cpp:305
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf4Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
}

// @f4 0x14292a430  bssystemmonitor/BSSystemMonitorMessage.cpp:315
namespace ns_BSSystemMonitorMessageReplyMemoryStats_DoEndianConvert {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf5Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
    std::swap(bytes[16], bytes[19]);
    std::swap(bytes[17], bytes[18]);
}
}   // namespace ns_BSSystemMonitorMessageReplyMemoryStats_DoEndianConvert

// @f4 0x14292a4f0  bssystemmonitor/BSSystemMonitorMessage.cpp:326
namespace ns_BSSystemMonitorMessageVRAMHeapStats_DoEndianConvert {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf5Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
    std::swap(bytes[16], bytes[19]);
    std::swap(bytes[17], bytes[18]);
}
}   // namespace ns_BSSystemMonitorMessageVRAMHeapStats_DoEndianConvert

// @f4 0x14292a5b0  bssystemmonitor/BSSystemMonitorMessage.cpp:337
namespace ns_BSSystemMonitorMessageVRAMAllocation_DoEndianConvert {
// src: PC_PDB_2019 0x14292a5b0

inline void BSByteSwap(char* p)
{
    std::swap(p[0], p[3]);
    std::swap(p[1], p[2]);
}

class BSSystemMonitorMessage
{
public:
    unsigned int uiMessageType;      // 0x00
    unsigned int uiMessageSize;      // 0x04
    unsigned int uiMessageFlags;     // 0x08
};

class BSSystemMonitorMessageVRAMAllocation : public BSSystemMonitorMessage
{
public:
    enum OBJECT_TYPE
    {
        OBJECT_TYPE_NONE = 0
    };

protected:
    void DoEndianConvert();

    char          cObjectName[64];              // 0x0c
    OBJECT_TYPE   eObjectType;                  // 0x4c
    unsigned int  uiObjectEffectiveAddress;     // 0x50
    unsigned int  uiObjectOffsetAddress;        // 0x54
    unsigned int  uiObjectAlignment;            // 0x58
    unsigned int  uiObjectSize;                 // 0x5c
};

void BSSystemMonitorMessageVRAMAllocation::DoEndianConvert()
{
    BSByteSwap((char*)&uiMessageType);
    BSByteSwap((char*)&uiMessageSize);
    BSByteSwap((char*)&uiMessageFlags);
    BSByteSwap((char*)&eObjectType);
    BSByteSwap((char*)&uiObjectEffectiveAddress);
    BSByteSwap((char*)&uiObjectOffsetAddress);
    BSByteSwap((char*)&uiObjectAlignment);
    BSByteSwap((char*)&uiObjectSize);
}
}   // namespace ns_BSSystemMonitorMessageVRAMAllocation_DoEndianConvert

// @f4 0x14292a6d0  bssystemmonitor/BSSystemMonitorMessage.cpp:351
namespace ns_BSSystemMonitorMessageVRAMFree_DoEndianConvert {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf4Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
}
}   // namespace ns_BSSystemMonitorMessageVRAMFree_DoEndianConvert

// @f4 0x14292a760  bssystemmonitor/BSSystemMonitorMessage.cpp:361
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf5Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
    std::swap(bytes[16], bytes[19]);
    std::swap(bytes[17], bytes[18]);
}

// @f4 0x14292a820  bssystemmonitor/BSSystemMonitorMessage.cpp:372
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf6Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
    std::swap(bytes[16], bytes[19]);
    std::swap(bytes[17], bytes[18]);
    std::swap(bytes[20], bytes[23]);
    std::swap(bytes[21], bytes[22]);
}

// @f4 0x14292a900  bssystemmonitor/BSSystemMonitorMessage.cpp:384
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf7Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
    std::swap(bytes[16], bytes[19]);
    std::swap(bytes[17], bytes[18]);
    std::swap(bytes[20], bytes[23]);
    std::swap(bytes[21], bytes[22]);
    std::swap(bytes[24], bytes[27]);
    std::swap(bytes[25], bytes[26]);
}

// @f4 0x14292aa00  bssystemmonitor/BSSystemMonitorMessage.cpp:397
namespace endian_record {
struct Record {
    uint32_t prefix[3];
    uint8_t payload[256];
    uint32_t trailingWord;
    uint64_t trailingValues[4];
};

template<class T>
void ReverseBytes(T& field) {
    uint8_t* bytes = reinterpret_cast<uint8_t*>(&field);
    for (unsigned i = 0; i < sizeof(T) / 2; ++i) {
        std::swap(bytes[i], bytes[sizeof(T) - 1 - i]);
    }
}
}

// src: reasoned from reversing each 32- and 64-bit field around the byte payload.
void SwapRecordEndianness(endian_record::Record* record) {
    using endian_record::ReverseBytes;
    ReverseBytes(record->prefix[0]);
    ReverseBytes(record->prefix[1]);
    ReverseBytes(record->prefix[2]);
    ReverseBytes(record->trailingWord);
    ReverseBytes(record->trailingValues[0]);
    ReverseBytes(record->trailingValues[1]);
    ReverseBytes(record->trailingValues[2]);
    ReverseBytes(record->trailingValues[3]);
}

// @f4 0x14292ac90  bssystemmonitor/BSSystemMonitorMessage.cpp:410
namespace ns_BSSystemMonitorMessageRequestMemoryCapture_DoEndianConvert {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf3Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
}
}   // namespace ns_BSSystemMonitorMessageRequestMemoryCapture_DoEndianConvert

// @f4 0x14292ad00  bssystemmonitor/BSSystemMonitorMessage.cpp:418
static inline void SwapBytes(uint8_t* a, uint8_t* b)
{
    uint8_t temp = *a;
    *a = *b;
    *b = temp;
}

void BSSystemMonitorMessageMemoryCaptureBegin_DoEndianConvert(uint8_t* data)
{
    SwapBytes(&data[0], &data[3]);
    SwapBytes(&data[1], &data[2]);
    SwapBytes(&data[4], &data[7]);
    SwapBytes(&data[5], &data[6]);
    SwapBytes(&data[8], &data[11]);
    SwapBytes(&data[9], &data[10]);
    SwapBytes(&data[16], &data[19]);
    SwapBytes(&data[17], &data[18]);
    SwapBytes(&data[24], &data[27]);
    SwapBytes(&data[25], &data[26]);
    SwapBytes(&data[32], &data[35]);
    SwapBytes(&data[33], &data[34]);
}

// @f4 0x14292ade0  bssystemmonitor/BSSystemMonitorMessage.cpp:429
namespace ns_BSSystemMonitorMessageMemoryCaptureContainer_DoEndianConvert {
struct BSSystemMonitorMessageMemoryCaptureContainer
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0A;
    uint8_t unk0B;
    uint8_t unk0C;
    uint8_t unk0D;
    uint8_t unk0E;
    uint8_t unk0F;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1A;
    uint8_t unk1B;
    uint8_t unk1C;
    uint8_t unk1D;
    uint8_t unk1E;
    uint8_t unk1F;
    uint8_t unk20;
    uint8_t unk21;
    uint8_t unk22;
    uint8_t unk23;
    uint8_t unk24;
    uint8_t unk25;
    uint8_t unk26;
    uint8_t unk27;
    uint8_t unk28;
    uint8_t unk29;
    uint8_t unk2A;
    uint8_t unk2B;
    uint8_t unk2C;
    uint8_t unk2D;
    uint8_t unk2E;
    uint8_t unk2F;
    uint8_t unk30;
    uint8_t unk31;
    uint8_t unk32;
    uint8_t unk33;
    uint8_t unk34;
    uint8_t unk35;
    uint8_t unk36;
    uint8_t unk37;
    uint8_t unk38;
    uint8_t unk39;
    uint8_t unk3A;
    uint8_t unk3B;
    uint8_t unk3C;
    uint8_t unk3D;
    uint8_t unk3E;
    uint8_t unk3F;
    uint8_t unk40;
    uint8_t unk41;
    uint8_t unk42;
    uint8_t unk43;
    uint8_t unk44;
    uint8_t unk45;
    uint8_t unk46;
    uint8_t unk47;
    uint8_t unk48;
    uint8_t unk49;
    uint8_t unk4A;
    uint8_t unk4B;
    uint8_t unk4C;
    uint8_t unk4D;
    uint8_t unk4E;
    uint8_t unk4F;
    uint8_t unk50;
    uint8_t unk51;
    uint8_t unk52;
    uint8_t unk53;
    void DoEndianConvert();
};

static inline void SwapBytes(uint8_t& a, uint8_t& b)
{
    uint8_t temp = a;
    a = b;
    b = temp;
}

void BSSystemMonitorMessageMemoryCaptureContainer::DoEndianConvert()
{
    SwapBytes(unk00, unk03);
    SwapBytes(unk01, unk02);
    SwapBytes(unk04, unk07);
    SwapBytes(unk05, unk06);
    SwapBytes(unk08, unk0B);
    SwapBytes(unk09, unk0A);
    SwapBytes(unk4C, unk4F);
    SwapBytes(unk4D, unk4E);
    SwapBytes(unk50, unk53);
    SwapBytes(unk51, unk52);
}
}   // namespace ns_BSSystemMonitorMessageMemoryCaptureContainer_DoEndianConvert

// @f4 0x14292aea0  bssystemmonitor/BSSystemMonitorMessage.cpp:439
namespace ns_BSSystemMonitorMessageMemoryCaptureModule_DoEndianConvert {
// Byte-swapped file header: three dwords at the start and one at +0x10c.  src: reasoned layout (swap offsets)
struct SwappedHeader {
    uint8_t magic[4];
    uint8_t version[4];
    uint8_t size[4];
    uint8_t unk0C[0x100];
    uint8_t count[4];
};

inline void SwapBytes(uint8_t& first, uint8_t& second)
{
    uint8_t temp = first;
    first = second;
    second = temp;
}

inline void SwapDword(uint8_t* bytes)
{
    SwapBytes(bytes[0], bytes[3]);
    SwapBytes(bytes[1], bytes[2]);
}

// src: reasoned name (reverses the byte order of the header's four dword fields in place)
void SwappedHeader_SwapByteOrder(SwappedHeader* header)
{
    SwapDword(header->magic);
    SwapDword(header->version);
    SwapDword(header->size);
    SwapDword(header->count);
}
}   // namespace ns_BSSystemMonitorMessageMemoryCaptureModule_DoEndianConvert

// @f4 0x14292af50  bssystemmonitor/BSSystemMonitorMessage.cpp:448
namespace ns_BSSystemMonitorMessageMemoryCaptureMisc_DoEndianConvert {
// Byte-swapped file header: three dwords at the start and one at +0x10c.  src: reasoned layout (swap offsets)
struct SwappedHeader {
    uint8_t magic[4];
    uint8_t version[4];
    uint8_t size[4];
    uint8_t unk0C[0x100];
    uint8_t count[4];
};

inline void SwapBytes(uint8_t& first, uint8_t& second)
{
    uint8_t temp = first;
    first = second;
    second = temp;
}

inline void SwapDword(uint8_t* bytes)
{
    SwapBytes(bytes[0], bytes[3]);
    SwapBytes(bytes[1], bytes[2]);
}

// src: reasoned name (reverses the byte order of the header's four dword fields in place)
void SwappedHeader_SwapByteOrder(SwappedHeader* header)
{
    SwapDword(header->magic);
    SwapDword(header->version);
    SwapDword(header->size);
    SwapDword(header->count);
}
}   // namespace ns_BSSystemMonitorMessageMemoryCaptureMisc_DoEndianConvert

// @f4 0x14292b000  bssystemmonitor/BSSystemMonitorMessage.cpp:457
namespace ns_BSSystemMonitorMessageMemoryCaptureAddressSpace_DoEndianConvert {
// src: PC_PDB_2019 0x14292b000

// Byte-reverses a 32-bit field, in place.
inline void BSByteSwap32(char* pBytes)
{
    std::swap(pBytes[0], pBytes[3]);
    std::swap(pBytes[1], pBytes[2]);
}

// Byte-reverses a 64-bit field, in place.
inline void BSByteSwap64(char* pBytes)
{
    std::swap(pBytes[0], pBytes[7]);
    std::swap(pBytes[1], pBytes[6]);
    std::swap(pBytes[2], pBytes[5]);
    std::swap(pBytes[3], pBytes[4]);
}

class BSSystemMonitorMessage
{
public:
    unsigned int uiMessageType;      // 0x00
    unsigned int uiMessageSize;      // 0x04
    unsigned int uiMessageFlags;     // 0x08
    unsigned int uiMessageExtra;     // 0x0c
};

namespace AddressSpaceInfo
{
enum TYPE
{
    TYPE_UNKNOWN = 0
};
}

class BSSystemMonitorMessageMemoryCaptureAddressSpace : public BSSystemMonitorMessage
{
public:
    enum OBJECT_TYPE
    {
        OBJECT_TYPE_NONE = 0
    };

protected:
    void DoEndianConvert();

    unsigned __int64    uiAddress;          // 0x10
    char                NameA[128];         // 0x18
    AddressSpaceInfo::TYPE eType;           // 0x98
    unsigned int        uiReserved;         // 0x9c
    unsigned __int64    uiPageSize;         // 0xa0
    unsigned __int64    uiNumPages;         // 0xa8
    bool                bPagingEnabled;     // 0xb0
};

void BSSystemMonitorMessageMemoryCaptureAddressSpace::DoEndianConvert()
{
    BSByteSwap32((char*)&uiMessageType);
    BSByteSwap32((char*)&uiMessageSize);
    BSByteSwap32((char*)&uiMessageFlags);
    BSByteSwap64((char*)&uiAddress);
    BSByteSwap32((char*)&uiPageSize);
    BSByteSwap32((char*)&uiNumPages);
}
}   // namespace ns_BSSystemMonitorMessageMemoryCaptureAddressSpace_DoEndianConvert

// @f4 0x14292b130  bssystemmonitor/BSSystemMonitorMessage.cpp:468
namespace ns_BSSystemMonitorMessageMemoryCaptureReserve_DoEndianConvert {
struct BSSystemMonitorMessageMemoryCaptureReserve {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
    uint8_t unk1b;
    void DoEndianConvert();
};

template <class T>
static inline void Swap(T& a, T& b)
{
    T temp = a;
    a = b;
    b = temp;
}

void BSSystemMonitorMessageMemoryCaptureReserve::DoEndianConvert()
{
    Swap(unk00, unk03);
    Swap(unk01, unk02);
    Swap(unk04, unk07);
    Swap(unk05, unk06);
    Swap(unk08, unk0b);
    Swap(unk09, unk0a);
    Swap(unk10, unk17);
    Swap(unk11, unk16);
    Swap(unk12, unk15);
    Swap(unk13, unk14);
    Swap(unk18, unk1b);
    Swap(unk19, unk1a);
}
}   // namespace ns_BSSystemMonitorMessageMemoryCaptureReserve_DoEndianConvert

// @f4 0x14292b210  bssystemmonitor/BSSystemMonitorMessage.cpp:478
namespace ns_BSSystemMonitorMessageMemoryCapturePool_DoEndianConvert {
struct BSSystemMonitorMessageMemoryCapturePool {
    uint8_t data[0xa4];
    void DoEndianConvert();
};

static inline void SwapBytes(uint8_t* a, uint8_t* b)
{
    uint8_t t = *a;
    *a = *b;
    *b = t;
}

static inline void Reverse4(uint8_t* p)
{
    SwapBytes(p + 0, p + 3);
    SwapBytes(p + 1, p + 2);
}

void BSSystemMonitorMessageMemoryCapturePool::DoEndianConvert()
{
    uint8_t* p = data;
    Reverse4(p + 0x00);
    Reverse4(p + 0x04);
    Reverse4(p + 0x08);
    SwapBytes(p + 0x10, p + 0x17);
    SwapBytes(p + 0x11, p + 0x16);
    SwapBytes(p + 0x12, p + 0x15);
    SwapBytes(p + 0x13, p + 0x14);
    Reverse4(p + 0x18);
    Reverse4(p + 0xa0);
}
}   // namespace ns_BSSystemMonitorMessageMemoryCapturePool_DoEndianConvert

// @f4 0x14292b330  bssystemmonitor/BSSystemMonitorMessage.cpp:489
namespace ns_BSSystemMonitorMessageMemoryCaptureWalkingBlocks_DoEndianConvert {
__forceinline void SwapBytes(uint8_t& left, uint8_t& right) {
    uint8_t temp = left;
    left = right;
    right = temp;
}

__forceinline void SwapEndian32(uint8_t* bytes) {
    SwapBytes(bytes[0], bytes[3]);
    SwapBytes(bytes[1], bytes[2]);
}

struct BSSystemMonitorMessageMemoryCaptureWalkingBlocks {
    void BSSystemMonitorMessageMemoryCaptureWalkingBlocks_DoEndianConvert();

    uint8_t magic[4];
    uint8_t version[4];
    uint8_t size[4];
    uint32_t unk0c;
    uint8_t offset[4];
    uint32_t unk14;
    uint8_t count[4];
};

// Converts the big-endian header fields in place.
void BSSystemMonitorMessageMemoryCaptureWalkingBlocks::BSSystemMonitorMessageMemoryCaptureWalkingBlocks_DoEndianConvert() {
    SwapEndian32(magic);
    SwapEndian32(version);
    SwapEndian32(size);
    SwapEndian32(offset);
    SwapEndian32(count);
}
}   // namespace ns_BSSystemMonitorMessageMemoryCaptureWalkingBlocks_DoEndianConvert

// @f4 0x14292b3f0  bssystemmonitor/BSSystemMonitorMessage.cpp:499
namespace ns_BSSystemMonitorMessageMemoryCaptureOverlayBlocks_Block_EndianConvert {
struct Block
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0A;
    uint8_t unk0B;
    uint8_t unk0C;
    uint8_t unk0D;
    uint8_t unk0E;
    uint8_t unk0F;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    void EndianConvert();
};

static inline void SwapBytes(uint8_t& a, uint8_t& b)
{
    uint8_t temp = a;
    a = b;
    b = temp;
}

void Block::EndianConvert()
{
    SwapBytes(unk00, unk03);
    SwapBytes(unk01, unk02);
    SwapBytes(unk08, unk0B);
    SwapBytes(unk09, unk0A);
    SwapBytes(unk10, unk13);
    SwapBytes(unk11, unk12);
}
}   // namespace ns_BSSystemMonitorMessageMemoryCaptureOverlayBlocks_Block_EndianConvert

// @f4 0x14292b460  bssystemmonitor/BSSystemMonitorMessage.cpp:509
// Exchanges two bytes.
inline void SwapByte(uint8_t& a, uint8_t& b)
{
    uint8_t temp = a;
    a = b;
    b = temp;
}

// Reverses the byte order of the 32-bit value at bytes.
inline void SwapBytes32(uint8_t* bytes)
{
    SwapByte(bytes[0], bytes[3]);
    SwapByte(bytes[1], bytes[2]);
}

// One 32-byte record: three 32-bit fields at 0, 8 and 16 need swapping.
struct SwapRecord {
    uint32_t a;
    uint32_t pad04;
    uint32_t b;
    uint32_t pad0c;
    uint32_t c;
    uint8_t pad14[0xc];
};

// A header of four 32-bit fields (the last is the record count) followed by the records.
struct SwapTable {
    uint32_t field0;
    uint32_t field4;
    uint32_t field8;
    uint32_t count;
    SwapRecord records[1];
};

// Converts the table between byte orders: the header first, then each record's three fields.
void BSSystemMonitorMessageMemoryCaptureOverlayBlocks_DoEndianConvert(SwapTable* table)
{
    SwapBytes32((uint8_t*)&table->field0);
    SwapBytes32((uint8_t*)&table->field4);
    SwapBytes32((uint8_t*)&table->field8);
    SwapBytes32((uint8_t*)&table->count);
    for (uint32_t i = 0; i < table->count; ++i) {
        SwapRecord& record = table->records[i];
        SwapBytes32((uint8_t*)&record.a);
        SwapBytes32((uint8_t*)&record.b);
        SwapBytes32((uint8_t*)&record.c);
    }
}

// @f4 0x14292b570  bssystemmonitor/BSSystemMonitorMessage.cpp:520
namespace ns_BSSystemMonitorMessageMemoryCaptureEnd_DoEndianConvert {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf3Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
}
}   // namespace ns_BSSystemMonitorMessageMemoryCaptureEnd_DoEndianConvert

// @f4 0x14292b5e0  bssystemmonitor/BSSystemMonitorMessage.cpp:535
struct Request {
    uint32_t kind;   // 00
    uint32_t a;      // 04
    uint32_t b;      // 08
    char pad0c[4];
    void* x;         // 10
    void* y;         // 18
    void* z;         // 20
    uint32_t c;      // 28
};

// Initializes a kind-1 request (240, 29) with the three pointers.
Request* BSSystemMonitorMessagePageFault_ctor(Request* request, void* x, void* y, void* z)
{
    request->a = 0xF0;
    request->b = 0x1D;
    request->kind = 1;
    request->x = x;
    request->y = y;
    request->z = z;
    request->c = 0;
    return request;
}

// @f4 0x14292b620  bssystemmonitor/BSSystemMonitorMessage.cpp:543
namespace ns_BSSystemMonitorMessagePageFault_DoEndianConvert {
// src: PC_PDB_2019 0x14292b620

// Byte-reverses a 32-bit field, in place.
inline void BSByteSwap32(char* pBytes)
{
    std::swap(pBytes[0], pBytes[3]);
    std::swap(pBytes[1], pBytes[2]);
}

// Byte-reverses a 64-bit field, in place.
inline void BSByteSwap64(char* pBytes)
{
    std::swap(pBytes[0], pBytes[7]);
    std::swap(pBytes[1], pBytes[6]);
    std::swap(pBytes[2], pBytes[5]);
    std::swap(pBytes[3], pBytes[4]);
}

class BSSystemMonitorMessage
{
public:
    unsigned int uiMessageType;      // 0x00
    unsigned int uiMessageSize;      // 0x04
    unsigned int uiMessageFlags;     // 0x08
    unsigned int uiMessageExtra;     // 0x0c
};

// The stack a page fault was taken on: a depth and that many 32-bit frames.
class BSSystemMonitorStackTrace
{
public:
    void DoEndianConvert()
    {
        BSByteSwap32((char*)&uiDepth);

        for (unsigned int i = 0; i < uiDepth; i++)
            BSByteSwap32((char*)&uiFrames[i]);
    }

    unsigned int uiDepth;            // 0x00
    unsigned int uiFrames[45];       // 0x04
};

class BSSystemMonitorMessagePageFault : public BSSystemMonitorMessage
{
public:
    enum OBJECT_TYPE
    {
        OBJECT_TYPE_NONE = 0
    };

protected:
    void DoEndianConvert();

    unsigned __int64        uiThreadID;             // 0x10
    unsigned __int64        uiAddress;              // 0x18
    unsigned __int64        uiAddressSpaceStart;    // 0x20
    BSSystemMonitorStackTrace StackTrace;           // 0x28
};

void BSSystemMonitorMessagePageFault::DoEndianConvert()
{
    BSByteSwap32((char*)&uiMessageType);
    BSByteSwap32((char*)&uiMessageSize);
    BSByteSwap32((char*)&uiMessageFlags);
    BSByteSwap64((char*)&uiThreadID);
    BSByteSwap64((char*)&uiAddress);
    BSByteSwap64((char*)&uiAddressSpaceStart);
    StackTrace.DoEndianConvert();
}
}   // namespace ns_BSSystemMonitorMessagePageFault_DoEndianConvert

// @f4 0x14292b7d0  bssystemmonitor/BSSystemMonitorMessage.cpp:21
namespace ns_Swap {
// Swaps two bytes.
void Swap(uint8_t* apcA, uint8_t* apcB)
{
    uint8_t t = *apcA;
    *apcA = *apcB;
    *apcB = t;
}
}   // namespace ns_Swap

// @f4 0x14292b7f0  bssystemmonitor/BSSystemMonitorMessage.cpp:32
inline void swapByte(char& a,char& b){char hi=b;char lo=a;a=hi;b=lo;} void Swap32(char* p){swapByte(p[0],p[3]);swapByte(p[1],p[2]);}

// @f4 0x14292b820  bssystemmonitor/BSSystemMonitorMessage.cpp:42
// Reverses the eight bytes of the buffer in place.
void Swap64(uint8_t* a)
{
    std::swap(a[0], a[7]);
    std::swap(a[1], a[6]);
    std::swap(a[2], a[5]);
    std::swap(a[3], a[4]);
}
