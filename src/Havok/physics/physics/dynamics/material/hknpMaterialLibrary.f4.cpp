// Functions of Havok/physics/physics/dynamics/material/hknpMaterialLibrary in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "hknpCollisionTypes.h"
#include "havok_base.h"
#include "types/hkSignal0.h"

// @f4 0x1414b1320  Havok/physics/physics/dynamics/material/hknpMaterialLibrary.cpp:20
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpMaterialLibrary_ctor_int {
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

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = bufAlloc(n);
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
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
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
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
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// The storage of Havok's dynamic array.  src: modding community (Havok headers)
template <class T>
class hkArrayBase {
public:
    HK_FORCE_INLINE hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    HK_FORCE_INLINE hkArrayBase(T* buffer, int size, int capacityAndFlags) : m_data(buffer), m_size(size), m_capacityAndFlags(capacityAndFlags) {}
    // Adds n copies of the given elements, growing through the allocator.  src: PC_PDB_2019 (bound name)
    void _append(hkMemoryAllocator& alloc, const T* a, int numElems);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() {}
    // An array over a buffer it does not own.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(T* buffer, int size, int capacity)
        : hkArrayBase<T>(buffer, size, capacity | DONT_DEALLOCATE_FLAG) {}
    // An array of n elements.  src: modding community (Havok headers)
    HK_FORCE_INLINE explicit hkArray(int n)
    {
        int cap = n;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        this->m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        this->m_size = n;
        this->m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        construct(this->m_data, n, typename hkIsPodType<T>::type());
    }
    // An array of n copies of fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(int n, const T& fill)
    {
        int cap = n;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        this->m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        this->m_size = n;
        this->m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        constructWithCopy(this->m_data, n, fill, typename hkIsPodType<T>::type());
    }
    // Default-constructs n elements.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsPod) {}
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T;
    }
    // Grows the storage when needed, at least doubling it.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        this->m_size = n;
    }
    // Grows to n elements, filling the new ones with fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n, const T& fill)
    {
        const int oldSize = this->m_size;
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        this->m_size = n;
        for (int i = oldSize; i < n; i++)
            this->m_data[i] = fill;
    }
    // Adds n elements at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void append(const T* a, int numElems) { this->_append(Allocator::get(), a, numElems); }
    // A copy of another array.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(const hkArray& a) { this->_append(Allocator::get(), a.m_data, a.m_size); }
    // Makes room for n elements, at least doubling the storage.  src: modding community (Havok headers)
    HK_FORCE_INLINE void reserve(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
    }
    // Adds one element at the end and returns it, without constructing it.  src: modding community (Havok headers)
    HK_FORCE_INLINE T& expandOne()
    {
        if (this->m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        return this->m_data[this->m_size++];
    }
    // Adds an element at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (this->m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        this->m_data[this->m_size] = t;
        this->m_size++;
    }
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return this->m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(this->m_data, this->m_size);
        this->m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((this->m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, getCapacity() * (int)sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return this->m_size; }
    HK_FORCE_INLINE T* begin() { return this->m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return this->m_data[i]; }
    HK_FORCE_INLINE T& operator[](int i) { return this->m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(this->m_data + this->m_size, 1, t, typename hkIsPodType<T>::type());
        this->m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }

};

// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr& operator=(const char* s);
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};



