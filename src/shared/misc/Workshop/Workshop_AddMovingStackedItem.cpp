#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSPointerHandle.h"
#include "NiTransform.h"
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include "types/BGSKeyword.h"
#include "types/NavMeshObstacleManager.h"
extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct __declspec(align(16)) PackedVector {
    float cells[4];
    PackedVector() {}
    PackedVector(__m128 v) { _mm_store_ps(cells, v); }
    operator __m128() const { return _mm_load_ps(cells); }
    PackedVector &operator+=(PackedVector rhs) {
        _mm_store_ps(cells, _mm_add_ps(*this, rhs));
        return *this;
    }
};

struct RotationRows {
    struct Row {
        float cells[4];
        operator __m128() const { return _mm_load_ps(cells); }
        Row &operator=(__m128 v) {
            _mm_store_ps(cells, v);
            return *this;
        }
    };
    __declspec(align(16)) Row row[3];

    template <class Vector> PackedVector rotate(Vector v) const {
        RotationRows weighted;
        weighted.row[0] = Vector(_mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0)));
        weighted.row[1] = Vector(_mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55)));
        weighted.row[2] = Vector(_mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa)));
        return _mm_add_ps(_mm_add_ps(static_cast<__m128>(weighted.row[1]), static_cast<__m128>(weighted.row[0])),
                          static_cast<__m128>(weighted.row[2]));
    }
};

struct AffineMatrix {
    RotationRows rotation;
    PackedVector origin;
    __m128 vector() const { return origin; }
    void setVector(__m128 v) { origin = v; }
    AffineMatrix inverse() const {
        AffineMatrix result;
        const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
        __m128 ab = _mm_shuffle_ps(rotation.row[0], rotation.row[1], 0x44);
        PackedVector abHigh = _mm_shuffle_ps(rotation.row[0], rotation.row[1], 0xee);
        __m128 cd = _mm_shuffle_ps(rotation.row[2], fourth, 0x44);
        result.rotation.row[0] = _mm_shuffle_ps(ab, cd, 0x88);
        result.rotation.row[1] = _mm_shuffle_ps(ab, cd, 0xdd);
        __m128 cdHigh = _mm_shuffle_ps(rotation.row[2], fourth, 0xee);
        result.rotation.row[2] = _mm_shuffle_ps(abHigh, cdHigh, 0x88);
        __m128 negative = _mm_sub_ps(_mm_setzero_ps(), vector());
        __m128 reciprocal = _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(vector(), vector(), 0xff));
        __m128 offset = result.rotation.rotate(PackedVector(negative));
        offset = _mm_mul_ps(offset, reciprocal);
        offset = _mm_shuffle_ps(offset, offset, 0x27);
        offset = _mm_move_ss(offset, reciprocal);
        result.setVector(_mm_shuffle_ps(offset, offset, 0x27));
        return result;
    }

    __forceinline AffineMatrix operator*(const NiTransform &rhs) const {
        AffineMatrix result;
        result.rotation.row[0] = rotation.rotate(_mm_load_ps(rhs.m_Rotate.m_pEntry[0].m_pt));
        result.rotation.row[1] = rotation.rotate(_mm_load_ps(rhs.m_Rotate.m_pEntry[1].m_pt));
        result.rotation.row[2] = rotation.rotate(_mm_load_ps(rhs.m_Rotate.m_pEntry[2].m_pt));
        PackedVector childVector(_mm_load_ps(&rhs.m_Translate.x));
        PackedVector x(
            _mm_mul_ps(static_cast<__m128>(rotation.row[0]), _mm_shuffle_ps(childVector, childVector, 0)));
        PackedVector z(
            _mm_mul_ps(static_cast<__m128>(rotation.row[2]), _mm_shuffle_ps(childVector, childVector, 0xaa)));
        PackedVector y(
            _mm_mul_ps(static_cast<__m128>(rotation.row[1]), _mm_shuffle_ps(childVector, childVector, 0x55)));
        x += y;
        z += x;
        __m128 rotated = z;
        __m128 factor = _mm_shuffle_ps(vector(), vector(), 0xff);
        __m128 translation = _mm_and_ps(vector(), DirectX_g_XMMask3);
        __m128 w = _mm_and_ps(childVector, DirectX_g_XMMaskW);
        __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
        __m128 composed = _mm_or_ps(w, xyz);
        result.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
        return result;
    }
};

