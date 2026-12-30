// Functions of Havok/behavior/behavior/utils/hkbUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"
#include "fields/hkbNode.h"
#include "shared/hkbEvent.h"
#include "types/hkbEventPayload.h"

// @f4 0x141881c50  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1831
namespace ns_hkMath_quadAsin_hkbUtils {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_floatOne;
extern __m128 hkMath_hkSse_floatHalf;
extern __m128 hkMath_hkSse_piOver2;
extern __m128 linearLimit_hkbUtils;
extern __m128 coeff4_hkbUtils;
extern __m128 coeff3_hkbUtils;
extern __m128 coeff2_hkbUtils;
extern __m128 coeff1_hkbUtils;
extern __m128 coeff0_hkbUtils;

// Four-lane arcsine: polynomial on |x| <= 0.5, half-angle identity above it.
// src: Havok 2014.1.0 SDK (hkSseMathFuncs.inl, quadAsin)
__m128 hkMath_quadAsin_hkbUtils(const __m128* xx) {
    __m128 a = _mm_andnot_ps(hkMath_hkSse_signMask, *xx);
    a = _mm_min_ps(hkMath_hkSse_floatOne, a);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, *xx);

    __m128 lessLimit = _mm_cmplt_ps(a, linearLimit_hkbUtils);

    __m128 zGT = _mm_mul_ps(hkMath_hkSse_floatHalf, _mm_sub_ps(hkMath_hkSse_floatOne, a));
    __m128 xGT = _mm_sqrt_ps(zGT);

    __m128 xLE = a;
    __m128 zLE = _mm_mul_ps(xLE, xLE);

    __m128 rangeMask = _mm_cmpgt_ps(a, hkMath_hkSse_floatHalf);
    __m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
    __m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));

    __m128 zz = _mm_mul_ps(coeff4_hkbUtils, z);
    zz = _mm_add_ps(coeff3_hkbUtils, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff2_hkbUtils, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff1_hkbUtils, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff0_hkbUtils, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_mul_ps(zz, x);
    zz = _mm_add_ps(zz, x);

    __m128 zzGT = _mm_add_ps(zz, zz);
    zzGT = _mm_sub_ps(hkMath_hkSse_piOver2, zzGT);
    zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));

    zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));

    return _mm_xor_ps(zz, sign);
}
}   // namespace ns_hkMath_quadAsin_hkbUtils

// @f4 0x141881d50  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2043
extern const __m128 hkMath_hkSse_floatOne;
extern const __m128 hkMath_hkSse_signMask;
extern const __m128 coeff4_hkbUtils;
extern const __m128 hkMath_hkSse_floatHalf;
extern const __m128 linearLimit_hkbUtils;
extern const __m128 hkMath_hkSse_piOver2;
extern const __m128 coeff3_hkbUtils;
extern const __m128 coeff2_hkbUtils;
extern const __m128 coeff1_hkbUtils;
extern const __m128 coeff0_hkbUtils;

// Four-wide polynomial approximation with a half-angle reduction above one half.
__m128 hkMath_quadAcos_hkbUtils(__m128 value)
{
    __m128 magnitude = _mm_min_ps(hkMath_hkSse_floatOne, _mm_andnot_ps(hkMath_hkSse_signMask, value));
    __m128 sign = _mm_and_ps(value, hkMath_hkSse_signMask);
    __m128 reduced = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, magnitude), hkMath_hkSse_floatHalf);
    __m128 isSmall = _mm_cmplt_ps(magnitude, linearLimit_hkbUtils);
    __m128 isLarge = _mm_cmplt_ps(hkMath_hkSse_floatHalf, magnitude);
    __m128 root = _mm_sqrt_ps(reduced);
    __m128 x = _mm_or_ps(_mm_and_ps(root, isLarge), _mm_andnot_ps(isLarge, magnitude));
    __m128 y = _mm_or_ps(_mm_andnot_ps(isLarge, _mm_mul_ps(magnitude, magnitude)), _mm_and_ps(isLarge, reduced));
    __m128 poly = _mm_mul_ps(coeff4_hkbUtils, y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff3_hkbUtils), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff2_hkbUtils), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff1_hkbUtils), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff0_hkbUtils), y);
    __m128 result = _mm_add_ps(_mm_mul_ps(poly, x), x);
    __m128 folded = _mm_or_ps(_mm_and_ps(_mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(result, result)), isLarge), _mm_andnot_ps(isLarge, result));
    __m128 selected = _mm_or_ps(_mm_andnot_ps(isSmall, folded), _mm_and_ps(isSmall, magnitude));
    return _mm_sub_ps(hkMath_hkSse_piOver2, _mm_xor_ps(selected, sign));
}

