// Functions of gamebryo/corelibs/nicollision/NiPick in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiAVObject.h"
#include "NiPointer.h"

// @f4 0x141bdb810  gamebryo/corelibs/nicollision/NiPick.cpp:26
namespace ns_NiPick_ctor {
extern const unsigned char NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_vftable[];
extern const unsigned char NiPick_Results_vftable[];

extern "C" void* NiBSScrapAdapter_AllocateFromBSScrap(unsigned int byteCount);

class NiAVObject
{
public:
    virtual void Release() = 0;
    virtual void DeleteThis() = 0;

    long m_uiRefCount;
};

class NiPointerRoot
{
    NiAVObject* m_pObject;

public:
    NiPointerRoot() : m_pObject(nullptr) {}

    NiPointerRoot& operator=(decltype(nullptr))
    {
        NiAVObject* previous = m_pObject;
        if (previous != nullptr)
        {
            m_pObject = nullptr;
            if (_InterlockedDecrement(&previous->m_uiRefCount) == 0)
                previous->DeleteThis();
        }
        return *this;
    }
};

struct Results
{
    const void* m_vftable;
    void* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
    unsigned int m_uiValidResults;

    Results(unsigned int initialSize, unsigned int growBy);
};

inline Results::Results(unsigned int initialSize, unsigned int growBy)
{
    unsigned int count = (unsigned short)initialSize;
    m_vftable = &NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_vftable;
    m_usMaxSize = (unsigned short)initialSize;
    m_usGrowBy = (unsigned short)growBy;
    m_usSize = 0;
    m_usESize = 0;
    if ((unsigned short)initialSize != 0)
    {
        count = (unsigned short)initialSize;
        m_pBase = NiBSScrapAdapter_AllocateFromBSScrap(count + count + count + count + count + count + count + count);
    }
    else
        m_pBase = nullptr;
    m_uiValidResults = 0;
    m_vftable = &NiPick_Results_vftable;
}

class NiPick
{
    int m_ePickType;
    int m_eSortType;
    int m_eIntersectType;
    int m_eCoordinateType;
    bool m_bFrontOnly;
    bool m_bObserveAppCullFlag;
    unsigned char m_pad0[6];
    NiPointerRoot m_spRoot;
    Results m_pickResults;
    void* m_pLastAddedRecord;
    bool m_bReturnTexture;
    bool m_bReturnNormal;
    bool m_bReturnSmoothNormal;
    bool m_bReturnColor;
    unsigned char m_pad1[4];

public:
    NiPick(unsigned int uiResultsInitialSize, unsigned int uiResultsGrowBy);
};

// src: PC_PDB_2019 0x141bdb810
NiPick::NiPick(unsigned int uiResultsInitialSize, unsigned int uiResultsGrowBy)
    : m_pickResults(uiResultsInitialSize, uiResultsGrowBy)
{
    m_ePickType = 0;
    m_eSortType = 0;
    m_eIntersectType = 1;
    m_eCoordinateType = 1;
    m_bFrontOnly = true;
    m_bObserveAppCullFlag = false;

    m_spRoot = nullptr;

    m_bReturnTexture = false;
    m_bReturnNormal = false;
    m_bReturnSmoothNormal = true;
    m_bReturnColor = false;
    m_pLastAddedRecord = nullptr;
}
}   // namespace ns_NiPick_ctor

// @f4 0x141bdb8c0  gamebryo/corelibs/nicollision/NiPick.cpp:48
namespace ns_NiPick_dtor {
extern "C" void NiPick_Results_dtor(void* self);

struct NiAVObject {
    void** vtable;
    volatile long refCount;
};

struct NiPick {
    uint8_t unk00[0x18];
    NiAVObject* m_spRoot;
};

extern "C" void NiPick_dtor(NiPick* self)
{
    NiPick_Results_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    NiAVObject* p = self->m_spRoot;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            typedef void (*ReleaseFn)(NiAVObject*);
            ReleaseFn fn = reinterpret_cast<ReleaseFn>(p->vtable[1]);
            fn(p);
        }
    }
}
}   // namespace ns_NiPick_dtor

