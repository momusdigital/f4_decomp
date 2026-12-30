// Functions of Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <emmintrin.h>
#include <cstdint>
#include <new>
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "fields/hkStorageSkinnedMeshShape.h"
#include "types/hkMeshShape.h"

// @f4 0x141f56de0  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:44
namespace ns_hkSkinnedMeshShape_BoneSection_ctor {
// src: PC_PDB_2019 0x141f56de0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkRefPtr_hkMeshShape
{
    hkRefPtr_hkMeshShape() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkHandle_unsigned_short_65535_hkSkinnedMeshShape_d4e0
{
    hkHandle_unsigned_short_65535_hkSkinnedMeshShape_d4e0() : unk00((uint16_t)0xffff) {}

    uint16_t unk00;   // 00
};

namespace hkSkinnedMeshShape {
class BoneSection
{
public:
    BoneSection();

    hkRefPtr_hkMeshShape m_meshBuffer;   // 00 hkRefPtr<hkMeshShape>
    hkHandle_unsigned_short_65535_hkSkinnedMeshShape_d4e0 m_startBoneSetId;   // 08 hkHandle<unsigned short,65535,hkSkinnedMeshShape::BoneSetIdDiscriminant>
    short m_numBoneSets;   // 0A
};
}


hkSkinnedMeshShape::BoneSection::BoneSection()
    : m_meshBuffer(), m_startBoneSetId(), m_numBoneSets(0)
{
}
}   // namespace ns_hkSkinnedMeshShape_BoneSection_ctor

// @f4 0x141f56e00  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:51
namespace ns_hkSkinnedMeshShape_BoneSection_ctor_hkFinishLoadedObjectFlag {
namespace hkSkinnedMeshShape {
class BoneSection {
public:
    BoneSection(class hkFinishLoadedObjectFlag);
};
}

hkSkinnedMeshShape::BoneSection::BoneSection(class hkFinishLoadedObjectFlag)
{
}
}   // namespace ns_hkSkinnedMeshShape_BoneSection_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f56e10  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:22
namespace ns_hkSkinnedMeshShape_ctor {
struct hkSkinnedMeshShape;

struct hkSkinnedMeshShape
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
};

extern unsigned char hkSkinnedMeshShape_vftable[];

hkSkinnedMeshShape* hkSkinnedMeshShape_ctor(hkSkinnedMeshShape* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m0 = hkSkinnedMeshShape_vftable;
    return apArg1;
}
}   // namespace ns_hkSkinnedMeshShape_ctor

// @f4 0x141f56e30  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:29
namespace ns_hkSkinnedMeshShape_ctor_hkFinishLoadedObjectFlag {
struct hkSkinnedMeshShape;

struct hkSkinnedMeshShape
{
    void* m0; // +0x0
};

extern unsigned char hkSkinnedMeshShape_vftable[];

hkSkinnedMeshShape* hkSkinnedMeshShape_ctor_hkFinishLoadedObjectFlag(hkSkinnedMeshShape* apArg1)
{
    apArg1->m0 = hkSkinnedMeshShape_vftable;
    return apArg1;
}
}   // namespace ns_hkSkinnedMeshShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f56e50  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:35
namespace ns_hkSkinnedMeshShape_dtor {
struct hkSkinnedMeshShape;

struct hkSkinnedMeshShape
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkSkinnedMeshShape_dtor(hkSkinnedMeshShape* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkSkinnedMeshShape_dtor

// @f4 0x141f57e40  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:301
namespace ns_hkStorageSkinnedMeshShape_ctor_hkFinishLoadedObjectFlag {
struct hkStorageSkinnedMeshShape;

struct hkStorageSkinnedMeshShape
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
};

extern unsigned char hkStorageSkinnedMeshShape_vftable[];
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*, int);
void hkSkinnedMeshShape_ctor_hkFinishLoadedObjectFlag(void*, int);

void* hkStorageSkinnedMeshShape_ctor(hkStorageSkinnedMeshShape* apArg1, int flag)
{
    hkSkinnedMeshShape_ctor_hkFinishLoadedObjectFlag(apArg1, flag);
    apArg1->m0 = hkStorageSkinnedMeshShape_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apArg1->m50, flag);
    return apArg1;
}
}   // namespace ns_hkStorageSkinnedMeshShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f57e80  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:307
namespace ns_hkStorageSkinnedMeshShape_getNumBoneSections {
// src: PC_PDB_2019 0x141f57e80
class hkStorageSkinnedMeshShape {
public:
    virtual int getNumBoneSections() const;
};

int hkStorageSkinnedMeshShape::getNumBoneSections() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x38);
}
}   // namespace ns_hkStorageSkinnedMeshShape_getNumBoneSections

