#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include "types/TESObject.h"
#include "types/TESObjectCELL.h"
#include "types/ExtraDataList.h"
using namespace DirectX;

class DoorTeleportData;
DoorTeleportData* TESObjectREFR_GetTeleport(const TESObjectREFR*);   // TESObjectREFR::GetTeleport

static_assert(offsetof(TESObjectREFR, data) + offsetof(OBJ_REFR, Location) == 0xd0, "reference position");
static_assert(offsetof(TESObjectREFR, spExtraList) == 0x100, "extra data");
static_assert(offsetof(NiTransform, m_fScale) == 0x3c, "scale");


// The smart pointer that holds the transition cell (which one the engine uses here is a guess; only the conversion is needed).
template <class T>
struct CellPointer {
    T* m_pObject;
    operator T*() const { return m_pObject; }
};

class DoorTeleportData {
public:
    CellPointer<TESObjectCELL> spTransitionCell;   // name guessed from the functions that use it
};

class BGSPrimitive {
public:
    virtual ~BGSPrimitive();
    virtual void UnknownVirtual08();
    virtual void SetRadii(const NiPoint3&) = 0;
    virtual bool IsInside(const NiPoint3&) const = 0;
    unsigned int primitiveType;  // meaning unknown
};


extern "C" TESObject* TransitionCellBoundObject_pForm;
extern "C" TESObjectREFR* FindTransitionCellDeltaTransform(NiTransform&, const TESObjectREFR&);   // FindTransitionCellDeltaTransform

class TESObjectDOOR {
public:
    static bool IsRefInTransitionCell(const TESObjectREFR&, const TESObjectREFR&);
};

// Loads one matrix row into a vector register.
inline XMVECTOR LoadRow(const NiPoint4 arRow) { return _mm_load_ps(arRow.m_pt); }
inline XMVECTOR LoadRowRef(const NiPoint4& arRow) { return _mm_load_ps(arRow.m_pt); }
inline XMVECTOR LoadPoint(const NiPoint3& arPoint) { return _mm_load_ps(&arPoint.x); }

inline XMMATRIX LoadMatrix(const NiMatrix3& arMatrix)
{
    return XMMATRIX(LoadRow(arMatrix.m_pEntry[0]), LoadRow(arMatrix.m_pEntry[1]), LoadRow(arMatrix.m_pEntry[2]),
                    g_XMIdentityR3);
}

inline XMMATRIX LoadMatrixRef(const NiMatrix3& arMatrix)
{
    return XMMATRIX(LoadRowRef(arMatrix.m_pEntry[0]), LoadRowRef(arMatrix.m_pEntry[1]),
                    LoadRowRef(arMatrix.m_pEntry[2]), g_XMIdentityR3);
}

inline void StoreMatrix(NiMatrix3& arDest, CXMMATRIX arMatrix)
{
    _mm_store_ps(arDest.m_pEntry[0].m_pt, arMatrix.r[0]);
    _mm_store_ps(arDest.m_pEntry[1].m_pt, arMatrix.r[1]);
    _mm_store_ps(arDest.m_pEntry[2].m_pt, arMatrix.r[2]);
}

inline XMVECTOR Rotate(FXMVECTOR aVector, CXMMATRIX arMatrix)
{
    XMVECTOR x = XMVectorSplatX(aVector);
    XMVECTOR y = XMVectorSplatY(aVector);
    XMVECTOR z = XMVectorSplatZ(aVector);
    x = _mm_mul_ps(x, arMatrix.r[0]);
    y = _mm_mul_ps(y, arMatrix.r[1]);
    z = _mm_mul_ps(z, arMatrix.r[2]);
    return _mm_add_ps(_mm_add_ps(y, x), z);
}

// Puts the scale into the fourth lane, beside the translation.
inline XMVECTOR SetW(FXMVECTOR aVector, FXMVECTOR aScale)
{
    XMVECTOR result = _mm_shuffle_ps(aVector, aVector, 0x27);
    result = _mm_move_ss(result, aScale);
    result = _mm_shuffle_ps(result, result, 0x27);
    return result;
}

// NiTransform::Invert (kept copy 0x14000ae10: this body compiles to it exactly)
inline void Invert(const NiTransform& arSource, NiTransform& arDest)
{
    const XMMATRIX rotate = LoadMatrix(arSource.m_Rotate);
    const XMVECTOR translate = _mm_load_ps(&arSource.m_Translate.x);
    const XMMATRIX inverse = XMMatrixTranspose(rotate);
    const XMVECTOR scale = XMVectorReciprocal(XMVectorSplatW(translate));
    const XMVECTOR moved = Rotate(XMVectorNegate(translate), inverse);
    const XMVECTOR result = SetW(_mm_mul_ps(moved, scale), scale);
    StoreMatrix(arDest.m_Rotate, inverse);
    _mm_store_ps(&arDest.m_Translate.x, result);
}

inline TESObjectCELL* GetTransitionCell(const TESObjectREFR& arDoor)
{
    const DoorTeleportData* pTeleport = TESObjectREFR_GetTeleport(&arDoor);
    return pTeleport ? static_cast<TESObjectCELL*>(pTeleport->spTransitionCell) : nullptr;
}

// Maps the reference's position through the door's transition and tests it against the marker box in the cell behind it.
// src: PC_PDB_2019 0x14033e320
bool TESObjectDOOR::IsRefInTransitionCell(const TESObjectREFR& arRef, const TESObjectREFR& arLinkedDoor)
{
    TESObjectCELL* cell = GetTransitionCell(arLinkedDoor);
    if (cell)
    {
        TESObjectREFR* marker = cell->GetFirstRefr(TransitionCellBoundObject_pForm, true);
        BGSPrimitive* primitive;
        if (!marker || !(primitive = marker->spExtraList.pPtr->GetPrimitive()) || primitive->primitiveType != 1)
            primitive = 0;
        if (!marker || !primitive)
            return false;

        NiTransform deltatrans;
        deltatrans.m_fScale = 1.0f;
        TESObjectREFR* destination = FindTransitionCellDeltaTransform(deltatrans, arLinkedDoor);
        if (destination)
        {
            NiTransform inv;
            inv.m_fScale = 1.0f;
            Invert(deltatrans, inv);
            const XMVECTOR delta = XMVectorSubtract(LoadPoint(arRef.data.Location),
                                                    LoadPoint(arLinkedDoor.data.Location));
            const NiPoint3A relative(Rotate(delta, LoadMatrixRef(inv.m_Rotate)));
            const XMVECTOR mapped = XMVectorAdd(LoadPoint(destination->data.Location), LoadPoint(relative));
            NiPoint3 refloc;
            XMStoreFloat3(reinterpret_cast<XMFLOAT3*>(&refloc), mapped);
            return primitive->IsInside(refloc);
        }
        return false;
    }
    return false;
}
