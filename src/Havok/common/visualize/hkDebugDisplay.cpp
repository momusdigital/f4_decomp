// Functions of Havok/common/visualize/hkDebugDisplay in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <algorithm>
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/Vector4.h"
#include "shared/hkObj.h"
#include "fields/hkDebugDisplay.h"

// @f4 0x1418e7330  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hkDebugDisplay(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}

// @f4 0x1418e7360  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:691
// src: REASONED: clears the sign bit of each of the four 32-bit lanes of a vector.

__m128 hkMath_quadFabs_hkDebugDisplay(const __m128& v)
{
    const __m128i shifted = _mm_slli_epi32(_mm_castps_si128(v), 1);
    return _mm_castsi128_ps(_mm_srli_epi32(shifted, 1));
}

// @f4 0x1418e7380  Havok/common/visualize/hkDebugDisplay.cpp:17
namespace ns_hkDebugDisplay_ctor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index



class hkCriticalSection
{
public:
    hkCriticalSection(int spinCount) throw();
    static void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes); }
    static void operator delete(void*) {}
    char data[0x28];
};

struct hkCounts
{
    int size;
    int capacityAndFlags;
    hkCounts() throw() : size(0), capacityAndFlags(0x80000000) {}
};

struct hkArrayEmpty
{
    void* data;
    hkCounts counts;
    hkArrayEmpty() throw() : data(0) {}
};

struct hkReferencedObjectHeader
{
    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
    hkReferencedObjectHeader() throw() : m_referenceCount(1), m_memSizeAndFlags(0xffff) {}
};

class hkDebugDisplay : public hkReferencedObjectHeader
{
public:
    // src: PC_PDB_2019 0x1418e7380
    hkDebugDisplay() throw();
    virtual ~hkDebugDisplay();

    char pad0c[4];
    hkArrayEmpty m_debugDisplayHandlers;     // 0x10
    hkCriticalSection* m_arrayLock;                    // 0x20
};

hkDebugDisplay::hkDebugDisplay() throw()
{
    m_arrayLock = new hkCriticalSection(1000);
}
}   // namespace ns_hkDebugDisplay_ctor

// @f4 0x1418e7410  Havok/common/visualize/hkDebugDisplay.cpp:22
namespace ns_hkDebugDisplay_dtor {
struct hkDebugDisplay;
struct Object2;
struct hkMemoryAllocator;
struct Object4;

class hkCriticalSection;
struct hkDebugDisplay
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m_debugDisplayHandlers_m_data; // +0x10
    int m_debugDisplayHandlers_m_size; // +0x18
    int m_debugDisplayHandlers_m_capacityAndFlags; // +0x1c
    hkCriticalSection* m_arrayLock; // +0x20
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(void*, int);
};

struct Object4
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkDebugDisplay_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkDebugDisplay_dtor(hkDebugDisplay* apArg1)
{
    void* value = apArg1->m_arrayLock;
    apArg1->m0 = hkDebugDisplay_vftable;
    if (value != 0)
    {
        DeleteCriticalSection(value);
        Object2* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->blockFree(value, 0x28);
    }
    int value5 = apArg1->m_debugDisplayHandlers_m_capacityAndFlags;
    apArg1->m_debugDisplayHandlers_m_size = 0;
    if (value5 >= 0)
    {
        ((Object4*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_debugDisplayHandlers_m_data, (value5 & 0x3fffffff) * 8);
    }
    apArg1->m_debugDisplayHandlers_m_data = 0;
    (&apArg1->m_debugDisplayHandlers_m_capacityAndFlags)[0] = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkDebugDisplay_dtor

// @f4 0x1418e74b0  Havok/common/visualize/hkDebugDisplay.cpp:27
namespace ns_hkDebugDisplay_addDebugDisplayHandler {
// src: PC_PDB_2019 0x1418e74b0
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc



class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(&m_section); }
    void leave() { LeaveCriticalSection(&m_section); }
    char m_section[0x28];
};

class hkDebugDisplayHandler;

class hkDebugDisplay
{
public:
    void addDebugDisplayHandler(hkDebugDisplayHandler* debugDisplay);
    char pad[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers; // 0x10
    hkCriticalSection* m_arrayLock;                         // 0x20
};

void hkDebugDisplay::addDebugDisplayHandler(hkDebugDisplayHandler* debugDisplay)
{
    m_arrayLock->enter();
    m_debugDisplayHandlers.pushBack(debugDisplay);
    m_arrayLock->leave();
}
}   // namespace ns_hkDebugDisplay_addDebugDisplayHandler

// @f4 0x1418e7530  Havok/common/visualize/hkDebugDisplay.cpp:34
namespace ns_hkDebugDisplay_removeDebugDisplayHandler {
// Windows critical section (the kit has no windows.h)
class _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
    inline void enter()
    {
        EnterCriticalSection(&m_section);
    }
    inline void leave()
    {
        LeaveCriticalSection(&m_section);
    }

protected:
    _RTL_CRITICAL_SECTION m_section;
};

class hkDebugDisplayHandler;

// Havok 2014.1 hkDebugDisplay.h
class hkDebugDisplay : public hkReferencedObject, public hkSingleton<hkDebugDisplay>
{
    friend class hkSingleton<hkDebugDisplay>;

public:
    void removeDebugDisplayHandler(hkDebugDisplayHandler* debugDisplay);

protected:
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;
    mutable class hkCriticalSection* m_arrayLock;
};

// src: PC_PDB_2019 0x1418e7530
void hkDebugDisplay::removeDebugDisplayHandler(hkDebugDisplayHandler* debugDisplay)
{
    m_arrayLock->enter();
    int index = m_debugDisplayHandlers.indexOf(debugDisplay);
    if (index >= 0)
    {
        m_debugDisplayHandlers.removeAt(index);
    }
    m_arrayLock->leave();
}
}   // namespace ns_hkDebugDisplay_removeDebugDisplayHandler

// @f4 0x1418e75c0  Havok/common/visualize/hkDebugDisplay.cpp:45
namespace ns_hkDebugDisplay_clear {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

void hkDebugDisplay_clear(int64_t self)
{
  EnterCriticalSection((void *)(*(uint64_t *)&((fields::hkDebugDisplay *)self)->m_arrayLock));
  *(uint32_t *)&((fields::hkDebugDisplay *)self)->m_debugDisplayHandlers_m_size = 0;
                     LeaveCriticalSection((void *)(*(uint64_t *)&((fields::hkDebugDisplay *)self)->m_arrayLock));
  return;
}
}   // namespace ns_hkDebugDisplay_clear

// @f4 0x1418e75f0  Havok/common/visualize/hkDebugDisplay.cpp:55
namespace ns_hkDebugDisplay_addGeometry_hkArray {
struct CRITICAL_SECTION_STUB;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_STUB* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_STUB* cs);


class hkCriticalSection;
class hkDisplayGeometry;



class hkDebugDisplayHandler
{
public:
    virtual void Unk00();
    virtual hkResult addGeometry(const hkArray<hkDisplayGeometry*>& geometries, const hkTransformf& transform, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint, int flags);
};


class hkDebugDisplay : public hkReferencedObject
{
public:
    void addGeometry(const hkArray<hkDisplayGeometry*>& geometries, const hkTransformf& transform, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint);

    hkDebugDisplayHandler** m_data;     // 0x10
    int m_size;                         // 0x18
    int m_capacityAndFlags;             // 0x1c
    hkCriticalSection* m_arrayLock;     // 0x20
};

// src: PC_PDB_2019 0x1418e75f0
void hkDebugDisplay::addGeometry(const hkArray<hkDisplayGeometry*>& geometries, const hkTransformf& transform, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint)
{
    EnterCriticalSection((CRITICAL_SECTION_STUB*)m_arrayLock);
    for (int i = 0; i < m_size; ++i)
        m_data[i]->addGeometry(geometries, transform, id, tag, shapeIdHint, 0);
    LeaveCriticalSection((CRITICAL_SECTION_STUB*)m_arrayLock);
}
}   // namespace ns_hkDebugDisplay_addGeometry_hkArray