// @f4 0x141f57e90  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:315
extern void hkSkinnedMeshShape_BoneSection_operator_assign(uint64_t, uint64_t);

void hkStorageSkinnedMeshShape_getBoneSection(int64_t self,int boneSectionIndex,uint64_t boneSectionOut)
{
  hkSkinnedMeshShape_BoneSection_operator_assign((uint64_t)(boneSectionOut), (uint64_t)((int64_t)boneSectionIndex * 0x10 + *(int64_t *)&((fields::hkStorageSkinnedMeshShape *)self)->m_boneSections_m_data));
  return;
}

// @f4 0x141f57eb0  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:323
namespace ns_hkStorageSkinnedMeshShape_getBoneSet {
// src: PC_PDB_2019 0x141f57eb0




class hkSkinnedMeshShape
{
public:
    struct BoneSet
    {
        unsigned short m_boneBufferOffset;
        unsigned short m_numBones;
    };

    struct BoneSetIdDiscriminant
    {
    };

    struct BoneSection
    {
    };

    struct Part
    {
    };

    virtual ~hkSkinnedMeshShape();

private:
    unsigned __int64 m_reserved;
};

class hkStorageSkinnedMeshShape : public hkSkinnedMeshShape
{
public:
    virtual void getBoneSet(hkHandle<unsigned short, 65535, BoneSetIdDiscriminant> boneSetId,
                            BoneSet& boneSetOut) const;

private:
    hkArray<short> m_bonesBuffer;
    hkArray<BoneSet> m_boneSets;
    hkArray<BoneSection> m_boneSections;
    hkArray<Part> m_parts;
    hkStringPtr m_name;
};

void hkStorageSkinnedMeshShape::getBoneSet(hkHandle<unsigned short, 65535, BoneSetIdDiscriminant> boneSetId,
                                           BoneSet& boneSetOut) const
{
    boneSetOut = m_boneSets[boneSetId.m_value];
}
}   // namespace ns_hkStorageSkinnedMeshShape_getBoneSet

// @f4 0x141f57ed0  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:331
namespace ns_hkStorageSkinnedMeshShape_getBoneSetBones {

// Havok 2014.1 hkSkinnedMeshShape.h
class hkSkinnedMeshShape : public hkReferencedObject
{
	public:

		struct BoneSetIdDiscriminant;
		typedef hkHandle<hkUint16, 0xFFFF, BoneSetIdDiscriminant> BoneSetId;

		struct BoneSet
		{
			hkUint16 m_boneBufferOffset;
			hkUint16 m_numBones;
		};

		struct BoneSection
		{
			hkRefPtr<hkMeshShape> m_meshBuffer;
			BoneSetId m_startBoneSetId;
			hkInt16 m_numBoneSets;
		};

		struct Part
		{
			int m_startVertex;
			int m_numVertices;
			int m_startIndex;
			int m_numIndices;
			BoneSetId m_boneSetId;
			hkUint16 m_meshSectionIndex;
			hkVector4 m_boundingSphere;
		};

		virtual void getBoneSetBones(BoneSetId boneSetId, hkArray<hkInt16>& bonesOut) const = 0;
};

// Havok 2014.1 hkSkinnedMeshShape.h
class hkStorageSkinnedMeshShape : public hkSkinnedMeshShape
{
	public:

		virtual void getBoneSetBones(BoneSetId boneSetId, hkArray<hkInt16>& bonesOut) const;

	protected:

		hkArray<hkInt16> m_bonesBuffer;
		hkArray<BoneSet> m_boneSets;
		hkArray<BoneSection> m_boneSections;
		hkArray<Part> m_parts;
};

// src: PC_PDB_2019 0x141f57ed0
void hkStorageSkinnedMeshShape::getBoneSetBones(BoneSetId boneSetId, hkArray<hkInt16>& bonesOut) const
{
	const BoneSet& boneSet = m_boneSets[boneSetId.value()];
	bonesOut.setSize(0);
	bonesOut.append(&m_bonesBuffer[boneSet.m_boneBufferOffset], boneSet.m_numBones);
}
}   // namespace ns_hkStorageSkinnedMeshShape_getBoneSetBones

// @f4 0x141f57f60  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:342
namespace ns_hkStorageSkinnedMeshShape_getNumParts {
// src: PC_PDB_2019 0x141f57f60
class hkStorageSkinnedMeshShape {
public:
    virtual int getNumParts() const;
};

int hkStorageSkinnedMeshShape::getNumParts() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x48);
}
}   // namespace ns_hkStorageSkinnedMeshShape_getNumParts

