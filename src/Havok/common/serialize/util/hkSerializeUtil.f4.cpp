// Functions of Havok/common/serialize/util/hkSerializeUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "shared/hkStringMapOperations.h"
#include "types/hkClassNameRegistry.h"
#include "types/hkSeekableStreamReader.h"
#include "types/hkClass.h"
#include "types/hkStreamReader.h"
#include "types/hkDataWorld.h"
#include "types/hkResource.h"
#include "types/hkPackfileSectionHeader.h"
#include "types/hkPackfileHeader.h"

// @f4 0x141500810  Havok/common/serialize/util/hkSerializeUtil.cpp:415
namespace ns_hkSerializeUtil_load_hkStreamReader {
template<class T> class hkLocalBuffer {
public:
    explicit hkLocalBuffer(int count) : m_count(count), m_data(hkAllocateStack<T>(count)) {}
    ~hkLocalBuffer() { hkDeallocateStack(m_data, m_count); }
private:
    int m_count;
    T *m_data;
};
class hkResource;
class hkTypeInfoRegistry;
class hkStreamReader : public hkReferencedObject {
public:
    virtual hkBool isOk() const;
};
class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted();
    union {
        unsigned m_memSizeAndExternalCount;
        struct { unsigned short m_externalCount, m_memSize; };
    };
    int m_count;
    void removeExternalReference() {
        --m_externalCount;
        if (!--m_count) delete this;
    }
};
class hkDataObjectImpl : public hkDataRefCounted {};
class hkDataObject {
public:
    hkDataObjectImpl *m_impl;
    ~hkDataObject() { if (m_impl) m_impl->removeExternalReference(); }
};
class hkDataWorldDict {
public:
    virtual ~hkDataWorldDict();
    hkDataWorldDict(hkMemoryAllocator *);
    virtual hkDataObject getContents() const;
private:
    void *worldState;
    void *m_tracker;
    hkMemoryAllocator *m_allocator;
    char m_typeManager[256];
};
namespace hkDataObjectUtil {
hkResource *toResourceWithRegistry(const hkDataObject &, const hkClassNameRegistry *, unsigned);
}
namespace hkSerializeUtil {
struct ErrorDetails {
    int id;
    hkStringPtr defaultMessage;
    void setErrorIfUnset(int code, const char *message) {
        if (!id) {
            id = code;
            defaultMessage = message;
        }
    }
};
struct LoadOptions {
    int flags;
    bool hasFlag(unsigned bit) const { return (static_cast<unsigned>(flags) >> bit) & 1; }
    const hkClassNameRegistry *m_classNameReg;
    const hkTypeInfoRegistry *m_typeInfoReg;
};
struct FormatDetails {
    int m_formatType, m_formatVersion;
    hkStringPtr m_version;
    unsigned m_layoutRules;
    unsigned short m_maxPredicateId;
    hkArray<unsigned short> m_truePredicates;
};
extern const hkClassNameRegistry *hkSerializeUtil_LoadOptions_getClassNameRegistry(const LoadOptions *);
extern const hkTypeInfoRegistry *hkSerializeUtil_LoadOptions_getTypeInfoRegistry(const LoadOptions *);
void detectFormat(hkStreamReader *, FormatDetails &, ErrorDetails *);
extern hkResource *loadPackfile_hkSerializeUtil(hkStreamReader *, const FormatDetails &, ErrorDetails *, const hkTypeInfoRegistry *, LoadOptions);
extern hkResult loadXmlTagfileIntoWorld(hkStreamReader *, hkDataWorldDict &, ErrorDetails *, const hkClassNameRegistry *);
extern hkResult loadBinaryTagfileIntoWorld(hkStreamReader *, hkDataWorldDict &, ErrorDetails *, const hkClassNameRegistry *);

// src: PC_PDB_2019 0x141500810
hkResource *load(hkStreamReader *streamIn, ErrorDetails *errorOut, LoadOptions options) {
    if (!streamIn) {
        if (errorOut) errorOut->setErrorIfUnset(1, "Stream pointer is null");
        return 0;
    }
    if (!streamIn->isOk()) {
        if (errorOut) errorOut->setErrorIfUnset(1, "Stream is not ok");
        return 0;
    }
    const hkClassNameRegistry *classes = hkSerializeUtil_LoadOptions_getClassNameRegistry(&options);
    const hkTypeInfoRegistry *types = hkSerializeUtil_LoadOptions_getTypeInfoRegistry(&options);
    FormatDetails details;
    detectFormat(streamIn, details, errorOut);
    switch (details.m_formatType) {
    case 2:
    case 3:
        return loadPackfile_hkSerializeUtil(streamIn, details, errorOut, types, options);
    case 4: {
        hkLocalBuffer<char> buffer(16384);
        hkMemoryAllocator &heap = hkMemoryRouter::getInstance().heap();
        hkResource *resource = 0;
        hkDataWorldDict world(&heap);
        if (loadBinaryTagfileIntoWorld(streamIn, world, errorOut, classes) == HK_SUCCESS || options.hasFlag(1))
            resource = hkDataObjectUtil::toResourceWithRegistry(world.getContents(), classes, 1);
        return resource;
    }
    case 5: {
        hkLocalBuffer<char> buffer(16384);
        hkMemoryAllocator &heap = hkMemoryRouter::getInstance().heap();
        hkResource *resource = 0;
        hkDataWorldDict world(&heap);
        if (loadXmlTagfileIntoWorld(streamIn, world, errorOut, classes) == HK_SUCCESS || options.hasFlag(1))
            resource = hkDataObjectUtil::toResourceWithRegistry(world.getContents(), classes, 1);
        return resource;
    }
    default:
        if (errorOut) errorOut->setErrorIfUnset(2, "Unable to detect format from stream");
        return 0;
    }
}
}
}   // namespace ns_hkSerializeUtil_load_hkStreamReader