// @f4 0x1418e76b0  Havok/common/visualize/hkDebugDisplay.cpp:65
namespace ns_hkDebugDisplay_addGeometry {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

class hkDisplayGeometry;
class hkCriticalSection;

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler() {}
    virtual void padSlot1() {}
    virtual hkResult addGeometry(hkDisplayGeometry* geometry, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint) = 0;
};

struct hkDebugDisplayHandlerArray
{
    hkDebugDisplayHandler** m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkDebugDisplay
{
public:
    void* m_vtable;
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
    int32_t m_pad0C;
    hkDebugDisplayHandlerArray m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;

    void addGeometry(hkDisplayGeometry* geometry, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint);
};

// src: PC_PDB_2019 0x1418e76b0
void hkDebugDisplay::addGeometry(hkDisplayGeometry* geometry, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint)
{
    EnterCriticalSection(m_arrayLock);
    for (int i = 0; i < m_debugDisplayHandlers.m_size; ++i)
    {
        m_debugDisplayHandlers.m_data[i]->addGeometry(geometry, id, tag, shapeIdHint);
    }
    LeaveCriticalSection(m_arrayLock);
}
}   // namespace ns_hkDebugDisplay_addGeometry

// @f4 0x1418e7750  Havok/common/visualize/hkDebugDisplay.cpp:75
namespace ns_hkDebugDisplay_addGeometryInstance {
struct hkDebugDisplay;
struct hkDebugDisplayHandler;

class hkCriticalSection;
struct hkDebugDisplay
{
    uint8_t pad0[0x10];
    void* m_debugDisplayHandlers_m_data;
    int m_debugDisplayHandlers_m_size;
    uint8_t pad1c[0x4];
    hkCriticalSection* m_arrayLock;
    void addGeometryInstance(void* apArg2, void* apArg3, void* apArg4, int apArg5, void* apArg6);
};

struct hkDebugDisplayHandler
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void addGeometryInstance(void*, void*, void*, void*, int, void*);
};

struct StackObj70
{
};

extern "C" void* imp_LeaveCriticalSection;
extern "C" void* imp_EnterCriticalSection;

void hkDebugDisplay::addGeometryInstance(void* instanceId, void* transform, void* id, int tag, void* shapeIdHint)
{
    ((void (__stdcall *)(void*))imp_EnterCriticalSection)(m_arrayLock);
    int i = 0;
    if (m_debugDisplayHandlers_m_size > i)
    {
        StackObj70 tmp;
        intptr_t offset = 0;
        do
        {
            hkDebugDisplayHandler* sub = (hkDebugDisplayHandler*)(*(void**)((uint8_t*)m_debugDisplayHandlers_m_data + offset));
            sub->addGeometryInstance(&tmp, instanceId, transform, id, tag, shapeIdHint);
            ++i;
            offset += 8;
        } while (i < m_debugDisplayHandlers_m_size);
    }
    ((void (__stdcall *)(void*))imp_LeaveCriticalSection)(m_arrayLock);
}
}   // namespace ns_hkDebugDisplay_addGeometryInstance

// @f4 0x1418e7810  Havok/common/visualize/hkDebugDisplay.cpp:86
namespace ns_hkDebugDisplay_setGeometryPickable {
// src: PC_PDB_2019 0x1418e7810
// Havok's hkDebugDisplay::setGeometryPickable: under the handler-array lock, forwards the call to every registered debug display
// handler.

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);



class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(m_section); }
    void leave() { LeaveCriticalSection(m_section); }

    uint8_t m_section[0x28];
};

class hkDebugDisplayHandler
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void addGeometryInstance();
    virtual hkResult setGeometryPickable(hkBool isPickable, unsigned __int64 id, int tag);
};


class hkDebugDisplay
{
public:
    void setGeometryPickable(hkBool isPickable, unsigned __int64 id, int tag);

    uint8_t unk00[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

void hkDebugDisplay::setGeometryPickable(hkBool isPickable, unsigned __int64 id, int tag)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->setGeometryPickable(isPickable, id, tag);
    m_arrayLock->leave();
}
}   // namespace ns_hkDebugDisplay_setGeometryPickable

// @f4 0x1418e78a0  Havok/common/visualize/hkDebugDisplay.cpp:96
namespace ns_hkDebugDisplay_setGeometryColor {
struct CRITICAL_SECTION_STUB;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_STUB* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_STUB* cs);



class hkCriticalSection;
class hkDebugDisplayHandler
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void addGeometryInstance();
    virtual void setGeometryPickable();
    virtual void setGeometryVisibility();
    virtual hkResult setGeometryColor(unsigned int color, unsigned __int64 id, int tag);
};


class hkDebugDisplay : public hkReferencedObject
{
public:
    void setGeometryColor(unsigned int color, unsigned __int64 id, int tag);

    hkDebugDisplayHandler** m_data;     // 0x10
    int m_size;                         // 0x18
    int m_capacityAndFlags;             // 0x1c
    hkCriticalSection* m_arrayLock;     // 0x20
};

// src: PC_PDB_2019 0x1418e78a0
void hkDebugDisplay::setGeometryColor(unsigned int color, unsigned __int64 id, int tag)
{
    EnterCriticalSection((CRITICAL_SECTION_STUB*)m_arrayLock);
    for (int i = 0; i < m_size; ++i)
        m_data[i]->setGeometryColor(color, id, tag);
    LeaveCriticalSection((CRITICAL_SECTION_STUB*)m_arrayLock);
}
}   // namespace ns_hkDebugDisplay_setGeometryColor

// @f4 0x1418e7940  Havok/common/visualize/hkDebugDisplay.cpp:109
namespace ns_hkDebugDisplay_updateGeometry_hkTransformf {
// src: PC_PDB_2019 0x1418e7940
// Havok's hkDebugDisplay::updateGeometry: under the handler-array lock, forwards the call to every registered debug display
// handler.

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);



class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(m_section); }
    void leave() { LeaveCriticalSection(m_section); }

    uint8_t m_section[0x28];
};

class hkDebugDisplayHandler
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void addGeometryInstance();
    virtual void setGeometryPickable();
    virtual void setGeometryVisibility();
    virtual void setGeometryColor();
    virtual void setGeometryTransparency();
    virtual void v40();
    virtual hkResult updateGeometry(hkTransformf const& transform, unsigned __int64 id, int tag);
};


class hkDebugDisplay
{
public:
    void updateGeometry(hkTransformf const& transform, unsigned __int64 id, int tag);

    uint8_t unk00[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

void hkDebugDisplay::updateGeometry(hkTransformf const& transform, unsigned __int64 id, int tag)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->updateGeometry(transform, id, tag);
    m_arrayLock->leave();
}
}   // namespace ns_hkDebugDisplay_updateGeometry_hkTransformf

// @f4 0x1418e79e0  Havok/common/visualize/hkDebugDisplay.cpp:119
namespace ns_hkDebugDisplay_updateGeometry_hkMatrix4f {
// src: PC_PDB_2019 0x1418e79e0
// Havok's hkDebugDisplay::updateGeometry: under the handler-array lock, forwards the call to every registered debug display
// handler.

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);



class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(m_section); }
    void leave() { LeaveCriticalSection(m_section); }

    uint8_t m_section[0x28];
};

class hkDebugDisplayHandler
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void addGeometryInstance();
    virtual void setGeometryPickable();
    virtual void setGeometryVisibility();
    virtual void setGeometryColor();
    virtual void setGeometryTransparency();
    virtual hkResult updateGeometry(hkMatrix4f const& transform, unsigned __int64 id, int tag);
};


class hkDebugDisplay
{
public:
    void updateGeometry(hkMatrix4f const& transform, unsigned __int64 id, int tag);

    uint8_t unk00[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

void hkDebugDisplay::updateGeometry(hkMatrix4f const& transform, unsigned __int64 id, int tag)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->updateGeometry(transform, id, tag);
    m_arrayLock->leave();
}
}   // namespace ns_hkDebugDisplay_updateGeometry_hkMatrix4f

