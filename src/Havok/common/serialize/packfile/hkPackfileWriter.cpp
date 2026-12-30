// Functions of Havok/common/serialize/packfile/hkPackfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <intrin.h>
#include <windows.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "havok_base.h"
#include "shared/hkStringMapOperations.h"
#include "types/hkClass.h"

// @f4 0x1417c6800  Havok/common/serialize/packfile/hkPackfileWriter.cpp:52
namespace ns_hkPackfileWriter_setContentsWithRegistry {
// src: PC_PDB_2019 0x1417c6800
// hkPackfileWriter::setContentsWithRegistry (Havok/Common/Serialize/Packfile/hkPackfileWriter.cpp): adds the
// top-level object (using its exact class when it has a vtable) and remembers the pending-write indices of
// the contents pointer and of its class.



// src: PC_PDB_2019 (hkVtableClassRegistry, reduced)
class hkVtableClassRegistry
{
public:
    virtual ~hkVtableClassRegistry();
    virtual void Unk01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void registerVtable();
    virtual void getClassFromVtable();
    virtual const hkClass* getClassFromVirtualInstance(const void* obj) const;   // 06
};

// src: PC_PDB_2019 (hkBuiltinTypeRegistry, reduced)
class hkBuiltinTypeRegistry
{
public:
    virtual ~hkBuiltinTypeRegistry();
    virtual void Unk01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getTypeInfoRegistry();
    virtual void getClassNameRegistry();
    virtual hkVtableClassRegistry* getVtableClassRegistry();   // 06
};

extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;   // hkSingleton<hkBuiltinTypeRegistry>::s_instance
extern const char* hkPackfileWriter_SECTION_TAG_DATA;              // hkPackfileWriter section tag for data




// src: PC_PDB_2019 (hkPackfileWriter, reduced)
class hkPackfileWriter
{
public:
    class AddObjectListener;

    virtual ~hkPackfileWriter();
    virtual void Unk01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void setContentsWithRegistry(const void* pointer, const hkClass& klass, const hkVtableClassRegistry* classRegistry, AddObjectListener* addListener);

protected:
    void addObject(const void* pointer, const hkClass& klass, const hkVtableClassRegistry* classRegistry, AddObjectListener* addListener, const char* sectionTag);

public:
    unsigned int m_memSizeAndRefCount;              // 08
    char unk10[0x20 - 0x10];
    hkPointerMap<const void*, int> m_knownObjects;  // 20
    char unk30[0xb0 - 0x30];
    int m_contentsPtrPWIndex;                       // B0
    int m_contentsClassPWIndex;                     // B4
};

void hkPackfileWriter::setContentsWithRegistry(const void* pointer, const hkClass& klass, const hkVtableClassRegistry* classRegistry, AddObjectListener* addListener)
{
    const hkVtableClassRegistry* registry = classRegistry ? classRegistry : hkSingleton_hkBuiltinTypeRegistry_s_instance->getVtableClassRegistry();
    const hkClass* k = klass.hasVtable() ? registry->getClassFromVirtualInstance(pointer) : &klass;

    addObject(pointer, *k, classRegistry, addListener, hkPackfileWriter_SECTION_TAG_DATA);
    m_contentsPtrPWIndex = m_knownObjects.getWithDefault(pointer, -1);
    m_contentsClassPWIndex = m_knownObjects.getWithDefault(k, -1);
}
}   // namespace ns_hkPackfileWriter_setContentsWithRegistry

// @f4 0x1417c68d0  Havok/common/serialize/packfile/hkPackfileWriter.cpp:69
namespace ns_hkPackfileWriter_setContents {
// src: PC_PDB_2019 0x1417c68d0
// hkPackfileWriter::setContents

class hkClass;
class hkVtableClassRegistry;



class hkBuiltinTypeRegistry;
extern "C" hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;

class hkBuiltinTypeRegistry : public hkReferencedObject
{
public:
    static hkBuiltinTypeRegistry& getInstance()
    {
        return *hkSingleton_hkBuiltinTypeRegistry_s_instance;
    }
    virtual void* getTypeInfoRegistry();
    virtual void* getClassNameRegistry();
    virtual hkVtableClassRegistry* getVtableClassRegistry();
};

class hkPackfileWriter : public hkReferencedObject
{
public:
    class AddObjectListener
    {
    public:
        virtual ~AddObjectListener();
    };

    virtual void setContentsWithRegistry(void const* object, hkClass const& klass, hkVtableClassRegistry const* registry, AddObjectListener* addListen);
    virtual void setContents(void const* object, hkClass const& klass, AddObjectListener* addListen);
};

void hkPackfileWriter::setContents(void const* object, hkClass const& klass, hkPackfileWriter::AddObjectListener* addListen)
{
    setContentsWithRegistry(object, klass, hkBuiltinTypeRegistry::getInstance().getVtableClassRegistry(), addListen);
}
}   // namespace ns_hkPackfileWriter_setContents