// @f4 0x141f57f70  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:350
namespace ns_hkStorageSkinnedMeshShape_getPart {
struct Part
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint16_t unk10;
    uint16_t unk12;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
    uint8_t unk1b;
    uint8_t unk1c;
    uint8_t unk1d;
    uint8_t unk1e;
    uint8_t unk1f;
    uint8_t unk20[16];
};

struct hkStorageSkinnedMeshShape
{
    uint8_t unk00[0x40];
    Part* m_parts_m_data;
};

void hkStorageSkinnedMeshShape_getPart(const hkStorageSkinnedMeshShape* container, int partIndex, Part* partOut)
{
    Part* entry = &container->m_parts_m_data[partIndex];
    partOut->unk00 = entry->unk00;
    partOut->unk04 = entry->unk04;
    partOut->unk08 = entry->unk08;
    partOut->unk0c = entry->unk0c;
    partOut->unk10 = entry->unk10;
    partOut->unk12 = entry->unk12;
    __m128 vec = _mm_load_ps((const float*)&entry->unk20[0]);
    _mm_store_ps((float*)&partOut->unk20[0], vec);
}
}   // namespace ns_hkStorageSkinnedMeshShape_getPart

// @f4 0x141f57fc0  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:358
namespace ns_hkStorageSkinnedMeshShape_sortParts {
struct hkStorageSkinnedMeshShape
{
    uint8_t unk00[0x40];
    void* m_parts_m_data;
    int32_t m_parts_m_size;
};

void hkAlgorithm_quickSortRecursive_hkSkinnedMeshShape(void* items, int32_t index, int32_t count, void* callback);

void hkSkinnedMeshShape_Part_less();

void hkStorageSkinnedMeshShape_sortParts(hkStorageSkinnedMeshShape* container)
{
    int32_t count = container->m_parts_m_size;
    if (count <= 1)
        return;

    hkAlgorithm_quickSortRecursive_hkSkinnedMeshShape(container->m_parts_m_data, 0, count - 1, (void*)&hkSkinnedMeshShape_Part_less);
}
}   // namespace ns_hkStorageSkinnedMeshShape_sortParts

// @f4 0x141f57ff0  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:374
namespace ns_hkStorageSkinnedMeshShape_addBoneSection {


extern char hkContainerHeapAllocator_s_alloc;

class hkContainerHeapAllocator
{
public:
    static hkMemoryAllocator& getInstance()
    {
        return *reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
    }
};

template <class T, class Allocator>
class hkArray
{
public:
    int getCapacity() const
    {
        return m_capacityAndFlags & 0x3fffffff;
    }

    T* data() const
    {
        return m_data;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMeshShape
{
public:
    virtual ~hkMeshShape();

    void addReference() const
    {
        if (m_memSize != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference() const
    {
        if (m_memSize != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable long m_memSizeAndRefCount;
        struct
        {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
    };

    void deleteThisReferencedObject() const
    {
        void** vtbl = *(void***)this;
        ((void(__cdecl*)(const hkMeshShape*))vtbl[3])(this);
    }
};

struct hkHandle
{
    uint16_t m_value;
};

struct BoneSection
{
    hkMeshShape* m_shape;
    uint16_t m_startBoneSetId;
    uint16_t m_numBoneSets;
};

void hkSkinnedMeshShape_BoneSection_ctor(BoneSection* section);

class hkStorageSkinnedMeshShape
{
public:
    char pad00[0x28];
    hkArray<BoneSection, hkContainerHeapAllocator> m_boneSections;
    char pad3c[4];

    // src: PC_PDB_2019 0x141f57ff0
    virtual void addBoneSection(hkMeshShape* meshShape, hkHandle startBoneSetId, short numBoneSets);
};

// src: PC_PDB_2019 0x141f57ff0
void hkStorageSkinnedMeshShape::addBoneSection(hkMeshShape* meshShape, hkHandle startBoneSetId, short numBoneSets)
{
    hkArray<BoneSection, hkContainerHeapAllocator>& sections = m_boneSections;
    int capacity = sections.getCapacity();

    if (sections.m_size == capacity)
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::getInstance(), &sections, sizeof(BoneSection));

    if (sections.data() + sections.m_size)
        hkSkinnedMeshShape_BoneSection_ctor(sections.data() + sections.m_size);
    BoneSection* section = sections.data() + sections.m_size;
    sections.m_size = sections.m_size + 1;

    if (meshShape)
        meshShape->addReference();

    hkMeshShape* previous = section->m_shape;
    if (previous)
        previous->removeReference();

    section->m_shape = meshShape;
    uint16_t* p = &section->m_startBoneSetId;
    *p++ = startBoneSetId.m_value;
    *p = (uint16_t)numBoneSets;
}
}   // namespace ns_hkStorageSkinnedMeshShape_addBoneSection

// @f4 0x141f58100  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:387
namespace ns_hkStorageSkinnedMeshShape_addPart {
struct IntArray;

struct Part
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
};

struct EntryArray
{
    Part* data;
    int32_t size;
    uint32_t capacityBits;
};

struct hkStorageSkinnedMeshShape
{
    uint8_t unk00[0x40];
    EntryArray m_parts;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray*,uint32_t);

void hkStorageSkinnedMeshShape_addPart(hkStorageSkinnedMeshShape* owner, const Part* p)
{
    EntryArray* array = &owner->m_parts;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray*)array, 0x30);

    Part* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = p->unk00;
        slot->unk10 = p->unk10;
        slot->unk20 = p->unk20;
    }

    array->size++;
}
}   // namespace ns_hkStorageSkinnedMeshShape_addPart

// @f4 0x141f58170  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:366
extern unsigned char hkStorageSkinnedMeshShapeClass[];

void* hkStorageSkinnedMeshShape_getClassType()
{
    return hkStorageSkinnedMeshShapeClass;
}

// @f4 0x141f58180  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:396
namespace ns_hkStorageSkinnedMeshShape_getName {
// src: RTTI 0x141f58180 (hkStorageSkinnedMeshShape, vtable slot 11)

// A Havok string handle: the low bit of the pointer marks the copy that the
// handle itself owns. The shared headers do not describe it.
struct hkStringPtr
{
    const char* c_str() const
    {
        return (const char*)(m_stringAndFlag & ~(unsigned long long)1);
    }