// @f4 0x1418e7a80  Havok/common/visualize/hkDebugDisplay.cpp:129
namespace ns_hkDebugDisplay_updateGeometry_hkQsTransformf {
// src: PC_PDB_2019 0x1418e7a80
// Havok's hkDebugDisplay::updateGeometry: under the handler-array lock, forwards the geometry update to every
// registered debug display handler.

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);



class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(m_section); }
    void leave() { LeaveCriticalSection(m_section); }

    uint8_t m_section[0x28];
};

class hkDebugDisplayHandler
{
public:
    hkResult updateGeometry(const hkQsTransformf& transform, unsigned __int64 id, int tag);
};


class hkDebugDisplay
{
public:
    void updateGeometry(const hkQsTransformf& transform, unsigned __int64 id, int tag);

    uint8_t unk00[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

void hkDebugDisplay::updateGeometry(const hkQsTransformf& transform, unsigned __int64 id, int tag)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->updateGeometry(transform, id, tag);
    m_arrayLock->leave();
}
}   // namespace ns_hkDebugDisplay_updateGeometry_hkQsTransformf

// @f4 0x1418e7b10  Havok/common/visualize/hkDebugDisplay.cpp:139
namespace ns_hkDebugDisplay_skinGeometry_hkMatrix4f {
// src: PC_PDB_2019 0x1418e7b10
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection((_RTL_CRITICAL_SECTION*)m_section); }
    void leave() { LeaveCriticalSection((_RTL_CRITICAL_SECTION*)m_section); }
    char m_section[0x28];
};


class hkDebugDisplayHandler
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void addGeometryInstance();
    virtual void setGeometryPickable(); virtual void setGeometryVisibility(); virtual void setGeometryColor(); virtual void setGeometryTransparency();
    virtual void vf08(); virtual void vf09(); virtual void updateGeometries();
    virtual hkResult skinGeometry(unsigned __int64* ids, int numIds, const hkMatrix4f* poseModel, int numPoseModel, const hkMatrix4f& worldFromModel, int tag);
};


class hkDebugDisplay
{
public:
    void skinGeometry(unsigned __int64* ids, int numIds, const hkMatrix4f* poseModel, int numPoseModel, const hkMatrix4f& worldFromModel, int tag);
    char pad00[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers; // +0x10
    hkCriticalSection* m_debugDisplayCriticalSection;       // +0x20
};

void hkDebugDisplay::skinGeometry(unsigned __int64* ids, int numIds, const hkMatrix4f* poseModel, int numPoseModel, const hkMatrix4f& worldFromModel, int tag)
{
    m_debugDisplayCriticalSection->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->skinGeometry(ids, numIds, poseModel, numPoseModel, worldFromModel, tag);
    m_debugDisplayCriticalSection->leave();
}
}   // namespace ns_hkDebugDisplay_skinGeometry_hkMatrix4f

// @f4 0x1418e7bf0  Havok/common/visualize/hkDebugDisplay.cpp:149
namespace ns_hkDebugDisplay_skinGeometry_hkQsTransformf {
// src: PC_PDB_2019 0x1418e7bf0
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection((_RTL_CRITICAL_SECTION*)m_section); }
    void leave() { LeaveCriticalSection((_RTL_CRITICAL_SECTION*)m_section); }
    char m_section[0x28];
};


class hkDebugDisplayHandler
{
public:
    hkResult skinGeometry(unsigned __int64* ids, int numIds, const hkQsTransformf* poseModel, int numPoseModel, const hkQsTransformf& worldFromModel, int tag);
};


class hkDebugDisplay
{
public:
    void skinGeometry(unsigned __int64* ids, int numIds, const hkQsTransformf* poseModel, int numPoseModel, const hkQsTransformf& worldFromModel, int tag);
    char pad00[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers; // +0x10
    hkCriticalSection* m_debugDisplayCriticalSection;       // +0x20
};

void hkDebugDisplay::skinGeometry(unsigned __int64* ids, int numIds, const hkQsTransformf* poseModel, int numPoseModel, const hkQsTransformf& worldFromModel, int tag)
{
    m_debugDisplayCriticalSection->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->skinGeometry(ids, numIds, poseModel, numPoseModel, worldFromModel, tag);
    m_debugDisplayCriticalSection->leave();
}
}   // namespace ns_hkDebugDisplay_skinGeometry_hkQsTransformf

// @f4 0x1418e7cc0  Havok/common/visualize/hkDebugDisplay.cpp:159
namespace ns_hkDebugDisplay_removeGeometry {
struct CRITICAL_SECTION_STUB;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_STUB* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_STUB* cs);


class hkCriticalSection;

class hkDebugDisplayHandler
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void addGeometryInstance();
    virtual void setGeometryPickable();
    virtual void setGeometryVisibility();
    virtual void setGeometryColor();
    virtual void setGeometryTransparency();
    virtual void Unk08();
    virtual void Unk09();
    virtual void updateGeometries();
    virtual void skinGeometry();
    virtual void addTextureSearchPath();
    virtual void clearTextureSearchPaths();
    virtual hkResult removeGeometry(unsigned __int64 id, int tag, unsigned __int64 shapeIdHint);
};


class hkDebugDisplay : public hkReferencedObject
{
public:
    void removeGeometry(unsigned __int64 id, int tag, unsigned __int64 shapeIdHint);

    hkDebugDisplayHandler** m_data;     // 0x10
    int m_size;                         // 0x18
    int m_capacityAndFlags;             // 0x1c
    hkCriticalSection* m_arrayLock;     // 0x20
};

// src: PC_PDB_2019 0x1418e7cc0
void hkDebugDisplay::removeGeometry(unsigned __int64 id, int tag, unsigned __int64 shapeIdHint)
{
    EnterCriticalSection((CRITICAL_SECTION_STUB*)m_arrayLock);
    for (int i = 0; i < m_size; ++i)
        m_data[i]->removeGeometry(id, tag, shapeIdHint);
    LeaveCriticalSection((CRITICAL_SECTION_STUB*)m_arrayLock);
}
}   // namespace ns_hkDebugDisplay_removeGeometry

// @f4 0x1418e7d60  Havok/common/visualize/hkDebugDisplay.cpp:169
namespace ns_hkDebugDisplay_updateCamera {
typedef uint32_t hkUint32;



namespace hkColor
{
    typedef hkUint32 Argb;
}












class hkDisplayGeometry;


class hkCriticalSection
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void enter() { EnterCriticalSection(&m_section); }
    __forceinline void leave() { LeaveCriticalSection(&m_section); }

    CRITICAL_SECTION m_section;
};

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual hkResult updateCamera(const hkVector4f& from, const hkVector4f& to, const hkVector4f& up, float nearPlane, float farPlane, float fov, const char* name);
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform, hkColor::Argb color, int id, int tag);
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, hkColor::Argb color, int id, int tag);

    void displayModelSpacePose(int numTransforms, const short* parentIndices, const hkQsTransformf* modelSpacePose, const hkQsTransformf& worldFromModel, hkColor::Argb color, int id, int tag);

};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
    void updateCamera(const hkVector4f& from, const hkVector4f& to, const hkVector4f& up, float nearPlane, float farPlane, float fov, const char* name);

    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

// src: PC_PDB_2019 0x1418e7d60
void hkDebugDisplay::updateCamera(const hkVector4f& from, const hkVector4f& to, const hkVector4f& up, float nearPlane, float farPlane, float fov, const char* name)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->updateCamera(from, to, up, nearPlane, farPlane, fov, name);
    m_arrayLock->leave();
}
}   // namespace ns_hkDebugDisplay_updateCamera

// @f4 0x1418e7e70  Havok/common/visualize/hkDebugDisplay.cpp:180
namespace ns_hkDebugDisplay_displayPoint {
// src: PC_PDB_2019 0x1418e7e70
// Havok's hkDebugDisplay::displayPoint: under the handler-array lock, forwards the call to every registered debug display
// handler.

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);



class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(m_section); }
    void leave() { LeaveCriticalSection(m_section); }

    uint8_t m_section[0x28];
};

