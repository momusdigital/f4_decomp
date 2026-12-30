// Functions of Havok/common/serialize/util/hkSerializeUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <windows.h>
#include "havok_base.h"
#include "shared/hkDataObject_Handle.h"
#include "shared/hkObj.h"
#include "shared/hkStringMapOperations.h"
#include "types/hkClassNameRegistry.h"
#include "types/hkStreamReader.h"
#include "types/hkClass.h"
#include "types/hkDataClassImpl.h"
#include "types/hkDataObjectImpl.h"

// @f4 0x1415007d0  Havok/common/serialize/util/hkSerializeUtil.cpp:397
namespace ns_hkSerializeUtil_LoadOptions_getClassNameRegistry {
// src: reasoned; the global at 0x145b02b90 is an object whose vtable slots 4 and 5 hand out defaults
class hkBuiltinTypeRegistry {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void* getTypeInfoRegistry();
    virtual void* getClassNameRegistry();
};

extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;

// src: reasoned layout: an optional pointer at +8
struct LoadOptions {
    void* unk00;  // 00
    void* m_classNameReg;  // 08
    void* getClassNameRegistry() const;
};

// src: reasoned; the +8 pointer, or the global provider's slot 5 default when it is null. Name unknown.
void*LoadOptions::getClassNameRegistry() const
{
    void* value = m_classNameReg;
    if (!value) {
        return hkSingleton_hkBuiltinTypeRegistry_s_instance->getClassNameRegistry();
    }
    return value;
}
}   // namespace ns_hkSerializeUtil_LoadOptions_getClassNameRegistry

// @f4 0x1415007f0  Havok/common/serialize/util/hkSerializeUtil.cpp:404
namespace ns_hkSerializeUtil_LoadOptions_getTypeInfoRegistry {
// src: reasoned; the global at 0x145b02b90 is an object whose vtable slots 4 and 5 hand out defaults
class hkBuiltinTypeRegistry {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void* getTypeInfoRegistry();
    virtual void* getClassNameRegistry();
};

extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;

// src: reasoned layout: an optional pointer at +0x10
struct LoadOptions {
    void* unk00;  // 00
    void* m_classNameReg;  // 08
    void* m_typeInfoReg;  // 10
    void* getTypeInfoRegistry() const;
};

// src: reasoned; the +0x10 pointer, or the global provider's slot 4 default when it is null. Name unknown.
void*LoadOptions::getTypeInfoRegistry() const
{
    void* value = m_typeInfoReg;
    if (!value) {
        return hkSingleton_hkBuiltinTypeRegistry_s_instance->getTypeInfoRegistry();
    }
    return value;
}
}   // namespace ns_hkSerializeUtil_LoadOptions_getTypeInfoRegistry

// @f4 0x141500bd0  Havok/common/serialize/util/hkSerializeUtil.cpp:501
namespace ns_hkSerializeUtil_load_char {
struct QueryParams {
    float values[6];
};

struct NavTarget;
struct NavGuard {
    uint8_t unk00[0x10];
    NavTarget* target;
    uint64_t unk18;
};

struct NavOwner;
NavGuard* hkIstream_ctor_char(NavGuard* guard, NavOwner* owner);
void hkIstream_dtor(NavGuard* guard);
void* hkSerializeUtil_load_hkStreamReader(NavTarget* target, void* request, QueryParams params);

struct NavOwner {
    void* hkSerializeUtil_load_char(void* request, const QueryParams& params);
};

// Runs the query on the guarded navmesh target.
void* NavOwner::hkSerializeUtil_load_char(void* resultOut, const QueryParams& options) {
    NavGuard guard;
    void* result = hkSerializeUtil_load_hkStreamReader(hkIstream_ctor_char(&guard, this)->target, resultOut, options);
    hkIstream_dtor(&guard);
    return result;
}
}   // namespace ns_hkSerializeUtil_load_char

// @f4 0x141500c30  Havok/common/serialize/util/hkSerializeUtil.cpp:508
namespace ns_hkSerializeUtil_load_int {
// hkSerializeUtil_load_int
//
// Reads a staged block if it was cooked by this build, and reads the source
// through a stream if it was not.  A block counts as cooked when it carries this
// build's two tags, its tag matches the tag data and its version string is the
// Havok version this executable was built with; the staged read is then taken
// directly out of the block.  Anything else - including a staged read that finds
// nothing - opens the source as a stream and reads it from there.

// The block this reads: cooked data, tagged so a mismatched build is not read.
struct StagedBlock
{
    uint32_t magic00;     // 0x00  this build's block tag
    uint32_t magic04;     // 0x04  this build's block version tag
    uint8_t gap08[8];     // 0x08
    uint32_t tag10;       // 0x10  compared against the tag data
    uint8_t gap14[0x14];  // 0x14
    char version28[0x10]; // 0x28  compared against the Havok version
};

// The header prepared for a block read.
struct StagedHeader
{
    uint32_t magic00;     // 0x00
    uint32_t magic04;     // 0x04
    uint8_t gap08[0x20];  // 0x08
    uint8_t flag28;       // 0x28
    uint8_t gap2C[0xC];   // 0x2C
    uint32_t field38;     // 0x38
    uint8_t gap3C[4];     // 0x3C
};

// Where the source is read from, as it arrives: its head is read as one
// sixteen-byte vector, and one callee reads the second word of that vector as the
// source's own device, when the source brings one.
struct StreamSource
{
    float values00[4]; // 0x00
    double value10;    // 0x10
};

// The reader's copy of the source: the same contents, on a sixteen-byte boundary.
struct __declspec(align(16)) OpenedSource
{
    __m128 unit00;   // 0x00
    double value10;  // 0x10
};

// The stream itself: it answers through its own table and reads through a device.
// It sits on a sixteen-byte boundary in the frame.
struct __declspec(align(16)) Stream
{
    void* table00;    // 0x00
    uint32_t state08; // 0x08
    void* device10;   // 0x10  what the read goes through
    uint32_t gap18;   // 0x18
};

const uint32_t kBlockMagic = 0x57e0e057;   // a block cooked by this build
const uint32_t kBlockTag = 0x10c0c010;     // the matching version tag

// The four tag bytes a cooked block's tag is compared against.
extern const char hkStructureLayout_HostLayoutRules;

// Fills and compares memory.  Both are reached through their own wrappers, so the
// sizes are 32-bit.
void hkString_memSet(void* destination, int fill, uint32_t size);
int hkString_memCmp(const void* left, const void* right, uint32_t size);

// Zero if the two strings hold the same characters.
int hkString_strCmp(const char* left, const char* right);

// The Havok version this executable was built with.
const char* hkVersionUtil_getCurrentVersion();

// The source's own stream device, or the one the running context supplies.
void* hkSerializeUtil_LoadOptions_getClassNameRegistry(StreamSource* source);

// Takes the staged entry for a block out of the block itself.
void* classSignaturesUpToDate(void* entry, StagedBlock* block, void* device);

// Reads an index of a cooked block out of it.
void* hkNativePackfileUtils_load(StagedBlock* block, int index, int flag);

// Opens a stream over a block, and closes it again.  Opening hands back the
// stream the read goes through; the source is not passed to it, only read from.
Stream* hkIstream_ctor_int(Stream* stream, StagedBlock* block, int index);
void hkIstream_dtor(Stream* stream);

// Reads a stream, working out from it which format it holds.
void* hkSerializeUtil_load_hkStreamReader(void* device, void* format, const OpenedSource* source);

void* hkSerializeUtil_load_int(StagedBlock* block, int buflen, void* resultOut, StreamSource* options)
{
    StagedHeader packfileActual;

    hkString_memSet(&packfileActual, -1, sizeof(packfileActual));
    packfileActual.magic00 = kBlockMagic;
    packfileActual.magic04 = kBlockTag;
    packfileActual.flag28 = 0;
    packfileActual.field38 = 0;

    if (block->magic00 == kBlockMagic && block->magic04 == kBlockTag &&
        hkString_memCmp(&block->tag10, &hkStructureLayout_HostLayoutRules, sizeof(block->tag10)) == 0 &&
        hkString_strCmp(block->version28, hkVersionUtil_getCurrentVersion()) == 0) {
        void* staged;
        void* entry = classSignaturesUpToDate(&staged, block, hkSerializeUtil_LoadOptions_getClassNameRegistry(options));
        if (*(const uint8_t*)entry != 0) {
            return hkNativePackfileUtils_load(block, buflen, 0);
        }
    }

    OpenedSource opened;
    opened.unit00 = _mm_loadu_ps(options->values00);
    opened.value10 = options->value10;

    Stream stream;

    Stream* reading = hkIstream_ctor_int(&stream, block, buflen);
    void* read = hkSerializeUtil_load_hkStreamReader(reading->device10, resultOut, &opened);
    hkIstream_dtor(&stream);

    return read;
}
}   // namespace ns_hkSerializeUtil_load_int

