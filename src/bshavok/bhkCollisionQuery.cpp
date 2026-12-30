// Functions of bshavok/bhkCollisionQuery in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <atomic>
#include <limits.h>
#include "BSTArray.h"
#include "havok_base.h"
#include <new>
#include "shared/Alloc.h"
#include "shared/HkReferencedObject.h"
#include "shared/ValueBuffer.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "Setting.h"
#include "hknpCollisionTypes.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "types/hknpShapeCastQuery.h"
#include "types/hknpClosestPointsQuery.h"
#include "types/hknpRayCastQuery.h"
#include "types/hkbEventPayload.h"
#include "types/hknpCollisionQuery.h"
#include "types/bhkCollisionQueryResultHandle.h"
#include "types/bhkCollisionQueryResult.h"
#include "types/hknpCollisionQueryType.h"

// @f4 0x141dbcb40  bshavok/bhkCollisionQuery.cpp:300
namespace ns_bhkCollisionQuery_InitSDM {
class hkMemoryAllocator {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t blockAlloc(uint32_t) = 0;
};
uint64_t hkSemaphore_ctor(uint64_t, uint32_t, uint32_t, uint32_t);

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint64_t ullRayCastRequestedBegin;
extern uint64_t ullRayCastRequestedEnd;
extern uint64_t ullRayCastProcessedBegin;
extern uint64_t ullRayCastProcessedEnd;
extern uint64_t ullRayCastResultBegin;
extern uint64_t ullRayCastResultEnd;
extern uint64_t ullShapeCastRequestedBegin;
extern uint64_t ullShapeCastRequestedEnd;
extern uint64_t ullShapeCastProcessedBegin;
extern uint64_t ullShapeCastProcessedEnd;
extern uint64_t ullShapeCastResultBegin;
extern uint64_t ullShapeCastResultEnd;
extern uint64_t ullClosestRequestedBegin;
extern uint64_t ullClosestRequestedEnd;
extern uint64_t ullClosestProcessedBegin;
extern uint64_t ullClosestProcessedEnd;
extern uint64_t ullClosestResultBegin;
extern uint64_t ullClosestResultEnd;
extern uint64_t pBusyWaitSema;

void bhkCollisionQuery_InitSDM()
{
    const uint32_t value1 = hkMemoryRouter_s_memoryRouter;
    ullRayCastRequestedBegin = static_cast<uint64_t>(0);
    ullRayCastRequestedEnd = static_cast<uint64_t>(0);
    ullRayCastProcessedBegin = static_cast<uint64_t>(0);
    ullRayCastProcessedEnd = static_cast<uint64_t>(0);
    ullRayCastResultBegin = static_cast<uint64_t>(0);
    ullRayCastResultEnd = static_cast<uint64_t>(0);
    ullShapeCastRequestedBegin = static_cast<uint64_t>(0);
    ullShapeCastRequestedEnd = static_cast<uint64_t>(0);
    ullShapeCastProcessedBegin = static_cast<uint64_t>(0);
    ullShapeCastProcessedEnd = static_cast<uint64_t>(0);
    ullShapeCastResultBegin = static_cast<uint64_t>(0);
    ullShapeCastResultEnd = static_cast<uint64_t>(0);
    ullClosestRequestedBegin = static_cast<uint64_t>(0);
    ullClosestRequestedEnd = static_cast<uint64_t>(0);
    ullClosestProcessedBegin = static_cast<uint64_t>(0);
    ullClosestProcessedEnd = static_cast<uint64_t>(0);
    ullClosestResultBegin = static_cast<uint64_t>(0);
    ullClosestResultEnd = static_cast<uint64_t>(0);
    const uint64_t callResult1 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value1)));
    const uint64_t value21 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x58);
    const uint64_t callResult2 = reinterpret_cast<hkMemoryAllocator*>(value21)->blockAlloc(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x8));
    if (!(callResult2 == 0)) {
        const uint64_t callResult3 = hkSemaphore_ctor(callResult2, 0, 0x3e8, 0);
        pBusyWaitSema = callResult3;
        return;
    }
    pBusyWaitSema = static_cast<uint64_t>(0);
    return;
}
}   // namespace ns_bhkCollisionQuery_InitSDM

// @f4 0x141dbcc20  bshavok/bhkCollisionQuery.cpp:325
namespace ns_bhkCollisionQuery_KillSDM {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread's memory router
extern void* pBusyWaitSema;  // the current instance

struct hkMemoryAllocator {
    virtual void Unused0();
    virtual void Unused1();
    virtual void BlockFree(void* block, int size);
};

void hkSemaphore_dtor(void* object);

// Destroys the current instance pBusyWaitSema (hkSemaphore_dtor), returns its 8-byte block to the thread's heap and
// clears the pointer.
void bhkCollisionQuery_KillSDM()
{
    void* instance = pBusyWaitSema;
    if (instance) {
        hkSemaphore_dtor(instance);
        char* router = static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        (*reinterpret_cast<hkMemoryAllocator**>(router + 0x58))->BlockFree(instance, 8);
    }
    pBusyWaitSema = 0;
}
}   // namespace ns_bhkCollisionQuery_KillSDM

// @f4 0x141dbcc70  bshavok/bhkCollisionQuery.cpp:334
namespace ns_bhkCollisionQuery_RequestQuery {
extern unsigned char RequestBufferALock[];
extern uint64_t ullRayCastRequestedBegin;
extern uint64_t ullRayCastRequestedEnd;
extern uint64_t ullShapeCastRequestedBegin;
extern uint64_t ullShapeCastRequestedEnd;
extern uint64_t ullClosestRequestedBegin;
extern uint64_t ullClosestRequestedEnd;
extern unsigned char RayCastRequestA[];
extern unsigned char ShapeCastRequestA[];
extern unsigned char ClosestRequestA[];
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);
uint64_t* bhkCollisionQueryRequest_operator_assign(void*, void*);

uint64_t* bhkCollisionQuery_RequestQuery(uint64_t* a1, int64_t arRequest)
{
  uint64_t u1;
  int i3;

  BSReadWriteLock_LockForWrite(RequestBufferALock);
  i3 = 7;
  u1 = 0xffffffffffffffff;
  if (((uint32_t)(*(uint32_t*)(arRequest + 0x44) & 7) == 0) && (ullRayCastRequestedEnd - ullRayCastRequestedBegin < 0x100)) {
    bhkCollisionQueryRequest_operator_assign(RayCastRequestA + (ullRayCastRequestedEnd & 0xff) * 0x50, (void*)arRequest);
    u1 = ullRayCastRequestedEnd++;
    i3 = 0;
  }
  else if (((uint32_t)(*(uint32_t*)(arRequest + 0x44) & 7) == 1) && (ullShapeCastRequestedEnd - ullShapeCastRequestedBegin < 0x100)) {
    bhkCollisionQueryRequest_operator_assign(ShapeCastRequestA + (ullShapeCastRequestedEnd & 0xff) * 0x50, (void*)arRequest);
    u1 = ullShapeCastRequestedEnd++;
    i3 = 1;
  }
  else if (((uint32_t)(*(uint32_t*)(arRequest + 0x44) & 7) == 2) && (ullClosestRequestedEnd - ullClosestRequestedBegin < 0x100)) {
    bhkCollisionQueryRequest_operator_assign(ClosestRequestA + (ullClosestRequestedEnd & 0xff) * 0x50, (void*)arRequest);
    u1 = ullClosestRequestedEnd++;
    i3 = 2;
  }
  *a1 = (int64_t)i3 << 0x3d | u1 & 0x1fffffffffffffff;
  BSReadWriteLock_UnlockWrite(RequestBufferALock);
  return a1;
}
}   // namespace ns_bhkCollisionQuery_RequestQuery

// @f4 0x141dbcde0  bshavok/bhkCollisionQuery.cpp:987
namespace ns_bhkCollisionQuery_CancelQuery {

extern uint64_t ullRayCastRequestedBegin;
extern uint64_t ullRayCastRequestedEnd;
extern uint8_t RayCastRequestA;
extern uint64_t ullShapeCastRequestedBegin;
extern uint64_t ullShapeCastRequestedEnd;
extern uint8_t ShapeCastRequestA;

void bhkCollisionQueryRequest_Cancel(void* entry);

bool bhkCollisionQuery_CancelQuery(const bhkCollisionQueryResultHandle& arRequestHandle)
{
    uint64_t value = arRequestHandle.ullData;
    uint64_t index = value & 0x1fffffffffffffffULL;
    uint8_t type = (uint8_t)((value >> 0x3d) & 7);
    bool result = false;

    if (type == 0 && index >= ullRayCastRequestedBegin && index <= ullRayCastRequestedEnd)
    {
        uint8_t low = (uint8_t)index;
        void* entry = &RayCastRequestA + (uint64_t)low * 0x50;
        bhkCollisionQueryRequest_Cancel(entry);
        result = true;
    }

    uint64_t value3 = arRequestHandle.ullData;
    uint8_t type2 = (uint8_t)((value3 >> 0x3d) & 7);
    if (type2 == 1 && index >= ullShapeCastRequestedBegin && index <= ullShapeCastRequestedEnd)
    {
        uint8_t low = (uint8_t)index;
        void* entry = &ShapeCastRequestA + (uint64_t)low * 0x50;
        bhkCollisionQueryRequest_Cancel(entry);
        return true;
    }

    return result;
}
}   // namespace ns_bhkCollisionQuery_CancelQuery

// @f4 0x141dbcea0  bshavok/bhkCollisionQuery.cpp:378
namespace ns_bhkCollisionQuery_GetResults {
struct hknpShape;
struct hknpCollisionResult
{
    uint8_t unk00[0x60];
};


enum bhkCollisionQueryType : uint32_t
{
    BHK_QUERY_TYPE_RAYCAST = 0,
    BHK_QUERY_TYPE_SHAPECAST = 1,
    BHK_QUERY_TYPE_CLOSEST = 2
};

struct bhkCollisionQueryResult
{
    const hknpCollisionResult* pCollisionResultA;
    uint32_t uiResultSize;
    bhkCollisionQueryType eQueryType;
};

class bhkCollisionQueryRequest
{
public:
    hkVector4f From;
    hkVector4f To;
    hkVector4f Vec;
    unsigned __int64 CustomCollideLayers;
    hkRefPtr<const hknpShape> spShape;
    uint32_t uiFilter;
    uint8_t ucUnknown44;
    uint8_t ucResultSize;
    uint16_t usUnknown46;
    uint32_t uiResultIdx;
    uint32_t uiUnknown4c;

    bhkCollisionQueryRequest& operator=(const bhkCollisionQueryRequest& arOther);
};


extern BSReadWriteLock RequestBufferALock;

extern unsigned __int64 ullRayCastRequestedBegin;
extern unsigned __int64 ullRayCastRequestedEnd;
extern unsigned __int64 ullRayCastProcessedBegin;
extern unsigned __int64 ullRayCastProcessedEnd;
extern unsigned __int64 ullShapeCastRequestedBegin;
extern unsigned __int64 ullShapeCastRequestedEnd;
extern unsigned __int64 ullShapeCastProcessedBegin;
extern unsigned __int64 ullShapeCastProcessedEnd;
extern unsigned __int64 ullClosestRequestedBegin;
extern unsigned __int64 ullClosestRequestedEnd;
extern unsigned __int64 ullClosestProcessedBegin;
extern unsigned __int64 ullClosestProcessedEnd;

extern bhkCollisionQueryRequest RayCastRequestA[];
extern hknpCollisionResult RayCastResultA[];
extern bhkCollisionQueryRequest ShapeCastRequestA[];
extern hknpCollisionResult ShapeCastResultA[];
extern bhkCollisionQueryRequest ClosestRequestA[];
extern hknpCollisionResult ClosestResultA[];

namespace bhkCollisionQuery
{
    enum ResultsState : uint32_t
    {
        RESULTS_NONE = 0,
        RESULTS_READY = 1,
        RESULTS_PENDING = 2,
        RESULTS_INVALID = 3
    };