class hkDebugDisplayHandler
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void addGeometryInstance();
    virtual void setGeometryPickable();
    virtual void setGeometryVisibility();
    virtual void setGeometryColor();
    virtual void setGeometryTransparency();
    virtual void v40();
    virtual void v48();
    virtual void updateGeometries();
    virtual void skinGeometry();
    virtual void addTextureSearchPath();
    virtual void clearTextureSearchPaths();
    virtual void removeGeometry();
    virtual void updateCamera();
    virtual hkResult displayPoint(hkVector4f const& position, unsigned int color, int id, int tag);
};


class hkDebugDisplay
{
public:
    void displayPoint(hkVector4f const& position, unsigned int color, int id, int tag);

    uint8_t unk00[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

void hkDebugDisplay::displayPoint(hkVector4f const& position, unsigned int color, int id, int tag)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->displayPoint(position, color, id, tag);
    m_arrayLock->leave();
}
}   // namespace ns_hkDebugDisplay_displayPoint

// @f4 0x1418e7f10  Havok/common/visualize/hkDebugDisplay.cpp:190
namespace ns_hkDebugDisplay_displayLine {
// src: PC_PDB_2019 0x1418e7f10
// Havok's hkDebugDisplay::displayLine: under the handler-array lock, forwards the call to every registered debug display
// handler.

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);



class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(m_section); }
    void leave() { LeaveCriticalSection(m_section); }

    uint8_t m_section[0x28];
};

class hkDebugDisplayHandler
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void addGeometryInstance();
    virtual void setGeometryPickable();
    virtual void setGeometryVisibility();
    virtual void setGeometryColor();
    virtual void setGeometryTransparency();
    virtual void v40();
    virtual void v48();
    virtual void updateGeometries();
    virtual void skinGeometry();
    virtual void addTextureSearchPath();
    virtual void clearTextureSearchPaths();
    virtual void removeGeometry();
    virtual void updateCamera();
    virtual void displayPoint();
    virtual hkResult displayLine(hkVector4f const& start, hkVector4f const& end, unsigned int color, int id, int tag);
};


class hkDebugDisplay
{
public:
    void displayLine(hkVector4f const& start, hkVector4f const& end, unsigned int color, int id, int tag);

    uint8_t unk00[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

void hkDebugDisplay::displayLine(hkVector4f const& start, hkVector4f const& end, unsigned int color, int id, int tag)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->displayLine(start, end, color, id, tag);
    m_arrayLock->leave();
}
}   // namespace ns_hkDebugDisplay_displayLine

// @f4 0x1418e7fd0  Havok/common/visualize/hkDebugDisplay.cpp:202
namespace ns_hkDebugDisplay_displayTriangle {
// src: PC_PDB_2019 0x1418e7fd0
// Havok's hkDebugDisplay::displayTriangle: under the handler-array lock, forwards the call to every registered debug display
// handler.

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);



class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(m_section); }
    void leave() { LeaveCriticalSection(m_section); }

    uint8_t m_section[0x28];
};

class hkDebugDisplayHandler
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void addGeometryInstance();
    virtual void setGeometryPickable();
    virtual void setGeometryVisibility();
    virtual void setGeometryColor();
    virtual void setGeometryTransparency();
    virtual void v40();
    virtual void v48();
    virtual void updateGeometries();
    virtual void skinGeometry();
    virtual void addTextureSearchPath();
    virtual void clearTextureSearchPaths();
    virtual void removeGeometry();
    virtual void updateCamera();
    virtual void displayPoint();
    virtual void displayLine();
    virtual hkResult displayTriangle(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c, unsigned int color, int id, int tag);
};


class hkDebugDisplay
{
public:
    void displayTriangle(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c, unsigned int color, int id, int tag);

    uint8_t unk00[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

void hkDebugDisplay::displayTriangle(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c, unsigned int color, int id, int tag)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->displayTriangle(a, b, c, color, id, tag);
    m_arrayLock->leave();
}
}   // namespace ns_hkDebugDisplay_displayTriangle

// @f4 0x1418e80b0  Havok/common/visualize/hkDebugDisplay.cpp:212
namespace ns_hkDebugDisplay_displayLineModelSpace_hkQsTransformf {



class hkDebugDisplay
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag);
    void displayLineModelSpace(const hkQsTransformf& worldFromModel, const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag);
};

// src: PC_PDB_2019 0x1418e80b0
void hkDebugDisplay::displayLineModelSpace(const hkQsTransformf& worldFromModel, const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag)
{
    hkVector4f startWorld;
    hkVector4f endWorld;

    startWorld.setTransformedPos(worldFromModel, start);
    endWorld.setTransformedPos(worldFromModel, end);

    displayLine(startWorld, endWorld, color, id, tag);
}
}   // namespace ns_hkDebugDisplay_displayLineModelSpace_hkQsTransformf

// @f4 0x1418e8130  Havok/common/visualize/hkDebugDisplay.cpp:223
namespace ns_hkDebugDisplay_displayLineModelSpace_hkTransformf {
// src: Havok 2014.1.0 SDK, Common/Visualize/hkDebugDisplay.h, Common/Base/Math/Vector/hkVector4f.h,
// Common/Base/Math/Quaternion/hkQuaternionf.h, Common/Base/Math/QsTransform/hkQsTransformf.h,
// Common/Base/Math/Types/Sse/hkSseMathTypes.h

typedef __m128 hkQuadFloat32;





class hkDebugDisplay
{
public:
    // src: PC_PDB_2019 0x1418e80b0
    void displayLineModelSpace(const hkQsTransformf& worldFromModel, const hkVector4f& start, const hkVector4f& end,
                               unsigned int color, int id, int tag);
    // src: PC_PDB_2019 0x1418e8130
    void displayLineModelSpace(const hkTransformf& worldFromModel, const hkVector4f& start, const hkVector4f& end,
                               unsigned int color, int id, int tag);
};

// hkQsTransformf::setFromTransform (src: PDB 1.10.155)
void hkQsTransformf_setFromTransform_hkTransformf(hkQsTransformf* transform, const hkTransformf* source);

// src: PC_PDB_2019 0x1418e8130 (function name)
// src: PDB 1.10.155 (parameter and local names)
void hkDebugDisplay::displayLineModelSpace(const hkTransformf& worldFromModel, const hkVector4f& start,
                                           const hkVector4f& end, unsigned int color, int id, int tag)
{
    hkQsTransformf t;
    hkQsTransformf_setFromTransform_hkTransformf(&t, &worldFromModel);
    displayLineModelSpace(t, start, end, color, id, tag);
}
}   // namespace ns_hkDebugDisplay_displayLineModelSpace_hkTransformf

// @f4 0x1418e81a0  Havok/common/visualize/hkDebugDisplay.cpp:230
namespace ns_hkDebugDisplay_displayRay {
typedef uint32_t hkUint32;



namespace hkColor
{
    typedef hkUint32 Argb;
}












class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);

};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
    void displayRay(const hkVector4f& start, const hkVector4f& direction, hkColor::Argb color, int id, int tag);

    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
};

// A line from start to start + direction on every handler.
// src: PC_PDB_2019 0x1418e81a0
void hkDebugDisplay::displayRay(const hkVector4f& start, const hkVector4f& direction, hkColor::Argb color, int id, int tag)
{
    hkVector4f end;
    end.setAdd(start, direction);
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->displayLine(start, end, color, id, tag);
}
}   // namespace ns_hkDebugDisplay_displayRay

// @f4 0x1418e8250  Havok/common/visualize/hkDebugDisplay.cpp:241
namespace ns_hkDebugDisplay_displayRayModelSpace_hkQsTransformf {
class hkDebugDisplay;
struct hkQsTransformf;

struct hkQsTransformf
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkVector4f_setRotatedDir_hkQuaternionf(void*, void*, void*);
void hkVector4f_setTransformedPos_hkQsTransformf(void*, void*, void*, void*);
void hkDebugDisplay_displayRay(void*, void*, void*, int, int, int);

void hkDebugDisplay_displayRayModelSpace(hkDebugDisplay* apArg1, hkQsTransformf* worldFromModel, void* start, void* direction, unsigned int color, int id, int tag)
{
    unsigned char startWorld[16];
    unsigned char directionWorld[16];
    hkVector4f_setTransformedPos_hkQsTransformf(startWorld, worldFromModel, start, direction);
    hkVector4f_setRotatedDir_hkQuaternionf(directionWorld, &worldFromModel->m10, direction);
    hkDebugDisplay_displayRay(apArg1, startWorld, directionWorld, color, id, tag);
}
}   // namespace ns_hkDebugDisplay_displayRayModelSpace_hkQsTransformf

