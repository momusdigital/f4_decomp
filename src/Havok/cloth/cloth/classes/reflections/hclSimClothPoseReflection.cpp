// Functions of Havok/cloth/cloth/classes/reflections/hclSimClothPoseReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e00b30  Havok/cloth/cloth/classes/reflections/hclSimClothPoseReflection.cpp:71
namespace ns_finishLoadedObjecthclSimClothPose {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hclSimClothPose_vftable[];

void finishLoadedObjecthclSimClothPose(uint64_t p)
{
    if (!(p == 0)) {
        *reinterpret_cast<uint64_t*>((p + 16) - 0x10) = reinterpret_cast<uintptr_t>(hclSimClothPose_vftable);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((p + 16));
    }
}
}   // namespace ns_finishLoadedObjecthclSimClothPose

// @f4 0x141e00b60  Havok/cloth/cloth/classes/reflections/hclSimClothPoseReflection.cpp:77
namespace ns_cleanupLoadedObjecthclSimClothPose {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclSimClothPose;

struct hclSimClothPose
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclSimClothPose(hclSimClothPose* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclSimClothPose

// @f4 0x141e00b70  Havok/cloth/cloth/classes/reflections/hclSimClothPoseReflection.cpp:81
namespace ns_getVtablehclSimClothPose {
extern "C" void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* self, void* a);
extern "C" uint8_t hclSimClothPose_vftable[];

struct Cls {
    void* vftable;
    uint8_t unk08[0x28];
};

extern "C" void* getVtablehclSimClothPose()
{
    Cls u;
    u.vftable = hclSimClothPose_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&u.unk08[8], nullptr);
    return u.vftable;
}
}   // namespace ns_getVtablehclSimClothPose

// @f4 0x141e00ba0  Havok/cloth/cloth/simcloth/hclSimClothPose.h:46
extern void* hclSimClothPose_vftable[];
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* apThis);

void** hclSimClothPose_ctor(void** apThis)
{
	*apThis = hclSimClothPose_vftable;
	hkStringPtr_ctor_hkFinishLoadedObjectFlag(apThis + 2);
	return apThis;
}

// @f4 0x141e00bd0  Havok/cloth/cloth/simcloth/hclSimClothPose.h:29
namespace ns_hclSimClothPose_dtor {
extern const unsigned char hclSimClothPose_vftable[];
extern const unsigned char hkBaseObject_vftable[];
extern unsigned __int64 hkContainerHeapAllocator_s_alloc;
extern "C" void hkStringPtr_dtor(void* name);


// hclSimClothPose  // src: PDB 1.10.155
class hkVector4f;
struct hclSimClothPose
{
    const unsigned char* __vftable;   // 0x00
    unsigned __int64 reserved;        // 0x08
    char* m_name;                     // 0x10
    hkVector4f* m_positionsData;            // 0x18
    int m_positionsSize;              // 0x20
    int m_capacityAndFlags;           // 0x24
};

// hclSimClothPose::~hclSimClothPose  // src: PDB 1.10.155
void hclSimClothPose_dtor(hclSimClothPose* self)
{
    self->__vftable = hclSimClothPose_vftable;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    int capacity = self->m_capacityAndFlags;
    self->m_positionsSize = 0;
    if (capacity >= 0)
    {
        hkMemoryAllocator& allocator = *(hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc;
        allocator.bufFree(self->m_positionsData, (capacity & 0x3FFFFFFF) * 16);
    }
    self->m_positionsData = nullptr;
    self->m_capacityAndFlags = 0x80000000;
    hkStringPtr_dtor(&self->m_name);
    self->__vftable = hkBaseObject_vftable;
}
}   // namespace ns_hclSimClothPose_dtor

// @f4 0x141e00c50  Havok/cloth/cloth/simcloth/hclSimClothPose.h:22
namespace ns_hclSimClothPose_operator_delete {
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
void hclSimClothPose_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclSimClothPose_operator_delete

// @f4 0x141e00ca0
namespace ns_hclSimClothPose_scalar_deleting_dtor {
void hclSimClothPose_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclSimClothPose; REASONED destroys the object and conditionally releases its storage.
void* DeletehclSimClothPose(void* object, uint32_t flags) {
    hclSimClothPose_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 40 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclSimClothPose_scalar_deleting_dtor

// @f4 0x142b0e200  Havok/cloth/cloth/classes/reflections/hclSimClothPoseReflection.cpp:61
extern unsigned char hclSimClothPoseClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hclSimClothPoseClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclSimClothPoseClass()
{
    hkClass_ctor(hclSimClothPoseClass, "hclSimClothPose", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hclSimClothPoseClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142b0e270  Havok/cloth/cloth/classes/reflections/hclSimClothPoseReflection.cpp:103
namespace ns_init_hclSimClothPoseTypeInfo {
void finishLoadedObjecthclSimClothPose(void* object);
void cleanupLoadedObjecthclSimClothPose(void* object);
void* getVtablehclSimClothPose();

struct TypeInfo
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo hclSimClothPoseTypeInfo;

// Registers the Havok type info for hclSimClothPose (src: STRING "hclSimClothPose").
void init_hclSimClothPoseTypeInfo()
{
    void* classInfo = getVtablehclSimClothPose();
    hclSimClothPoseTypeInfo.name = "hclSimClothPose";
    hclSimClothPoseTypeInfo.scopedName = "!hclSimClothPose";
    hclSimClothPoseTypeInfo.finishLoaded = finishLoadedObjecthclSimClothPose;
    hclSimClothPoseTypeInfo.cleanupLoaded = cleanupLoadedObjecthclSimClothPose;
    hclSimClothPoseTypeInfo.classInfo = classInfo;
    hclSimClothPoseTypeInfo.size = 0x28;
}
}   // namespace ns_init_hclSimClothPoseTypeInfo
