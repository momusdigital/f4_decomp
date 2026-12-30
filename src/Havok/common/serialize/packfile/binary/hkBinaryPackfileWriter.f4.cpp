// Functions of Havok/common/serialize/packfile/binary/hkBinaryPackfileWriter in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "shared/hkStringMapOperations.h"
#include "types/hkClass.h"
#include "types/hkClassEnum.h"
#include "types/hkObjectWriter.h"
#include "types/hkStructureLayout.h"

// @f4 0x1417e0110  Havok/common/serialize/packfile/binary/hkBinaryPackfileWriter.cpp:142
namespace ns_hkBinaryPackfileWriter_fillSectionTags {
void hkString_memSet(void* dst, int c, int n);

struct hkPackfileSectionHeader
{
    hkPackfileSectionHeader()
    {
        hkString_memSet(this, 0, 8);
    }

    char m_sectionTag[19];
    char m_nullByte;
    int m_absoluteDataStart;
    int m_localFixupsOffset;
    int m_globalFixupsOffset;
    int m_virtualFixupsOffset;
    int m_exportsOffset;
    int m_importsOffset;
    int m_endOffset;
    int m_pad[4];
};

int getArraySizeInBytes_hkPackfileSectionHeader(const hkArray<hkPackfileSectionHeader, hkContainerHeapAllocator>& a);

class hkPackfileWriter
{
public:
    struct Options;
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    hkArray<const char*> m_knownSections;
};

class hkBinaryPackfileWriter : public hkPackfileWriter
{
public:
    struct SaveContext
    {
        const hkPackfileWriter::Options& m_options;
        hkArray<hkPackfileSectionHeader, hkContainerHeapAllocator> m_sectionHeaders;
    };

    void fillSectionTags(SaveContext& context);
};

// src: PC_PDB_2019 0x1417e0110
void hkBinaryPackfileWriter::fillSectionTags(hkBinaryPackfileWriter::SaveContext& context)
{
    hkArray<hkPackfileSectionHeader>& headers = context.m_sectionHeaders;
    headers.setSize(m_knownSections.getSize());
    int numBytes = getArraySizeInBytes_hkPackfileSectionHeader(headers);
    hkString_memSet(headers.begin(), -1, numBytes);
    for (int i = 0; i < m_knownSections.getSize(); ++i)
    {
        hkString::strNcpy(headers[i].m_sectionTag, *(m_knownSections.begin() + i), 19);
    }
}
}   // namespace ns_hkBinaryPackfileWriter_fillSectionTags