// @f4 0x141500d60  Havok/common/serialize/util/hkSerializeUtil.cpp:529
namespace ns_hkSerializeUtil_loadOnHeap_hkStreamReader {
class hkStreamReader {
public:
    virtual ~hkStreamReader();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual hkBool isOk() const;
};

class hkTypeInfoRegistry;
class hkObjectResource;

struct hkDataObjectImpl {
    virtual ~hkDataObjectImpl();
    hkUint16 m_externalCount;
    hkUint16 m_pad;
    hkUint32 m_count;
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
    ~hkDataObject() {
        hkDataObjectImpl* p = m_impl;
        if (p) {
            p->m_externalCount--;
            if (--p->m_count == 0) {
                delete p;
            }
        }
    }
};

struct hkDataWorldDict {
    hkUint8 m_pad[0x118];
    hkDataWorldDict();
    virtual ~hkDataWorldDict();
    virtual void v1();
    virtual void getClassType();
    virtual hkDataObject getContents() const;
};

namespace hkDataObjectUtil {
    hkObjectResource* toObjectWithRegistry(const hkDataObject& obj, const hkClassNameRegistry* classReg, const hkTypeInfoRegistry* typeReg, unsigned int flags);
}

namespace hkString {
    int strCmp(const char* a, const char* b);
}

struct hkLayoutRules {
    hkUint8 m_bytesInPointer;
    hkUint8 m_littleEndian;
    hkUint8 m_reusePaddingOptimization;
    hkUint8 m_emptyBaseClassOptimization;
};

namespace hkSerializeUtil {
    struct ErrorDetails {
        int id;
        int m_pad;
        hkStringPtr defaultMessage;
        inline void raise(int errId, const char* msg) {
            if (id == 0) {
                id = errId;
                defaultMessage = msg;
            }
        }
    };
    struct FormatDetails {
        int m_formatType;
        int m_formatVersion;
        hkStringPtr m_version;
        hkLayoutRules m_layoutRules;
        hkUint32 m_pad14;
        hkArray<hkUint16> m_extra;
    };
    void detectFormat(hkStreamReader* sr, FormatDetails& detailsOut, ErrorDetails* errorOut);
}

struct LoadOptions {
    hkUint8 m_flags;
    hkUint8 m_pad[0x17];
};

struct hkSerializeDeprecated {
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isEnabled();
    virtual void saveXmlPackfile();
    virtual void isLoadable();
    virtual void loadOldPackfile();
    virtual hkObjectResource* load(hkStreamReader* sr, const hkSerializeUtil::FormatDetails* details, hkSerializeUtil::ErrorDetails* errorOut);
};

#pragma warning(disable: 4190)
extern "C" const hkClassNameRegistry* hkSerializeUtil_LoadOptions_getClassNameRegistry(const LoadOptions* opts);
extern "C" const hkTypeInfoRegistry* hkSerializeUtil_LoadOptions_getTypeInfoRegistry(const LoadOptions* opts);
extern "C" hkResult loadBinaryTagfileIntoWorld(hkStreamReader* sr, hkDataWorldDict* world, hkSerializeUtil::ErrorDetails* err, const hkClassNameRegistry* reg);
extern "C" hkResult loadXmlTagfileIntoWorld(hkStreamReader* sr, hkDataWorldDict* world, hkSerializeUtil::ErrorDetails* err, const hkClassNameRegistry* reg);
extern "C" hkObjectResource* loadNewPackfileOnHeap(hkStreamReader* sr, const hkSerializeUtil::FormatDetails* details, hkSerializeUtil::ErrorDetails* err, const hkClassNameRegistry* classReg, const hkTypeInfoRegistry* typeReg, LoadOptions opts);

extern "C" hkLayoutRules hkStructureLayout_HostLayoutRules;
extern "C" int hkBinaryPackfileWriter_CURRENT_FILE_VERSION;
extern "C" hkSerializeDeprecated* hkSingleton_hkSerializeDeprecated_s_instance;

extern "C" hkObjectResource* hkSerializeUtil_loadOnHeap_hkStreamReader(hkStreamReader* streamIn, hkSerializeUtil::ErrorDetails* errorOut, const LoadOptions* options) {
    if (!streamIn) {
        if (errorOut) {
            errorOut->raise(1, "Stream pointer is null");
        }
        return 0;
    }
    if (!streamIn->isOk()) {
        if (errorOut) {
            errorOut->raise(1, "Stream is not ok");
        }
        return 0;
    }

    const hkClassNameRegistry* classReg = hkSerializeUtil_LoadOptions_getClassNameRegistry(options);
    const hkTypeInfoRegistry* typeReg = hkSerializeUtil_LoadOptions_getTypeInfoRegistry(options);

    hkSerializeUtil::FormatDetails details;
    hkSerializeUtil::detectFormat(streamIn, details, errorOut);

    switch (details.m_formatType) {
    case 2:
        if (details.m_layoutRules.m_bytesInPointer == hkStructureLayout_HostLayoutRules.m_bytesInPointer &&
            details.m_layoutRules.m_littleEndian == hkStructureLayout_HostLayoutRules.m_littleEndian &&
            details.m_layoutRules.m_reusePaddingOptimization == hkStructureLayout_HostLayoutRules.m_reusePaddingOptimization &&
            details.m_layoutRules.m_emptyBaseClassOptimization == hkStructureLayout_HostLayoutRules.m_emptyBaseClassOptimization &&
            details.m_version.cString() != 0 &&
            hkString::strCmp(details.m_version.cString(), "hk_2014.1.0-r1") == 0 &&
            details.m_formatVersion == hkBinaryPackfileWriter_CURRENT_FILE_VERSION) {
            return loadNewPackfileOnHeap(streamIn, &details, errorOut, classReg, typeReg, *options);
        } else if (options->m_flags & 1) {
            if (errorOut) {
                errorOut->raise(4, "Packfile required versioning but versioning not supported in this context.");
            }
            return 0;
        } else {
            return hkSingleton_hkSerializeDeprecated_s_instance->load(streamIn, &details, errorOut);
        }
    case 3:
        return hkSingleton_hkSerializeDeprecated_s_instance->load(streamIn, &details, errorOut);
    case 4: {
        hkDataWorldDict world;
        if (loadBinaryTagfileIntoWorld(streamIn, &world, errorOut, classReg) == HK_SUCCESS) {
            return hkDataObjectUtil::toObjectWithRegistry(world.getContents(), classReg, typeReg, 1);
        }
        return 0;
    }
    case 5: {
        hkDataWorldDict world;
        if (loadXmlTagfileIntoWorld(streamIn, &world, errorOut, classReg) == HK_SUCCESS) {
            return hkDataObjectUtil::toObjectWithRegistry(world.getContents(), classReg, typeReg, 1);
        }
        return 0;
    }
    default:
        if (errorOut) {
            errorOut->raise(2, "Unable to detect format from stream");
        }
        return 0;
    }
}
}   // namespace ns_hkSerializeUtil_loadOnHeap_hkStreamReader

// @f4 0x1415010d0  Havok/common/serialize/util/hkSerializeUtil.cpp:603
namespace ns_hkSerializeUtil_loadOnHeap_char {
// hkSerializeUtil_loadOnHeap_char: 82 bytes.

struct Key24 {
    __m128 v;
    double d;
};

struct Scratch40 {
    unsigned char bytes[0x20];
};

void* hkIstream_ctor_char(Scratch40* self, void* a);
void* hkSerializeUtil_loadOnHeap_hkStreamReader(void* self, void* b, Key24* key);
void hkIstream_dtor(Scratch40* self);

void* hkSerializeUtil_loadOnHeap_char(void* filename, void* errorOut, const Key24* options)
{
    Key24 local;
    local.v = _mm_loadu_ps(reinterpret_cast<const float*>(options));
    local.d = options->d;
    Scratch40 tmp;
    void* node = hkIstream_ctor_char(&tmp, filename);
    void* result = hkSerializeUtil_loadOnHeap_hkStreamReader(*(void**)((char*)node + 0x10), errorOut, &local);
    hkIstream_dtor(&tmp);
    return result;
}
}   // namespace ns_hkSerializeUtil_loadOnHeap_char

// @f4 0x141501130  Havok/common/serialize/util/hkSerializeUtil.cpp:608
namespace ns_hkSerializeUtil_loadOnHeap_int {
// hkSerializeUtil::LoadOptions layout. // src: PDB 1.10.155
struct LoadOptions {
	__m128 m_storage;        // 0x00
	void* m_typeInfoReg;     // 0x10
};

// hkIstream layout (reader pointer at offset 0x10). // src: PDB 1.10.155
struct hkStreamReader {
	char pad[0x10];          // 0x00
	void* m_pntr;            // 0x10
};

struct hkIstream {
	hkStreamReader m_streamReader;   // 0x00
	char pad[0x8];                   // 0x18
};

extern "C" {
hkIstream* hkIstream_ctor_int(hkIstream* pThis, const void* buf, int buflen);    // hkIstream::hkIstream  // src: PDB 1.10.155
void hkIstream_dtor(hkIstream* pThis);                                      // hkIstream::~hkIstream  // src: PDB 1.10.155
void* hkSerializeUtil_loadOnHeap_hkStreamReader(void* pStream, void* errorOut, LoadOptions* options);  // hkSerializeUtil::loadOnHeap  // src: PDB 1.10.155
}

// hkSerializeUtil::loadOnHeap  // src: PDB 1.10.155
void* hkSerializeUtil_loadOnHeap_int(const void* buf, int buflen, void* errorOut, const LoadOptions* options)
{
	LoadOptions localOptions;
	__m128 storage = _mm_loadu_ps((const float*)&options->m_storage);
	__m128d registry = _mm_load_sd((const double*)&options->m_typeInfoReg);

	hkIstream stream;
	localOptions.m_storage = storage;
	_mm_store_sd((double*)&localOptions.m_typeInfoReg, registry);

	hkIstream* s = hkIstream_ctor_int(&stream, buf, buflen);
	void* result = hkSerializeUtil_loadOnHeap_hkStreamReader(s->m_streamReader.m_pntr, errorOut, &localOptions);
	hkIstream_dtor(&stream);
	return result;
}
}   // namespace ns_hkSerializeUtil_loadOnHeap_int