// @f4 0x141bdb900  gamebryo/corelibs/nicollision/NiPick.cpp:59
namespace ns_NiPick_PickObjects {
// src: PC_PDB_2019 0x141bdb900 (symbol map: NiPick::PickObjects, NiCollisionTraversals::FindIntersections,
//      NiPick::Results::SortResults and FindClosest; the NiPick ctor at 0x141bdb810 gives the layout: four enums,
//      the root NiPointer at +0x18 and the Results array at +0x20 with its valid-result count at +0x38;
//      Results::ClearArray(bool) is the header inline whose out-of-line copy is at 0x141bdbfd0)



class NiPick;

namespace NiCollisionTraversals
{
    bool FindIntersections(const NiPoint3& kOrigin, const NiPoint3& kDir, NiPick& kPick, NiAVObject* pkRoot);
}

class NiPick
{
public:
    enum PickType
    {
        FIND_ALL,
        FIND_FIRST
    };

    enum SortType
    {
        SORT,
        NO_SORT
    };

    enum IntersectType
    {
        BOUND_INTERSECT,
        TRIANGLE_INTERSECT
    };

    enum CoordinateType
    {
        MODEL_COORDINATES,
        WORLD_COORDINATES
    };

    class Record
    {
    public:
        ~Record();
        static void operator delete(void* pvMem);
    };

    class Results
    {
    public:
        unsigned int GetSize() const { return m_uiValidResults; }
        void RemoveAll()
        {
            for (unsigned short i = 0; i < m_usSize; i++)
            {
                m_pBase[i] = 0;
            }
            m_usSize = 0;
            m_usESize = 0;
        }

        void ClearArray(bool bDeleteRecords)
        {
            m_uiValidResults = 0;
            if (bDeleteRecords)
            {
                for (int i = 0; i < m_usSize; i++)
                {
                    delete m_pBase[i];
                }
                RemoveAll();
            }
        }

        void SortResults();
        void FindClosest();

        void* m_vtable;                // 00
        Record** m_pBase;              // 08
        unsigned short m_usMaxSize;    // 10
        unsigned short m_usSize;       // 12
        unsigned short m_usESize;      // 14
        unsigned short m_usGrowBy;     // 16
        unsigned int m_uiValidResults; // 18
    };

    bool PickObjects(const NiPoint3& kOrigin, const NiPoint3& kDir, bool bAppend);

    PickType m_ePickType;               // 00
    SortType m_eSortType;               // 04
    IntersectType m_eIntersectType;     // 08
    CoordinateType m_eCoordinateType;   // 0C
    bool m_bFrontOnly;                  // 10
    bool m_bObserveAppCullFlag;         // 11
    NiPointer<NiAVObject> m_spRoot;     // 18
    Results m_kPickResults;             // 20
};

bool NiPick::PickObjects(const NiPoint3& kOrigin, const NiPoint3& kDir, bool bAppend)
{
    if (!bAppend)
    {
        m_kPickResults.ClearArray(false);
    }

    bool bFound = NiCollisionTraversals::FindIntersections(kOrigin, kDir, *this, m_spRoot);
    if (bFound && m_kPickResults.GetSize() > 0)
    {
        if (m_eSortType != NO_SORT && m_eIntersectType != BOUND_INTERSECT && m_kPickResults.GetSize() > 1)
        {
            if (m_ePickType == FIND_ALL)
            {
                m_kPickResults.SortResults();
            }
            else
            {
                m_kPickResults.FindClosest();
            }
        }
        return true;
    }
    return false;
}
}   // namespace ns_NiPick_PickObjects

// @f4 0x141bdb990  gamebryo/corelibs/nicollision/NiPick.cpp:99
namespace ns_NiPick_Results_SortResults {
// src: PC_PDB_2019 0x141bdb990
template <class T> class NiTArray
{
public:
    virtual ~NiTArray();
    T GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    void SetAt(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_usSize)
        {
            m_usSize = (unsigned short)(uiIndex + 1);
            if (element != T(0))
                m_usESize++;
        }
        else
        {
            if (element != T(0))
            {
                if (m_pBase[uiIndex] == T(0))
                    m_usESize++;
            }
            else
            {
                if (m_pBase[uiIndex] != T(0))
                    m_usESize--;
            }
        }
        m_pBase[uiIndex] = element;
    }
    T* m_pBase;              // +0x08
    unsigned short m_usMaxSize; // +0x10
    unsigned short m_usSize;    // +0x12
    unsigned short m_usESize;   // +0x14
    unsigned short m_usGrowBy;  // +0x16
};

template <class T> class NiTScrapArray : public NiTArray<T> {};

class NiPick
{
public:
    class Record
    {
    public:
        char pad00[0x20];
        float m_fDistance; // +0x20
    };

