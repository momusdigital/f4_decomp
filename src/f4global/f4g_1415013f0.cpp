// src: PDB layouts (PC_PDB_2019 1.10.155) and line map; Havok 2014.1.0 SDK headers cited at each addition
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkSerializeUtil::saveTagfile (0x1415013f0, 689 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?saveTagfile@hkSerializeUtil@@YA?AUhkResult@@PEBXAEBVhkClass@@PEAVhkStreamWriter@@PEAVAddObjectListener@hkPackfileWriter@@USaveOptions@1@@Z
// signature:  struct hkResult __cdecl hkSerializeUtil::saveTagfile(void const *,class hkClass const &,class hkStreamWriter *,class hkPackfileWriter::AddObjectListener *,struct hkSerializeUtil::SaveOptions)
// params:     void const * object, hkClass const & klass, hkStreamWriter * writer, hkPackfileWriter::AddObjectListener * userListener, hkSerializeUtil::SaveOptions options
// locals:     forwardingListener, world, tagfileOptions, top  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1417d8860 hkDataWorldNative::hkDataWorldNative
// callee:     0x1417d9070 hkDataWorldNative::setContents
// callee:     0x1414d7200 hkArrayUtil::_reserveMore
// callee:     0x1417d8c20 hkDataWorldNative::getContents
// callee:     0x1417d8a60 hkDataWorldNative::~hkDataWorldNative
//   note:     hkArrayUtil::_reserveMore is a member of the shared hkArrayUtil: public: static void __cdecl hkArrayUtil::_reserveMore(class hkMemoryAllocator &,void *,int)
// vcalls:     through vtable slots +0x10 (slot 2), +0x20 (slot 4), +0x28 (slot 5)
//   vtable:   hkDataWorld: slot 4 (+0x20) holds _purecall, not a hkDataWorld member (folded code or pure virtual)
//   vtable:   hkDataWorldNative: base hkDataWorld: slot 4 (+0x20) holds _purecall, not a hkDataWorld member (folded code or pure virtual)
//   vtable:   hkPackfileWriter: slot 8 (+0x40) holds _purecall, not a hkPackfileWriter member (folded code or pure virtual)
//   vtable:   hkPackfileWriter::AddObjectListener: slot 4 (+0x20) holds _purecall, not a hkPackfileWriter::AddObjectListener member (folded code or pure virtual)
//   vtable:   hkTypeManager: virtuals declared in vftable order (1 entries)
// lines:      29 statement groups from the dev PDB line table (1.10.155 rva 0x15013e0, relocations only)
//   +0x00..+0x25 hkserializeutil.cpp:647  9 ins
//   +0x26..+0x2b hkserializeutil.cpp:648  1 ins
//   +0x2c..+0x2e hkserializeutil.cpp:647  1 ins
//   +0x2f..+0x3a hkserializeutil.cpp:648  4 ins
//   +0x3b..+0x3d hkserializeutil.cpp:647  1 ins
//   +0x3e..+0x42 hkserializeutil.cpp:648  1 ins  calls ??0hkDataWorldNative@@QEAA@VhkBool@@@Z
//   +0x43..+0x51 hkserializeutil.cpp:649  4 ins  calls ?setContents@hkDataWorldNative@@QEAAXPEAXAEBVhkClass@@@Z
//   +0x52..+0x79 hkserializeutil.cpp:652  7 ins  calls qword ptr [rax + 0x28]
//   +0x7a..+0x7f hkserializeutil.cpp:659  1 ins
//   +0x80..+0x91 hkserializeutil.cpp:652  4 ins
//   +0x92..+0x9a hkserializeutil.cpp:654  2 ins
//   +0x9b..+0xa0 hkserializeutil.cpp:659  1 ins
//   +0xa1..+0xad hkserializeutil.cpp:656  3 ins
//   +0xae..+0xb0 hkserializeutil.cpp:659  1 ins
//   +0xb1..+0xb5 hkserializeutil.cpp:666  1 ins
//   +0xb6..+0xbf hkserializeutil.cpp:667  2 ins
//   +0xc0..+0xc5 hkserializeutil.cpp:664  1 ins
//   +0xc6..+0xc9 hkserializeutil.cpp:659  1 ins
//   +0xca..+0xdb hkserializeutil.cpp:656  3 ins
//   +0xdc..+0xe4 hkserializeutil.cpp:666  2 ins
//   +0xe5..+0xff hkserializeutil.cpp:667  5 ins
//   +0x100..+0x111 hkserializeutil.cpp:669  5 ins  calls qword ptr [rbx + 0x10]
//   +0x112..+0x150 hkserializeutil.cpp:671  15 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0x151..+0x167 hkserializeutil.cpp:667  5 ins
//   +0x168..+0x16a hkserializeutil.cpp:675  1 ins
//   +0x16b..+0x1c6 hkserializeutil.cpp:677  19 ins  calls ?getContents@hkDataWorldNative@@UEBA?AVhkDataObject@@XZ, qword ptr [rip -> DAT_142dbcb48]
//   +0x1c7..+0x276 hkserializeutil.cpp:681  39 ins  calls ?getContents@hkDataWorldNative@@UEBA?AVhkDataObject@@XZ, qword ptr [rip -> DAT_142dbcae8], qword ptr [rax], qword ptr [rax + 0x20], ??1hkDataWorldNative@@UEAA@XZ
//   +0x277..+0x293 hkserializeutil.cpp:685  9 ins
//   +0x294..+0x2b0 hkserializeutil.cpp:684  6 ins  calls ??1hkDataWorldNative@@UEAA@XZ
//   statement order: 647 648 647 648 647 648 649 652 659 652 654 659 656 659 666 667 664 659 656 666 667 669 671 667 675 677 681 685 684
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkSerializeUtil.obj  (module hkSerializeUtil.obj, compiler 17.0.61219.0, build_diff relocations only, tier high)
// source:     Havok/Common/Serialize/Util/hkSerializeUtil.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/Serialize/hkSerialize.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// types:      33 defined here, 6 forward-declared, 4 enums; UNRESOLVED: hkTypeManager::Type::<unnamed-type-m_extra> (anonymous or compiler-generated type)
// notes:      written generically to break a definition cycle: hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>, hkSerializeMultiMap<void const *,int,hkPointerMap<void const *,int,hkContainerHeapAllocator> >, hkStorageStringMap<hkTypeManager::Type *,hkContainerHeapAllocator>, hkStringMap<hkClass const *,hkContainerHeapAllocator>
// enums:      hkClass::FlagValues, hkClassEnum::FlagValues, hkSerializeUtil::SaveOptionBits, hkTypeManager::SubType (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkMultiMap.h"

template<class T0, class T1> class hkStringMap;
template<class T0, class T1> class hkCachedHashMap;
template<class T0, class T1, class T2> class hkSerializeMultiMap;
template<class T0, class T1> class hkStorageStringMap;
class hkClass;
class hkClassEnum;
class hkClassNameRegistry;
class hkCustomAttributes;
class hkDataClassImpl;
class hkDataClassNative;
class hkDataObject;
class hkDataRefCounted;
class hkDataWorld;
class hkDataWorldNative;
class hkFreeList;
class hkPackfileWriter;
namespace hkSerializeUtil {
    struct SaveOptions;
}
struct hkStringMapOperations;
class hkStructureLayout;
class hkTypeInfo;
class hkTypeInfoRegistry;
class hkTypeManager;
class hkVtableClassRegistry;
namespace hkSerializeUtil {
    enum SaveOptionBits {};   // enumerators are not in the PDB facts
}
// Havok/common/base/reflection/hkclass.h:32  (size 0x50)
class hkClass
{
public:
    enum FlagValues {};   // enumerators are not in the PDB facts
    const char* m_name;   // 0x0
    const hkClass* m_parent;   // 0x8
    int m_objectSize;   // 0x10
    int m_numImplementedInterfaces;   // 0x14
    const hkClassEnum* m_declaredEnums;   // 0x18
    int m_numDeclaredEnums;   // 0x20
    const hkClassMember* m_declaredMembers;   // 0x28
    int m_numDeclaredMembers;   // 0x30
    const void* m_defaults;   // 0x38
    const hkCustomAttributes* m_attributes;   // 0x40
    hkFlags<hkClass::FlagValues,unsigned int> m_flags;   // 0x48
    int m_describedVersion;   // 0x4c
};
// Havok/common/base/reflection/hkclassenum.h:21  (size 0x28)
class hkClassEnum
{
public:
    class Item;
    enum FlagValues {};   // enumerators are not in the PDB facts
    const char* m_name;   // 0x0
    const hkClassEnum::Item* m_items;   // 0x8
    int m_numItems;   // 0x10
    hkCustomAttributes* m_attributes;   // 0x18
    hkFlags<hkClassEnum::FlagValues,unsigned int> m_flags;   // 0x20
};
// Havok/common/base/reflection/hkcustomattributes.h:17  (size 0x10)
class hkCustomAttributes
{
public:
    struct Attribute;
    const hkCustomAttributes::Attribute* m_attributes;   // 0x0
    int m_numAttributes;   // 0x8
};
// generic: one definition for 1 instance(s) here (hkSerializeMultiMap<void const *,int,hkPointerMap<void const *,int,hkContainerHeapAllocator> >)
// Havok/common/serialize/util/hkserializemultimap.h:18  (size 0x28)
template<class T0, class T1, class T2> class hkSerializeMultiMap
{
public:
    struct Value { T1 value; int next; };   // hkSerializeMultiMap.h:29-37 (2014 SDK)
    hkArray<Value,hkContainerHeapAllocator> m_valueChain;   // 0x0
    T2 m_indexMap;   // 0x10
    T1 m_freeChainStart;   // 0x20
};
// generic: one definition for 1 instance(s) here (hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>)
// Havok/common/base/container/stringmap/hkcachedhashmap.h:14  (size 0x18)
template<class T0, class T1> class hkCachedHashMap
{
public:
    struct Elem;
    typename hkCachedHashMap::Elem* m_elem;   // 0x0
    int m_numElems;   // 0x8
    int m_hashMod;   // 0xc
    T0 m_ops;   // 0x10
};
// Havok/common/base/container/stringmap/hkstringmap.h:14  (size 0x1)
struct hkStringMapOperations
{
};
// generic: one definition for 6 instance(s) here (hkStringMap<hkClass const *,hkContainerHeapAllocator>; hkStringMap<int,hkContainerHeapAllocator>; hkStringMap<unsigned int,hkContainerHeapAllocator>; hkStringMap<hkTypeInfo const *,hkContainerHeapAllocator>; hkStringMap<hkDataClassNative *,hkContainerHeapAllocator>; hkStringMap<hkTypeManager::Type *)
// Havok/common/base/container/stringmap/hkstringmap.h:36  (size 0x18)
template<class T0, class T1> class hkStringMap
{
public:
    hkCachedHashMap<hkStringMapOperations,T1> m_map;   // 0x0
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
// Havok/common/serialize/packfile/hkpackfilewriter.h:29  (size 0x138)
class hkPackfileWriter : public hkReferencedObject
{
public:
    class AddObjectListener;
    struct Options;
    struct PendingWrite;
    // Havok/common/serialize/packfile/hkpackfilewriter.h:34  (size 0x10)
    class AddObjectListener : public hkReferencedObject
    {
    public:
        // virtual list not emitted: slot 4 (+0x20) holds _purecall, not a hkPackfileWriter::AddObjectListener member (folded code or pure virtual)
    };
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
namespace hkSerializeUtil {
    // Havok/common/serialize/util/hkserializeutil.h:91  (size 0x4)
    struct SaveOptions : public hkFlags<hkSerializeUtil::SaveOptionBits,int>
    {
    };
}
// havok/source/common/serialize/data/hkdataobject.h:432  (size 0x10)
class hkDataWorld : public hkReferencedObject
{
public:
    // virtual list not emitted: slot 4 (+0x20) holds _purecall, not a hkDataWorld member (folded code or pure virtual)
};
// havok/source/common/base/memory/allocator/freelist/hkfreelist.h:27  (size 0x70)
class hkFreeList
{
public:
    struct Block;
    struct Element;
    // havok/source/common/base/memory/allocator/freelist/hkfreelist.h:44  (size 0x8)
    struct Element
    {
        hkFreeList::Element* m_next;   // 0x0
    };
    // havok/source/common/base/memory/allocator/freelist/hkfreelist.h:52  (size 0x20)
    struct Block
    {
        hkFreeList::Block* m_next;   // 0x0
        unsigned char* m_elementsAlloc;   // 0x8
        unsigned char* m_elements;   // 0x10
        unsigned __int64 m_numElements;   // 0x18
    };
    hkFreeList::Element* m_free;   // 0x0
    unsigned __int64 m_elementSize;   // 0x8
    hkFreeList::Block* m_lastIncrementalBlock;   // 0x10
    hkFreeList::Block* m_activeBlocks;   // 0x18
    hkFreeList::Block* m_freeBlocks;   // 0x20
    unsigned __int64 m_blockSize;   // 0x28
    unsigned __int64 m_align;   // 0x30
    unsigned __int64 m_numBlockElements;   // 0x38
    unsigned char* m_top;   // 0x40
    unsigned char* m_blockEnd;   // 0x48
    hkMemoryAllocator* m_elementAllocator;   // 0x50
    hkMemoryAllocator* m_blockAllocator;   // 0x58
    unsigned __int64 m_totalNumElements;   // 0x60
    unsigned __int64 m_numFreeElements;   // 0x68
};
// generic: one definition for 1 instance(s) here (hkStorageStringMap<hkTypeManager::Type *,hkContainerHeapAllocator>)
// havok/source/common/base/container/stringmap/hkstoragestringmap.h:16  (size 0x18)
template<class T0, class T1> class hkStorageStringMap : public hkStringMap<T0,T1>
{
public:
};
// havok/source/common/serialize/typemanager/hktypemanager.h:99  (size 0x100)
class hkTypeManager : public hkReferencedObject
{
public:
    struct Type;
    enum SubType {};   // enumerators are not in the PDB facts
    // havok/source/common/serialize/typemanager/hktypemanager.h:125  (size 0x18)
    struct Type
    {
        hkTypeManager::SubType m_subType;   // 0x0
        hkTypeManager::Type* m_parent;   // 0x8
        __declspec(align(8)) unsigned char m_extra[0x8];   // 0x10: unnamed type in the PDB (no record); its bytes up to the next field
    };
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkTypeManager();   // slot 0 (+0x0)
    hkTypeManager::Type* m_homogenousClass;   // 0x10
    hkTypeManager::Type* m_builtInTypes[10];   // 0x18
    hkStorageStringMap<hkTypeManager::Type *,hkContainerHeapAllocator> m_classMap;   // 0x68
    hkPointerMultiMap<unsigned int,hkTypeManager::Type *> m_typeMultiMap;   // 0x80
    hkFreeList m_typeFreeList;   // 0x90
};
// Havok/common/serialize/data/native/hkdataobjectnative.h:28  (size 0x168)
class hkDataWorldNative : public hkDataWorld
{
public:
    // virtual list not emitted: base hkDataWorld: slot 4 (+0x20) holds _purecall, not a hkDataWorld member (folded code or pure virtual)
    hkDataWorldNative(hkBool accessSerializeIgnored);   // callee 0x1417d8860
    void setContents(void * object, hkClass const & klass);   // callee 0x1417d9070
    virtual hkDataObject getContents() const;   // callee, virtual [?getContents@hkDataWorldNative@@UEBA?AVhkDataObject@@XZ]
    // callee, virtual, slot order unknown: virtual ~hkDataWorldNative()   [??1hkDataWorldNative@@UEAA@XZ]
    hkRefPtr<hkClassNameRegistry const > m_reg;   // 0x10
    hkRefPtr<hkVtableClassRegistry const > m_vtable;   // 0x18
    hkRefPtr<hkTypeInfoRegistry const > m_infoReg;   // 0x20
    hkStringMap<hkDataClassNative *,hkContainerHeapAllocator> m_classes;   // 0x28
    hkVariant m_contents;   // 0x40
    hkBool m_accessSerializeIgnored;   // 0x50
    hkTypeManager m_typeManager;   // 0x58
    hkArray<unsigned char,hkContainerHeapAllocator> m_buffer;   // 0x158
};
// Havok/common/base/reflection/registry/hkclassnameregistry.h:14  (size 0x10)
class hkClassNameRegistry : public hkReferencedObject
{
public:
};
// Havok/common/base/reflection/registry/hkvtableclassregistry.h:20  (size 0x20)
class hkVtableClassRegistry : public hkReferencedObject, public hkSingleton<hkVtableClassRegistry>
{
public:
    hkPointerMap<void const *,hkClass const *,hkContainerHeapAllocator> m_map;   // 0x10
};
// Havok/common/base/reflection/registry/hktypeinforegistry.h:19  (size 0x30)
class hkTypeInfoRegistry : public hkReferencedObject, public hkSingleton<hkTypeInfoRegistry>
{
public:
    hkStringMap<hkTypeInfo const *,hkContainerHeapAllocator> m_map;   // 0x10
    int m_finishFlag;   // 0x28
    int m_informMemoryTracker;   // 0x2c
};
// havok/source/common/serialize/data/hkdataobjectimpl.h:51  (size 0x10)
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();   // the vptr at 0 (declared only)
    unsigned int m_memSizeAndExternalCount;   // 0x8
    int m_count;   // 0xc
};
// havok/source/common/serialize/data/hkdataobjectimpl.h:169  (size 0x10)
class hkDataClassImpl : public hkDataRefCounted
{
public:
};
// Havok/common/serialize/data/native/hkdataobjectnative.cpp:32  (size 0x20)
class hkDataClassNative : public hkDataClassImpl
{
public:
    const hkClass* m_class;   // 0x10
    hkDataWorldNative* m_world;   // 0x18
};
namespace hkSerializeUtil {
    hkResult saveTagfile(void const * object, hkClass const & klass, hkStreamWriter * writer, hkPackfileWriter::AddObjectListener * userListener, hkSerializeUtil::SaveOptions options);   // the target
}

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkClass hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 80 ? 1 : -1];
typedef char hkl_off0_m_name[offsetof(hkl_t0, m_name) == 0 ? 1 : -1];
typedef char hkl_off0_m_parent[offsetof(hkl_t0, m_parent) == 8 ? 1 : -1];
typedef char hkl_off0_m_objectSize[offsetof(hkl_t0, m_objectSize) == 16 ? 1 : -1];
typedef char hkl_off0_m_numImplementedInterfaces[offsetof(hkl_t0, m_numImplementedInterfaces) == 20 ? 1 : -1];
typedef char hkl_off0_m_declaredEnums[offsetof(hkl_t0, m_declaredEnums) == 24 ? 1 : -1];
typedef char hkl_off0_m_numDeclaredEnums[offsetof(hkl_t0, m_numDeclaredEnums) == 32 ? 1 : -1];
typedef char hkl_off0_m_declaredMembers[offsetof(hkl_t0, m_declaredMembers) == 40 ? 1 : -1];
typedef char hkl_off0_m_numDeclaredMembers[offsetof(hkl_t0, m_numDeclaredMembers) == 48 ? 1 : -1];
typedef char hkl_off0_m_defaults[offsetof(hkl_t0, m_defaults) == 56 ? 1 : -1];
typedef char hkl_off0_m_attributes[offsetof(hkl_t0, m_attributes) == 64 ? 1 : -1];
typedef char hkl_off0_m_flags[offsetof(hkl_t0, m_flags) == 72 ? 1 : -1];
typedef char hkl_off0_m_describedVersion[offsetof(hkl_t0, m_describedVersion) == 76 ? 1 : -1];
typedef hkClassEnum hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 40 ? 1 : -1];
typedef char hkl_off1_m_name[offsetof(hkl_t1, m_name) == 0 ? 1 : -1];
typedef char hkl_off1_m_items[offsetof(hkl_t1, m_items) == 8 ? 1 : -1];
typedef char hkl_off1_m_numItems[offsetof(hkl_t1, m_numItems) == 16 ? 1 : -1];
typedef char hkl_off1_m_attributes[offsetof(hkl_t1, m_attributes) == 24 ? 1 : -1];
typedef char hkl_off1_m_flags[offsetof(hkl_t1, m_flags) == 32 ? 1 : -1];
typedef hkCustomAttributes hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 16 ? 1 : -1];
typedef char hkl_off2_m_attributes[offsetof(hkl_t2, m_attributes) == 0 ? 1 : -1];
typedef char hkl_off2_m_numAttributes[offsetof(hkl_t2, m_numAttributes) == 8 ? 1 : -1];
typedef hkPackfileWriter::AddObjectListener hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 16 ? 1 : -1];
typedef hkPackfileWriter hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 312 ? 1 : -1];
typedef char hkl_off4_m_pendingWrites[offsetof(hkl_t4, m_pendingWrites) == 16 ? 1 : -1];
typedef char hkl_off4_m_knownObjects[offsetof(hkl_t4, m_knownObjects) == 32 ? 1 : -1];
typedef char hkl_off4_m_imports[offsetof(hkl_t4, m_imports) == 48 ? 1 : -1];
typedef char hkl_off4_m_exports[offsetof(hkl_t4, m_exports) == 64 ? 1 : -1];
typedef char hkl_off4_m_knownClasses[offsetof(hkl_t4, m_knownClasses) == 80 ? 1 : -1];
typedef char hkl_off4_m_replacements[offsetof(hkl_t4, m_replacements) == 104 ? 1 : -1];
typedef char hkl_off4_m_knownSections[offsetof(hkl_t4, m_knownSections) == 120 ? 1 : -1];
typedef char hkl_off4_m_sectionTagToIndex[offsetof(hkl_t4, m_sectionTagToIndex) == 136 ? 1 : -1];
typedef char hkl_off4_m_objectsWithUnregisteredClass[offsetof(hkl_t4, m_objectsWithUnregisteredClass) == 160 ? 1 : -1];
typedef char hkl_off4_m_contentsPtrPWIndex[offsetof(hkl_t4, m_contentsPtrPWIndex) == 176 ? 1 : -1];
typedef char hkl_off4_m_contentsClassPWIndex[offsetof(hkl_t4, m_contentsClassPWIndex) == 180 ? 1 : -1];
typedef char hkl_off4_m_numDataInstances[offsetof(hkl_t4, m_numDataInstances) == 184 ? 1 : -1];
typedef char hkl_off4_m_numClassInstances[offsetof(hkl_t4, m_numClassInstances) == 188 ? 1 : -1];
typedef char hkl_off4_m_sectionOverrideByPointer[offsetof(hkl_t4, m_sectionOverrideByPointer) == 192 ? 1 : -1];
typedef char hkl_off4_m_sectionOverrideByType[offsetof(hkl_t4, m_sectionOverrideByType) == 208 ? 1 : -1];
typedef char hkl_off4_m_pwIndexesFromReferencedPointer[offsetof(hkl_t4, m_pwIndexesFromReferencedPointer) == 232 ? 1 : -1];
typedef char hkl_off4_m_startOptions[offsetof(hkl_t4, m_startOptions) == 272 ? 1 : -1];
typedef hkPackfileWriter::PendingWrite hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 40 ? 1 : -1];
typedef char hkl_off5_m_pointer[offsetof(hkl_t5, m_pointer) == 0 ? 1 : -1];
typedef char hkl_off5_m_klass[offsetof(hkl_t5, m_klass) == 8 ? 1 : -1];
typedef char hkl_off5_m_origPointer[offsetof(hkl_t5, m_origPointer) == 16 ? 1 : -1];
typedef char hkl_off5_m_origClass[offsetof(hkl_t5, m_origClass) == 24 ? 1 : -1];
typedef char hkl_off5_m_sectionIndex[offsetof(hkl_t5, m_sectionIndex) == 32 ? 1 : -1];
typedef char hkl_off5_m_dataSize[offsetof(hkl_t5, m_dataSize) == 36 ? 1 : -1];
typedef hkStringMap<hkClass const *,hkContainerHeapAllocator> hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 24 ? 1 : -1];
typedef char hkl_off6_m_map[offsetof(hkl_t6, m_map) == 0 ? 1 : -1];
typedef hkStringMapOperations hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 1 ? 1 : -1];
typedef hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator> hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 24 ? 1 : -1];
typedef char hkl_off8_m_elem[offsetof(hkl_t8, m_elem) == 0 ? 1 : -1];
typedef char hkl_off8_m_numElems[offsetof(hkl_t8, m_numElems) == 8 ? 1 : -1];
typedef char hkl_off8_m_hashMod[offsetof(hkl_t8, m_hashMod) == 12 ? 1 : -1];
typedef char hkl_off8_m_ops[offsetof(hkl_t8, m_ops) == 16 ? 1 : -1];
typedef hkStringMap<int,hkContainerHeapAllocator> hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 24 ? 1 : -1];
typedef char hkl_off9_m_map[offsetof(hkl_t9, m_map) == 0 ? 1 : -1];
typedef hkStringMap<unsigned int,hkContainerHeapAllocator> hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 24 ? 1 : -1];
typedef char hkl_off10_m_map[offsetof(hkl_t10, m_map) == 0 ? 1 : -1];
typedef hkSerializeMultiMap<void const *,int,hkPointerMap<void const *,int,hkContainerHeapAllocator> > hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 40 ? 1 : -1];
typedef char hkl_off11_m_valueChain[offsetof(hkl_t11, m_valueChain) == 0 ? 1 : -1];
typedef char hkl_off11_m_indexMap[offsetof(hkl_t11, m_indexMap) == 16 ? 1 : -1];
typedef char hkl_off11_m_freeChainStart[offsetof(hkl_t11, m_freeChainStart) == 32 ? 1 : -1];
typedef hkPackfileWriter::Options hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 40 ? 1 : -1];
typedef char hkl_off12_m_userTag[offsetof(hkl_t12, m_userTag) == 0 ? 1 : -1];
typedef char hkl_off12_m_layout[offsetof(hkl_t12, m_layout) == 4 ? 1 : -1];
typedef char hkl_off12_m_writeMetaInfo[offsetof(hkl_t12, m_writeMetaInfo) == 8 ? 1 : -1];
typedef char hkl_off12_m_writeSerializedFalse[offsetof(hkl_t12, m_writeSerializedFalse) == 9 ? 1 : -1];
typedef char hkl_off12_m_contentsVersion[offsetof(hkl_t12, m_contentsVersion) == 16 ? 1 : -1];
typedef char hkl_off12_m_truePredicates[offsetof(hkl_t12, m_truePredicates) == 24 ? 1 : -1];
typedef hkStructureLayout hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 4 ? 1 : -1];
typedef char hkl_off13_m_rules[offsetof(hkl_t13, m_rules) == 0 ? 1 : -1];
typedef hkStructureLayout::LayoutRules hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 4 ? 1 : -1];
typedef char hkl_off14_m_bytesInPointer[offsetof(hkl_t14, m_bytesInPointer) == 0 ? 1 : -1];
typedef char hkl_off14_m_littleEndian[offsetof(hkl_t14, m_littleEndian) == 1 ? 1 : -1];
typedef char hkl_off14_m_reusePaddingOptimization[offsetof(hkl_t14, m_reusePaddingOptimization) == 2 ? 1 : -1];
typedef char hkl_off14_m_emptyBaseClassOptimization[offsetof(hkl_t14, m_emptyBaseClassOptimization) == 3 ? 1 : -1];
typedef hkSerializeUtil::SaveOptions hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 4 ? 1 : -1];
typedef hkDataWorldNative hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 360 ? 1 : -1];
typedef char hkl_off16_m_reg[offsetof(hkl_t16, m_reg) == 16 ? 1 : -1];
typedef char hkl_off16_m_vtable[offsetof(hkl_t16, m_vtable) == 24 ? 1 : -1];
typedef char hkl_off16_m_infoReg[offsetof(hkl_t16, m_infoReg) == 32 ? 1 : -1];
typedef char hkl_off16_m_classes[offsetof(hkl_t16, m_classes) == 40 ? 1 : -1];
typedef char hkl_off16_m_contents[offsetof(hkl_t16, m_contents) == 64 ? 1 : -1];
typedef char hkl_off16_m_accessSerializeIgnored[offsetof(hkl_t16, m_accessSerializeIgnored) == 80 ? 1 : -1];
typedef char hkl_off16_m_typeManager[offsetof(hkl_t16, m_typeManager) == 88 ? 1 : -1];
typedef char hkl_off16_m_buffer[offsetof(hkl_t16, m_buffer) == 344 ? 1 : -1];
typedef hkDataWorld hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 16 ? 1 : -1];
typedef hkClassNameRegistry hkl_t18;
typedef char hkl_size18[sizeof(hkl_t18) == 16 ? 1 : -1];
typedef hkVtableClassRegistry hkl_t19;
typedef char hkl_size19[sizeof(hkl_t19) == 32 ? 1 : -1];
typedef char hkl_off19_m_map[offsetof(hkl_t19, m_map) == 16 ? 1 : -1];
typedef hkTypeInfoRegistry hkl_t20;
typedef char hkl_size20[sizeof(hkl_t20) == 48 ? 1 : -1];
typedef char hkl_off20_m_map[offsetof(hkl_t20, m_map) == 16 ? 1 : -1];
typedef char hkl_off20_m_finishFlag[offsetof(hkl_t20, m_finishFlag) == 40 ? 1 : -1];
typedef char hkl_off20_m_informMemoryTracker[offsetof(hkl_t20, m_informMemoryTracker) == 44 ? 1 : -1];
typedef hkStringMap<hkTypeInfo const *,hkContainerHeapAllocator> hkl_t21;
typedef char hkl_size21[sizeof(hkl_t21) == 24 ? 1 : -1];
typedef char hkl_off21_m_map[offsetof(hkl_t21, m_map) == 0 ? 1 : -1];
typedef hkDataClassNative hkl_t22;
typedef char hkl_size22[sizeof(hkl_t22) == 32 ? 1 : -1];
typedef char hkl_off22_m_class[offsetof(hkl_t22, m_class) == 16 ? 1 : -1];
typedef char hkl_off22_m_world[offsetof(hkl_t22, m_world) == 24 ? 1 : -1];
typedef hkDataClassImpl hkl_t23;
typedef char hkl_size23[sizeof(hkl_t23) == 16 ? 1 : -1];
typedef hkDataRefCounted hkl_t24;
typedef char hkl_size24[sizeof(hkl_t24) == 16 ? 1 : -1];
typedef char hkl_off24_m_memSizeAndExternalCount[offsetof(hkl_t24, m_memSizeAndExternalCount) == 8 ? 1 : -1];
typedef char hkl_off24_m_count[offsetof(hkl_t24, m_count) == 12 ? 1 : -1];
typedef hkStringMap<hkDataClassNative *,hkContainerHeapAllocator> hkl_t25;
typedef char hkl_size25[sizeof(hkl_t25) == 24 ? 1 : -1];
typedef char hkl_off25_m_map[offsetof(hkl_t25, m_map) == 0 ? 1 : -1];
typedef hkTypeManager hkl_t26;
typedef char hkl_size26[sizeof(hkl_t26) == 256 ? 1 : -1];
typedef char hkl_off26_m_homogenousClass[offsetof(hkl_t26, m_homogenousClass) == 16 ? 1 : -1];
typedef char hkl_off26_m_builtInTypes[offsetof(hkl_t26, m_builtInTypes) == 24 ? 1 : -1];
typedef char hkl_off26_m_classMap[offsetof(hkl_t26, m_classMap) == 104 ? 1 : -1];
typedef char hkl_off26_m_typeMultiMap[offsetof(hkl_t26, m_typeMultiMap) == 128 ? 1 : -1];
typedef char hkl_off26_m_typeFreeList[offsetof(hkl_t26, m_typeFreeList) == 144 ? 1 : -1];
typedef hkTypeManager::Type hkl_t27;
typedef char hkl_size27[sizeof(hkl_t27) == 24 ? 1 : -1];
typedef char hkl_off27_m_subType[offsetof(hkl_t27, m_subType) == 0 ? 1 : -1];
typedef char hkl_off27_m_parent[offsetof(hkl_t27, m_parent) == 8 ? 1 : -1];
typedef char hkl_off27_m_extra[offsetof(hkl_t27, m_extra) == 16 ? 1 : -1];
typedef hkStorageStringMap<hkTypeManager::Type *,hkContainerHeapAllocator> hkl_t28;
typedef char hkl_size28[sizeof(hkl_t28) == 24 ? 1 : -1];
typedef hkStringMap<hkTypeManager::Type *,hkContainerHeapAllocator> hkl_t29;
typedef char hkl_size29[sizeof(hkl_t29) == 24 ? 1 : -1];
typedef char hkl_off29_m_map[offsetof(hkl_t29, m_map) == 0 ? 1 : -1];
typedef hkFreeList hkl_t30;
typedef char hkl_size30[sizeof(hkl_t30) == 112 ? 1 : -1];
typedef char hkl_off30_m_free[offsetof(hkl_t30, m_free) == 0 ? 1 : -1];
typedef char hkl_off30_m_elementSize[offsetof(hkl_t30, m_elementSize) == 8 ? 1 : -1];
typedef char hkl_off30_m_lastIncrementalBlock[offsetof(hkl_t30, m_lastIncrementalBlock) == 16 ? 1 : -1];
typedef char hkl_off30_m_activeBlocks[offsetof(hkl_t30, m_activeBlocks) == 24 ? 1 : -1];
typedef char hkl_off30_m_freeBlocks[offsetof(hkl_t30, m_freeBlocks) == 32 ? 1 : -1];
typedef char hkl_off30_m_blockSize[offsetof(hkl_t30, m_blockSize) == 40 ? 1 : -1];
typedef char hkl_off30_m_align[offsetof(hkl_t30, m_align) == 48 ? 1 : -1];
typedef char hkl_off30_m_numBlockElements[offsetof(hkl_t30, m_numBlockElements) == 56 ? 1 : -1];
typedef char hkl_off30_m_top[offsetof(hkl_t30, m_top) == 64 ? 1 : -1];
typedef char hkl_off30_m_blockEnd[offsetof(hkl_t30, m_blockEnd) == 72 ? 1 : -1];
typedef char hkl_off30_m_elementAllocator[offsetof(hkl_t30, m_elementAllocator) == 80 ? 1 : -1];
typedef char hkl_off30_m_blockAllocator[offsetof(hkl_t30, m_blockAllocator) == 88 ? 1 : -1];
typedef char hkl_off30_m_totalNumElements[offsetof(hkl_t30, m_totalNumElements) == 96 ? 1 : -1];
typedef char hkl_off30_m_numFreeElements[offsetof(hkl_t30, m_numFreeElements) == 104 ? 1 : -1];
typedef hkFreeList::Element hkl_t31;
typedef char hkl_size31[sizeof(hkl_t31) == 8 ? 1 : -1];
typedef char hkl_off31_m_next[offsetof(hkl_t31, m_next) == 0 ? 1 : -1];
typedef hkFreeList::Block hkl_t32;
typedef char hkl_size32[sizeof(hkl_t32) == 32 ? 1 : -1];
typedef char hkl_off32_m_next[offsetof(hkl_t32, m_next) == 0 ? 1 : -1];
typedef char hkl_off32_m_elementsAlloc[offsetof(hkl_t32, m_elementsAlloc) == 8 ? 1 : -1];
typedef char hkl_off32_m_elements[offsetof(hkl_t32, m_elements) == 16 ? 1 : -1];
typedef char hkl_off32_m_numElements[offsetof(hkl_t32, m_numElements) == 24 ? 1 : -1];