// @f4 0x1418e82d0  Havok/common/visualize/hkDebugDisplay.cpp:252
namespace ns_hkDebugDisplay_displayRayModelSpace_hkTransformf {
// src: Havok 2014.1.0 SDK, Common/Visualize/hkDebugDisplay.h, Common/Base/Math/Vector/hkVector4f.h,
// Common/Base/Math/Quaternion/hkQuaternionf.h, Common/Base/Math/QsTransform/hkQsTransformf.h,
// Common/Base/Math/Types/Sse/hkSseMathTypes.h

typedef __m128 hkQuadFloat32;





class hkDebugDisplay
{
public:
    // src: PC_PDB_2019 0x1418e8250
    void displayRayModelSpace(const hkQsTransformf& worldFromModel, const hkVector4f& start,
                              const hkVector4f& direction, unsigned int color, int id, int tag);
    // src: PC_PDB_2019 0x1418e82d0
    void displayRayModelSpace(const hkTransformf& worldFromModel, const hkVector4f& start,
                              const hkVector4f& direction, unsigned int color, int id, int tag);
};

// hkQsTransformf::setFromTransform (src: PDB 1.10.155)
void hkQsTransformf_setFromTransform_hkTransformf(hkQsTransformf* transform, const hkTransformf* source);

// src: PC_PDB_2019 0x1418e82d0 (function name)
// src: PDB 1.10.155 (parameter and local names)
void hkDebugDisplay::displayRayModelSpace(const hkTransformf& worldFromModel, const hkVector4f& start,
                                          const hkVector4f& direction, unsigned int color, int id, int tag)
{
    hkQsTransformf t;
    hkQsTransformf_setFromTransform_hkTransformf(&t, &worldFromModel);
    displayRayModelSpace(t, start, direction, color, id, tag);
}
}   // namespace ns_hkDebugDisplay_displayRayModelSpace_hkTransformf

// @f4 0x1418e8340  Havok/common/visualize/hkDebugDisplay.cpp:309
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkDebugDisplay_displayArrow {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkDebugDisplay {
public:
    void displayLine(const hkVector4f&, const hkVector4f&, unsigned, int, int);
    void displayArrow(const hkVector4f&, const hkVector4f&, unsigned, int, int);
};
// src: PC_PDB_2019 0x1418e8340
void hkDebugDisplay::displayArrow(const hkVector4f& from, const hkVector4f& dir, unsigned color, int id, int tag) {
    if (dir.lengthSquared<3>().getReal() >= 1.192092896e-7f) {
        hkVector4f to, perp, cross, center, p0, p1, p2, p3;
        to.setAdd(from,dir);
        hkVector4fUtil::calculatePerpendicularVector(dir,perp);
        perp.normalize<3>();
        cross.setCross(dir,perp);
        perp.mul(dir.length<3>());
        hkSimdFloat32 fraction=hkSimdFloat32::fromFloat(0.85f);
        hkSimdFloat32 width=hkSimdFloat32::fromFloat(1.0f-0.85f);
        center.setInterpolate(from,to,fraction);
        p0.setAddMul(center,perp,width);
        p1.setAddMul(center,perp,-width);
        p2.setAddMul(center,cross,width);
        p3.setAddMul(center,cross,-width);
        displayLine(from,to,color,id,tag);
        displayLine(to,p0,color,id,tag);
        displayLine(to,p1,color,id,tag);
        displayLine(to,p2,color,id,tag);
        displayLine(to,p3,color,id,tag);
    }
}
}   // namespace ns_hkDebugDisplay_displayArrow
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418e8660  Havok/common/visualize/hkDebugDisplay.cpp:339
namespace ns_hkDebugDisplay_displayStar {
typedef uint32_t hkUint32;



namespace hkColor
{
    typedef hkUint32 Argb;
}


class hkDebugDisplay
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
};

// Three axis-aligned lines of length 2*scale crossing at position.
// src: PC_PDB_2019 0x1418e8660
void hkDebugDisplay::displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag)
{
    for (int k = 0; k < 3; k++)
    {
        hkVector4f star;
        star.setZero();
        star(k) = scale;
        hkVector4f pt1;
        pt1.setAdd(position, star);
        hkVector4f pt2;
        pt2.setSub(position, star);
        displayLine(pt1, pt2, color, id, tag);
    }
}
}   // namespace ns_hkDebugDisplay_displayStar

// @f4 0x1418e8730  Havok/common/visualize/hkDebugDisplay.cpp:353
namespace ns_hkDebugDisplay_displayStarModelSpace_hkQsTransformf {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkVector4f {
public:
    void setTransformedPos(const class hkQsTransformf& transform, const hkVector4f& vector);
};

class hkDebugDisplay {
public:
    void displayStarModelSpace(const class hkQsTransformf& worldFromModel, const hkVector4f& position, float scale, unsigned int color, int id, int tag);
    void displayStar(const hkVector4f& positionWorld, float scale, unsigned int color, int id, int tag);
};

void hkDebugDisplay::displayStarModelSpace(const hkQsTransformf& worldFromModel, const hkVector4f& position, float scale, unsigned int color, int id, int tag)
{
    hkVector4f positionWorld;
    positionWorld.setTransformedPos(worldFromModel, position);
    displayStar(positionWorld, scale, color, id, tag);
}
}   // namespace ns_hkDebugDisplay_displayStarModelSpace_hkQsTransformf

// @f4 0x1418e8790  Havok/common/visualize/hkDebugDisplay.cpp:360
namespace ns_hkDebugDisplay_displayStarModelSpace_hkTransformf {
typedef uint32_t hkUint32;



namespace hkColor
{
    typedef hkUint32 Argb;
}












class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);

};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
    void displayStarModelSpace(const hkTransformf& worldFromModel, const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);

    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
};

// src: PC_PDB_2019 0x1418e8790
void hkDebugDisplay::displayStarModelSpace(const hkTransformf& worldFromModel, const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag)
{
    hkVector4f positionWorld;
    positionWorld.setTransformedPos(worldFromModel, position);
    displayStar(positionWorld, scale, color, id, tag);
}
}   // namespace ns_hkDebugDisplay_displayStarModelSpace_hkTransformf

// @f4 0x1418e8aa0  Havok/common/visualize/hkDebugDisplay.cpp:482
namespace ns_hkDebugDisplay_displayModelSpacePose {
typedef uint32_t hkUint32;



namespace hkColor
{
    typedef hkUint32 Argb;
}












class hkDisplayGeometry;


class hkCriticalSection
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void enter() { EnterCriticalSection(&m_section); }
    __forceinline void leave() { LeaveCriticalSection(&m_section); }

    CRITICAL_SECTION m_section;
};

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform, hkColor::Argb color, int id, int tag);
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, hkColor::Argb color, int id, int tag);

    void displayModelSpacePose(int numTransforms, const short* parentIndices, const hkQsTransformf* modelSpacePose, const hkQsTransformf& worldFromModel, hkColor::Argb color, int id, int tag);

};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
    void displayModelSpacePose(int numTransforms, const short* parentIndices, const hkQsTransformf* modelSpacePose, const hkQsTransformf& worldFromModel, int id, int tag, hkColor::Argb color);

    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

// src: PC_PDB_2019 0x1418e8aa0
void hkDebugDisplay::displayModelSpacePose(int numTransforms, const short* parentIndices, const hkQsTransformf* modelSpacePose, const hkQsTransformf& worldFromModel, int id, int tag, hkColor::Argb color)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->displayModelSpacePose(numTransforms, parentIndices, modelSpacePose, worldFromModel, color, id, tag);
    m_arrayLock->leave();
}
}   // namespace ns_hkDebugDisplay_displayModelSpacePose