    ResultsState GetResults(bhkCollisionQueryResultHandle const& arRequestHandle,
                            bhkCollisionQueryResult& arResults,
                            bhkCollisionQueryRequest* apOriginalRequest);
}

typedef unsigned __int64 u64;

// src: PC_PDB_2019 0x141dbcea0
bhkCollisionQuery::ResultsState bhkCollisionQuery::GetResults(bhkCollisionQueryResultHandle const& arRequestHandle,
                                                             bhkCollisionQueryResult& arResults,
                                                             bhkCollisionQueryRequest* apOriginalRequest)
{
    if (arRequestHandle.ullData != 0xFFFFFFFFFFFFFFFFui64)
    {
        ResultsState eState = RESULTS_INVALID;

        RequestBufferALock.LockForRead();

        const u64 ullHandle = arRequestHandle.ullData;
        const u64 ullIndex = ullHandle & 0x1FFFFFFFFFFFFFFFui64;
        const int iType = static_cast<int>((ullHandle >> 61) & 7);

        u64 ullLower;
        u64 ullUpper;
        u64 ullPendingLower;
        u64 ullPendingUpper;
        const hknpCollisionResult* pResults;
        const bhkCollisionQueryRequest* pSlots;

        switch (iType)
        {
        case 0:
            ullLower = ullRayCastProcessedBegin;
            ullUpper = ullRayCastProcessedEnd;
            ullPendingLower = ullRayCastRequestedBegin;
            ullPendingUpper = ullRayCastRequestedEnd;
            pResults = RayCastResultA;
            pSlots = RayCastRequestA;
            break;
        case 1:
            ullLower = ullShapeCastProcessedBegin;
            ullUpper = ullShapeCastProcessedEnd;
            ullPendingLower = ullShapeCastRequestedBegin;
            ullPendingUpper = ullShapeCastRequestedEnd;
            pResults = ShapeCastResultA;
            pSlots = ShapeCastRequestA;
            break;
        case 2:
            ullLower = ullClosestProcessedBegin;
            ullUpper = ullClosestProcessedEnd;
            ullPendingLower = ullClosestRequestedBegin;
            ullPendingUpper = ullClosestRequestedEnd;
            pResults = ClosestResultA;
            pSlots = ClosestRequestA;
            break;
        default:
            goto done;
        }

        if (ullIndex >= ullLower && ullIndex < ullUpper)
        {
            const bhkCollisionQueryRequest& kSlot = pSlots[static_cast<uint8_t>(ullIndex)];
            if (kSlot.uiResultIdx != 0xFFFFFFFFu)
            {
                arResults.pCollisionResultA = &pResults[kSlot.uiResultIdx];
                eState = RESULTS_READY;
                arResults.uiResultSize = kSlot.ucResultSize;
                arResults.eQueryType = static_cast<bhkCollisionQueryType>(iType);
                if (apOriginalRequest)
                    *apOriginalRequest = kSlot;
            }
        }
        else if (ullIndex >= ullPendingLower && ullIndex <= ullPendingUpper)
        {
            eState = RESULTS_PENDING;
        }

    done:
        RequestBufferALock.UnlockRead();
        return eState;
    }

    return RESULTS_NONE;
}
}   // namespace ns_bhkCollisionQuery_GetResults

// @f4 0x141dbedb0  bshavok/bhkCollisionQuery.cpp:45
namespace ns_bhkCollisionQueryRequest_ctor {
struct bhkCollisionQueryRequest;

struct bhkCollisionQueryRequest
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    uint8_t pad20[0x10];
    void* CustomCollideLayers; // +0x30
    hknpShape* spShape_m_pntr; // +0x38
    unsigned int uiFilter; // +0x40
    unsigned int uiFlags; // +0x44
    unsigned int uiResultIdx; // +0x48
    bhkCollisionQueryRequest();
};


extern __m128 g_vectorfConstants_2_m128_f32_0;

bhkCollisionQueryRequest::bhkCollisionQueryRequest()
{
    this->m0 = g_vectorfConstants_2_m128_f32_0;
    (&this->m10)[0] = g_vectorfConstants_2_m128_f32_0;
    this->CustomCollideLayers = 0;
    this->spShape_m_pntr = 0;
    this->uiFilter = 0;
    this->uiResultIdx = 0xffffffff;
    this->uiFlags = 7;
}
}   // namespace ns_bhkCollisionQueryRequest_ctor

// @f4 0x141dbedf0  bshavok/bhkCollisionQuery.cpp:52
namespace ns_bhkCollisionQueryRequest_ctor_hknpRayCastQuery {
struct Object
{
    uint8_t pad_00[0xC];
    uint32_t filterData;
    uint8_t pad_10[0x10];
    __m128 origin;
    __m128 direction;
};

inline __m128 SplatW(__m128 v)
{
    return _mm_shuffle_ps(v, v, 0xFF);
}

class Object2
{
public:
    Object2(const Object& arQuery, unsigned char aucResultCount);

    __m128 From;
    __m128 To;
    __m128 Vec;
    uint64_t CustomCollideLayers;
    void* spShape;
    uint32_t uiFilter;
    uint32_t uiFlags;
    uint32_t uiResultIdx;
};

// src: PC_PDB_2019 0x141dbedf0
Object2::Object2(const Object& arQuery, unsigned char aucResultCount)
{
    From = arQuery.origin;
    CustomCollideLayers = 0;
    spShape = 0;
    (&uiFilter)[0] = arQuery.filterData;
    uiFlags = 0;
    reinterpret_cast<uint8_t*>(&uiFlags)[1] = 0;
    uiResultIdx = 0xFFFFFFFF;
    uiFlags |= aucResultCount << 8;
    To = _mm_add_ps(_mm_mul_ps(SplatW(_mm_load_ps(reinterpret_cast<const float*>(&arQuery.direction))), arQuery.direction), arQuery.origin);
}
}   // namespace ns_bhkCollisionQueryRequest_ctor_hknpRayCastQuery

// @f4 0x141dbee40  bshavok/bhkCollisionQuery.cpp:62
namespace ns_bhkCollisionQueryRequest_ctor_hknpShapeCastQuery {


struct hknpCollisionQuery
{
    char pad00[0x0c];
    uint32_t m_filterInfo;          // 0x0c
    char pad10[0x20 - 0x10];
};

struct hkcdRay
{
    hkVector4f m_origin;            // 0x00
    hkVector4f m_direction;         // 0x10  (w = length)
    hkVector4f m_invDirection;

    void getEndPoint(hkVector4f& endOut) const throw()
    {
        endOut.setAddMul(m_origin, m_direction, m_direction.getComponent<3>());
    }
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    const hknpShape* m_shape;       // 0x20
    void* m_shapePad;
    hkcdRay m_ray;                  // 0x30
    char pad60[0x80 - 0x60];
};

class bhkCollisionQueryRequest
{
public:
    bhkCollisionQueryRequest(const hknpShapeCastQuery& arQuery, const hkRotationf& arShapeRotation, unsigned char aucResultCount) throw();

    hkVector4f From;                // 0x00
    hkVector4f To;                  // 0x10
    hkVector4f Vec;                 // 0x20
    unsigned __int64 CustomCollideLayers;   // 0x30
    hkRefPtr<hknpShape> spShape;    // 0x38
    uint32_t uiFilter;              // 0x40
    uint32_t uiFlags;               // 0x44
    uint32_t uiResultIdx;           // 0x48
};

// src: PC_PDB_2019 0x141dbee40
bhkCollisionQueryRequest::bhkCollisionQueryRequest(const hknpShapeCastQuery& arQuery, const hkRotationf& arShapeRotation, unsigned char aucResultCount) throw()
    : From(arQuery.m_ray.m_origin.m_quad), CustomCollideLayers(0), spShape((hknpShape*)arQuery.m_shape)
{
    uiFilter = arQuery.m_filterInfo;
    uiFlags = 0;
    uiResultIdx = 0xffffffff;
    arQuery.m_ray.getEndPoint(To);
    uiFlags = 1;
    uiFlags &= 0xffff00ff;
    uiFlags |= aucResultCount << 8;
    hkQuaternionf rot;
    rot.set(arShapeRotation);
    Vec.m_quad = rot.m_vec.m_quad;
}
}   // namespace ns_bhkCollisionQueryRequest_ctor_hknpShapeCastQuery

// @f4 0x141dbef00  bshavok/bhkCollisionQuery.cpp:73
namespace ns_bhkCollisionQueryRequest_ctor_hknpClosestPointsQuery {

struct HkReferencedObject
{
    void* vtable;
    unsigned int m_memSizeAndRefCount;
};

struct hknpClosestPointsQuery
{
    unsigned char m_padding0[0x0c];
    unsigned int m_filterInfo;
    unsigned char m_padding1[0x10];
    hknpShape* m_shape;
    float m_maxDistance;
    hknpBody* m_body;
};

extern "C" __m128 g_vectorfConstants_2_m128_f32_0;
extern "C" void hkQuaternionf_set(hkQuaternionf* result, const hkRotationf& rotation);

class bhkCollisionQueryRequest
{
public:
    hkVector4f From;
    hkVector4f To;
    hkVector4f Vec;
    unsigned __int64 CustomCollideLayers;
    hknpShape* spShape;
    unsigned int uiFilter;
    union
    {
        unsigned int uiFlags;
        struct
        {
            unsigned int flagBits : 8;
            unsigned int resultCount : 8;
            unsigned int reservedBits : 16;
        };
        unsigned char uiFlagsBytes[4];
    };
    unsigned int uiResultIdx;

    // src: PC_PDB_2019 0x141dbef00
    bhkCollisionQueryRequest(const hknpClosestPointsQuery& arQuery, const hkTransformf& arTransform, unsigned char aucResultCount);
};

// src: PC_PDB_2019 0x141dbef00
bhkCollisionQueryRequest::bhkCollisionQueryRequest(const hknpClosestPointsQuery& arQuery, const hkTransformf& arTransform, unsigned char aucResultCount)
{
    From = arTransform.getTranslation();
    To.m_quad = g_vectorfConstants_2_m128_f32_0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    CustomCollideLayers = 0;

    hknpShape* shape = arQuery.m_shape;
    HkReferencedObject* shapeObject = reinterpret_cast<HkReferencedObject*>(shape);
    if (shapeObject != nullptr && static_cast<unsigned short>(shapeObject->m_memSizeAndRefCount >> 16) != 0)
    {
        long* count = reinterpret_cast<long*>(&shapeObject->m_memSizeAndRefCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *count;
            newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
        } while (_InterlockedCompareExchange(count, newValue, oldValue) != oldValue);
    }
    spShape = shape;

    unsigned int filter = arQuery.m_filterInfo;
    unsigned int count = aucResultCount;
    uiFlags = 2;
    uiFilter = filter;
    resultCount = 0;
    uiFlags |= count << 8;
    uiResultIdx = 0xffffffff;

    hkQuaternionf rot;
    hkQuaternionf_set(&rot, arTransform.getRotation());
    Vec = rot.m_vec;

    __m128 distance = _mm_load_ss(&arQuery.m_maxDistance);
    To.m_quad = _mm_shuffle_ps(distance, distance, 0);
}
}   // namespace ns_bhkCollisionQueryRequest_ctor_hknpClosestPointsQuery

// @f4 0x141dbefc0  bshavok/bhkCollisionQuery.cpp:86
namespace ns_bhkCollisionQueryRequest_ctor_hkVector4f_float_uint {
extern __m128 g_vectorfConstants_2_m128_f32_0;

class bhkCollisionQueryRequest
{
public:
    __m128 From;
    __m128 To;
    __m128 Vec;
    uint64_t CustomCollideLayers;
    hknpShape* spShape;
    uint32_t uiFilter;
    uint32_t uiFlags;
    uint32_t uiResultIdx;
};

bhkCollisionQueryRequest* bhkCollisionQueryRequest_ctor(bhkCollisionQueryRequest* thisPtr, const __m128& arTranslWS, float afRadius, uint32_t auiFilter, uint8_t aucResultCount)
{
    thisPtr->From = arTranslWS;
    (&thisPtr->To)[0] = g_vectorfConstants_2_m128_f32_0;
    thisPtr->CustomCollideLayers = 0;
    (&thisPtr->spShape)[0] = nullptr;
    thisPtr->uiFlags = 2;
    *((uint8_t*)&thisPtr->uiFlags + 1) = 0;
    uint32_t flags = aucResultCount;
    flags |= 0x100;
    thisPtr->uiFilter = auiFilter;
    (&thisPtr->uiResultIdx)[0] = 0xffffffff;
    flags <<= 8;
    thisPtr->uiFlags |= flags;
    *((float*)&thisPtr->To + 0) = afRadius;
    return thisPtr;
}
}   // namespace ns_bhkCollisionQueryRequest_ctor_hkVector4f_float_uint