static __forceinline AffineMatrix LoadTransform(const NiTransform &src) {
    AffineMatrix result;
    result.rotation.row[0] = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
    result.rotation.row[1] = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
    result.rotation.row[2] = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
    result.origin = _mm_load_ps(&src.m_Translate.x);
    return result;
}
static __forceinline void StoreTransform(NiTransform &dest, const AffineMatrix &src) {
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, src.rotation.row[0]);
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, src.rotation.row[1]);
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, src.rotation.row[2]);
    _mm_store_ps(&dest.m_Translate.x, src.origin);
}
static __forceinline void CopyTransform(NiTransform &dest, const NiTransform &src) {
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt));
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt));
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt));
    // The default scale is initialized before the packed translation and scale copy.
    dest.m_fScale = 1.0f;
    _mm_store_ps(&dest.m_Translate.x, _mm_load_ps(&src.m_Translate.x));
}
static __forceinline void SetRow(NiPoint4 &row, float x, float y, float z, float w) {
    row.v.x = x;
    row.v.y = y;
    row.v.z = z;
    row.v.w = w;
}
static __forceinline void AssignTransform(NiTransform &dest, const AffineMatrix &src) {
    {
        const float *row = src.rotation.row[0].cells;
        SetRow(dest.m_Rotate.m_pEntry[0], row[0], row[1], row[2], row[3]);
    }
    {
        const float *row = src.rotation.row[1].cells;
        SetRow(dest.m_Rotate.m_pEntry[1], row[0], row[1], row[2], row[3]);
    }
    {
        const float *row = src.rotation.row[2].cells;
        SetRow(dest.m_Rotate.m_pEntry[2], row[0], row[1], row[2], row[3]);
    }
    dest.m_Translate = NiPoint3(src.origin.cells[0], src.origin.cells[1], src.origin.cells[2]);
    dest.m_fScale = src.origin.cells[3];
}