// @f4 0x1418e8b90  Havok/common/visualize/hkDebugDisplay.cpp:492
namespace ns_hkDebugDisplay_displayLocalSpacePose {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* cs);

class hkCriticalSection
{
public:
	void enter() { EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(this)); }
	void leave() { LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(this)); }
	uint8_t m_section[0x28];
};


class hkDebugDisplayHandler
{
public:
	void displayLocalSpacePose(int numTransforms, const short* parentIndices, const hkQsTransformf* localSpacePose, const hkQsTransformf& worldFromModel, unsigned int color, int id, int tag);
};

template <class T> struct hkArray { T* m_data; int m_size; int m_capacityAndFlags; };

class hkDebugDisplay
{
public:
	void displayLocalSpacePose(int numTransforms, const short* parentIndices, const hkQsTransformf* localSpacePose, const hkQsTransformf& worldFromModel, int id, int tag, unsigned int color);

	uint8_t unk00[0x10];
	hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;  // 10
	hkCriticalSection* m_debugDisplayHandlersCriticalSection; // 20
};

// src: PC_PDB_2019 0x1418e8b90
void hkDebugDisplay::displayLocalSpacePose(int numTransforms, const short* parentIndices, const hkQsTransformf* localSpacePose, const hkQsTransformf& worldFromModel, int id, int tag, unsigned int color)
{
	m_debugDisplayHandlersCriticalSection->enter();
	for (int i = 0; i < m_debugDisplayHandlers.m_size; i++)
		m_debugDisplayHandlers.m_data[i]->displayLocalSpacePose(numTransforms, parentIndices, localSpacePose, worldFromModel, color, id, tag);
	m_debugDisplayHandlersCriticalSection->leave();
}
}   // namespace ns_hkDebugDisplay_displayLocalSpacePose

// @f4 0x1418e8c80  Havok/common/visualize/hkDebugDisplay.cpp:502
namespace ns_hkDebugDisplay_displayText {
// src: PC_PDB_2019 0x1418e8c80
// Havok's hkDebugDisplay::displayText: under the handler-array lock, forwards the call to every registered debug display
// handler.

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);


class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(m_section); }
    void leave() { LeaveCriticalSection(m_section); }

    uint8_t m_section[0x28];
};

class hkDebugDisplayHandler
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void addGeometryInstance();
    virtual void setGeometryPickable();
    virtual void setGeometryVisibility();
    virtual void setGeometryColor();
    virtual void setGeometryTransparency();
    virtual void v40();
    virtual void v48();
    virtual void updateGeometries();
    virtual void skinGeometry();
    virtual void addTextureSearchPath();
    virtual void clearTextureSearchPaths();
    virtual void removeGeometry();
    virtual void updateCamera();
    virtual void displayPoint();
    virtual void displayLine();
    virtual void displayTriangle();
    virtual hkResult displayText(char const* text, unsigned int color, int id, int tag);
};


class hkDebugDisplay
{
public:
    void displayText(char const* text, unsigned int color, int id, int tag);

    uint8_t unk00[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

void hkDebugDisplay::displayText(char const* text, unsigned int color, int id, int tag)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->displayText(text, color, id, tag);
    m_arrayLock->leave();
}
}   // namespace ns_hkDebugDisplay_displayText

// @f4 0x1418e8d20  Havok/common/visualize/hkDebugDisplay.cpp:513
namespace ns_hkDebugDisplay_display3dText {
// src: PC_PDB_2019 0x1418e8d20
// Havok's hkDebugDisplay::display3dText: under the handler-array lock, forwards the call to every registered debug display
// handler.

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);



class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(m_section); }
    void leave() { LeaveCriticalSection(m_section); }

    uint8_t m_section[0x28];
};

class hkDebugDisplayHandler
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void addGeometryInstance();
    virtual void setGeometryPickable();
    virtual void setGeometryVisibility();
    virtual void setGeometryColor();
    virtual void setGeometryTransparency();
    virtual void v40();
    virtual void v48();
    virtual void updateGeometries();
    virtual void skinGeometry();
    virtual void addTextureSearchPath();
    virtual void clearTextureSearchPaths();
    virtual void removeGeometry();
    virtual void updateCamera();
    virtual void displayPoint();
    virtual void displayLine();
    virtual void displayTriangle();
    virtual void displayText();
    virtual hkResult display3dText(char const* text, hkVector4f const& pos, unsigned int color, int id, int tag);
};


class hkDebugDisplay
{
public:
    void display3dText(char const* text, hkVector4f const& pos, unsigned int color, int id, int tag);

    uint8_t unk00[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

void hkDebugDisplay::display3dText(char const* text, hkVector4f const& pos, unsigned int color, int id, int tag)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->display3dText(text, pos, color, id, tag);
    m_arrayLock->leave();
}
}   // namespace ns_hkDebugDisplay_display3dText

// @f4 0x1418e8de0  Havok/common/visualize/hkDebugDisplay.cpp:259
namespace ns_hkDebugDisplay_displayFrame_hkTransformf {
typedef uint32_t hkUint32;



namespace hkColor
{
    typedef hkUint32 Argb;
}

class hkTransformf;

class hkVector4f
{
public:
    void setTransformedPos(const hkTransformf& t, const hkVector4f& v);
    void setTransformedPos(const hkQsTransformf& t, const hkVector4f& v);

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void setZero() { m_quad = _mm_setzero_ps(); }
    __forceinline void set(float a, float b, float c, float d) { m_quad = _mm_setr_ps(a, b, c, d); }
    __forceinline float& operator()(int i) { return m_quad.m128_f32[i]; }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};







class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};



// hkColor::RED, hkColor::GREEN, hkColor::BLUE
extern const hkColor::Argb hkColor_RED;
extern const hkColor::Argb hkColor_GREEN;
extern const hkColor::Argb hkColor_BLUE;

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);

};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
    void displayArrow(const hkVector4f& from, const hkVector4f& dir, hkColor::Argb color, int id, int tag);
    void displayFrame(const hkTransformf& worldFromLocal, float size, int id, int tag);

    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
};

// The three local axes of the frame as red, green and blue arrows of the given length.
// src: PC_PDB_2019 0x1418e8de0
void hkDebugDisplay::displayFrame(const hkTransformf& worldFromLocal, float size, int id, int tag)
{
    hkVector4f vec;
    vec.setZero();
    hkVector4f ZERO; ZERO.setTransformedPos(worldFromLocal, vec);
    vec.set(size, 0, 0, 0);
    hkVector4f X; X.setTransformedPos(worldFromLocal, vec);
    vec.set(0, size, 0, 0);
    hkVector4f Y; Y.setTransformedPos(worldFromLocal, vec);
    vec.set(0, 0, size, 0);
    hkVector4f Z; Z.setTransformedPos(worldFromLocal, vec);

    hkVector4f dirX; dirX.setSub(X, ZERO);
    hkVector4f dirY; dirY.setSub(Y, ZERO);
    hkVector4f dirZ; dirZ.setSub(Z, ZERO);

    displayArrow(ZERO, dirX, hkColor_RED, id, tag);
    displayArrow(ZERO, dirY, hkColor_GREEN, id, tag);
    displayArrow(ZERO, dirZ, hkColor_BLUE, id, tag);
}
}   // namespace ns_hkDebugDisplay_displayFrame_hkTransformf

// @f4 0x1418e8f40  Havok/common/visualize/hkDebugDisplay.cpp:284
namespace ns_hkDebugDisplay_displayFrame_hkQsTransformf {
typedef uint32_t hkUint32;



namespace hkColor
{
    typedef hkUint32 Argb;
}

class hkTransformf;








class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};



// hkColor::RED, hkColor::GREEN, hkColor::BLUE
extern const hkColor::Argb hkColor_RED;
extern const hkColor::Argb hkColor_GREEN;
extern const hkColor::Argb hkColor_BLUE;

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);

};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
    void displayArrow(const hkVector4f& from, const hkVector4f& dir, hkColor::Argb color, int id, int tag);
    void displayFrame(const hkQsTransformf& worldFromLocal, float size, int id, int tag);

    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
};