// @f4 0x141dbf010  bshavok/bhkCollisionQuery.cpp:99
namespace ns_bhkCollisionQueryRequest_ctor_hkVector4f_float_uint_2 {
class hkVector4f { public: __m128 m_quad; hkVector4f() {} hkVector4f(const hkVector4f& other) : m_quad(other.m_quad) {} };
class bhkCollisionQueryRequest {
public:
    hkVector4f From, To, Vec;
    unsigned __int64 CustomCollideLayers;
    const hknpShape* spShape;
    unsigned uiFilter, uiFlags, uiResultIdx;
    bhkCollisionQueryRequest(const hkVector4f&, const hkVector4f&, float, unsigned, unsigned char);
};
// src: PC_PDB_2019 0x141dbf010
bhkCollisionQueryRequest::bhkCollisionQueryRequest(const hkVector4f& arCapsuleVertex1, const hkVector4f& arCapsuleVertex2, float afRadius, unsigned auiFilter, unsigned char aucResultCount)
    : From(arCapsuleVertex1), To(arCapsuleVertex2), CustomCollideLayers(0), spShape(0), uiFilter(auiFilter), uiFlags(2), uiResultIdx(~0u)
{
    uiFlags &= ~0xff00u;
    uiFlags |= (unsigned(aucResultCount) | 0x100u) << 8;
    if (_mm_movemask_ps(_mm_cmpneq_ps(arCapsuleVertex1.m_quad, arCapsuleVertex2.m_quad)) & 7) {
        __m128 radii = _mm_set1_ps(afRadius);
        To.m_quad = _mm_shuffle_ps(To.m_quad, _mm_unpackhi_ps(To.m_quad, radii), 0xc4);
    } else {
        To.m_quad = _mm_set_ps(0, 0, 0, afRadius);
    }
}
}   // namespace ns_bhkCollisionQueryRequest_ctor_hkVector4f_float_uint_2

// @f4 0x141dbf0a0  bshavok/bhkCollisionQuery.cpp:114
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_bhkCollisionQueryRequest_InitializeCommand_hknpRayCastQuery {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpCollisionFilter;

struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;

	__forceinline void setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
	{
		hkVector4f dir; dir.setXYZ_W(direction, fraction);
		dir.zeroIfTrue(dir.equalZero());
		hkVector4f invDir; invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
		invDir.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
		m_direction = dir;
		m_invDirection = invDir;
	}

	__forceinline void setEndPoints(hkVector4fParameter start, hkVector4fParameter end)
	{
		hkVector4f direction; direction.setSub(end, start);
		setDirection(direction, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
		m_origin = start;
	}
};

struct hknpCollisionQuery
{
	hknpCollisionFilter* m_filter;
	hkUint16 m_shapeTagCodec;
	hkUint32 m_filterData;
	void* m_userData;
	hkUint8 m_levelOfDetail;

	hknpCollisionQuery()
	{
		m_shapeTagCodec = 0xffff;
		m_filterData = 0;
		m_userData = 0;
		m_filter = 0;
		m_levelOfDetail = 0;
	}
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;
	hkUint32 m_flags;
};

class bhkCollisionQueryRequest
{
public:
	bool InitializeCommand(hknpRayCastQuery& arQuery) const;

	hkVector4f From;
	hkVector4f To;
	hkVector4f Vec;
	hkUint64 CustomCollideLayers;
	const hknpShape* spShape;
	hkUint32 uiFilter;
	hkUint32 uiFlags;
	hkUint32 uiResultIdx;
};

// src: PC_PDB_2019 0x141dbf0a0
bool bhkCollisionQueryRequest::InitializeCommand(hknpRayCastQuery& arQuery) const
{
	if (!(uiFlags & 7))
	{
		arQuery.m_ray.setEndPoints(From, To);
		arQuery.m_filterData = uiFilter;
		return true;
	}
	return false;
}
}   // namespace ns_bhkCollisionQueryRequest_InitializeCommand_hknpRayCastQuery
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141dbf150  bshavok/bhkCollisionQuery.cpp:127
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_bhkCollisionQueryRequest_InitializeCommand_hknpShapeCastQuery {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpCollisionFilter;

struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;

	__forceinline void setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
	{
		hkVector4f dir; dir.setXYZ_W(direction, fraction);
		dir.zeroIfTrue(dir.equalZero());
		hkVector4f invDir; invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
		invDir.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
		m_direction = dir;
		m_invDirection = invDir;
	}

	__forceinline void setEndPoints(hkVector4fParameter start, hkVector4fParameter end)
	{
		hkVector4f direction; direction.setSub(end, start);
		setDirection(direction, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
		m_origin = start;
	}
};

struct hknpCollisionQuery
{
	hknpCollisionFilter* m_filter;
	hkUint16 m_shapeTagCodec;
	hkUint32 m_filterData;
	void* m_userData;
	hkUint8 m_levelOfDetail;

	hknpCollisionQuery()
	{
		m_shapeTagCodec = 0xffff;
		m_filterData = 0;
		m_userData = 0;
		m_filter = 0;
		m_levelOfDetail = 0;
	}
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkcdRay m_ray;
	hkPadSpu<float> m_accuracy;
	hkPadSpu<float> m_startTolerance;
	hkPadSpu<float> m_hitTolerance;
	hkPadSpu<const hknpBody*> m_body;
};

class bhkCollisionQueryRequest
{
public:
	bool InitializeCommand(hknpShapeCastQuery& arQuery, hkRotationf& arQueryShapeOrientation) const;

	hkVector4f From;
	hkVector4f To;
	hkVector4f Vec;
	hkUint64 CustomCollideLayers;
	const hknpShape* spShape;
	hkUint32 uiFilter;
	hkUint32 uiFlags;
	hkUint32 uiResultIdx;
};

// src: PC_PDB_2019 0x141dbf150
bool bhkCollisionQueryRequest::InitializeCommand(hknpShapeCastQuery& arQuery, hkRotationf& arQueryShapeOrientation) const
{
	if ((uiFlags & 7) == 1)
	{
		arQuery.m_ray.setEndPoints(From, To);
		arQuery.m_filterData = uiFilter;
		arQuery.m_shape = spShape;
		hkQuaternionf rot;
		rot.m_vec = Vec;
		arQueryShapeOrientation.set(rot);
		return true;
	}
	return false;
}
}   // namespace ns_bhkCollisionQueryRequest_InitializeCommand_hknpShapeCastQuery
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141dbf500  bshavok/bhkCollisionQuery.cpp:181
namespace ns_bhkCollisionQueryResult_HasHit {
struct hknpCollisionResult {
    char unused0[0x58];
    uint32_t active;
    char unused5c[4];
};

struct bhkCollisionQueryResult {
    hknpCollisionResult* pCollisionResultA;
    uint32_t uiResultSize;
    bool HasHit() const;
};

// Answers whether any item of the array is active (+0x58).
bool bhkCollisionQueryResult::HasHit() const
{
    bool found = false;
    if (uiResultSize && pCollisionResultA) {
        for (uint32_t i = 0; i < uiResultSize && !found; ++i) {
            found = pCollisionResultA[i].active != 0;
        }
    }
    return found;
}
}   // namespace ns_bhkCollisionQueryResult_HasHit

// @f4 0x141dbf540  bshavok/bhkCollisionQuery.cpp:193
struct CountedItem
{
    char pad00[0x58];
    uint32_t flag;
    char pad5c[0x60 - 0x5c];
};

struct CountedArray
{
    CountedItem* items;
    uint32_t count;
};

int bhkCollisionQueryResult_GetHitCount(CountedArray* array)
{
    int result = 0;
    uint32_t count = array->count;
    if (count == 0)
        return result;
    CountedItem* item = array->items;
    if (item == 0)
        return result;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item->flag != 0)
            ++result;
        item = (CountedItem*)((char*)item + 0x60);
    }
    return result;
}

// @f4 0x141dbf580  bshavok/bhkCollisionQuery.cpp:216
namespace ns_bhkCollisionQueryResult_FillCollector_hknpAllHitsCollector {
struct hknpCollisionResult
{
	char pad00[0x58];
	unsigned int uiHitBody;
	char pad5C[4];
};

class hknpCollisionQueryCollector
{
public:
	virtual ~hknpCollisionQueryCollector();
	virtual void reset();
	virtual void unk10();
	virtual void addHit(const hknpCollisionResult& arResult);
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
};

enum bhkCollisionQueryType {};

struct bhkCollisionQueryResult
{
	bool FillCollector(hknpAllHitsCollector& arHitCollector) const;

	const hknpCollisionResult* pCollisionResultA;
	unsigned int uiResultSize;
	bhkCollisionQueryType eQueryType;
};

// src: PC_PDB_2019 0x141dbf580
bool bhkCollisionQueryResult::FillCollector(hknpAllHitsCollector& arHitCollector) const
{
	bool bResult = false;
	if (pCollisionResultA)
	{
		unsigned int uiHits = 0;
		if (uiResultSize)
		{
			for (unsigned int i = 0; i < uiResultSize; ++i)
			{
				if (pCollisionResultA[i].uiHitBody != 0)
					++uiHits;
			}
		}
		for (unsigned int i = 0; i < uiHits; ++i)
			arHitCollector.addHit(pCollisionResultA[i]);
		bResult = true;
	}
	return bResult;
}
}   // namespace ns_bhkCollisionQueryResult_FillCollector_hknpAllHitsCollector

// @f4 0x141dbf620  bshavok/bhkCollisionQuery.cpp:204
// src: PC_PDB_2019 0x141dbf620

struct hknpCollisionResult
{
    unsigned char   m_data[0x58];
    unsigned int    m_flags;
    unsigned char   m_tail[4];
};

class hknpClosestHitCollector
{
public:
    virtual ~hknpClosestHitCollector();
    virtual void reset();
    virtual int getNumHits() const;
    virtual void addHit(const hknpCollisionResult& arHit);
};


bool bhkCollisionQueryResult::FillCollector(hknpClosestHitCollector& arHitCollector) const
{
    if (pCollisionResultA)
    {
        unsigned int uiHits = 0;
        const hknpCollisionResult* pResult = pCollisionResultA;
        size_t i = uiResultSize;
        if (uiResultSize)
        {
            do
            {
                if (pResult->m_flags)
                    ++uiHits;
                ++pResult;
            } while (--i);
        }

        if (uiHits)
            arHitCollector.addHit(*pCollisionResultA);

        return true;
    }
    return false;
}

// @f4 0x141dbf680  bshavok/bhkCollisionQuery.cpp:461
namespace ns_InitializeCollisionFilter {
// src: PC_PDB_2019 0x141dbf680
class hkMemoryAllocator {};

struct hknpCollisionFilter {
    void* vtable;
};

struct ReadAccessScope {
    hknpThreadSafetyCheck* pCheck;
    explicit ReadAccessScope(hknpThreadSafetyCheck& check) : pCheck(&check) { pCheck->acquireReadAccess(); }
    ~ReadAccessScope() { pCheck->releaseReadAccess(); }
};

struct hknpWorld {
    uint64_t reserved0[0x5e8 / 8];
    hknpCollisionFilter* m_collisionFilter;
};

struct hknpBSWorld {
    uint64_t reserved0[0x150 / 8];
    hknpWorld* m_world;
    uint64_t reserved1[(0x690 - 0x158) / 8];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

struct bhkWorld {
    uint64_t reserved0[0x60 / 8];
    hknpBSWorld* spWorldNP;
};

struct hknpQueryFilterData {
    uint32_t m_filterInfo;
    uint32_t m_extra;
    uint64_t m_rest;
};

struct hknpCollisionQuery {
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

struct bhkCollisionQueryRequest {
    uint64_t reserved0[6];
    uint64_t CustomCollideLayers;
};

struct hknpBSCustomCollisionFilter {
    volatile void* vtable;
    volatile uint32_t m_filterInfo;
    volatile uint32_t reserved0;
    volatile unsigned char m_queryType;
    volatile unsigned char reserved1[7];
    volatile uint64_t m_collideLayers;
    volatile uint32_t m_customFilterInfo;
    volatile unsigned char m_flag;
    volatile unsigned char reserved2[3];
};

template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacity;
    T* m_localMemory;
    int m_initialCapacity;
};

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int itemSize);
};