// @f4 0x141501850  Havok/common/serialize/util/hkSerializeUtil.cpp:849
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkSerializeUtil_detectFormat_hkStreamReader_FormatDetails {
// src: PDB layouts (PC_PDB_2019 1.10.155) and line map; flow reconstructed from the listing; Havok 2014 SDK headers cited at each addition.
// ref: Common/Serialize/Packfile/Binary/hkPackfileHeader.h (default ctor), Common/Base/Algorithm/Sort/hkSort.h:36,55 (swap, swapBytes: HK_FORCE_INLINE), Common/Serialize/Util/hkSerializeUtil.h (ErrorDetails::raiseError: ERRORID_PACKFILE_PLATFORM=3), hkBinaryTagfileCommon.h / hkXmlTagfileCommon.h / hkSerializeDeprecated.h (header structs)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkSerializeUtil::detectFormat (0x141501850, 1256 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?detectFormat@hkSerializeUtil@@YAXPEAVhkStreamReader@@AEAUFormatDetails@1@PEAUErrorDetails@1@@Z
// signature:  void __cdecl hkSerializeUtil::detectFormat(class hkStreamReader *,struct hkSerializeUtil::FormatDetails &,struct hkSerializeUtil::ErrorDetails *)
// params:     hkStreamReader * reader, hkSerializeUtil::FormatDetails & details, hkSerializeUtil::ErrorDetails * errorOut
// locals:     packfileHeader, xmlPackfileHeader, xmlTagfileReader, peeker, tagFileHeader, xmlTagfileHeader, tagFileReader, c  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1414b01e0 hkStringPtr::operator=
// callee:     0x1417c6200 hkMemUtil::memSet
// callee:     0x141504540 `anonymous namespace'::PeekStreamReader::expandPeekBuffer
// callee:     0x1417e2b20 hkBinaryTagfileReader::hkBinaryTagfileReader
// callee:     0x1414b0100 hkStringPtr::hkStringPtr
// callee:     0x1417e2b90 hkBinaryTagfileReader::readHeader
// callee:     0x1414b0210 hkStringPtr::operator=
// callee:     0x141504050 hkArrayBase<unsigned short>::_append
// callee:     0x1416550c0 hkString::memCmp  (by address: hkString_memSet)
// callee:     0x1417f4d90 hkPackfileHeader::readHeader
// callee:     0x1417c6070 hkMemUtil::memCpy
// callee:     0x1417f4c60 hkPackfileHeader::readPredicates
// callee:     0x1417ece50 hkXmlTagfileReader::readHeader
// callee:     0x1414b01c0 hkStringPtr::~hkStringPtr
// callee:     0x141504540 `anonymous namespace'::PeekStreamReader::expandPeekBuffer  (by address: PeekStreamReader_expandPeekBuffer)
//   note:     hkStringPtr::operator= is a member of the shared hkStringPtr: public: class hkStringPtr & __cdecl hkStringPtr::operator=(char const *)
//   note:     `anonymous namespace'::PeekStreamReader::expandPeekBuffer (?expandPeekBuffer@PeekStreamReader@?A0xf05b136a@@AEAAXH@Z): compiler-generated or unparsed; call it by that name
//   note:     hkStringPtr::hkStringPtr is a member of the shared hkStringPtr: public: __cdecl hkStringPtr::hkStringPtr(void)
//   note:     hkStringPtr::operator= is a member of the shared hkStringPtr: public: class hkStringPtr & __cdecl hkStringPtr::operator=(class hkStringPtr const &)
//   note:     hkArrayBase<unsigned short>::_append is a member of the shared hkArrayBase<unsigned short>: public: void __cdecl hkArrayBase<unsigned short>::_append(class hkMemoryAllocator &,unsigned short const *,int)
//   note:     hkStringPtr::~hkStringPtr is a member of the shared hkStringPtr: public: __cdecl hkStringPtr::~hkStringPtr(void)
// vcalls:     through vtable slots +0x20 (slot 4), +0x38 (slot 7), +0x48 (slot 9)
//   vtable:   hkBinaryTagfileReader: base hkTagfileReader: slot 4 (+0x20) holds _purecall, not a hkTagfileReader member (folded code or pure virtual)
//   vtable:   hkStreamReader: slot 4 (+0x20) holds _purecall, not a hkStreamReader member (folded code or pure virtual)
//   vtable:   hkTagfileReader: slot 4 (+0x20) holds _purecall, not a hkTagfileReader member (folded code or pure virtual)
//   vtable:   hkXmlTagfileReader: base hkTagfileReader: slot 4 (+0x20) holds _purecall, not a hkTagfileReader member (folded code or pure virtual)
// lines:      73 statement groups from the dev PDB line table (1.10.155 rva 0x1501840, relocations only)
//   +0x00..+0x29 hkserializeutil.cpp:849  12 ins
//   +0x2a..+0x2f hkserializeutil.cpp:851  2 ins
//   +0x30..+0x3d hkserializeutil.cpp:853  4 ins  calls ??4hkStringPtr@@QEAAAEAV0@PEBD@Z
//   +0x3e..+0x48 hkserializeutil.cpp:855  3 ins
//   +0x49..+0x4d hkserializeutil.cpp:854  1 ins
//   +0x4e..+0x52 hkserializeutil.cpp:855  1 ins  calls ?memSet@hkMemUtil@@YAXPEAXHH@Z
//   +0x53..+0x91 hkserializeutil.cpp:859  11 ins  calls ?expandPeekBuffer@PeekStreamReader@?A0xf05b136a@@AEAAXH@Z
//   +0x92..+0xa3 hkserializeutil.cpp:861  4 ins  calls ??0hkBinaryTagfileReader@@QEAA@XZ, ??0hkStringPtr@@QEAA@XZ
//   +0xa4..+0xb7 hkserializeutil.cpp:863  4 ins
//   +0xb8..+0xc6 hkserializeutil.cpp:862  3 ins
//   +0xc7..+0xd7 hkserializeutil.cpp:863  4 ins  calls ?readHeader@hkBinaryTagfileReader@@QEAA?AUhkResult@@PEAVhkSt
//   +0xd8..+0xda hkserializeutil.cpp:866  1 ins
//   +0xdb..+0xe5 hkserializeutil.cpp:867  3 ins
//   +0xe6..+0xeb hkserializeutil.cpp:865  1 ins
//   +0xec..+0xf0 hkserializeutil.cpp:867  1 ins  calls ??4hkStringPtr@@QEAAAEAV0@AEBV0@@Z
//   +0xf1..+0xfa hkserializeutil.cpp:868  2 ins
//   +0xfb..+0xfe hkserializeutil.cpp:870  1 ins
//   +0xff..+0x111 hkserializeutil.cpp:871  4 ins
//   +0x112..+0x115 hkserializeutil.cpp:870  1 ins
//   +0x116..+0x11f hkserializeutil.cpp:871  2 ins  calls ?_append@?$hkArrayBase@G@@QEAAXAEAVhkMemoryAllocator@@PEBGH@
//   +0x120..+0x12c hkserializeutil.cpp:878  3 ins
//   +0x12d..+0x131 hkserializeutil.cpp:877  1 ins
//   +0x132..+0x136 hkserializeutil.cpp:878  1 ins  calls hkString_memSet
//   +0x137..+0x146 hkserializeutil.cpp:879  3 ins
//   +0x147..+0x15c hkserializeutil.cpp:878  4 ins
//   +0x15d..+0x16a hkserializeutil.cpp:879  3 ins  calls ?readHeader@hkPackfileHeader@@SA?AUhkResult@@PEAVhkStreamRea
//   +0x16b..+0x172 hkserializeutil.cpp:882  2 ins
//   +0x173..+0x178 hkserializeutil.cpp:881  1 ins
//   +0x179..+0x17d hkserializeutil.cpp:882  1 ins  calls ??4hkStringPtr@@QEAAAEAV0@PEBD@Z
//   +0x17e..+0x180 hkserializeutil.cpp:883  1 ins
//   +0x181..+0x196 hkserializeutil.cpp:885  5 ins  calls ?memCpy@hkMemUtil@@YAXPEAXPEBXH@Z
//   +0x197..+0x1a3 hkserializeutil.cpp:887  3 ins
//   +0x1a4..+0x1a7 hkserializeutil.cpp:889  2 ins
//   +0x1a8..+0x1b1 hkserializeutil.cpp:888  2 ins
//   +0x1b2..+0x1b3 hkserializeutil.cpp:889  1 ins
//   +0x1b4..+0x1d5 hkserializeutil.cpp:904  7 ins  calls ?readPredicates@hkPackfileHeader@@QEBA?AUhkResult@@PEAVhkStr
//   +0x1d6..+0x1e2 hkserializeutil.cpp:906  3 ins
//   +0x1e3..+0x1fe hkserializeutil.cpp:893  8 ins
//   +0x1ff..+0x207 hkserializeutil.cpp:896  2 ins
//   +0x208..+0x22b hkserializeutil.cpp:898  7 ins  calls ??4hkStringPtr@@QEAAAEAV0@PEBD@Z
//   +0x22c..+0x242 hkserializeutil.cpp:916  4 ins
//   +0x243..+0x247 hkserializeutil.cpp:914  1 ins
//   +0x248..+0x293 hkserializeutil.cpp:916  19 ins  calls qword ptr [rax + 0x38], qword ptr [rax + 0x38]
//   +0x294..+0x295 hkserializeutil.cpp:918  1 ins
//   +0x296..+0x2aa hkserializeutil.cpp:920  4 ins
//   +0x2ab..+0x2b3 hkserializeutil.cpp:932  2 ins
//   +0x2b4..+0x2bf hkserializeutil.cpp:933  2 ins  calls ??0hkStringPtr@@QEAA@XZ
//   +0x2c0..+0x2d4 hkserializeutil.cpp:935  4 ins
//   +0x2d5..+0x2e4 hkserializeutil.cpp:934  3 ins
//   +0x2e5..+0x2ee hkserializeutil.cpp:935  3 ins  calls ?readHeader@hkXmlTagfileReader@@QEAA?AUhkResult@@PEAVhkStrea
//   +0x2ef..+0x2f2 hkserializeutil.cpp:938  1 ins
//   +0x2f3..+0x2fe hkserializeutil.cpp:939  3 ins
//   +0x2ff..+0x304 hkserializeutil.cpp:937  1 ins
//   +0x305..+0x309 hkserializeutil.cpp:939  1 ins  calls ??4hkStringPtr@@QEAAAEAV0@AEBV0@@Z
//   +0x30a..+0x314 hkserializeutil.cpp:940  2 ins
//   +0x315..+0x319 hkserializeutil.cpp:942  1 ins
//   +0x31a..+0x32d hkserializeutil.cpp:943  4 ins
//   +0x32e..+0x331 hkserializeutil.cpp:942  1 ins
//   +0x332..+0x33f hkserializeutil.cpp:943  3 ins  calls ?_append@?$hkArrayBase@G@@QEAAXAEAVhkMemoryAllocator@@PEBGH@
//   +0x340..+0x352 hkserializeutil.cpp:953  4 ins  calls ??0hkStringPtr@@QEAA@XZ, ??0hkStringPtr@@QEAA@XZ
//   +0x353..+0x359 hkserializeutil.cpp:955  1 ins
//   +0x35a..+0x368 hkserializeutil.cpp:954  3 ins
//   +0x369..+0x388 hkserializeutil.cpp:955  8 ins  calls qword ptr [rax + 0x48]
//   +0x389..+0x390 hkserializeutil.cpp:958  2 ins
//   +0x391..+0x396 hkserializeutil.cpp:957  1 ins
//   +0x397..+0x39b hkserializeutil.cpp:958  1 ins  calls ??4hkStringPtr@@QEAAAEAV0@AEBV0@@Z
//   +0x39c..+0x3a1 hkserializeutil.cpp:959  2 ins
//   +0x3a2..+0x3a6 hkserializeutil.cpp:960  2 ins
//   +0x3a7..+0x3aa hkserializeutil.cpp:962  1 ins
//   +0x3ab..+0x3bd hkserializeutil.cpp:963  4 ins
//   +0x3be..+0x3c1 hkserializeutil.cpp:962  1 ins
//   +0x3c2..+0x3c6 hkserializeutil.cpp:963  1 ins  calls ?_append@?$hkArrayBase@G@@QEAAXAEAVhkMemoryAllocator@@PEBGH@
//   +0x3c7..+0x4e7 hkserializeutil.cpp:966  66 ins  calls qword ptr [rax + 0x20], ??1hkStringPtr@@QEAA@XZ, ??1hkStringPtr@@QEAA@XZ, qword ptr [rax + 0x20], ??1hkStringPtr@@QEAA@XZ, qword ptr [rax + 0x20], ??1hkStringPtr@@QEAA@XZ, qword ptr [rax + 0x20]
//   statement order: 849 851 853 855 854 855 859 861 863 862 863 866 867 865 867 868 870 871 870 871 878 877 878 879 878 879 882 881 882 883 885 887 889 888 889 904 906 893 896 898 916 914 916 918 920 932 933 935 934 935 938 939 937 939 940 942 943 942 943 953
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkSerializeUtil.obj  (module hkSerializeUtil.obj, compiler 17.0.61219.0, build_diff relocations only, tier high)
// source:     Havok/Common/Serialize/Util/hkSerializeUtil.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/Serialize/hkSerialize.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// types:      10 defined here, 2 forward-declared, 3 enums
// enums:      hkContentPredicate::PredicateIdEnum, hkSerializeUtil::ErrorDetails::ErrorID, hkSerializeUtil::FormatType (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkBinaryTagfileReader;
class hkContentPredicate;
extern "C" void hkString_memSet(void* dst, int c, int n);
namespace hkBinaryTagfile { struct Header; }
namespace hkXmlTagfile { struct Header; }
class hkPackfileHeader;
namespace hkSerializeUtil {
    struct ErrorDetails;
}
namespace hkSerializeUtil {
    struct FormatDetails;
}
class hkStreamReader;
class hkStructureLayout;
class hkTagfileReader;
class hkXmlTagfileReader;
namespace hkSerializeUtil {
    enum FormatType {};   // enumerators are not in the PDB facts
}
// Havok/common/base/system/io/reader/hkstreamreader.h:20  (size 0x10)
class hkStreamReader : public hkReferencedObject
{
public:
    // Common/Base/System/Io/Reader/hkStreamReader.h (2014 SDK) virtual order
    virtual hkBool isOk() const = 0;
    virtual int read(void* buf, int nbytes) = 0;
    virtual int skip(int nbytes);
    virtual int peek(void* buf, int n);
    virtual hkSeekableStreamReader* isSeekTellSupported();
};
// Havok/common/serialize/serialize/hkcontentpredicate.h:21  (size 0x20)
class hkContentPredicate
{
public:
    enum PredicateIdEnum {};   // enumerators are not in the PDB facts
    hkEnum<hkContentPredicate::PredicateIdEnum,unsigned short> m_id;   // 0x0
    const char* m_predicateName;   // 0x8
    void* m_predicate;   // 0x10; function pointer of unrecorded signature
    hkContentPredicate* m_next;   // 0x18
};
// Havok/common/serialize/util/hkstructurelayout.h:16  (size 0x4)
class hkStructureLayout
{
public:
    struct LayoutRules;
    // Havok/common/serialize/util/hkstructurelayout.h:23  (size 0x4)
    struct LayoutRules
    {
        unsigned char m_bytesInPointer;   // 0x0
        unsigned char m_littleEndian;   // 0x1
        unsigned char m_reusePaddingOptimization;   // 0x2
        unsigned char m_emptyBaseClassOptimization;   // 0x3
    };
    hkStructureLayout::LayoutRules m_rules;   // 0x0
};
namespace hkSerializeUtil {
    // Havok/common/serialize/util/hkserializeutil.h:245  (size 0x28)
    struct FormatDetails
    {
        hkEnum<hkSerializeUtil::FormatType,int> m_formatType;   // 0x0
        int m_formatVersion;   // 0x4
        hkStringPtr m_version;   // 0x8
        hkStructureLayout::LayoutRules m_layoutRules;   // 0x10
        hkEnum<hkContentPredicate::PredicateIdEnum,unsigned short> m_maxPredicateId;   // 0x14
        hkArray<unsigned short,hkContainerHeapAllocator> m_truePredicates;   // 0x18
    };
}
namespace hkSerializeUtil {
    // Havok/common/serialize/util/hkserializeutil.h:33  (size 0x10)
    struct ErrorDetails
    {
        enum ErrorID {};   // enumerators are not in the PDB facts
        hkEnum<hkSerializeUtil::ErrorDetails::ErrorID,int> id;   // 0x0
        hkStringPtr defaultMessage;   // 0x8
    };
}
// Havok/common/serialize/tagfile/hktagfilereader.h:15  (size 0x10)
class hkTagfileReader : public hkReferencedObject
{
public:
    // virtual list not emitted: slot 4 (+0x20) holds _purecall, not a hkTagfileReader member (folded code or pure virtual)
};
// Havok/common/serialize/tagfile/binary/hkbinarytagfilereader.h:15  (size 0x10)
class hkBinaryTagfileReader : public hkTagfileReader
{
public:
    // virtual list not emitted: base hkTagfileReader: slot 4 (+0x20) holds _purecall, not a hkTagfileReader member (folded code or pure virtual)
    hkBinaryTagfileReader();   // callee 0x1417e2b20
    hkResult readHeader(hkStreamReader * stream, hkBinaryTagfile::Header & out);   // callee 0x1417e2b90
};
// Havok/common/serialize/packfile/binary/hkpackfileheader.h:20  (size 0x40)
class hkPackfileHeader
{
public:
    // hkPackfileHeader.h:25-33 (2014 SDK) default constructor; hkString::memSet is the game's hkString_memSet
    hkPackfileHeader()
    {
        hkString_memSet(this, -1, sizeof(*this));
        m_magic[0] = 0x57e0e057;
        m_magic[1] = 0x10c0c010;
        m_contentsVersion[0] = 0;
        m_flags = 0;
    }
    static hkResult readHeader(hkStreamReader * stream, hkPackfileHeader & out);   // callee 0x1417f4d90
    hkResult readPredicates(hkStreamReader * stream, hkArray<unsigned short,hkContainerHeapAllocator> & predicates) const;   // callee 0x1417f4c60
    int m_magic[2];   // 0x0
    int m_userTag;   // 0x8
    int m_fileVersion;   // 0xc
    unsigned char m_layoutRules[4];   // 0x10
    int m_numSections;   // 0x14
    int m_contentsSectionIndex;   // 0x18
    int m_contentsSectionOffset;   // 0x1c
    int m_contentsClassNameSectionIndex;   // 0x20
    int m_contentsClassNameSectionOffset;   // 0x24
    char m_contentsVersion[16];   // 0x28
    int m_flags;   // 0x38
    unsigned short m_maxpredicate;   // 0x3c
    unsigned short m_predicateArraySizePlusPadding;   // 0x3e
};
// Havok/common/serialize/tagfile/xml/hkxmltagfilereader.h:15  (size 0x10)
class hkXmlTagfileReader : public hkTagfileReader
{
public:
    // virtual list not emitted: base hkTagfileReader: slot 4 (+0x20) holds _purecall, not a hkTagfileReader member (folded code or pure virtual)
    hkResult readHeader(hkStreamReader * stream, hkXmlTagfile::Header & out);   // callee 0x1417ece50
};
namespace hkSerializeUtil {
    void detectFormat(hkStreamReader * reader, hkSerializeUtil::FormatDetails & details, hkSerializeUtil::ErrorDetails * errorOut);   // the target
}
namespace hkMemUtil {
    void memSet(void * dst, int c, int n);   // callee 0x1417c6200
}
namespace hkMemUtil {
    void memCpy(void * dst, void const * src, int nbytes);   // callee 0x1417c6070
}
extern "C" void hkString_memSet(void* dst, int c, int n);   // hkString::memSet (the layout header labelled it memCmp; the listing and the SDK ctor show memSet)


// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkStreamReader hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 16 ? 1 : -1];
typedef hkSerializeUtil::FormatDetails hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 40 ? 1 : -1];
typedef char hkl_off1_m_formatType[offsetof(hkl_t1, m_formatType) == 0 ? 1 : -1];
typedef char hkl_off1_m_formatVersion[offsetof(hkl_t1, m_formatVersion) == 4 ? 1 : -1];
typedef char hkl_off1_m_version[offsetof(hkl_t1, m_version) == 8 ? 1 : -1];
typedef char hkl_off1_m_layoutRules[offsetof(hkl_t1, m_layoutRules) == 16 ? 1 : -1];
typedef char hkl_off1_m_maxPredicateId[offsetof(hkl_t1, m_maxPredicateId) == 20 ? 1 : -1];
typedef char hkl_off1_m_truePredicates[offsetof(hkl_t1, m_truePredicates) == 24 ? 1 : -1];
typedef hkStructureLayout::LayoutRules hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 4 ? 1 : -1];
typedef char hkl_off2_m_bytesInPointer[offsetof(hkl_t2, m_bytesInPointer) == 0 ? 1 : -1];
typedef char hkl_off2_m_littleEndian[offsetof(hkl_t2, m_littleEndian) == 1 ? 1 : -1];
typedef char hkl_off2_m_reusePaddingOptimization[offsetof(hkl_t2, m_reusePaddingOptimization) == 2 ? 1 : -1];
typedef char hkl_off2_m_emptyBaseClassOptimization[offsetof(hkl_t2, m_emptyBaseClassOptimization) == 3 ? 1 : -1];
typedef hkStructureLayout hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 4 ? 1 : -1];
typedef char hkl_off3_m_rules[offsetof(hkl_t3, m_rules) == 0 ? 1 : -1];
typedef hkContentPredicate hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 32 ? 1 : -1];
typedef char hkl_off4_m_id[offsetof(hkl_t4, m_id) == 0 ? 1 : -1];
typedef char hkl_off4_m_predicateName[offsetof(hkl_t4, m_predicateName) == 8 ? 1 : -1];
typedef char hkl_off4_m_predicate[offsetof(hkl_t4, m_predicate) == 16 ? 1 : -1];
typedef char hkl_off4_m_next[offsetof(hkl_t4, m_next) == 24 ? 1 : -1];
typedef hkSerializeUtil::ErrorDetails hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 16 ? 1 : -1];
typedef char hkl_off5_id[offsetof(hkl_t5, id) == 0 ? 1 : -1];
typedef char hkl_off5_defaultMessage[offsetof(hkl_t5, defaultMessage) == 8 ? 1 : -1];
typedef hkBinaryTagfileReader hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 16 ? 1 : -1];
typedef hkTagfileReader hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 16 ? 1 : -1];
typedef hkPackfileHeader hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 64 ? 1 : -1];
typedef char hkl_off8_m_magic[offsetof(hkl_t8, m_magic) == 0 ? 1 : -1];
typedef char hkl_off8_m_userTag[offsetof(hkl_t8, m_userTag) == 8 ? 1 : -1];
typedef char hkl_off8_m_fileVersion[offsetof(hkl_t8, m_fileVersion) == 12 ? 1 : -1];
typedef char hkl_off8_m_layoutRules[offsetof(hkl_t8, m_layoutRules) == 16 ? 1 : -1];
typedef char hkl_off8_m_numSections[offsetof(hkl_t8, m_numSections) == 20 ? 1 : -1];
typedef char hkl_off8_m_contentsSectionIndex[offsetof(hkl_t8, m_contentsSectionIndex) == 24 ? 1 : -1];
typedef char hkl_off8_m_contentsSectionOffset[offsetof(hkl_t8, m_contentsSectionOffset) == 28 ? 1 : -1];
typedef char hkl_off8_m_contentsClassNameSectionIndex[offsetof(hkl_t8, m_contentsClassNameSectionIndex) == 32 ? 1 : -1];
typedef char hkl_off8_m_contentsClassNameSectionOffset[offsetof(hkl_t8, m_contentsClassNameSectionOffset) == 36 ? 1 : -1];
typedef char hkl_off8_m_contentsVersion[offsetof(hkl_t8, m_contentsVersion) == 40 ? 1 : -1];
typedef char hkl_off8_m_flags[offsetof(hkl_t8, m_flags) == 56 ? 1 : -1];
typedef char hkl_off8_m_maxpredicate[offsetof(hkl_t8, m_maxpredicate) == 60 ? 1 : -1];
typedef char hkl_off8_m_predicateArraySizePlusPadding[offsetof(hkl_t8, m_predicateArraySizePlusPadding) == 62 ? 1 : -1];
typedef hkXmlTagfileReader hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 16 ? 1 : -1];