// @f4 0x1417e0210  Havok/common/serialize/packfile/binary/hkBinaryPackfileWriter.cpp:207
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("INDEX_CLASSNAMES")
#pragma push_macro("INDEX_FIRST_NORMAL")
namespace ns_hkBinaryPackfileWriter_writeAllObjects {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkBinaryPackfileWriter::writeAllObjects (0x1417e0210, 2284 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?writeAllObjects@hkBinaryPackfileWriter@@AEAAXAEAUSaveContext@1@@Z
// signature:  private: void __cdecl hkBinaryPackfileWriter::writeAllObjects(struct hkBinaryPackfileWriter::SaveContext &)
// params:     hkBinaryPackfileWriter::SaveContext & context
// locals:     specialClasses, writtenClassnames, oa, fixups  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1417c88c0 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>::hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
// callee:     0x1414ff3b0 hkClass::getName
// callee:     0x1417c8ee0 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>::insert
// callee:     0x1417e0040 hkBinaryPackfileWriter::writeClassName
// callee:     0x1417c8ad0 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>::findKey
// callee:     0x1417c90b0 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>::isValid
// callee:     0x1417e1020 padUp  (by address: padUp)
// callee:     0x1417c8910 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>::~hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
// callee:     0x1414d7140 hkArrayUtil::_reserve
// callee:     0x141934950 hkRelocationInfo::~hkRelocationInfo
// callee:     0x1417c7230 hkPackfileWriter::sectionTagToIndex
// callee:     0x1416dc990 hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >::getWithDefault
// callee:     0x1414d7200 hkArrayUtil::_reserveMore
// callee:     0x1417c5600 hkOArchive::hkOArchive
// callee:     0x1417c5ca0 hkOArchive::writeArrayGeneric
// callee:     0x1417e2910 hkArray<hkRelocationInfo::Global,hkContainerHeapAllocator>::swap  (by address: hkArray_hkRelocationInfo_Global_hkContainerHeapAllocator_swap)
// callee:     0x1417e28e0 hkArray<hkRelocationInfo::Global,hkContainerHeapAllocator>::swap  (by address: hkArray_hkRelocationInfo_Finish_hkContainerHeapAllocator_swap)
// callee:     0x1417c59e0 hkOArchive::write32u  (by address: hkOArchive_write32)
// callee:     0x1416549e0 hkString::strLen
// callee:     0x1417c5ea0 hkOArchive::writeRaw
// callee:     0x1417e2940 hkArray<hkRelocationInfo::Import,hkContainerHeapAllocator>::swap
// callee:     0x1417c58a0 hkOArchive::~hkOArchive
//   note:     hkArrayUtil::_reserve is a member of the shared hkArrayUtil: public: static struct hkResult __cdecl hkArrayUtil::_reserve(class hkMemoryAllocator &,void *,int,int)
//   note:     hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >::getWithDefault is a member of the shared hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >: public: unsigned __int64 __cdecl hkMapBase<unsigned __int64,unsigned __int64,struct hkMapOperations<unsigned __int64> >::getWithDefault(unsigned __int64,unsigned __int64)const
//   note:     hkArrayUtil::_reserveMore is a member of the shared hkArrayUtil: public: static void __cdecl hkArrayUtil::_reserveMore(class hkMemoryAllocator &,void *,int)
//   note:     hkArray<hkRelocationInfo::Import,hkContainerHeapAllocator>::swap is a member of the shared hkArray<hkRelocationInfo::Import,hkContainerHeapAllocator>: public: void __cdecl hkArray<struct hkRelocationInfo::Import,struct hkContainerHeapAllocator>::swap(class hkArray<struct hkRelocationInfo::Import,struct hkContainerHeapAllocator> &)
// vcalls:     through vtable slots +0x20 (slot 4), +0x28 (slot 5), +0x40 (slot 8), +0x48 (slot 9)
//   vtable:   hkBinaryPackfileWriter: base hkPackfileWriter: slot 8 (+0x40) holds _purecall, not a hkPackfileWriter member (folded code or pure virtual)
//   vtable:   hkOArchive: virtuals declared in vftable order (1 entries)
//   vtable:   hkObjectWriter: slot 4 (+0x20) holds _purecall, not a hkObjectWriter member (folded code or pure virtual)
//   vtable:   hkPackfileWriter: slot 8 (+0x40) holds _purecall, not a hkPackfileWriter member (folded code or pure virtual)
//   vtable:   hkPlatformObjectWriter: base hkObjectWriter: slot 4 (+0x20) holds _purecall, not a hkObjectWriter member (folded code or pure virtual)
// lines:      122 statement groups from the dev PDB line table (1.10.155 rva 0x17e0200, relocations only)
//   +0x00..+0x1c hkbinarypackfilewriter.cpp:207  11 ins
//   +0x1d..+0x23 hkbinarypackfilewriter.cpp:211  2 ins
//   +0x24..+0x30 hkbinarypackfilewriter.cpp:212  4 ins  calls qword ptr [rax + 0x48]
//   +0x31..+0x34 hkbinarypackfilewriter.cpp:214  1 ins
//   +0x35..+0x38 hkbinarypackfilewriter.cpp:212  1 ins
//   +0x39..+0x42 hkbinarypackfilewriter.cpp:214  3 ins  calls ??0?$hkCachedHashMap@UhkStringMapOperations@@UhkContainerHea
//   +0x43..+0x49 hkbinarypackfilewriter.cpp:216  1 ins
//   +0x4a..+0x71 hkbinarypackfilewriter.cpp:217  8 ins
//   +0x72..+0x90 hkbinarypackfilewriter.cpp:219  7 ins  calls ?getName@hkClass@@QEBAPEBDXZ, ?insert@?$hkCachedHashMap@UhkStringMapOperations@@UhkContain
//   +0x91..+0xab hkbinarypackfilewriter.cpp:220  8 ins  calls ?writeClassName@hkBinaryPackfileWriter@@AEAAXAEAUSaveContext
//   +0xac..+0xbf hkbinarypackfilewriter.cpp:223  5 ins
//   +0xc0..+0xef hkbinarypackfilewriter.cpp:226  12 ins  calls ?getName@hkClass@@QEBAPEBDXZ, ?findKey@?$hkCachedHashMap@UhkStringMapOperations@@UhkContai, ?isValid@?$hkCachedHashMap@UhkStringMapOperations@@UhkContai
//   +0xf0..+0x10f hkbinarypackfilewriter.cpp:230  7 ins  calls ?getName@hkClass@@QEBAPEBDXZ, ?insert@?$hkCachedHashMap@UhkStringMapOperations@@UhkContain
//   +0x110..+0x127 hkbinarypackfilewriter.cpp:231  6 ins  calls ?writeClassName@hkBinaryPackfileWriter@@AEAAXAEAUSaveContext
//   +0x128..+0x134 hkbinarypackfilewriter.cpp:223  4 ins
//   +0x135..+0x145 hkbinarypackfilewriter.cpp:234  4 ins  calls padUp
//   +0x146..+0x157 hkbinarypackfilewriter.cpp:235  5 ins  calls qword ptr [rax + 0x48]
//   +0x158..+0x15b hkbinarypackfilewriter.cpp:236  1 ins
//   +0x15c..+0x15f hkbinarypackfilewriter.cpp:237  1 ins
//   +0x160..+0x163 hkbinarypackfilewriter.cpp:238  1 ins
//   +0x164..+0x167 hkbinarypackfilewriter.cpp:239  1 ins
//   +0x168..+0x16b hkbinarypackfilewriter.cpp:240  1 ins
//   +0x16c..+0x174 hkbinarypackfilewriter.cpp:241  2 ins  calls ??1?$hkCachedHashMap@UhkStringMapOperations@@UhkContainerHea
//   +0x175..+0x1b4 hkbinarypackfilewriter.cpp:244  16 ins  calls ?_reserve@hkArrayUtil@@SA?AUhkResult@@AEAVhkMemoryAllocator@
//   +0x1b5..+0x298 hkbinarypackfilewriter.cpp:245  60 ins  calls ?_reserve@hkArrayUtil@@SA?AUhkResult@@AEAVhkMemoryAllocator@, ??1hkRelocationInfo@@QEAA@XZ
//   +0x299..+0x2a7 hkbinarypackfilewriter.cpp:248  3 ins  calls ?sectionTagToIndex@hkPackfileWriter@@IEAAIPEBD@Z
//   +0x2a8..+0x2c8 hkbinarypackfilewriter.cpp:249  8 ins
//   +0x2c9..+0x2d1 hkbinarypackfilewriter.cpp:245  2 ins
//   +0x2d2..+0x2d8 hkbinarypackfilewriter.cpp:249  2 ins
//   +0x2d9..+0x2e7 hkbinarypackfilewriter.cpp:252  4 ins  calls qword ptr [rax + 0x48]
//   +0x2e8..+0x2ea hkbinarypackfilewriter.cpp:253  1 ins
//   +0x2eb..+0x2ee hkbinarypackfilewriter.cpp:252  1 ins
//   +0x2ef..+0x2f1 hkbinarypackfilewriter.cpp:256  1 ins
//   +0x2f2..+0x336 hkbinarypackfilewriter.cpp:253  13 ins
//   +0x337..+0x344 hkbinarypackfilewriter.cpp:256  5 ins
//   +0x345..+0x35f hkbinarypackfilewriter.cpp:284  6 ins
//   +0x360..+0x36a hkbinarypackfilewriter.cpp:288  3 ins
//   +0x36b..+0x374 hkbinarypackfilewriter.cpp:290  2 ins
//   +0x375..+0x37f hkbinarypackfilewriter.cpp:291  2 ins
//   +0x380..+0x390 hkbinarypackfilewriter.cpp:284  5 ins
//   +0x391..+0x395 hkbinarypackfilewriter.cpp:385  1 ins
//   +0x396..+0x3af hkbinarypackfilewriter.cpp:258  7 ins
//   +0x3b0..+0x3b6 hkbinarypackfilewriter.cpp:260  2 ins
//   +0x3b7..+0x3bc hkbinarypackfilewriter.cpp:262  2 ins
//   +0x3bd..+0x3c4 hkbinarypackfilewriter.cpp:264  2 ins
//   +0x3c5..+0x3cc hkbinarypackfilewriter.cpp:265  2 ins
//   +0x3cd..+0x3d3 hkbinarypackfilewriter.cpp:267  2 ins
//   +0x3d4..+0x3e5 hkbinarypackfilewriter.cpp:268  5 ins  calls qword ptr [rax + 0x48]
//   +0x3e6..+0x3f6 hkbinarypackfilewriter.cpp:270  5 ins
//   +0x3f7..+0x41d hkbinarypackfilewriter.cpp:272  9 ins  calls qword ptr [rax + 0x20]
//   +0x41e..+0x41f hkbinarypackfilewriter.cpp:274  1 ins
//   +0x420..+0x437 hkbinarypackfilewriter.cpp:277  7 ins  calls qword ptr [rax + 0x28]
//   +0x438..+0x458 hkbinarypackfilewriter.cpp:258  8 ins
//   +0x459..+0x46f hkbinarypackfilewriter.cpp:298  5 ins
//   +0x470..+0x47e hkbinarypackfilewriter.cpp:300  4 ins
//   +0x47f..+0x496 hkbinarypackfilewriter.cpp:301  6 ins
//   +0x497..+0x4bf hkbinarypackfilewriter.cpp:306  9 ins
//   +0x4c0..+0x4e0 hkbinarypackfilewriter.cpp:308  8 ins  calls ?getWithDefault@?$hkMapBase@_K_KU?$hkMapOperations@_K@@@@QEB
//   +0x4e1..+0x4e3 hkbinarypackfilewriter.cpp:313  1 ins
//   +0x4e4..+0x4e8 hkbinarypackfilewriter.cpp:310  1 ins
//   +0x4e9..+0x4eb hkbinarypackfilewriter.cpp:313  1 ins
//   +0x4ec..+0x4ee hkbinarypackfilewriter.cpp:310  1 ins
//   +0x4ef..+0x4f4 hkbinarypackfilewriter.cpp:313  1 ins
//   +0x4f5..+0x4f9 hkbinarypackfilewriter.cpp:310  1 ins
//   +0x4fa..+0x523 hkbinarypackfilewriter.cpp:313  11 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0x524..+0x525 hkbinarypackfilewriter.cpp:314  1 ins
//   +0x526..+0x529 hkbinarypackfilewriter.cpp:313  1 ins
//   +0x52a..+0x52d hkbinarypackfilewriter.cpp:314  1 ins
//   +0x52e..+0x531 hkbinarypackfilewriter.cpp:313  1 ins
//   +0x532..+0x533 hkbinarypackfilewriter.cpp:314  1 ins
//   +0x534..+0x537 hkbinarypackfilewriter.cpp:315  1 ins
//   +0x538..+0x55b hkbinarypackfilewriter.cpp:316  10 ins
//   +0x55c..+0x55e hkbinarypackfilewriter.cpp:306  1 ins
//   +0x55f..+0x580 hkbinarypackfilewriter.cpp:316  7 ins
//   +0x581..+0x598 hkbinarypackfilewriter.cpp:306  6 ins
//   +0x599..+0x5aa hkbinarypackfilewriter.cpp:360  4 ins  calls ??0hkOArchive@@QEAA@PEAVhkStreamWriter@@VhkBool@@@Z
//   +0x5ab..+0x5b4 hkbinarypackfilewriter.cpp:363  3 ins  calls qword ptr [rax + 0x48]
//   +0x5b5..+0x5d8 hkbinarypackfilewriter.cpp:365  8 ins  calls ?writeArrayGeneric@hkOArchive@@QEAAXPEBXHH@Z
//   +0x5d9..+0x5e9 hkbinarypackfilewriter.cpp:366  4 ins  calls padUp
//   +0x5ea..+0x5f3 hkbinarypackfilewriter.cpp:369  3 ins  calls qword ptr [rax + 0x48]
//   ... 42 more groups
//   statement order: 207 211 212 214 212 214 216 217 219 220 223 226 230 231 223 234 235 236 237 238 239 240 241 244 245 248 249 245 249 252 253 252 256 253 256 284 288 290 291 284 385 258 260 262 264 265 267 268 270 272 274 277 258 298 300 301 306 308 313 310
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkBinaryPackfileWriter.obj  (module hkBinaryPackfileWriter.obj, compiler 17.0.61219.0, build_diff relocations only, tier high)
// source:     Havok/Common/Serialize/Packfile/Binary/hkBinaryPackfileWriter.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/Serialize/hkSerialize.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/common/serialize/packfile/binary/hkbinarypackfilewriter.h:19
// types:      27 defined here, 8 forward-declared, 3 enums; UNRESOLVED: Dummy (no class record in the PDB facts)
// no record:  Dummy (the PDB facts have no class record; forward-declared only)
// enums:      hkClass::FlagValues, hkClassEnum::FlagValues, hkObjectCopier::ObjectCopierFlagBits (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif
#ifndef HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#endif

template<class T0, class T1> class hkStringMap;
template<class T0, class T1> class hkCachedHashMap;
template<class T0, class T1, class T2> class hkSerializeMultiMap;
template<class T0, class T1> class hkStorageStringMap;
class Dummy;
class hkBinaryPackfileWriter;
class hkCustomAttributes;
class hkOArchive;
class hkObjectCopier;
class hkObjectWriter;
class hkPackfileSectionHeader;
class hkPackfileWriter;
class hkPlatformObjectWriter;
class hkRelocationInfo;
class hkVtableClassRegistry;
// Havok/common/serialize/util/hkserializemultimap.h:18  (size 0x28)
template<> class hkSerializeMultiMap<void const *,int,hkPointerMap<void const *,int,hkContainerHeapAllocator> >
{
public:
    struct Value;
    hkArray<hkSerializeMultiMap<void const *,int,hkPointerMap<void const *,int,hkContainerHeapAllocator> >::Value,hkContainerHeapAllocator> m_valueChain;   // 0x0
    hkPointerMap<void const *,int,hkContainerHeapAllocator> m_indexMap;   // 0x10
    int m_freeChainStart;   // 0x20
};
// src: Havok 2013.2 Source/Common/Base/Container/StringMap/hkCachedHashMap.h:14  (size 0x18)
template<class Operations, class Allocator>
class hkCachedHashMap
{
public:
    struct Elem;
    typedef Dummy* Iterator;
    hkCachedHashMap(Operations ops = Operations());   // callee 0x1417c88c0
    ~hkCachedHashMap();
    void insert(hkUlong key, hkUlong val);   // callee 0x1417c8ee0
    Iterator findKey(hkUlong key) const;   // callee 0x1417c8ad0
    hkBool isValid(Iterator it) const;   // callee 0x1417c90b0
    hkBool hasKey(hkUlong key) const { return isValid(findKey(key)); }
    Elem* m_elem;   // 0x0
    int m_numElems;   // 0x8
    int m_hashMod;   // 0xc
    Operations m_ops;   // 0x10
};
// src: Havok 2013.2 Source/Common/Base/Container/StringMap/hkStringMap.h:35  (size 0x18)
template<class V, class Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    hkStringMap() {}
    __forceinline void insert(const char* key, V val) { m_map.insert((hkUlong)key, (hkUlong)val); }
    __forceinline hkBool hasKey(const char* key) const { return m_map.hasKey((hkUlong)key); }
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;   // 0x0
};
// Havok/common/serialize/packfile/hkpackfilewriter.h:29  (size 0x138)
class hkPackfileWriter : public hkReferencedObject
{
public:
    class AddObjectListener;
    struct Options;
    struct PendingWrite;
    // Havok/common/serialize/packfile/hkpackfilewriter.h:163  (size 0x28)
    struct PendingWrite
    {
        const void* m_pointer;   // 0x0
        const hkClass* m_klass;   // 0x8
        const void* m_origPointer;   // 0x10
        const hkClass* m_origClass;   // 0x18
        int m_sectionIndex;   // 0x20
        int m_dataSize;   // 0x24
    };
    // Havok/common/serialize/packfile/hkpackfilewriter.h:54  (size 0x28)
    struct Options
    {
        unsigned int m_userTag;   // 0x0
        hkStructureLayout m_layout;   // 0x4
        hkBool m_writeMetaInfo;   // 0x8
        hkBool m_writeSerializedFalse;   // 0x9
        const char* m_contentsVersion;   // 0x10
        hkArray<unsigned short,hkContainerHeapAllocator> m_truePredicates;   // 0x18
    };
    // virtual list not emitted: slot 8 (+0x40) holds _purecall, not a hkPackfileWriter member (folded code or pure virtual)
protected:
    unsigned int sectionTagToIndex(char const * sectionTag);   // callee 0x1417c7230
public:
    hkArray<hkPackfileWriter::PendingWrite,hkContainerHeapAllocator> m_pendingWrites;   // 0x10
    hkPointerMap<void const *,int,hkContainerHeapAllocator> m_knownObjects;   // 0x20
    hkPointerMap<void const *,char const *,hkContainerHeapAllocator> m_imports;   // 0x30
    hkPointerMap<void const *,char const *,hkContainerHeapAllocator> m_exports;   // 0x40
    hkStringMap<hkClass const *,hkContainerHeapAllocator> m_knownClasses;   // 0x50
    hkPointerMap<void const *,void const *,hkContainerHeapAllocator> m_replacements;   // 0x68
    hkArray<char *,hkContainerHeapAllocator> m_knownSections;   // 0x78
    hkStringMap<int,hkContainerHeapAllocator> m_sectionTagToIndex;   // 0x88
    hkArray<hkVariant,hkContainerHeapAllocator> m_objectsWithUnregisteredClass;   // 0xa0
    int m_contentsPtrPWIndex;   // 0xb0
    int m_contentsClassPWIndex;   // 0xb4
    int m_numDataInstances;   // 0xb8
    int m_numClassInstances;   // 0xbc
    hkPointerMap<void const *,unsigned int,hkContainerHeapAllocator> m_sectionOverrideByPointer;   // 0xc0
    hkStringMap<unsigned int,hkContainerHeapAllocator> m_sectionOverrideByType;   // 0xd0
    hkSerializeMultiMap<void const *,int,hkPointerMap<void const *,int,hkContainerHeapAllocator> > m_pwIndexesFromReferencedPointer;   // 0xe8
    hkPackfileWriter::Options m_startOptions;   // 0x110
};
// Havok/common/serialize/serialize/hkobjectwriter.h:14  (size 0x10)
class hkObjectWriter : public hkReferencedObject
{
public:
    // src: Source/Common/Serialize/Serialize/hkObjectWriter.h:22
    virtual hkResult writeObject(hkStreamWriter* stream, const void* object, const hkClass& klass, hkRelocationInfo& reloc) = 0;
    virtual hkResult writeRaw(hkStreamWriter* stream, const void* data, int dataLen) = 0;
};
// Havok/common/serialize/serialize/platform/hkplatformobjectwriter.h:19  (size 0x20)
class hkPlatformObjectWriter : public hkObjectWriter
{
public:
    class Cache;
    // Havok/common/serialize/serialize/platform/hkplatformobjectwriter.h:23  (size 0x40)
    class Cache : public hkReferencedObject
    {
    public:
        hkPointerMap<void const *,void *,hkContainerHeapAllocator> m_platformClassFromHostClass;   // 0x10
        hkPointerMap<hkClass const *,int,hkContainerHeapAllocator> m_platformClassComputed;   // 0x20
        hkArray<void *,hkContainerHeapAllocator> m_allocations;   // 0x30
    };
    // src: Source/Common/Serialize/Serialize/Platform/hkPlatformObjectWriter.h:48
    virtual hkResult writeObject(hkStreamWriter* stream, const void* object, const hkClass& klass, hkRelocationInfo& reloc);
    virtual hkResult writeRaw(hkStreamWriter* stream, const void* data, int dataLen);
    const hkStructureLayout& getLayout() const;
    hkObjectCopier* m_copier;   // 0x10
    hkPlatformObjectWriter::Cache* m_cache;   // 0x18
};
// src: Havok 2013.2 hkBinaryPackfileWriter.cpp:72
namespace
{
    struct WriteLocation
    {
        int m_sectionIndex;
        int m_offset;
    };
}

// Havok/common/serialize/packfile/binary/hkbinarypackfilewriter.h:19  (size 0x140)
class hkBinaryPackfileWriter : public hkPackfileWriter
{
public:
    struct SaveContext;
    // Havok/common/serialize/packfile/binary/hkbinarypackfilewriter.cpp:90  (size 0x80)
    struct SaveContext
    {
        const hkPackfileWriter::Options& m_options;   // 0x0
        hkArray<hkPackfileSectionHeader,hkContainerHeapAllocator> m_sectionHeaders;   // 0x8
        hkArray<WriteLocation,hkContainerHeapAllocator> m_locations;   // 0x18 (reconstructed: 8-byte elements)
        hkStreamWriter* m_stream;   // 0x28
        hkPlatformObjectWriter m_writer;   // 0x30
        hkStringMap<int,hkContainerHeapAllocator> m_usedClassNames;   // 0x50
        hkArray<hkRelocationInfo,hkContainerHeapAllocator> m_relocsBySect;   // 0x68
        hkBool m_endianSwapRequired;   // 0x78
    };
    // virtual list not emitted: base hkPackfileWriter: slot 8 (+0x40) holds _purecall, not a hkPackfileWriter member (folded code or pure virtual)
private:
    void writeAllObjects(hkBinaryPackfileWriter::SaveContext & context);   // the target
    void writeClassName(hkBinaryPackfileWriter::SaveContext & context, hkClass const & k, int absoluteDataStart);   // callee 0x1417e0040
public:
    hkBool m_writeSerializeIgnore;   // 0x138
};
// Havok/common/base/reflection/hkcustomattributes.h:17  (size 0x10)
class hkCustomAttributes
{
public:
    struct Attribute;
    const hkCustomAttributes::Attribute* m_attributes;   // 0x0
    int m_numAttributes;   // 0x8
};
// Havok/common/serialize/packfile/binary/hkpackfilesectionheader.h:26  (size 0x40)
class hkPackfileSectionHeader
{
public:
    hkPackfileSectionHeader() { hkString::memSet(this, 0, sizeof(this)); }
    char m_sectionTag[19];   // 0x0
    char m_nullByte;   // 0x13
    int m_absoluteDataStart;   // 0x14
    int m_localFixupsOffset;   // 0x18
    int m_globalFixupsOffset;   // 0x1c
    int m_virtualFixupsOffset;   // 0x20
    int m_exportsOffset;   // 0x24
    int m_importsOffset;   // 0x28
    int m_endOffset;   // 0x2c
    int m_pad[4];   // 0x30
};
// Havok/common/serialize/copier/hkobjectcopier.h:22  (size 0x20)
class hkObjectCopier : public hkReferencedObject
{
public:
    enum ObjectCopierFlagBits {};   // enumerators are not in the PDB facts
    hkStructureLayout m_layoutIn;   // 0x10
    hkStructureLayout m_layoutOut;   // 0x14
    hkFlags<hkObjectCopier::ObjectCopierFlagBits,unsigned int> m_flags;   // 0x18
    hkBool m_byteSwap;   // 0x1c
};
// Havok/common/serialize/serialize/hkrelocationinfo.h:16  (size 0x48)
class hkRelocationInfo
{
public:
    struct Finish;
    struct Global;
    struct Import;
    struct Local;
    // Havok/common/serialize/serialize/hkrelocationinfo.h:37  (size 0x8)
    struct Local
    {
        hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const; // src: Havok 2013.2 hkRelocationInfo.h:38
        Local(int f, int t) : m_fromOffset(f), m_toOffset(t) {}
        int m_fromOffset;   // 0x0
        int m_toOffset;   // 0x4
    };
    // Havok/common/serialize/serialize/hkrelocationinfo.h:54  (size 0x20)
    struct Global
    {
        hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const; // src: Havok 2013.2 hkRelocationInfo.h:55
        int m_fromOffset;   // 0x0
        void* m_toAddress;   // 0x8
        const hkClass* m_toClass;   // 0x10
        unsigned int m_related;   // 0x18
    };
    // Havok/common/serialize/serialize/hkrelocationinfo.h:76  (size 0x10)
    struct Finish
    {
        hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const; // src: Havok 2013.2 hkRelocationInfo.h:77
        int m_fromOffset;   // 0x0
        const char* m_className;   // 0x8
    };
    // Havok/common/serialize/serialize/hkrelocationinfo.h:92  (size 0x10)
    struct Import
    {
        hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const; // src: Havok 2013.2 hkRelocationInfo.h:93
        int m_fromOffset;   // 0x0
        const char* m_identifier;   // 0x8
    };
    // src: Source/Common/Serialize/Serialize/hkRelocationInfo.h:22
    hkRelocationInfo() : m_pool(0) {}
    ~hkRelocationInfo();   // callee 0x141934950
    void addLocal(int fromOffset, int toOffset);
    hkArray<hkRelocationInfo::Local,hkContainerHeapAllocator> m_local;   // 0x0
    hkArray<hkRelocationInfo::Global,hkContainerHeapAllocator> m_global;   // 0x10
    hkArray<hkRelocationInfo::Finish,hkContainerHeapAllocator> m_finish;   // 0x20
    hkArray<hkRelocationInfo::Import,hkContainerHeapAllocator> m_imports;   // 0x30
    hkStorageStringMap<int,hkContainerHeapAllocator>* m_pool;   // 0x40
};
// Havok/common/base/system/io/oarchive/hkoarchive.h:19  (size 0x20)
class hkOArchive : public hkReferencedObject
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkOArchive();   // slot 0 (+0x0)
    hkOArchive(hkStreamWriter * sw, hkBool bs);   // callee 0x1417c5600
    void writeArrayGeneric(void const * ptr, int elemSize, int arraySize);   // callee 0x1417c5ca0
    int writeRaw(void const * buf, int nbytes);   // callee 0x1417c5ea0
    // callee 0x1417c58a0: ~hkOArchive (destructor already declared above)
    hkRefPtr<hkStreamWriter> m_writer;   // 0x10
    hkBool m_byteSwap;   // 0x18
};
namespace hkString {
    int strLen(char const * src);   // callee 0x1416549e0
    void memSet(void* dest, int c, int n);
}
extern "C" void padUp(hkStreamWriter* s, int align, char pad);   // padUp
extern "C" void hkArray_hkRelocationInfo_Global_hkContainerHeapAllocator_swap(hkArray<hkRelocationInfo::Global,hkContainerHeapAllocator>* self, hkArray<hkRelocationInfo::Global,hkContainerHeapAllocator> & a);   // hkArray<Global>::swap
extern "C" void hkArray_hkRelocationInfo_Finish_hkContainerHeapAllocator_swap(hkArray<hkRelocationInfo::Finish,hkContainerHeapAllocator>* self, hkArray<hkRelocationInfo::Finish,hkContainerHeapAllocator> & a);   // hkArray<Finish>::swap
extern "C" void hkArray_hkRelocationInfo_Import_hkContainerHeapAllocator_swap(hkArray<hkRelocationInfo::Import,hkContainerHeapAllocator>* self, hkArray<hkRelocationInfo::Import,hkContainerHeapAllocator> & a);   // hkArray<Import>::swap
extern "C" void hkOArchive_write32(hkOArchive* self, unsigned int u);   // hkOArchive::write32u (its decorated name ?write32u@hkOArchive@@QEAAXI@Z is not in the checker's symbol map, so the call binds by address)