// @f4 0x1415016b0  Havok/common/serialize/util/hkSerializeUtil.cpp:688
void hkSerializeUtil_saveTagfile(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 hkSerializeUtil_save(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4)
{
	hkSerializeUtil_saveTagfile(auiArg0, auiArg1, auiArg2, auiArg3, 0, (unsigned int)auiArg4);
	return auiArg0;
}

// @f4 0x141501740  Havok/common/serialize/util/hkSerializeUtil.cpp:725
namespace ns_hkSerializeUtil_detectFormat_hkStreamReader {
extern unsigned __int64 hkContainerHeapAllocator_s_alloc;

struct hkStringPtr
{
    const char* m_stringAndFlag;
};

void hkStringPtr_ctor(hkStringPtr* apString);
void hkStringPtr_dtor(hkStringPtr* apString);


struct hkLayoutRules
{
    unsigned char m_bytesInPointer;
    unsigned char m_littleEndian;
    unsigned char m_reusePaddingOptimization;
    unsigned char m_emptyBaseClassOptimization;
};

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct FormatDetails
{
    int m_formatType;
    int m_formatVersion;
    hkStringPtr m_version;
    hkLayoutRules m_layoutRules;
    unsigned short m_maxPredicateId;
    unsigned short m_reserved;
    hkArray<unsigned short> m_truePredicates;
};

struct ErrorDetails
{
    int m_id;
    int m_reserved;
    hkStringPtr m_defaultMessage;
};

void hkSerializeUtil_detectFormat_hkStreamReader_FormatDetails(hkStreamReader* apStream, FormatDetails* apDetails, ErrorDetails* apError);

int* hkSerializeUtil_detectFormat_hkStreamReader(int* apFormatType, hkStreamReader* reader, ErrorDetails* errorOut)
{
    FormatDetails details;
    hkStringPtr_ctor(&details.m_version);
    details.m_truePredicates.m_data = nullptr;
    details.m_truePredicates.m_size = 0;
    details.m_truePredicates.m_capacityAndFlags = 0x80000000;
    hkSerializeUtil_detectFormat_hkStreamReader_FormatDetails(reader, &details, errorOut);
    *apFormatType = details.m_formatType;
    details.m_truePredicates.m_size = 0;
    if (details.m_truePredicates.m_capacityAndFlags >= 0)
    {
        void** vtable = *(void***)&hkContainerHeapAllocator_s_alloc;
        ((void(__fastcall*)(void*, void*, int))vtable[4])((void*)&hkContainerHeapAllocator_s_alloc,
            details.m_truePredicates.m_data, 2 * (details.m_truePredicates.m_capacityAndFlags & 0x3fffffff));
    }
    details.m_truePredicates.m_data = nullptr;
    details.m_truePredicates.m_capacityAndFlags = 0x80000000;
    hkStringPtr_dtor(&details.m_version);
    return apFormatType;
}
}   // namespace ns_hkSerializeUtil_detectFormat_hkStreamReader

// @f4 0x141501800  Havok/common/serialize/util/hkSerializeUtil.cpp:844
namespace ns_hkSerializeUtil_detectFormat_char {
struct Guard
{
    char data[0x20];
};

struct Handle
{
    char pad00[0x10];
    void* target;                   // 0x10
};

Handle* hkIstream_ctor_char(Guard* guard, void* source) throw();
void hkIstream_dtor(Guard* guard) throw();
void hkSerializeUtil_detectFormat_hkStreamReader_FormatDetails(void* target, void* a, void* b);

void hkSerializeUtil_detectFormat_char(void* fileName, void* details, void* errorOut)
{
    Guard guard;
    Handle* handle = hkIstream_ctor_char(&guard, fileName);
    hkSerializeUtil_detectFormat_hkStreamReader_FormatDetails(handle->target, details, errorOut);
    hkIstream_dtor(&guard);
}
}   // namespace ns_hkSerializeUtil_detectFormat_char

// @f4 0x141501d40  Havok/common/serialize/util/hkSerializeUtil.cpp:693
namespace ns_hkSerializeUtil_isLoadable {
struct hkStreamReader {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual __int64 s4(__int64);
};
struct hkSerializeDeprecated {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual int s6(__int64);
};

extern unsigned char hkBinaryPackfileWriter_CURRENT_FILE_VERSION[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern unsigned char hkStructureLayout_HostLayoutRules[];
extern unsigned char hkSingleton_hkSerializeDeprecated_s_instance[];
extern "C" void hkStringPtr_ctor(__int64);
extern "C" void hkStringPtr_dtor(__int64);
extern "C" int hkSerializeUtil_detectFormat_hkStreamReader_FormatDetails(__int64, __int64, int);
extern "C" int hkString_strCmp(__int64, __int64);
extern "C" int hkString_memCmp(__int64, __int64, int);
extern "C" __int64 hkTagfileReader_detectFormat(__int64, __int64);
extern "C" __int64 hkVersionUtil_getCurrentVersion();

static __forceinline void dealloc(__int64 allocator, __int64 ptr, unsigned int bytes)
{
    void** vt = *(void***)allocator;
    ((void (*)(__int64, __int64, unsigned int))vt[4])(allocator, ptr, bytes);
}

unsigned int hkSerializeUtil_isLoadable(__int64 sr)
{
    struct { __int64 q[5]; } details;

    __int64 v1004;
    __int64 v1005;
    __int64 v1010;
    __int64 v1019;
    __int64 v1020;
    __int64 detectFormat;
    __int64 v1036;
    __int64 v1050;
    __int64 v1051;
    unsigned int v1052;
    __int64 v1053;
    unsigned int v1067;
    unsigned int v1068;
    __int64 v1069;

    unsigned int memCmp;
    __int64 currentVersion;
    __int64 v1097;
    __int64 v1098;
    __int64 v1099;
    unsigned int v1104;
    __int64 v1113;
    unsigned int v1114;
    __int64 v1115;
    __int64 v1116;
    __int64 v1117;
    unsigned int v1122;
    unsigned int v1131;
    unsigned int v1132;
    unsigned int v1135;
    __int64 v1134;
    unsigned int v1137;
    unsigned int v1166;
    unsigned int v1168;
    __int64 v_lh0;
    __int64 v1003;
    v1003 = (__int64)((__int64)(sr));
    if ((__int64)(sr) != (__int64)0) {
        __int64 v1070;
        v1004 = (__int64)(*(__int64*)((char*)((__int64)(sr))));
        v1005 = (__int64)((__int64)&v_lh0);
        v1010 = (__int64)((hkStreamReader*)((__int64)(sr)))->s4((__int64)(v1005));
        if ((unsigned char)*(unsigned char*)((char*)(v1010)) != (unsigned char)0) {
            v1019 = (__int64)((__int64)&v_lh0);
            v1020 = (__int64)(v1003);
            detectFormat = (__int64)hkTagfileReader_detectFormat((__int64)(v1019), (__int64)(v1020));
            if ((int)*(int*)((char*)(detectFormat)) > (int)1) {
                return (unsigned int)1;
            }
            v1036 = (__int64)((__int64)&details + (__int64)8);
            hkStringPtr_ctor((__int64)(v1036));
            v1050 = (unsigned int)((unsigned int)0);
            v1051 = (__int64)((__int64)&details);
            v1052 = (unsigned int)((unsigned int)0);
            v1053 = (__int64)(v1003);
            *(__int64*)((char*)((__int64)&details) + 24) = (__int64)(v1050);
            *(int*)((char*)((__int64)&details) + 32) = (int)((unsigned int)(v1050));
            *(int*)((char*)((__int64)&details) + 36) = (int)((int)((-2147483647 - 1)));
            hkSerializeUtil_detectFormat_hkStreamReader_FormatDetails((__int64)(v1053), (__int64)(v1051), (int)((int)(v1052)));
            v1067 = (unsigned int)(*(int*)((char*)((__int64)&details)));
            if (v1067 == (int)2) {
                v1068 = (unsigned int)((unsigned int)(v1050) + (unsigned int)4);
                v1069 = (__int64)((__int64)hkStructureLayout_HostLayoutRules);
                v1070 = (__int64)((__int64)&details + (__int64)16);
                memCmp = (int)hkString_memCmp((__int64)(v1070), (__int64)(v1069), (int)((int)(v1068)));
                if (memCmp == (unsigned int)0) {
                    currentVersion = (__int64)hkVersionUtil_getCurrentVersion();
                    v1097 = (__int64)(*(__int64*)((char*)((__int64)&details) + 8));
                    v1098 = (__int64)(v1097 & (__int64)(-2));
                    if (v1098 != (__int64)0) {
                        if (currentVersion == (__int64)0) goto LocalL;
                        v1099 = (__int64)(currentVersion);
                        v1104 = (int)hkString_strCmp((__int64)(v1098), (__int64)(v1099));
                    } else {
                        v1113 = (__int64)(-currentVersion);
                        v1104 = (unsigned int)((currentVersion != (__int64)0) ? (unsigned int)(-1) : (unsigned int)0);
                    }
                    if (v1104 != (unsigned int)0) goto LocalL;
                    v1114 = (unsigned int)((int)(*(int*)hkBinaryPackfileWriter_CURRENT_FILE_VERSION));
                    if ((int)*(int*)((char*)((__int64)&details) + 4) == (int)(v1114)) goto LCopy;
                    goto LocalL;
                }
                v1067 = (unsigned int)(*(int*)((char*)((__int64)&details)));
            }
            if (v1067 != (unsigned int)3) goto LType;
            LocalL:;
            v1115 = (__int64)((__int64)(*(__int64*)hkSingleton_hkSerializeDeprecated_s_instance));
            v1116 = (__int64)((__int64)&details);
            v1117 = (__int64)(*(__int64*)((char*)(v1115)));
            v1122 = (int)((hkSerializeDeprecated*)(v1115))->s6((__int64)(v1116));
            if (v1122 == (unsigned int)0) goto LType;
            LCopy:;
            v1131 = (unsigned int)((int)1);
            goto L141501e35;
            LType:;
            v1131 = (unsigned int)((unsigned int)(v1050));
            L141501e35:;
            v1132 = (unsigned int)(*(int*)((char*)((__int64)&details) + 36));
            *(int*)((char*)((__int64)&details) + 32) = (int)((unsigned int)(v1050));
            if ((int)(v1132) >= (int)0) {
                v1134 = (__int64)(*(__int64*)((char*)((__int64)&details) + 24));
                v1135 = (unsigned int)(v1132 & (unsigned int)1073741823);
                v1137 = (unsigned int)(v1135 + v1135);
                dealloc((__int64)hkContainerHeapAllocator_s_alloc, v1134, v1137);
            }
            *(__int64*)((char*)((__int64)&details) + 24) = (__int64)(v1050);
            *(int*)((char*)((__int64)&details) + 36) = (int)((int)((-2147483647 - 1)));
            hkStringPtr_dtor((__int64)((__int64)&details + (__int64)8));
            v1166 = (unsigned int)(v1131);
            return (unsigned int)(v1166);
        }
    }
    v1168 = (unsigned int)((unsigned int)0);
    return (unsigned int)(v1168);
}
}   // namespace ns_hkSerializeUtil_isLoadable

// @f4 0x141501ea0  Havok/common/serialize/util/hkSerializeUtil.cpp:327
namespace ns_classSignaturesUpToDate {
namespace hkString {
    int strCmp(const char* a, const char* b);
    int strLen(const char* text);
}


class hkPackfileSectionHeader;

class hkPackfileHeader {
public:
    const hkPackfileSectionHeader* getSectionHeader(const void* data, int index) const;

    int m_magic[2];
    int m_userTag;
    int m_fileVersion;
    unsigned char m_layoutRules[4];
    int m_numSections;
};

class hkTypeInfoRegistry {
public:
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual const hkClass* getClass(const char* className);
};

class hkPackfileSectionHeader {
public:
    char m_sectionTag[20];
    int m_dataStart;
    int m_dataSize;
    int m_padding[9];
};

struct hkPackfileObject {
    unsigned int m_signature;
    unsigned char m_type;
    unsigned char m_name[1];
};

extern const char* hkBinaryPackfileWriter_SECTION_TAG_CLASSNAMES;

bool& classSignaturesUpToDate(bool& result, const void* packfileHeader, hkTypeInfoRegistry* classReg)
{
    int offset = 0;
    int i = 0;
    const hkPackfileHeader* header = static_cast<const hkPackfileHeader*>(packfileHeader);
    const hkPackfileSectionHeader* section = header->getSectionHeader(packfileHeader, 0);

    for (; i < header->m_numSections; ++i)
    {
        if (hkString::strCmp(section->m_sectionTag, hkBinaryPackfileWriter_SECTION_TAG_CLASSNAMES) == 0)
        {
            while (offset < section->m_dataSize - 6)
            {
                int position = section->m_dataStart + offset;
                const hkPackfileObject* object =
                    reinterpret_cast<const hkPackfileObject*>(static_cast<const char*>(packfileHeader) + position);
                unsigned int signature = object->m_signature;
                if (object->m_name[0] == 0xFF)
                    break;
                if (object->m_type != 9)
                {
                    result = false;
                    return result;
                }
                const hkClass* klass = classReg->getClass(reinterpret_cast<const char*>(object->m_name));
                if (!klass)
                {
                    result = false;
                    return result;
                }
                if (signature != klass->getSignature(0))
                {
                    result = false;
                    return result;
                }
                offset += hkString::strLen(reinterpret_cast<const char*>(object->m_name)) + 6;
            }
            result = true;
            return result;
        }
        ++section;
    }
    result = false;
    return result;
}
}   // namespace ns_classSignaturesUpToDate

// @f4 0x141502d70  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_char_hkSerializeUtil {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

typedef uint8_t Elem;

Elem* hkAllocateStack_char_hkSerializeUtil(int n) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((n * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_char_hkSerializeUtil

// @f4 0x141502dc0  Havok/common/base/memory/router/hkMemoryRouter.h:385
// src: Havok (hkDeallocateStack): returns a block to the thread's LIFO allocator; frees in place when it is the
// last block of the current slab, otherwise hands it to hkLifoAllocator::slowBlockFree (slowBlockFree).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)


void LocalHkDeallocateStack(void* p, int numBytes)
{
    int alignedBytes = (numBytes + 127) & ~127;
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, alignedBytes);
}

// @f4 0x141502f00  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_char_ctor_hkSerializeUtil {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<char>::hkLocalBuffer(int numElements, const char* what)
{
    m_p = hkAllocateStackInline<char>(numElements);
    m_size = numElements;
}
}   // namespace ns_hkLocalBuffer_char_ctor_hkSerializeUtil

// @f4 0x141502fa0  Havok/common/base/container/stringmap/hkstringmap.h:48
namespace ns_hkStringMap_hkTypeInfo_hkContainerHeapAllocator_ctor {
// src: reasoned; an empty tag type passed by value
struct Tag {
    bool value;
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* object, Tag tag);

// src: reasoned; hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor with an empty tag argument, returning the object. Name unknown.
void* hkStringMap_hkTypeInfo_hkContainerHeapAllocator_ctor(void* object)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(object, Tag());
    return object;
}
}   // namespace ns_hkStringMap_hkTypeInfo_hkContainerHeapAllocator_ctor

// @f4 0x141502fe0
namespace ns_hkSerializeUtil_FormatDetails_ctor {
void hkStringPtr_ctor(void* self) throw();

struct FormatDetails
{
    char pad00[8];
    char member[0x10];          // 0x08
    void* m_truePredicates_m_data;                 // 0x18
    int m_truePredicates_m_size;                   // 0x20
    uint32_t m_truePredicates_m_capacityAndFlags;  // 0x24
};

FormatDetails* hkSerializeUtil_FormatDetails_ctor(FormatDetails* self)
{
    hkStringPtr_ctor(&self->member);
    self->m_truePredicates_m_data = 0;
    self->m_truePredicates_m_size = 0;
    self->m_truePredicates_m_capacityAndFlags = 0x80000000;
    return self;
}
}   // namespace ns_hkSerializeUtil_FormatDetails_ctor

// @f4 0x141503040
namespace ns_hkBinaryTagfile_Header_ctor {
struct hkStringPtr
{
	char data[0x10];
};

struct Header
{
	char pad00[0x10];
	hkStringPtr m_sdk;
	unsigned __int64 m_truePredicates_m_data;
	unsigned int m_truePredicates_m_size;
	unsigned int m_truePredicates_m_capacityAndFlags;
};
void hkStringPtr_ctor(void* apThis);

Header* hkBinaryTagfile_Header_ctor(Header* apThis)
{
	hkStringPtr_ctor(&apThis->m_sdk);
	apThis->m_truePredicates_m_capacityAndFlags = 0x80000000;
	apThis->m_truePredicates_m_data = 0;
	apThis->m_truePredicates_m_size = 0;
	return apThis;
}
}   // namespace ns_hkBinaryTagfile_Header_ctor

// @f4 0x141503070
extern "C" {
    void hkStringPtr_ctor(void* param);
}

struct TargetObject {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint64_t unk_0x10;
    uint64_t field_0x18;
    uint32_t field_0x20;
    uint32_t field_0x24;
};

void* hkXmlTagfile_Header_ctor(TargetObject* self) {
    hkStringPtr_ctor((uint8_t*)self + 8);
    self->field_0x18 = 0;
    self->field_0x20 = 0;
    self->field_0x24 = 0x80000000;
    return self;
}

// @f4 0x1415030a0  Havok/common/serialize/packfile/hkPackfileWriter.h:67
namespace ns_hkPackfileWriter_Options_ctor_hkSerializeUtil {
// src: Havok copy-constructor shape (hkArray(const hkArray&) appends the source items through the container heap
// allocator). Copies a record's scalars and pointer, then its array. Record name unknown.

struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct Element;

// src: Havok (hkArray<T>: data, size, capacity | DONT_DEALLOCATE_FLAG)
struct ElementArray
{
    ElementArray(const ElementArray& a);

    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayBase_unsigned_short_append(ElementArray* array, hkContainerHeapAllocator* allocator, const Element* items, int count);   // _append

ElementArray::ElementArray(const ElementArray& a) : m_data(0), m_size(0), m_capacityAndFlags(0x80000000)
{
    hkArrayBase_unsigned_short_append(this, &hkContainerHeapAllocator_s_alloc, a.m_data, a.m_size);
}

struct HavokRecord
{
    HavokRecord(const HavokRecord& rhs);

    uint32_t first;        // 00
    uint32_t second;       // 04
    uint8_t flagA;         // 08
    uint8_t flagB;         // 09
    void* object;          // 10
    ElementArray items;    // 18
};

HavokRecord::HavokRecord(const HavokRecord& rhs)
    : first(rhs.first), second(rhs.second), flagA(rhs.flagA), flagB(rhs.flagB), object(rhs.object), items(rhs.items)
{
}
}   // namespace ns_hkPackfileWriter_Options_ctor_hkSerializeUtil

// @f4 0x141503120  Havok/common/serialize/util/hkSerializeUtil.cpp:788
namespace ns_PeekStreamReader_ctor {
class hkStreamReader;
extern void* PeekStreamReader_vftable[]; // ??_7PeekStreamReader@?A0xf0ca5a43@@6B@

struct PeekStreamReader;
void PeekStreamReader_expandPeekBuffer(PeekStreamReader* reader, uint32_t size); // allocate the peek buffer

// src: RTTI (PeekStreamReader, anonymous namespace; Havok stream reader base)
struct PeekStreamReader
{
    PeekStreamReader* PeekStreamReader_ctor(hkStreamReader* stream); // constructor

    void**   vtable;   // 0x00
    uint32_t header;   // 0x08, Havok object header 0xffff0001
    uint8_t  unk0C[4];
    void*    stream;   // 0x10
    struct Buffer
    {
        void Init()
        {
            capacity = 0x80000000;
            data = NULL;
            size = 0;
        }
        void*    data;     // 0x18
        uint32_t size;     // 0x20
        uint32_t capacity; // 0x24
    } buffer;
    uint32_t position; // 0x28
};

PeekStreamReader* PeekStreamReader::PeekStreamReader_ctor(hkStreamReader* underlying)
{
    stream = underlying;
    header = 0xffff0001;
    vtable = PeekStreamReader_vftable;
    buffer.Init();
    position = 0;
    PeekStreamReader_expandPeekBuffer(this, 0x200);
    return this;
}
}   // namespace ns_PeekStreamReader_ctor

// @f4 0x141503170
namespace ns_hkSerializeDeprecated_XmlPackfileHeader_ctor {
extern void hkStringPtr_ctor(void* self) throw();

struct XmlPackfileHeader {
    void* pad0;
    char m1[8];
    char m2[0x10];
    void* m_truePredicates_m_data;
    int m_truePredicates_m_size;
    int m_truePredicates_m_capacityAndFlags;
};

XmlPackfileHeader* hkSerializeDeprecated_XmlPackfileHeader_ctor(XmlPackfileHeader* self)
{
    hkStringPtr_ctor(&self->m1);
    hkStringPtr_ctor(&self->m2);
    self->m_truePredicates_m_data = 0;
    self->m_truePredicates_m_size = 0;
    self->m_truePredicates_m_capacityAndFlags = 0x80000000;
    return self;
}
}   // namespace ns_hkSerializeDeprecated_XmlPackfileHeader_ctor

// @f4 0x141503220  Havok/common/serialize/packfile/binary/hkPackfileHeader.h:28
namespace ns_hkPackfileHeader_ctor {
struct hkPackfileHeader;

struct hkPackfileHeader
{
	unsigned int u0;
	unsigned int u4;
	char pad08[0x20];
	unsigned char u28;
	char pad29[0xf];
	unsigned int m_flags;
};

void hkString_memSet(hkPackfileHeader*, unsigned int, unsigned int);

hkPackfileHeader* hkPackfileHeader_ctor(hkPackfileHeader* apThis, unsigned int auiArg1)
{
	hkString_memSet(apThis, (unsigned int)auiArg1 | 0xffffffff, 0x40);
	apThis->u0 = 0x57e0e057;
	apThis->u4 = 0x10c0c010;
	apThis->u28 = 0;
	apThis->m_flags = 0;
	return apThis;
}
}   // namespace ns_hkPackfileHeader_ctor

// @f4 0x1415032a0  Havok/common/base/reflection/registry/hkTypeInfoRegistry.h:23
namespace ns_hkTypeInfoRegistry_ctor {
// Vtable of the type-info registry.  src: RTTI (class key)
extern "C" char hkTypeInfoRegistry_vftable[];


// Constructs the cached hash map at +0x10.  src: reasoned name
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* map, hkStringMapOperations ops);

// Type-info registry object constructed here.  src: PDB 1.10.155
struct hkTypeInfoRegistry {
    void** vtable;      // +0
    uint32_t memSizeAndRefCount; // +8
    char pad00c[4];
    char map10[0x18];   // +0x10
    uint32_t finishFlag;       // +0x28
    uint32_t informMemoryTracker; // +0x2c
};

// Constructs a type-info registry with the given finish and memory-tracker flags.  src: PDB 1.10.155
hkTypeInfoRegistry* hkTypeInfoRegistry_ctor(hkTypeInfoRegistry* self, int finishFlag, int informMemoryTracker)
{
    self->vtable = (void**)hkTypeInfoRegistry_vftable;
    self->memSizeAndRefCount = 0xffff0001;
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(self->map10, hkStringMapOperations());
    self->finishFlag = finishFlag;
    self->informMemoryTracker = informMemoryTracker;
    return self;
}
}   // namespace ns_hkTypeInfoRegistry_ctor

// @f4 0x141503330  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkDataClassImpl_hkContainerTempAllocator_dtor {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerTempAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkDataClassImpl_hkContainerTempAllocator_dtor();
};