// ---- additions (not in the PDB layout header)
extern const hkStructureLayout::LayoutRules hkStructureLayout_HostLayoutRules;   // hkStructureLayout::HostLayoutRules (hkSerializeUtil.cpp isLoadable compares against it)
// Common/Serialize/Tagfile/Binary/hkBinaryTagfileCommon.h (2014 SDK): Header
namespace hkBinaryTagfile
{
    struct Header
    {
        hkUint32 m_magic1;
        hkUint32 m_magic2;
        int m_fileInfo;
        int m_version;
        hkStringPtr m_sdk;
        hkUint16 m_numPredicates;
        hkUint16 m_maxpredicate;
        hkArray<hkUint16> m_truePredicates;
    };
}
// Common/Serialize/Tagfile/Xml/hkXmlTagfileCommon.h (2014 SDK): Header
namespace hkXmlTagfile
{
    struct Header
    {
        int m_version;
        hkStringPtr m_sdkVersion;
        int m_maxpredicate;
        hkArray<hkUint16> m_truePredicates;
    };
}
// Common/Serialize/Util/hkSerializeDeprecated.h (2014 SDK): XmlPackfileHeader and the readXmlPackfileHeader slot
class hkSerializeDeprecated
{
public:
    struct XmlPackfileHeader
    {
        int m_classVersion;
        hkStringPtr m_contentsVersion;
        hkStringPtr m_topLevelObject;
        hkUint16 m_maxpredicate;
        hkArray<hkUint16> m_truePredicates;
    };
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual bool isEnabled() const;
    virtual hkResult saveXmlPackfile();
    virtual hkBool32 isLoadable();
    virtual void* loadOldPackfile();
    virtual void* loadOldPackfileOnHeap();
    virtual hkResult readXmlPackfileHeader(hkStreamReader* stream, XmlPackfileHeader& out, hkSerializeUtil::ErrorDetails* errorOut);   // slot 9 (+0x48)
};
extern hkSerializeDeprecated* hkSingleton_hkSerializeDeprecated_s_instance;   // hkSingleton<hkSerializeDeprecated>::s_instance
extern "C" void PeekStreamReader_expandPeekBuffer(void* self, int nbytes);   // PeekStreamReader::expandPeekBuffer (out-of-line in the game)


