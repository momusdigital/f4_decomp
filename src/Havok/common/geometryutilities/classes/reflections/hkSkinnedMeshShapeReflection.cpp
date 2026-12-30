// Functions of Havok/common/geometryutilities/classes/reflections/hkSkinnedMeshShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include "shared/HkReferencedObject.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141defd40  Havok/common/geometryutilities/classes/reflections/hkSkinnedMeshShapeReflection.cpp:215
extern unsigned char hkSkinnedMeshShapeClass[];

void* hkSkinnedMeshShape_staticClass()
{
    return hkSkinnedMeshShapeClass;
}

// @f4 0x141defd50  Havok/common/geometryutilities/classes/reflections/hkSkinnedMeshShapeReflection.cpp:64
extern unsigned char hkSkinnedMeshShapeBoneSetClass[];

void* hkSkinnedMeshShape_BoneSet_staticClass()
{
    return hkSkinnedMeshShapeBoneSetClass;
}

// @f4 0x141defd60  Havok/common/geometryutilities/classes/reflections/hkSkinnedMeshShapeReflection.cpp:113
extern unsigned char hkSkinnedMeshShapeBoneSectionClass[];

void* hkSkinnedMeshShape_BoneSection_staticClass()
{
    return hkSkinnedMeshShapeBoneSectionClass;
}

// @f4 0x141defd70  Havok/common/geometryutilities/classes/reflections/hkSkinnedMeshShapeReflection.cpp:171
extern unsigned char hkSkinnedMeshShapePartClass[];

void* hkSkinnedMeshShape_Part_staticClass()
{
    return hkSkinnedMeshShapePartClass;
}

// @f4 0x141defd80  Havok/common/geometryutilities/classes/reflections/hkSkinnedMeshShapeReflection.cpp:250
extern unsigned char hkStorageSkinnedMeshShapeClass[];

void* hkStorageSkinnedMeshShape_staticClass()
{
    return hkStorageSkinnedMeshShapeClass;
}

// @f4 0x141defd90  Havok/common/geometryutilities/classes/reflections/hkSkinnedMeshShapeReflection.cpp:71
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkSkinnedMeshShapeBoneSet() {
}