    unsigned long long m_stringAndFlag;
};

class hkStorageSkinnedMeshShape
{
public:
    virtual const char* getName() const;
};

// The shape keeps its name string at this offset; the class layout itself is not
// part of the shared headers.
const char* hkStorageSkinnedMeshShape::getName() const
{
    const hkStringPtr* name = (const hkStringPtr*)((const char*)this + 0x50);
    return name->c_str();
}
}   // namespace ns_hkStorageSkinnedMeshShape_getName

// @f4 0x141f58190  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:404
namespace ns_hkStorageSkinnedMeshShape_setName {
struct hkStorageSkinnedMeshShape;

struct hkStorageSkinnedMeshShape
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void hkStringPtr_operator_assign_char(void*);

void hkStorageSkinnedMeshShape_setName(hkStorageSkinnedMeshShape* apArg1)
{
    hkStringPtr_operator_assign_char(&apArg1->m50);
}
}   // namespace ns_hkStorageSkinnedMeshShape_setName

// @f4 0x141f581a0  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:412
namespace ns_hkStorageSkinnedMeshShape_addBoneSet {
// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

// src: Havok (hkContainerHeapAllocator::s_alloc)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;





// src: PC_PDB_2019 (hkSkinnedMeshShape)
class hkSkinnedMeshShape
{
public:
    struct BoneSetIdDiscriminant;

    struct BoneSet
    {
        unsigned short m_boneBufferOffset;   // 00
        unsigned short m_numBones;           // 02
    };

    struct BoneSection;
    struct Part;

    virtual ~hkSkinnedMeshShape();

    unsigned int m_memSizeAndRefCount;   // 08
};


// src: PC_PDB_2019 (hkStorageSkinnedMeshShape)
class hkStorageSkinnedMeshShape : public hkSkinnedMeshShape
{
public:
    typedef hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant> BoneSetId;

    BoneSetId addBoneSet(const short* boneIndices, int numBones);