namespace hkAlgorithm
{
    // Common/Base/Algorithm/Sort/hkSort.h:36-42 (2014 SDK) swap
    template<typename T> __forceinline void swap(T& x, T& y) { T t = x; x = y; y = t; }
    // Common/Base/Algorithm/Sort/hkSort.h:55 (2014 SDK, HK_FORCE_INLINE)
    __forceinline void swapBytes(void* start, int count)
    {
        hkUint8* front = (hkUint8*)start;
        hkUint8* back = (hkUint8*)hkAddByteOffset(start, count - 1);
        for (int i = 0; i < count / 2; i++)
        {
            hkAlgorithm::swap(*(front++), *(back--));
        }
    }
}
namespace
{
    class PeekStreamReader : public hkStreamReader
    {
    public:
        PeekStreamReader(hkStreamReader* underlying) : m_underlyingStream(underlying), m_curPos(0)
        {
            PeekStreamReader_expandPeekBuffer(this, 512);
        }
        virtual hkBool isOk() const;
        virtual int read(void* buf, int nbytes);
        virtual int skip(int nbytes);
        virtual int peek(void* buf, int nbytes);
        virtual hkSeekableStreamReader* isSeekTellSupported();
        void resetPos() { m_curPos = 0; }

        hkStreamReader* m_underlyingStream;
        hkArray<char, hkContainerTempAllocator> m_peekBuffer;
        int m_curPos;
    };
}