// The three local axes of the frame as red, green and blue arrows of the given length.
// src: PC_PDB_2019 0x1418e8f40
void hkDebugDisplay::displayFrame(const hkQsTransformf& worldFromLocal, float size, int id, int tag)
{
    hkVector4f vec;
    vec.setZero();
    hkVector4f ZERO; ZERO.setTransformedPos(worldFromLocal, vec);
    vec.set(size, 0, 0, 0);
    hkVector4f X; X.setTransformedPos(worldFromLocal, vec);
    vec.set(0, size, 0, 0);
    hkVector4f Y; Y.setTransformedPos(worldFromLocal, vec);
    vec.set(0, 0, size, 0);
    hkVector4f Z; Z.setTransformedPos(worldFromLocal, vec);

    hkVector4f dirX; dirX.setSub(X, ZERO);
    hkVector4f dirY; dirY.setSub(Y, ZERO);
    hkVector4f dirZ; dirZ.setSub(Z, ZERO);

    displayArrow(ZERO, dirX, hkColor_RED, id, tag);
    displayArrow(ZERO, dirY, hkColor_GREEN, id, tag);
    displayArrow(ZERO, dirZ, hkColor_BLUE, id, tag);
}
}   // namespace ns_hkDebugDisplay_displayFrame_hkQsTransformf

// @f4 0x1418e90a0  Havok/common/visualize/hkDebugDisplay.cpp:523
namespace ns_hkDebugDisplay_displayGeometry_hkTransformf {
typedef uint32_t hkUint32;



namespace hkColor
{
    typedef hkUint32 Argb;
}












class hkDisplayGeometry;


class hkCriticalSection
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void enter() { EnterCriticalSection(&m_section); }
    __forceinline void leave() { LeaveCriticalSection(&m_section); }

    CRITICAL_SECTION m_section;
};

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform, hkColor::Argb color, int id, int tag);
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, hkColor::Argb color, int id, int tag);

    void displayModelSpacePose(int numTransforms, const short* parentIndices, const hkQsTransformf* modelSpacePose, const hkQsTransformf& worldFromModel, hkColor::Argb color, int id, int tag);

};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
    void displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform, hkColor::Argb color, int id, int tag);

    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

// src: PC_PDB_2019 0x1418e90a0
void hkDebugDisplay::displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform, hkColor::Argb color, int id, int tag)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->displayGeometry(geometries, transform, color, id, tag);
    m_arrayLock->leave();
}
}   // namespace ns_hkDebugDisplay_displayGeometry_hkTransformf

// @f4 0x1418e9160  Havok/common/visualize/hkDebugDisplay.cpp:534
namespace ns_hkDebugDisplay_displayGeometry {
typedef uint32_t hkUint32;



namespace hkColor
{
    typedef hkUint32 Argb;
}












class hkDisplayGeometry;


class hkCriticalSection
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void enter() { EnterCriticalSection(&m_section); }
    __forceinline void leave() { LeaveCriticalSection(&m_section); }

    CRITICAL_SECTION m_section;
};

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform, hkColor::Argb color, int id, int tag);
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, hkColor::Argb color, int id, int tag);

    void displayModelSpacePose(int numTransforms, const short* parentIndices, const hkQsTransformf* modelSpacePose, const hkQsTransformf& worldFromModel, hkColor::Argb color, int id, int tag);

};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
    void displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, hkColor::Argb color, int id, int tag);

    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

// src: PC_PDB_2019 0x1418e9160
void hkDebugDisplay::displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, hkColor::Argb color, int id, int tag)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->displayGeometry(geometries, color, id, tag);
    m_arrayLock->leave();
}
}   // namespace ns_hkDebugDisplay_displayGeometry

// @f4 0x1418e9200  Havok/common/visualize/hkDebugDisplay.cpp:367
namespace ns_hkDebugDisplay_displayAabb {
typedef uint32_t hkUint32;



namespace hkColor
{
    typedef hkUint32 Argb;
}












class hkDisplayGeometry;



class hkCriticalSection
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void enter() { EnterCriticalSection(&m_section); }
    __forceinline void leave() { LeaveCriticalSection(&m_section); }

    CRITICAL_SECTION m_section;
};

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform, hkColor::Argb color, int id, int tag);
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, hkColor::Argb color, int id, int tag);

    void displayModelSpacePose(int numTransforms, const short* parentIndices, const hkQsTransformf* modelSpacePose, const hkQsTransformf& worldFromModel, hkColor::Argb color, int id, int tag);

};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
    void displayAabb(const hkAabb& aabb, hkColor::Argb color, int id, int tag);

    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

// The twelve edges of the box.
// src: PC_PDB_2019 0x1418e9200
void hkDebugDisplay::displayAabb(const hkAabb& aabb, hkColor::Argb color, int id, int tag)
{
    hkVector4f lines[24];
    lines[0].set(aabb.m_min(0), aabb.m_min(1), aabb.m_min(2));
    lines[1].set(aabb.m_min(0), aabb.m_max(1), aabb.m_min(2));
    lines[2].set(aabb.m_min(0), aabb.m_min(1), aabb.m_min(2));
    lines[3].set(aabb.m_min(0), aabb.m_min(1), aabb.m_max(2));
    lines[4].set(aabb.m_min(0), aabb.m_min(1), aabb.m_min(2));
    lines[5].set(aabb.m_max(0), aabb.m_min(1), aabb.m_min(2));
    lines[6].set(aabb.m_max(0), aabb.m_max(1), aabb.m_max(2));
    lines[7].set(aabb.m_max(0), aabb.m_max(1), aabb.m_min(2));
    lines[8].set(aabb.m_max(0), aabb.m_max(1), aabb.m_max(2));
    lines[9].set(aabb.m_min(0), aabb.m_max(1), aabb.m_max(2));
    lines[10].set(aabb.m_max(0), aabb.m_max(1), aabb.m_max(2));
    lines[11].set(aabb.m_max(0), aabb.m_min(1), aabb.m_max(2));
    lines[12].set(aabb.m_min(0), aabb.m_max(1), aabb.m_min(2));
    lines[13].set(aabb.m_max(0), aabb.m_max(1), aabb.m_min(2));
    lines[14].set(aabb.m_min(0), aabb.m_max(1), aabb.m_min(2));
    lines[15].set(aabb.m_min(0), aabb.m_max(1), aabb.m_max(2));
    lines[16].set(aabb.m_max(0), aabb.m_max(1), aabb.m_min(2));
    lines[17].set(aabb.m_max(0), aabb.m_min(1), aabb.m_min(2));
    lines[18].set(aabb.m_min(0), aabb.m_max(1), aabb.m_max(2));
    lines[19].set(aabb.m_min(0), aabb.m_min(1), aabb.m_max(2));
    lines[20].set(aabb.m_min(0), aabb.m_min(1), aabb.m_max(2));
    lines[21].set(aabb.m_max(0), aabb.m_min(1), aabb.m_max(2));
    lines[22].set(aabb.m_max(0), aabb.m_min(1), aabb.m_max(2));
    lines[23].set(aabb.m_max(0), aabb.m_min(1), aabb.m_min(2));

    for (int i = 0; i < 24; i += 2)
        displayLine(lines[i], lines[i + 1], color, id, tag);
}
}   // namespace ns_hkDebugDisplay_displayAabb

