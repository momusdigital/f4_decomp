// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include "shared/HeapAlloc.h"
#include "shared/TlsAlloc.h"
#include "shared/hkArr.h"

// @f4 0x141a82af0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:632
namespace ns_hkcdDynamicTree_DynamicStoragePtr_staticClass {
extern unsigned char hkcdDynamicTreeDynamicStoragePtrClass[];

void* hkcdDynamicTree_DynamicStoragePtr_staticClass()
{
    return hkcdDynamicTreeDynamicStoragePtrClass;
}
}   // namespace ns_hkcdDynamicTree_DynamicStoragePtr_staticClass

// @f4 0x141a82b00  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:534
namespace ns_hkcdDynamicTree_DynamicStorage32_staticClass {
extern unsigned char hkcdDynamicTreeDynamicStorage32Class[];

void* hkcdDynamicTree_DynamicStorage32_staticClass()
{
    return hkcdDynamicTreeDynamicStorage32Class;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage32_staticClass

// @f4 0x141a82b10  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:485
namespace ns_hkcdDynamicTree_DynamicStorage16_staticClass {
extern unsigned char hkcdDynamicTreeDynamicStorage16Class[];

void* hkcdDynamicTree_DynamicStorage16_staticClass()
{
    return hkcdDynamicTreeDynamicStorage16Class;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage16_staticClass

// @f4 0x141a82b20  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:583
extern unsigned char hkcdDynamicTreeDynamicStorageInt16Class[];

void* hkcdDynamicTree_DynamicStorageInt16_staticClass()
{
    return hkcdDynamicTreeDynamicStorageInt16Class;
}

// @f4 0x141a82b30  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:80
void finishLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodec32()
{
}

// @f4 0x141a82b40  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:86
namespace ns_cleanupLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodec32 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a82b40)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_cleanupLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodec32

// @f4 0x141a82bb0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:130
void finishLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16()
{
}

// @f4 0x141a82bc0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:136
namespace ns_cleanupLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a82bc0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_cleanupLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16

// @f4 0x141a82c30  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:180
// Reflection storage wrapper whose load-finish hook has no reflection data of
// its own, so the virtual function body is empty.
class hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUint {
public:
    virtual void finishLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUint();
};

// src: PC_PDB_2019 0x141a82c30
void hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUint::finishLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUint() {}

// @f4 0x141a82c40  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:186
namespace ns_cleanupLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUint {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a82c40)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_cleanupLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUint

// @f4 0x141a82cb0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:230
namespace ns_finishLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlong {
// Reflection base object whose load-completion hook needs no work.
class hkBaseObject {
public:
    virtual void finishLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlong();
};

// src: PC_PDB_2019 0x141a82cb0
void hkBaseObject::finishLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlong() {}
}   // namespace ns_finishLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlong

// @f4 0x141a82cc0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:236
namespace ns_cleanupLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlong {
// src: PC_PDB_2019 0x140060630 (twin 0x141a82cc0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_cleanupLoadedObjecthkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlong

// @f4 0x141a82d30  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:284
// src: PC_PDB_2019 0x141a82d30
void finishLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32(void* p, bool finishing)
{
    (void)p;
    (void)finishing;
}

// @f4 0x141a82d40  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:290
namespace ns_cleanupLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a82d40)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_cleanupLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32

// @f4 0x141a82db0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:337
namespace ns_finishLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16 {
// src: PC_PDB_2019 0x141a82db0
class hkBaseObject {
public:
    virtual void finishLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16();
};

void hkBaseObject::finishLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16() {}
}   // namespace ns_finishLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16

// @f4 0x141a82dc0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:343
namespace ns_cleanupLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a82dc0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_cleanupLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16

// @f4 0x141a82e30  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:390
// src: PC_PDB_2019 0x141a82e30
// Reflection finishing pass for the dynamic tree storage (anisotropic metric,
// raw uint codec): the storage needs no end-of-load work, so the hook is empty.
void finishLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUint(void *p, bool finishing) { }

// @f4 0x141a82e40  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:396
namespace ns_cleanupLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUint {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a82e40)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_cleanupLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUint

// @f4 0x141a82eb0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:443
// src: PC_PDB_2019 0x141a82eb0
void finishLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlong(void*, int) {}

// @f4 0x141a82ec0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:449
namespace ns_cleanupLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlong {
// src: PC_PDB_2019 0x140060630 (twin 0x141a82ec0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_cleanupLoadedObjecthkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlong

// @f4 0x141a82f30  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:492
// src: PC_PDB_2019 0x141a82f30
void finishLoadedObjecthkcdDynamicTreeDynamicStorage16(void*, int) {}

// @f4 0x141a82f40  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:498
namespace ns_cleanupLoadedObjecthkcdDynamicTreeDynamicStorage16 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a82f40)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_cleanupLoadedObjecthkcdDynamicTreeDynamicStorage16

// @f4 0x141a82fb0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:541
// finishLoadedObject reflection hook for the dynamic-tree storage type.
// src: PC_PDB_2019 0x141a82fb0
void finishLoadedObjecthkcdDynamicTreeDynamicStorage32() {}

// @f4 0x141a82fc0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:547
namespace ns_cleanupLoadedObjecthkcdDynamicTreeDynamicStorage32 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a82fc0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_cleanupLoadedObjecthkcdDynamicTreeDynamicStorage32

// @f4 0x141a83030  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:590
// src: PC_PDB_2019 0x141a83030
class FinishLoadedObjectStorageReflector {
public:
	virtual void finishLoadedObjecthkcdDynamicTreeDynamicStorageInt16();
};

void FinishLoadedObjectStorageReflector::finishLoadedObjecthkcdDynamicTreeDynamicStorageInt16() {}

// @f4 0x141a83040  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:596
namespace ns_cleanupLoadedObjecthkcdDynamicTreeDynamicStorageInt16 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a83040)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_cleanupLoadedObjecthkcdDynamicTreeDynamicStorageInt16

// @f4 0x141a830b0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:639
void finishLoadedObjecthkcdDynamicTreeDynamicStoragePtr()
{
}

// @f4 0x141a830c0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:645
namespace ns_cleanupLoadedObjecthkcdDynamicTreeDynamicStoragePtr {
// src: PC_PDB_2019 0x140060630 (twin 0x141a830c0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_cleanupLoadedObjecthkcdDynamicTreeDynamicStoragePtr

// @f4 0x141a831e0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:241
namespace ns_hkcdDynamicTree_DefaultDynamicStorage_operator_delete_Codec32 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DefaultDynamicStorage_operator_delete_Codec32(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkcdDynamicTree_DefaultDynamicStorage_operator_delete_Codec32

// @f4 0x141a83220  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:241
namespace ns_hkcdDynamicTree_DefaultDynamicStorage_operator_delete_CodecInt16 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DefaultDynamicStorage_operator_delete_CodecInt16(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkcdDynamicTree_DefaultDynamicStorage_operator_delete_CodecInt16

// @f4 0x141a83260  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:241
namespace ns_hkcdDynamicTree_DefaultDynamicStorage_operator_delete_CodecRawUint {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DefaultDynamicStorage_operator_delete_CodecRawUint(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkcdDynamicTree_DefaultDynamicStorage_operator_delete_CodecRawUint

// @f4 0x141a832a0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:241
namespace ns_hkcdDynamicTree_DefaultDynamicStorage_operator_delete_CodecRawUlong {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DefaultDynamicStorage_operator_delete_CodecRawUlong(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkcdDynamicTree_DefaultDynamicStorage_operator_delete_CodecRawUlong

// @f4 0x141a832e0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:133
namespace ns_hkcdDynamicTree_DynamicStorage_operator_delete_Codec32 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DynamicStorage_operator_delete_Codec32(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_operator_delete_Codec32

// @f4 0x141a83320  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:133
namespace ns_hkcdDynamicTree_DynamicStorage_operator_delete_CodecInt16 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DynamicStorage_operator_delete_CodecInt16(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_operator_delete_CodecInt16

// @f4 0x141a83360  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:133
namespace ns_hkcdDynamicTree_DynamicStorage_operator_delete_CodecRawUint {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DynamicStorage_operator_delete_CodecRawUint(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_operator_delete_CodecRawUint

// @f4 0x141a833a0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:133
namespace ns_hkcdDynamicTree_DynamicStorage_operator_delete_CodecRawUlong {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DynamicStorage_operator_delete_CodecRawUlong(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_operator_delete_CodecRawUlong

// @f4 0x141a833e0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:268
namespace ns_hkcdDynamicTree_DynamicStorage16_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DynamicStorage16_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage16_operator_delete

// @f4 0x141a83420  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:259
namespace ns_hkcdDynamicTree_DynamicStorage32_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DynamicStorage32_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage32_operator_delete

// @f4 0x141a83460  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:277
namespace ns_hkcdDynamicTree_DynamicStorageInt16_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DynamicStorageInt16_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkcdDynamicTree_DynamicStorageInt16_operator_delete

// @f4 0x141a834a0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:250
namespace ns_hkcdDynamicTree_DynamicStoragePtr_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdDynamicTree_DynamicStoragePtr_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkcdDynamicTree_DynamicStoragePtr_operator_delete

// @f4 0x141a834e0
namespace ns_hkcdDynamicTree_DefaultDynamicStorage_scalar_deleting_dtor_Codec32 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_DefaultDynamicStorage_scalar_deleting_dtor_Codec32

// @f4 0x141a83560
namespace ns_hkcdDynamicTree_DefaultDynamicStorage_scalar_deleting_dtor_CodecInt16 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_DefaultDynamicStorage_scalar_deleting_dtor_CodecInt16

// @f4 0x141a835e0
namespace ns_hkcdDynamicTree_DefaultDynamicStorage_scalar_deleting_dtor_CodecRawUint {
struct Object;
struct hkMemoryAllocator;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* hkcdDynamicTree_DefaultDynamicStorage_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    int value = apArg1->mc;
    apArg1->m8 = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m0, ((value & 0x3fffffff) + (value & 0x3fffffff) * 2) * 0x10);
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
    if ((apArg2 & 1) != 0)
    {
        Object3* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->blockFree(apArg1, 0x18);
    }
    return apArg1;
}
}   // namespace ns_hkcdDynamicTree_DefaultDynamicStorage_scalar_deleting_dtor_CodecRawUint

// @f4 0x141a83660
namespace ns_hkcdDynamicTree_DefaultDynamicStorage_scalar_deleting_dtor_CodecRawUlong {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(64)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_DefaultDynamicStorage_scalar_deleting_dtor_CodecRawUlong

// @f4 0x141a836e0
namespace ns_hkcdDynamicTree_DynamicStorage_scalar_deleting_dtor_Codec32 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_scalar_deleting_dtor_Codec32

// @f4 0x141a83760
namespace ns_hkcdDynamicTree_DynamicStorage_scalar_deleting_dtor_CodecInt16 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_scalar_deleting_dtor_CodecInt16

// @f4 0x141a837e0
namespace ns_hkcdDynamicTree_DynamicStorage_scalar_deleting_dtor_CodecRawUint {
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>::`scalar deleting destructor'  // src: PC_PDB_2019 0x141a837e0

// hkContainerHeapAllocator::s_alloc: the fifth vtable entry frees a block.
struct AllocatorVTable
{
    void (*unknown00)();
    void (*unknown08)();
    void (*unknown10)();
    void (*unknown18)();
    void (*bufFree)(void* allocator, void* block, uint32_t byteCount);
};
struct HeapAllocator
{
    AllocatorVTable* vtable;
};
extern HeapAllocator hkContainerHeapAllocator_s_alloc;  // hkContainerHeapAllocator::s_alloc

// Havok memory-router allocator interface.
struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
    void (__fastcall* deallocate)(void* allocator, void* p, unsigned __int64 size);
};
struct Allocator
{
    AllocatorVtable* vtable;
};

extern unsigned hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter.m_slotID
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> // src: PDB 1.10.155
struct DynamicStorage
{
    void* m_data;             // 0x00
    int m_size;               // 0x08
    int m_capacityAndFlags;   // 0x0c
    unsigned int m_firstFree; // 0x10
};

// Clears the node array, frees its storage, then frees the object itself when asked.
DynamicStorage* hkcdDynamicTree_DynamicStorage_scalar_deleting_dtor(DynamicStorage* self, unsigned int flags)
{
    int capacityAndFlags = self->m_capacityAndFlags;
    self->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        hkContainerHeapAllocator_s_alloc.vtable->bufFree(&hkContainerHeapAllocator_s_alloc, self->m_data,
            48 * (capacityAndFlags & 0x3fffffff));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = (int)0x80000000;

    if ((flags & 1) != 0)
    {
        Allocator** router = (Allocator**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, self, 24);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_scalar_deleting_dtor_CodecRawUint

// @f4 0x141a83860
namespace ns_hkcdDynamicTree_DynamicStorage_scalar_deleting_dtor_CodecRawUlong {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(64)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_scalar_deleting_dtor_CodecRawUlong

// @f4 0x141a838e0
namespace ns_hkcdDynamicTree_DynamicStorage16_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage16_scalar_deleting_dtor

// @f4 0x141a83960
namespace ns_hkcdDynamicTree_DynamicStorage32_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct DynamicStorage32;
struct hkMemoryAllocator;
struct Object3;
struct Object4;

struct DynamicStorage32
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void* bufFree(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void* blockFree(DynamicStorage32*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

// src: PC_PDB_2019 0x141a83960 (hkcdDynamicTree::DynamicStorage32 scalar deleting destructor)
DynamicStorage32* DynamicStorage32_ScalarDeletingDestructor(DynamicStorage32* self, int flags)
{
    int value = self->mc;
    self->m8 = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(self->m0, ((value & 0x3fffffff) + (value & 0x3fffffff) * 2) * 0x10);
    }
    self->m0 = 0;
    self->mc = 0x80000000;
    if ((flags & 1) != 0)
    {
        Object3* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->blockFree(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage32_scalar_deleting_dtor

// @f4 0x141a839e0
namespace ns_hkcdDynamicTree_DynamicStorageInt16_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorageInt16_scalar_deleting_dtor

// @f4 0x141a83a60
namespace ns_hkcdDynamicTree_DynamicStoragePtr_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(64)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_DynamicStoragePtr_scalar_deleting_dtor

// @f4 0x142ae87d0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:74
namespace ns_init_hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodec32Class {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodec32Class[];
extern const char str_hkcdDynamicTreeDefaultDynamicStoragehkcd[];
extern unsigned char hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32Class[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodec32Class()
{
    hkClass_ctor(hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodec32Class, str_hkcdDynamicTreeDefaultDynamicStoragehkcd, hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32Class, 0x18,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodec32Class

// @f4 0x142ae8830  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:124
namespace ns_init_hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16Class {
extern unsigned char hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16Class[];
extern unsigned char hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16Class[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16Class()
{
    hkClass_ctor(hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16Class, "hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16", hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16Class, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16Class

// @f4 0x142ae8890  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:174
namespace ns_init_hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUintClass {
extern unsigned char hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUintClass[];
extern unsigned char hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUintClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUintClass()
{
    hkClass_ctor(hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUintClass, "hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUint", hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUintClass, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUintClass

// @f4 0x142ae88f0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:224
extern unsigned char hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlongClass[];
extern unsigned char hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlongClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlongClass()
{
    hkClass_ctor(hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlongClass, "hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlong", hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlongClass, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

// @f4 0x142ae8950  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:278
namespace ns_init_hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32Class {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32_typenameClass_M[];
extern unsigned char str_hkcdDynamicTreeDynamicStorage0hkcdDynami[];
extern unsigned char hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32Class[];
extern unsigned char hkcdDynamicTreeAnisotropicMetricClass[];

void hkClass_ctor(void* registry, void* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32Class()
{
    hkClass_ctor(hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32Class, str_hkcdDynamicTreeDynamicStorage0hkcdDynami, hkcdDynamicTreeAnisotropicMetricClass, 24,
                  0, 0, 0, 0, hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32_typenameClass_M, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32Class

// @f4 0x142ae89c0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:331
namespace ns_init_hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16Class {
// Static initializer of the Havok class description for the 16-bit-codec anisotropic dynamic tree storage
// (24 bytes, two members, derived from the class at hkcdDynamicTreeAnisotropicMetricClass).

struct hkClassMember;
struct hkClassEnum;
struct hkCustomAttributes;

struct hkClass
{
	// The hkClass constructor (by placeholder until hkClass arrives).
	void hkClass_ctor(const char* a_className, const hkClass* a_parentClass, int32_t a_objectSizeInBytes,
	                   const hkClass** a_implementedInterfaces, int32_t a_numImplementedInterfaces,
	                   const hkClassEnum* a_declaredEnums, int32_t a_numDeclaredEnums,
	                   const hkClassMember* a_declaredMembers, int32_t a_numDeclaredMembers, const void* a_defaults,
	                   const hkCustomAttributes* a_attributes, uint32_t a_flags, uint32_t a_describedVersion);

	uint64_t m_name;  // 00
};

extern hkClass hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16Class;
extern const hkClass hkcdDynamicTreeAnisotropicMetricClass;            // parent class
extern const hkClassMember hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16_typenameClas[2];   // declared members

void init_hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16Class()
{
	hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16Class.hkClass_ctor("hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16",
	                            &hkcdDynamicTreeAnisotropicMetricClass, 0x18, 0, 0, 0, 0, hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16_typenameClas, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16Class

// @f4 0x142ae8a30  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:384
namespace ns_init_hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUintClass {
extern unsigned char hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUint_typenameCl[];
extern unsigned char hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUintClass[];
extern unsigned char hkcdDynamicTreeAnisotropicMetricClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUintClass()
{
    hkClass_ctor(hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUintClass, "hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUint", hkcdDynamicTreeAnisotropicMetricClass, 24, 0, 0, 0, 0, hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUint_typenameCl, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUintClass

// @f4 0x142ae8aa0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:437
namespace ns_init_hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlongClass {
extern unsigned char hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlong_typenameC[];
extern unsigned char hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlongClass[];
extern unsigned char hkcdDynamicTreeAnisotropicMetricClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlongClass()
{
    hkClass_ctor(hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlongClass, "hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlong", hkcdDynamicTreeAnisotropicMetricClass, 24, 0, 0, 0, 0, hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlong_typenameC, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlongClass

// @f4 0x142ae8b10  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:482
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdDynamicTreeDynamicStorage16Class;
extern const hkClass hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodec32Class;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeDynamicStorage16"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeDynamicStorage16()
{
    hkClass_ctor(&hkcdDynamicTreeDynamicStorage16Class, "hkcdDynamicTreeDynamicStorage16", &hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodec32Class, 0x18, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}

// @f4 0x142ae8b70  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:531
namespace ns_init_hkcdDynamicTreeDynamicStorage32Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdDynamicTreeDynamicStorage32Class;
extern const hkClass hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUintClass;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeDynamicStorage32"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeDynamicStorage32()
{
    hkClass_ctor(&hkcdDynamicTreeDynamicStorage32Class, "hkcdDynamicTreeDynamicStorage32", &hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUintClass, 0x18, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeDynamicStorage32Class

// @f4 0x142ae8bd0  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:580
namespace ns_init_hkcdDynamicTreeDynamicStorageInt16Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdDynamicTreeDynamicStorageInt16Class;
extern const hkClass hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16Class;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeDynamicStorageInt16"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeDynamicStorageInt16()
{
    hkClass_ctor(&hkcdDynamicTreeDynamicStorageInt16Class, "hkcdDynamicTreeDynamicStorageInt16", &hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16Class, 0x18, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeDynamicStorageInt16Class

// @f4 0x142ae8c30  Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeStoragesReflection.cpp:629
namespace ns_init_hkcdDynamicTreeDynamicStoragePtrClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

void hkClass_ctor(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                   int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, uint32_t version);

extern hkClass hkcdDynamicTreeDynamicStoragePtrClass; // hkcdDynamicTreeDynamicStoragePtrClass
extern hkClass hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlongClass; // its parent class

// src: STRING "hkcdDynamicTreeDynamicStoragePtr" (static construction of its reflection class)
void InitHkcdDynamicTreeDynamicStoragePtrClass()
{
    hkClass_ctor(&hkcdDynamicTreeDynamicStoragePtrClass, "hkcdDynamicTreeDynamicStoragePtr", &hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlongClass, 0x18, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                  0);
}
}   // namespace ns_init_hkcdDynamicTreeDynamicStoragePtrClass