    hkArray<short, hkContainerHeapAllocator> m_bonesBuffer;      // 10
    hkArray<BoneSet, hkContainerHeapAllocator> m_boneSets;       // 20
};

// src: PC_PDB_2019 0x141f581a0
hkStorageSkinnedMeshShape::BoneSetId hkStorageSkinnedMeshShape::addBoneSet(const short* boneIndices, int numBones)
{
    const BoneSetId boneSetId((unsigned short)m_boneSets.getSize());
    BoneSet& boneSet = m_boneSets.expandOne();
    boneSet.m_boneBufferOffset = (unsigned short)m_bonesBuffer.getSize();
    boneSet.m_numBones = (unsigned short)numBones;
    m_bonesBuffer.append(boneIndices, numBones);
    return boneSetId;
}
}   // namespace ns_hkStorageSkinnedMeshShape_addBoneSet

// @f4 0x141f58290  Havok/common/base/container/array/hkArrayUtil.inl:15
namespace ns_hkArrayUtil_construct_hkSkinnedMeshShape_BoneSection {
struct BoneSection
{
    uint8_t unk00[0x10];
};

void hkSkinnedMeshShape_BoneSection_ctor(BoneSection* item);

void hkArrayUtil_construct_hkSkinnedMeshShape_BoneSection(BoneSection* t, int n)
{
    if (n <= 0)
        return;

    uint64_t remaining = (uint32_t)n;
    BoneSection* current = t;
    do
    {
        if (current != 0)
            hkSkinnedMeshShape_BoneSection_ctor(current);
        current = (BoneSection*)((uint8_t*)current + 0x10);
        --remaining;
    } while (remaining != 0);
}
}   // namespace ns_hkArrayUtil_construct_hkSkinnedMeshShape_BoneSection

// @f4 0x141f58320  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkSkinnedMeshShape_BoneSection {
// hkArrayUtil_destruct_hkSkinnedMeshShape_BoneSection: destroys a run of 16-byte entries that each hold a reference-counted object pointer, from the last
// to the first, releasing each reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for such entries).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;



// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkSkinnedMeshShape_BoneSection(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArrayUtil::hkArrayUtil_destruct_hkSkinnedMeshShape_BoneSection<Entry>(Entry* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkSkinnedMeshShape_BoneSection

// @f4 0x141f583f0  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hkSkinnedMeshShape {
// src: PC_PDB_2019 0x141f583f0





class hkSkinnedMeshShape { public: struct BoneSetIdDiscriminant {};
struct Part { int m_startVertex; int m_numVertices; int m_startIndex; int m_numIndices; hkHandle<uint16_t, 65535, BoneSetIdDiscriminant> m_boneSetId; uint16_t m_meshSectionIndex; hkVector4f m_boundingSphere; }; };

namespace hkAlgorithm {
template <typename T> class less { public: __forceinline int operator()(const T& a, const T& b) const { return (a < b); } };
template <typename T, typename L> void quickSortRecursive(T* pArr, int d, int h, L cmpLess);
}
typedef bool (*CmpFn_t)(const hkSkinnedMeshShape::Part&, const hkSkinnedMeshShape::Part&);
template <>
void hkAlgorithm::quickSortRecursive<hkSkinnedMeshShape::Part, CmpFn_t>(hkSkinnedMeshShape::Part* pArr, int d, int h, CmpFn_t cmpLess) {
    int i, j;
    __declspec(align(16)) hkSkinnedMeshShape::Part str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) { j++; }
        while (cmpLess(str, pArr[i])) { i--; }
        if (i >= j) {
            if (i != j) {
                hkSkinnedMeshShape::Part* pi = pArr + i;
                hkSkinnedMeshShape::Part* pj = pArr + j;
                __declspec(align(16)) hkSkinnedMeshShape::Part zal;
                zal = *pi; *pi = *pj; *pj = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) { quickSortRecursive(pArr, d, i, cmpLess); }
    if (j < h) { d = j; goto begin; }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkSkinnedMeshShape

// @f4 0x141f58890  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkMeshShape_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141f58890)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkMeshShape_hkContainerHeapAllocator_dtor

// @f4 0x141f588f0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkSkinnedMeshShape_BoneSection_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
inline hkMemoryAllocator& hkContainerHeapAllocator_get() { return hkContainerHeapAllocator_s_alloc; }



struct hkSkinnedMeshShape
{
    struct BoneSection
    {
        hkReferencedObject* m_startBoneIndex;   // 0x00
        int m_numBones;                         // 0x08
        int m_pad;

        ~BoneSection()
        {
            if (m_startBoneIndex)
                m_startBoneIndex->removeReference();
            m_startBoneIndex = 0;
        }
    };
};

template <typename T, typename A>
class hkArray
{
public:
    ~hkArray();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141f588f0
template <>
hkArray<hkSkinnedMeshShape::BoneSection, hkContainerHeapAllocator>::~hkArray()
{
    hkSkinnedMeshShape::BoneSection* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~BoneSection();
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        hkContainerHeapAllocator_get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkSkinnedMeshShape::BoneSection));
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArray_hkSkinnedMeshShape_BoneSection_hkContainerHeapAllocator_dtor

// @f4 0x141f589c0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkSkinnedMeshShape_BoneSet_hkContainerHeapAllocator_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkArray_hkSkinnedMeshShape_BoneSet_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkSkinnedMeshShape_BoneSet_hkContainerHeapAllocator_dtor

// @f4 0x141f58a20  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkSkinnedMeshShape_Part_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f58a20)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkSkinnedMeshShape_Part_hkContainerHeapAllocator_dtor

// @f4 0x141f58ac0
namespace ns_hkStorageSkinnedMeshShape_dtor {
// Reference-counted mesh object: the low half of m_memSizeAndRefCount is the count.
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void firstVirtual();
    virtual void secondVirtual();
    virtual void deleteThisReferencedObject();

    unsigned int m_memSizeAndRefCount; // +8
};

// A bone section owns a reference to the mesh buffer it points at.
struct BoneSection
{
    ~BoneSection()
    {
        hkReferencedObject* mesh = m_meshBuffer;
        if (mesh != nullptr && (unsigned short)(mesh->m_memSizeAndRefCount >> 16) != 0) {
            unsigned int oldCount;
            unsigned int newCount;
            do {
                oldCount = mesh->m_memSizeAndRefCount;
                newCount = (oldCount & 0xffff0000u) | (((oldCount & 0xffffu) - 1u) & 0xffffu);
            } while (!hkAtomic::compareAndSwap<hkUint32>(&mesh->m_memSizeAndRefCount, oldCount, newCount));
            if ((unsigned short)newCount == 0)
                mesh->deleteThisReferencedObject();
        }
        m_meshBuffer = nullptr;
    }

    hkReferencedObject* m_meshBuffer; // +0
    unsigned __int64 m_reserved;  // +8
};

struct BoneSet
{
    unsigned int m_id;
};

struct Part
{
    unsigned __int64 m_data[6];
};

struct hkStorageSkinnedMeshShape
{
    unsigned __int64 m_baseData[2];                              // +0x00
    hkArray<short, hkContainerHeapAllocator> m_bonesBuffer;       // +0x10
    hkArray<BoneSet, hkContainerHeapAllocator> m_boneSets;        // +0x20
    hkArray<BoneSection, hkContainerHeapAllocator> m_boneSections;// +0x30
    hkArray<Part, hkContainerHeapAllocator> m_parts;              // +0x40
    hkStringPtr m_name;                                           // +0x50
};

void hkStringPtr_dtor(hkStringPtr* name);
void hkSkinnedMeshShape_dtor(hkStorageSkinnedMeshShape* shape);

void hkStorageSkinnedMeshShape_dtor(hkStorageSkinnedMeshShape* shape) // src: PC_PDB_2019 0x141f58ac0
{
    hkStringPtr_dtor(&shape->m_name);
    shape->m_parts.clearAndDeallocate();
    shape->m_boneSections.clearAndDeallocate();
    shape->m_boneSets.clearAndDeallocate();
    shape->m_bonesBuffer.clearAndDeallocate();
    hkSkinnedMeshShape_dtor(shape);
}
}   // namespace ns_hkStorageSkinnedMeshShape_dtor

// @f4 0x141f58c40  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.h:26
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkSkinnedMeshShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f58c90  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.h:158
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkStorageSkinnedMeshShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f58cf0  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkMeshShape_operator_assign_hkSkinnedMeshShape {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141f58cf0)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkMeshShape_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkMeshShape_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkMeshShape_operator_assign_hkSkinnedMeshShape

// @f4 0x141f58d90  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkMeshShape_operator_assign_hkSkinnedMeshShape_2 {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f58d90
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkMeshShape_operator_assign_hkSkinnedMeshShape_2

// @f4 0x141f58e20
namespace ns_hkSkinnedMeshShape_BoneSection_operator_assign {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    unsigned short ma; // +0xa
};

struct Object2
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    unsigned short ma; // +0xa
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkSkinnedMeshShape_BoneSection_operator_assign(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        HkAddReference(apArg2->m0);
    }
    if (apArg1->m0 != 0)
    {
        HkRemoveReference(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->ma = apArg2->ma;
    return apArg1;
}
}   // namespace ns_hkSkinnedMeshShape_BoneSection_operator_assign

// @f4 0x141f58f90
namespace ns_hkSkinnedMeshShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkSkinnedMeshShape_dtor(void* self);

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
    hkSkinnedMeshShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkSkinnedMeshShape_scalar_deleting_dtor

// @f4 0x141f58ff0
namespace ns_hkStorageSkinnedMeshShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStorageSkinnedMeshShape_dtor(void* self);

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
    hkStorageSkinnedMeshShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x58 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkStorageSkinnedMeshShape_scalar_deleting_dtor

// @f4 0x141f59050  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkMeshShape_clearAndDeallocate {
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

void hkArrayBase_hkMeshShape_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hkMeshShape_clearAndDeallocate

// @f4 0x141f590b0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSection_clearAndDeallocate {
// _clearAndDeallocate: empties an array of 16-byte entries that each hold a reference-counted object pointer, releasing each
// reference from the last entry to the first, and gives the buffer back to the given allocator unless the array does
// not own it.
// Written after the Havok 2014.1.0 SDK headers (hkArrayBase, hkArrayUtil, hkRefPtr, hkReferencedObject,
// hkMemoryAllocator), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until
// include/ has them.



// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;



// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        int numBytes = getCapacity() * sizeof(T);
        alloc.bufFree(m_data, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArrayBase<Entry>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSection_clearAndDeallocate

// @f4 0x141f59180  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSet_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f59180)


struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSet_clearAndDeallocate

// @f4 0x141f591e0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkSkinnedMeshShape_Part_clearAndDeallocate {
// src: PC_PDB_2019 0x141f591e0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkSkinnedMeshShape_Part_clearAndDeallocate

// @f4 0x141f59290  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSet_expandOne {
struct LocalIntArray;

struct IntArray
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};
void hkArrayUtil_reserveMore(void*,LocalIntArray*,uint32_t);

int32_t* hkArrayBase_hkSkinnedMeshShape_BoneSet_expandOne(IntArray* array, void* alloc)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (LocalIntArray*)array, 4);

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSet_expandOne