    class Results : public NiTScrapArray<Record*>
    {
    public:
        void SortResults();
        unsigned int m_uiValidResults; // +0x18
    };
};

void NiPick::Results::SortResults()
{
    for (unsigned int i = 0; i < m_uiValidResults; i++)
    {
        Record* pkI = GetAt(i);
        for (unsigned int j = i + 1; j < m_uiValidResults; j++)
        {
            Record* pkJ = GetAt(j);
            if (pkI->m_fDistance > pkJ->m_fDistance)
            {
                SetAt(j, pkI);
                SetAt(i, pkJ);
                pkI = pkJ;
            }
        }
    }
}
}   // namespace ns_NiPick_Results_SortResults

// @f4 0x141bdbb90  gamebryo/corelibs/nimain/NiTArray.inl:19
namespace ns_NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_ctor {
struct NiPickRecordArray {
    const void* const* vtable;
    void** data;
    uint16_t capacity;
    uint16_t firstFreeEntry;
    uint16_t effectiveSize;
    uint16_t growBy;
};

extern const void* const NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_vftable[];

extern "C" void* NiBSScrapAdapter_AllocateFromBSScrap(unsigned int bytes);

// src: PC_PDB_2019 0x141bdbb90
NiPickRecordArray* NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_ctor(NiPickRecordArray* array, unsigned int uiMaxSize, unsigned int uiGrowBy)
{
    array->capacity = static_cast<uint16_t>(uiMaxSize);
    array->vtable = NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_vftable;
    uint32_t zero = 0;
    array->growBy = static_cast<uint16_t>(uiGrowBy);
    array->firstFreeEntry = static_cast<uint16_t>(zero);
    array->effectiveSize = static_cast<uint16_t>(zero);
    if (static_cast<uint16_t>(uiMaxSize)) {
        unsigned int count = static_cast<uint16_t>(uiMaxSize);
        unsigned int bytes = count + count + count + count + count + count + count + count;
        array->data = static_cast<void**>(NiBSScrapAdapter_AllocateFromBSScrap(bytes));
    } else {
        array->data = reinterpret_cast<void**>(zero);
    }
    return array;
}
}   // namespace ns_NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_ctor

// @f4 0x141bdbbe0  gamebryo/corelibs/nimain/NiTArray.inl:478
namespace ns_NiTScrapArray_NiPick_Record_ctor {
// src: RTTI NiTScrapArray<NiPick::Record*>; FNV capacity/growth constructor reference.
class NiPick{public:class Record;};void* NiBSScrapAdapter_AllocateFromBSScrap(unsigned);
template<class T>class NiTScrapHeapInterface{public:static T* Allocate(unsigned count){return (T*)NiBSScrapAdapter_AllocateFromBSScrap(count*sizeof(T));}};
template<class T,class Allocator>class NiTArray{public:virtual ~NiTArray();T* data;unsigned short capacity,size,occupied,growth;NiTArray(unsigned cap,unsigned grow){capacity=(unsigned short)cap;growth=(unsigned short)grow;size=0;occupied=0;if(capacity)data=Allocator::Allocate(capacity);else data=0;}};
template<class T>class NiTScrapArray:public NiTArray<T,NiTScrapHeapInterface<T>>{public:NiTScrapArray(unsigned cap,unsigned grow);virtual ~NiTScrapArray();};
template<class T>NiTScrapArray<T>::NiTScrapArray(unsigned cap,unsigned grow):NiTArray<T,NiTScrapHeapInterface<T>>(cap,grow){}
template NiTScrapArray<NiPick::Record*>::NiTScrapArray(unsigned,unsigned);
}   // namespace ns_NiTScrapArray_NiPick_Record_ctor

