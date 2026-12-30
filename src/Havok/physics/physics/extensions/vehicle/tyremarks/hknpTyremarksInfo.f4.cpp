// Functions of Havok/physics/physics/extensions/vehicle/tyremarks/hknpTyremarksInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f947f0  Havok/physics/physics/extensions/vehicle/tyremarks/hknpTyremarksInfo.cpp:70
namespace ns_hknpTyremarksInfo_ctor_hknpVehicleData {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // hkContainerHeapAllocator::s_alloc






// src: PC_PDB_2019 (hknpVehicleData, reduced)
class hknpVehicleData : public hkReferencedObject
{
public:
    float m_gravity[4];    // 10 hkVector4f
    char m_numWheels;      // 20
};

struct hknpTyremarkPoint;

// src: PC_PDB_2019 (hknpTyremarksWheel)
class hknpTyremarksWheel : public hkReferencedObject
{
public:
    static void* operator new(size_t numBytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes);
    }
    static void operator delete(void* p, size_t numBytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)numBytes);
    }

    hknpTyremarksWheel();

    void setNumPoints(int num_points);

    int m_currentPosition;                                                    // 10
    int m_numPoints;                                                          // 14
    hkArray<hknpTyremarkPoint, hkContainerHeapAllocator> m_tyremarkPoints;    // 18
};

// src: PC_PDB_2019 (hknpTyremarksInfo, Havok/Physics/Physics/Extensions/Vehicle/TyreMarks/hknpTyremarksInfo.cpp)
class hknpTyremarksInfo : public hkReferencedObject
{
public:
    hknpTyremarksInfo(const hknpVehicleData& data, int num_points);
    virtual ~hknpTyremarksInfo();

    float m_minTyremarkEnergy;                                                  // 10
    float m_maxTyremarkEnergy;                                                  // 14
    hkArray<hknpTyremarksWheel*, hkContainerHeapAllocator> m_tyremarksWheel;    // 18
};

// src: PC_PDB_2019 0x141f947f0
// One tyre-mark track per wheel of the vehicle, each holding num_points points.
hknpTyremarksInfo::hknpTyremarksInfo(const hknpVehicleData& data, int num_points)
{
    m_minTyremarkEnergy = 0.0f;
    m_maxTyremarkEnergy = 0.0f;

    m_tyremarksWheel.setSize(data.m_numWheels);

    for (int i = 0; i < m_tyremarksWheel.getSize(); i++) {
        hknpTyremarksWheel* tyremarksWheel = new hknpTyremarksWheel();
        tyremarksWheel->setNumPoints(num_points);
        m_tyremarksWheel[i] = tyremarksWheel;
    }
}
}   // namespace ns_hknpTyremarksInfo_ctor_hknpVehicleData

// @f4 0x141f948f0  Havok/physics/physics/extensions/vehicle/tyremarks/hknpTyremarksInfo.cpp:84
namespace ns_hknpTyremarksInfo_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
    __forceinline ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

class hkBaseObject { public: virtual ~hkBaseObject() {} };
class __declspec(novtable) hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable long m_refCountWord;
        struct { uint16_t m_referenceCount; uint16_t m_memSizeAndFlags; };
    };
};
class hknpTyremarksWheel : public hkReferencedObject {};
class hknpTyremarksInfo : public hkReferencedObject {
public:
    virtual ~hknpTyremarksInfo();
    uint32_t m_minTyremarkEnergy;   // 10
    uint32_t m_maxTyremarkEnergy;   // 14
    hkArray<hknpTyremarksWheel*, hkContainerHeapAllocator> m_tyremarksWheel;   // 18
};

// src: PC_PDB_2019 0x141f948f0
hknpTyremarksInfo::~hknpTyremarksInfo() {
    for (int i = 0; i < m_tyremarksWheel.m_size; i++)
        m_tyremarksWheel.m_data[i]->removeReference();
}
}   // namespace ns_hknpTyremarksInfo_dtor