// @f4 0x141defda0  Havok/common/geometryutilities/classes/reflections/hkSkinnedMeshShapeReflection.cpp:120
void hkSkinnedMeshShape_BoneSection_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkSkinnedMeshShapeBoneSection(void* object)
{
    if (object != 0)
        hkSkinnedMeshShape_BoneSection_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141defdc0  Havok/common/geometryutilities/classes/reflections/hkSkinnedMeshShapeReflection.cpp:126
namespace ns_cleanupLoadedObjecthkSkinnedMeshShapeBoneSection {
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
}   // namespace ns_cleanupLoadedObjecthkSkinnedMeshShapeBoneSection

// @f4 0x141defe30  Havok/common/geometryutilities/classes/reflections/hkSkinnedMeshShapeReflection.cpp:178
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkSkinnedMeshShapePart() {
}

// @f4 0x141defe40  Havok/common/geometryutilities/classes/reflections/hkSkinnedMeshShapeReflection.cpp:257
void hkStorageSkinnedMeshShape_ctor(void* object);

void finishLoadedObjecthkStorageSkinnedMeshShape(void* object)
{
    if (object != 0)
        hkStorageSkinnedMeshShape_ctor(object);
}

// @f4 0x141defe60  Havok/common/geometryutilities/classes/reflections/hkSkinnedMeshShapeReflection.cpp:263
namespace ns_cleanupLoadedObjecthkStorageSkinnedMeshShape {
struct hkStorageSkinnedMeshShape;

struct hkStorageSkinnedMeshShape
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkStorageSkinnedMeshShape(hkStorageSkinnedMeshShape* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkStorageSkinnedMeshShape

// @f4 0x141defe70  Havok/common/geometryutilities/classes/reflections/hkSkinnedMeshShapeReflection.cpp:267
namespace ns_getVtablehkStorageSkinnedMeshShape {
// src: PC_PDB_2019 0x141defe70

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkStorageSkinnedMeshShape
{
public:
    hkStorageSkinnedMeshShape(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x60];
};

void* getVtablehkStorageSkinnedMeshShape()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkStorageSkinnedMeshShape u(flag);
    return *(void**)&u;
}
}   // namespace ns_getVtablehkStorageSkinnedMeshShape

// @f4 0x141defe90  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkMeshShape_dtor_hkSkinnedMeshShapeReflection {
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
}   // namespace ns_hkRefPtr_hkMeshShape_dtor_hkSkinnedMeshShapeReflection

// @f4 0x141defef0
namespace ns_hkSkinnedMeshShape_BoneSection_dtor {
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
}   // namespace ns_hkSkinnedMeshShape_BoneSection_dtor

// @f4 0x141deff70  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.h:48
namespace ns_hkSkinnedMeshShape_BoneSection_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkSkinnedMeshShape_BoneSection_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkSkinnedMeshShape_BoneSection_operator_delete

// @f4 0x141deffb0
namespace ns_hkSkinnedMeshShape_BoneSection_scalar_deleting_dtor {
struct BoneSection;
struct Object2;
struct hkMemoryAllocator;

struct BoneSection
{
    void* m_meshBuffer; // +0x0
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(BoneSection*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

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

BoneSection* hkSkinnedMeshShape_BoneSection_scalar_deleting_dtor(BoneSection* apArg1, int apArg2)
{
    if (apArg1->m_meshBuffer != 0)
    {
        HkRemoveReference(apArg1->m_meshBuffer);
    }
    apArg1->m_meshBuffer = 0;
    if ((apArg2 & 1) != 0)
    {
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->blockFree(apArg1, 0x10);
    }
    return apArg1;
}
}   // namespace ns_hkSkinnedMeshShape_BoneSection_scalar_deleting_dtor

// @f4 0x142b05890  Havok/common/geometryutilities/classes/reflections/hkSkinnedMeshShapeReflection.cpp:110
extern unsigned char hkSkinnedMeshShape_BoneSectionClass_Members[];
extern unsigned char hkSkinnedMeshShapeBoneSectionClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkSkinnedMeshShapeBoneSectionClass()
{
    hkClass_ctor(hkSkinnedMeshShapeBoneSectionClass, "hkSkinnedMeshShapeBoneSection", 0, 16, 0, 0, 0, 0, hkSkinnedMeshShape_BoneSectionClass_Members, 3, 0, 0, 0, 1);
}

// @f4 0x142b05900  Havok/common/geometryutilities/classes/reflections/hkSkinnedMeshShapeReflection.cpp:61
extern unsigned char hkSkinnedMeshShape_BoneSetClass_Members[];
extern unsigned char hkSkinnedMeshShapeBoneSetClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkSkinnedMeshShapeBoneSetClass()
{
    hkClass_ctor(hkSkinnedMeshShapeBoneSetClass, "hkSkinnedMeshShapeBoneSet", 0, 4, 0, 0, 0, 0, hkSkinnedMeshShape_BoneSetClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142b05960  Havok/common/geometryutilities/classes/reflections/hkSkinnedMeshShapeReflection.cpp:212
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkSkinnedMeshShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkSkinnedMeshShapeClass()
{
    hkClass_ctor(hkSkinnedMeshShapeClass, "hkSkinnedMeshShape", hkReferencedObjectClass_2, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

// @f4 0x142b059c0  Havok/common/geometryutilities/classes/reflections/hkSkinnedMeshShapeReflection.cpp:168
extern unsigned char hkSkinnedMeshShape_PartClass_Members[];
extern unsigned char hkSkinnedMeshShapePartClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkSkinnedMeshShapePartClass()
{
    hkClass_ctor(hkSkinnedMeshShapePartClass, "hkSkinnedMeshShapePart", 0, 48, 0, 0, 0, 0, hkSkinnedMeshShape_PartClass_Members, 7, 0, 0, 0, 1);
}

// @f4 0x142b05a30  Havok/common/geometryutilities/classes/reflections/hkSkinnedMeshShapeReflection.cpp:247
extern unsigned char hkStorageSkinnedMeshShape_Members[];
extern unsigned char hkSkinnedMeshShapeClass[];
extern unsigned char hkStorageSkinnedMeshShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkStorageSkinnedMeshShapeClass()
{
    hkClass_ctor(hkStorageSkinnedMeshShapeClass, "hkStorageSkinnedMeshShape", hkSkinnedMeshShapeClass, 88, 0, 0, 0, 0, hkStorageSkinnedMeshShape_Members, 5, 0, 0, 0, 1);
}

// @f4 0x142b05aa0  Havok/common/geometryutilities/classes/reflections/hkSkinnedMeshShapeReflection.cpp:289
extern const void* hkStorageSkinnedMeshShapeTypeInfo;
extern const void* hkStorageSkinnedMeshShapeTypeInfo_m_scopedName;
extern void (*hkStorageSkinnedMeshShapeTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkStorageSkinnedMeshShapeTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkStorageSkinnedMeshShapeTypeInfo_m_vtable;
extern unsigned __int64 hkStorageSkinnedMeshShapeTypeInfo_m_size;
extern char str_hkStorageSkinnedMeshShape[];
extern char str_hkStorageSkinnedMeshShape_2[];
void* getVtablehkStorageSkinnedMeshShape();
void finishLoadedObjecthkStorageSkinnedMeshShape();
void cleanupLoadedObjecthkStorageSkinnedMeshShape();

void init_hkStorageSkinnedMeshShapeTypeInfo()
{
	void* pResult = getVtablehkStorageSkinnedMeshShape();
	hkStorageSkinnedMeshShapeTypeInfo = str_hkStorageSkinnedMeshShape;
	hkStorageSkinnedMeshShapeTypeInfo_m_scopedName = str_hkStorageSkinnedMeshShape_2;
	hkStorageSkinnedMeshShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkStorageSkinnedMeshShape;
	hkStorageSkinnedMeshShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkStorageSkinnedMeshShape;
	hkStorageSkinnedMeshShapeTypeInfo_m_vtable = pResult;
	hkStorageSkinnedMeshShapeTypeInfo_m_size = 0x58;
}