void hkSerializeUtil::detectFormat(hkStreamReader* reader, hkSerializeUtil::FormatDetails& details, hkSerializeUtil::ErrorDetails* errorOut)
{
    details.m_formatType = (hkSerializeUtil::FormatType)0;
    details.m_formatVersion = 0;
    details.m_version = (const char*)0;
    details.m_maxPredicateId = (hkContentPredicate::PredicateIdEnum)0;
    hkMemUtil::memSet(&details.m_layoutRules, 0, sizeof(hkStructureLayout::LayoutRules));

    PeekStreamReader peeker(reader);

    hkBinaryTagfileReader tagFileReader;
    hkBinaryTagfile::Header tagFileHeader;
    if (tagFileReader.readHeader(&peeker, tagFileHeader) == HK_SUCCESS)
    {
        details.m_formatType = (hkSerializeUtil::FormatType)4;
        details.m_formatVersion = tagFileHeader.m_version;
        details.m_version = tagFileHeader.m_sdk;
        if (tagFileHeader.m_version >= 5)
        {
            details.m_maxPredicateId = (hkContentPredicate::PredicateIdEnum)tagFileHeader.m_maxpredicate;
            details.m_truePredicates.append(tagFileHeader.m_truePredicates.begin(), tagFileHeader.m_truePredicates.getSize());
        }
        return;
    }

    peeker.resetPos();
    hkPackfileHeader packfileHeader;
    if (hkPackfileHeader::readHeader(&peeker, packfileHeader) == HK_SUCCESS)
    {
        details.m_formatType = (hkSerializeUtil::FormatType)2;
        details.m_version = packfileHeader.m_contentsVersion;
        details.m_formatVersion = packfileHeader.m_fileVersion;
        hkMemUtil::memCpy(&details.m_layoutRules, &packfileHeader.m_layoutRules, sizeof(hkStructureLayout::LayoutRules));

        const bool differentEndian = details.m_layoutRules.m_littleEndian != hkStructureLayout_HostLayoutRules.m_littleEndian;
        if (!differentEndian && details.m_layoutRules.m_bytesInPointer == hkStructureLayout_HostLayoutRules.m_bytesInPointer)
        {
            if (packfileHeader.readPredicates(&peeker, details.m_truePredicates) == HK_SUCCESS)
            {
                details.m_maxPredicateId = (hkContentPredicate::PredicateIdEnum)packfileHeader.m_maxpredicate;
            }
        }
        else
        {
            if (differentEndian)
            {
                hkAlgorithm::swapBytes(&details.m_formatVersion, 4);
            }
            if (errorOut && errorOut->id == 0)
            {
                errorOut->id = (hkSerializeUtil::ErrorDetails::ErrorID)3;
                errorOut->defaultMessage = "Binary Packfile has the wrong endiannes or pointer size. Predicates won't be read.";
            }
        }        return;
    }

    peeker.resetPos();
    {
        char c;
        hkStreamReader* peekReader = &peeker;
        int n = peekReader->peek(&c, 1);
        peeker.m_curPos += n;
        while (n != 0)
        {
            if (c == ' ' || c == '\t' || c == '\n' || c == '\r')
            {
                n = peekReader->peek(&c, 1);
                peeker.m_curPos += n;
            }
            else
            {
                if (c != '<')
                {
                    return;
                }
                break;
            }
        }
    }

    peeker.resetPos();
    hkXmlTagfileReader xmlTagfileReader;
    hkXmlTagfile::Header xmlTagfileHeader;
    if (xmlTagfileReader.readHeader(&peeker, xmlTagfileHeader) == HK_SUCCESS)
    {
        details.m_formatType = (hkSerializeUtil::FormatType)5;
        details.m_formatVersion = xmlTagfileHeader.m_version;
        details.m_version = xmlTagfileHeader.m_sdkVersion;
        if (xmlTagfileHeader.m_version >= 2)
        {
            details.m_maxPredicateId = (hkContentPredicate::PredicateIdEnum)xmlTagfileHeader.m_maxpredicate;
            details.m_truePredicates.append(xmlTagfileHeader.m_truePredicates.begin(), xmlTagfileHeader.m_truePredicates.getSize());
        }
        return;
    }

    peeker.resetPos();
    hkSerializeDeprecated::XmlPackfileHeader xmlPackfileHeader;
    if (hkSingleton_hkSerializeDeprecated_s_instance->readXmlPackfileHeader(&peeker, xmlPackfileHeader, errorOut) == HK_SUCCESS)
    {
        details.m_formatType = (hkSerializeUtil::FormatType)3;
        details.m_version = xmlPackfileHeader.m_contentsVersion;
        details.m_formatVersion = xmlPackfileHeader.m_classVersion;
        if (xmlPackfileHeader.m_classVersion >= 10)
        {
            details.m_maxPredicateId = (hkContentPredicate::PredicateIdEnum)xmlPackfileHeader.m_maxpredicate;
            details.m_truePredicates.append(xmlPackfileHeader.m_truePredicates.begin(), xmlPackfileHeader.m_truePredicates.getSize());
        }
    }
}

}   // namespace ns_hkSerializeUtil_detectFormat_hkStreamReader_FormatDetails
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141501fb0  Havok/common/serialize/util/hkSerializeUtil.cpp:60
namespace ns_checkTagfileWorld {

struct hkDataClass {
    virtual ~hkDataClass();
    virtual void getWorld() const;
    virtual const char* getName() const;
    virtual int getVersion() const;
};

struct hkDataWorld {
    virtual ~hkDataWorld();
    virtual void getType() const;
    virtual void getContents() const;
    virtual void getClass() const;
    virtual void getObject() const;
    virtual void findObject() const;
    virtual void findClass() const;
    virtual void createObject() const;
    virtual void removeObject() const;
    virtual void findAllClasses(hkArrayBase<const hkDataClass*>& classesOut) const;
};


struct hkVersionPatchManager {
    hkUint64 m_meta[5];
    hkMapBase<hkUint64, hkUint64> m_map;
};

struct hkTagfileError {
    int m_code;
    hkStringPtr m_message;
};

extern "C" {
    hkUint64 hkVersionPatchManager_getUid(const hkVersionPatchManager*, const char*, int);
    extern const char loadVersion0FailedBoilerPlate[];
    extern const char str_Unable_to_load_class_s_version_0x0_s[];
    extern const char versioningFailedBoilerPlate[];
    extern const char str_Unable_to_version_data_of_class_s_versio[];
}

int checkVersionedClasses(
    const hkDataWorld* world,
    hkTagfileError* errorOut,
    const hkVersionPatchManager* versionManager,
    const hkClassNameRegistry* classReg)
{
    hkArray<const hkDataClass*, hkContainerTempAllocator> classes;
    world->findAllClasses(classes);

    for (int i = 0; i < classes.getSize(); ++i) {
        const char* name = classes[i]->getName();
        int version = classes[i]->getVersion();
        const hkClass* klass = classReg->getClassByName(name);
        if (!klass || klass->getDescribedVersion() != version) {
            hkUint64 key = hkVersionPatchManager_getUid(versionManager, name, version);
            if ((int)versionManager->m_map.getWithDefault(key, ~0ULL) == -1) {
                hkStringBuf sb;
                if (version == 0) {
                    sb.printf(str_Unable_to_load_class_s_version_0x0_s, name, loadVersion0FailedBoilerPlate);
                } else {
                    sb.printf(str_Unable_to_version_data_of_class_s_versio, name, (hkInt64)version, versioningFailedBoilerPlate);
                }
                if (errorOut->m_code == 0) {
                    errorOut->m_code = 4;
                    errorOut->m_message = sb.cString();
                }
                return 0;
            }
        }
    }
    return 1;
}
}   // namespace ns_checkTagfileWorld

