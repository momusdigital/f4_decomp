// Functions of gamebryo/corelibs/nicollision/NiUnionBV in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/NiBoundingVolume.h"
#include "NiTransform.h"

// @f4 0x141bf1e90  gamebryo/corelibs/nicollision/NiUnionBV.cpp:348
namespace ns_NiUnionBV_CreateFromStream {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t stSize, unsigned int uiAlignment, bool bAligned);
protected:
    static void UpdateInitState(char* pInstance, unsigned int* puiState);
};

void* NiMalloc(size_t stSize);

class NiStream;

class NiMemObject {
public:
    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);
};

template <class T>
class NiTMallocInterface {
public:
    static T* Allocate(unsigned int uiNumElements) { return (T*)NiMalloc(sizeof(T) * uiNumElements); }
};

template <class T, class TAlloc>
class NiTArray : public NiMemObject {
public:
    NiTArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
    {
        m_usMaxSize = (unsigned short)uiMaxSize;
        m_usGrowBy = (unsigned short)uiGrowBy;
        m_usSize = 0;
        m_usESize = 0;
        if (m_usMaxSize > 0)
            m_pBase = TAlloc::Allocate(m_usMaxSize);
        else
            m_pBase = 0;
    }
    virtual ~NiTArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
public:
    NiTPrimitiveArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
        : NiTArray<T, NiTMallocInterface<T> >(uiMaxSize, uiGrowBy) {}
    virtual ~NiTPrimitiveArray();
};

class NiBoundingVolume : public NiMemObject {
public:
    NiBoundingVolume() {}
    virtual void LoadBinary(NiStream& stream);
};

class NiUnionBV : public NiBoundingVolume {
public:
    NiUnionBV() : m_kBoundingVolume(2), m_uiWhichObjectIntersect(0) {}
    virtual void LoadBinary(NiStream& stream);
    static NiBoundingVolume* CreateFromStream(NiStream& stream);

    NiTPrimitiveArray<NiBoundingVolume*> m_kBoundingVolume;
    unsigned int m_uiWhichObjectIntersect;
};

// src: PC_PDB_2019 0x141bf1e90
NiBoundingVolume* NiUnionBV::CreateFromStream(NiStream& stream)
{
    NiUnionBV* pkUnionBV = new NiUnionBV;
    pkUnionBV->LoadBinary(stream);
    return pkUnionBV;
}
}   // namespace ns_NiUnionBV_CreateFromStream

// @f4 0x141bf2060  gamebryo/corelibs/nicollision/NiUnionBV.cpp:23
namespace ns_NiUnionBV_ctor {
void* NiMalloc_uint64(size_t size);

template <class T>
class NiTMallocInterface
{
public:
    static T* Allocate(unsigned int count) { return static_cast<T*>(NiMalloc_uint64(sizeof(T) * count)); }
};

template <class T, class Allocator>
class NiTArray
{
public:
    NiTArray(unsigned short maxSize = 0, unsigned short growBy = 1)
        : m_usMaxSize(maxSize), m_usSize(0), m_usESize(0), m_usGrowBy(growBy)
    {
        if (m_usMaxSize > 0)
            m_pBase = Allocator::Allocate(m_usMaxSize);
        else
            m_pBase = 0;
    }
    virtual ~NiTArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray(unsigned short maxSize = 0, unsigned short growBy = 1)
        : NiTArray<T, NiTMallocInterface<T> >(maxSize, growBy)
    {
    }
    virtual ~NiTPrimitiveArray();
};


// src: RTTI
class NiUnionBV : public NiBoundingVolume
{
public:
    NiUnionBV();
    virtual ~NiUnionBV();

    NiTPrimitiveArray<NiBoundingVolume*> m_kBoundingVolume;
    uint32_t m_uiWhichObjectIntersect;
};

NiUnionBV::NiUnionBV() : m_kBoundingVolume(2, 1)
{
    m_uiWhichObjectIntersect = 0;
}
}   // namespace ns_NiUnionBV_ctor