// @f4 0x1417c6940  Havok/common/serialize/packfile/hkPackfileWriter.cpp:74
namespace ns_hkPackfileWriter_addImport {
class hkMemoryAllocator
{
public:
    virtual void Slot0();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator singleton

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();   // 0x18

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
};


template <class K, class V, class Ops>
class hkMapBase
{
public:
    V getWithDefault(K key, V def) const;
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class K, class V, class A>
class hkPointerMap : public hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >
{
public:
    V getWithDefault(K key, V def) const
    {
        return (V)hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::getWithDefault((unsigned __int64)key, (unsigned __int64)def);
    }
    void insert(K key, V val)
    {
        hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::insert(A::get(), (unsigned __int64)key, (unsigned __int64)val);
    }
};

struct PendingWrite
{
    char pad00[0x20];
    int m_pointerIndex;         // 0x20
    char pad24[4];
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkPackfileWriter : public hkReferencedObject
{
public:
    virtual void setContentsWithRegistry();
    virtual void setContents();
    virtual void addImport(const void* object, const char* id);

    hkArray<PendingWrite> m_pendingWrites;                                           // 0x10
    hkPointerMap<const void*, int, hkContainerHeapAllocator> m_knownObjects;         // 0x20
    hkPointerMap<const void*, const char*, hkContainerHeapAllocator> m_imports;      // 0x30
};

// src: PC_PDB_2019 0x1417c6940
void hkPackfileWriter::addImport(const void* object, const char* id)
{
    int index = m_knownObjects.getWithDefault(object, -1);
    if (index >= 0)
        m_pendingWrites.m_data[index].m_pointerIndex = -2;
    m_knownObjects.insert(object, -2);
    m_imports.insert(object, id);
}
}   // namespace ns_hkPackfileWriter_addImport

// @f4 0x1417c69d0  Havok/common/serialize/packfile/hkPackfileWriter.cpp:85
namespace ns_hkPackfileWriter_addExport {
struct hkPackfileWriter;

struct hkPackfileWriter
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert_uint64(void*, void*, void*, void*);

void hkPackfileWriter_addExport(hkPackfileWriter* apArg1, void* object, void* id)
{
    hkMapBase_insert_uint64(&apArg1->m40, hkContainerHeapAllocator_s_alloc, object, id);
}
}   // namespace ns_hkPackfileWriter_addExport

// @f4 0x1417c69f0  Havok/common/serialize/packfile/hkPackfileWriter.cpp:285
void hkPackfileWriter_sectionTagToIndex();

void hkPackfileWriter_addSection(void)
{
    hkPackfileWriter_sectionTagToIndex();
    return;
}

// @f4 0x1417c6a00  Havok/common/serialize/packfile/hkPackfileWriter.cpp:290
namespace ns_hkPackfileWriter_setSectionForPointer {
extern uint8_t hkContainerHeapAllocator_s_alloc;

struct hkPackfileWriter
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_pendingWrites_m_data;
    uint64_t unk18;
    uint64_t m_knownObjects_m_map_m_elem;
    uint64_t unk28;
    uint64_t m_imports_m_map_m_elem;
    uint64_t unk38;
    uint64_t m_exports_m_map_m_elem;
    uint64_t unk48;
    uint64_t m_knownClasses_m_map_m_elem;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t m_replacements_m_map_m_elem;
    uint64_t unk70;
    uint64_t m_knownSections_m_data;
    uint64_t unk80;
    uint64_t m_sectionTagToIndex_m_map_m_elem;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t m_objectsWithUnregisteredClass_m_data;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t m_sectionOverrideByPointer_m_map_m_elem;
};

uint32_t hkPackfileWriter_sectionTagToIndex(hkPackfileWriter* self, void* arg);
void hkMapBase_insert_uint64(void* self, void* data, void* arg, uint32_t value);

void hkPackfileWriter_setSectionForPointer(hkPackfileWriter* self, void* ptr, void* sectionTag)
{
    uint32_t value = hkPackfileWriter_sectionTagToIndex(self, sectionTag);
    hkMapBase_insert_uint64(&self->m_sectionOverrideByPointer_m_map_m_elem, &hkContainerHeapAllocator_s_alloc, ptr, value);
}
}   // namespace ns_hkPackfileWriter_setSectionForPointer

// @f4 0x1417c6a50  Havok/common/serialize/packfile/hkPackfileWriter.cpp:295
namespace ns_hkPackfileWriter_setSectionForClass {
struct hkPackfileWriter;

struct hkPackfileWriter
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void* hkClass_getName(void*);
int hkPackfileWriter_sectionTagToIndex(void*, void*, void*);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void*, void*, int);

void hkPackfileWriter_setSectionForClass(hkPackfileWriter* apArg1, void* k, void* sectionTag)
{
    int result = hkPackfileWriter_sectionTagToIndex(apArg1, sectionTag, sectionTag);
    void* result2 = hkClass_getName(k);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&apArg1->md0, result2, result);
}
}   // namespace ns_hkPackfileWriter_setSectionForClass

// @f4 0x1417c6aa0  Havok/common/serialize/packfile/hkPackfileWriter.cpp:300
void hkString_snprintf(void*, void*, const char*, const char*);

void hkPackfileWriter_getCurrentVersion(void* apArg1, void* apArg2)
{
    hkString_snprintf(apArg1, apArg2, "%s", "hk_2014.1.0-r1");
}