extern "C" {
extern char hknpBSCustomCollisionFilter_vftable[];
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern uint32_t hknpBSCustomCollisionFilter_QueryFilterValueSC;
}

void InitializeCollisionFilter(hknpCollisionQuery& arCollisionQuery,
                   const bhkCollisionQueryRequest& arQueryRequest,
                   const bhkWorld& arWorld,
                   hkLocalArray<hknpBSCustomCollisionFilter>& arCustomCollisionFilterA)
{
    if (arQueryRequest.CustomCollideLayers == 0)
    {
        hknpBSWorld* pWorldNP = arWorld.spWorldNP;
        hknpCollisionFilter* pFilter;
        {
            ReadAccessScope scope(pWorldNP->m_threadSafetyCheck);
            pFilter = pWorldNP->m_world->m_collisionFilter;
        }
        arCollisionQuery.m_filter = pFilter;
        return;
    }

    if (arCustomCollisionFilterA.m_size == (arCustomCollisionFilterA.m_capacity & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, &arCustomCollisionFilterA,
                                  sizeof(hknpBSCustomCollisionFilter));

    hknpBSCustomCollisionFilter* pDefault =
        &arCustomCollisionFilterA.m_data[arCustomCollisionFilterA.m_size];
    if (pDefault)
    {
        pDefault->m_filterInfo = 0xffff0001;
        pDefault->m_queryType = hknpCollisionQueryType::GET_CLOSEST_POINTS;
        pDefault->vtable = hknpBSCustomCollisionFilter_vftable;
        pDefault->m_collideLayers = 0;
        pDefault->m_customFilterInfo = 0;
        pDefault->m_flag = 0;
    }

    hknpBSCustomCollisionFilter* pFilter =
        &arCustomCollisionFilterA.m_data[arCustomCollisionFilterA.m_size];
    arCustomCollisionFilterA.m_size = arCustomCollisionFilterA.m_size + 1;
    const uint64_t layers = arQueryRequest.CustomCollideLayers;
    pFilter->m_customFilterInfo = 0;
    pFilter->m_collideLayers = layers;
    pFilter->m_queryType = hknpCollisionQueryType::GET_CLOSEST_POINTS;
    pFilter->m_flag = 0;
    pFilter->m_customFilterInfo = arCollisionQuery.m_filterData.m_extra;
    uint32_t newExtra = hknpBSCustomCollisionFilter_QueryFilterValueSC;
    arCollisionQuery.m_filter = reinterpret_cast<hknpCollisionFilter*>(pFilter);
    arCollisionQuery.m_filterData.m_extra = newExtra;
}
}   // namespace ns_InitializeCollisionFilter

// @f4 0x141dbf9e0  Havok/common/base/container/array/hkArrayUtil.inl:66
// Stand-in for hknpBSCustomCollisionFilter: a vtable pointer followed by the
// remaining fields of the 40-byte object.
struct CollisionFilter {
    virtual ~CollisionFilter() {}

    unsigned char data[32];
};

void hkArrayUtil_destruct_hknpBSCustomCollisionFilter(CollisionFilter* t, int n) {
    for (int i = n - 1; i >= 0; --i) {
        (t[i].~CollisionFilter)();
    }
}

// @f4 0x141dbfa60  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hknpShape {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)

// Takes numElements Ts from the thread's Havok stack allocator; what names the use.  src: modding community (Buffout 4 PDB)
template <>
hknpShape** hkAllocateStack<hknpShape*>(int numElements, const char* what)
{
    return hkAllocateStackInline<hknpShape*>(numElements);
}
}   // namespace ns_hkAllocateStack_hknpShape

// @f4 0x141dbfab0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hknpClosestPointsQuery {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ScratchHeap
{
    char pad00[0x10];
    int limit;              // 0x10
    char* cursor;           // 0x18
    char* end;              // 0x20
};

void* hkLifoAllocator_allocateFromNewSlab(ScratchHeap* heap, int size);

void* hkAllocateStack_hknpClosestPointsQuery(int n)
{
    ScratchHeap* heap = (ScratchHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = (n * 0x38 + 0x7f) & ~0x7f;
    char* mem = heap->cursor;
    char* newCursor = mem + bytes;
    if (bytes <= heap->limit && newCursor <= heap->end)
    {
        heap->cursor = newCursor;
        return mem;
    }
    return hkLifoAllocator_allocateFromNewSlab(heap, bytes);
}
}   // namespace ns_hkAllocateStack_hknpClosestPointsQuery

// @f4 0x141dbfb00  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hknpRayCastQuery {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}


// Takes numElements Ts from the thread's Havok stack allocator; what names the use.  src: modding community (Buffout 4 PDB)
template <>
hknpRayCastQuery* hkAllocateStack<hknpRayCastQuery>(int numElements, const char* what)
{
    return hkAllocateStackInline<hknpRayCastQuery>(numElements);
}
}   // namespace ns_hkAllocateStack_hknpRayCastQuery

// @f4 0x141dbfb50  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hknpShapeCastQuery {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

// The per-thread scrap heap: the size threshold, the bump pointer and the
// end of the current block.  src: reasoned name (ScrapHeap)
struct ScrapHeap
{
    uint8_t m_auGap00[0x10];  // 0x00
    int32_t m_iThreshold;     // 0x10
    uint8_t m_auGap14[4];     // 0x14
    char* m_pBump;            // 0x18
    char* m_pEnd;             // 0x20
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(ScrapHeap* heap, int32_t size);

// Allocates a run of 128-byte units from the thread's scrap heap; asks the
// heap to grow when the run is too large or does not fit.  src: reasoned name
void* ScrapHeap_Allocate(int32_t n)
{
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);

    int32_t size = (n * 128 + 0x7f) & ~0x7f;

    char* pOld = heap->m_pBump;
    char* pNew = pOld + size;
    if (size > heap->m_iThreshold || pNew > heap->m_pEnd)
        return hkLifoAllocator_allocateFromNewSlab(heap, size);

    heap->m_pBump = pNew;
    return pOld;
}
}   // namespace ns_hkAllocateStack_hknpShapeCastQuery

// @f4 0x141dbfba0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkRotationf {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// class key unknown (no RTTI)
struct hkRotationf {
    uint8_t data[0x30];  // src: reasoned (the size the code uses)
};

// Takes numElements Ts from the thread's Havok stack allocator; what names the use.  src: modding community (Buffout 4 PDB)
template <>
hkRotationf* hkAllocateStack<hkRotationf>(int numElements, const char* what)
{
    return hkAllocateStackInline<hkRotationf>(numElements);
}
}   // namespace ns_hkAllocateStack_hkRotationf

// @f4 0x141dbfbf0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkTransformf {
// TLS index of the per-thread scratch arena.  src: shared symbol map (hkMemoryRouter_s_memoryRouter).
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Grows the thread-local arena when a request does not fit.  src: callee address.
void* hkLifoAllocator_allocateFromNewSlab(void* arena, int bytes);

// Per-thread scratch arena header.
struct ThreadScratchArena {
    uint64_t unk00;    // +0x00
    uint64_t unk08;    // +0x08
    int limit;         // +0x10  largest request served directly from the arena
    int unk14;         // +0x14
    char* cur;         // +0x18  next free address
    char* end;         // +0x20  end of the arena
};

// Allocates a scratch block from the caller's thread-local arena.  src: reasoned name.
void* hkAllocateStack_hkTransformf(int n)
{
    ThreadScratchArena* arena = (ThreadScratchArena*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = n * 64;
    bytes += 0x7f;
    bytes &= ~0x7f;
    char* old = arena->cur;
    char* next = old + bytes;
    if (bytes > arena->limit || (uintptr_t)next > (uintptr_t)arena->end)
        return hkLifoAllocator_allocateFromNewSlab(arena, bytes);
    arena->cur = next;
    return old;
}
}   // namespace ns_hkAllocateStack_hkTransformf

// @f4 0x141dbfc40  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hknpBSCustomCollisionFilter {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hknpBSCustomCollisionFilter {
    uint8_t data[0x28];  // src: reasoned (the size the code uses)
};

// Takes numElements Ts from the thread's Havok stack allocator; what names the use.  src: modding community (Buffout 4 PDB)
template <>
hknpBSCustomCollisionFilter* hkAllocateStack<hknpBSCustomCollisionFilter>(int numElements, const char* what)
{
    return hkAllocateStackInline<hknpBSCustomCollisionFilter>(numElements);
}
}   // namespace ns_hkAllocateStack_hknpBSCustomCollisionFilter

// @f4 0x141dbfc90  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hknpShape {
extern "C" DWORD hkMemoryRouter_s_memoryRouter;


class hkLifoAllocator
{
public:
    void blockFree(void* p, int numBytes)
    {
        int aligned = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && (char*)p + aligned == m_current && m_first != p)
        {
            m_current = (char*)p;
        }
        else
        {
            slowBlockFree(p, aligned);
        }
    }

protected:
    void slowBlockFree(void* p, int numBytes);

private:
    unsigned char m_reserved[0x10];
    int m_slabSize;
    unsigned char m_reserved2[4];
    char* m_current;
    char* m_slabEnd;
    char* m_first;
};

// src: PC_PDB_2019 0x141dbfc90
template <typename T>
void hkDeallocateStack(T* ptr, int n)
{
    int numBytes = (int(n * sizeof(T)) + 0x7f) & ~0x7f;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    allocator->blockFree(ptr, numBytes);
}

template void hkDeallocateStack<hknpShape const*>(hknpShape const**, int);
}   // namespace ns_hkDeallocateStack_hknpShape

// @f4 0x141dbfd00  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hknpClosestPointsQuery {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hknpClosestPointsQuery>(hknpClosestPointsQuery* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hknpClosestPointsQuery)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_hknpClosestPointsQuery

// @f4 0x141dbfd70  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hknpRayCastQuery {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hknpRayCastQuery>(hknpRayCastQuery* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hknpRayCastQuery)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_hknpRayCastQuery

// @f4 0x141dbfde0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hknpShapeCastQuery {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hknpShapeCastQuery>(hknpShapeCastQuery* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hknpShapeCastQuery)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_hknpShapeCastQuery

// @f4 0x141dbfe50  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkRotationf {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkRotationf>(hkRotationf* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkRotationf)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_hkRotationf

// @f4 0x141dbfec0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkTransformf {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkTransformf>(hkTransformf* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkTransformf)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_hkTransformf

// @f4 0x141dbff30  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hknpBSCustomCollisionFilter {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter; // hkMemoryRouter thread-local index

// The per-thread stack allocator, the first member of hkMemoryRouter.
struct hkLifoAllocatorState {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

void hkLifoAllocator_slowBlockFree(hkLifoAllocatorState* allocator, void* p, int numBytes);

// src: reasoned name (frees a stack block of 40-byte elements, rounded to 128 bytes, from the thread's LIFO allocator)
void hkDeallocateStack40(void* ptr, int n)
{
    int numBytes = (n * 40 + 127) & ~127;
    hkLifoAllocatorState* lifo = static_cast<hkLifoAllocatorState*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedBytes = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && static_cast<char*>(ptr) + alignedBytes == lifo->m_cur && lifo->m_firstNonLifoEnd != ptr) {
        lifo->m_cur = ptr;
    } else {
        hkLifoAllocator_slowBlockFree(lifo, ptr, alignedBytes);
    }
}
}   // namespace ns_hkDeallocateStack_hknpBSCustomCollisionFilter

// @f4 0x141dc0120  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hknpShape_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Per-thread scrap heap cursor; only the fields the fast path reads are named.
struct ScrapHeapCursor {
    uint8_t reserved[0x10];
    int32_t limit;
    uint8_t* cursor;
    uint8_t* end;
};

// Array header written by this function: data pointer, element count, owner flag and capacity.
struct ScrapArrayHeader {
    void* data;
    uint32_t size;
    int32_t flags;
    void* block;
    int32_t capacity;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
void* hkLifoAllocator_allocateFromNewSlab(ScrapHeapCursor* heap, int32_t bytes);

ScrapArrayHeader* hkLocalArray_hknpShape_ctor(ScrapArrayHeader* self, int32_t capacity)
{
    uint8_t* block = nullptr;
    self->flags = 0x80000000;
    self->capacity = capacity;
    self->data = block;
    self->size = 0;

    if (capacity != 0) {
        ScrapHeapCursor* heap = static_cast<ScrapHeapCursor*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t bytes = (capacity * 8 + 0x7f) & -0x80;
        uint8_t* cursor = heap->cursor;
        uint8_t* next = cursor + bytes;
        if (bytes > heap->limit || next > heap->end) {
            block = static_cast<uint8_t*>(hkLifoAllocator_allocateFromNewSlab(heap, bytes));
        } else {
            heap->cursor = next;
            block = cursor;
        }
    }

    self->data = block;
    self->block = block;
    self->flags = capacity | static_cast<int32_t>(0x80000000u);
    return self;
}
}   // namespace ns_hkLocalArray_hknpShape_ctor

