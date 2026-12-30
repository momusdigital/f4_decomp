// Functions of Havok/behavior/utilities/classes/reflections/hkbAssetLoaderReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "hknpCollisionTypes.h"

// @f4 0x1419b3540  Havok/behavior/utilities/utils/hkbAssetLoader.h:68
namespace ns_hkbAssetBundle_ctor {
// src: PC_PDB_2019 0x1419b3540 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};


class hkbAssetBundle : public hkReferencedObject
{
public:
    hkbAssetBundle(hkFinishLoadedObjectFlag);

    uint8_t m_assets[0x10];   // 10 hkArray<hkRefVariant,hkContainerHeapAllocator>
    hkStringPtr m_name;   // 20
    uint8_t m_type[0x8];   // 28 hkEnum<enum hkbAssetBundle::BundleType,signed char>
};

hkbAssetBundle::hkbAssetBundle(hkFinishLoadedObjectFlag f)
    : m_name(f)
{
}
}   // namespace ns_hkbAssetBundle_ctor

// @f4 0x1419b3590  Havok/behavior/utilities/utils/hkbAssetLoader.h:69
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbAssetBundle_dtor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;





// An asset bundle of a behavior project.  src: PC_PDB_2019 0x1419b3590 (class, field names and types)
class hkbAssetBundle : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hkbAssetBundle();

    // src: PC_PDB_2019 (type name); values not needed here
    enum BundleType {};

    hkArray<hkRefVariant> m_assets;                    // +10
    hkStringPtr m_name;                                // +20
    hkEnum<BundleType, signed char> m_type;            // +28
};

// The members release their name and assets.  src: PC_PDB_2019 0x1419b3590
hkbAssetBundle::~hkbAssetBundle()
{
}
}   // namespace ns_hkbAssetBundle_dtor
#pragma pop_macro("HK_FORCE_INLINE")