// @f4 0x1417c6ac0  Havok/common/serialize/packfile/hkPackfileWriter.cpp:104
namespace ns_hkPackfileWriter_findSectionFor {

// hkClass::getParent (not in the shared symbol map)
extern "C" const hkClass* hkClass_getParent( const hkClass* klass );


template <typename Operations, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap
{
	public:
		hkUlong getWithDefault( hkUlong key, hkUlong def ) const;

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

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
	public:
		__forceinline V getWithDefault( const char* key, V def ) const
		{
			return (V)m_map.getWithDefault( hkUlong(key), hkUlong(def) );
		}

	protected:
		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkPackfileWriter.h
class hkPackfileWriter : public hkReferencedObject
{
	public:
		typedef const char* SectionTag;

		struct PendingWrite
		{
			const void* m_pointer;
			const hkClass* m_klass;
			const void* m_origPointer;
			const hkClass* m_origClass;
			int m_sectionIndex;
			int m_dataSize;
		};

	protected:
		hkUint32 findSectionFor( const void* obj, const hkClass& k, SectionTag tag );
		hkUint32 sectionTagToIndex( SectionTag sectionTag );

	protected:
		hkArray<PendingWrite> m_pendingWrites;
		hkPointerMap<const void*, int> m_knownObjects;
		hkPointerMap<const void*, const char*> m_imports;
		hkPointerMap<const void*, const char*> m_exports;
		hkStringMap<const hkClass*> m_knownClasses;
		hkPointerMap<const void*, const void*> m_replacements;
		hkArray<char*> m_knownSections;
		hkStringMap<int> m_sectionTagToIndex;
		hkArray<hkVariant> m_objectsWithUnregisteredClass;

		hkInt32 m_contentsPtrPWIndex;
		hkInt32 m_contentsClassPWIndex;
		int m_numDataInstances;
		int m_numClassInstances;

		hkPointerMap<const void*, hkUint32> m_sectionOverrideByPointer;
		hkStringMap<hkUint32> m_sectionOverrideByType;
};

// src: PC_PDB_2019 0x1417c6ac0
hkUint32 hkPackfileWriter::findSectionFor( const void* pointer, const hkClass& klass, SectionTag sectionTag )
{
	hkUint32 sectionIndex = m_sectionOverrideByPointer.getWithDefault( pointer, hkUint32(-1) );
	if ( sectionIndex != hkUint32(-1) )
	{
		return sectionIndex;
	}

	const hkClass* c = &klass;
	sectionIndex = m_sectionOverrideByType.getWithDefault( c->getName(), hkUint32(-1) );
	while ( sectionIndex == hkUint32(-1) )
	{
		c = hkClass_getParent( c );
		if ( c == nullptr )
		{
			return sectionTagToIndex( sectionTag );
		}
		sectionIndex = m_sectionOverrideByType.getWithDefault( c->getName(), hkUint32(-1) );
	}
	return sectionIndex;
}
}   // namespace ns_hkPackfileWriter_findSectionFor

// @f4 0x1417c6fb0  Havok/common/serialize/packfile/hkPackfileWriter.cpp:142
namespace ns_hkPackfileWriter_addPendingWrite {
// Havok: queues an object for writing into the packfile and counts it as a class or a data object.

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

// The class descriptor of hkClass itself.
extern const hkClass hkClassClass;


// src: Havok (class name)
class hkPackfileWriter : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (class name)
    struct PendingWrite {
        const void* m_pointer;      // src: reasoned name
        const hkClass* m_klass;     // src: reasoned name
        const void* m_pointerIn;    // src: reasoned name
        const hkClass* m_klassIn;   // src: reasoned name
        uint32_t m_sectionIndex;    // src: reasoned name
        int m_dataSize;             // src: reasoned name
    };

protected:
    // src: PC_PDB_2019 0x1417c6ac0
    uint32_t findSectionFor(const void* pointer, const hkClass& klass, const char* sectionHint);
    // src: PC_PDB_2019 0x1417c6fb0
    void addPendingWrite(const void* pointer, const hkClass& klass, const void* pointerIn, const hkClass& klassIn,
                         const char* sectionHint);

    hkArray<PendingWrite> m_pendingWrites;  // src: reasoned name
    uint64_t m_knownObjects_m_map_m_elem;
    uint64_t unk28;
    uint64_t m_imports_m_map_m_elem;
    uint64_t unk38;
    uint64_t m_exports_m_map_m_elem;
    uint64_t unk48;
    uint64_t m_knownClasses_m_map_m_elem;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t m_replacements_m_map_m_elem;
    uint64_t unk70;
    uint64_t m_knownSections_m_data;
    uint64_t unk80;
    uint64_t m_sectionTagToIndex_m_map_m_elem;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t m_objectsWithUnregisteredClass_m_data;
    uint64_t unkA8;
    uint64_t unkB0;
    int m_numDataObjects;   // src: reasoned name
    int m_numClassObjects;  // src: reasoned name
};

// src: PC_PDB_2019 0x1417c6fb0
void hkPackfileWriter::addPendingWrite(const void* pointer, const hkClass& klass, const void* pointerIn,
                                       const hkClass& klassIn, const char* sectionTag)
{
    PendingWrite data;
    data.m_pointer = pointer;
    data.m_klass = &klass;
    data.m_pointerIn = pointerIn;
    data.m_klassIn = &klassIn;
    data.m_sectionIndex = findSectionFor(pointerIn, klassIn, sectionTag);
    data.m_dataSize = -1;
    m_pendingWrites.pushBack(data);
    m_numClassObjects += (&klass == &hkClassClass);
    m_numDataObjects += (&klass != &hkClassClass);
}
}   // namespace ns_hkPackfileWriter_addPendingWrite