// @f4 0x1415021b0  Havok/common/serialize/util/hkSerializeUtil.cpp:92
namespace ns_loadBinaryTagfileIntoWorld {

struct hkDataObjectImpl {
    virtual ~hkDataObjectImpl() {}
    hkUint16 m_externalCount;
    hkUint16 m_pad;
    hkInt32 m_count;

    __forceinline void removeExternalReference() {
        --m_externalCount;
        if (--m_count == 0) {
            delete this;
        }
    }
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
    __forceinline ~hkDataObject() {
        if (m_impl) {
            m_impl->removeExternalReference();
        }
    }
};

class hkBinaryTagfileReader : public hkReferencedObject {
public:
    hkBinaryTagfileReader();
    virtual ~hkBinaryTagfileReader() {}
    virtual hkDataObject load(hkStreamReader* stream, hkDataWorld& world);
};

class hkVersionPatchManager {
public:
    class ClassWrapper : public hkBaseObject {
    public:
        hkUint8 m_pad[8];
    };
    hkResult applyPatches(hkDataWorld& world, ClassWrapper* wrapper) const;
};

class hkDefaultClassWrapper : public hkVersionPatchManager::ClassWrapper {
public:
    hkRefPtr<const hkClassNameRegistry> m_reg;
    hkDefaultClassWrapper(const hkClassNameRegistry* reg);
};

struct hkSerializeErrorDetails {
    int m_id;
    int m_pad;
    hkStringPtr m_defaultMessage;
};

extern const char versioningFailedBoilerPlate[];
extern const hkVersionPatchManager* hkSingleton_hkVersionPatchManager_s_instance;
extern int checkTagfileWorld(hkDataWorld* world, hkSerializeErrorDetails* err, const hkVersionPatchManager* vpm, const hkClassNameRegistry* reg);

hkResult loadBinaryTagfile(hkStreamReader* streamIn, hkDataWorld& world, hkSerializeErrorDetails* errorOut, const hkClassNameRegistry* classReg) {
    hkBinaryTagfileReader reader;
    hkDataObject obj = reader.load(streamIn, world);
    if (!obj.m_impl) {
        if (errorOut && errorOut->m_id == 0) {
            errorOut->m_id = 4;
            errorOut->m_defaultMessage = versioningFailedBoilerPlate;
        }
        return HK_FAILURE;
    }

    if (errorOut && !checkTagfileWorld(&world, errorOut, hkSingleton_hkVersionPatchManager_s_instance, classReg)) {
        return HK_FAILURE;
    }

    hkDefaultClassWrapper wrapper(classReg);
    hkResult res = hkSingleton_hkVersionPatchManager_s_instance->applyPatches(world, &wrapper);
    if (res != HK_SUCCESS) {
        if (errorOut && errorOut->m_id == 0) {
            errorOut->m_id = 4;
            errorOut->m_defaultMessage = versioningFailedBoilerPlate;
        }
        return HK_FAILURE;
    }

    return HK_SUCCESS;
}
}   // namespace ns_loadBinaryTagfileIntoWorld