// @f4 0x141881e70  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2156
namespace ns_hkMath_acos_hkbUtils {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 hkMath_hkSse_signMask;   // 0x80000000 in every lane (sign mask)
extern const __m128 hkMath_hkSse_piOver2;   // pi/2 in every lane
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f in every lane
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f in every lane
extern const __m128 linearLimit_hkbUtils;   // linearLimit: below it acos(x) == pi/2 - x
extern const __m128 coeff4_hkbUtils;   // coeff4
extern const __m128 coeff3_hkbUtils;   // coeff3
extern const __m128 coeff2_hkbUtils;   // coeff2
extern const __m128 coeff1_hkbUtils;   // coeff1
extern const __m128 coeff0_hkbUtils;   // coeff0
}

namespace hkMath {
__m128 acos(float r)
{
    __m128 v = _mm_load_ss(&r);                             // the unit homes the float
    __m128 mag = _mm_andnot_ps(hkMath_hkSse_signMask, v);              // |r|
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, v);                // sign bits kept for the end
    __m128 x = _mm_min_ps(hkMath_hkSse_floatOne, mag);                 // clamp magnitude to 1

    __m128 oneMinusX = _mm_sub_ps(hkMath_hkSse_floatOne, x);
    __m128 linear = _mm_cmplt_ps(x, linearLimit_hkbUtils);            // x inside the linear region
    __m128 t = _mm_mul_ps(oneMinusX, hkMath_hkSse_floatHalf);           // (1 - x) / 2
    __m128 big = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);               // x > 0.5: halve the angle

    __m128 root = _mm_sqrt_ps(t);
    __m128 arg = _mm_or_ps(_mm_and_ps(root, big), _mm_andnot_ps(big, x));
    __m128 red = _mm_or_ps(_mm_andnot_ps(big, _mm_mul_ps(x, x)), _mm_and_ps(t, big));

    auto poly5 = [](__m128 v, const __m128* c) {                // by value: the callee copies v
        __m128 p = _mm_mul_ps(v, c[0]);
        p = _mm_add_ps(p, c[1]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[2]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[3]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[4]);
        return _mm_mul_ps(p, v);
    };
    __m128 p = poly5(red, &coeff4_hkbUtils);

    __m128 s = _mm_add_ps(_mm_mul_ps(p, arg), arg);            // arg * (1 + p)
    __m128 wide = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(s, s)); // pi/2 - 2s

    __m128 asin = _mm_or_ps(_mm_and_ps(wide, big), _mm_andnot_ps(big, s));
    asin = _mm_or_ps(_mm_andnot_ps(linear, asin), _mm_and_ps(x, linear));
    asin = _mm_xor_ps(asin, sign);

    return _mm_sub_ps(hkMath_hkSse_piOver2, asin);                    // acos = pi/2 - asin
}
} // namespace hkMath
}   // namespace ns_hkMath_acos_hkbUtils