void BufferStub::hkArray_hkDataClassImpl_hkContainerTempAllocator_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerTempAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkDataClassImpl_hkContainerTempAllocator_dtor

// @f4 0x1415033a0  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_char_dtor_hkSerializeUtil {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return allocator.blockAlloc(numBytes);
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<char>::~hkLocalBuffer()
{
    hkDeallocateStackInline(m_p, m_size);
}
}   // namespace ns_hkLocalBuffer_char_dtor_hkSerializeUtil

// @f4 0x141503410  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkClassNameRegistry_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkClassNameRegistry_dtor

// @f4 0x141503470  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkResource_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkResource_dtor

// @f4 0x141503500
namespace ns_hkSerializeUtil_FormatDetails_dtor {
// Havok's memory allocator interface.
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int a_numBytes);
	virtual void blockFree(void* a_ptr, int a_numBytes);
	virtual void* bufAlloc(int& a_reqNumBytesInOut);
	virtual void bufFree(void* a_ptr, int a_numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


struct FormatDetails;
void hkStringPtr_dtor(void* a_member);

struct FormatDetails
{
	void hkSerializeUtil_FormatDetails_dtor();

	uint64_t unk00;              // 00
	uint64_t m_version;         // 08
	uint64_t unk10;              // 10
	hkArray<uint16_t> m_values;  // 18
};

void FormatDetails::hkSerializeUtil_FormatDetails_dtor()
{
	m_values.clearAndDeallocate();
	hkStringPtr_dtor(&m_version);
}
}   // namespace ns_hkSerializeUtil_FormatDetails_dtor

