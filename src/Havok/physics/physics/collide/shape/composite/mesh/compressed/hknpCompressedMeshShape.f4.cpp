// Functions of Havok/physics/physics/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "shared/hknpSparseCompactMap.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpConstraintIdDiscriminant.h"

// @f4 0x141e13cf0  Havok/physics/physics/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape.cpp:17
namespace ns_hknpCompressedMeshShape_ctor_hknpCompressedMeshShapeCinfo {
extern const float real_3f9c61aa;  // interior-triangle angle threshold

template <class T> struct hkArrayStorage
{
	hkArrayStorage() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hknpCompressedMeshShapeCinfo
{
public:
	uint64_t unk00;                    // 00
	uint32_t m_userData;               // 08
	bool m_mergeCoplanarTriangles;     // 0C
	uint8_t pad0D[3];
	float m_coplanarityTolerance;      // 10
	bool m_flagInteriorTriangles;      // 14
	uint8_t pad15[0xC];
	bool m_optimizeForSpeed;           // 21
};

class hknpCompositeShape
{
public:
	hknpCompositeShape();
	virtual ~hknpCompositeShape();
	uint64_t unk08;          // 08
	uint16_t m_flags;        // 10
	uint16_t pad12;
	uint32_t m_userData;     // 14
	uint8_t unk18[0x48];
};

class hknpCompressedMeshShapeData;
class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
	hknpCompressedMeshShape(const hknpCompressedMeshShapeCinfo& cInfo);
	virtual ~hknpCompressedMeshShape();
	void optimizeForSpeed(bool b);

protected:
	void buildInternalData(const hknpCompressedMeshShapeCinfo& cInfo);
	void mergeCoplanarTriangles(float tolerance);
	void flagInteriorTriangles(float angle);
	void computeRuntimeInfo();

public:
	hknpCompressedMeshShapeData* m_data;                          // 60
	hkArrayStorage<uint32_t> m_array68;    // 68
	int m_int78;                           // 78
	hkArrayStorage<uint32_t> m_array80;    // 80
	int m_int90;                           // 90
};

// src: PC_PDB_2019 0x141e13cf0
hknpCompressedMeshShape::hknpCompressedMeshShape(const hknpCompressedMeshShapeCinfo& cInfo) : m_data(0), m_int78(0), m_int90(0)
{
	m_flags |= 0x200;
	m_userData = cInfo.m_userData;
	buildInternalData(cInfo);
	if (cInfo.m_mergeCoplanarTriangles)
		mergeCoplanarTriangles(cInfo.m_coplanarityTolerance);
	if (cInfo.m_flagInteriorTriangles)
		flagInteriorTriangles(real_3f9c61aa);
	if (cInfo.m_optimizeForSpeed)
		optimizeForSpeed(true);
	computeRuntimeInfo();
}
}   // namespace ns_hknpCompressedMeshShape_ctor_hknpCompressedMeshShapeCinfo

// @f4 0x141e13dc0  Havok/physics/physics/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape.cpp:46
namespace ns_hknpCompressedMeshShape_ctor_hkFinishLoadedObjectFlag {

class hknpShape {
public:
    hknpShape(hkFinishLoadedObjectFlag f);
    virtual ~hknpShape();

    void* m_pad[1];       // +0x08
    short m_flags;        // +0x10
    short m_pad2;         // +0x12
};

class hknpCompositeShape : public hknpShape {
public:
    hknpCompositeShape(hkFinishLoadedObjectFlag f) : hknpShape(f)
    {
        if (f.m_finishing)
            m_flags |= 4;
    }
    virtual ~hknpCompositeShape();
};

class hknpCompressedMeshShape : public hknpCompositeShape {
public:
    hknpCompressedMeshShape(hkFinishLoadedObjectFlag flag);
    virtual ~hknpCompressedMeshShape();

    void computeRuntimeInfo();
};

// src: PC_PDB_2019 0x141e13dc0
hknpCompressedMeshShape::hknpCompressedMeshShape(hkFinishLoadedObjectFlag flag)
    : hknpCompositeShape(flag)
{
    if (flag.m_finishing)
        computeRuntimeInfo();
}
}   // namespace ns_hknpCompressedMeshShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e13e10  Havok/physics/physics/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape.cpp:54
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpCompressedMeshShape_dtor {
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

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSize;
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
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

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



// The base of every physics shape.  src: modding community (Buffout 4 PDB)
class hknpShape : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpShape();
    unsigned char pad10[0x20];
};
// A shape made of child shapes.  src: modding community (Buffout 4 PDB); fields not needed here
class hknpCompositeShape : public hknpShape {
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;    // +30
    unsigned char pad58[0x8];
};
// A bit array.  src: modding community (Havok headers)
class hkBitField {
public:
    hkArray<unsigned int> m_words;    // +00
    int m_numBits;                    // +10
};
class hknpCompressedMeshShapeData : public hkReferencedObject {
};
// A mesh shape stored in compressed form.  src: PC_PDB_2019 0x141e13e10 (class, field names and types)
class hknpCompressedMeshShape : public hknpCompositeShape {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpCompressedMeshShape();

    hknpCompressedMeshShapeData* m_data;    // +60
    hkBitField m_quadIsFlat;                // +68
    hkBitField m_triangleIsInterior;        // +80
    int m_numTriangles;                     // +98
    int m_numConvexShapes;                  // +9C
};

// Releases the mesh data; the members free their memory.  src: PC_PDB_2019 0x141e13e10
hknpCompressedMeshShape::~hknpCompressedMeshShape()
{
    if (m_data) {
        m_data->removeReference();
        m_data = 0;
    }
}
}   // namespace ns_hknpCompressedMeshShape_dtor
#pragma pop_macro("HK_FORCE_INLINE")