// @f4 0x1418821c0  Havok/behavior/behavior/utils/hkbUtils.cpp:128
namespace ns_hkbUtils_collectNodesLeafFirst {
uint64_t hkbUtils_collectNodesLeafFirstInternal(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t hkMapBase_clearAndDeallocate_uint64(uint64_t, uint64_t);
uint64_t hkMapBase_dtor_uint64(uint64_t);

extern unsigned char hkContainerHeapAllocator_s_alloc[];

uint64_t hkbUtils_collectNodesLeafFirst(uint64_t rootNode, uint64_t behavior, uint64_t flags, uint64_t nodeInfo)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint32_t value3;
    };
    LocalHelperState1 nodeToIndexMap;
    nodeToIndexMap.value3 = 0xffffffffu;
    nodeToIndexMap.value1 = static_cast<uint64_t>(0);
    nodeToIndexMap.value2 = 0;
    hkbUtils_collectNodesLeafFirstInternal(rootNode, behavior, flags, nodeInfo, reinterpret_cast<uintptr_t>(&nodeToIndexMap));
    hkMapBase_clearAndDeallocate_uint64(reinterpret_cast<uintptr_t>(&nodeToIndexMap), reinterpret_cast<uintptr_t>(hkContainerHeapAllocator_s_alloc));
    const uint64_t callResult3 = hkMapBase_dtor_uint64(reinterpret_cast<uintptr_t>(&nodeToIndexMap));
    return callResult3;
}
}   // namespace ns_hkbUtils_collectNodesLeafFirst

// @f4 0x141882210  Havok/behavior/behavior/utils/hkbUtils.cpp:137
namespace ns_hkbUtils_collectActiveNodes {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMonitorStream_m_instance;
extern "C" char str_Et[];

struct ProfileEvent {
    const char* name;
    unsigned int ticks;
};

struct ProfileLog {
    unsigned __int64 unk00;
    ProfileEvent* current;
    unsigned __int64 unk10;
    ProfileEvent* end;
};

struct hkbNodeInfo {
    unsigned char m_data[0x3a];
    unsigned char m_flags3a;
    unsigned char m_pad3b;
    unsigned char m_flags3c;
    unsigned char m_pad[3];
};

template <class T, class A>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacity;
};

class hkbNode;

struct hkbCharacter {
    unsigned char m_pad[0x80];
    class hkbBehaviorGraph* m_behaviorGraph;
};

class hkbBehaviorGraph {
public:
    unsigned char m_pad[0xc0];
    hkbNode* m_rootNode;
    hkbNode* getNodeClone(hkbNode* node) const;
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
};

struct hkbUtils {
    static void collectActiveNodes(hkbContext const& context, hkArray<hkbNodeInfo*, hkContainerHeapAllocator>& nodeClonesOut);
private:
    static void collectActiveNodesInternal(hkbContext const& context, hkbNode* node, hkArray<hkbNodeInfo*, hkContainerHeapAllocator>& nodeClonesOut);
};

// src: PC_PDB_2019 0x141882210
void hkbUtils::collectActiveNodes(hkbContext const& context, hkArray<hkbNodeInfo*, hkContainerHeapAllocator>& nodeClonesOut)
{
    ProfileLog* log = (ProfileLog*)TlsGetValue(hkMonitorStream_m_instance);
    if (log->current < log->end) {
        ProfileEvent* event = log->current;
        event->name = "TtcollectActiveNodes";
        event->ticks = (unsigned int)__rdtsc();
        log->current = event + 1;
    }

    hkbBehaviorGraph* graph = context.m_rootBehavior;
    if (!graph)
        graph = context.m_character->m_behaviorGraph;
    hkbNode* clone = graph->getNodeClone(graph->m_rootNode);
    collectActiveNodesInternal(context, clone, nodeClonesOut);

    hkbNodeInfo* last = nodeClonesOut.m_data[nodeClonesOut.m_size - 1];
    last->m_flags3c &= ~0x08;
    last->m_flags3a = 1;

    int size = nodeClonesOut.m_size;
    last = nodeClonesOut.m_data[size - 1];
    last->m_flags3c &= ~0x20;

    for (int i = size - 2; i >= 0; --i)
        nodeClonesOut.m_data[i]->m_flags3c &= ~0x20;

    log = (ProfileLog*)TlsGetValue(hkMonitorStream_m_instance);
    if (log->current < log->end) {
        ProfileEvent* event = log->current;
        event->name = str_Et;
        event->ticks = (unsigned int)__rdtsc();
        log->current = event + 1;
    }
}
}   // namespace ns_hkbUtils_collectActiveNodes