// @f4 0x141bf2370  gamebryo/corelibs/nicollision/NiUnionBV.cpp:89
namespace ns_NiUnionBV_Create {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

void* NiMalloc(size_t size);

template <class T>
class NiTMallocInterface
{
public:
    static T* Allocate(unsigned int count) { return static_cast<T*>(NiMalloc(sizeof(T) * count)); }
};

// Array field names are reasoned guesses: pItems, usCapacity, usCount, usFilled (non-null slots), usGrowStep.
template <class T, class Allocator>
class NiTArray
{
public:
    NiTArray(unsigned int maxSize, unsigned int growBy)
        : usCapacity(static_cast<unsigned short>(maxSize)), usCount(0), usFilled(0), usGrowStep(static_cast<unsigned short>(growBy))
    {
        pItems = usCapacity ? Allocator::Allocate(usCapacity) : 0;
    }
    virtual ~NiTArray();

    unsigned int GetSize() const { return usCount; }
    T GetAt(unsigned int index) const { return pItems[index]; }
    void SetSize(unsigned int size);
    void SetAt(unsigned int index, const T& element)
    {
        if (index >= usCount)
        {
            usCount = static_cast<unsigned short>(index + 1);
            if (element)
                usFilled++;
        }
        else
        {
            if (element)
            {
                if (!pItems[index])
                    usFilled++;
            }
            else
            {
                if (pItems[index])
                    usFilled--;
            }
        }
        pItems[index] = element;
    }

protected:
    T* pItems;
    unsigned short usCapacity;
    unsigned short usCount;
    unsigned short usFilled;
    unsigned short usGrowStep;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray(unsigned int maxSize = 0, unsigned int growBy = 1)
        : NiTArray<T, NiTMallocInterface<T> >(maxSize, growBy) {}
};


class NiBoundingVolume
{
public:
    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

    virtual ~NiBoundingVolume();
    // Slots 0x08-0x28 are not used here: placeholders.
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual NiBoundingVolume* Create() const = 0;
};

class NiUnionBV : public NiBoundingVolume
{
public:
    NiUnionBV() : m_kBoundingVolume(2, 1), m_uiWhichObjectIntersect(0) {}

    virtual NiBoundingVolume* Create() const;

    NiTPrimitiveArray<NiBoundingVolume*> m_kBoundingVolume;
    unsigned int m_uiWhichObjectIntersect;
};

// src: PC_PDB_2019 0x141bf2370
NiBoundingVolume* NiUnionBV::Create() const
{
    NiUnionBV* pUnion = new NiUnionBV;
    pUnion->m_kBoundingVolume.SetSize(m_kBoundingVolume.GetSize());
    for (unsigned int i = 0; i < m_kBoundingVolume.GetSize(); i++)
        pUnion->m_kBoundingVolume.SetAt(i, m_kBoundingVolume.GetAt(i)->Create());
    return pUnion;
}
}   // namespace ns_NiUnionBV_Create

// @f4 0x141bf2ca0  gamebryo/corelibs/nicollision/NiUnionBV.cpp:29
namespace ns_NiUnionBV_ctor_2 {
// src: FNV NiUnionBV sparse-copy reference; target RTTI NiUnionBV/NiTPrimitiveArray<NiBoundingVolume*>, virtual clone slot and all sparse counter semantics recovered independently.
class NiBoundingVolume{public:virtual void LoadBinary();virtual void SaveBinary();virtual void v2();virtual void Type();virtual void WhichObjectIntersect();virtual void UpdateWorldData();virtual void Create();virtual NiBoundingVolume* Clone();};
template<class T>struct NiTPrimitiveArray{virtual ~NiTPrimitiveArray();T* data;unsigned short capacity,used,size,grow;NiTPrimitiveArray(){capacity=0;used=0;size=0;grow=1;data=0;}void NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_SetSize(unsigned short);void SetAt(unsigned i,T value){if(i>=used){used=(unsigned short)(i+1);if(value)++size;}else if(value){if(!data[i])++size;}else{if(data[i])--size;}data[i]=value;}};
class NiUnionBV:public NiBoundingVolume{public:NiTPrimitiveArray<NiBoundingVolume*> array;NiUnionBV(const NiUnionBV&);};
NiUnionBV::NiUnionBV(const NiUnionBV& kABV){array.NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_SetSize(kABV.array.used);for(unsigned i=0;i<kABV.array.used;++i)if(kABV.array.data[i])array.SetAt(i,kABV.array.data[i]->Clone());}
}   // namespace ns_NiUnionBV_ctor_2