// @f4 0x141bdbc50  gamebryo/corelibs/nicollision/NiPick.inl:301
namespace ns_NiPick_Results_ctor {
void* NiBSScrapAdapter_AllocateFromBSScrap(uint32_t size);

template<class T> class NiTScrapHeapInterface {
public:
    static __forceinline T* Allocate(uint32_t count) {
        return static_cast<T*>(NiBSScrapAdapter_AllocateFromBSScrap(count * sizeof(T)));
    }
};

template<class T, class Alloc> class NiTArray {
public:
    __forceinline NiTArray(uint32_t maxSize, uint32_t growBy) : m_usMaxSize(static_cast<uint16_t>(maxSize)), m_usSize(0), m_usESize(0), m_usGrowBy(static_cast<uint16_t>(growBy)) {
        if (m_usMaxSize > 0) {
            m_pBase = Alloc::Allocate(m_usMaxSize);
        } else {
            m_pBase = 0;
        }
    }
    virtual ~NiTArray();

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

class NiPick {
public:
    class Record;

    class Results : public NiTArray<Record*, NiTScrapHeapInterface<Record*> > {
    public:
        __forceinline Results(uint32_t maxSize, uint32_t growBy) : NiTArray<Record*, NiTScrapHeapInterface<Record*> >(maxSize, growBy), m_uiValidResults(0) {}
        virtual ~Results();

        Results* NiPick_Results_ctor(uint32_t maxSize, uint32_t growBy);

        uint32_t m_uiValidResults;
    };
};

// Constructs a pick result array in place.
NiPick::Results* NiPick::Results::NiPick_Results_ctor(uint32_t uiInitialSize, uint32_t uiGrowBy) {
    this->Results::Results(uiInitialSize, uiGrowBy);
    return this;
}
}   // namespace ns_NiPick_Results_ctor

// @f4 0x141bdbcf0
namespace ns_NiPick_Record_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers, at +0 and +0x30; NiPick_Record_dtor releases both, the one at +0x30 first.
struct Record
{
	NiPointer<NiRefObject> m_first;   // 00
	void* m_unk08;                    // 08
	void* m_unk10;                    // 10
	void* m_unk18;                    // 18
	void* m_unk20;                    // 20
	void* m_unk28;                    // 28
	NiPointer<NiRefObject> m_second;  // 30

	void NiPick_Record_dtor();
};

void Record::NiPick_Record_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_NiPick_Record_dtor

// @f4 0x141bdbd40  gamebryo/corelibs/nicollision/NiPick.inl:305
namespace ns_NiPick_Results_dtor {
namespace NiBSScrapAdapter { void DeallocateFromScrap(void *); }
void NiPick_Results_dtor(uint8_t *self);

extern uint8_t NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_vftable;
extern uint8_t NiPick_Results_vftable;

inline uint32_t decref_11(int64_t * v1, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v3 + 8))(v3);
    }
    return count;
}

void NiPick_Results_dtor(uint8_t *self)
{
    int64_t *v1;
    int64_t *v2;
    int64_t *v3;
    uint32_t v4;

    *(uint8_t ***)self = (uint8_t **)(&NiPick_Results_vftable);
    for (v4 = 0; v4 < *(uint16_t *)(self + 0x12); v4 = v4 + 1) {
        v2 = *(int64_t **)((uint64_t)v4 * 8 + *(int64_t *)(self + 8));
        v3 = (int64_t *)v2[6];
        if (v3 != (int64_t *)0x0) {
            v1 = v3 + 1;
            decref_11(v1, v3);
        }
        v2 = (int64_t *)*v2;
        if (v2 != (int64_t *)0x0) {
            v3 = v2 + 1;
            if (_InterlockedDecrement((long *)&*v3) == 0) {
                (*(void (**)(int64_t *))(*v2 + 8))(v2);
            }
        }
        NiBSScrapAdapter::DeallocateFromScrap((void *)(*(uint8_t **)((uint64_t)v4 * 8 + *(int64_t *)(self + 8))));
    }
    *(uint8_t ***)self = (uint8_t **)(&NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_vftable);
    NiBSScrapAdapter::DeallocateFromScrap((void *)(*(uint8_t **)(self + 8)));
    return;
}
}   // namespace ns_NiPick_Results_dtor

