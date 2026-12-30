// Functions of Havok/common/scenedata/attributes/hkxAttributeHolder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "havok_base.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "hknpCollisionTypes.h"

// @f4 0x141a87780  Havok/common/scenedata/attributes/hkxAttributeHolder.cpp:14
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkxAttributeHolder_ctor {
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
// One named attribute.  src: PC_PDB_2019 (struct name); layout src: reasoned
struct hkxAttribute {
    uint8_t pad00[0x10];
};
// A named group of attributes.  src: PC_PDB_2019 (struct name)
struct hkxAttributeGroup {
    HK_FORCE_INLINE hkxAttributeGroup(const hkxAttributeGroup& other) { *this = other; }
    // src: PC_PDB_2019 (bound name)
    ~hkxAttributeGroup();
    // src: PC_PDB_2019 (bound name)
    hkxAttributeGroup& operator=(const hkxAttributeGroup& other);
    hkStringPtr m_name;                                         // +00
    hkArray<hkxAttribute, hkContainerHeapAllocator> m_attributes;  // +08
};

// An object that carries attribute groups.  src: PC_PDB_2019 (class name)
class hkxAttributeHolder : public hkReferencedObject {
public:
    // src: PC_PDB_2019 0x141a87780
    hkxAttributeHolder(const hkxAttributeHolder& other);

    hkArray<hkxAttributeGroup, hkContainerHeapAllocator> m_attributeGroups;  // +10
};

// src: PC_PDB_2019 0x141a87780
hkxAttributeHolder::hkxAttributeHolder(const hkxAttributeHolder& other) : hkReferencedObject(other)
{
    m_attributeGroups = other.m_attributeGroups;
}
}   // namespace ns_hkxAttributeHolder_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141a878e0  Havok/common/scenedata/attributes/hkxAttributeHolder.cpp:19
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkxAttributeHolder_dtor {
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






// A named group of attributes.  src: modding community (Buffout 4 PDB); fields not needed here
class hkxAttributeGroup {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkxAttributeGroup();
    unsigned char pad00[0x18];
};
// An object with groups of exported attributes.  src: PC_PDB_2019 0x141a878e0 (class, field name and type)
class hkxAttributeHolder : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hkxAttributeHolder();

    hkArray<hkxAttributeGroup> m_attributeGroups;    // +10
};

// The array destroys the groups.  src: PC_PDB_2019 0x141a878e0
hkxAttributeHolder::~hkxAttributeHolder()
{
}
}   // namespace ns_hkxAttributeHolder_dtor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141a87ad0  Havok/common/scenedata/attributes/hkxAttributeHolder.cpp:44
struct hkxAttribute;

// Havok 2014.1 hkxAttributeGroup.h
struct hkxAttributeGroup
{
	hkRefVariant findAttributeVariantByName(const char* name) const;

	hkStringPtr m_name;
	hkArray<struct hkxAttribute> m_attributes;
};

// Havok 2014.1 hkxAttributeHolder.h
class hkxAttributeHolder : public hkReferencedObject
{
public:
	hkArray<struct hkxAttributeGroup> m_attributeGroups;

	hkRefVariant findAttributeVariantByName(const char* name) const;
};

// src: PC_PDB_2019 0x141a87ad0
hkRefVariant hkxAttributeHolder::findAttributeVariantByName(const char* name) const
{
	if (name)
	{
		for (int i = 0; i < m_attributeGroups.getSize(); i++)
		{
			hkRefVariant var = m_attributeGroups[i].findAttributeVariantByName(name);
			if (var.val())
			{
				return var;
			}
		}
	}

	hkVariant v;
	v.m_object = nullptr;
	v.m_class = nullptr;
	return hkRefVariant(v);
}

// @f4 0x141a87bd0  Havok/common/base/container/array/hkArrayUtil.inl:52
namespace ns_hkArrayUtil_constructWithArray_hkxAttributeGroup {

template <class T> class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkxAttribute;

struct hkxAttributeGroup
{
    hkxAttributeGroup(const hkxAttributeGroup& other) { *this = other; }
    hkxAttributeGroup& operator=(const hkxAttributeGroup& other);
    hkStringPtr m_name;
    hkArray<hkxAttribute> m_attributes;
};

namespace hkTrait { template <int N> struct TraitBool {}; }

class hkArrayUtil
{
public:
    template <class T> static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

template <class T>
void hkArrayUtil::constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) T(tcopy[i]);
}

template void hkArrayUtil::constructWithArray<hkxAttributeGroup>(hkxAttributeGroup*, int, const hkxAttributeGroup*, hkTrait::TraitBool<0>);
}   // namespace ns_hkArrayUtil_constructWithArray_hkxAttributeGroup

// @f4 0x141a87ef0  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkxAttributeGroup_copyFromArray {

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

struct hkxAttributeGroup {
    hkStringPtr m_name;
    hkArrayBase<int32_t> m_attributes;
    __forceinline hkxAttributeGroup(const hkxAttributeGroup& other) { *this = other; }
    ~hkxAttributeGroup();
    hkxAttributeGroup& operator=(const hkxAttributeGroup& other);
};

// src: PC_PDB_2019 0x141a87ef0
template <>
hkArrayBase<hkxAttributeGroup>&
hkArrayBase<hkxAttributeGroup>::copyFromArray(
    hkMemoryAllocator& alloc,
    const hkArrayBase<hkxAttributeGroup>& a,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = a.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(alloc, this, nextCap, sizeof(hkxAttributeGroup));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, a.m_data, common);
    construct(m_data + common, a.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkxAttributeGroup_copyFromArray