// @f4 0x141dc01b0  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hknpClosestPointsQuery_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}


// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpClosestPointsQuery>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpClosestPointsQuery>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hknpClosestPointsQuery_ctor

// @f4 0x141dc0230  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hknpRayCastQuery_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}


// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpRayCastQuery>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpRayCastQuery>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hknpRayCastQuery_ctor

// @f4 0x141dc02b0  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hknpShapeCastQuery_ctor {
// hkLocalArray<hknpShapeCastQuery>::hkLocalArray(int capacity)  // src: PC_PDB_2019 0x141dc02b0

extern "C" unsigned hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter TLS slot index  // src: PDB 1.10.155
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkLifoAllocator
{
    char pad0[0x10];
    int m_slabSize;    // 0x10  // src: PDB 1.10.155
    char pad14[4];
    void* m_cur;       // 0x18  // src: PDB 1.10.155
    void* m_end;       // 0x20  // src: PDB 1.10.155
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // allocateFromNewSlab  // src: PDB 1.10.155
};

static void* allocateStack(int capacity)
{
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int numBytes = (capacity * 128 + 127) & 0xFFFFFF80;
    void* cur = allocator->m_cur;
    void* next = (char*)cur + numBytes;
    if (numBytes > allocator->m_slabSize || next > allocator->m_end)
        return allocator->hkLifoAllocator_allocateFromNewSlab(numBytes);
    allocator->m_cur = next;
    return cur;
}

struct hkLocalArrayShapeCastQuery
{
    void* m_data;            // 0x0
    int m_size;              // 0x8
    int m_capacityAndFlags;  // 0xc
    void* m_localMemory;     // 0x10
    int m_initialCapacity;   // 0x18
};

hkLocalArrayShapeCastQuery* hkLocalArray_hknpShapeCastQuery_ctor(hkLocalArrayShapeCastQuery* self, int capacity)
{
    self->m_capacityAndFlags = 0x80000000;
    self->m_initialCapacity = capacity;
    self->m_data = nullptr;
    self->m_size = 0;

    void* data = capacity ? allocateStack(capacity) : nullptr;
    self->m_data = data;
    self->m_localMemory = data;
    self->m_capacityAndFlags = capacity | 0x80000000;
    return self;
}
}   // namespace ns_hkLocalArray_hknpShapeCastQuery_ctor

// @f4 0x141dc0330  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkRotationf_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}


// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkRotationf>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkRotationf>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hkRotationf_ctor

// @f4 0x141dc03b0  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkTransformf_ctor {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct ScratchArena
{
    uint64_t backingState[2];
    int32_t maxBumpSize;
    char* cursor;
    char* limit;
};

char* hkLifoAllocator_allocateFromNewSlab(ScratchArena* arena, int32_t bytes);

inline char* AllocateScratch(ScratchArena* arena, int32_t bytes)
{
    char* current = arena->cursor;
    char* next = current + bytes;
    if (bytes > arena->maxBumpSize || next > arena->limit)
    {
        return hkLifoAllocator_allocateFromNewSlab(arena, bytes);
    }
    arena->cursor = next;
    return current;
}

struct ScratchArray
{
    char* data;
    int32_t size;
    int32_t capacityAndFlags;
    char* initialStorage;
    int32_t initialCapacity;
};

ScratchArray* hkLocalArray_hkTransformf_ctor(ScratchArray* array, int32_t capacity)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = INT_MIN;
    array->initialCapacity = capacity;

    char* storage = 0;
    if (capacity)
    {
        ScratchArena* arena = static_cast<ScratchArena*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        storage = AllocateScratch(arena, (capacity * 64 + 127) & -128);
    }
    array->data = storage;
    array->initialStorage = storage;
    array->capacityAndFlags = capacity | INT_MIN;
    return array;
}
}   // namespace ns_hkLocalArray_hkTransformf_ctor

// @f4 0x141dc0430  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hknpBSCustomCollisionFilter_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// src: RTTI (class key)
class hknpBSCustomCollisionFilter {
    uint8_t data[0x28];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpBSCustomCollisionFilter>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpBSCustomCollisionFilter>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hknpBSCustomCollisionFilter_ctor

// @f4 0x141dc0570  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpShape_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hknpShape_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hknpShape_hkContainerHeapAllocator_dtor

// @f4 0x141dc05d0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpClosestPointsQuery_hkContainerHeapAllocator_dtor {
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0x38);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace ns_hkArray_hknpClosestPointsQuery_hkContainerHeapAllocator_dtor

// @f4 0x141dc0630  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpRayCastQuery_hkContainerHeapAllocator_dtor {

struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct SolverArray
{
    hknpRayCastQuery* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void hkArray_hknpRayCastQuery_hkContainerHeapAllocator_dtor();
};

void SolverArray::hkArray_hknpRayCastQuery_hkContainerHeapAllocator_dtor()
{
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->BufferFree(entries, (capacity & 0x3fffffff) * sizeof(hknpRayCastQuery));
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hknpRayCastQuery_hkContainerHeapAllocator_dtor

// @f4 0x141dc0690  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpShapeCastQuery_hkContainerHeapAllocator_dtor {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_hknpShapeCastQuery_hkContainerHeapAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 128);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hknpShapeCastQuery_hkContainerHeapAllocator_dtor

// @f4 0x141dc06f0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRotationf_hkContainerHeapAllocator_dtor {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_hkRotationf_hkContainerHeapAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkRotationf_hkContainerHeapAllocator_dtor

// @f4 0x141dc0750  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpBSCustomCollisionFilter_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141dc0750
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

struct hknpBSCustomCollisionFilter
{
	virtual ~hknpBSCustomCollisionFilter();

	char m_pad[32];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141dc0750
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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
template hkArray<hknpBSCustomCollisionFilter, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hknpBSCustomCollisionFilter_hkContainerHeapAllocator_dtor

// @f4 0x141dc0850  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hknpShape_dtor {
struct ScratchSlab;

struct ThreadScratchAllocator
{
    void** dispatch;
    ScratchSlab* activeSlab;
    int32_t smallAllocationLimit;
    char* cursor;
    char* slabLimit;
    char* slabStart;
};

struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
void hkLifoAllocator_slowBlockFree(ThreadScratchAllocator* allocator, char* memory, int32_t bytes);

struct ScratchArray
{
    uint64_t* blocks;
    int32_t count;
    int32_t capacityAndFlags;
    uint64_t* scratchBlocks;
    int32_t scratchCount;

    void hkLocalArray_hknpShape_dtor();
};

void ScratchArray::hkLocalArray_hknpShape_dtor()
{
    uint64_t* scratch = scratchBlocks;
    if (scratch == blocks)
        count = 0;

    const int32_t bytes = (scratchCount * static_cast<int32_t>(sizeof(uint64_t)) + 127) & ~127;
    ThreadScratchAllocator* allocator = static_cast<ThreadScratchAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t alignedBytes = (bytes + 15) & ~15;
    char* memory = reinterpret_cast<char*>(scratch);
    if (bytes <= allocator->smallAllocationLimit && memory + alignedBytes == allocator->cursor && allocator->slabStart != memory)
        allocator->cursor = memory;
    else
        hkLifoAllocator_slowBlockFree(allocator, memory, alignedBytes);

    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->BufferFree(blocks, (capacity & 0x3fffffff) * sizeof(uint64_t));
    }
    blocks = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkLocalArray_hknpShape_dtor

// @f4 0x141dc0cd0  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hknpBSCustomCollisionFilter_dtor {
struct hknpBSCustomCollisionFilter
{
    virtual ~hknpBSCustomCollisionFilter();
    unsigned char m_payload[32];
};

template <typename T>
class hkLocalArray
{
public:
    ~hkLocalArray(); // src: PC_PDB_2019 0x141dc0cd0

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
extern "C" void* (*imp_TlsGetValue)(unsigned int index);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* block, int size);

struct LifoAccessor : hkLifoAllocator
{
    int slabSize() const { return m_slabSize; }
    void* cur() const { return m_cur; }
    void* firstNonLifoEnd() const { return m_firstNonLifoEnd; }
    void setCur(void* block) { m_cur = block; }
};

template <>
hkLocalArray<hknpBSCustomCollisionFilter>::~hkLocalArray()
{
    hknpBSCustomCollisionFilter* data = m_data;
    if (m_localMemory == data)
    {
        for (int i = m_size - 1; i >= 0; --i)
            data[i].~hknpBSCustomCollisionFilter();
        m_size = 0;
    }

    int initial = m_initialCapacity;
    char* local = (char*)m_localMemory;
    initial = initial + initial * 4;
    int bytes = initial * 8 + 127;
    bytes &= 0xffffff80;
    hkLifoAllocator* lifo = (hkLifoAllocator*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (bytes + 15) & 0xfffffff0;
    LifoAccessor* stack = static_cast<LifoAccessor*>(lifo);
    if (bytes > stack->slabSize() || local + aligned != stack->cur() || stack->firstNonLifoEnd() == local)
        hkLifoAllocator_slowBlockFree(lifo, local, aligned);
    else
        stack->setCur(local);

    data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hknpBSCustomCollisionFilter();

    int capacity = m_capacityAndFlags;
    m_size = 0;
    if (capacity >= 0)
    {
        hkMemoryAllocator* heap = (hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc;
        heap->bufFree(m_data, 40 * (capacity & 0x3fffffff));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkLocalArray_hknpBSCustomCollisionFilter_dtor

// @f4 0x141dc0e00
namespace ns_hknpFixedClosestHitCollector_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];

struct hknpCollisionResult {
    uint8_t unk00[32];
};

struct hknpFixedClosestHitCollector {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    hknpCollisionResult* Results_m_data;
    uint32_t Results_m_size;
    int32_t Results_m_capacityAndFlags;
};

void hknpFixedClosestHitCollector_dtor(hknpFixedClosestHitCollector* object)
{
    object->Results_m_size = 0;
    if (object->Results_m_capacityAndFlags >= 0)
    {
        uint32_t entryCount = static_cast<uint32_t>(object->Results_m_capacityAndFlags) & 0x3fffffffu;
        uint32_t bytes = entryCount * 96;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(object->Results_m_data, bytes);
    }
    object->Results_m_data = 0;
    object->Results_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    object->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hknpFixedClosestHitCollector_dtor

// @f4 0x141dc0e60  bshavok/hknpFixedClosestHitCollector.h:29
namespace ns_hknpFixedClosestHitCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpFixedClosestHitCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x40);
    }
}
}   // namespace ns_hknpFixedClosestHitCollector_operator_delete

// @f4 0x141dc0ea0
namespace ns_bhkCollisionQueryRequest_operator_assign {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object;
struct Object2;

struct Object
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    void* m30; // +0x30
    void* m38; // +0x38
    int m40; // +0x40
    int m44; // +0x44
    int m48; // +0x48
};

struct Object2
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    void* m30; // +0x30
    void* m38; // +0x38
    int m40; // +0x40
    int m44; // +0x44
    int m48; // +0x48
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

// bhkCollisionQueryRequest::operator= in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): bhkCollisionQueryRequest::operator=)
void* bhkCollisionQueryRequest_operator_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m10 = apArg2->m10;
    apArg1->m20 = apArg2->m20;
    apArg1->m30 = apArg2->m30;
    if (apArg2->m38 != 0)
    {
        HkAddReference(apArg2->m38);
    }
    if (apArg1->m38 != 0)
    {
        HkRemoveReference(apArg1->m38);
    }
    apArg1->m38 = apArg2->m38;
    apArg1->m40 = apArg2->m40;
    apArg1->m44 = apArg2->m44;
    apArg1->m48 = apArg2->m48;
    return apArg1;
}
}   // namespace ns_bhkCollisionQueryRequest_operator_assign