extern const hkClass hkClassClass; // hkClassClass (src: PC_PDB_2019)
extern const hkClass hkClassMemberClass_2; // hkClassMemberClass (src: PC_PDB_2019)
extern const hkClass hkClassEnumClass; // hkClassEnumClass (src: PC_PDB_2019)
extern const hkClass hkClassEnumItemClass; // hkClassEnumItemClass (src: PC_PDB_2019)
extern const char* hkPackfileWriter_SECTION_TAG_TYPES; // hkPackfileWriter::SECTION_TAG_TYPES (src: PC_PDB_2019)

#define INDEX_CLASSNAMES 0
#define INDEX_FIRST_NORMAL 1

// src: Havok 2013.2 Source/Common/Serialize/Packfile/Binary/hkBinaryPackfileWriter.cpp:195
void hkBinaryPackfileWriter::writeAllObjects(SaveContext& context)
{
    hkPackfileSectionHeader& section = context.m_sectionHeaders[INDEX_CLASSNAMES];
    section.m_absoluteDataStart = context.m_stream->tell();

    {
        hkStringMap<hkBool32> writtenClassnames;
        const hkClass* specialClasses[] = { &hkClassClass, &hkClassMemberClass_2, &hkClassEnumClass, &hkClassEnumItemClass };
        for (int i = 0; i < int(sizeof(specialClasses)/sizeof(const char*)); i++)
        {
            writtenClassnames.insert(specialClasses[i]->getName(), true);
            writeClassName(context, *specialClasses[i], section.m_absoluteDataStart);
        }
        for (int i = 0; i < m_pendingWrites.getSize(); ++i)
        {
            if (writtenClassnames.hasKey(m_pendingWrites[i].m_klass->getName()))
            {
                continue;
            }
            writtenClassnames.insert(m_pendingWrites[i].m_klass->getName(), true);
            writeClassName(context, *m_pendingWrites[i].m_klass, section.m_absoluteDataStart);
        }
        padUp(context.m_stream, 0x10, (char)0xff);
        int fpos = context.m_stream->tell() - section.m_absoluteDataStart;
        section.m_localFixupsOffset = fpos;
        section.m_globalFixupsOffset = fpos;
        section.m_virtualFixupsOffset = fpos;
        section.m_exportsOffset = fpos;
        section.m_importsOffset = fpos;
        section.m_endOffset = fpos;
    }

    context.m_locations.setSize(m_pendingWrites.getSize());
    context.m_relocsBySect.setSize(context.m_sectionHeaders.getSize());

    const int classSectionIndex = sectionTagToIndex(hkPackfileWriter_SECTION_TAG_TYPES);
    for (int sectionIndex = INDEX_FIRST_NORMAL; sectionIndex < context.m_sectionHeaders.getSize(); ++sectionIndex)
    {
        hkPackfileSectionHeader& section = context.m_sectionHeaders[sectionIndex];
        section.m_absoluteDataStart = context.m_stream->tell();
        hkRelocationInfo fixups;

        if (context.m_options.m_writeMetaInfo || sectionIndex != classSectionIndex)
        {
            for (int i = 0; i < m_pendingWrites.getSize(); ++i)
            {
                const hkBinaryPackfileWriter::PendingWrite& w = m_pendingWrites[i];
                // Q14: second alias for raw-write branch balances register use count (rsi/r14)
                const hkBinaryPackfileWriter::PendingWrite& we = m_pendingWrites[i];
                if (w.m_sectionIndex == sectionIndex)
                {
                    const void* dataStart = w.m_pointer;
                    // Q14: index directly for klass to match use-count balancing
                    const hkClass* klass = m_pendingWrites[i].m_klass;
                    context.m_locations[i].m_sectionIndex = sectionIndex;
                    context.m_locations[i].m_offset = context.m_stream->tell() - section.m_absoluteDataStart;
                    if (klass)
                    {
                        context.m_writer.writeObject(context.m_stream, dataStart, *klass, fixups);
                    }
                    else
                    {
                        context.m_stream->write(we.m_pointer, we.m_dataSize);
                    }
                }
            }
        }
        else
        {
            for (int i = 0; i < m_pendingWrites.getSize(); ++i)
            {
                const hkBinaryPackfileWriter::PendingWrite& w = m_pendingWrites[i];
                if (w.m_sectionIndex == classSectionIndex)
                {
                    context.m_locations[i].m_sectionIndex = -1;
                    context.m_locations[i].m_offset = -1;
                }
            }
        }

        for (int i = 0; i < fixups.m_local.getSize(); ++i)
        {
            fixups.m_local[i].m_fromOffset -= section.m_absoluteDataStart;
            fixups.m_local[i].m_toOffset -= section.m_absoluteDataStart;
        }
        for (int i = fixups.m_global.getSize() - 1; i >= 0; --i)
        {
            if (const char* id = m_imports.getWithDefault(fixups.m_global[i].m_toAddress, 0))
            {
                const hkRelocationInfo::Global& fix = fixups.m_global[i];
                hkRelocationInfo::Import& imp = fixups.m_imports.expandOne();
                imp.m_fromOffset = fix.m_fromOffset - section.m_absoluteDataStart;
                imp.m_identifier = id;
                fixups.m_global.removeAt(i);
            }
        }

        // src: Havok 2013.2 hkBinaryPackfileWriter.cpp:312 (literal if(0) block kept for AST symbol parity)
        if (0)
        {
            int srci = 0;
            int dsti = 0;
            for (; srci < fixups.m_global.getSize(); ++srci)
            {
                void* dstPtr = fixups.m_global[srci].m_toAddress;
                int idx = 0;
                if (m_knownObjects.get(dstPtr, &idx) == HK_SUCCESS)
                {
                    if (idx != -1)
                    {
                        if (sectionIndex == m_pendingWrites[idx].m_sectionIndex)
                        {
                            hkUlong srcOff = fixups.m_global[srci].m_fromOffset - section.m_absoluteDataStart;
                            int dstOff = context.m_locations[idx].m_offset;
                            fixups.addLocal(int(srcOff), int(dstOff));
                        }
                        else
                        {
                            fixups.m_global[dsti] = fixups.m_global[srci];
                            ++dsti;
                        }
                    }
                }
            }
            fixups.m_global.setSize(dsti);
        }

        hkOArchive oa(context.m_stream, context.m_endianSwapRequired);

        section.m_localFixupsOffset = context.m_stream->tell() - section.m_absoluteDataStart;
        oa.writeArrayGeneric(fixups.m_local.begin(), 4, 2 * fixups.m_local.getSize());
        padUp(context.m_stream, 0x10, (char)0xff);

        section.m_globalFixupsOffset = context.m_stream->tell() - section.m_absoluteDataStart;
        context.m_stream->seek(fixups.m_global.getSize() * 12, hkStreamWriter::STREAM_CUR);
        hkArray_hkRelocationInfo_Global_hkContainerHeapAllocator_swap(&context.m_relocsBySect[sectionIndex].m_global, fixups.m_global);
        padUp(context.m_stream, 0x10, (char)0xff);

        section.m_virtualFixupsOffset = context.m_stream->tell() - section.m_absoluteDataStart;
        context.m_stream->seek(fixups.m_finish.getSize() * 12, hkStreamWriter::STREAM_CUR);
        hkArray_hkRelocationInfo_Finish_hkContainerHeapAllocator_swap(&context.m_relocsBySect[sectionIndex].m_finish, fixups.m_finish);
        padUp(context.m_stream, 0x10, (char)0xff);

        section.m_exportsOffset = context.m_stream->tell() - section.m_absoluteDataStart;
        hkPointerMap<const void*, const char*>::Iterator it = m_exports.getIterator();
        // Q14: bool instead of hkBool matches r15b register allocation
        bool someExports = false;
        for (; m_exports.isValid(it); it = m_exports.getNext(it))
        {
            const void* data = m_exports.getKey(it);
            int i = m_knownObjects.getWithDefault(data, -1);
            if (i >= 0 && m_pendingWrites[i].m_sectionIndex == sectionIndex)
            {
                someExports = true;
                const char* name = m_exports.getValue(it);
                hkOArchive_write32(&oa, context.m_locations[i].m_offset);
                oa.writeRaw(name, hkString::strLen(name) + 1);
                padUp(context.m_stream, 4, (char)0xff);
            }
        }
        if (someExports)
        {
            hkOArchive_write32(&oa, (unsigned int)-1);
            padUp(context.m_stream, 0x10, (char)0xff);
        }

        section.m_importsOffset = context.m_stream->tell() - section.m_absoluteDataStart;
        for (int i = 0; i < fixups.m_imports.getSize(); ++i)
        {
            const hkRelocationInfo::Import& imp = fixups.m_imports[i];
            hkOArchive_write32(&oa, imp.m_fromOffset);
            oa.writeRaw(imp.m_identifier, hkString::strLen(imp.m_identifier) + 1);
            padUp(context.m_stream, 4, (char)0xff);
        }
        if (fixups.m_imports.getSize())
        {
            hkOArchive_write32(&oa, (unsigned int)-1);
            hkArray_hkRelocationInfo_Import_hkContainerHeapAllocator_swap(&context.m_relocsBySect[sectionIndex].m_imports, fixups.m_imports);
            padUp(context.m_stream, 0x10, (char)0xff);
        }

        section.m_endOffset = context.m_stream->tell() - section.m_absoluteDataStart;
    }
}

}   // namespace ns_hkBinaryPackfileWriter_writeAllObjects
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("INDEX_CLASSNAMES")
#pragma pop_macro("INDEX_FIRST_NORMAL")