// @f4 0x1417c70a0  Havok/common/serialize/packfile/hkPackfileWriter.cpp:173
namespace ns_hkPackfileWriter_notDuplicateMetaData {
extern const char* hkClass_getName(void* object);
extern int hkString_strCmp(const char* name, const char* kind);
extern void* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void* table, const char* name, uint32_t index);
extern uint32_t hkClass_getSignature(void* object, uint32_t index);
extern void hkErrStream_ctor(void* string, void* buffer, uint32_t capacity);
extern void* hkOstream_operator_shl_char_2(void* string, const char* text);
extern int hkError_messageError(uint32_t code, void* buffer, const char* file, uint32_t line);
extern void hkErrStream_dtor(void* string);
extern int hkMapBase_getWithDefault_uint64(void* list, void* object, int64_t index);
extern void hkMapBase_insert_uint64(void* list, void* key, void* value, int64_t param);
extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void* table, const char* name, void* object);

extern const char str_hkClass;
extern const char str_Conflicting_metadata_found_for_class;
extern const char str_Perhaps_you_have_called_setContents_on_d;
extern const char str_Packfile_hkPackfileWriter_cpp;
extern const char hkContainerHeapAllocator_s_alloc;

struct hkPackfileWriter
{
    uint8_t unk00[0x20];
    void* m_knownObjects_m_map_m_elem;
    uint8_t unk28[0x28];
    void* m_knownClasses_m_map_m_elem;
    uint8_t unk58[0x10];
    void* m_replacements_m_map_m_elem;
    int notDuplicateMetaData(void* metadata, void* candidate);
};

struct Message
{
    uint8_t unk00[0x20];
};

int hkPackfileWriter::notDuplicateMetaData(void* pointer, void* klass)
{
    if (!hkString_strCmp(hkClass_getName(klass), &str_hkClass))
    {
        void* found = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&m_knownClasses_m_map_m_elem, hkClass_getName(pointer), 0);
        if (found != 0)
        {
            uint32_t existing = hkClass_getSignature(found, 0);
            uint32_t current = hkClass_getSignature(pointer, 0);
            if (current != existing)
            {
                Message ostr;
                char assertBuf[0x200];
                hkErrStream_ctor(&ostr, assertBuf, 0x200);
                const char* name = hkClass_getName(pointer);
                void* msg = hkOstream_operator_shl_char_2(&ostr, &str_Conflicting_metadata_found_for_class);
                msg = hkOstream_operator_shl_char_2(msg, name);
                hkOstream_operator_shl_char_2(msg, &str_Perhaps_you_have_called_setContents_on_d);
                if (hkError_messageError(0x2518721c, assertBuf, &str_Packfile_hkPackfileWriter_cpp, 0xb8) != 0)
                    __debugbreak();
                hkErrStream_dtor(&ostr);
            }
            int index = hkMapBase_getWithDefault_uint64(&m_knownObjects_m_map_m_elem, found, -1);
            hkMapBase_insert_uint64(&m_knownObjects_m_map_m_elem, (void *)(&hkContainerHeapAllocator_s_alloc), pointer, (int64_t)index);
            hkMapBase_insert_uint64(&m_replacements_m_map_m_elem, (void *)(&hkContainerHeapAllocator_s_alloc), pointer, (int64_t)found);
            return 0;
        }
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&m_knownClasses_m_map_m_elem, hkClass_getName(pointer), pointer);
        return 1;
    }
    return 1;
}
}   // namespace ns_hkPackfileWriter_notDuplicateMetaData

// @f4 0x1417c7230  Havok/common/serialize/packfile/hkPackfileWriter.cpp:91
namespace ns_hkPackfileWriter_sectionTagToIndex {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator singleton





template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    hkResult get(uint64_t key, uint64_t* out) const;
    void insert(uint64_t key, uint64_t value);
    char m_storage[0x18];
};

template <typename V, typename Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
};

char* hkString_strDup(const char* s);   // hkString::strDup

class hkPackfileWriter
{
public:
    unsigned int sectionTagToIndex(const char* sectionTag);

    char pad00[0x78];
    hkArray<char*> m_knownSections;                                          // 0x78
    hkStringMap<int, hkContainerHeapAllocator> m_sectionTagToIndex;          // 0x88
};

// src: PC_PDB_2019 0x1417c7230
unsigned int hkPackfileWriter::sectionTagToIndex(const char* sectionTag)
{
    uint64_t index;
    if (m_sectionTagToIndex.get((uint64_t)sectionTag, &index).m_enum == 0)
        return (unsigned int)index;
    char* dup = hkString_strDup(sectionTag);
    int newIndex = m_knownSections.getSize();
    m_sectionTagToIndex.insert((uint64_t)dup, newIndex);
    m_knownSections.pushBack(dup);
    return newIndex;
}
}   // namespace ns_hkPackfileWriter_sectionTagToIndex

