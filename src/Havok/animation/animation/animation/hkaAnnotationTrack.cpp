// Functions of Havok/animation/animation/animation/hkaAnnotationTrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a84440  Havok/animation/animation/animation/hkaAnnotationTrack.cpp:18
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkaAnnotationTrack_ctor_2 {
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
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;



class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
class hkbNode : public hkbBindable {
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
// The annotations of one track of an animation.  src: PC_PDB_2019 (class name)
class hkaAnnotationTrack {
public:
    // One text annotation at a time.  src: PC_PDB_2019 (struct name)
    struct Annotation {
        HK_FORCE_INLINE Annotation(const Annotation& other) : m_time(other.m_time), m_text(other.m_text) {}
        HK_FORCE_INLINE Annotation& operator=(const Annotation& other)
        {
            m_time = other.m_time;
            m_text = other.m_text;
            return *this;
        }
        float m_time;          // +00
        hkStringPtr m_text;    // +08
    };

    // src: PC_PDB_2019 0x141a84440
    hkaAnnotationTrack(const hkaAnnotationTrack& that);

    hkStringPtr m_trackName;                                    // +00
    hkArray<Annotation, hkContainerHeapAllocator> m_annotations;  // +08
};

// src: PC_PDB_2019 0x141a84440
hkaAnnotationTrack::hkaAnnotationTrack(const hkaAnnotationTrack& that) : m_trackName(that.m_trackName)
{
    m_annotations = that.m_annotations;
}
}   // namespace ns_hkaAnnotationTrack_ctor_2
#pragma pop_macro("HK_FORCE_INLINE")