// @f4 0x1417e1560  Havok/common/serialize/packfile/binary/hkBinaryPackfileWriter.cpp:95
namespace ns_hkBinaryPackfileWriter_SaveContext_ctor {
// Havok 2014.1 hkStructureLayout.h
class hkStructureLayout
{
public:
	struct LayoutRules
	{
		hkUint8 m_bytesInPointer;
		hkUint8 m_littleEndian;
		hkUint8 m_reusePaddingOptimization;
		hkUint8 m_emptyBaseClassOptimization;
	};

	const LayoutRules& getRules() const { return m_rules; }

protected:
	LayoutRules m_rules;
};

// hkStructureLayout::HostLayoutRules
extern "C" const hkStructureLayout::LayoutRules hkStructureLayout_HostLayoutRules;

// Havok 2014.1 hkObjectCopier.h
class hkObjectCopier : public hkReferencedObject
{
public:
	enum ObjectCopierFlagBits
	{
		FLAG_NONE = 0x0,
		FLAG_APPLY_DEFAULT_IF_SERIALIZE_IGNORED = 0x1,
		FLAG_RESPECT_SERIALIZE_IGNORED = 0x2
	};
	typedef hkFlags<ObjectCopierFlagBits, hkUint32> ObjectCopierFlags;
};


// Havok 2014.1 hkPlatformObjectWriter.h
class hkPlatformObjectWriter : public hkObjectWriter
{
public:
	class Cache;

