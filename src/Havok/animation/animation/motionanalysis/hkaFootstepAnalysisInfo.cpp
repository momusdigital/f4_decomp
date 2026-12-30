// Functions of Havok/animation/animation/motionanalysis/hkaFootstepAnalysisInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkaFootstepAnalysisInfo.h"

// @f4 0x141fa0220  Havok/animation/animation/motionanalysis/hkaFootstepAnalysisInfo.cpp:62
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkaFootstepAnalysisInfo_vftable[];

Object* hkaFootstepAnalysisInfo_ctor(Object* apArg1)
{
    apArg1->m0 = hkaFootstepAnalysisInfo_vftable;
    return apArg1;
}

// @f4 0x141fa0770  Havok/animation/animation/motionanalysis/hkaFootstepAnalysisInfo.cpp:18
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkaFootstepAnalysisInfoContainer_dtor {
#define HK_FORCE_INLINE __forceinline

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes) throw();
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;





// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    template <class T>
    static HK_FORCE_INLINE void destruct(T* t, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
};



// src: PC_PDB_2019 (hkaFootstepAnalysisInfoContainer)
class hkaFootstepAnalysisInfoContainer : public hkReferencedObject
{
public:
    virtual ~hkaFootstepAnalysisInfoContainer() throw();

    hkArray<hkRefPtr<hkaFootstepAnalysisInfo>, hkContainerHeapAllocator> m_previewInfo;   // 10
};

// src: PC_PDB_2019 0x141fa0770
hkaFootstepAnalysisInfoContainer::~hkaFootstepAnalysisInfoContainer() throw()
{
}
}   // namespace ns_hkaFootstepAnalysisInfoContainer_dtor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141fa0ab0  Havok/common/base/container/array/hkarray.inl:552
namespace ns_hkArray_float_hkContainerHeapAllocator_ctor_hkaFootstepAnalysisInfo {
class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    // (Havok declares these HK_FORCE_INLINE.)
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
            new ((t + i)) T;
    }

    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            new ((t + i)) T(tcopy);
    }

    static __forceinline void constructWithCopyPod(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    // Array of n copies of t.
    // src: PC_PDB_2019 0x141fa0ab0
    hkArray(int n, const T& t)
    {
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::constructWithCopyPod(p, size, t);
    }
};

template hkArray<float, hkContainerHeapAllocator>::hkArray(int n, const float& t);
}   // namespace ns_hkArray_float_hkContainerHeapAllocator_ctor_hkaFootstepAnalysisInfo

// @f4 0x141fa0c80  Havok/animation/animation/motionanalysis/hkaFootstepAnalysisInfo.h:26
namespace ns_hkaFootstepAnalysisInfo_operator_new {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkaFootstepAnalysisInfo : public hkReferencedObject {
public:
    static void* operator new(size_t nbytes);
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141fa0c80 (HK_DECLARE_CLASS_ALLOCATOR new)
void* hkaFootstepAnalysisInfo::operator new(size_t nbytes) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkaFootstepAnalysisInfo_operator_new

// @f4 0x141fa0cb0  Havok/animation/animation/motionanalysis/hkaFootstepAnalysisInfo.h:26
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkaFootstepAnalysisInfo_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141fa0d30
namespace ns_hkaFootstepAnalysisInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaFootstepAnalysisInfo_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkaFootstepAnalysisInfo_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkaFootstepAnalysisInfo_scalar_deleting_dtor

// @f4 0x141fa0d90  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkRefPtr_hkaFootstepAnalysisInfo_pushBack {


class hkaFootstepAnalysisInfo : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _pushBack(hkMemoryAllocator& alloc, const T& t);
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArrayBase<hkRefPtr<hkaFootstepAnalysisInfo>>;
}   // namespace ns_hkArrayBase_hkRefPtr_hkaFootstepAnalysisInfo_pushBack

// @f4 0x141fa0e30  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkaFootstepAnalysisInfo {

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr != 0)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void pushBack(const T& t);
};

// src: PC_PDB_2019 0x141fa0e30
template <typename T, typename A>
void hkArray<T, A>::pushBack(const T& e)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = e;
	++m_size;
}

template class hkArray<hkRefPtr<hkaFootstepAnalysisInfo>, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_pushBack_hkaFootstepAnalysisInfo