// @f4 0x141f59350  Havok/common/base/container/array/hkarray.inl:76
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkMeshShape_reserve(LocalHashTable* table, LocalHashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, key, (HashTable*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x141f593a0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkMeshShape_setSize {
// src: PC_PDB_2019 0x141f593a0


class hkMeshShape;

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
};

struct hkResult
{
	enum Result
	{
		RESULT_OK = 0,
		RESULT_FAILURE = 1
	};

	hkResult(Result r = RESULT_OK) : m_result(r) {}
	hkResult(const hkResult& other) : m_result(other.m_result) {}

	Result m_result;
};

class hkArrayUtil
{
public:
	static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int n, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
	void _setSize(hkMemoryAllocator& alloc, int n);

	int getAllocatedSize() const { return m_capacityAndFlags & 0x3fffffff; }

private:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

template <>
void hkArrayBase<hkMeshShape const*>::_setSize(hkMemoryAllocator& alloc, int n)
{
	const int capacity = getAllocatedSize();
	if (capacity < n)
	{
		int newCapacity = n;
		if (newCapacity < capacity * 2)
			newCapacity = capacity * 2;
		hkArrayUtil::_reserve(alloc, this, newCapacity, sizeof(hkMeshShape const*));
	}
	m_size = n;
}
}   // namespace ns_hkArrayBase_hkMeshShape_setSize

// @f4 0x141f59400  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.h:140
// Empty stub: returns immediately without touching any state.
void hkSkinnedMeshShape_addBoneSection() {
}

// @f4 0x141f59410  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.h:149
uint16_t& hkSkinnedMeshShape_addBoneSet(void* location, uint16_t& value)
{
    value = 0xffff;
    return value;
}

// @f4 0x141f59420  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.h:143
// Empty stub: returns immediately without touching any state.
void hkSkinnedMeshShape_addPart() {
}

// @f4 0x141f59430  Havok/common/base/container/array/hkarray.inl:468
namespace ns_hkArrayBase_hkSkinnedMeshShape_Part_begin {
struct Obj
{
    void* f;
    void* hkArrayBase_hkSkinnedMeshShape_Part_begin();
};

void* Obj::hkArrayBase_hkSkinnedMeshShape_Part_begin()
{
    return f;
}
}   // namespace ns_hkArrayBase_hkSkinnedMeshShape_Part_begin

// @f4 0x141f59440  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkMeshShape_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_hkMeshShape_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_hkMeshShape_clear

// @f4 0x141f59450  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSection_clear {

namespace hkSkinnedMeshShape
{
	struct BoneSection
	{
		hkReferencedObject* m_ptr;
		char m_pad[8];

		~BoneSection()
		{
			if (m_ptr != 0)
				m_ptr->removeReference();
			m_ptr = 0;
		}
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x141f59450
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkSkinnedMeshShape::BoneSection>;
}   // namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSection_clear

// @f4 0x141f59520  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkMeshShape_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141f59520)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkMeshShape_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141f59580  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_BoneSection {
// src: PC_PDB_2019 0x141f59580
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


struct Elem
{
	hkReferencedObject* m_ref;
	char m_tail[8];

	~Elem()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141f59580
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_clearAndDeallocate_BoneSection

// @f4 0x141f59650  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_BoneSet {
// src: PC_PDB_2019 0x140060630 (twin 0x141f59650)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_BoneSet

// @f4 0x141f596b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_Part {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f596b0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_Part

// @f4 0x141f59770  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkSkinnedMeshShape_BoneSet_hkContainerHeapAllocator_expandOne {
struct LocalIntArray
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, LocalIntArray* array, uint32_t allocatorTag);

int32_t* hkArray_hkSkinnedMeshShape_BoneSet_hkContainerHeapAllocator_expandOne(LocalIntArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    int64_t index = (int64_t)(int32_t)array->size;
    int32_t* slot = array->data + index;
    array->size = (int32_t)array->size + 1;
    return slot;
}
}   // namespace ns_hkArray_hkSkinnedMeshShape_BoneSet_hkContainerHeapAllocator_expandOne

// @f4 0x141f59800  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.h:121
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkSkinnedMeshShape_getName();
};

int BGSActionData::hkSkinnedMeshShape_getName() {
    return 0;
}

// @f4 0x141f59810  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSection_getSize {
struct Obj
{
    char pad[8];
    int f;
    int hkArrayBase_hkSkinnedMeshShape_BoneSection_getSize();
};

int Obj::hkArrayBase_hkSkinnedMeshShape_BoneSection_getSize()
{
    return f;
}
}   // namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSection_getSize