// @f4 0x1417c72f0  Havok/common/serialize/packfile/hkPackfileWriter.cpp:133
namespace ns_getExactClass {
// hkPlanarPrelude.h only forward-declares hkClass; the exact-class query needs its hasVtable().
class hkClass
{
public:
    hkBool hasVtable() const;
};

// The engine's vtable-to-class registry; the headers only forward-declare it. getClassFromVirtualInstance
// is the seventh vtable slot (offset 0x30) behind the destructor and five other virtuals.
class hkVtableClassRegistry
{
public:
    virtual ~hkVtableClassRegistry();
    virtual void v01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void registerVtable();
    virtual void getClassFromVtable();
    virtual const hkClass* getClassFromVirtualInstance(const void* instance) const;
};

// src: PDB 1.10.155 getExactClass
const hkClass* getExactClass(const void* instance, const hkClass& base, const hkVtableClassRegistry* reg)
{
    if (base.hasVtable())
    {
        if (reg)
            return reg->getClassFromVirtualInstance(instance);
        else
            return 0;
    }

    return &base;
}
}   // namespace ns_getExactClass

// @f4 0x1417c7810  Havok/common/base/container/stringmap/hkstringmap.h:48
namespace ns_hkStringMap_unsigned_int_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x1417c7810



template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(Ops ops);

private:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    Ops m_ops;
};

template <typename T, typename Alloc>
class hkStringMap
{
public:
    hkStringMap()
    {
        m_map.hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(hkStringMapOperations());
    }

private:
    hkCachedHashMap<hkStringMapOperations, Alloc> m_map;
};

template class hkStringMap<unsigned int, hkContainerHeapAllocator>;
}   // namespace ns_hkStringMap_unsigned_int_hkContainerHeapAllocator_ctor

// @f4 0x1417c7880  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_char_hkContainerHeapAllocator_dtor_hkPackfileWriter {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void Slot2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator {
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <class T, class A>
class hkArray {
public:
    ~hkArray();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1417c7880
template <>
hkArray<char*, hkContainerHeapAllocator>::~hkArray()
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->blockFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(char*));
    }
    m_data = nullptr;
    m_capacityAndFlags = static_cast<int>(0x80000000u);
}
}   // namespace ns_hkArray_char_hkContainerHeapAllocator_dtor_hkPackfileWriter