// @f4 0x141882fb0  Havok/behavior/behavior/utils/hkbUtils.cpp:823
namespace ns_hkbUtils_applyIdMap {
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int internal) const;
    virtual int getInternal(int external) const;
};

class hkbUtils
{
public:
    static void applyIdMap(const hkbSymbolIdMap* idMap, const hkPointerMap<int, bool>& symbolsIn, hkPointerMap<int, bool>& symbolsOut, bool externalToInternal);
};

// src: PC_PDB_2019 0x141882fb0
void hkbUtils::applyIdMap(const hkbSymbolIdMap* idMap, const hkPointerMap<int, bool>& symbolsIn, hkPointerMap<int, bool>& symbolsOut, bool externalToInternal)
{
    hkPointerMap<int, bool>::Iterator it = symbolsIn.getIterator();
    while (symbolsIn.isValid(it))
    {
        int id = symbolsIn.getKey(it);
        if (idMap)
        {
            id = externalToInternal ? idMap->getInternal(id) : idMap->getExternal(id);
        }
        if (!idMap || id >= 0)
        {
            symbolsOut.insert(id, true);
        }
        it = symbolsIn.getNext(it);
    }
}
}   // namespace ns_hkbUtils_applyIdMap

// @f4 0x1418830b0  Havok/behavior/behavior/utils/hkbUtils.cpp:813
namespace ns_hkbUtils_copyMapToArray {
class hkbUtils
{
public:
    static void copyMapToArray(const hkPointerMap<int, bool>& symbolsIn, hkArray<hkInt16>& symbolsOut);
};

// src: PC_PDB_2019 0x1418830b0
void hkbUtils::copyMapToArray(const hkPointerMap<int, bool>& symbolsIn, hkArray<hkInt16>& symbolsOut)
{
    symbolsOut.reserveExactly(symbolsIn.getSize());
    hkPointerMap<int, bool>::Iterator it = symbolsIn.getIterator();
    while (symbolsIn.isValid(it))
    {
        symbolsOut.pushBack((hkInt16)symbolsIn.getKey(it));
        it = symbolsIn.getNext(it);
    }
}
}   // namespace ns_hkbUtils_copyMapToArray