// @f4 0x141f59820  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSet_getSize {
struct Obj
{
    char pad[8];
    int f;
    int hkArrayBase_hkSkinnedMeshShape_BoneSet_getSize();
};

int Obj::hkArrayBase_hkSkinnedMeshShape_BoneSet_getSize()
{
    return f;
}
}   // namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSet_getSize

// @f4 0x141f59830  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkSkinnedMeshShape_Part_getSize {
struct Obj
{
    char pad[8];
    int f;
    int hkArrayBase_hkSkinnedMeshShape_Part_getSize();
};

int Obj::hkArrayBase_hkSkinnedMeshShape_Part_getSize()
{
    return f;
}
}   // namespace ns_hkArrayBase_hkSkinnedMeshShape_Part_getSize

// @f4 0x141f59840  Havok/common/base/types/hkhandle.h:78
namespace ns_hkHandle_invalid {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


Object* hkHandle_invalid(Object* apArg1)
{
    apArg1->m0 = 0xffff;
    return apArg1;
}
}   // namespace ns_hkHandle_invalid

// @f4 0x141f59850  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.h:72
namespace ns_hkSkinnedMeshShape_Part_less {
struct Part;
struct Object2;

struct Part
{
    uint8_t pad0[0x10];
    unsigned short m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned short m10; // +0x10
};


bool hkSkinnedMeshShape_Part_less(Object2* pA, Part* pB)
{
    return (pA->m10 < pB->m10);
}
}   // namespace ns_hkSkinnedMeshShape_Part_less