// @f4 0x1417c78e0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRelocationInfo_Finish_hkContainerHeapAllocator_dtor {
// The heap every array's block comes from: an object with a virtual free entry.
class hkMemoryAllocator
{
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, int bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

// A 16-byte array element.
struct Finish
{
    float components[4];
};

// A heap array: its block, the number of elements in use, and the capacity
// with the top bit set when the array does not own the block.
struct Object2
{
    Finish* data;
    int size;
    int capacityAndFlags;
};

// Empties the array and returns its block to the heap when the array owns it.
void hkArray_hkRelocationInfo_Finish_hkContainerHeapAllocator_dtor(Object2* array)
{
    int capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        int bytes = (capacityAndFlags & 0x3fffffff) * (int)sizeof(Finish);
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArray_hkRelocationInfo_Finish_hkContainerHeapAllocator_dtor

// @f4 0x1417c7940  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRelocationInfo_Global_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1417c7940
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hkRelocationInfo
{
	struct Global
	{
		char m_pad[32];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1417c7940
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1417c7940
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkRelocationInfo_Global_hkContainerHeapAllocator_dtor

// @f4 0x1417c79a0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRelocationInfo_Import_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1417c79a0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


namespace hkRelocationInfo
{
	struct Import
	{
	public:
		char m_pad[16];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1417c79a0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkRelocationInfo_Import_hkContainerHeapAllocator_dtor

// @f4 0x1417c7a00  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRelocationInfo_Local_hkContainerHeapAllocator_dtor {
// The heap every array's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_hkRelocationInfo_Local_hkContainerHeapAllocator_dtor(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkRelocationInfo_Local_hkContainerHeapAllocator_dtor

// @f4 0x1417c7a60  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkPackfileWriter_PendingWrite_hkContainerHeapAllocator_dtor {


extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hkPackfileWriter {
public:
    // A write that is waiting for its target (40 bytes).
    struct PendingWrite {
        const void* m_pointer;
        const void* m_class;
        const void* m_target;
        int m_offset;
        int m_section;
        int m_kind;
        int m_padding;
    };
};


template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
};

// src: PC_PDB_2019 0x1417c7a60
template <>
hkArray<hkPackfileWriter::PendingWrite, hkContainerHeapAllocator>::~hkArray()
{
    this->m_size = 0;
    if (this->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(this->m_data, (this->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hkPackfileWriter::PendingWrite)));
    }
    this->m_data = 0;
    this->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkPackfileWriter_PendingWrite_hkContainerHeapAllocator_dtor

// @f4 0x1417c7ac0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkPackfileWriter {
// The heap every array's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_dtor_hkSerializeMultiMap_hkPointerMap(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_dtor_hkPackfileWriter

// @f4 0x1417c7b90  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_void_int_hkContainerHeapAllocator_dtor_hkPackfileWriter(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x1417c7bc0  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_void_unsigned_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x1417c7bf0  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_void_char_hkContainerHeapAllocator_dtor_hkPackfileWriter(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x1417c7c20  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_void_void_hkContainerHeapAllocator_dtor_hkPackfileWriter(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x1417c7c50
namespace ns_hkSerializeMultiMap_dtor_hkPackfileWriter {
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkMapBase_clearAndDeallocate_uint64(void* obj, void* allocator);
void hkMapBase_dtor_uint64(void* obj);

struct BufferOwner {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint64_t unk10;
    uint64_t unk18;
};

void hkSerializeMultiMap_dtor_hkPackfileWriter(BufferOwner* buffer)
{
    hkMapBase_clearAndDeallocate_uint64(&buffer->unk10, &hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(&buffer->unk10);

    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkSerializeMultiMap_dtor_hkPackfileWriter

// @f4 0x1417c7ce0  Havok/common/serialize/packfile/hkPackfileWriter.h:88
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkPackfileWriter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1417c7d70
namespace ns_hkPackfileWriter_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct TlsContext
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t value);
};

struct hkPackfileWriter
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
};

void hkPackfileWriter_dtor(hkPackfileWriter* object);

hkPackfileWriter* hkPackfileWriter_scalar_deleting_dtor(hkPackfileWriter* object, uint32_t flag)
{
    hkPackfileWriter_dtor(object);

    if (flag & 1)
    {
        uint32_t value = 0x138;
        if (object->unk0a != 0xffff)
            value = object->unk0a;

        TlsContext* context = (TlsContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryAllocator* dispatcher = (hkMemoryAllocator*)context->unk58;
        dispatcher->blockFree(object, value);
    }

    return object;
}
}   // namespace ns_hkPackfileWriter_scalar_deleting_dtor

// @f4 0x1417c7de0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_char_clearAndDeallocate_hkPackfileWriter {

template <class T>
class hkArrayBase
{
public:
	int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }

	void _clearAndDeallocate(hkMemoryAllocator& alloc);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1417c7de0
template <>
void hkArrayBase<char*>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(char*)));
	m_data = 0;
	m_capacityAndFlags = static_cast<int>(0x80000000);
}
}   // namespace ns_hkArrayBase_char_clearAndDeallocate_hkPackfileWriter

// @f4 0x1417c7e40  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRelocationInfo_Finish_clearAndDeallocate {
// src: PC_PDB_2019 0x1417c7e40
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

namespace hkRelocationInfo
{
	struct Finish
	{
		char m_pad[16];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417c7e40
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkRelocationInfo::Finish>;
}   // namespace ns_hkArrayBase_hkRelocationInfo_Finish_clearAndDeallocate

// @f4 0x1417c7ea0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRelocationInfo_Global_clearAndDeallocate {

class hkRelocationInfo
{
public:
	struct Global
	{
		uint32_t m_fromOffset;  // 00
		uint32_t pad04;         // 04
		void* m_toAddress;      // 08
		const void* m_toClass;  // 10
		uint64_t unk18;         // 18
	};
};

template <class T> class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void _clearAndDeallocate(hkMemoryAllocator& alloc);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1417c7ea0
template <>
void hkArrayBase<hkRelocationInfo::Global>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
		alloc.bufFree(m_data, getCapacity() * sizeof(hkRelocationInfo::Global));
	m_data = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkRelocationInfo_Global_clearAndDeallocate

// @f4 0x1417c7f00  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRelocationInfo_Import_clearAndDeallocate {
// src: PC_PDB_2019 0x1417c7f00
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

namespace hkRelocationInfo
{
	struct Import
	{
		char m_pad[16];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417c7f00
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkRelocationInfo::Import>;
}   // namespace ns_hkArrayBase_hkRelocationInfo_Import_clearAndDeallocate

// @f4 0x1417c7f60  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRelocationInfo_Local_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkRelocationInfo_Local_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkRelocationInfo_Local_clearAndDeallocate

// @f4 0x1417c7fc0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkPackfileWriter_PendingWrite_clearAndDeallocate {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

struct Object2 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArrayBase_hkPackfileWriter_PendingWrite_clearAndDeallocate(Object2* buffer, hkMemoryAllocator* alloc)
{
    buffer->field08 = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 40;
        alloc->bufFree(buffer->data, bytes);
    }
    int32_t* countSlot = &buffer->count;
    void** dataSlot = &buffer->data;
    *countSlot = static_cast<int32_t>(0x80000000u);
    *dataSlot = 0;
}
}   // namespace ns_hkArrayBase_hkPackfileWriter_PendingWrite_clearAndDeallocate

// @f4 0x1417c8010  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkPackfileWriter {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_clearAndDeallocate_hkPackfileWriter(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkPackfileWriter

// @f4 0x1417c8070  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_expandOne_hkPackfileWriter {

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed
{
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417c8070
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed>;
}   // namespace ns_hkArrayBase_expandOne_hkPackfileWriter

// @f4 0x1417c80c0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_char_pushBack_hkPackfileWriter {

// src: PC_PDB_2019 (hkArrayUtil::_reserveMore)
struct hkArrayUtil
{
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// Copy-constructs n elements in place (Havok's hkArrayUtil::construct).
template <class T>
inline void hkConstructElements(T* p, int n, const T& t)
{
	for (int i = 0; i < n; ++i)
		p[i] = t;
}

// src: PC_PDB_2019 (hkArrayBase<T>: data, size, capacity and flags)
template <class T>
class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3fffffff };