// @f4 0x141bdbdf0
namespace ns_NiTArray_scalar_deleting_dtor_NiPick {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_vftable[];
void NiBSScrapAdapter_DeallocateFromScrap(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiTArray_scalar_deleting_dtor_NiPick(void** self, uint32_t flags) {
    self[0] = NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_vftable;
    NiBSScrapAdapter_DeallocateFromScrap(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_NiPick

// @f4 0x141bdbe60
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_vftable[];
void NiBSScrapAdapter_DeallocateFromScrap(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiTScrapArray_NiPick_Record_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_vftable;
    NiBSScrapAdapter_DeallocateFromScrap(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x141bdbed0
namespace ns_NiPick_Record_scalar_deleting_dtor {
struct Record;
struct NiNode;
struct NiAVObject;

struct Record
{
    NiAVObject* m_spObject; // +0x0
    uint8_t pad8[0x28];
    NiNode* m_spProxyParent; // +0x30
};

struct NiNode
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct NiAVObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiPick_Record_scalar_deleting_dtor(Record* apArg1, int apArg2)
{
    if (apArg1->m_spProxyParent != 0)
    {
        NiNode* value = apArg1->m_spProxyParent;
        long count0 = _InterlockedDecrement((long*)&apArg1->m_spProxyParent->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->m_spObject != 0)
    {
        NiAVObject* value2 = apArg1->m_spObject;
        if (_InterlockedDecrement((long*)&apArg1->m_spObject->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiPick_Record_scalar_deleting_dtor

// @f4 0x141bdbf60
namespace ns_NiPick_Results_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace NiPick {
    class Results;
}

void NiPick_Results_dtor(NiPick::Results* object);  // NiPick::Results's destructor

// src: RTTI (slot 0 of NiPick::Results's vtable, .?AVResults@NiPick@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiPick::Results* object, unsigned int flags)
{
    NiPick_Results_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiPick_Results_scalar_deleting_dtor

// @f4 0x141bdbfd0  gamebryo/corelibs/nicollision/NiPick.inl:360
namespace ns_NiPick_Results_ClearArray {
void NiBSScrapAdapter_DeallocateFromScrap(void*);

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Record
{
    NiRefObject* first;
};

struct NiPick
{
    struct Results
    {
        void ClearArray(bool release);
    };
};

void NiPick::Results::ClearArray(bool release)
{
    *(uint32_t*)(this + 0x18) = 0;
    if (!release)
        return;

    for (int i = 0; i < (int)*(uint16_t*)(this + 0x12); ++i)
    {
        Record* record = (*(Record***)(this + 8))[i];

        NiRefObject* first = record->first;
        if (first)
        {
            record->first = 0;
            long count0 = _InterlockedDecrement(&first->refCount);
            if (count0 == 0)
                first->DeleteThis();
        }

        NiRefObject* second = *(NiRefObject**)((uint8_t*)record + 0x30);
        if (second)
        {
            *(NiRefObject**)((uint8_t*)record + 0x30) = 0;
            if (_InterlockedDecrement(&second->refCount) == 0)
                second->DeleteThis();
        }

        record = (*(Record***)(this + 8))[i];

        second = *(NiRefObject**)((uint8_t*)record + 0x30);
        if (second)
        {
            if (_InterlockedDecrement(&second->refCount) == 0)
                second->DeleteThis();
        }

        first = record->first;
        if (first)
        {
            if (_InterlockedDecrement(&first->refCount) == 0)
                first->DeleteThis();
        }

        NiBSScrapAdapter_DeallocateFromScrap((*(Record***)(this + 8))[i]);
    }

    for (uint16_t j = 0; j < *(uint16_t*)(this + 0x12); ++j)
        (*(Record***)(this + 8))[j] = 0;

    *(uint32_t*)(this + 0x12) = 0;
}
}   // namespace ns_NiPick_Results_ClearArray

// @f4 0x141bdc130  gamebryo/corelibs/nicollision/NiPick.inl:192
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_4c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint8_t unknown8[40];
    uint64_t field30;
};

void NiPick_Record_Initialize(ObservedLayout1* typed1, uint64_t pObject)
{
    const uint64_t value131 = typed1->field0;
    if (!(value131 == pObject)) {
        if (!(pObject == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(pObject)->value);
        }
        typed1->field0 = pObject;
        if (!(value131 == 0)) {
            const uint32_t atomicValue381 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
            if (!(atomicValue381 != 0)) {
                const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value131);
                reinterpret_cast<DispatchInterface_2f*>(value131)->Invoke();
            }
        }
    }
    const uint64_t value501 = typed1->field30;
    if (!(value501 == 0)) {
        typed1->field30 = 0;
        const uint32_t atomicValue671 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value501)->value));
        if (!(atomicValue671 != 0)) {
            const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value501);
            reinterpret_cast<DispatchInterface_4c*>(value501)->Invoke();
        }
    }
}

// @f4 0x141bdc1c0  gamebryo/corelibs/nimain/NiTArray.inl:151
// src: FNV sparse NiTArray SetAt reference; concrete template identity unknown.
struct Array{void* vptr;void** data;unsigned short capacity,size,occupied,growth;void NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_SetAt(unsigned,void* const&);};
void Array::NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_SetAt(unsigned index,void* const& element){if(index>=size){size=(unsigned short)(index+1);if(element)++occupied;}else if(element){if(!data[index])++occupied;}else if(data[index])--occupied;data[index]=element;}