// @f4 0x141502390  Havok/common/serialize/util/hkSerializeUtil.cpp:128
namespace ns_loadXmlTagfileIntoWorld {

struct hkDataObjectImpl {
    virtual ~hkDataObjectImpl() {}
    hkUint16 m_externalCount;
    hkUint16 m_pad;
    hkInt32 m_count;

    __forceinline void removeExternalReference() {
        --m_externalCount;
        if (--m_count == 0) {
            delete this;
        }
    }
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
    __forceinline ~hkDataObject() {
        if (m_impl) {
            m_impl->removeExternalReference();
        }
    }
};

class hkXmlTagfileReader : public hkReferencedObject {
public:
    hkXmlTagfileReader() : hkReferencedObject() {}
    virtual ~hkXmlTagfileReader() {}
    virtual hkDataObject load(hkStreamReader* stream, hkDataWorld& world);
};

class hkVersionPatchManager {
public:
    class ClassWrapper : public hkBaseObject {
    public:
        hkUint8 m_pad[8];
    };
    hkResult applyPatches(hkDataWorld& world, ClassWrapper* wrapper) const;
};

class hkDefaultClassWrapper : public hkVersionPatchManager::ClassWrapper {
public:
    hkRefPtr<const hkClassNameRegistry> m_reg;
    hkDefaultClassWrapper(const hkClassNameRegistry* reg);
};

struct hkSerializeErrorDetails {
    int m_id;
    int m_pad;
    hkStringPtr m_defaultMessage;
};

extern const char versioningFailedBoilerPlate[];
extern const hkVersionPatchManager* hkSingleton_hkVersionPatchManager_s_instance;
extern int checkTagfileWorld(hkDataWorld* world, hkSerializeErrorDetails* err, const hkVersionPatchManager* vpm, const hkClassNameRegistry* reg);

hkResult loadXmlTagfile(hkStreamReader* streamIn, hkDataWorld& world, hkSerializeErrorDetails* errorOut, const hkClassNameRegistry* classReg) {
    hkXmlTagfileReader reader;
    hkDataObject obj = reader.load(streamIn, world);
    if (!obj.m_impl) {
        if (errorOut && errorOut->m_id == 0) {
            errorOut->m_id = 4;
            errorOut->m_defaultMessage = versioningFailedBoilerPlate;
        }
        return HK_FAILURE;
    }

    if (errorOut && !checkTagfileWorld(&world, errorOut, hkSingleton_hkVersionPatchManager_s_instance, classReg)) {
        return HK_FAILURE;
    }

    hkDefaultClassWrapper wrapper(classReg);
    if (hkSingleton_hkVersionPatchManager_s_instance->applyPatches(world, &wrapper) != HK_SUCCESS) {
        if (errorOut && errorOut->m_id == 0) {
            errorOut->m_id = 4;
            errorOut->m_defaultMessage = versioningFailedBoilerPlate;
        }
        return HK_FAILURE;
    }

    return HK_SUCCESS;
}
}   // namespace ns_loadXmlTagfileIntoWorld

// @f4 0x141502580  Havok/common/serialize/util/hkSerializeUtil.cpp:160
namespace ns_loadPackfile {
class hkTypeInfoRegistry;
class hkIstream : public hkReferencedObject {
public:
    hkIstream(const void*, int);
    virtual ~hkIstream();
    hkRefPtr<hkStreamReader> m_streamReader;
};
namespace hkSerializeUtil {
struct FormatDetails {
    int m_formatType, m_formatVersion;
    hkStringPtr m_version;
    unsigned char m_layoutRules[4];
};
struct ErrorDetails {
    int id;
    hkStringPtr defaultMessage;
    void setErrorIfUnset(int code, const char* message) {
        if (!id) { id = code; defaultMessage = message; }
    }
};
struct LoadOptions {
    unsigned flags;
    const hkClassNameRegistry* m_classNameReg;
    const hkTypeInfoRegistry* m_typeInfoReg;
};
}
using namespace hkSerializeUtil;
class hkSerializeDeprecated : public hkReferencedObject {
public:
    virtual bool isEnabled() const;
    virtual hkResult saveXmlPackfile();
    virtual int isLoadable(const FormatDetails&);
    virtual hkResource* loadOldPackfile(hkStreamReader&, const FormatDetails&, ErrorDetails*);
};
extern hkSerializeDeprecated* hkSingleton_hkSerializeDeprecated_s_instance;
extern const unsigned char hkStructureLayout_HostLayoutRules[4];
extern const int hkBinaryPackfileWriter_CURRENT_FILE_VERSION;
extern int hkString_memCmp(const void*, const void*, int);
extern const char* hkVersionUtil_getCurrentVersion();
extern const hkTypeInfoRegistry* hkSerializeUtil_LoadOptions_getClassNameRegistry(LoadOptions*);
extern hkBool classSignaturesUpToDate(const void*, const hkTypeInfoRegistry*);
extern hkResource* hkNativePackfileUtils_load(const void*, int, const hkTypeInfoRegistry*);

// src: PC_PDB_2019 0x141502580
hkResource* loadPackfile(hkStreamReader* streamIn, const FormatDetails& details,
                         ErrorDetails* errorOut, const hkTypeInfoRegistry* typeReg,
                         LoadOptions options) {
    hkArray<char, hkContainerTempAllocator> buffer;
    if (details.m_formatType == 2) {
        if (!hkString_memCmp(details.m_layoutRules, hkStructureLayout_HostLayoutRules, 4)) {
            if (details.m_version == hkVersionUtil_getCurrentVersion() && details.m_formatVersion == hkBinaryPackfileWriter_CURRENT_FILE_VERSION) {
                buffer.expandBy(sizeof(hkPackfileHeader));
                streamIn->read(buffer.begin(), sizeof(hkPackfileHeader));
                hkPackfileHeader* header = reinterpret_cast<hkPackfileHeader*>(buffer.begin());
                int numSections = header->m_numSections;
                int sectionSize = numSections * sizeof(hkPackfileSectionHeader);
                int sectionStart = static_cast<int>(reinterpret_cast<char*>(header->getSectionHeader(header, 0)) - buffer.begin());
                if (header->m_fileVersion >= 10) {
                    unsigned short predicateSize = header->m_predicateArraySizePlusPadding;
                    streamIn->read(buffer.expandBy(predicateSize), predicateSize);
                }
                int dataSize = 0;
                buffer.expandBy(sectionSize);
                hkPackfileSectionHeader* sections = reinterpret_cast<hkPackfileSectionHeader*>(buffer.begin() + sectionStart);
                streamIn->read(sections, sectionSize);
                for (int i = 0; i < numSections; ++i) dataSize += sections[i].m_endOffset;
                int dataStart = sectionStart + sectionSize;
                buffer.reserveExactly(buffer.getSize() + dataSize);
                buffer.expandBy(dataSize);
                streamIn->read(buffer.begin() + dataStart, dataSize);
                if (classSignaturesUpToDate(buffer.begin(), hkSerializeUtil_LoadOptions_getClassNameRegistry(&options)))
                    return hkNativePackfileUtils_load(buffer.begin(), buffer.getSize(), typeReg);
                if (options.flags & 1) {
                    if (errorOut) errorOut->setErrorIfUnset(4, "Class signatures not up to date.");
                    return 0;
                }
            }
        } else {
            if (errorOut) errorOut->setErrorIfUnset(3, "Wrong platform for packfile");
            return 0;
        }
        if (buffer.getSize()) {
            hkIstream bufferStream(buffer.begin(), buffer.getSize());
            return hkSingleton_hkSerializeDeprecated_s_instance->loadOldPackfile(*bufferStream.m_streamReader, details, errorOut);
        }
    }
    return hkSingleton_hkSerializeDeprecated_s_instance->loadOldPackfile(*streamIn, details, errorOut);
}
}   // namespace ns_loadPackfile