// @f4 0x141f59860  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkSkinnedMeshShape_Part_hkContainerHeapAllocator_pushBack {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkSkinnedMeshShape
{
public:
    __declspec(align(16)) struct Part
    {
        uint8_t m_data[0x30];
    };
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x141f59860
template <>
void hkArray<hkSkinnedMeshShape::Part, hkContainerHeapAllocator>::pushBack(const hkSkinnedMeshShape::Part& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkSkinnedMeshShape::Part));
    }
    new (m_data + m_size) hkSkinnedMeshShape::Part(e);
    ++m_size;
}
}   // namespace ns_hkArray_hkSkinnedMeshShape_Part_hkContainerHeapAllocator_pushBack

// @f4 0x141f598d0  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.h:124
// Empty stub: returns immediately without touching any state.
void hkSkinnedMeshShape_setName() {
}

// @f4 0x141f598e0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkMeshShape_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f598e0
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkMeshShape_hkContainerHeapAllocator_setSize

// @f4 0x141f59940  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.h:146
// Empty stub: returns immediately without touching any state.
void hkSkinnedMeshShape_sortParts() {
}

// @f4 0x141f59950  Havok/common/base/types/hkrefptr.inl:127
namespace ns_hkRefPtr_hkMeshShape_val_hkSkinnedMeshShape {
struct Obj
{
    __int64 f;
    __int64 hkRefPtr_hkMeshShape_val_hkSkinnedMeshShape();
};

__int64 Obj::hkRefPtr_hkMeshShape_val_hkSkinnedMeshShape()
{
    return f;
}
}   // namespace ns_hkRefPtr_hkMeshShape_val_hkSkinnedMeshShape

// @f4 0x141f59960  Havok/common/base/types/hkhandle.h:67
namespace ns_hkHandle_value_hkSkinnedMeshShape {
struct Obj
{
    unsigned short f;
    unsigned short hkHandle_value_hkSkinnedMeshShape();
};

unsigned short Obj::hkHandle_value_hkSkinnedMeshShape()
{
    return f;
}
}   // namespace ns_hkHandle_value_hkSkinnedMeshShape