extern const NiTransform NiTransform_IDENTITY;
extern const __m128 DirectX_g_XMNegateX;
extern void DirectX_XMScalarSinCos(float *, float *, float);
static __forceinline void MakeZRotation(NiMatrix3 &rotation, float angle) {
    float sine, cosine;
    DirectX_XMScalarSinCos(&sine, &cosine, -angle);
    __m128 pair = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    _mm_store_ps(rotation.m_pEntry[0].m_pt, pair);
    _mm_store_ps(rotation.m_pEntry[1].m_pt, _mm_mul_ps(_mm_shuffle_ps(pair, pair, 0xe1), DirectX_g_XMNegateX));
    _mm_store_ps(rotation.m_pEntry[2].m_pt, _mm_set_ps(0.0f, 1.0f, 0.0f, 0.0f));
}
class NiAVObject {
  public:
    char data[0x108];
    uint64_t flags;
};
struct ReferenceMethods {
    void *formQueries[140];
    NiAVObject *(*Get3D)(TESObjectREFR *);
    void *referenceQueries[176 - 141];
    void (*Disable)(TESObjectREFR *);
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectHandle;
// GetHandle writes the result through a second argument and returns its address.
extern ObjectHandle *TESObjectREFR_GetHandle(TESObjectREFR *self, ObjectHandle *result);
static inline const ObjectHandle &ReadHandle(TESObjectREFR &child, ObjectHandle &&result) {
    return *TESObjectREFR_GetHandle(&child, &result);
}
// The two reference operations dispatch through the primary virtual table.
static inline ReferenceMethods &Methods(TESObjectREFR &ref) {
    return **reinterpret_cast<ReferenceMethods **>(&ref);
}
class TESBoundObject : public TESForm {};
extern NavMeshObstacleManager *BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
extern TESForm *WorkshopAcousticSpaceKeyword_DO_pForm;
extern class TESObjectREFR *ExtraDataList_GetLinkedRefChild(ExtraDataList *self, class BGSKeyword *apKeyword,
                                          class TESObjectREFR *apFindAfter);
extern bool bhkWorld_RemoveObjects(class NiAVObject *apObject, bool abRecurse, bool abForce);
extern bool PowerUtils_ItemIsPowerReceiver(class TESObjectREFR const &arRefr);
extern bool TESObjectREFR_CanBeMoved(TESObjectREFR *self);
extern void TESForm_SetInGameFormFlags(TESForm *self, unsigned short ausFlags, bool abBool);
extern void Workshop_SetFurnitureUsed(class TESObjectREFR &arFurniture, bool aUsed);
extern void Actor_SetProcessMe(Actor *self, bool abFlags, bool abStopVoice);
extern void Actor_SetGhost(Actor *self, bool abflag);
extern void Actor_SetUnconscious(Actor *self, bool abFlag);
extern bool TESObjectREFR_GetCenterOnCreation(TESObjectREFR const *self);
extern void TESObjectREFR_SetCenterOnCreation(TESObjectREFR *self, bool abVal);
extern void NavMeshObstacleManager_OnDoorRemove(NavMeshObstacleManager *self, class TESObjectREFR *apDoorRef);

namespace Workshop {
struct MovingStackedItem {
    NiPoint3 originalLocation, originalRotation;
    NiTransform relativeTransform;
    ObjectHandle handle;
    __forceinline MovingStackedItem(const NiPoint3 &p, const NiPoint3 &r, const ObjectHandle &h)
        : originalLocation(p), originalRotation(r), handle(h) {
        CopyTransform(relativeTransform, NiTransform_IDENTITY);
    }
    __forceinline MovingStackedItem(const MovingStackedItem &src)
        : originalLocation(src.originalLocation), originalRotation(src.originalRotation), handle() {
        CopyTransform(relativeTransform, src.relativeTransform);
        handle = src.handle;
    }
};
struct MovingItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    MovingStackedItem *items() const { return static_cast<MovingStackedItem *>(data); }
    unsigned find(const ObjectHandle &handle) const {
        unsigned index = ~0u;
        for (int i = 0; static_cast<unsigned>(i) < size && index == ~0u; ++i)
            if (items()[i].handle == handle)
                index = i;
        return index;
    }
    __forceinline void add(const MovingStackedItem &item) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        unsigned i = AddUninitialized(functor, capacity, sizeof(item));
        if (i != ~0u) {
            MovingStackedItem *dst = items() + i;
            if (dst)
                new (dst) MovingStackedItem(item);
        }
    }
};
}
extern Workshop::MovingItemArray Workshop_MovingStackedItemsA;
namespace Workshop {
// src: PC_PDB_2019 0x14020efd0
void AddMovingStackedItem(TESObjectREFR &arChild, const NiPoint3 &arParentLocation, float aParentZAngle) {
    {
        ObjectHandle first;
        if (Workshop_MovingStackedItemsA.find(*TESObjectREFR_GetHandle(&arChild, &first)) < ~0u)
            return;
    }
    NiAVObject *node = Methods(arChild).Get3D(&arChild);
    if (!node)
        return;
    BGSKeyword *keyword =
        WorkshopAcousticSpaceKeyword_DO_pForm && WorkshopAcousticSpaceKeyword_DO_pForm->cFormType == 4 ? static_cast<BGSKeyword *>(WorkshopAcousticSpaceKeyword_DO_pForm) : 0;
    if (keyword) {
        TESObjectREFR *linked = ExtraDataList_GetLinkedRefChild(arChild.spExtraList.pPtr, keyword, 0);
        if (linked)
            Methods(*linked).Disable(linked);
    }
    bhkWorld_RemoveObjects(Methods(arChild).Get3D(&arChild), true, false);
    if (!PowerUtils_ItemIsPowerReceiver(arChild))
        node->flags &= ~8ull;
    if (!TESObjectREFR_CanBeMoved(&arChild)) {
        TESForm_SetInGameFormFlags(&arChild, 0x100, true);
        arChild.AddChange(0x2000);
    }
    Workshop_SetFurnitureUsed(arChild, true);
    Actor *actor = arChild.cFormType == 0x41 ? static_cast<Actor *>(&arChild) : 0;
    if (actor) {
        Actor_SetProcessMe(actor, false, false);
        Actor_SetGhost(actor, true);
        Actor_SetUnconscious(actor, true);
    }
    if (TESObjectREFR_GetCenterOnCreation(&arChild))
        TESObjectREFR_SetCenterOnCreation(&arChild, false);
    MovingStackedItem item(arChild.data.Location, arChild.data.Angle, ReadHandle(arChild, ObjectHandle()));
    NiTransform parentTransformWS;
    parentTransformWS.m_Translate = arParentLocation;
    parentTransformWS.m_fScale = 1.0f;
    MakeZRotation(parentTransformWS.m_Rotate, aParentZAngle);
    NiTransform parentTransformWSInvert;
    parentTransformWSInvert.m_fScale = 1.0f;
    StoreTransform(parentTransformWSInvert, LoadTransform(parentTransformWS).inverse());
    NiTransform childTransformWS;
    childTransformWS.m_fScale = 1.0f;
    childTransformWS.m_Translate = item.originalLocation;
    MakeZRotation(childTransformWS.m_Rotate, arChild.data.Angle.z);
    NiTransform relative;
    relative.m_fScale = 1.0f;
    const AffineMatrix parentInverse = LoadTransform(parentTransformWSInvert);
    StoreTransform(relative, parentInverse * childTransformWS);
    AssignTransform(item.relativeTransform, LoadTransform(relative));
    if (arChild.data.pObjectReference && arChild.data.pObjectReference->cFormType == 0x20)
        NavMeshObstacleManager_OnDoorRemove(BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager, &arChild);
    Workshop_MovingStackedItemsA.add(item);
}
}