	hkPlatformObjectWriter(const hkStructureLayout& layout, Cache* cache = nullptr, hkObjectCopier::ObjectCopierFlags flags = hkObjectCopier::FLAG_RESPECT_SERIALIZE_IGNORED);

protected:
	hkObjectCopier* m_copier;
	Cache* m_cache;
};

// Havok 2014.1 hkCachedHashMap.h
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
	hkCachedHashMap(Operations ops = Operations());

protected:
	struct Elem
	{
		hkUlong hash;
		hkUlong key;
		hkUlong value;
	};

	Elem* m_elem;
	int m_numElems;
	int m_hashMod;
	Operations m_ops;
};

// Havok 2014.1 hkPackfileWriter.h
class hkPackfileWriter : public hkReferencedObject
{
public:
	struct Options
	{
		hkUint32 m_userTag;
		hkStructureLayout m_layout;
		hkBool m_writeMetaInfo;
		hkBool m_writeSerializedFalse;
		const char* m_contentsVersion;
		hkArray<hkUint16> m_truePredicates;
	};
};

// Havok 2014.1 hkBinaryPackfileWriter.h
class hkBinaryPackfileWriter : public hkPackfileWriter
{
private:
	struct SaveContext;
};

// hkBinaryPackfileWriter.cpp (layout reasoned from the constructor)
struct hkBinaryPackfileWriter::SaveContext
{
	SaveContext(const Options& opts);

