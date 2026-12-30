// Functions of Havok/behavior/behavior/modifier/attribute/hkbAttributeModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"

// @f4 0x141ecbd30  Havok/behavior/behavior/modifier/attribute/hkbAttributeModifier.cpp:17
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbAttributeModifier_ctor {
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
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<bool> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkBool> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<signed char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkQsTransformf> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkVector4f> { typedef hkTypeIsPod type; };


// Sets attributes of the character to values.  src: PC_PDB_2019 (class name)
class hkbAttributeModifier : public hkbModifier {
public:
    // One attribute and its new value.  src: PC_PDB_2019 (struct name)
    struct Assignment {
        int m_attributeIndex;      // +00
        float m_attributeValue;    // +04
    };

    // src: PC_PDB_2019 0x141ecbd30
    hkbAttributeModifier(const hkbAttributeModifier& mod);

    hkArray<Assignment, hkContainerHeapAllocator> m_assignments;  // +58
};

// src: PC_PDB_2019 0x141ecbd30
hkbAttributeModifier::hkbAttributeModifier(const hkbAttributeModifier& mod) : hkbModifier(mod)
{
    m_assignments = mod.m_assignments;
}
}   // namespace ns_hkbAttributeModifier_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ecc200
namespace ns_hkbAttributeModifier_scalar_deleting_dtor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index




extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocatorRef
{
    static hkContainerHeapAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


class hkbNode
{
public:
    virtual ~hkbNode();

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    char pad0c[0x58 - 0xc];
};

struct Assignment
{
    void* data;
};

class __declspec(novtable) hkbAttributeModifier : public hkbNode
{
public:
    void operator delete(void* p, size_t nbytes)
    {
        hkbAttributeModifier* object = static_cast<hkbAttributeModifier*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* hkbAttributeModifier_scalar_deleting_dtor(uint32_t flags);

    hkArray<Assignment> m_assignments;  // 0x58
};

void* hkbAttributeModifier::hkbAttributeModifier_scalar_deleting_dtor(uint32_t flags)
{
    this->hkbAttributeModifier::~hkbAttributeModifier();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hkbAttributeModifier_scalar_deleting_dtor