// Havok's one-byte bool.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// A list of callbacks.  src: modding community (Buffout 4 PDB)
class hkSignal {
public:
    HK_FORCE_INLINE hkSignal() : m_slots(0) {}
    HK_FORCE_INLINE ~hkSignal() { destroy(); }
    // src: PC_PDB_2019 (bound name)
    void destroy();
    void* m_slots;
};
// A signal whose callbacks take one argument.  src: modding community (Buffout 4 PDB)
template <class P0>
class hkSignal1 : public hkSignal {
};
// An array whose free slots are reused.  src: modding community (Havok headers)
template <class T, class INDEX, int GROWTH, class OPS>
class hkFreeListArray {
public:
    HK_FORCE_INLINE hkFreeListArray() : m_firstFree(-1) {}
    // src: PC_PDB_2019 (bound name)
    void grow(int growBy);
    // Puts a copy of t in the first free slot and gives back its index.  src: modding community (Havok headers)
    HK_FORCE_INLINE INDEX allocate(const T& t)
    {
        if (m_firstFree < 0)
            grow(GROWTH);
        const int index = m_firstFree;
        T& element = m_elements[static_cast<short>(index)];
        m_firstFree = OPS::getNext(element);
        new (&element) T(t);
        INDEX id;
        id.m_value = static_cast<short>(index);
        return id;
    }
    // Destroys the elements in use.  src: modding community (Havok headers)
    HK_FORCE_INLINE ~hkFreeListArray()
    {
        for (int i = 0; i < m_elements.getSize(); i++) {
            if (!OPS::isEmpty(m_elements[i])) {
                m_elements[i].~T();
            }
        }
        m_elements.m_size = 0;
    }
    hkArray<T> m_elements;    // +00
    int m_firstFree;          // +10
};
// String helpers.  src: modding community (Buffout 4 PDB)
class hkString {
public:
    // src: modding community (Buffout 4 PDB)
    static void memSet(void* dst, const int c, int n);
};
// A float in half precision: the top 16 bits of a float.  src: modding community (Havok headers)
class hkHalf {
public:
    // Keeps the top 16 bits; when ROUND is set, scales up by one part in 256 first so the cut rounds.  src: modding community (Havok headers)
    template <bool ROUND>
    HK_FORCE_INLINE void setReal(float r)
    {
        union {
            float f;
            int i;
        } u;
        if (ROUND) {
            u.f = r * (1.0f + 1.0f / 256.0f);
        } else {
            u.f = r;
        }
        m_value = (short)(u.i >> 16);
    }
    HK_FORCE_INLINE hkHalf& operator=(const float& r)
    {
        setReal<false>(r);
        return *this;
    }
    // Sets 1.0.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setOne() { m_value = 0x3f80; }
    short m_value;
};
// A positive float packed into 8 bits.  src: modding community (Buffout 4 PDB)
class hkUFloat8 {
public:
    // src: PC_PDB_2019 (bound name)
    hkUFloat8& operator=(const float& fv);
    unsigned char m_value;
};
// Which collisions a body takes part in.  src: PC_PDB_2019 (type name); fields src: reasoned
struct hknpCollisionFlags {
    unsigned int m_storage;
};
struct hknpSurfaceVelocity;
// How a body's surface behaves in contacts.  src: PC_PDB_2019 0x1414b0880 (class, fields)
class hknpMaterial {
public:
    // What kind of trigger a material makes.  src: PC_PDB_2019 (type name); values src: the preset names
    enum TriggerType {
        TRIGGER_TYPE_NONE,
        TRIGGER_TYPE_BROAD_PHASE,
        TRIGGER_TYPE_NARROW_PHASE,
        TRIGGER_TYPE_CONTACT_SOLVER
    };
    // How two materials' values combine.  src: PC_PDB_2019 (type name); values src: modding community (Havok
    // headers)
    enum CombinePolicy {
        COMBINE_GEOMETRIC_MEAN,
        COMBINE_MIN,
        COMBINE_MAX,
        COMBINE_ARITHMETIC_MEAN
    };
    // How a body's mass changes in contacts.  src: PC_PDB_2019 (type name); values src: reasoned
    enum MassChangerCategory {
        MASS_CHANGER_IGNORE
    };
    // How a free-list array of materials marks and links its free slots.  src: PC_PDB_2019 (type name)
    struct FreeListArrayOperations;
    // src: PC_PDB_2019 (bound name)
    hknpMaterial();

    hkStringPtr m_name;                                                          // +00
    unsigned int m_isExclusive;                                                  // +08
    hknpCollisionFlags m_flags;                                                  // +0C
    hkEnum<TriggerType, unsigned char> m_triggerType;                            // +10
    hkUFloat8 m_triggerManifoldTolerance;                                        // +11
    hkHalf m_dynamicFriction;                                                    // +12
    hkHalf m_staticFriction;                                                     // +14
    hkHalf m_restitution;                                                        // +16
    hkEnum<CombinePolicy, unsigned char> m_frictionCombinePolicy;                // +18
    hkEnum<CombinePolicy, unsigned char> m_restitutionCombinePolicy;             // +19
    hkHalf m_weldingTolerance;                                                   // +1A
    float m_maxContactImpulse;                                                   // +1C
    float m_fractionOfClippedImpulseToApply;                                     // +20
    hkEnum<MassChangerCategory, unsigned char> m_massChangerCategory;            // +24
    hkHalf m_massChangerHeavyObjectFactor;                                       // +26
    hkHalf m_softContactForceFactor;                                             // +28
    hkHalf m_softContactDampFactor;                                              // +2A
    hkUFloat8 m_softContactSeperationVelocity;                                   // +2C
    hknpSurfaceVelocity* m_surfaceVelocity;                                      // +30
    hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;             // +38
    unsigned __int64 m_userData;                                                 // +40
    hkBool m_isShared;                                                           // +48
};