// @f4 0x141503570
namespace ns_hkBinaryTagfile_Header_dtor {
// The global allocator exposes a function table; its fifth slot frees a block.
struct AllocatorVtable {
    void* reserved0;
    void* reserved1;
    void* reserved2;
    void* reserved3;
    void (*Release)(void* allocator, void* block, uint32_t byteCount);
};

struct GlobalAllocator {
    AllocatorVtable* vtable;
};

extern GlobalAllocator hkContainerHeapAllocator_s_alloc;

void hkStringPtr_dtor(BSSpinLock* lock);

// A buffer record with an inline lock and a heap-allocated payload.
struct Header {
    void* unk00;
    void* unk08;
    BSSpinLock lock;
    void* unk18;
    void* m_truePredicates_m_data;
    uint32_t m_truePredicates_m_size;
    uint32_t m_truePredicates_m_capacityAndFlags;
};

// hkBinaryTagfile_Header_dtor: releases the payload and resets the record before unlocking.
void hkBinaryTagfile_Header_dtor(Header* self)
{
    uint32_t storedCapacity = self->m_truePredicates_m_capacityAndFlags;
    self->m_truePredicates_m_size = 0;

    if (static_cast<int32_t>(storedCapacity) >= 0) {
        hkContainerHeapAllocator_s_alloc.vtable->Release(&hkContainerHeapAllocator_s_alloc, self->m_truePredicates_m_data, (storedCapacity & 0x3fffffffu) * 2u);
    }

    self->m_truePredicates_m_data = nullptr;
    self->m_truePredicates_m_capacityAndFlags = 0x80000000u;
    hkStringPtr_dtor(&self->lock);
}
}   // namespace ns_hkBinaryTagfile_Header_dtor

// @f4 0x1415035d0
namespace ns_hkXmlTagfile_Header_dtor {
struct WideBufferOwnerStorage
{
    void* vtable;
    void* baseState;
    void* context;
    void* data;
    unsigned int size;
    int capacityAndFlags;
};

struct WideBufferAllocator
{
    void** vtable;
};

extern WideBufferAllocator hkContainerHeapAllocator_s_alloc;
extern void hkStringPtr_dtor(void* base);

// src: reasoned name; frees owned wide-character storage before destroying the base state.
void DestroyWideBufferOwner(WideBufferOwnerStorage* owner)
{
    owner->size = 0;
    if (owner->capacityAndFlags >= 0) {
        unsigned int capacity = owner->capacityAndFlags & 0x3fffffff;
        typedef void (*FreeBlock)(WideBufferAllocator*, void*, unsigned int);
        ((FreeBlock)hkContainerHeapAllocator_s_alloc.vtable[4])(&hkContainerHeapAllocator_s_alloc, owner->data, capacity * 2);
    }
    owner->data = 0;
    owner->capacityAndFlags = static_cast<int>(0x80000000u);
    hkStringPtr_dtor(&owner->baseState);
}
}   // namespace ns_hkXmlTagfile_Header_dtor