// @f4 0x1418e9420  Havok/common/visualize/hkDebugDisplay.cpp:413
#pragma push_macro("g_vectorfConstants")
namespace ns_hkDebugDisplay_displayAabb_hkTransformf {
#define g_vectorfConstants g_vectorfConstants_2

class hkDebugDisplay {
public:
    void displayAabb(const hkTransformf&, const hkAabb&, unsigned, int, int);
    void displayLine(const hkVector4f&, const hkVector4f&, unsigned, int, int);
};

// src: PC_PDB_2019 0x1418e9420
void hkDebugDisplay::displayAabb(const hkTransformf& transform, const hkAabb& aabb,
                                unsigned color, int id, int tag) {
    hkVector4f vertices[8];
    for (int i = 0; i < 8; ++i) {
        hkVector4f v;
        v.set((i & 1) ? aabb.m_max.getComponent<0>() : aabb.m_min.getComponent<0>(),
              (i & 2) ? aabb.m_max.getComponent<1>() : aabb.m_min.getComponent<1>(),
              (i & 4) ? aabb.m_max.getComponent<2>() : aabb.m_min.getComponent<2>(),
              hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        vertices[i]._setTransformedPos(transform, v);
    }
    displayLine(vertices[0], vertices[1], color, id, tag);
    displayLine(vertices[1], vertices[3], color, id, tag);
    displayLine(vertices[3], vertices[2], color, id, tag);
    displayLine(vertices[2], vertices[0], color, id, tag);
    displayLine(vertices[4], vertices[5], color, id, tag);
    displayLine(vertices[5], vertices[7], color, id, tag);
    displayLine(vertices[7], vertices[6], color, id, tag);
    displayLine(vertices[6], vertices[4], color, id, tag);
    displayLine(vertices[0], vertices[4], color, id, tag);
    displayLine(vertices[1], vertices[5], color, id, tag);
    displayLine(vertices[2], vertices[6], color, id, tag);
    displayLine(vertices[3], vertices[7], color, id, tag);
}
}   // namespace ns_hkDebugDisplay_displayAabb_hkTransformf
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1418e96c0  Havok/common/visualize/hkDebugDisplay.cpp:544
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkDebugDisplay_displayLitTriangle {
// src: rebuilt from the listing and PDB layouts (PDB facts via Geiger-1 hklayout); SDK Common/Visualize/hkDebugDisplay.h:257 declares displayLitTriangle (body not in the SDK); hkColor getXAsFloat scaling per Common/Base/Types/Color/hkColor.h:52-60; light vectors (0.5,2,1) and (-3,-2,-1), 0.9/0.05/0.75 factors read from the game's constants; instance bound as extern hkSingleton_hkDebugDisplay_s_instance (hkSingleton<hkDebugDisplay>::s_instance)
// target: ?displayLitTriangle@hkDebugDisplay@@QEAAXAEBVhkVector4f@@00I@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/Visualize/hkVisualize.h -Gd -TP
// source: Havok/Common/Visualize/hkDebugDisplay.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkColor;
class hkCriticalSection;
class hkDebugDisplay;
class hkDebugDisplayHandler;
class hkDebugDisplay : public hkReferencedObject, public hkSingleton<hkDebugDisplay>
{
public:
	void displayLitTriangle(hkVector4f const & a, hkVector4f const & b, hkVector4f const & c, unsigned int color);
	void displayTriangle(hkVector4f const & a, hkVector4f const & b, hkVector4f const & c, unsigned int color, int id, int tag);
	hkArray<hkDebugDisplayHandler *,hkContainerHeapAllocator> m_debugDisplayHandlers;
	hkCriticalSection* m_arrayLock;
};
class hkColor
{
public:
	static unsigned int rgbFromFloats(float red, float green, float blue, float alpha);
};
extern int hkDebugDisplayProcess_m_tag;
extern hkDebugDisplay* hkSingleton_hkDebugDisplay_s_instance;

void hkDebugDisplay::displayLitTriangle(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, unsigned int color)
{
	hkVector4f ac; ac.setSub(c, a);
	hkVector4f ab; ab.setSub(b, a);
	hkVector4f normal; normal.setCross(ab, ac);
	if (normal.normalizeIfNotZero<3>())
	{
		float f09 = 0.9f;
		hkSimdFloat32 s09; s09.setFromFloat(f09);
		hkVector4f l0; l0.set(0.5f, 2.0f, 1.0f, 0.0f);
		l0.normalize<3>();
		l0.mul(s09);
		hkVector4f l1; l1.set(-3.0f, -2.0f, -1.0f, 0.0f);
		l1.normalize<3>();
		l1.mul(s09);
		hkVector4f col;
		col.set((float)((color >> 16) & 0xff) * (1.0f / 255.0f), (float)((color >> 8) & 0xff) * (1.0f / 255.0f), (float)(color & 0xff) * (1.0f / 255.0f), 0.0f);
		hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
		hkVector4f c1; c1.set(0.0f, 0.05f, 0.08f, 0.0f);
		hkVector4f c0; c0.set(0.75f, 0.75f, 0.75f, 0.0f);
		c1.mul(col);
		c0.mul(col);
		hkSimdFloat32 t1 = l1.dot<3>(normal) * half + half;
		hkSimdFloat32 t0 = l0.dot<3>(normal) * half + half;
		c1.mul(t1);
		c0.mul(t0);
		c1.add(c0);
		hkVector4f amb = col;
		float f005 = 0.05f;
		hkSimdFloat32 s005; s005.setFromFloat(f005);
		amb.mul(s005);
		c1.add(amb);
		c1.setMax(c1, hkVector4f::getConstant<HK_QUADREAL_0>());
		c1.setMin(c1, hkVector4f::getConstant<HK_QUADREAL_1>());
		float alpha = (float)(color >> 24) * (1.0f / 255.0f);
		float bb = c1.getComponent<2>().getReal();
		float gg = c1.getComponent<1>().getReal();
		float rr = c1.getComponent<0>().getReal();
		unsigned int rgb = hkColor::rgbFromFloats(rr, gg, bb, alpha);
		hkSingleton_hkDebugDisplay_s_instance->displayTriangle(a, b, c, rgb, 0, hkDebugDisplayProcess_m_tag);
	}
}
}   // namespace ns_hkDebugDisplay_displayLitTriangle
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418e99e0  Havok/common/visualize/hkDebugDisplay.cpp:574
namespace ns_hkDebugDisplaycreate {
extern DWORD hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual void unk00();
    virtual void* blockAlloc(uint32_t size);
};

struct ThreadState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* allocator;
};

void hkDebugDisplay_ctor(void* arg);

void hkDebugDisplaycreate()
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadState* state = (ThreadState*)((char*)tls + 0x58);
    void* result = (*(hkMemoryAllocator**)state)->blockAlloc(0x28);
    if (result != 0)
        hkDebugDisplay_ctor(result);
}
}   // namespace ns_hkDebugDisplaycreate

// @f4 0x1418e9ab0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkDebugDisplayHandler_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418e9ab0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_hkDebugDisplayHandler_hkContainerHeapAllocator_dtor

// @f4 0x1418e9b20  Havok/common/visualize/hkDebugDisplay.h:103
namespace ns_hkDebugDisplay_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkDebugDisplay_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkDebugDisplay_operator_new

// @f4 0x1418e9b50  Havok/common/visualize/hkDebugDisplay.h:103
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkDebugDisplay_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418e9bb0
namespace ns_hkDebugDisplay_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkDebugDisplay_dtor(void* self);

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
    hkDebugDisplay_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkDebugDisplay_scalar_deleting_dtor

// @f4 0x1418e9c10  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkDebugDisplayHandler_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkDebugDisplayHandler_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkDebugDisplayHandler_clearAndDeallocate

// @f4 0x1418e9c70  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkDebugDisplayHandler_pushBack {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkDebugDisplayHandler;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1418e9c70
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkDebugDisplayHandler*>::_pushBack(hkMemoryAllocator& alloc, hkDebugDisplayHandler* const& t);
}   // namespace ns_hkArrayBase_hkDebugDisplayHandler_pushBack

// @f4 0x1418e9cd0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkDebugDisplayHandler {
// src: PC_PDB_2019 0x140060630 (twin 0x1418e9cd0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_clearAndDeallocate_hkDebugDisplayHandler

// @f4 0x1418e9e10  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkDebugDisplayHandler_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkDebugDisplayHandler_hkContainerHeapAllocator_pushBack

// @f4 0x142ae30a0  Havok/common/visualize/hkDebugDisplay.cpp:574
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkDebugDisplay_m_next;
    extern float hkSingletonRegisterhkDebugDisplay;
}

void init_hkSingletonRegisterhkDebugDisplay() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkDebugDisplay_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkDebugDisplay;
}