// ---- additions (not in the PDB layout header)
// Common/Serialize/Serialize/hkContentPredicate.h:20-101 (2014 SDK): the predicate list node the game walks
class hkContentPredicate;
extern hkContentPredicate* DAT_145b07080;   // hkContentPredicate::m_head (game data)
class hkContentPredicate
{
public:
    typedef bool (*PredicateFunctionType)(hkVariant obj);
    bool applyPredicate(hkVariant v) const { return m_predicate(v); }
    hkContentPredicate* getNext() const { return m_next; }
    unsigned short getId() const { return m_id; }
    static hkContentPredicate* getListHead() { return DAT_145b07080; }
    unsigned short m_id;
    const char* m_predicateName;
    PredicateFunctionType m_predicate;
    hkContentPredicate* m_next;

};
// Common/Serialize/Data/hkDataObjectImpl.h:23-67 (2014 SDK): removeExternalReference
class hkDataObjectImpl : public hkDataRefCounted
{
public:
    void removeExternalReference()
    {
        m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) - 1) & 0xFFFF);
        if (--m_count == 0)
        {
            delete this;
        }
    }
};
// Common/Serialize/Data/hkDataObject.h:102-130 (2014 SDK): hkDataObject (~hkDataObject is inline in the game)
class hkDataObject
{
public:
    ~hkDataObject() { if (m_impl) { m_impl->removeExternalReference(); } }
    hkDataObjectImpl* m_impl;
};
// Common/Serialize/Tagfile/hkTagfileWriter.h:13-57 (2014 SDK)
class hkTagfileWriter : public hkReferencedObject
{
public:
    class AddDataObjectListener : public hkReferencedObject
    {
    public:
        virtual hkDataObject addDataObjectCallback(const hkDataObject& object) = 0;
    };
    struct Options
    {
        Options() : m_verbose(false), m_exact(true), m_writeSerializeIgnored(false) {}
        Options& useVerbose(hkBool verbose) { m_verbose = verbose; return *this; }
        Options& useExact(hkBool exact) { m_exact = exact; return *this; }
        hkBool m_verbose;
        hkBool m_exact;
        hkBool m_writeSerializeIgnored;
        hkArray<unsigned short, hkContainerHeapAllocator> m_truePredicates;
    };
    virtual hkResult save(const hkDataObject& obj, hkStreamWriter* stream, AddDataObjectListener* userListener, const Options& options) = 0;
};
class hkXmlTagfileWriter : public hkTagfileWriter
{
public:
    virtual hkResult save(const hkDataObject& obj, hkStreamWriter* stream, AddDataObjectListener* userListener, const Options& options);
};
class hkBinaryTagfileWriter : public hkTagfileWriter
{
public:
    virtual hkResult save(const hkDataObject& obj, hkStreamWriter* stream, AddDataObjectListener* userListener, const Options& options);
};
// Common/Serialize/Util/hkBuiltinTypeRegistry.h:22-37 (2014 SDK)
class hkBuiltinTypeRegistry : public hkReferencedObject, public hkSingleton<hkBuiltinTypeRegistry>
{
public:
    virtual hkTypeInfoRegistry* getTypeInfoRegistry() = 0;
    virtual hkClassNameRegistry* getClassNameRegistry() = 0;   // slot 5 (+0x28)
    virtual hkVtableClassRegistry* getVtableClassRegistry() = 0;
    virtual void addType(const hkTypeInfo* info, const hkClass* klass);
    virtual void reinitialize() = 0;
};
extern hkBuiltinTypeRegistry* DAT_145b02b90;   // hkBuiltinTypeRegistry::getInstance()
namespace
{
    // hkSerializeUtil.cpp:ForwardingPackfileListerer (name from the game's RTTI vtable symbol)
    class ForwardingPackfileListerer : public hkTagfileWriter::AddDataObjectListener
    {
    public:
        ForwardingPackfileListerer(hkPackfileWriter::AddObjectListener* l, hkDataWorld* w, const hkClassNameRegistry* r)
            : m_userListener(l), m_world(w), m_reg(r) {}
        virtual hkDataObject addDataObjectCallback(const hkDataObject& object);
        hkPackfileWriter::AddObjectListener* m_userListener;
        hkDataWorld* m_world;
        const hkClassNameRegistry* m_reg;
    };
}

hkResult hkSerializeUtil::saveTagfile(const void* object, const hkClass& klass, hkStreamWriter* writer, hkPackfileWriter::AddObjectListener* userListener, hkSerializeUtil::SaveOptions options)
{
    hkDataWorldNative world(options.anyIsSet(2) != 0);
    world.setContents((void*)object, klass);

    ForwardingPackfileListerer forwardingListener(userListener, &world, DAT_145b02b90->getClassNameRegistry());

    if (writer)
    {
        hkTagfileWriter::Options tagfileOptions;
        if (!options.anyIsSet(8))
        {
            tagfileOptions.useVerbose(true);
        }
        hkVariant v = { (void*)object, &klass };
        for (hkContentPredicate* p = hkContentPredicate::getListHead(); p; p = p->getNext())
        {
            if (p->applyPredicate(v))
            {
                tagfileOptions.m_truePredicates.pushBack(p->getId());
            }
        }
        if (options.anyIsSet(1))
        {
            return hkXmlTagfileWriter().save(world.getContents(), writer, &forwardingListener, tagfileOptions);
        }
        return hkBinaryTagfileWriter().save(world.getContents(), writer, &forwardingListener, tagfileOptions);
    }
    return HK_FAILURE;
}