	void _pushBack(hkMemoryAllocator& alloc, const T& e);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1417c80c0
template <class T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	hkConstructElements(m_data + m_size, 1, t);
	m_size++;
}

template void hkArrayBase<char*>::_pushBack(hkMemoryAllocator& alloc, char* const& e);
}   // namespace ns_hkArrayBase_char_pushBack_hkPackfileWriter

// @f4 0x1417c8110  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkPackfileWriter_PendingWrite_pushBack {
struct QwordArray;

struct PendingWrite {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct EntryArray {
    PendingWrite* items;
    int32_t size;
    uint32_t sizeAndFlags;
};
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

void hkArrayBase_hkPackfileWriter_PendingWrite_pushBack(EntryArray* array, void* alloc, const PendingWrite* t)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (QwordArray*)array, 0x28);

    PendingWrite* slot = &array->items[array->size];
    if (slot != 0)
    {
        slot->unk00 = t->unk00;
        slot->unk08 = t->unk08;
        slot->unk10 = t->unk10;
        slot->unk18 = t->unk18;
        slot->unk20 = t->unk20;
    }
    ++array->size;
}
}   // namespace ns_hkArrayBase_hkPackfileWriter_PendingWrite_pushBack

// @f4 0x1417c8200  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_char_hkContainerHeapAllocator_clearAndDeallocate_hkPackfileWriter {
// The heap every array's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_char_hkContainerHeapAllocator_clearAndDeallocate_hkPackfileWriter(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_char_hkContainerHeapAllocator_clearAndDeallocate_hkPackfileWriter

// @f4 0x1417c8260  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_Finish {
// src: PC_PDB_2019 0x1417c8260
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


