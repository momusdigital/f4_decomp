// Functions of Havok/behavior/behavior/modifier/handik/hkbHandIkModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "types/hkLocalFrame.h"
#include "types/hkbEventPayload.h"

// @f4 0x141ee1cc0  Havok/behavior/behavior/modifier/handik/hkbHandIkModifier.cpp:30
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbHandIkModifier_ctor_2 {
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
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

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
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int oldSize = m_size;
        const int numAssigned = n > oldSize ? oldSize : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        destruct(m_data + n, oldSize - n);
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    hkStringPtr(const hkStringPtr& strRef);
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr& operator=(const hkStringPtr& string);
    const char* m_stringAndFlag;
};

// Blend curve shapes.  src: PC_PDB_2019 (class name)
class hkbBlendCurveUtils {
public:
    enum BlendCurve { BLEND_CURVE_SMOOTH = 0, BLEND_CURVE_LINEAR = 1, BLEND_CURVE_LINEAR_TO_SMOOTH = 2, BLEND_CURVE_SMOOTH_TO_LINEAR = 3 };
};

// Bends arms so the hands reach their targets.  src: PC_PDB_2019 (class name, field names and types of 0x141ee1cc0); Hand layout src: modding community (Havok headers)
class hkbHandIkModifier : public hkbModifier {
public:
    // One arm.  src: PC_PDB_2019 (struct name)
    struct Hand {
        hkVector4f m_elbowAxisLS;              // +00
        hkVector4f m_backHandNormalLS;         // +10
        hkVector4f m_handOffsetLS;             // +20
        hkVector4f m_handOrienationOffsetLS;   // +30
        float m_maxElbowAngleDegrees;          // +40
        float m_minElbowAngleDegrees;          // +44
        short m_shoulderIndex;                 // +48
        short m_shoulderSiblingIndex;          // +4A
        short m_elbowIndex;                    // +4C
        short m_elbowSiblingIndex;             // +4E
        short m_wristIndex;                    // +50
        hkBool m_enforceEndPosition;           // +52
        hkBool m_enforceEndRotation;           // +53
        hkStringPtr m_localFrameName;          // +58
    };
    struct InternalHandData {
        uint8_t pad00[0x10];
    };

    // src: PC_PDB_2019 0x141ee1cc0
    hkbHandIkModifier(const hkbHandIkModifier& mod);

    hkArray<Hand, hkContainerHeapAllocator> m_hands;                          // +58
    hkEnum<hkbBlendCurveUtils::BlendCurve, signed char> m_fadeInOutCurve;     // +68
    hkArray<InternalHandData, hkContainerHeapAllocator> m_internalHandData;   // +70
};

// src: PC_PDB_2019 0x141ee1cc0
hkbHandIkModifier::hkbHandIkModifier(const hkbHandIkModifier& mod) : hkbModifier(mod)
{
    m_hands = mod.m_hands;
}
}   // namespace ns_hkbHandIkModifier_ctor_2
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ee41a0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkbHandIkModifier_InternalHandData {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;



class RefHolder
{
public:
	hkReferencedObject* m_p;

	~RefHolder()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem
{
	char m_head[0x30];
	hkBaseObject m_object;
	char m_mid[0x10];
	RefHolder m_ref;
	char m_tail[0x30];
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141ee41a0
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~T();
}

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkbHandIkModifier_InternalHandData

// @f4 0x141ee4420  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbHandIkModifier_InternalHandData_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141ee4420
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



class RefHolder
{
public:
	hkReferencedObject* m_p;

	~RefHolder()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem
{
	char m_pad0[0x30];
	hkBaseObject m_obj;
	char m_pad1[0x10];
	RefHolder m_ref;
	char m_pad2[0x30];
};

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x141ee4420
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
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
template hkArrayOut<Elem, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_hkbHandIkModifier_InternalHandData_hkContainerHeapAllocator_dtor

// @f4 0x141ee4590
namespace ns_hkbHandIkModifier_dtor {
// src: PC_PDB_2019 0x141ee4590


extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};




template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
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


class hkbNode : public hkReferencedObject {
public:
    virtual ~hkbNode();
    uint8_t unk10[0x48];
};

struct HandElem96 {
    uint8_t unk00[0x58];
    hkStringPtr m_unk58;
};

struct HandSub30 : public hkBaseObject {
    uint8_t unk08[0x10];
    hkRefPtr<hkReferencedObject> m_unk18;
};

struct HandElem128 {
    uint8_t unk00[0x30];
    HandSub30 m_sub30;
    uint8_t unk50[0x30];
};

class __declspec(novtable) hkbHandIkModifier : public hkbNode {
public:
    virtual ~hkbHandIkModifier();
    hkObjArray<HandElem96> m_unk58;       // +0x58
    uint64_t unk68;                       // +0x68
    hkObjArray<HandElem128> m_unk70;      // +0x70
};

hkbHandIkModifier::~hkbHandIkModifier() {
}
}   // namespace ns_hkbHandIkModifier_dtor

// @f4 0x141ee4c20  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbHandIkModifier_InternalHandData_clearAndDeallocate {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;





namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x141ee4c20
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};






class hkbCharacter;

class hkbHandle : public hkReferencedObject
{
public:
    const hkLocalFrame*          m_frame;
    hkRefPtr<hkReferencedObject> m_rigidBody;
    hkbCharacter*                m_character;
    short                        m_animationBoneIndex;
};

class hkbHandIkModifier
{
public:
    struct InternalHandData
    {
        hkVector4f unk00;
        hkVector4f unk10;
        hkVector4f unk20;
        hkbHandle  m_handle;
        hkVector4f unk60;
        hkVector4f unk70;
    };
};

template void hkArrayBase<hkbHandIkModifier::InternalHandData>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkbHandIkModifier_InternalHandData_clearAndDeallocate

// @f4 0x141ee4f50  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkbHandIkModifier_InternalHandData_clear {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;





namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x141ee4f50
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};






