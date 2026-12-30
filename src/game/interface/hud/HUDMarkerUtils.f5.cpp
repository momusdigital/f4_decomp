// Functions of game/interface/hud/HUDMarkerUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "TESObjectREFR.h"

// @f4 0x140a3be70  game/interface/hud/HUDMarkerUtils.cpp:35
namespace ns_CompassLocationComparator_operator_call {
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
    }
    __m128 vector() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& other) const {
        NiPoint3A result;
        _mm_store_ps(&result.x, _mm_sub_ps(vector(), other.vector()));
        return result;
    }
    float SqrLength() const {
        __m128 square = _mm_mul_ps(vector(), vector());
        __m128 components = _mm_shuffle_ps(square, square, 0x99);
        square = _mm_add_ss(square, components);
        components = _mm_shuffle_ps(components, components, 0x55);
        square = _mm_add_ss(square, components);
        return _mm_cvtss_f32(square);
    }
};
struct SmartPtr;
bool ResolveHandle(const unsigned int*, SmartPtr&);
struct SmartPtr {
    TESObjectREFR* ptr;
    SmartPtr(const unsigned int& handle) : ptr(0) { ResolveHandle(&handle, *this); }
    ~SmartPtr();
};
bool ResolveHandle(const unsigned int*, SmartPtr&);
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis() = 0;
    unsigned int m_uiRefCount;
};
inline SmartPtr::~SmartPtr() {
    if (ptr) {
        NiRefObject* handle = reinterpret_cast<NiRefObject*>(reinterpret_cast<char*>(ptr) + 0x20);
        if (((_InterlockedExchangeAdd(reinterpret_cast<long*>(&handle->m_uiRefCount), -1) - 1) & 0x3ff) == 0) handle->DeleteThis();
    }
}
struct MarkerArray { unsigned int capacity; unsigned int* data; unsigned int size; };
class CompassLocationComparator {
public:
    const MarkerArray& rMarkers;
    NiPoint3 PlayerLocation;
    int operator()(unsigned int auiIndex1, unsigned int auiIndex2) const;
};
inline const NiPoint3A& Position(const TESObjectREFR* reference) { return *reinterpret_cast<const NiPoint3A*>(reinterpret_cast<const char*>(reference) + 0xd0); }
// src: PC_PDB_2019 0x140a3be70
int CompassLocationComparator::operator()(unsigned int auiIndex1, unsigned int auiIndex2) const {
    int result = -1;
    SmartPtr sploc1(rMarkers.data[auiIndex1]);
    SmartPtr sploc2(rMarkers.data[auiIndex2]);

    if (sploc1.ptr) {
        if (sploc2.ptr) {
            float first = (Position(sploc1.ptr) - NiPoint3A(PlayerLocation)).SqrLength();
            float second = (Position(sploc2.ptr) - NiPoint3A(PlayerLocation)).SqrLength();
            if (first > second)
                result = 1;
            else if (first == second)
                result = 0;
        }
    }
    return result;
}
}   // namespace ns_CompassLocationComparator_operator_call