// @f4 0x141503630
namespace ns_hkPackfileWriter_Options_dtor {
struct HavokAllocator;
typedef void (*ReleaseBlock)(HavokAllocator* allocator, void* block, int32_t bytes);

struct HavokAllocator
{
    const ReleaseBlock* vtable;
};

struct Options
{
    void* vtable;
    uint32_t referenceState;
    void* m_contentsVersion;
    uint16_t* m_truePredicates_m_data;
    int32_t m_truePredicates_m_size;
    int32_t m_truePredicates_m_capacityAndFlags;
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

void hkPackfileWriter_Options_dtor(Options* owner)
{
    const int32_t capacityAndFlags = owner->m_truePredicates_m_capacityAndFlags;
    owner->m_truePredicates_m_size = 0;
    if (capacityAndFlags >= 0)
    {
        HavokAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->vtable[4](allocator, owner->m_truePredicates_m_data, (capacityAndFlags & 0x3fffffff) * sizeof(uint16_t));
    }
    owner->m_truePredicates_m_data = 0;
    owner->m_truePredicates_m_capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkPackfileWriter_Options_dtor

// @f4 0x1415036a0
namespace ns_hkTagfileWriter_Options_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Options {
    uint32_t field00;
    uint32_t unk04;
    void* m_truePredicates_m_data;
    uint32_t m_truePredicates_m_size;
    int32_t m_truePredicates_m_capacityAndFlags;
};

void hkTagfileWriter_Options_dtor(Options* buffer)
{
    int32_t count = buffer->m_truePredicates_m_capacityAndFlags;
    buffer->m_truePredicates_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->m_truePredicates_m_data, bytes);
    }
    buffer->m_truePredicates_m_data = 0;
    buffer->m_truePredicates_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkTagfileWriter_Options_dtor

// @f4 0x141503710
namespace ns_PeekStreamReader_dtor {
extern "C" void* hkBaseObject_vftable;
extern "C" char hkContainerTempAllocator_s_alloc;

struct hkBaseObject {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" void PeekStreamReader_dtor(hkBaseObject* self)
{
    uint32_t flags = self->unk24;
    self->unk20 = 0;
    if (static_cast<int32_t>(flags) >= 0) {
        void* p = self->unk18;
        void** vt = *reinterpret_cast<void***>(&hkContainerTempAllocator_s_alloc);
        typedef void (*Fn)(void*, void*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vt[4]);
        fn(&hkContainerTempAllocator_s_alloc, p, flags & 0x3FFFFFFF);
    }
    self->unk18 = nullptr;
    self->unk24 = 0x80000000;
    self->vtable = &hkBaseObject_vftable;
}
}   // namespace ns_PeekStreamReader_dtor

// @f4 0x141503770
namespace ns_hkSerializeDeprecated_XmlPackfileHeader_dtor {
extern "C" void* hkContainerHeapAllocator_s_alloc;
extern "C" void hkStringPtr_dtor(void* self);

struct XmlPackfileHeader {
    uint64_t unk00;
    uint64_t m_contentsVersion;
    uint64_t m_topLevelObject;
    uint64_t unk18;
    void* m_truePredicates_m_data;
    uint32_t m_truePredicates_m_size;
    uint32_t m_truePredicates_m_capacityAndFlags;
};

extern "C" void hkSerializeDeprecated_XmlPackfileHeader_dtor(XmlPackfileHeader* self)
{
    uint32_t flags = self->m_truePredicates_m_capacityAndFlags;
    self->m_truePredicates_m_size = 0;
    if (static_cast<int32_t>(flags) >= 0) {
        void* p = self->m_truePredicates_m_data;
        void** vt = *reinterpret_cast<void***>(&hkContainerHeapAllocator_s_alloc);
        typedef void (*Fn)(void*, void*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vt[4]);
        fn(&hkContainerHeapAllocator_s_alloc, p, (flags & 0x3FFFFFFFU) * 2);
    }
    self->m_truePredicates_m_data = nullptr;
    self->m_truePredicates_m_capacityAndFlags = 0x80000000U;
    hkStringPtr_dtor(&self->m_topLevelObject);
    hkStringPtr_dtor(&self->m_contentsVersion);
}
}   // namespace ns_hkSerializeDeprecated_XmlPackfileHeader_dtor

// @f4 0x1415038b0
extern void* hkBaseObject_vftable[];
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void* apThis);

void hkTypeInfoRegistry_dtor(void** apThis)
{
	hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(apThis + 2);
	*apThis = hkBaseObject_vftable;
}

// @f4 0x141503900  Havok/common/serialize/tagfile/hkTagfileWriter.h:21
namespace ns_hkTagfileWriter_AddDataObjectListener_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkTagfileWriter_AddDataObjectListener_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkTagfileWriter_AddDataObjectListener_operator_delete

// @f4 0x141503950  Havok/common/serialize/util/hkSerializeUtil.cpp:784
namespace ns_PeekStreamReader_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void PeekStreamReader_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_PeekStreamReader_operator_delete

// @f4 0x1415039a0  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.h:17
namespace ns_hkBinaryTagfileWriter_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkBinaryTagfileWriter_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkBinaryTagfileWriter_operator_delete

// @f4 0x1415039f0  Havok/common/serialize/tagfile/hkTagfileReader.h:18
namespace ns_hkTagfileReader_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkTagfileReader_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkTagfileReader_operator_delete

// @f4 0x141503a40  Havok/common/serialize/tagfile/hkTagfileWriter.h:16
namespace ns_hkTagfileWriter_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkTagfileWriter_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkTagfileWriter_operator_delete

// @f4 0x141503a90  Havok/common/base/reflection/registry/hkTypeInfoRegistry.h:22
namespace ns_hkTypeInfoRegistry_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkTypeInfoRegistry_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkTypeInfoRegistry_operator_delete

// @f4 0x141503ae0  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.h:18
namespace ns_hkXmlTagfileReader_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkXmlTagfileReader_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkXmlTagfileReader_operator_delete

// @f4 0x141503b30  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.h:17
namespace ns_hkXmlTagfileWriter_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkXmlTagfileWriter_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkXmlTagfileWriter_operator_delete

// @f4 0x141503c90
namespace ns_hkTagfileWriter_AddDataObjectListener_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTagfileWriter_AddDataObjectListener_scalar_deleting_dtor

// @f4 0x141503cf0
namespace ns_ForwardingPackfileListerer_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // memory router TLS slot


// src: RTTI (`anonymous namespace'::ForwardingPackfileListerer, virtual slot 0: deleting destructor)
class ForwardingPackfileListener : public hkReferencedObject
{
public:
    void* ForwardingPackfileListerer_scalar_deleting_dtor(uint32_t flags);

    char pad10[0x28 - 0x10];
};

// Destroys the listener and returns its memory to the Havok heap when bit 0 of the flags is set.
void* ForwardingPackfileListener::ForwardingPackfileListerer_scalar_deleting_dtor(uint32_t flags)
{
    this->ForwardingPackfileListener::~ForwardingPackfileListener();
    if (flags & 1)
        operator delete(this, sizeof(ForwardingPackfileListener));
    return this;
}
}   // namespace ns_ForwardingPackfileListerer_scalar_deleting_dtor

// @f4 0x141503d50
namespace ns_PeekStreamReader_scalar_deleting_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerTempAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerTempAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern unsigned hkMemoryRouter_s_memoryRouter;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct hkMemoryAllocator{virtual void v0();virtual void blockAlloc();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;hkMemoryAllocator* callback;};extern void* hkBaseObject_vftable[];struct PeekStreamReader{void* vtable;unsigned short field08,size;unsigned field0c;void* field10;ArrayStorage array;void* field28;PeekStreamReader* PeekStreamReader_scalar_deleting_dtor(unsigned);};PeekStreamReader* PeekStreamReader::PeekStreamReader_scalar_deleting_dtor(unsigned flags){array.release(1);vtable=hkBaseObject_vftable;if(flags&1){unsigned bytes=size==0xffff?0x30:size;ThreadData* thread=(ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);thread->callback->Notify(this,bytes);}return this;}
}   // namespace ns_PeekStreamReader_scalar_deleting_dtor

// @f4 0x141503df0
namespace ns_hkBinaryTagfileWriter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkBinaryTagfileWriter_scalar_deleting_dtor

// @f4 0x141503e50
namespace ns_hkTagfileReader_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTagfileReader_scalar_deleting_dtor

// @f4 0x141503eb0
namespace ns_hkTagfileWriter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTagfileWriter_scalar_deleting_dtor

// @f4 0x141503f10
namespace ns_hkTypeInfoRegistry_scalar_deleting_dtor {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void* self);

extern char hkBaseObject_vftable;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t size);
};

struct TlsBlock
{
    char pad00[0x58];
    hkMemoryAllocator* allocator;
};

struct hkTypeInfoRegistry
{
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

hkTypeInfoRegistry* hkTypeInfoRegistry_scalar_deleting_dtor(hkTypeInfoRegistry* self, int flags)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor((char*)self + 0x10);
    self->vtable = &hkBaseObject_vftable;

    if (flags & 1)
    {
        uint32_t size = 0x30;
        if (self->memSize != 0xffff)
            size = self->memSize;

        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->allocator->blockFree(self, size);
    }

    return self;
}
}   // namespace ns_hkTypeInfoRegistry_scalar_deleting_dtor

// @f4 0x141503f80
namespace ns_hkXmlTagfileReader_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;


class hkMemoryRouter {
public:
    uint64_t pad00[11];
    hkMemoryAllocator* m_heap;
};


class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_pad08;
    uint16_t m_memSizeAndFlags;
    uint32_t m_referenceCount;

    static void operator delete(void* p) {
        hkReferencedObject* obj = static_cast<hkReferencedObject*>(p);
        uint16_t memSize = obj->m_memSizeAndFlags;
        int size = sizeof(hkReferencedObject);
        if (memSize != 0xffff) {
            size = memSize;
        }
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(obj, size);
    }
};

// src: PC_PDB_2019 0x141503f80
void* hkXmlTagfileReader_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags) {
    self->hkBaseObject::~hkBaseObject();
    if (flags & 1) {
        hkReferencedObject::operator delete(self);
    }
    return self;
}
}   // namespace ns_hkXmlTagfileReader_scalar_deleting_dtor

// @f4 0x141503fe0
namespace ns_hkXmlTagfileWriter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkXmlTagfileWriter_scalar_deleting_dtor

// @f4 0x141504050  Havok/common/base/container/array/hkarray.inl:406
namespace ns_hkArrayBase_unsigned_short_append {
struct ArrayAllocator;

struct WordArray
{
    uint16_t* entries;
    int32_t size;
    int32_t capacityAndFlags;
};

struct ReserveResult
{
    int32_t code;
};

void hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator,
                   WordArray* array, int32_t capacity, int32_t elementSize);

inline void ReserveWords(WordArray* array, ArrayAllocator* allocator, int32_t size)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        const int32_t grownCapacity = capacity * 2;
        ReserveResult result;
        hkArrayUtil_reserve(&result, allocator, array,
                      size < grownCapacity ? grownCapacity : size, sizeof(uint16_t));
    }
}

void hkArrayBase_unsigned_short_append(WordArray* array, ArrayAllocator* alloc,
                   const uint16_t* a, int32_t numtoinsert)
{
    const int32_t size = array->size + numtoinsert;
    if (size > (array->capacityAndFlags & 0x3fffffff))
    {
        ReserveWords(array, alloc, size);
    }

    uint16_t* destination = array->entries + array->size;
    for (int32_t index = 0; index < numtoinsert; ++index)
    {
        destination[index] = a[index];
    }
    array->size = size;
}
}   // namespace ns_hkArrayBase_unsigned_short_append

// @f4 0x1415040f0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkDataClassImpl_clearAndDeallocate {

// An hkArray of 8-byte elements (pointers).  src: Havok SDK (hkArrayBase layout and flags)
class hkPointerArray {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void clearAndDeallocate(hkMemoryAllocator& alloc);

    void** m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok SDK (hkArrayBase::_clearAndDeallocate)
void hkPointerArray::clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(void*));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkDataClassImpl_clearAndDeallocate

// @f4 0x141504150  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_char_expandBy {
// src: Havok (hkArrayBase<T>::_expandBy for a 1-byte element): grows the array by n elements (reserving
// max(new size, twice the capacity) through hkArrayUtil::_reserve when needed) and returns the first new element.


struct Element
{
    char data[0x1];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class LocalHkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
T* LocalHkArrayBase<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    if (getCapacity() < newSize) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (newSize < capacity2) ? capacity2 : newSize;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size += n;
    return m_data + oldSize;
}

template class LocalHkArrayBase<Element>;
}   // namespace ns_hkArrayBase_char_expandBy

// @f4 0x1415041c0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_unsigned_short_pushBack {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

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

    // src: PC_PDB_2019 0x1415041c0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<unsigned short>::_pushBack(hkMemoryAllocator& alloc, unsigned short const& t);
}   // namespace ns_hkArrayBase_unsigned_short_pushBack