// @f4 0x141883470  Havok/behavior/behavior/utils/hkbUtils.cpp:332
namespace ns_hkbUtils_collectActiveNodesInternal {
struct hkbNodeInfo;

struct Object : hkArray<hkbNodeInfo*, hkContainerHeapAllocator>
{
};

struct ParentSlot
{
    __int64 parent;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);
void hkStringPtr_ctor(void*);
void hkStringPtr_dtor(void*);

extern "C" void hkbUtils_collectActiveNodesInternal(__int64 context, __int64 nodeClone, __int64 nodeClones)
{
    __int64 info = *(__int64 *)&((fields::hkbNode *)nodeClone)->m_nodeInfo;
    __int64 clones = nodeClones;
    __int64 node = nodeClone;
    __int64 count = (__int64)*(int*)(info + 48);
    __int64 activeContext = context;
    __int64 savedCount = count;

    if (count > (__int64)0)
    {
        __int64 remaining = count;
        __int64 offset = (unsigned int)0;
        do
        {
            unsigned char parentActive =
                (unsigned char)(*(unsigned char*)(info + 60) & (unsigned char)1);
            __int64 children = *(__int64*)(info + 40);
            __int64 child = *(__int64*)(children + offset + 8);
            __int64 childInfo = *(__int64*)(child + 72);

            if (parentActive == (unsigned char)0)
            {
                if (*(unsigned char*)(children + offset + 16) == (unsigned char)0)
                {
                    *(unsigned char*)(childInfo + 60) &= (unsigned char)254;
                    goto CollectChild;
                }
            }

            {
                unsigned int flags = (unsigned int)*(signed char*)(childInfo + 60);
                unsigned int shifted = flags >> (unsigned char)5;
                unsigned char collected = (unsigned char)((unsigned char)shifted & (unsigned char)1);
                if (collected == (unsigned char)0)
                {
                    unsigned char updated = (unsigned char)((unsigned char)flags | (unsigned char)1);
                    *(unsigned char*)(childInfo + 60) = updated;
                }
            }

        CollectChild:
            __int64 childClones = clones;
            __int64 childContext = activeContext;
            hkbUtils_collectActiveNodesInternal(childContext, child, childClones);

            unsigned int parentFlags = (unsigned int)*(signed char*)(info + 60);
            unsigned int parentShifted = parentFlags >> (unsigned char)5;
            unsigned char parentCollected =
                (unsigned char)((unsigned char)parentShifted & (unsigned char)1);
            if (parentCollected == (unsigned char)0)
            {
                unsigned int flags = (unsigned int)*(signed char*)(childInfo + 60);
                unsigned int copiedFlags = flags;
                *(unsigned char*)(childInfo + 58) += (unsigned char)1;
                unsigned int shifted = copiedFlags >> (unsigned char)3;
                unsigned char enabled = (unsigned char)((unsigned char)shifted & (unsigned char)1);
                unsigned char keepBit;

                if (enabled != (unsigned char)0)
                {
                    if (*(unsigned char*)(children + offset + 19) != (unsigned char)0)
                    {
                        keepBit = (unsigned char)1;
                        goto UpdateChildFlags;
                    }
                }
                keepBit = (unsigned char)0;

            UpdateChildFlags:
                unsigned char inverseBit = (unsigned char)(keepBit - (unsigned char)1);
                unsigned char mask = (unsigned char)~inverseBit;
                unsigned char changed = (unsigned char)(mask ^ (unsigned char)flags);
                unsigned char selected = (unsigned char)(changed & (unsigned char)8);
                unsigned char updated = (unsigned char)(selected ^ (unsigned char)flags);
                *(unsigned char*)(childInfo + 60) = updated;
            }

            clones = nodeClones;
            activeContext = context;
            offset = offset + (__int64)24;
            remaining = remaining - (__int64)1;
        } while (remaining != (__int64)0);

        node = nodeClone;
        count = savedCount;
    }

    unsigned int flags = (unsigned int)*(signed char*)(info + 60);
    unsigned int shifted = flags >> (unsigned char)5;
    unsigned char collected = (unsigned char)((unsigned char)shifted & (unsigned char)1);
    if (collected == (unsigned char)0)
    {
        if (count > (__int64)0)
        {
            __int64 offset = (unsigned int)0;
            do
            {
                __int64 children = *(__int64*)(info + 40);
                __int64 child = *(__int64*)(children + offset + 8);
                __int64 childInfo = *(__int64*)(child + 72);

                if (*(unsigned char*)(children + offset + 18) != (unsigned char)0)
                {
                    ParentSlot* slot = (ParentSlot*)(childInfo + 32);
                    (&slot->parent)[0] = node;
                    *(unsigned char*)(childInfo + 60) |= (unsigned char)4;
                }
                if (*(__int64*)(childInfo + 32) == (__int64)0)
                {
                    *(__int64*)(childInfo + 32) = node;
                }

                offset = offset + (__int64)24;
                count = count - (__int64)1;
            } while (count != (__int64)0);
        }

        *(unsigned char*)(info + 60) &= (unsigned char)83;
        {
            __int64& currentInfo = info;
            *(unsigned char*)(currentInfo + 60) |= (unsigned char)40;
            *(unsigned char*)(currentInfo + 58) = (unsigned char)0;
        }
        *(__int64*)(info + 32) = (__int64)0;
        unsigned int index = (unsigned int)*(unsigned short*)(clones + 8);
        *(unsigned short*)(info + 56) = (unsigned short)index;

        unsigned int capacityAndFlags = (unsigned int)*(int*)(clones + 12);
        unsigned int capacity = capacityAndFlags & (unsigned int)1073741823;
        if (*(int*)(clones + 8) == (int)capacity)
        {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, (Object*)clones, 8);
            clones = nodeClones;
        }

        __int64 size = (__int64)*(int*)(clones + 8);
        __int64 data = *(__int64*)(clones);
        *(__int64*)(data + size * 8) = info;
        *(int*)(clones + 8) += (int)1;

        unsigned int appendedFlags = (unsigned int)*(signed char*)(info + 60);
        unsigned int appendedShifted = appendedFlags >> (int)1;
        unsigned char visit = (unsigned char)((unsigned char)appendedShifted & (unsigned char)1);
        if (visit != (unsigned char)0)
        {
            hkStringPtr* errorString = reinterpret_cast<hkStringPtr*>(&nodeClone);
            hkStringPtr_ctor(errorString);

            __int64 savedContext = context;
            __int64 behavior = *(__int64*)(savedContext + 8);
            if (behavior == (__int64)0)
            {
                __int64 character = *(__int64*)(savedContext);
                behavior = *(__int64*)(character + 128);
            }

            if (*(unsigned char*)(behavior + 430) != (unsigned char)0)
            {
                __int64 table = *(__int64*)(node);
                __int64 character = *(__int64*)(savedContext);
                __int64 error = (__int64)errorString;
                __int64 currentNode = node;
                unsigned char valid =
                    ((unsigned char (*)(__int64, __int64, __int64))
                        (*(__int64*)(table + 104)))(currentNode, character, error);
                if (valid == (unsigned char)0)
                    goto DestroyErrorString;
            }

            {
                __int64 table = *(__int64*)(node);
                __int64 children = info + (__int64)40;
                __int64 visitContext = savedContext;
                __int64 currentNode = node;
                ((void (*)(__int64, __int64, __int64))
                    (*(__int64*)(table + 232)))(currentNode, children, visitContext);
            }

        DestroyErrorString:
            hkStringPtr_dtor(errorString);
        }
    }
    return;
}
}   // namespace ns_hkbUtils_collectActiveNodesInternal