class hkbCharacter;

class hkbHandle : public hkReferencedObject
{
public:
    const hkLocalFrame*          m_frame;
    hkRefPtr<hkReferencedObject> m_rigidBody;
    hkbCharacter*                m_character;
    short                        m_animationBoneIndex;
};

class hkbHandIkModifier
{
public:
    struct InternalHandData
    {
        hkVector4f unk00;
        hkVector4f unk10;
        hkVector4f unk20;
        hkbHandle  m_handle;
        hkVector4f unk60;
        hkVector4f unk70;
    };
};

template void hkArrayBase<hkbHandIkModifier::InternalHandData>::clear();
}   // namespace ns_hkArrayBase_hkbHandIkModifier_InternalHandData_clear

// @f4 0x141ee50b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbHandIkModifier_InternalHandData {
// src: PC_PDB_2019 0x141ee50b0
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



class RefHolder
{
public:
	hkReferencedObject* m_p;

	~RefHolder()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem
{
	char m_pad0[0x30];
	hkBaseObject m_obj;
	char m_pad1[0x10];
	RefHolder m_ref;
	char m_pad2[0x30];
};

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x141ee50b0
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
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
template hkArrayOut<Elem, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_clearAndDeallocate_hkbHandIkModifier_InternalHandData

// @f4 0x141ee5270  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkbHandIkModifier_Hand_copyFromArray {
class hkMemoryAllocator {};


struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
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
};

class hkbHandIkModifier {
public:
    struct __declspec(align(16)) Hand {
        __m128 m_elbowAxisLS;
        __m128 m_backHandNormalLS;
        __m128 m_handOffsetLS;
        __m128 m_handOrienationOffsetLS;
        float m_maxElbowAngleDegrees;
        float m_minElbowAngleDegrees;
        int16_t m_shoulderIndex;
        int16_t m_shoulderSiblingIndex;
        int16_t m_elbowIndex;
        int16_t m_elbowSiblingIndex;
        int16_t m_wristIndex;
        uint8_t m_enforceEndPosition;
        uint8_t m_enforceEndRotation;
        hkStringPtr m_localFrameName;
    };
};

// src: PC_PDB_2019 0x141ee5270
template <>
hkArrayBase<hkbHandIkModifier::Hand>&
hkArrayBase<hkbHandIkModifier::Hand>::copyFromArray(
    hkMemoryAllocator& alloc,
    const hkArrayBase<hkbHandIkModifier::Hand>& a,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = a.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(alloc, this, nextCap, sizeof(hkbHandIkModifier::Hand));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, a.m_data, common);
    construct(m_data + common, a.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkbHandIkModifier_Hand_copyFromArray