	const Options& options;
	hkArray<int> sectionStarts;
	hkArray<int> sectionEnds;
	hkStreamWriter* stream;
	hkPlatformObjectWriter writer;
	hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> classNameToOffset;
	hkArray<int> deferredWrites;
	hkBool byteSwap;
};

// src: PC_PDB_2019 0x1417e1560
hkBinaryPackfileWriter::SaveContext::SaveContext(const Options& opts)
	: options(opts),
	  writer(opts.m_layout, nullptr, hkObjectCopier::FLAG_RESPECT_SERIALIZE_IGNORED),
	  byteSwap(hkStructureLayout_HostLayoutRules.m_littleEndian != opts.m_layout.getRules().m_littleEndian)
{
}
}   // namespace ns_hkBinaryPackfileWriter_SaveContext_ctor

// @f4 0x1417e1f50  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkPackfileSectionHeader_setSize {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x1417e1f50
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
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


// An unnamed memset wrapper (count passed as 32 bits).
void hkString_memSet(void* dst, int value, int count);

class hkPackfileSectionHeader
{
public:
    hkPackfileSectionHeader()
    {
        hkString_memSet(m_sectionTag, 0, 8);
    }

    char m_sectionTag[19];
    char m_nullByte;
    int  m_absoluteDataStart;
    int  m_localFixupsOffset;
    int  m_globalFixupsOffset;
    int  m_virtualFixupsOffset;
    int  m_exportsOffset;
    int  m_importsOffset;
    int  m_endOffset;
    int  m_pad[4];
};

template void hkArrayBase<hkPackfileSectionHeader>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkPackfileSectionHeader_setSize