// @f4 0x141dc1060  bshavok/bhkCollisionQuery.h:174
struct bhkCollisionQueryRequest;

struct bhkCollisionQueryRequest
{
    uint8_t pad0[0x38];
    hknpShape* spShape;
    uint8_t pad40[0x4];
    int uiFlags;
    void Cancel();
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void bhkCollisionQueryRequest::Cancel()
{
    int* pFlags = &uiFlags;
    *pFlags |= 7;
    void* p = spShape;
    if (p != 0)
    {
        HkRemoveReference(p);
    }
    spShape = 0;
}

// @f4 0x141dc11c0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpShape_clearAndDeallocate {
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

void hkArrayBase_hknpShape_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hknpShape_clearAndDeallocate

// @f4 0x141dc1220  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpClosestPointsQuery_clearAndDeallocate {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

struct Object2 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArrayBase_hknpClosestPointsQuery_clearAndDeallocate(Object2* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x38;
        alloc->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hknpClosestPointsQuery_clearAndDeallocate

// @f4 0x141dc1280  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpRayCastQuery_clearAndDeallocate {


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;


class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

struct Elem
{
	char m_pad[96];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hknpRayCastQuery_clearAndDeallocate

// @f4 0x141dc12d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpShapeCastQuery_clearAndDeallocate {


template <class T> class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void _clearAndDeallocate(hkMemoryAllocator& alloc);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141dc12d0
template <>
void hkArrayBase<hknpShapeCastQuery>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
		alloc.bufFree(m_data, getCapacity() * sizeof(hknpShapeCastQuery));
	m_data = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hknpShapeCastQuery_clearAndDeallocate

// @f4 0x141dc1330  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRotationf_clearAndDeallocate {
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
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
typedef hkRotationf DynNodeCtx;

// src: PC_PDB_2019 0x141dc1330
template <>
void hkArrayBase<DynNodeCtx>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, getCapacity() * sizeof(DynNodeCtx));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkRotationf_clearAndDeallocate

// @f4 0x141dc1380  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpBSCustomCollisionFilter_clearAndDeallocate {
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
    // src: PC_PDB_2019 0x141dc1380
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


class hknpCollisionFilter : public hkReferencedObject
{
public:
    unsigned char m_type;
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    virtual ~hknpBSCustomCollisionFilter();

    uint64_t CollideAgainstLayers;
    uint64_t unk20;
};

template void hkArrayBase<hknpBSCustomCollisionFilter>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hknpBSCustomCollisionFilter_clearAndDeallocate

// @f4 0x141dc1430  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hknpBSCustomCollisionFilter_expandOne {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
};

extern unsigned char hknpBSCustomCollisionFilter_vftable[];
void hkArrayUtil_reserveMore(void*, Object*, int);

void* hkArrayBase_hknpBSCustomCollisionFilter_expandOne(Object* apArg1, void* alloc)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(alloc, apArg1, 0x28);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        sub->m8 = 0xffff0001;
        sub->m10 = 4;
        sub->m0 = hknpBSCustomCollisionFilter_vftable;
        sub->m18 = 0;
        sub->m20 = 0;
        sub->m24 = 0;
    }
    void* value5 = (uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40;
    apArg1->m8 = apArg1->m8 + 1;
    return value5;
}
}   // namespace ns_hkArrayBase_hknpBSCustomCollisionFilter_expandOne

// @f4 0x141dc14b0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpShape_pushBack {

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


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141dc14b0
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

template void hkArrayBase<const hknpShape*>::_pushBack(hkMemoryAllocator& alloc, const hknpShape* const& t);
}   // namespace ns_hkArrayBase_hknpShape_pushBack

// @f4 0x141dc1500  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpClosestPointsQuery_pushBack {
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
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void clear() { m_size = 0; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hknpCollisionFilter;

// src: PC_PDB_2019 0x141dc1500
template <>
void hkArrayBase<hknpClosestPointsQuery>::_pushBack(hkMemoryAllocator& alloc, const hknpClosestPointsQuery& t) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hknpClosestPointsQuery));
    ::new (static_cast<void*>(m_data + m_size)) hknpClosestPointsQuery(t);
    m_size++;
}
}   // namespace ns_hkArrayBase_hknpClosestPointsQuery_pushBack

// @f4 0x141dc1590  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpRayCastQuery_pushBack {
// src: PC_PDB_2019 0x141dc1590

extern "C" void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* self, int size);

struct Query {
    uint64_t a, b, c, d;
    __m128 e, f, g;
    uint32_t tail;
};

struct Array {
    void* data;
    uint32_t size;
    uint32_t flags;
};

void PushBack(Array* self, hkMemoryAllocator& alloc, const Query& t)
{
    uint32_t cap = self->flags & 0x3fffffff;
    if (self->size == cap) hkArrayUtil_reserveMore(alloc, self, 0x60);
    int32_t idx = (int32_t)self->size;
    Query* dst = (Query*)((uint8_t*)self->data + (int64_t)idx * 0x60);
    if (dst) {
        dst->a = t.a; dst->b = t.b; dst->c = t.c; dst->d = t.d;
        dst->e = t.e; dst->f = t.f; dst->g = t.g;
        dst->tail = t.tail;
    }
    ++self->size;
}
}   // namespace ns_hkArrayBase_hknpRayCastQuery_pushBack

// @f4 0x141dc1620  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpShapeCastQuery_pushBack {

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

class hkVector4f
{
public:
    hkVector4f() throw() {}
    hkVector4f(const hkVector4f& rhs) throw() : m_quad(rhs.m_quad) {}
    __m128 m_quad;
};

class hkcdRay
{
public:
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};


struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _pushBack(hkMemoryAllocator& alloc, const T& e);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141dc1620
template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    T* p = m_data;
    p += m_size;
    new (p) T(t);
    m_size++;
}

template void hkArrayBase<hknpShapeCastQuery>::_pushBack(hkMemoryAllocator& alloc, const hknpShapeCastQuery& e);
}   // namespace ns_hkArrayBase_hknpShapeCastQuery_pushBack

// @f4 0x141dc16d0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkRotationf_pushBack {
class Allocator;

struct hkRotationf
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
};

struct EntryArray
{
    hkRotationf* data;
    int32_t size;
    uint32_t capacity;
};

extern Allocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArrayBase_hkRotationf_pushBack(EntryArray* array, void* alloc, const hkRotationf* t)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 0x30);

    hkRotationf* slot = array->data + array->size;
    slot->unk00 = t->unk00;
    slot->unk10 = t->unk10;
    slot->unk20 = t->unk20;

    ++array->size;
}
}   // namespace ns_hkArrayBase_hkRotationf_pushBack

// @f4 0x141dc1790  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hknpBSCustomCollisionFilter_clear {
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
    // src: PC_PDB_2019 0x141dc1790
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


class hknpCollisionFilter : public hkReferencedObject
{
public:
    unsigned char m_type;
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    virtual ~hknpBSCustomCollisionFilter();

    uint64_t CollideAgainstLayers;
    uint64_t unk20;
};

template void hkArrayBase<hknpBSCustomCollisionFilter>::clear();
}   // namespace ns_hkArrayBase_hknpBSCustomCollisionFilter_clear

// @f4 0x141dc1800  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpShape_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x141dc1800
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

struct BodyIdPair
{
	char m_pad[8];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<BodyIdPair, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_hknpShape_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141dc1860  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpClosestPointsQuery {
// src: PC_PDB_2019 0x141dc1860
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

struct Elem
{
	char m_pad[56];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template void hkArray<Elem, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hknpClosestPointsQuery

// @f4 0x141dc18c0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpRayCastQuery_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x0x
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
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;


struct Elem
{
	char m_pad[96];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template void hkArray<Elem, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_hknpRayCastQuery_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141dc1920  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpShapeCastQuery_hkContainerHeapAllocator_clearAndDeallocate {
struct Object;
struct hkMemoryAllocator;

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

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArray_hknpShapeCastQuery_hkContainerHeapAllocator_clearAndDeallocate(Object* apArg1)
{
    int value = apArg1->mc;
    apArg1->m8 = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m0, (value & 0x3fffffff) * 0x80);
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
}
}   // namespace ns_hkArray_hknpShapeCastQuery_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141dc1980  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkRotationf_hkContainerHeapAllocator_clearAndDeallocate {
// Vftable of the Havok heap allocator. Slot 4 frees a previously allocated block.
struct hkContainerHeapAllocatorVtable {
    unsigned char reserved[0x20];
    void (*bufFree)(void* allocator, void* block, unsigned int byteCount);
};

struct hkContainerHeapAllocator {
    hkContainerHeapAllocatorVtable* vftable;
};

extern "C" hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


template <typename T, typename Allocator>
struct hkArray : hkArrayBase<T> {
    void clearAndDeallocate();
};

void hkArray<hkRotationf, hkContainerHeapAllocator>::clearAndDeallocate()  // src: PC_PDB_2019 0x141dc1980
{
    int capacityAndFlags = this->m_capacityAndFlags;
    hkArray* self = this;
    this->m_size = 0;

    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc.vftable->bufFree(&hkContainerHeapAllocator_s_alloc, this->m_data,
                                       48 * (capacityAndFlags & 0x3FFFFFFF));
        self->m_data = nullptr;
        self->m_capacityAndFlags = 0x80000000;
    } else {
        this->m_data = nullptr;
        this->m_capacityAndFlags = 0x80000000;
    }
}
}   // namespace ns_hkArray_hkRotationf_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141dc19e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpBSCustomCollisionFilter {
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
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    static __forceinline void destruct(T* p, int n) {
        for (int i = n - 1; i >= 0; --i)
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
    ~hkArray() {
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
class hknpBSCustomCollisionFilter {
public:
    virtual ~hknpBSCustomCollisionFilter();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t CollideAgainstLayers;
    uint64_t unk20;
};

// src: PC_PDB_2019 0x141dc19e0
template <>
void hkArray<hknpBSCustomCollisionFilter, hkContainerHeapAllocator>::clearAndDeallocate() {
    destruct(this->m_data, this->m_size);
    this->m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpBSCustomCollisionFilter

// @f4 0x141dc1a80  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hknpBSCustomCollisionFilter_hkContainerHeapAllocator_expandOne {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// hknpBSCustomCollisionFilter's vtable
extern unsigned char hknpBSCustomCollisionFilter_vftable[];
// the container heap allocator instance
extern unsigned char hkContainerHeapAllocator_s_alloc[];


class hknpBSCustomCollisionFilter
{
public:
    void* vtable;
    unsigned int m_memSizeAndRefCount;
    uint8_t padc[0x4];
    unsigned char m_type; // hknpCollisionFilter
    unsigned __int64 CollideAgainstLayers;
    int CustomFilter;
    bool IgnoreNoCollisionFlag;
};

template <class T, class Allocator>
class hkArray
{
public:
    T& expandOne();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(void*, void*, int);

// src: PC_PDB_2019 0x141dc1a80
template <>
hknpBSCustomCollisionFilter& hkArray<hknpBSCustomCollisionFilter, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hknpBSCustomCollisionFilter));
    }
    if (&m_data[m_size] != 0)
    {
        hknpBSCustomCollisionFilter* filter = &m_data[m_size];
        filter->m_memSizeAndRefCount = 0xffff0001;
        filter->m_type = 4;
        filter->vtable = hknpBSCustomCollisionFilter_vftable;
        filter->CollideAgainstLayers = 0;
        filter->CustomFilter = 0;
        filter->IgnoreNoCollisionFlag = false;
    }
    hknpBSCustomCollisionFilter* added = &m_data[m_size];
    m_size = m_size + 1;
    return *added;
}
}   // namespace ns_hkArray_hknpBSCustomCollisionFilter_hkContainerHeapAllocator_expandOne

// @f4 0x141dc1bd0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpShape_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hknpShape_hkContainerHeapAllocator_pushBack

// @f4 0x141dc1c30  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpClosestPointsQuery_hkContainerHeapAllocator_pushBack {
inline void* operator new(size_t, void* p) throw() { return p; }

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};


template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(const T& e);
};

// src: PC_PDB_2019 0x141dc1c30
template <>
void hkArray<hknpClosestPointsQuery>::pushBack(const hknpClosestPointsQuery& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hknpClosestPointsQuery));
    new (&m_data[m_size]) hknpClosestPointsQuery(e);
    ++m_size;
}
}   // namespace ns_hkArray_hknpClosestPointsQuery_hkContainerHeapAllocator_pushBack

