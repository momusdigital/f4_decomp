// Functions of Havok/behavior/behavior/character/hkbCharacterSetup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbAnimationBindingSet.h"
#include "types/hkaMirroredSkeleton.h"
#include "types/hkbSymbolIdMap.h"
#include "types/hkCriticalSection.h"

// @f4 0x141878e90  Havok/behavior/behavior/character/hkbCharacterSetup.cpp:17
namespace ns_hkbCharacterSetup_ctor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index



class hkCriticalSection
{
public:
    hkCriticalSection(int spinCount) throw();
    static void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes); }
    static void operator delete(void*) {}
    char data[0x28];
};



struct hkArrayPtrs
{
    hkArrayPtrs() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkRefPtrSimple
{
    hkRefPtrSimple() : m_pntr(0) {}
    void* m_pntr;
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkbCharacterSetup();
    virtual ~hkbCharacterSetup();
    hkArrayPtrs m_retargetingSkeletonMappers;
    hkRefPtrSimple m_animationSkeleton;
    hkRefPtrSimple m_ragdollToAnimationSkeletonMapper;
    hkRefPtrSimple m_animationToRagdollSkeletonMapper;
    hkRefPtrSimple m_animationBindingSet;
    hkRefPtrSimple m_data;
    hkRefPtrSimple m_unscaledAnimationSkeleton;
    hkRefPtrSimple m_mirroredSkeleton;
    hkRefPtrSimple m_characterPropertyIdMap;
    hkCriticalSection* m_criticalSection;
};

// src: PC_PDB_2019 0x141878e90
hkbCharacterSetup::hkbCharacterSetup()
{
    m_criticalSection = new hkCriticalSection(0);
}
}   // namespace ns_hkbCharacterSetup_ctor

// @f4 0x141878f30  Havok/behavior/behavior/character/hkbCharacterSetup.cpp:22
namespace ns_hkbCharacterSetup_dtor {
extern "C" {
    __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
    __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    extern char hkContainerHeapAllocator_s_alloc[];
}


class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;

    static __forceinline hkMemoryRouter& getInstance() {
        return *reinterpret_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }
};

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkCriticalSection {
public:
    uint8_t m_section[0x28];

    __forceinline ~hkCriticalSection() {
        DeleteCriticalSection(m_section);
    }

    static __forceinline void operator delete(void* p) {
        hkMemoryRouter::getInstance().m_heap->blockFree(p, static_cast<int>(sizeof(hkCriticalSection)));
    }
};