// @f4 0x141504210  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_char_reserveExactly {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArrayBase_char_reserveExactly(hkArray8* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        hkArrayUtil_reserve(res, alloc, self, n, 1);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_char_reserveExactly

// @f4 0x141504260  Havok/common/serialize/util/hkSerializeUtil.cpp:258
namespace ns_ForwardingPackfileListerer_addDataObjectCallback {
// src: PC_PDB_2019 0x141504260

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}
    void addExternalReference() const
    {
        ++m_externalCount;
        ++m_count;
    }

    mutable unsigned short m_externalCount; // 08
    mutable short m_memSize;                // 0a
    mutable int m_count;                    // 0c
};


class hkDataClass
{
public:
    hkDataClass(const hkDataClassImpl* impl) : m_impl(impl) {}
    const char* getName() const { return m_impl->getName(); }
    const hkDataClassImpl* m_impl;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkDataObject_Handle getHandle() const = 0; // 08
    virtual const hkDataClassImpl* getClass() const = 0; // 10
};

class hkDataObject
{
public:
    hkDataObject() : m_impl(0) {}
    hkDataObject(hkDataObjectImpl* impl) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }
    hkDataObject(const hkDataObject& other) : m_impl(other.m_impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }

    bool isNull() const { return m_impl == 0; }

    hkDataClass getClass() const { return hkDataClass(m_impl->getClass()); }

    hkDataObject_Handle getHandle() const
    {
        hkDataObject_Handle h = { 0, 0 };
        return m_impl ? m_impl->getHandle() : h;
    }

    hkDataObjectImpl* m_impl;
};

class hkDataWorldNative
{
public:
    hkDataObjectImpl* wrapObject(void* object, const hkClass& klass) const;
};


class hkPackfileWriter
{
public:
    class AddObjectListener : public hkReferencedObject
    {
    public:
        virtual void addObjectCallback(void*& objectOut, const hkClass*& klassOut) = 0; // 20
    };
};

class hkTagfileWriter
{
public:
    class AddDataObjectListener : public hkReferencedObject
    {
    public:
        virtual hkDataObject addDataObjectCallback(const hkDataObject& object) = 0; // 20
    };
};

namespace
{
    class ForwardingPackfileListerer : public hkTagfileWriter::AddDataObjectListener
    {
    public:
        virtual hkDataObject addDataObjectCallback(const hkDataObject& object);

        hkPackfileWriter::AddObjectListener* m_listener; // 10
        hkDataWorldNative* m_world;                      // 18
        const hkClassNameRegistry* m_classNameRegistry;  // 20
    };

    hkDataObject ForwardingPackfileListerer::addDataObjectCallback(const hkDataObject& object)
    {
        if (m_listener && !object.isNull())
        {
            const hkDataClassImpl* classPtr = object.getClass().m_impl;
            const char* name = classPtr->getName();
            const hkClass* objPtr = m_classNameRegistry->getClassByName(name);

            hkDataObject_Handle handle = object.getHandle();
            const hkClass* klass = handle.p1 ? (const hkClass*)handle.p1 : objPtr;

            void* objectOut = handle.p0;
            const hkClass* klassOut = klass;
            m_listener->addObjectCallback(objectOut, klassOut);

            if (objectOut != handle.p0 || klassOut != klass)
            {
                if (objectOut)
                    return hkDataObject(m_world->wrapObject(objectOut, *klassOut));
                return hkDataObject();
            }
        }

        return object;
    }
}
}   // namespace ns_ForwardingPackfileListerer_addDataObjectCallback

// @f4 0x1415043f0  Havok/common/serialize/serialize/hkContentPredicate.h:83
// src: reasoned; a 16-byte value of four floats
struct Vector4 {
    float x;
    float y;
    float z;
    float w;
};

// src: reasoned layout: a callback stored at +0x10
struct hkContentPredicate {
    void* unk00;                                       // 00
    void* m_predicateName;                                       // 08
    void* (*function)(const __m128* value);            // 10
    void* applyPredicate(const Vector4* value) const;
};

// src: reasoned; calls the stored callback with a local copy of the value. Name unknown.
void* hkContentPredicate::applyPredicate(const Vector4* value) const
{
    __m128 copy = _mm_loadu_ps(&value->x);
    return function(&copy);
}

// @f4 0x141504420  Havok/common/base/reflection/registry/hkTypeInfoRegistry.h:52
namespace ns_hkTypeInfoRegistry_cleanupLoadedObject {
struct hkTypeInfoRegistry;

struct hkTypeInfoRegistry
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkTypeInfo_cleanupLoadedObject(void*, void*);
void* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void*, void*, int);

void* hkTypeInfoRegistry_cleanupLoadedObject(hkTypeInfoRegistry* apArg1, void* obj, void* className)
{
    void* result = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&apArg1->m10, className, 0);
    if (result != 0)
    {
        hkTypeInfo_cleanupLoadedObject(result, obj);
    }
    return result;
}
}   // namespace ns_hkTypeInfoRegistry_cleanupLoadedObject

// @f4 0x141504470  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkDataClassImpl_hkContainerTempAllocator_clearAndDeallocate {
// The heap every array's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_hkDataClassImpl_hkContainerTempAllocator_clearAndDeallocate(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        hkMemoryAllocator* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->bufFree(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkDataClassImpl_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1415044d0  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_char_hkContainerTempAllocator_expandBy {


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


struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerTempAllocator::s_alloc
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerTempAllocator::get(const void*)
{
    return hkContainerTempAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1415044d0
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template char* hkArray<char, hkContainerTempAllocator>::expandBy(int n);
}   // namespace ns_hkArray_char_hkContainerTempAllocator_expandBy

// @f4 0x141504540  Havok/common/serialize/util/hkSerializeUtil.cpp:829
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_PeekStreamReader_expandPeekBuffer {
#define HK_DISABLE_MATH_CONSTRUCTORS
namespace {
class PeekStreamReader : public hkStreamReader {
    hkStreamReader* m_underlyingStream;
    hkArray<char,hkContainerTempAllocator> m_peekBuffer;
    int m_curPos;
    void expandPeekBuffer(int nbytes);
};
// src: PC_PDB_2019 0x141504540
void PeekStreamReader::expandPeekBuffer(int nbytes) {
    const int newSize=hkMath::max2(m_peekBuffer.getSize()+nbytes+1,static_cast<int>(m_peekBuffer.getSize()*1.5));
    m_peekBuffer.setSize(newSize);
    const int available=m_underlyingStream->peek(m_peekBuffer.begin(),m_peekBuffer.getSize());
    m_peekBuffer.setSize(available);
}
}

}   // namespace ns_PeekStreamReader_expandPeekBuffer
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141504620  Havok/common/base/reflection/registry/hkTypeInfoRegistry.h:37
namespace ns_hkTypeInfoRegistry_finishLoadedObject {
void* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void* context, void* allocator, void* unused);
void hkTypeInfo_finishLoadedObject(void* object, void* key, uint32_t value);

struct hkTypeInfoRegistry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_map_m_map_m_elem;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t m_finishFlag;
};

void* hkTypeInfoRegistry_finishLoadedObject(const hkTypeInfoRegistry* context, void* obj, void* className)
{
    void* object = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator((uint8_t*)context + 0x10, className, 0);
    if (object != nullptr)
    {
        hkTypeInfo_finishLoadedObject(object, obj, context->m_finishFlag);
        return object;
    }
    return nullptr;
}
}   // namespace ns_hkTypeInfoRegistry_finishLoadedObject

// @f4 0x1415046b0  Havok/common/serialize/data/hkDataObject.inl:144
namespace ns_hkDataObject_getClass {
struct Object;
struct hkDataObjectImpl;
struct Object3;

struct Object
{
    hkDataObjectImpl* m0; // +0x0
};

struct hkDataObjectImpl
{
    virtual void vf0();
    virtual void getHandle();
    virtual void* getClass(void*);
};

struct Object3
{
    void* m0; // +0x0
};


void* hkDataObject_getClass(Object* apArg1, Object3* apArg2)
{
    apArg2->m0 = apArg1->m0->getClass(apArg2);
    return apArg2;
}
}   // namespace ns_hkDataObject_getClass

// @f4 0x1415046e0  Havok/common/serialize/data/hkDataObject.inl:137

class hkDataObject {
public:
    // src: PC_PDB_2019 0x1415046e0
    hkDataObject_Handle getHandle() const;
    hkDataObjectImpl* m_impl;
};

hkDataObject_Handle hkDataObject::getHandle() const
{
    hkDataObject_Handle h = { 0, 0 };
    return m_impl ? m_impl->getHandle() : h;
}

// @f4 0x141504810  Havok/common/base/reflection/registry/hkTypeInfoRegistry.h:89
namespace ns_hkTypeInfoRegistry_getTypeInfo {
struct hkTypeInfoRegistry;

struct hkTypeInfoRegistry
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void*, void*, int);

void hkTypeInfoRegistry_getTypeInfo(hkTypeInfoRegistry* apArg1, void* typeName)
{
    hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&apArg1->m10, typeName, 0);
}
}   // namespace ns_hkTypeInfoRegistry_getTypeInfo

// @f4 0x141504820  Havok/common/base/reflection/hkTypeInfo.h:37
__int64 hkTypeInfo_getTypeName(const __int64* value)
{
    return *value;
}

// @f4 0x141504830  Havok/common/base/container/stringmap/hkstringmap.h:143
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue();

void hkStringMap_hkTypeInfo_hkContainerHeapAllocator_getValue(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue();
    return;
}

// @f4 0x141504840  Havok/common/base/container/pointermap/hkpointermap.h:185
void hkMapBase_getWithDefault_uint64(void* a, void* b, int64_t value);

// Forwards with the value widened.
void hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_getWithDefault(void* a, void* b, int32_t value)
{
    hkMapBase_getWithDefault_uint64(a, b, value);
}

// @f4 0x141504850  Havok/common/base/container/stringmap/hkstringmap.h:87
void hkCachedHashMap_getWithDefault_hkContainerHeapAllocator();