// @f4 0x141dc1cc0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpRayCastQuery_hkContainerHeapAllocator_pushBack {
class Allocator;

struct hknpRayCastQuery
{
    uint64_t m_filter;
    uint64_t unk08;
    uint64_t m_filterData_m_userData;
    uint64_t unk18;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    uint32_t m_flags;
    uint32_t unk54;
    uint64_t unk58;
};

struct EntryArray
{
    hknpRayCastQuery* data;
    int32_t size;
    uint32_t capacityBits;
};

extern Allocator hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArray_hknpRayCastQuery_hkContainerHeapAllocator_pushBack(EntryArray* array, const hknpRayCastQuery* e)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x60);

    hknpRayCastQuery* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->m_filter = e->m_filter;
        slot->unk08 = e->unk08;
        slot->m_filterData_m_userData = e->m_filterData_m_userData;
        slot->unk18 = e->unk18;
        slot->unk20 = e->unk20;
        slot->unk30 = e->unk30;
        slot->unk40 = e->unk40;
        slot->m_flags = e->m_flags;
    }

    array->size++;
}
}   // namespace ns_hkArray_hknpRayCastQuery_hkContainerHeapAllocator_pushBack

// @f4 0x141dc1d50  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpShapeCastQuery_hkContainerHeapAllocator_pushBack {
class Allocator;

struct hknpShapeCastQuery
{
    uint64_t m_filter;
    uint64_t unk08;
    uint64_t m_filterData_m_userData;
    uint64_t unk18;
    uint64_t m_shape;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
    uint32_t m_accuracy;
    uint32_t m_startTolerance;
    uint32_t m_hitTolerance;
    uint32_t unk6c;
    uint64_t m_body;
    uint64_t unk78;
};

struct EntryArray
{
    hknpShapeCastQuery* data;
    int32_t size;
    uint32_t capacityBits;
};

extern Allocator hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArray_hknpShapeCastQuery_hkContainerHeapAllocator_pushBack(EntryArray* array, const hknpShapeCastQuery* e)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x80);

    hknpShapeCastQuery* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->m_filter = e->m_filter;
        slot->unk08 = e->unk08;
        slot->m_filterData_m_userData = e->m_filterData_m_userData;
        slot->unk18 = e->unk18;
        slot->m_shape = e->m_shape;
        slot->unk30 = e->unk30;
        slot->unk40 = e->unk40;
        slot->unk50 = e->unk50;
        slot->m_accuracy = e->m_accuracy;
        slot->m_startTolerance = e->m_startTolerance;
        slot->m_hitTolerance = e->m_hitTolerance;
        slot->m_body = e->m_body;
    }

    array->size++;
}
}   // namespace ns_hkArray_hknpShapeCastQuery_hkContainerHeapAllocator_pushBack

// @f4 0x141dc1e00  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkRotationf_hkContainerHeapAllocator_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};


template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& e);
};

// src: PC_PDB_2019 0x141dc1e00
template <>
void hkArray<hkRotationf, hkContainerHeapAllocator>::pushBack(const hkRotationf& e)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(hkRotationf));
    pushBackUnchecked(e);
}
}   // namespace ns_hkArray_hkRotationf_hkContainerHeapAllocator_pushBack

// @f4 0x142af8680  bshavok/bhkCollisionQuery.cpp:285
namespace ns_init_ClosestRequestA {
// src: PC_PDB_2019 0x142af8680
// Dynamic initializer of the anonymous-namespace ClosestRequestA pool
// (BSHavok/bhkCollisionQuery.cpp).

struct RequestEntry
{
    __m128 from;          // +0x00
    __m128 to;            // +0x10
    __m128 unset;         // +0x20
    void* owner;          // +0x30
    void* filter;         // +0x38
    unsigned int state;   // +0x40
    unsigned int type;    // +0x44
    unsigned int handle;  // +0x48
    unsigned int pad;     // +0x4c
};

extern RequestEntry ClosestRequestA[255];
extern __m128 g_vectorfConstants_2_m128_f32_0;

void atexit_ClosestRequestA();
void atexit_atonexit(void (*callback)());

void init_ClosestRequestA()
{
    __m128 zero = g_vectorfConstants_2_m128_f32_0;
    RequestEntry* entry = ClosestRequestA;
    int remaining = 255;

    do
    {
        --remaining;
        entry->from = zero;
        entry->to = zero;
        entry->owner = 0;
        entry->filter = 0;
        entry->state = 0;
        entry->handle = 0xffffffff;
        entry->type = 7;
        ++entry;
    } while (remaining >= 0);

    atexit_atonexit(&atexit_ClosestRequestA);
}
}   // namespace ns_init_ClosestRequestA

// @f4 0x142af86e0  bshavok/bhkCollisionQuery.cpp:286
namespace ns_init_ClosestResultA {
// src: reasoned from the collision result's invalid body and material identifiers.
struct hknpBodyIdTag;
struct hknpMaterialIdTag;
typedef hkHandle<uint32_t, 0x7fffffff, hknpBodyIdTag> hknpBodyId;
typedef hkHandle<uint16_t, 0xffff, hknpMaterialIdTag> hknpMaterialId;

// src: PC_PDB_2019, with field names inferred from the collision result layout.
struct hknpCollisionResult
{
    struct BodyInfo
    {
        BodyInfo() throw();

        hknpBodyId bodyId;
        hknpMaterialId materialId;
        uint32_t shapeKey;
        uint32_t collisionFilterInfo;
        uint64_t userData;
    };

    hknpCollisionResult() throw()
    {
        querySpecificData = 0;
        position.setZero();
        normal.setZero();
        fraction = 3.40282e+38f;
        queryBodyInfo.bodyId = hknpBodyId::invalid();
        queryBodyInfo.shapeKey = 0xffffffff;
        queryBodyInfo.materialId = hknpMaterialId::invalid();
        queryBodyInfo.collisionFilterInfo = 0;
        queryBodyInfo.userData = 0;
        hitBodyInfo.bodyId = hknpBodyId::invalid();
        hitBodyInfo.shapeKey = 0xffffffff;
        hitBodyInfo.materialId = hknpMaterialId::invalid();
        hitBodyInfo.collisionFilterInfo = 0;
        hitBodyInfo.userData = 0;
    }

    hkVector4f position;
    hkVector4f normal;
    float fraction;
    BodyInfo queryBodyInfo;
    BodyInfo hitBodyInfo;
    uint64_t querySpecificData;
};

extern hknpCollisionResult ClosestResultA[256];

// src: PC_PDB_2019 0x142af86e0
void InitializeClosestResultA()
{
    ::new (ClosestResultA) hknpCollisionResult[256];
}
}   // namespace ns_init_ClosestResultA

// @f4 0x142af87a0  bshavok/bhkCollisionQuery.cpp:249
namespace ns_init_RayCastRequestA {
// src: PC_PDB_2019 0x142af87a0
// Dynamic initializer of the anonymous-namespace RayCastRequestA pool
// (BSHavok/bhkCollisionQuery.cpp).

struct RequestEntry
{
    __m128 from;          // +0x00
    __m128 to;            // +0x10
    __m128 unset;         // +0x20
    void* owner;          // +0x30
    void* filter;         // +0x38
    unsigned int state;   // +0x40
    unsigned int type;    // +0x44
    unsigned int handle;  // +0x48
    unsigned int pad;     // +0x4c
};

extern RequestEntry RayCastRequestA[255];
extern __m128 g_vectorfConstants_2_m128_f32_0;

void atexit_RayCastRequestA();
void atexit_atonexit(void (*callback)());

void init_RayCastRequestA()
{
    __m128 zero = g_vectorfConstants_2_m128_f32_0;
    RequestEntry* entry = RayCastRequestA;
    int remaining = 255;

    do
    {
        --remaining;
        entry->from = zero;
        entry->to = zero;
        entry->owner = 0;
        entry->filter = 0;
        entry->state = 0;
        entry->handle = 0xffffffff;
        entry->type = 7;
        ++entry;
    } while (remaining >= 0);

    atexit_atonexit(&atexit_RayCastRequestA);
}
}   // namespace ns_init_RayCastRequestA

// @f4 0x142af8800  bshavok/bhkCollisionQuery.cpp:250
namespace ns_init_RayCastResultA {
// src: reasoned from the collision result's invalid body and material identifiers.
struct hknpBodyIdTag;
struct hknpMaterialIdTag;
typedef hkHandle<uint32_t, 0x7fffffff, hknpBodyIdTag> hknpBodyId;
typedef hkHandle<uint16_t, 0xffff, hknpMaterialIdTag> hknpMaterialId;

// src: PC_PDB_2019, with field names inferred from the collision result layout.
struct hknpCollisionResult
{
    struct BodyInfo
    {
        BodyInfo() throw();

        hknpBodyId bodyId;
        hknpMaterialId materialId;
        uint32_t shapeKey;
        uint32_t collisionFilterInfo;
        uint64_t userData;
    };

    hknpCollisionResult() throw()
    {
        querySpecificData = 0;
        position.setZero();
        normal.setZero();
        fraction = 3.40282e+38f;
        queryBodyInfo.bodyId = hknpBodyId::invalid();
        queryBodyInfo.shapeKey = 0xffffffff;
        queryBodyInfo.materialId = hknpMaterialId::invalid();
        queryBodyInfo.collisionFilterInfo = 0;
        queryBodyInfo.userData = 0;
        hitBodyInfo.bodyId = hknpBodyId::invalid();
        hitBodyInfo.shapeKey = 0xffffffff;
        hitBodyInfo.materialId = hknpMaterialId::invalid();
        hitBodyInfo.collisionFilterInfo = 0;
        hitBodyInfo.userData = 0;
    }

    hkVector4f position;
    hkVector4f normal;
    float fraction;
    BodyInfo queryBodyInfo;
    BodyInfo hitBodyInfo;
    uint64_t querySpecificData;
};

extern hknpCollisionResult RayCastResultA[256];

// src: PC_PDB_2019 0x142af86e0
void init_RayCastResultA()
{
    ::new (RayCastResultA) hknpCollisionResult[256];
}
}   // namespace ns_init_RayCastResultA

// @f4 0x142af88c0  bshavok/bhkCollisionQuery.cpp:34
namespace ns_init_RequestBufferALock {
extern unsigned char RequestBufferALock[];
void BSReadWriteLock_ctor(void*);

void init_RequestBufferALock()
{
    BSReadWriteLock_ctor(RequestBufferALock);
}
}   // namespace ns_init_RequestBufferALock

// @f4 0x142af88d0  bshavok/bhkCollisionQuery.cpp:267
namespace ns_init_ShapeCastRequestA {
// src: PC_PDB_2019 0x142af88d0
// Dynamic initializer of the 255-entry request pool in bhkCollisionQuery.cpp.

struct RequestEntry
{
    __m128 from;          // 0x00
    __m128 to;            // 0x10
    __m128 unset;         // 0x20
    void* owner;          // 0x30
    void* filter;         // 0x38
    unsigned int state;   // 0x40
    unsigned int type;    // 0x44
    unsigned int handle;  // 0x48
    unsigned int pad;     // 0x4c
};

extern RequestEntry ShapeCastRequestA[255];
extern __m128 g_vectorfConstants_2_m128_f32_0;

void atexit_ShapeCastRequestA();
void atexit_atonexit(void (*callback)());

void init_ShapeCastRequestA()
{
    __m128 zero = g_vectorfConstants_2_m128_f32_0;
    RequestEntry* entry = ShapeCastRequestA;
    int remaining = 255;

    do
    {
        --remaining;
        entry->from = zero;
        entry->to = zero;
        entry->owner = 0;
        entry->filter = 0;
        entry->state = 0;
        entry->handle = 0xffffffff;
        entry->type = 7;
        ++entry;
    } while (remaining >= 0);

    atexit_atonexit(&atexit_ShapeCastRequestA);
}
}   // namespace ns_init_ShapeCastRequestA

// @f4 0x142af8930  bshavok/bhkCollisionQuery.cpp:268
namespace ns_init_ShapeCastResultA {
// src: reasoned from the collision result's invalid body and material identifiers.
struct hknpBodyIdTag;
struct hknpMaterialIdTag;
typedef hkHandle<uint32_t, 0x7fffffff, hknpBodyIdTag> hknpBodyId;
typedef hkHandle<uint16_t, 0xffff, hknpMaterialIdTag> hknpMaterialId;

// src: PC_PDB_2019, with field names inferred from the collision result layout.
struct hknpCollisionResult
{
    struct BodyInfo
    {
        BodyInfo() throw();