// @f4 0x141883720  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkbEvent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};


hkbEvent* hkAllocateStack_hkbEvent(int n) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((n * (int)sizeof(hkbEvent)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (hkbEvent*)cur;
    }
    return (hkbEvent*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hkbEvent

// @f4 0x141883770  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkbEvent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

// The thread's scrap heap: a stack of blocks; the newest block can be handed back by moving the top down.
struct ScrapHeap883770
{
	void*  unk00;    // 00
	void*  unk08;    // 08
	int    m_limit;  // 10: largest block served from the stack
	int    unk14;    // 14
	char*  m_top;    // 18: end of the newest block
	void*  unk20;    // 20
	void*  m_floor;  // 28
};

// The TLS slot that holds the thread's scrap heap.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// The scrap heap's general free (block and its 16-byte aligned size).
void hkLifoAllocator_slowBlockFree(ScrapHeap883770* a_heap, void* a_block, int a_size);

// Frees a scrap block of a_count 24-byte elements: when it is the newest block on the thread's scrap stack, the top
// just moves back down to it; otherwise the heap's general free takes it.
void hkDeallocateStack_hkbEvent(void* ptr, int n)
{
	int size = (n * 24 + 0x7f) & ~0x7f;
	ScrapHeap883770* heap = static_cast<ScrapHeap883770*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	int aligned = (size + 0xf) & ~0xf;
	if (size <= heap->m_limit && static_cast<char*>(ptr) + aligned == heap->m_top && heap->m_floor != ptr) {
		heap->m_top = static_cast<char*>(ptr);
		return;
	}
	hkLifoAllocator_slowBlockFree(heap, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbEvent

// @f4 0x1418837f0  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hkbEvent_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Thread-local stack (last in, first out) allocator.
struct LifoAllocator
{
    const void* const* vtable;
    void* unk08;
    int slabSize;
    char* cur;
    char* end;

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    void* BlockAlloc(int numBytes)
    {
        int alignedSize = (numBytes + 127) & ~127;
        char* result = cur;
        char* next = result + alignedSize;
        if (alignedSize <= slabSize && next <= end)
        {
            cur = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(alignedSize);
    }
};

struct MemoryRouter
{
    LifoAllocator stack;
};

class hkbNode;

// Buffer of 24-byte elements taken from the thread's stack allocator.
struct LocalBuffer
{
    hkbEvent* data;
    int size;

    LocalBuffer* hkLocalBuffer_hkbEvent_ctor(int count);
};

LocalBuffer* LocalBuffer::hkLocalBuffer_hkbEvent_ctor(int capacity)
{
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data = static_cast<hkbEvent*>(router->stack.BlockAlloc(capacity * static_cast<int>(sizeof(hkbEvent))));
    size = capacity;
    return this;
}
}   // namespace ns_hkLocalBuffer_hkbEvent_ctor

// @f4 0x141883860  Havok/common/base/container/pointermap/hklocalpointermap.h:21
namespace ns_hkLocalPointerMap_int_hkbEventPayload_hkContainerHeapAllocator_ctor {
extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);


class hkLifoAllocator
{
public:
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20

protected:
    void* allocateFromNewSlab(int size);

    friend struct hkMapUser;
};


typedef hkMapBase<unsigned long long, unsigned long long, hkMapOperations<unsigned long long> > hkMap64;

struct hkMapUser : public hkMap64
{
    void* buffer;           // 0x10
    int sizeInBytes;        // 0x18

    hkMapUser* hkLocalPointerMap_int_hkbEventPayload_hkContainerHeapAllocator_ctor(int numElements);
};

hkMapUser* hkMapUser::hkLocalPointerMap_int_hkbEventPayload_hkContainerHeapAllocator_ctor(int numKeys)
{
    int size = getSizeInBytesFor(numKeys);
    sizeInBytes = size;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = (size + 127) & ~127;
    char* p = allocator->cur;
    char* next = p + bytes;
    void* memory;
    if (bytes > allocator->slabSize || next > allocator->end)
        memory = allocator->allocateFromNewSlab(bytes);
    else
    {
        allocator->cur = next;
        memory = p;
    }
    buffer = memory;
    init(buffer, sizeInBytes);
    return this;
}
}   // namespace ns_hkLocalPointerMap_int_hkbEventPayload_hkContainerHeapAllocator_ctor

// @f4 0x141883920  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_hkbEvent_dtor {
// Thread-local heap state used by the scrap-allocation fast path.
struct ScrapHeapTls {
    uint64_t unk00;
    uint64_t unk08;
    int capacity;          // 0x10: largest scrap block this heap can serve
    int unk14;
    char* cacheEnd;        // 0x18: end of the last cached allocation
    uint64_t unk20;
    char* currentBlock;    // 0x28: block currently owned by this heap
};

// A scrap request: the buffer to place and its element count.
struct ScrapRequest {
    char* data;            // 0x00
    int count;             // 0x08
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t dwTlsIndex);
extern "C" void hkLifoAllocator_slowBlockFree(void* tls, char* data, int aligned);

void hkLocalBuffer_hkbEvent_dtor(ScrapRequest* request)
{
    int count = request->count;
    char* data = request->data;
    uint32_t tlsIndex = hkMemoryRouter_s_memoryRouter;

    // Round the 24-byte-per-element request up to a 128-byte block.
    int rounded = ((count + count + count) * 8 + 127) & ~127;

    ScrapHeapTls* tls = (ScrapHeapTls*)TlsGetValue(tlsIndex);
    int aligned = (rounded + 15) & ~15;

    // Reuse the cached block when it still ends exactly at this buffer and
    // the buffer is not already the heap's current block; otherwise grow.
    if (rounded > tls->capacity ||
        data + aligned != tls->cacheEnd ||
        tls->currentBlock == data)
    {
        hkLifoAllocator_slowBlockFree(tls, data, aligned);
    }
    else
    {
        tls->cacheEnd = data;
    }
}
}   // namespace ns_hkLocalBuffer_hkbEvent_dtor

// @f4 0x141883a20  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_int_hkbEventPayload_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x141883a50  Havok/common/base/container/pointermap/hkpointermap.h:123
namespace ns_hkPointerMap_hkbNode_int_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_hkbNode_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_hkbNode_int_hkContainerHeapAllocator_dtor

// @f4 0x141883ae0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbUtils_NodeBehaviorPair_pushBack {
extern "C" void hkArrayUtil_reserveMore(void* self, void* param_rdx, uint32_t param_r8);

struct hkArrayBase_hkbUtils_NodeBehaviorPair_pushBack_Struct
{
    uint64_t* data;
    uint32_t size;
    uint32_t unk0c;
};

extern "C" void hkArrayBase_hkbUtils_NodeBehaviorPair_pushBack(hkArrayBase_hkbUtils_NodeBehaviorPair_pushBack_Struct* self, void* alloc, uint64_t* t)
{
    uint32_t capacity = self->unk0c & 0x3FFFFFFF;
    if (self->size == capacity) {
        hkArrayUtil_reserveMore(alloc, self, 0x10);
    }
    int64_t index = static_cast<int64_t>(static_cast<int32_t>(self->size));
    uint64_t* slot = reinterpret_cast<uint64_t*>(
        reinterpret_cast<uint8_t*>(self->data) + index * 16);
    if (slot != nullptr) {
        slot[0] = t[0];
        slot[1] = t[1];
    }
    ++self->size;
}
}   // namespace ns_hkArrayBase_hkbUtils_NodeBehaviorPair_pushBack

// @f4 0x141883b40  Havok/common/base/container/array/hkarray.inl:65
uint64_t hkArrayUtil_reserve(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t hkArrayBase_short_reserveExactly(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(arg4)))) {
        hkArrayUtil_reserve(arg2, arg3, arg1, arg4, 2);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}