namespace hkRelocationInfo
{
	struct Finish
	{
	public:
		char m_pad[16];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1417c8260
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<hkRelocationInfo::Finish, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_clearAndDeallocate_Finish

// @f4 0x1417c82c0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_Global {
// src: PC_PDB_2019 0x1417c82c0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hkRelocationInfo
{
	struct Global
	{
		char m_pad[32];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1417c82c0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1417c82c0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_Global

// @f4 0x1417c8320  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_Import {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct hkMemoryAllocator;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

// hkArray<hkRelocationInfo::Import,hkContainerHeapAllocator>::clearAndDeallocate in the 2019 PC symbols; placeholder name kept (template: hkArray<hkRelocationInfo::Import,hkContainerHeapAllocator>::clearAndDeallocate)
void hkArray_clearAndDeallocate_Import(Object* apArg1)
{
    int value = apArg1->mc;
    apArg1->m8 = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m0, (value & 0x3fffffff) * 0x10);
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_Import

// @f4 0x1417c8380  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_Local {
// The heap every array's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_clearAndDeallocate_Local(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_clearAndDeallocate_Local

// @f4 0x1417c83e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkPackfileWriter {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev


// the container heap allocator instance
extern unsigned char hkContainerHeapAllocator_s_alloc[];


class hkPackfileWriter
{
public:
    struct PendingWrite
    {
        uint8_t pad0[0x28];
    };
};

template <class T, class Allocator>
class hkArray
{
public:
    void clearAndDeallocate();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1417c83e0
template <>
void hkArray<hkPackfileWriter::PendingWrite, hkContainerHeapAllocator>::clearAndDeallocate()
{
    int capacityAndFlags = m_capacityAndFlags;
    m_size = 0;
    if (capacityAndFlags >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufFree(m_data, (capacityAndFlags & 0x3fffffff) * int(sizeof(hkPackfileWriter::PendingWrite)));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkPackfileWriter

// @f4 0x1417c8440  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkSerializeMultiMap_hkPackfileWriter {
// The heap every array's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_clearAndDeallocate_hkSerializeMultiMap_int(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_clearAndDeallocate_hkSerializeMultiMap_hkPackfileWriter

// @f4 0x1417c84a0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hkPackfileWriter {
struct QwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray* array, uint32_t itemSize);

uint64_t* hkArray_expandOne_hkPackfileWriter(QwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_expandOne_hkPackfileWriter

// @f4 0x1417c8560  Havok/common/serialize/util/hkserializemultimap.inl:10
namespace ns_hkSerializeMultiMap_getFreeIndex_hkPackfileWriter {
// The static member hkContainerHeapAllocator::s_alloc, declared as a placeholder global because the checker binds only
// placeholders.

// src: Havok 2014.1.0 SDK, Common/Serialize/Util/hkSerializeMultiMap.h and .inl, Common/Base/Container/Array/hkArray.h
// and .inl, hkArrayUtil.h, Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1417c8560 (hkSerializeMultiMap<const void*, int, hkPointerMap<const void*, int,
// hkContainerHeapAllocator> >::getFreeIndex), 0x1414d7200 (hkArrayUtil::_reserveMore)
// src: PDB 1.10.155 (the layout of hkSerializeMultiMap)
class hkMemoryAllocator;


extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;





template <typename KEY, typename VALUE, typename INDEXMAPTYPE>
class hkSerializeMultiMap
{
protected:
    int getFreeIndex();

public:
    struct Value
    {
        uint8_t unknown000[0x4];
        int next;
    };

    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    uint8_t unknown010[0x10];
    int m_freeChainStart;
};

template <typename KEY, typename VALUE, typename INDEXMAPTYPE>
int hkSerializeMultiMap<KEY, VALUE, INDEXMAPTYPE>::getFreeIndex()
{
    int i;
    if (m_freeChainStart != -1)
    {
        i = m_freeChainStart;
        m_freeChainStart = m_valueChain[m_freeChainStart].next;
    }
    else
    {
        i = m_valueChain.getSize();
        m_valueChain.expandOne();
    }
    return i;
}

template int hkSerializeMultiMap<const void*, int, hkPointerMap<const void*, int, hkContainerHeapAllocator> >::getFreeIndex();
}   // namespace ns_hkSerializeMultiMap_getFreeIndex_hkPackfileWriter

// @f4 0x1417c8630  Havok/common/base/container/pointermap/hkpointermap.h:179
namespace ns_hkPointerMap_void_int_hkContainerHeapAllocator_hasKey {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

int hkMapBase_findKey_uint64(void*, void*, void*);

void* hkPointerMap_void_int_hkContainerHeapAllocator_hasKey(Object* apArg1, Object2* apArg2, void* key)
{
    apArg2->m0 = (hkMapBase_findKey_uint64(apArg1, key, key) <= apArg1->mc);
    return apArg2;
}
}   // namespace ns_hkPointerMap_void_int_hkContainerHeapAllocator_hasKey

// @f4 0x1417c8660  Havok/common/base/container/pointermap/hkpointermap.h:179
namespace ns_hkPointerMap_void_unsigned_int_hkContainerHeapAllocator_hasKey {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

int hkMapBase_findKey_uint64(void*, void*, void*);

void* hkPointerMap_void_unsigned_int_hkContainerHeapAllocator_hasKey(Object* apArg1, Object2* apArg2, void* key)
{
    apArg2->m0 = (hkMapBase_findKey_uint64(apArg1, key, key) <= apArg1->mc);
    return apArg2;
}
}   // namespace ns_hkPointerMap_void_unsigned_int_hkContainerHeapAllocator_hasKey

// @f4 0x1417c8710  Havok/common/serialize/util/hkserializemultimap.inl:33
namespace ns_hkSerializeMultiMap_insert_hkPackfileWriter {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};


template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    VAL getWithDefault(KEY key, VAL def) const;

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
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

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    V getWithDefault(K key, V def) const { return V(m_map.getWithDefault(hkUlong(key), hkUlong(def))); }

    hkBool32 insert(K key, V val) { return m_map.insert(hkUlong(key), hkUlong(val)); }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};


template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Adds v to the front of the chain of k.
    // src: PC_PDB_2019 0x1417c8710
    hkBool32 insert(K k, const V& v)
    {
        int next = m_indexMap.getWithDefault(k, -1);
        int i = getFreeIndex();
        Value& slot = m_valueChain[i];
        slot.value = v;
        slot.next = next;
        return m_indexMap.insert(k, i);
    }

protected:
    int getFreeIndex();

public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

typedef const void* ConstVoidPtr;

template hkBool32 hkSerializeMultiMap<ConstVoidPtr, int, hkPointerMap<ConstVoidPtr, int, hkContainerHeapAllocator> >::insert(ConstVoidPtr k, const int& v);
}   // namespace ns_hkSerializeMultiMap_insert_hkPackfileWriter

// @f4 0x1417c87b0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_char_hkContainerHeapAllocator_pushBack_hkPackfileWriter {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_char_hkContainerHeapAllocator_pushBack_hkPackfileWriter

// @f4 0x1417c8810  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkPackfileWriter_PendingWrite_hkContainerHeapAllocator_pushBack {
struct QwordArray;

struct PendingWrite {
    uint64_t m_pointer;
    uint64_t m_klass;
    uint64_t m_origPointer;
    uint64_t m_origClass;
    uint64_t unk20;
};

struct EntryArray {
    PendingWrite* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

void hkArray_hkPackfileWriter_PendingWrite_hkContainerHeapAllocator_pushBack(EntryArray* array, const PendingWrite* e)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray*)array, 0x28);

    PendingWrite* slot = &array->items[array->size];
    if (slot != 0)
    {
        slot->m_pointer = e->m_pointer;
        slot->m_klass = e->m_klass;
        slot->m_origPointer = e->m_origPointer;
        slot->m_origClass = e->m_origClass;
        slot->unk20 = e->unk20;
    }
    ++array->size;
}
}   // namespace ns_hkArray_hkPackfileWriter_PendingWrite_hkContainerHeapAllocator_pushBack