// @f4 0x141502a60  Havok/common/serialize/util/hkSerializeUtil.cpp:303
namespace ns_loadNewPackfileOnHeap {
class Dummy;
template <class Ops, class Allocator> class hkCachedHashMap {
public:
  hkCachedHashMap(Ops);
  ~hkCachedHashMap();
  bool valid(Dummy *it) const {
    hkBool result = isValid(it);
    return result;
  }
  Dummy *getIterator() const;
  Dummy *getNext(Dummy *) const;
  hkBool isValid(Dummy *) const;
  hkUlong getValue(Dummy *) const;
  hkUlong getKey(Dummy *) const;
  void insert(hkUlong, hkUlong);
  hkUlong m_mapState[3];
};
class hkTypeInfoRegistry : public hkReferencedObject {
public:
  typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>
      TypeMap;
  TypeMap m_map;
  int m_finishFlag, m_informMemoryTracker;
  hkTypeInfoRegistry(int finishFlag, int informMemoryTracker)
      : m_map(hkStringMapOperations()), m_finishFlag(finishFlag),
        m_informMemoryTracker(informMemoryTracker) {}
  void merge(const hkTypeInfoRegistry &other) {
    for (Dummy *it = other.m_map.getIterator(); other.m_map.valid(it);
         it = other.m_map.getNext(it))
      m_map.insert(other.m_map.getKey(it), other.m_map.getValue(it));
  }
};
class hkResource : public hkReferencedObject {
public:
  virtual const char *getName() const;
  virtual void callDestructors();
  struct Import;
  struct Export;
  virtual void getImportsExports(hkArray<Import> &, hkArray<Export> &) const;
  virtual void *getContentsPointer(const char *,
                                   const hkTypeInfoRegistry *) const;
  virtual const char *getContentsTypeName() const;
};
class hkObjectResource : public hkResource {};
class hkDataObjectImpl {
public:
  virtual ~hkDataObjectImpl();
  unsigned short m_externalCount, m_memSize;
  int m_count;
  void removeExternalReference() {
    --m_externalCount;
    if (!--m_count)
      delete this;
  }
};
class hkDataObject {
public:
  hkDataObjectImpl *m_impl;
  hkDataObject(hkDataObjectImpl *impl) : m_impl(impl) {
    if (impl) {
      ++impl->m_externalCount;
      ++impl->m_count;
    }
  }
  ~hkDataObject() {
    if (m_impl) {
      m_impl->removeExternalReference();
    }
  }
};
class hkDataWorldNative {
public:
  hkDataWorldNative(hkBool);
  virtual ~hkDataWorldNative();
  void setClassRegistry(const hkClassNameRegistry *);
  hkDataObjectImpl *wrapObject(void *, const hkClass &) const;
  char m_worldState[360 - sizeof(void *)];
};
namespace hkDataObjectUtil {
hkObjectResource *toObjectWithRegistry(const hkDataObject &,
                                       const hkClassNameRegistry *,
                                       const hkTypeInfoRegistry *, unsigned);
}
namespace hkSerializeUtil {
struct FormatDetails;
struct ErrorDetails;
struct LoadOptions {
  unsigned flags;
  const hkClassNameRegistry *m_classNameReg;
  const hkTypeInfoRegistry *m_typeInfoReg;
};
} // namespace hkSerializeUtil
extern hkResource *loadPackfile_hkSerializeUtil(hkStreamReader *,
                                 const hkSerializeUtil::FormatDetails &,
                                 hkSerializeUtil::ErrorDetails *,
                                 const hkTypeInfoRegistry *,
                                 hkSerializeUtil::LoadOptions);
// src: PC_PDB_2019 0x141502a60
hkObjectResource *loadNewPackfileOnHeap(
    hkStreamReader *streamIn, const hkSerializeUtil::FormatDetails &details,
    hkSerializeUtil::ErrorDetails *errorOut,
    const hkClassNameRegistry *classReg, const hkTypeInfoRegistry *typeReg,
    hkSerializeUtil::LoadOptions options) {
  hkTypeInfoRegistry noFinish(0, 1);
  noFinish.merge(*typeReg);
  hkRefPtr<hkResource> resource;
  resource.setAndDontIncrementRefCount(
      loadPackfile_hkSerializeUtil(streamIn, details, errorOut, &noFinish, options));
  if (resource) {
    hkDataWorldNative world(false);
    world.setClassRegistry(classReg);
    const hkClass *type =
        classReg->getClassByName(resource->getContentsTypeName());
    if (type) {
      hkDataObject contents(
          world.wrapObject(resource->getContentsPointer(0, typeReg), *type));
      return hkDataObjectUtil::toObjectWithRegistry(contents, classReg, typeReg,
                                                    1);
    }
  }
  return 0;
}
}   // namespace ns_loadNewPackfileOnHeap

// @f4 0x141503830
namespace ns_hkDefaultClassWrapper_dtor {



struct __declspec(novtable) ShapeHolder : hkBaseObject {
    ~ShapeHolder();

    uint64_t unk08;
    hkRefPtr<hkReferencedObject> shape;
};

ShapeHolder::~ShapeHolder() {
}
}   // namespace ns_hkDefaultClassWrapper_dtor