        hknpBodyId bodyId;
        hknpMaterialId materialId;
        uint32_t shapeKey;
        uint32_t collisionFilterInfo;
        uint64_t userData;
    };

    hknpCollisionResult() throw()
    {
        querySpecificData = 0;
        position.setZero();
        normal.setZero();
        fraction = 3.40282e+38f;
        queryBodyInfo.bodyId = hknpBodyId::invalid();
        queryBodyInfo.shapeKey = 0xffffffff;
        queryBodyInfo.materialId = hknpMaterialId::invalid();
        queryBodyInfo.collisionFilterInfo = 0;
        queryBodyInfo.userData = 0;
        hitBodyInfo.bodyId = hknpBodyId::invalid();
        hitBodyInfo.shapeKey = 0xffffffff;
        hitBodyInfo.materialId = hknpMaterialId::invalid();
        hitBodyInfo.collisionFilterInfo = 0;
        hitBodyInfo.userData = 0;
    }

    hkVector4f position;
    hkVector4f normal;
    float fraction;
    BodyInfo queryBodyInfo;
    BodyInfo hitBodyInfo;
    uint64_t querySpecificData;
};

extern hknpCollisionResult ShapeCastResultA[256];

// src: PC_PDB_2019 0x142af86e0
void init_ShapeCastResultA()
{
    ::new (ShapeCastResultA) hknpCollisionResult[256];
}
}   // namespace ns_init_ShapeCastResultA

// @f4 0x142af89f0  bshavok/bhkCollisionQuery.cpp:41
namespace ns_init_bDrawVDBClosestResults {
// Static initializer: with the thread's context value temporarily set to 99, registers the setting at
// bDrawVDBClosestResults with the INI setting collection, then queues its exit-time teardown.

extern __declspec(thread) int32_t etMemContextS;

struct SettingCollectionBase
{
	virtual void Unk00();
	virtual void AddSetting(void* a_setting);
};

extern SettingCollectionBase* SettingT_INISettingCollection_pCollection;

struct SettingData
{
	uint64_t unk00;  // 00
};

extern SettingData bDrawVDBClosestResults;

void SettingT_INISettingCollection_InitCollection();
void atexit_bDrawVDBClosestResults();
int atexit_atonexit(void (*a_func)());

void init_bDrawVDBClosestResults()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->AddSetting(&bDrawVDBClosestResults);
	etMemContextS = saved;
	atexit_atonexit(atexit_bDrawVDBClosestResults);
}
}   // namespace ns_init_bDrawVDBClosestResults

// @f4 0x142af8a50  bshavok/bhkCollisionQuery.cpp:40
namespace ns_init_bDrawVDBContactResults {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bDrawVDBContactResults;   // INISetting "bDrawVDBContactResults:CollisionQuery"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDrawVDBContactResults();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDrawVDBContactResults:CollisionQuery": registers it with the INISettingCollection.
// src: STRING "bDrawVDBContactResults:CollisionQuery" (the key of the setting at bDrawVDBContactResults)
void InitINISetting_bDrawVDBContactResults_CollisionQuery()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDrawVDBContactResults);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bDrawVDBContactResults);
}
}   // namespace ns_init_bDrawVDBContactResults

// @f4 0x142af8ab0  bshavok/bhkCollisionQuery.cpp:39
namespace ns_init_bDrawVDBRaycastResults {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bDrawVDBRaycastResults;   // INISetting "bDrawVDBRaycastResults:CollisionQuery"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDrawVDBRaycastResults();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDrawVDBRaycastResults:CollisionQuery": registers it with the INISettingCollection.
// src: STRING "bDrawVDBRaycastResults:CollisionQuery" (the key of the setting at bDrawVDBRaycastResults)
void InitINISetting_bDrawVDBRaycastResults_CollisionQuery()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDrawVDBRaycastResults);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bDrawVDBRaycastResults);
}
}   // namespace ns_init_bDrawVDBRaycastResults

// @f4 0x142af8b10  bshavok/bhkCollisionQuery.cpp:37
namespace ns_init_bForceToPPU {
struct INISetting;

struct INISettings
{
    virtual void Destroy();
    virtual void Add(INISetting* setting);
};

extern __declspec(thread) int32_t etMemContextS;
extern INISettings* SettingT_INISettingCollection_pCollection;
extern INISetting bForceToPPU;

void SettingT_INISettingCollection_InitCollection();
void atexit_bForceToPPU();
int atexit_atonexit(void (*cleanup)());

int init_bForceToPPU()
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bForceToPPU);
    *context = previous;

    return atexit_atonexit(atexit_bForceToPPU);
}
}   // namespace ns_init_bForceToPPU

// @f4 0x142af8b70  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCollisionQuery {
extern float fHk2BSScaleSC_bhkCollisionQuery;
extern float fBS2HkScaleSC_bhkCollisionQuery;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCollisionQuery()
{
    fBS2HkScaleSC_bhkCollisionQuery = 1.0f / fHk2BSScaleSC_bhkCollisionQuery;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCollisionQuery

// @f4 0x142af8b90  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCollisionQuery {
extern float fBS2HkScaleSC_bhkCollisionQuery;
extern float vBS2HkScaleSC_bhkCollisionQuery;
extern float vBS2HkScaleSC_m128_f32_1_bhkCollisionQuery;
extern float vBS2HkScaleSC_m128_f32_2_bhkCollisionQuery;

void init_bhkConvert_vBS2HkScaleSC_bhkCollisionQuery()
{
	vBS2HkScaleSC_bhkCollisionQuery = fBS2HkScaleSC_bhkCollisionQuery;
	vBS2HkScaleSC_m128_f32_1_bhkCollisionQuery = fBS2HkScaleSC_bhkCollisionQuery;
	vBS2HkScaleSC_m128_f32_2_bhkCollisionQuery = fBS2HkScaleSC_bhkCollisionQuery;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCollisionQuery

// @f4 0x142c00480
namespace ns_atexit_ClosestRequestA {
struct hkReferencedObject
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void getClassType() = 0;
    virtual void release() = 0;
    uint16_t refCount;
    uint16_t flags;
};

struct Slot
{
    hkReferencedObject* object;
    uint8_t unk08[0x48];
};

extern Slot ClosestResultA_0_m_queryBodyInfo_m_shapeUserData_m_storage;

void atexit_ClosestRequestA()
{
    int remaining = 0xff;
    Slot* slot = &ClosestResultA_0_m_queryBodyInfo_m_shapeUserData_m_storage;
    do
    {
        hkReferencedObject* object = slot[-1].object;
        --slot;
        if (object != 0 && object->flags != 0)
        {
            for (;;)
            {
                uint32_t oldValue = *(uint32_t*)&object->refCount;
                uint32_t difference = (oldValue - 1) ^ oldValue;
                uint32_t newValue = oldValue ^ (difference & 0xffffu);
                if (_InterlockedCompareExchange(reinterpret_cast<long*>(&object->refCount), static_cast<long>(newValue), static_cast<long>(oldValue)) == static_cast<long>(oldValue))
                {
                    if (static_cast<uint16_t>(newValue) == 0)
                        object->release();
                    break;
                }
            }
        }
        --remaining;
        slot->object = 0;
    } while (remaining >= 0);
}
}   // namespace ns_atexit_ClosestRequestA

// @f4 0x142c00500
namespace ns_atexit_RayCastRequestA {
struct hkReferencedObject
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void getClassType() = 0;
    virtual void release() = 0;
    uint16_t refCount;
    uint16_t flags;
};

struct Slot
{
    hkReferencedObject* object;
    uint8_t unk08[0x48];
};

extern Slot RayCastResultA_0_m_queryBodyInfo_m_shapeUserData_m_storage;

void atexit_RayCastRequestA()
{
    int remaining = 0xff;
    Slot* slot = &RayCastResultA_0_m_queryBodyInfo_m_shapeUserData_m_storage;
    do
    {
        hkReferencedObject* object = slot[-1].object;
        --slot;
        if (object != 0 && object->flags != 0)
        {
            for (;;)
            {
                uint32_t oldValue = *(uint32_t*)&object->refCount;
                uint32_t difference = (oldValue - 1) ^ oldValue;
                uint32_t newValue = oldValue ^ (difference & 0xffffu);
                if (_InterlockedCompareExchange(reinterpret_cast<long*>(&object->refCount), static_cast<long>(newValue), static_cast<long>(oldValue)) == static_cast<long>(oldValue))
                {
                    if (static_cast<uint16_t>(newValue) == 0)
                        object->release();
                    break;
                }
            }
        }
        --remaining;
        slot->object = 0;
    } while (remaining >= 0);
}
}   // namespace ns_atexit_RayCastRequestA

// @f4 0x142c00580
namespace ns_atexit_ShapeCastRequestA {
struct hkReferencedObject
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void getClassType() = 0;
    virtual void release() = 0;
    uint16_t refCount;
    uint16_t flags;
};

struct Slot
{
    hkReferencedObject* object;
    uint8_t unk08[0x48];
};

extern Slot ShapeCastResultA_0_m_queryBodyInfo_m_shapeUserData_m_storage;

void atexit_ShapeCastRequestA()
{
    int remaining = 0xff;
    Slot* slot = &ShapeCastResultA_0_m_queryBodyInfo_m_shapeUserData_m_storage;
    do
    {
        hkReferencedObject* object = slot[-1].object;
        --slot;
        if (object != 0 && object->flags != 0)
        {
            for (;;)
            {
                uint32_t oldValue = *(uint32_t*)&object->refCount;
                uint32_t difference = (oldValue - 1) ^ oldValue;
                uint32_t newValue = oldValue ^ (difference & 0xffffu);
                if (_InterlockedCompareExchange(reinterpret_cast<long*>(&object->refCount), static_cast<long>(newValue), static_cast<long>(oldValue)) == static_cast<long>(oldValue))
                {
                    if (static_cast<uint16_t>(newValue) == 0)
                        object->release();
                    break;
                }
            }
        }
        --remaining;
        slot->object = 0;
    } while (remaining >= 0);
}
}   // namespace ns_atexit_ShapeCastRequestA

// @f4 0x142c00600
namespace ns_atexit_bDrawVDBClosestResults {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bDrawVDBClosestResults;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDrawVDBClosestResults:CollisionQuery" (the key of the setting at bDrawVDBClosestResults)
void DestroyINISetting_bDrawVDBClosestResults_CollisionQuery()
{
	bDrawVDBClosestResults = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bDrawVDBClosestResults));
	Setting_dtor(&bDrawVDBClosestResults);
}
}   // namespace ns_atexit_bDrawVDBClosestResults

// @f4 0x142c00640
namespace ns_atexit_bDrawVDBContactResults {
struct IniSetting
{
    const void* dispatch;
};

struct IniSettingCollection
{
    virtual void Destroy();
    virtual bool Register(IniSetting* setting);
    virtual bool Unregister(IniSetting* setting);
};

extern const void* SettingT_INISettingCollection_vftable[];
extern IniSetting bDrawVDBContactResults;
extern IniSettingCollection* SettingT_INISettingCollection_pCollection;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(IniSetting* setting);

void atexit_bDrawVDBContactResults()
{
    bDrawVDBContactResults.dispatch = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Unregister(&bDrawVDBContactResults);
    return Setting_dtor(&bDrawVDBContactResults);
}
}   // namespace ns_atexit_bDrawVDBContactResults

// @f4 0x142c00680


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bDrawVDBRaycastResults;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDrawVDBRaycastResults:CollisionQuery" (the key of the setting at bDrawVDBRaycastResults)
void DestroyINISetting_bDrawVDBRaycastResults_CollisionQuery()
{
	bDrawVDBRaycastResults = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bDrawVDBRaycastResults));
	Setting_dtor(&bDrawVDBRaycastResults);
}

// @f4 0x142c006c0
namespace ns_atexit_bForceToPPU {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bForceToPPU;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bForceToPPU:CollisionQuery" (the key of the setting at bForceToPPU)
void DestroyINISetting_bForceToPPU_CollisionQuery()
{
	bForceToPPU = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bForceToPPU));
	Setting_dtor(&bForceToPPU);
}
}   // namespace ns_atexit_bForceToPPU
