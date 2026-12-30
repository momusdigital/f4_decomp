// Functions of Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "hknpCollisionTypes.h"
#include "types/hkMeshTexture.h"

// @f4 0x141f599f0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.cpp:32
// src: PC_PDB_2019 0x141f599f0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkMeshMaterial
{
public:
    virtual ~hkMeshMaterial();

    uint8_t pad08[0x8];
};


class hkMemoryMeshMaterial : public hkMeshMaterial
{
public:
    hkMemoryMeshMaterial(hkFinishLoadedObjectFlag);

    hkStringPtr m_materialName;   // 10
    uint8_t m_textures[0x18];   // 18 hkArray<hkRefPtr<hkMeshTexture>,hkContainerHeapAllocator>
    uint8_t m_diffuseColor[0x10];   // 30 hkVector4f
    uint8_t m_ambientColor[0x10];   // 40 hkVector4f
    uint8_t m_specularColor[0x10];   // 50 hkVector4f
    uint8_t m_emissiveColor[0x10];   // 60 hkVector4f
    unsigned __int64 m_userData;   // 70
    float m_tesselationFactor;   // 78
    float m_displacementAmount;   // 7C
};

hkMemoryMeshMaterial::hkMemoryMeshMaterial(hkFinishLoadedObjectFlag flag)
    : m_materialName(flag)
{
}

// @f4 0x141f59a20  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.cpp:36
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkMemoryMeshMaterial_dtor {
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
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;    // +00
};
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


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};
class hkMeshMaterial : public hkReferencedObject {
};
// A mesh material kept in memory.  src: PC_PDB_2019 0x141f59a20
class hkMemoryMeshMaterial : public hkMeshMaterial {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hkMemoryMeshMaterial();

    hkStringPtr m_materialName;                      // +10
    hkArray<hkRefPtr<hkMeshTexture> > m_textures;    // +18
    hkVector4f m_diffuseColor;                       // +30
    hkVector4f m_ambientColor;                       // +40
    hkVector4f m_specularColor;                      // +50
    hkVector4f m_emissiveColor;                      // +60
    unsigned __int64 m_userData;                     // +70
    float m_tesselationFactor;                       // +78
    float m_displacementAmount;                      // +7C
};

// The members release their textures and name (fields src: PC_PDB_2019).  src: PC_PDB_2019 0x141f59a20
hkMemoryMeshMaterial::~hkMemoryMeshMaterial()
{
}
}   // namespace ns_hkMemoryMeshMaterial_dtor
#pragma pop_macro("HK_FORCE_INLINE")
