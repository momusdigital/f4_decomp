// Functions of shared/ai/BGSAIWorldLocationPrimitive in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSPathingLocation.h"
#include "BSSpinLock.h"
#include "shared/FindTriangleForLocationFilter.h"
#include "shared/IAIWorldLocation.h"
#include "types/TESObjectCELL.h"
#include "types/BGSPrimitive.h"

// @f4 0x140009840  shared/ai/BGSAIWorldLocationPrimitive.cpp:118
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BGSAIWorldLocationPrimitive_Resolve {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class TESWorldSpace;


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
class BGSAIWorldLocationPrimitive {
    virtual ~BGSAIWorldLocationPrimitive();
    virtual IAIWorldLocation* Clone() const;
    virtual void RecycleChildren() const;
    virtual bool IsInSameSpaceAs(TESObjectREFR*) const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR*) const;
    virtual bool IsRefAt(TESObjectREFR*) const;
    virtual float GetOrientation() const;
    virtual const NiPoint3& GetLocationCoord() const;
    virtual TESObjectCELL* GetParentCell() const;
    virtual TESWorldSpace* GetWorldSpace() const;
    ObjectRefHandle hRef;
    BGSPrimitive* pPrim;
    mutable NiPoint3 Point;
    NiTransform InvTransform;
    mutable bool bResolved;
protected:
    bool Resolve() const;
};

extern const void* FindTriangleForLocationFilterCheckDeltaZ_vftable[];
extern const void* FindTriangleForLocationFilter_vftable[];
struct FindTriangleForLocationFilterCheckDeltaZ : FindTriangleForLocationFilter {
    float fMaxDistAbove, fMaxDistBelow;
};

class Pathing {
public:
    BSPathingLocation MakePathingLocation(const NiPoint3&, TESObjectCELL*, TESWorldSpace*);
};
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern float Elevation_z;
extern const NiTransform NiTransform_IDENTITY;
template<class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* object) {
        if (m_pObject != object) {
            T* old = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Handle lookup specializes the manager for TESObjectREFR and writes the smart pointer by reference.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned bits = aHandle.iBits;
    if (bits) {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut = static_cast<TESObjectREFR*>(entry.spPointer.m_pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) ||
            (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index)
            spSmartPointerOut = nullptr;
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// The calls pass the reference and pathing location as the implicit first argument.
extern void TESObjectREFR_GetTransform(const TESObjectREFR* self, NiTransform& arOutTransform);
extern bool BSPathingLocation_ResolveNavMeshLocation_FindTriangleForLocationFilter(BSPathingLocation* self, FindTriangleForLocationFilter& arFilter);
extern void BSPathingLocation_dtor(BSPathingLocation* self);

struct __declspec(align(16)) AlignedPoint : NiPoint3A {
    AlignedPoint() {}
    AlignedPoint(float a, float b, float c) { x = a; y = b; z = c; }
    AlignedPoint(const NiPoint3& point) : NiPoint3A(point) {}
    AlignedPoint(__m128 value) : NiPoint3A() { _mm_store_ps(&x, value); }
    AlignedPoint& operator=(const AlignedPoint& point) {
        _mm_store_ps(&x, _mm_load_ps(&point.x));
        return *this;
    }
    AlignedPoint operator*(float scale) const {
        return _mm_mul_ps(_mm_load_ps(&x), _mm_set1_ps(scale));
    }
    AlignedPoint operator+(const AlignedPoint& point) const {
        return _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&point.x));
    }
};
static inline AlignedPoint Rotate(const NiMatrix3& matrix, const NiPoint3& p)
{
    const NiPoint4* row = matrix.m_pEntry;
    return AlignedPoint(p.x * row[0].v.x + p.y * row[1].v.x + p.z * row[2].v.x,
                        p.x * row[0].v.y + p.y * row[1].v.y + p.z * row[2].v.y,
                        p.x * row[0].v.z + p.y * row[1].v.z + p.z * row[2].v.z);
}
static inline AlignedPoint TransformPoint(const NiTransform& transform, const NiPoint3& point)
{
    return Rotate(transform.m_Rotate, point) * transform.m_fScale + AlignedPoint(transform.m_Translate);
}

// src: PC_PDB_2019 0x140009840
bool BGSAIWorldLocationPrimitive::Resolve() const
{
    bool found = false;
    TESObjectCELL* cell = GetParentCell();
    if (cell && (cell->cCellState == 4 || cell->cCellState == 7 || cell->cCellState == 8) && pPrim) {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(hRef, spref);
        if (spref.m_pObject) {
            NiTransform primTransform;
            primTransform.m_Rotate = NiTransform_IDENTITY.m_Rotate;
            primTransform.m_fScale = 1.0f;
            _mm_store_ps(&primTransform.m_Translate.x, _mm_load_ps(&NiTransform_IDENTITY.m_Translate.x));
            TESObjectREFR_GetTransform(spref.m_pObject, primTransform);

            float radius = pPrim->Radii.z;
            NiPoint3 top(0, 0, radius), bottom(0, 0, -radius);
            AlignedPoint high, low;
            high = TransformPoint(primTransform, top);
            low = TransformPoint(primTransform, bottom);
            NiPoint3 bottomPoint(low);
            NiPoint3 delta = static_cast<const NiPoint3&>(high) - low;
            Pathing* pathing = BSTSingletonSDMBase_pinstanceS_Pathing;
            BSPathingLocation pathloc = pathing->MakePathingLocation(bottomPoint, GetParentCell(), GetWorldSpace());
            FindTriangleForLocationFilterCheckDeltaZ filter;
            filter.vtable = FindTriangleForLocationFilterCheckDeltaZ_vftable;
            filter.fMaxDistAbove = Elevation_z;
            filter.fMaxDistBelow = delta.Length();
            if (BSPathingLocation_ResolveNavMeshLocation_FindTriangleForLocationFilter(&pathloc, filter)) {
                found = true;
                Point = pathloc.Location;
            }
            bResolved = true;
            // Restore the base filter before releasing the pathing location.
            filter.vtable = FindTriangleForLocationFilter_vftable;
            BSPathingLocation_dtor(&pathloc);
        }
    }
    return found;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_Resolve
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