template <class T>
struct hkObjectArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjectArray() {
        T* p = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            p[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkaSkeletonMapper : public hkReferencedObject {};
class hkaSkeleton : public hkReferencedObject {};
class hkbCharacterData : public hkReferencedObject {};

// src: PC_PDB_2019 0x141878f30
class hkbCharacterSetup : public hkReferencedObject {
public:
    virtual ~hkbCharacterSetup();

    hkObjectArray<hkRefPtr<const hkaSkeletonMapper> > m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper;
    hkRefPtr<const hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkRefPtr<hkbCharacterData> m_data;
    hkRefPtr<const hkaSkeleton> m_unscaledAnimationSkeleton;
    hkRefPtr<hkaMirroredSkeleton> m_mirroredSkeleton;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
    hkCriticalSection* m_criticalSection;
};

// src: PC_PDB_2019 0x141878f30
hkbCharacterSetup::~hkbCharacterSetup() {
    delete m_criticalSection;
}
}   // namespace ns_hkbCharacterSetup_dtor

// @f4 0x141879390  Havok/behavior/behavior/character/hkbCharacterSetup.cpp:46
namespace ns_hkbCharacterSetup_getMirroredSkeleton {
// src: PC_PDB_2019 0x141879390

class hkaSkeleton;
class hkaMirroredSkeleton;
class hkbCharacterData;
class hkbMirroredSkeletonInfo;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(hkCriticalSection* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(hkCriticalSection* section);

extern float real_3dcccccd;

class hkaMirroredSkeleton : public hkReferencedObject
{
public:
    hkaMirroredSkeleton(const hkaSkeleton* skeleton);

    void setPartitionPairMap(const short* map, int size);
    void setBonePairMap(const short* map, int size);
    void setAllBoneInvariantsFromReferencePose(const hkQuaternionf& axis, float tolerance);

    short* m_bonePairMap;                              // 0x10
    short* m_partitionPairMap;                         // 0x18
    const hkaSkeleton* m_skeleton;                     // 0x20
    const short* m_parentIndices;                      // 0x28
    int m_numBones;                                    // 0x30
    int m_reserved0;                                   // 0x34
    hkQuaternionf* m_boneInvariants;                   // 0x38
    char m_annotationNameMap[24];                      // 0x40
    const void* m_partitions;                          // 0x58
    short m_numPartitions;                             // 0x60
    short m_reserved1;                                 // 0x62
    int m_reserved2;                                   // 0x64
};

class hkbMirroredSkeletonInfo : public hkReferencedObject
{
public:
    hkQuaternionf m_axisOfMirror;                                    // 0x10
    hkArray<short, hkContainerHeapAllocator> m_bonePairMap;          // 0x20
    hkArray<short, hkContainerHeapAllocator> m_partitionPairMap;     // 0x30
};

class hkbCharacterData : public hkReferencedObject
{
public:
    char m_reserved[0xa8];                             // 0x10 .. 0xb8
    hkbMirroredSkeletonInfo* m_mirroredSkeletonInfo;   // 0xb8
};

class hkaSkeletonMapper;
class hkbSymbolIdMap;
class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkaMirroredSkeleton const* getMirroredSkeleton() const; // src: PC_PDB_2019 0x141879390

    char m_retargetingSkeletonMappers[16];              // 0x10
    const hkaSkeleton* m_animationSkeleton;             // 0x20
    const hkaSkeletonMapper* m_ragdollToAnimationSkeletonMapper;     // 0x28
    const hkaSkeletonMapper* m_animationToRagdollSkeletonMapper;     // 0x30
    hkbAnimationBindingSet* m_animationBindingSet;                        // 0x38
    hkbCharacterData* m_data;                           // 0x40
    const hkaSkeleton* m_unscaledAnimationSkeleton;     // 0x48
    mutable hkRefPtr<hkaMirroredSkeleton> m_mirroredSkeleton; // 0x50
    hkbSymbolIdMap* m_characterPropertyIdMap;                     // 0x58
    hkCriticalSection* m_criticalSection;               // 0x60
};

hkaMirroredSkeleton const* hkbCharacterSetup::getMirroredSkeleton() const
{
    EnterCriticalSection(m_criticalSection);
    if (!m_mirroredSkeleton)
    {
        if (m_data)
        {
            hkbMirroredSkeletonInfo* info = m_data->m_mirroredSkeletonInfo;
            if (info)
            {
                hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
                void* memory = router->heap().blockAlloc(sizeof(hkaMirroredSkeleton));
                hkaMirroredSkeleton* q = new (memory) hkaMirroredSkeleton(m_animationSkeleton);
                m_mirroredSkeleton.setAndDontIncrementRefCount(q);

                q->setPartitionPairMap(info->m_partitionPairMap.begin(), info->m_partitionPairMap.getSize());
                m_mirroredSkeleton->setBonePairMap(info->m_bonePairMap.begin(), info->m_bonePairMap.getSize());

                const hkQuaternionf axis = info->m_axisOfMirror;
                m_mirroredSkeleton->setAllBoneInvariantsFromReferencePose(axis, real_3dcccccd);
            }
        }
    }
    LeaveCriticalSection(m_criticalSection);
    return m_mirroredSkeleton;
}
}   // namespace ns_hkbCharacterSetup_getMirroredSkeleton