// Free slots of a material array keep the next free index in m_isExclusive and are marked by an all-ones flags
// word.  src: reasoned
struct hknpMaterial::FreeListArrayOperations {
    static HK_FORCE_INLINE bool isEmpty(const hknpMaterial& material) { return material.m_flags.m_storage == 0xffffffff; }
    static HK_FORCE_INLINE int getNext(const hknpMaterial& material) { return (int)material.m_isExclusive; }
};
// The id of a material in a material library.  src: PC_PDB_2019 (type name); values src: the preset names
struct hknpMaterialId {
    // The materials every library starts with.  src: reasoned (from the preset names)
    enum Preset {
        DEFAULT,
        TRIGGER_BROAD_PHASE,
        TRIGGER_NARROW_PHASE,
        TRIGGER_CONTACT_SOLVER,
        NUM_PRESETS
    };
    HK_FORCE_INLINE hknpMaterialId() {}
    unsigned short m_value;
};
class hknpMaterialLibrary;
// The materials of a world, under ids.  src: PC_PDB_2019 0x1414b1320 (class, fields)
class hknpMaterialLibrary : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (type names)
    typedef hkSignal1<hknpMaterialLibrary*> MaterialAddedSignal;
    typedef hkSignal1<hknpMaterialLibrary*> MaterialModifiedSignal;
    typedef hkSignal1<hknpMaterialLibrary*> MaterialRemovedSignal;
    // src: PC_PDB_2019 (bound name)
    hknpMaterialLibrary(int initialCapacity);
    // src: PC_PDB_2019 (bound name)
    hknpMaterialId addEntry(const hknpMaterial& material);

    MaterialAddedSignal m_materialAddedSignal;          // +10
    MaterialModifiedSignal m_materialModifiedSignal;    // +18
    MaterialRemovedSignal m_materialRemovedSignal;      // +20
    hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations> m_entries;    // +28
};

// Makes room for the materials, then adds the preset materials: the default one and the three trigger kinds.
// src: PC_PDB_2019 0x1414b1320
hknpMaterialLibrary::hknpMaterialLibrary(int initialCapacity)
{
    m_entries.grow(initialCapacity);
    for (int i = 0; i < hknpMaterialId::NUM_PRESETS; i++) {
        hknpMaterial material;
        material.m_isExclusive = 1;
        if (i == hknpMaterialId::TRIGGER_BROAD_PHASE) {
            material.m_name = "[Preset] Trigger (broad phase)";
            material.m_triggerType = hknpMaterial::TRIGGER_TYPE_BROAD_PHASE;
            material.m_triggerManifoldTolerance = 3.40282e+38f;
        } else if (i == hknpMaterialId::TRIGGER_NARROW_PHASE) {
            material.m_name = "[Preset] Trigger (narrow phase)";
            material.m_triggerType = hknpMaterial::TRIGGER_TYPE_NARROW_PHASE;
            material.m_triggerManifoldTolerance = 3.40282e+38f;
        } else if (i == hknpMaterialId::TRIGGER_CONTACT_SOLVER) {
            material.m_name = "[Preset] Trigger (contact solver)";
            material.m_triggerType = hknpMaterial::TRIGGER_TYPE_CONTACT_SOLVER;
            material.m_triggerManifoldTolerance = 0.0f;
        }
        addEntry(material);
    }
}
}   // namespace ns_hknpMaterialLibrary_ctor_int
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1414b1680  Havok/physics/physics/dynamics/material/hknpMaterialLibrary.cpp:125
namespace ns_hknpMaterialLibrary_updateEntry {
namespace hkString
{
    int strCmp(const char* a, const char* b);
}



template <class T>
class hkSignal1
{
public:
    void fire(T value);

    void* m_slots;  // 00
};

class hknpMaterial
{
public:
    hknpMaterial(const hknpMaterial& other);
    hknpMaterial& operator=(const hknpMaterial& other);
    void synchronizeFlags();