void hkStringMap_hkTypeInfo_hkContainerHeapAllocator_getWithDefault(void)
{
    hkCachedHashMap_getWithDefault_hkContainerHeapAllocator();
    return;
}

// @f4 0x141504860  Havok/common/base/container/array/hkarray.inl:236
// hkArray<hkUint16>.
struct UInt16Array {
    uint16_t* data;  // 00
    int32_t size;    // 08
    int32_t capacity;// 0C

    int32_t hkArrayBase_unsigned_short_indexOf(const uint16_t& value, int32_t start, int32_t end) const;
};

// hkArray::indexOf: the first index in [start, end) holding `value` (end < 0 means the whole array), or -1.
int32_t UInt16Array::hkArrayBase_unsigned_short_indexOf(const uint16_t& value, int32_t start, int32_t end) const
{
    if (end < 0)
    {
        end = size;
    }
    for (int32_t i = start; i < end; ++i)
    {
        if (data[i] == value)
        {
            return i;
        }
    }
    return -1;
}

// @f4 0x1415048a0  Havok/common/base/container/stringmap/hkstringmap.h:56
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert();

void hkStringMap_hkTypeInfo_hkContainerHeapAllocator_insert(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert();
    return;
}

// @f4 0x1415048b0  Havok/common/serialize/data/hkDataObject.inl:190
class NiObject {
public:
    bool hkDataObject_isNull();

    void* vtable;
};

bool NiObject::hkDataObject_isNull()
{
    return vtable == 0;
}

// @f4 0x1415048c0  Havok/common/serialize/util/hkSerializeUtil.cpp:793
namespace ns_PeekStreamReader_isOk {
// A bool returned through a hidden result slot.
struct BoolResult {
    BoolResult() {}
    BoolResult(bool value) : value(value) {}
    bool value;
};

class hkStreamReader {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual BoolResult HasData();
};

// Reads ahead from an inner stream.  src: RTTI
class PeekStreamReader {
public:
    BoolResult isOk();

    void* vtable;
    uint64_t unk08;
    hkStreamReader* inner;
    uint64_t m_peekBuffer_m_data;
    uint64_t unk20;
    int32_t position;
};

// True while a position is set and the inner stream still has data.
BoolResult PeekStreamReader::isOk() {
    if (position >= 0 && inner->HasData().value) {
        return BoolResult(true);
    }
    return BoolResult(false);
}
}   // namespace ns_PeekStreamReader_isOk

// @f4 0x141504900  Havok/common/serialize/util/hkSerializeUtil.cpp:822
// src: reasoned; a stub that reports no value.
int PeekStreamReader_isSeekTellSupported()
{
    return 0;
}

// @f4 0x141504910  Havok/common/base/container/stringmap/hkstringmap.h:161
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_hkTypeInfo_hkContainerHeapAllocator_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141504930  Havok/common/base/reflection/registry/hkTypeInfoRegistry.h:78
extern uint64_t hkCachedHashMap_getIterator_hkContainerHeapAllocator(uint64_t);
extern uint64_t hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey(uint64_t, uint64_t);
extern uint64_t hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext(uint64_t, uint64_t);
extern uint64_t hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue(uint64_t, uint64_t);
extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(uint64_t, uint64_t, uint64_t);
extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(uint64_t, uint64_t, uint64_t);

void hkTypeInfoRegistry_merge(int64_t self,int64_t mergeFrom)
{
  uint64_t value1;
  uint64_t value;
  uint64_t key;
  char buffer10 [8];

  mergeFrom = mergeFrom + 0x10;
  value1 = hkCachedHashMap_getIterator_hkContainerHeapAllocator((uint64_t)(mergeFrom));
  hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid((uint64_t)(mergeFrom), (uint64_t)(buffer10), (uint64_t)(value1));
  while (buffer10[0] != '\0') {
    value = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue((uint64_t)(mergeFrom), (uint64_t)(value1));
    key = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey((uint64_t)(mergeFrom), (uint64_t)(value1));
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert((uint64_t)(self + 0x10), (uint64_t)(key), (uint64_t)(value));
    value1 = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext((uint64_t)(mergeFrom), (uint64_t)(value1));
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid((uint64_t)(mergeFrom), (uint64_t)(buffer10), (uint64_t)(value1));
  }
  return;
}

// @f4 0x1415049e0  Havok/common/serialize/util/hkSerializeUtil.cpp:806
namespace ns_PeekStreamReader_peek {
extern "C" void PeekStreamReader_expandPeekBuffer(void* self, uint32_t count);
extern "C" void hkString_memCpy(const void* src, void* dst, uint32_t size);

struct PeekStreamReader {
    uint8_t unk00[0x18];
    void* unk18;
    uint32_t unk20;
    uint8_t unk24[4];
    int32_t unk28;
};

extern "C" uint32_t PeekStreamReader_peek(PeekStreamReader* self, const void* buf, int nbytes)
{
    int32_t r8d = self->unk28 + nbytes;
    if (r8d >= static_cast<int32_t>(self->unk20)) {
        PeekStreamReader_expandPeekBuffer(self, nbytes);
    }
    int32_t rax = self->unk28;
    int32_t ecx = static_cast<int32_t>(self->unk20) - rax;
    if (ecx < static_cast<int32_t>(nbytes)) {
        nbytes = ecx;
    }
    if (nbytes != 0) {
        void* dst = static_cast<uint8_t*>(self->unk18) + rax;
        hkString_memCpy(buf, dst, nbytes);
    }
    return nbytes;
}
}   // namespace ns_PeekStreamReader_peek

// @f4 0x141504a50  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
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


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141504a50
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<unsigned short, hkContainerHeapAllocator>::pushBack(unsigned short const& e);
}   // namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_pushBack

// @f4 0x141504ad0  Havok/common/serialize/util/hkSerializeUtil.cpp:798
namespace ns_PeekStreamReader_read {
// `anonymous namespace'::PeekStreamReader, virtual function slot 5 (src: RTTI).
// The function reads a byte count through the vtable and accumulates it in a member.
namespace {

class PeekStreamReader {
public:
    virtual int slot0() = 0;
    virtual int slot1() = 0;
    virtual int slot2() = 0;
    virtual int slot3() = 0;
    virtual int slot4() = 0;
    virtual int peek();
    virtual int slot6() = 0;
    virtual int readCount() = 0;   // vtable offset 0x38

    char reserved[0x20];
    int accumulated;
};

int PeekStreamReader::peek() {
    int n = readCount();
    accumulated += n;
    return n;
}

}   // namespace
}   // namespace ns_PeekStreamReader_read

// @f4 0x141504af0  Havok/common/base/reflection/registry/hkTypeInfoRegistry.h:29
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void* self, void* value, void* ptr);

void hkTypeInfoRegistry_registerTypeInfo(void* self, void** arg)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert((char*)self + 0x10, *arg, arg);
}

// @f4 0x141504b00  Havok/common/serialize/data/hkDataObjectImpl.h:87
namespace ns_hkDataRefCounted_removeExternalReference {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkDataRefCounted
{
public:
    virtual void unknown000(int flags) const;
    mutable uint16_t externalReferences;
    mutable uint32_t referenceCount;
public:
    void removeExternalReference() const;
};

void hkDataRefCounted::removeExternalReference() const
{
    externalReferences += 0xffff;
    if (--referenceCount == 0)
        unknown000(1);
}
}   // namespace ns_hkDataRefCounted_removeExternalReference

// @f4 0x141504b20  Havok/common/serialize/data/hkDataObjectImpl.h:67
namespace ns_hkDataRefCounted_removeReference {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkDataRefCounted
{
    virtual void unknown000(int flags) const;
    uint8_t unknown008[0x4];
    mutable uint32_t refCount;
    void removeReference() const;
};

void hkDataRefCounted::removeReference() const
{
    if (--refCount == 0)
        unknown000(1);
}
}   // namespace ns_hkDataRefCounted_removeReference

// @f4 0x141504b40  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_char_hkContainerTempAllocator_reserveExactly {
// The static member hkContainerTempAllocator::s_alloc, declared as a placeholder global because the checker binds only placeholders.

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x141504b40 (struct hkResult hkArray<char,struct hkContainerTempAllocator>::reserveExactly(int)); 0x1414d7140 (hkArrayUtil::_reserve)

class hkMemoryAllocator;


struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserveExactly(hkMemoryAllocator& alloc, int n);

    uint8_t unknown000[0xc];
    int m_capacityAndFlags;
};

template <typename T>
hkResult hkArrayBase<T>::_reserveExactly(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n)
    {
        return hkArrayUtil::_reserve(alloc, this, n, sizeof(T));
    }

    return HK_SUCCESS;
}

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    hkResult reserveExactly(int size);
};

template <typename T, typename Allocator>
hkResult hkArray<T, Allocator>::reserveExactly(int size)
{
    return hkArrayBase<T>::_reserveExactly(AllocatorType().get(this), size);
}

template hkResult hkArray<char, hkContainerTempAllocator>::reserveExactly(int size);
}   // namespace ns_hkArray_char_hkContainerTempAllocator_reserveExactly

// @f4 0x141504ba0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkResource_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141504ba0
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkResource_setAndDontIncrementRefCount

// @f4 0x141504cd0  Havok/common/serialize/util/hkSerializeUtil.cpp:287
struct CountedObject
{
    uint64_t unk00;
    uint16_t shortCount;
    uint32_t intCount;
};

struct SourceObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* context;
};

void* hkDataWorldNative_wrapObject(void* context, void* key, void* arg, void* allocator);

CountedObject** ForwardingPackfileListerer_wrapObject(SourceObject* source, CountedObject** out, void* key, void* arg)
{
    if (key != 0)
    {
        CountedObject* result = (CountedObject*)hkDataWorldNative_wrapObject(*(void**)((char*)source + 0x18), key, arg, arg);
        *out = result;
        if (result != 0)
        {
            ++result->shortCount;
            ++result->intCount;
        }
    }
    else
    {
        *out = 0;
    }
    return out;
}