// @f4 0x141883e30  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbNode_hkContainerTempAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerTempAllocator_s_alloc;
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
}   // namespace ns_hkArray_hkbNode_hkContainerTempAllocator_pushBack

// @f4 0x141883e90  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbUtils_NodeBehaviorPair_hkContainerTempAllocator_pushBack {
struct NodeBehaviorPair
{
    uint64_t m_nodeTemplate;
    uint64_t m_behavior;
};

struct Array
{
    NodeBehaviorPair* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerTempAllocator_s_alloc[];

void hkArrayUtil_reserveMore(unsigned char* allocator, Array* array, int entrySize);

void hkArray_hkbUtils_NodeBehaviorPair_hkContainerTempAllocator_pushBack(Array* array, const NodeBehaviorPair* e)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerTempAllocator_s_alloc, array, sizeof(NodeBehaviorPair));
    NodeBehaviorPair* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->m_nodeTemplate = e->m_nodeTemplate;
        entry->m_behavior = e->m_behavior;
    }
    array->count++;
}
}   // namespace ns_hkArray_hkbUtils_NodeBehaviorPair_hkContainerTempAllocator_pushBack

// @f4 0x141883ef0  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_short_hkContainerHeapAllocator_reserveExactly {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;



// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};


// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Grows the block to room for exactly n items.  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArray<short, hkContainerHeapAllocator>::reserveExactly(int size)
{
    if (getCapacity() < size) {
        return hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator::get(), this, size, sizeof(short));
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_short_hkContainerHeapAllocator_reserveExactly
