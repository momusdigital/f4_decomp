// Functions of Havok/animation/animation/classes/reflections/hkaSkeletonReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1419b3bc0  Havok/animation/animation/classes/reflections/hkaSkeletonReflection.cpp:179
namespace ns_hkaSkeleton_staticClass {
extern unsigned char hkaSkeletonClass[];

void* hkaSkeleton_staticClass()
{
    return hkaSkeletonClass;
}
}   // namespace ns_hkaSkeleton_staticClass

// @f4 0x1419b3bd0  Havok/animation/animation/classes/reflections/hkaSkeletonReflection.cpp:65
namespace ns_hkaSkeleton_LocalFrameOnBone_staticClass {
extern unsigned char hkaSkeletonLocalFrameOnBoneClass[];

void* hkaSkeleton_LocalFrameOnBone_staticClass()
{
    return hkaSkeletonLocalFrameOnBoneClass;
}
}   // namespace ns_hkaSkeleton_LocalFrameOnBone_staticClass

// @f4 0x1419b3be0  Havok/animation/animation/classes/reflections/hkaSkeletonReflection.cpp:118
namespace ns_hkaSkeleton_Partition_staticClass {
extern unsigned char hkaSkeletonPartitionClass[];

void* hkaSkeleton_Partition_staticClass()
{
    return hkaSkeletonPartitionClass;
}
}   // namespace ns_hkaSkeleton_Partition_staticClass

// @f4 0x1419b3bf0  Havok/animation/animation/classes/reflections/hkaSkeletonReflection.cpp:72
void finishLoadedObjecthkaSkeletonLocalFrameOnBone()
{
}

// @f4 0x1419b3c00  Havok/animation/animation/classes/reflections/hkaSkeletonReflection.cpp:78
namespace ns_cleanupLoadedObjecthkaSkeletonLocalFrameOnBone {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_cleanupLoadedObjecthkaSkeletonLocalFrameOnBone

// @f4 0x1419b3c70  Havok/animation/animation/classes/reflections/hkaSkeletonReflection.cpp:125
namespace ns_finishLoadedObjecthkaSkeletonPartition {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkaSkeletonPartition(void* p)
{
    if (p != 0)
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(p);
}
}   // namespace ns_finishLoadedObjecthkaSkeletonPartition

// @f4 0x1419b3c90  Havok/animation/animation/classes/reflections/hkaSkeletonReflection.cpp:131
void hkStringPtr_dtor();

void cleanupLoadedObjecthkaSkeletonPartition(void)
{
    hkStringPtr_dtor();
    return;
}

// @f4 0x1419b3ca0  Havok/animation/animation/classes/reflections/hkaSkeletonReflection.cpp:186
namespace ns_finishLoadedObjecthkaSkeleton {
extern void* hkaSkeleton_vftable;

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* p);

void finishLoadedObjecthkaSkeleton(void* p)
{
    if (p != 0)
    {
        *(void**)p = &hkaSkeleton_vftable;
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((char*)p + 0x10);
    }
}
}   // namespace ns_finishLoadedObjecthkaSkeleton

// @f4 0x1419b3cd0  Havok/animation/animation/classes/reflections/hkaSkeletonReflection.cpp:192
namespace ns_cleanupLoadedObjecthkaSkeleton {
struct hkaSkeleton;

struct hkaSkeleton
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkaSkeleton(hkaSkeleton* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaSkeleton

// @f4 0x1419b3ce0  Havok/animation/animation/classes/reflections/hkaSkeletonReflection.cpp:196
namespace ns_getVtablehkaSkeleton {
// src: PC_PDB_2019 0x1419b3ce0


class hkStringPtr {
public:
    hkStringPtr(hkFinishLoadedObjectFlag f = hkFinishLoadedObjectFlag());
    void* m_data;
};

class hkaSkeleton {
public:
    virtual void* getClass();
    int m_referenceCount;
    hkStringPtr m_name;
    unsigned char m_unk18[0x70];
};

void* getVtablehkaSkeleton()
{
    hkaSkeleton u;
    return *(void**)&u;
}
}   // namespace ns_getVtablehkaSkeleton

// @f4 0x1419b3dd0  Havok/animation/animation/rig/hkaSkeleton.h:72
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkaSkeleton_Partition_ctor_hkFinishLoadedObjectFlag(void* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(apArg1);
    return apArg1;
}

// @f4 0x142ae4be0  Havok/animation/animation/classes/reflections/hkaSkeletonReflection.cpp:176
namespace ns_init_hkaSkeletonClass {
extern unsigned char hkaSkeletonClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkaSkeletonClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkaSkeletonClass()
{
    hkClass_ctor(hkaSkeletonClass, "hkaSkeleton", hkReferencedObjectClass_2, 136, 0, 0, 0, 0, hkaSkeletonClass_Members, 8, 0, 0, 0, 5);
}
}   // namespace ns_init_hkaSkeletonClass

// @f4 0x142ae4c50  Havok/animation/animation/classes/reflections/hkaSkeletonReflection.cpp:62
namespace ns_init_hkaSkeletonLocalFrameOnBoneClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkaSkeletonLocalFrameOnBoneClass;
extern hkClassMember const hkaSkeleton_LocalFrameOnBoneClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkaSkeletonLocalFrameOnBone"); named like the bound hkClassInit_ siblings
void hkClassInit_hkaSkeletonLocalFrameOnBone()
{
    hkClass_ctor(&hkaSkeletonLocalFrameOnBoneClass, "hkaSkeletonLocalFrameOnBone", 0, 0x10, 0, 0, 0, 0, hkaSkeleton_LocalFrameOnBoneClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkaSkeletonLocalFrameOnBoneClass

// @f4 0x142ae4cb0  Havok/animation/animation/classes/reflections/hkaSkeletonReflection.cpp:115
namespace ns_init_hkaSkeletonPartitionClass {
extern unsigned char hkaSkeleton_PartitionClass_Members[];
extern unsigned char hkaSkeletonPartitionClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkaSkeletonPartitionClass()
{
    hkClass_ctor(hkaSkeletonPartitionClass, "hkaSkeletonPartition", 0, 16, 0, 0, 0, 0, hkaSkeleton_PartitionClass_Members, 3, 0, 0, 0, 1);
}
}   // namespace ns_init_hkaSkeletonPartitionClass

// @f4 0x142ae4d20  Havok/animation/animation/classes/reflections/hkaSkeletonReflection.cpp:218
extern const char* hkaSkeletonTypeInfo;
extern const char* hkaSkeletonTypeInfo_m_scopedName;
extern void* hkaSkeletonTypeInfo_m_finishLoadedObjectFunction;
extern void* hkaSkeletonTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkaSkeletonTypeInfo_m_vtable;
extern unsigned __int64 hkaSkeletonTypeInfo_m_size;
void* getVtablehkaSkeleton();
void finishLoadedObjecthkaSkeleton(void* apObject);
void cleanupLoadedObjecthkaSkeleton(void* apObject);

void init_hkaSkeletonTypeInfo()
{
	void* pType = getVtablehkaSkeleton();
	hkaSkeletonTypeInfo = "hkaSkeleton";
	hkaSkeletonTypeInfo_m_scopedName = "!hkaSkeleton";
	hkaSkeletonTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkaSkeleton;
	hkaSkeletonTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkaSkeleton;
	hkaSkeletonTypeInfo_m_vtable = pType;
	hkaSkeletonTypeInfo_m_size = 0x88;
}