    hkStringPtr m_name;  // 00
    uint64_t unk08;      // 08
    uint64_t unk10;      // 10
    uint64_t unk18;      // 18
    uint64_t unk20;      // 20
    uint64_t unk28;      // 28
    uint64_t m_surfaceVelocity;      // 30
    uint64_t unk38;      // 38
    uint64_t m_userData;      // 40
    uint64_t unk48;      // 48
};

int hkString_memCmp(const void* a, const void* b, int size);

class hknpMaterialLibrary
{
public:
    void updateEntry(hknpMaterialId id, const hknpMaterial& material);

    void* vtable;                                    // 00
    uint64_t unk08;                                  // 08
    hkSignal1<hknpMaterialId> m_entryAddedSignal;    // 10
    hkSignal1<hknpMaterialId> m_entryModifiedSignal; // 18
    hkSignal1<hknpMaterialId> m_entryRemovedSignal;  // 20
    hknpMaterial* m_entries;                         // 28
};

// src: PC_PDB_2019 0x1414b1680
void hknpMaterialLibrary::updateEntry(hknpMaterialId id, const hknpMaterial& inMaterial)
{
    hknpMaterial material(inMaterial);
    material.synchronizeFlags();

    hknpMaterial& entry = m_entries[id.m_value];
    const char* newName = material.m_name.cString();
    const char* oldName = entry.m_name.cString();
    int nameDiff;
    if (oldName != 0)
    {
        nameDiff = (newName != 0) ? hkString::strCmp(oldName, newName) : 1;
    }
    else
    {
        nameDiff = (newName != 0) ? -1 : 0;
    }

    if (nameDiff != 0 || hkString_memCmp(&entry.unk08, &material.unk08, 0x40) != 0)
    {
        m_entries[id.m_value] = material;
        m_entryModifiedSignal.fire(id);
    }
}
}   // namespace ns_hknpMaterialLibrary_updateEntry

// @f4 0x1414b2160  Havok/common/base/container/freelistarray/hkfreelistarray.inl:87
namespace ns_hkFreeListArray_grow_hknpMaterial {
// Havok: free-list array of physics materials; grow() enlarges the storage and threads the new slots onto the free list.


// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 0x1414d7140
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elementSize);
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void reserveExactly(int n)
    {
        if (getCapacity() < n) {
            hkArrayUtil::_reserve(Allocator::get(), this, n, int(sizeof(T)));
        }
    }

    void expandByUnchecked(int n) { m_size += n; }

    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


// src: Havok (class name)
class hknpMaterial {
public:
    // src: PC_PDB_2019 0x1414b0880
    hknpMaterial();

    // src: Havok (nested type name)
    struct FreeListArrayOperations {
        static void setEmpty(hknpMaterial& material, uint32_t next)
        {
            material.m_maxContactImpulse = -1.0f;
            material.m_isExclusive = next;
        }
    };

    uint64_t m_name_m_stringAndFlag;
    uint32_t m_isExclusive;
    uint32_t m_flags_m_storage;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    float m_maxContactImpulse;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_surfaceVelocity;
    uint64_t unk38;
    uint64_t m_userData;
    uint64_t unk48;
};

// src: Havok (class name)
template <typename ELEMENT, typename INDEX, int GROWTH, typename OPERATIONS>
class hkFreeListArray {
public:
    void grow(int growth);

    hkArray<ELEMENT> m_elements;  // src: Havok
    int m_firstFree;              // src: Havok
};

// src: PC_PDB_2019 0x1414b2160
template <typename ELEMENT, typename INDEX, int GROWTH, typename OPERATIONS>
void hkFreeListArray<ELEMENT, INDEX, GROWTH, OPERATIONS>::grow(int growth)
{
    const int oldCapacity = m_elements.getSize();
    int newCapacity = oldCapacity ? oldCapacity * 2 : 1;
    if (oldCapacity + growth > newCapacity) {
        newCapacity = oldCapacity + growth;
    }
    const int numAdded = newCapacity - oldCapacity;
    m_elements.reserveExactly(newCapacity);
    m_elements.expandByUnchecked(numAdded);

    // Link the new slots into the free list, the last one onto the old head.
    const int lastIndex = newCapacity - 1;
    for (int i = oldCapacity; i <= lastIndex; ++i) {
        ELEMENT* element = &m_elements[INDEX(i).value()];
        const int next = (i < lastIndex) ? i + 1 : m_firstFree;
        new (element) ELEMENT();
        OPERATIONS::setEmpty(*element, next);
    }
    m_firstFree = oldCapacity;
}

template void hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations>::grow(int);
}   // namespace ns_hkFreeListArray_grow_hknpMaterial
